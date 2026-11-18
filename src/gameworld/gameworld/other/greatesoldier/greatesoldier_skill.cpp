

#include "greatesoldier_skill.hpp"
#include "greatesoldier.hpp"
#include "greatesoldierconfig.hpp"
#include "gamecommon.h"
#include "effect/skilleffect/effectpercentbuff.hpp"
#include "skill/skilldef.hpp"
#include "skill/skillbase.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "effect/skilleffect/effectinterval.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effecthurtdec.hpp"
#include "config/logicconfigmanager.hpp"
#include "friend/teaminfo.hpp"

void GreateSoldierSkill::Init(Role * role, GreateSoldier *greate_soldier)
{
	m_role = role;
	m_greate_soldier = greate_soldier;
}

void GreateSoldierSkill::CheckActiveSkill()
{
	int cur_used_seq = m_greate_soldier->m_param.other_param.cur_used_seq;

	// 检查主动技能
	{
		m_role->GetSkillManager()->RemoveSkill(GREATE_SOLDIER_SKILL_1_ID);
		m_role->GetSkillManager()->RemoveSkill(GREATE_SOLDIER_SKILL_2_ID);
		m_role->GetSkillManager()->RemoveSkill(GREATE_SOLDIER_SKILL_3_ID);

		if (m_greate_soldier->IsBianshenStatus())
		{
			m_role->GetSkillManager()->AddSkill(GREATE_SOLDIER_SKILL_1_ID, 1, nullptr, false);
			m_role->GetSkillManager()->AddSkill(GREATE_SOLDIER_SKILL_2_ID, 1, nullptr, false);
			m_role->GetSkillManager()->AddSkill(GREATE_SOLDIER_SKILL_3_ID, 1, nullptr, false);
		}

		m_role->GetSkillManager()->SendSkillListInfo();
	}

	// 检查特殊技能
	{
		m_old_special_skill_flag = m_special_skill_flag;
		m_special_skill_flag = 0;
		if (m_greate_soldier->IsBianshenStatus())
		{
			for (int i = 0; i < ARRAY_ITEM_COUNT(m_greate_soldier->m_param.item_param.item_list); ++i)
			{
				auto item = &m_greate_soldier->m_param.item_param.item_list[i];
				if (item->HasActive())
				{
					auto cfg = GREATE_SOLDIER_CFG().GetGreateSoldierCfg(i);
					if (cfg && cfg->active_skill_type > 0 && cfg->active_skill_type < GREATE_SOLDIER_SPECIAL_SKILL_TYPE_MAX)
					{
						SET_BIT(m_special_skill_flag, cfg->active_skill_type);
					}
				}
			}
		}

		if (m_old_special_skill_flag != m_special_skill_flag)
		{
			this->OnChangeSpecialSkill();
		}
	}

	// 检查被动技能
	auto cfg = GREATE_SOLDIER_CFG().GetGreateSoldierCfg(cur_used_seq);
	if (cfg)
	{
		auto passive_skill_cfg = GREATE_SOLDIER_CFG().GetPassiveSkillCfg(cfg->active_passive_skill_seq);
		if (nullptr != passive_skill_cfg)
		{
			auto buff_type = EBT_INVALID;
			auto deliverer = m_role->GetId();
			auto product_method = EffectBase::PRODUCT_METHOD_SKILL;
			auto product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_PASSIVE_SKILL;
			auto duration_ms = 1000 * m_greate_soldier->GetBianshenRemainingTime();
			auto product_level = 1;

			m_role->GetEffectList()->FindAndRemoveEffect(EffectBase::EFFECT_TYPE_ATTR_PER, buff_type, deliverer, product_method, product_id);
			m_role->GetEffectList()->FindAndRemoveEffect(EffectBase::EFFECT_TYPE_ATTRBUFF, buff_type, deliverer, product_method, product_id);

			// 加属性百分比
			{
				auto effect = new EffectPercentBuff(deliverer, product_id, duration_ms, product_level, product_method);

				if (passive_skill_cfg->add_gongji_per > 0)
				{
					effect->AddAttrEffect(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI, (short)(passive_skill_cfg->add_gongji_per));
				}

				if (passive_skill_cfg->add_fangyu_per > 0)
				{
					effect->AddAttrEffect(CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU, (short)(passive_skill_cfg->add_fangyu_per));
				}

				if (passive_skill_cfg->add_maxhp_per > 0)
				{
					effect->AddAttrEffect(CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP, (short)(passive_skill_cfg->add_maxhp_per));
				}

				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				m_role->AddEffect(effect);
			}
			
			// 加属性
			{
				auto effect = new EffectBuff(deliverer, product_id, duration_ms, product_level, product_method);

				if (passive_skill_cfg->add_hurt_increase > 0)
				{
					effect->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG, passive_skill_cfg->add_hurt_increase);
				}

				if (passive_skill_cfg->add_hurt_reduce > 0)
				{
					effect->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_CONSTANT_MIANSHANG, passive_skill_cfg->add_hurt_reduce);
				}

				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				m_role->AddEffect(effect);
			}
		}
	}
}

void GreateSoldierSkill::OnChangeSpecialSkill()
{
	Role *member_list[MAX_TEAM_MEMBER_NUM] = { 0 };
	int member_count = m_role->GetTeamInfo()->GetOtherMemberInTeam(member_list, sizeof(member_list) / sizeof(member_list[0]));

	ObjID nearby_obj_list[256] = { 0 };
	int nearby_obj_count = 0;
	Scene *scene = m_role->GetScene();
	if (!scene)
	{
		return;
	}
	nearby_obj_count = SkillBase::GetSceneObjByArea(scene, m_role->GetPos(), 35, nearby_obj_list, ARRAY_ITEM_COUNT(nearby_obj_list));

	// 特殊技能1，全队回血
	if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_1))
	{
		auto delever = m_role->GetId();
		auto product_method = 0;
		auto product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_SPECIAL_SKILL;
		auto buff_type = EBT_DROP_BLOOD;
		auto product_level = 1;
		auto count = m_greate_soldier->GetBianshenRemainingTime();

		// 给队友加
		for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			Role *tmp_role = member_list[i];
			if (tmp_role)
			{
				auto add_hp = 0.05 * tmp_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
				EffectInterval *effect = new EffectInterval(delever, product_id, buff_type, product_level, product_method);
				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect->SetParam(1000, count, (int)add_hp, delever);
				tmp_role->AddEffect(effect);
			}
		}

		// 给自己加
		{
			auto add_hp = 0.05 * m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
			EffectInterval *effect = new EffectInterval(delever, product_id, buff_type, product_level, product_method);
			effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
			effect->SetParam(1000, count, (int)add_hp, delever);
			m_role->AddEffect(effect);
		}
	}

	// 特殊技能2，免疫所有控制技能
	if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_2))
	{
		auto delever = m_role->GetId();
		auto product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_SPECIAL_SKILL;
		auto effect_time = m_greate_soldier->GetBianshenRemainingTime() * 1000;
		auto buff_type = EBT_SUPER_MIANYI;
		auto product_level = 1;

		EffectSpecialState *effect_buff = new EffectSpecialState(delever, product_id, effect_time, buff_type, product_level);
		m_role->AddEffect(effect_buff);
	}

	// 特殊技能3，晕眩周围敌人
	if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_3) || 
		IS_BIT_SET(m_old_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_3))
	{
		for (int i = 0; i < nearby_obj_count; ++i)
		{
			auto chara = dynamic_cast<Character*>(scene->GetObj(nearby_obj_list[i]));
			if (chara && m_role->IsEnemy(chara))
			{
				auto delever = m_role->GetId();
				auto product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_SPECIAL_SKILL;
				auto effect_time = 2000;
				auto buff_type = EBT_XUANYUN;
				auto product_level = 1;

				auto special_effect = new EffectSpecialState(delever, product_id, effect_time, buff_type, product_level);
				chara->AddEffect(special_effect);
			}
		}
	}

	// 特殊技能4：回复队友生命
	if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_4))
	{
		const double recover_percent = 0.5;

		// 给队友加
		for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			Role *tmp_role = member_list[i];
			if (tmp_role && tmp_role->IsAlive())
			{
				int add_hp = (int)(recover_percent * tmp_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP));
				tmp_role->ChangeHp(&add_hp, true);
			}
		}

		// 给自己加
		{
			if (m_role->IsAlive())
			{
				int add_hp = (int)(recover_percent * m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP));
				m_role->ChangeHp(&add_hp, true);
			}
		}
	}
	
	// 特殊技能5：变身时对周围玩家造成伤害
	if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_5))
	{
		int hurt = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * 3;

		for (int i = 0; i < nearby_obj_count; ++i)
		{
			auto chara = dynamic_cast<Character*>(scene->GetObj(nearby_obj_list[i]));
			if (chara && chara->GetObjType() == Obj::OBJ_TYPE_ROLE && m_role->IsEnemy(chara))
			{
				EffectOnce *effect = new EffectOnce(m_role->GetId(), 0, -hurt, EffectBase::FIGHT_TYPE_NORMAL);
				chara->AddEffect(effect);
			}
		}
	}

	// 特殊技能6：自身伤害降低
	if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_6))
	{
		auto delever = m_role->GetId();
		auto product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_SPECIAL_SKILL;
		auto effect_time = m_greate_soldier->GetBianshenRemainingTime() * 1000;
		auto product_level = 1;

		int dec_percent = 5000;	// 万分比

		EffectDecHurt *effect_dechurt = new EffectDecHurt(delever, product_id, effect_time, product_level);
		effect_dechurt->SetDecPercent(dec_percent);
		m_role->AddEffect(effect_dechurt);
	}

	//// 特殊技能7：全队额外暴击率增加
	//if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_7))
	//{
	//	ObjID deliverer = m_role->GetId();
	//	int product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_SPECIAL_SKILL;
	//	int product_method = EffectBase::PRODUCT_METHOD_PER_BAOJI;
	//	auto effect_time = m_greate_soldier->GetBianshenRemainingTime() * 1000;
	//	int product_level = 1;

	//	const int add_value = 2000;

	//	// 给队友加
	//	for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
	//	{
	//		Role *tmp_role = member_list[i];
	//		if (tmp_role)
	//		{
	//			EffectBuff *buff = new EffectBuff(deliverer, product_id, effect_time, product_level, product_method);
	//			buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_BAOJI, add_value);
	//			buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
	//			buff->SetSave(false);
	//			tmp_role->AddEffect(buff);
	//		}
	//	}

	//	// 给自己加
	//	{
	//		EffectBuff *buff = new EffectBuff(deliverer, product_id, effect_time, product_level, product_method);
	//		buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_BAOJI, add_value);
	//		buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
	//		buff->SetSave(false);
	//		m_role->AddEffect(buff);
	//	}
	//}

	//// 特殊技能8：全队额外闪避率增加
	//if (IS_BIT_SET(m_special_skill_flag, GREATE_SOLDIER_SPECIAL_SKILL_TYPE_8))
	//{
	//	ObjID deliverer = m_role->GetId();
	//	int product_id = EffectBase::PRODUCT_ID_GREATE_SOLDIER_SPECIAL_SKILL;
	//	int product_method = EffectBase::PRODUCT_METHOD_PER_SHANBI;
	//	auto effect_time = m_greate_soldier->GetBianshenRemainingTime() * 1000;
	//	int product_level = 1;

	//	const int add_value = 2000;

	//	// 给队友加
	//	for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
	//	{
	//		Role *tmp_role = member_list[i];
	//		if (tmp_role)
	//		{
	//			EffectBuff *buff = new EffectBuff(deliverer, product_id, effect_time, product_level, product_method);
	//			buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_SHANBI, add_value);
	//			buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
	//			buff->SetSave(false);
	//			tmp_role->AddEffect(buff);
	//		}
	//	}

	//	// 给自己加
	//	{
	//		EffectBuff *buff = new EffectBuff(deliverer, product_id, effect_time, product_level, product_method);
	//		buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_SHANBI, add_value);
	//		buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
	//		buff->SetSave(false);
	//		m_role->AddEffect(buff);
	//	}
	//}
}