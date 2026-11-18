#include "mojieskill.hpp"
#include "config/logicconfigmanager.hpp"
#include "obj/character/role.h"
#include "servercommon/commondata.hpp"
#include "skill/skillbase.hpp"
#include "engineadapter.h"
#include "obj/character/monster.h"
#include "scene/scene.h"
#include "effect/skilleffect/effectmovespeed.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"

MojieSkill::MojieSkill() : m_role(nullptr), m_next_update_time(0)
{
	memset(m_next_perfrom_skill_time, 0, sizeof(m_next_perfrom_skill_time));
}

MojieSkill::~MojieSkill()
{

}

void MojieSkill::CheckActiveSkill(int pata_layer)
{
	LOGIC_CONFIG->GetMojieSkillConfig().SetActiveSkillFlag(m_role->GetCommonDataParam()->mojie_skill_active_flag, pata_layer);
}

bool MojieSkill::CanPerfromSkill(unsigned int now_sec, int skill_id)
{
	if (skill_id < 0 || skill_id >= MojieSkillConfig::MOJIE_SKILL_COUNT)
	{
		return false;
	}

	return IsActiveSkill(skill_id) && now_sec > m_next_perfrom_skill_time[skill_id];
}

bool MojieSkill::IsActiveSkill(int skill_id)
{
	if (skill_id < 0 || skill_id >= MojieSkillConfig::MOJIE_SKILL_COUNT)
	{
		return false;
	}

	unsigned int flag = m_role->GetCommonDataParam()->mojie_skill_active_flag;
	return 0 != (flag & (1 << skill_id));
}

void MojieSkill::Update(unsigned int now_sec, unsigned int interval)
{
	// 每秒检查一次，减轻负担
	if (m_next_update_time >= 1000)
	{
		//技能0，每param_0秒回复玩家param_1%的生命
		if (CanPerfromSkill(now_sec, SKILL_ID_0) && m_role->IsAlive())
		{
			const MojieSkillCfg *skill_cfg_0 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_0);
			if (nullptr != skill_cfg_0)
			{
				m_next_perfrom_skill_time[SKILL_ID_0] = now_sec + skill_cfg_0->param_list[MojieSkillCfg::SKILL_PARAM_0];

				Attribute now_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
				Attribute max_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);

				Attribute add_hp = static_cast<Attribute>(max_hp * (skill_cfg_0->param_list[MojieSkillCfg::SKILL_PARAM_1] * 100 * SKILL_ATTR_PER));
				if (now_hp + add_hp > max_hp)
				{
					add_hp = max_hp - now_hp;
				}

				if (add_hp > 0)
				{
					m_role->ChangeHp(&add_hp, true);
				}
			}
		}

		//技能7，每param_0秒解除身上的异常状态
		if (CanPerfromSkill(now_sec, SKILL_ID_7) && m_role->IsAlive())
		{
			const MojieSkillCfg *skill_cfg_7 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_7);
			if (nullptr != skill_cfg_7)
			{
				m_next_perfrom_skill_time[SKILL_ID_7] = now_sec + skill_cfg_7->param_list[MojieSkillCfg::SKILL_PARAM_0];

				m_role->ClearAllDeBuffEffect();
			}
		}

		m_next_update_time = 0;
	}
	else
	{
		m_next_update_time += interval;
	}
}

void MojieSkill::OnHurtOther(Character *target, int &injure)
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	//技能1，攻击时param_0%的概率触发会心伤害，本次伤害为param_1%，触发CD为param_2秒
	if (CanPerfromSkill(now_sec, SKILL_ID_1))
	{
		const MojieSkillCfg *skill_cfg_1 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_1);
		if (nullptr != skill_cfg_1)
		{
			if (RandomNum(0, 100) < skill_cfg_1->param_list[MojieSkillCfg::SKILL_PARAM_0])
			{
				m_next_perfrom_skill_time[SKILL_ID_1] = now_sec + skill_cfg_1->param_list[MojieSkillCfg::SKILL_PARAM_2];

				int add_hurt_per = skill_cfg_1->param_list[MojieSkillCfg::SKILL_PARAM_1];

				if (IsActiveSkill(SKILL_ID_6))
				{
					//技能6，会心伤害额外增加param_0%
					const MojieSkillCfg *skill_cfg_6 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_6);
					if (nullptr != skill_cfg_6)
					{
						add_hurt_per += skill_cfg_6->param_list[MojieSkillCfg::SKILL_PARAM_0];
					}
				}

				injure = static_cast<int>(injure * (add_hurt_per * 100 * SKILL_ATTR_PER));
			}
		}
	}
	
	//技能4，攻击时param_0%概率使敌人减少param_1%的速度，持续param_2秒，内置CDparam_3秒
	if (CanPerfromSkill(now_sec, SKILL_ID_4))
	{
		const MojieSkillCfg *skill_cfg_4 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_4);
		if (nullptr != skill_cfg_4)
		{
			if (RandomNum(0, 100) < skill_cfg_4->param_list[MojieSkillCfg::SKILL_PARAM_0])
			{
				m_next_perfrom_skill_time[SKILL_ID_4] = now_sec + skill_cfg_4->param_list[MojieSkillCfg::SKILL_PARAM_3];

				int value = static_cast<int>(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED) *
					(skill_cfg_4->param_list[MojieSkillCfg::SKILL_PARAM_1] * (100 * ROLE_ATTR_PER)));

				int buff_time_ms = skill_cfg_4->param_list[MojieSkillCfg::SKILL_PARAM_2] * 1000;

				EffectMoveSpeed *effect_speed = new EffectMoveSpeed(m_role->GetId(), EffectBase::PRODUCT_ID_MOJIE_SKILL, 
					buff_time_ms, EBT_CHIHUAN, 1, EffectBase::PRODUCT_METHOD_SKILL);

				effect_speed->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect_speed->SetMoveSpeed(-value, -skill_cfg_4->param_list[MojieSkillCfg::SKILL_PARAM_1] * 100);
				effect_speed->SetClientEffectType(EffectBase::ECT_SKILL_DEC_SPEED);

				target->AddEffect(effect_speed);
			}
		}
	}
	
	//技能5，攻击的时候param_0%概率触发眩晕，持续param_1秒，内置CD param_2秒
	if (CanPerfromSkill(now_sec, SKILL_ID_5))
	{
		const MojieSkillCfg *skill_cfg_5 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_5);
		if (nullptr != skill_cfg_5)
		{
			if (RandomNum(0, 100) < skill_cfg_5->param_list[MojieSkillCfg::SKILL_PARAM_0])
			{
				m_next_perfrom_skill_time[SKILL_ID_5] = now_sec + skill_cfg_5->param_list[MojieSkillCfg::SKILL_PARAM_2];

				int buff_time_ms = skill_cfg_5->param_list[MojieSkillCfg::SKILL_PARAM_1] * 1000;

				EffectSpecialState *effect_yun = new EffectSpecialState(m_role->GetId(), EffectBase::PRODUCT_ID_MOJIE_SKILL, 
					buff_time_ms, EBT_XUANYUN, 1, EffectBase::PRODUCT_METHOD_SKILL);

				effect_yun->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_1);
				effect_yun->SetClientEffectType(EffectBase::ECT_SKILL_XUANYUN);

				target->AddEffect(effect_yun);
			}
		}
	}

}

void MojieSkill::OnHurtBoss(Character *target, int &injure)
{
	//技能3，对野外BOSS伤害增加param_0%
	if (nullptr != target && Obj::OBJ_TYPE_MONSTER == target->GetObjType() && Scene::IsStaticScene(m_role->GetScene()->GetSceneType()))
	{
		Monster *monster = static_cast<Monster *>(target);
		if (MonsterInitParam::MONSTER_TYPE_BOSS == monster->GetMonsterType())
		{
			if (IsActiveSkill(SKILL_ID_3))
			{
				const MojieSkillCfg *skill_cfg_3 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_3);
				if (nullptr != skill_cfg_3)
				{
					injure += static_cast<int>(injure * (skill_cfg_3->param_list[MojieSkillCfg::SKILL_PARAM_0] * 100 * SKILL_ATTR_PER));
				}
			}
		}
	}
}

void MojieSkill::OnAttackCalcHurt(ObjID attacker, int &delta_hp, int fight_type)
{
	int temp_delta_hp = delta_hp;

	//技能2，受到怪物伤害减少param_0%，受到角色伤害减少param_1%
	if (IsActiveSkill(SKILL_ID_2))
	{
		const MojieSkillCfg *skill_cfg_2 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_2);
		if (nullptr != skill_cfg_2)
		{
			Obj *obj = m_role->GetScene()->GetObj(attacker);
			if (nullptr != obj)
			{
				if (Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
				{
					temp_delta_hp -= static_cast<int>(delta_hp * (skill_cfg_2->param_list[MojieSkillCfg::SKILL_PARAM_0] * 100 * SKILL_ATTR_PER));
				}
				else if (Obj::OBJ_TYPE_ROLE == obj->GetObjType())
				{
					temp_delta_hp -= static_cast<int>(delta_hp * (skill_cfg_2->param_list[MojieSkillCfg::SKILL_PARAM_1] * 100 * SKILL_ATTR_PER));
				}
			}
		}
	}
	
	//技能8，受到暴击伤害减少param_0%
	if (IsActiveSkill(SKILL_ID_8) && EffectBase::FIGHT_TYPE_BAOJI == fight_type)
	{
		const MojieSkillCfg *skill_cfg_8 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_8);
		if (nullptr != skill_cfg_8)
		{
			temp_delta_hp -= static_cast<int>(delta_hp * (skill_cfg_8->param_list[MojieSkillCfg::SKILL_PARAM_0] * 100 * SKILL_ATTR_PER));
		}
	}

	delta_hp = temp_delta_hp;
}

void MojieSkill::CheckAddDecControlBuffTimeBuff(EffectBase *effect)
{
	//技能9，受到控制效果后的param_0秒内，再受到其他控制效果，效果时间减少param_1%...这里增加一个buff
	if (IsActiveSkill(SKILL_ID_9))
	{
		const MojieSkillCfg *skill_cfg_9 = LOGIC_CONFIG->GetMojieSkillConfig().GetSkillCfg(SKILL_ID_9);
		if (nullptr != skill_cfg_9)
		{
			if (nullptr != effect && EffectList::IsControlBuffType(effect->GetProductMethod()) && EffectList::CanClearByFuncClearAllDeBuffEffect(effect))
			{
				int buff_time_ms = skill_cfg_9->param_list[MojieSkillCfg::SKILL_PARAM_0] * 1000;

				EffectSpecialState *effect = new EffectSpecialState(m_role->GetId(), EffectBase::PRODUCT_ID_MOJIE_SKILL,
					buff_time_ms, EBT_DEC_CONTROL_BUFF_TIME, 1, EffectBase::PRODUCT_METHOD_SKILL);

				effect->SetClientEffectType(EffectBase::ECT_MOJIE_SKILL_9);
				effect->SetMergeRule(EffectBase::MERGE_RULE_IGNORE);
				effect->SetParam(skill_cfg_9->param_list[MojieSkillCfg::SKILL_PARAM_1] * 1000);			//客户端需求，必须乘以1000，后面使用的时候再除回来

				m_role->AddEffect(effect);
			}
		}
	}
}

void MojieSkill::CheckDecControlBuffTime(EffectBase *effect)
{
	//技能9，受到控制效果后的param_0秒内，再受到其他控制效果，效果时间减少param_1%...这里正式把buff时间减少
	EffectBase *dec_effect = m_role->GetEffectList()->FindEffectByType(EffectBase::EFFECT_TYPE_SPECIAL_STATE, EBT_DEC_CONTROL_BUFF_TIME);
	if (nullptr != dec_effect)	//存在buff
	{
		EffectSpecialState *special_effect = static_cast<EffectSpecialState *>(dec_effect);

		int dec_per = special_effect->GetParam();

		if (nullptr != effect && EffectList::IsControlBuffType(effect->GetBuffType()) && EffectList::CanClearByFuncClearAllDeBuffEffect(effect))
		{
			int left_time_ms = effect->GetLeftTimeMS();
			left_time_ms -= static_cast<int>(left_time_ms * (dec_per / 10 * SKILL_ATTR_PER));

			effect->SetLeftTimeMS(left_time_ms);
		}
	}
}

void MojieSkill::GmResetActiveFlag(int skill_id)
{
	unsigned int &flag = m_role->GetCommonDataParam()->mojie_skill_active_flag;
	if (skill_id < 0 || skill_id >= MojieSkillConfig::MOJIE_SKILL_COUNT)
	{
		return;
	}

	if (0 != (flag & (1 << skill_id)))
	{
		flag &= ~(1 << skill_id);
	}
	else
	{
		flag |= (1 << skill_id);
	}
}
