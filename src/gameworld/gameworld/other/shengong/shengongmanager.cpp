#include "shengongmanager.hpp"
#include "gamelog.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "protocal/msgshengong.hpp"
#include "scene/scene.h"
#include "shengongconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/joinlimitconfig.hpp"
#include "config/shuxingdanconfig.hpp"
#include "servercommon/vipdef.hpp"
#include "other/shengong/shengongfunction.hpp"
#include "globalconfig/globalconfig.h"
#include "serverlogic.h"
#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "task/taskrecorder.h"
#include "other/capability/capability.hpp"
#include "other/xunzhang/xunzhangmanager.hpp"
#include "other/chinesezodiac/chinesezodiac.hpp"
#include "other/imgfuling/imgfuling.hpp"
#include "servercommon/imgfulingdef.hpp"
#include "gameworld/config/sharedconfig/sharedconfig.h"
#include "other/dressingroom/dressingroomconfig.hpp"
#include "other/dressingroom/dressingroommgr.hpp"
#include "other/jinjiesys/jinjiesysfunchelper.hpp"
#include "other/jinjiesysreward/jinjiesysrewardmgr.hpp"

ShengongManager::ShengongManager()
: m_role(NULL),m_other_capability(0)
{
}

ShengongManager::~ShengongManager()
{

}

void ShengongManager::Init(Role *role, const ShengongParam &shengong_param)
{
	m_role = role;
	m_shengong_param = shengong_param;

	if (!m_shengong_param.IsShengongActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_SHENGONG);
		if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id) || m_role->GetLevel() >= fun_open_cfg->role_level)
			{
				ShengongFunction::ActiveShengong(m_role, false);
			}
		}
	}
}

void ShengongManager::GetOtherInitParam(ShengongParam *param)
{
	*param = m_shengong_param;
}

void ShengongManager::GetRoleAppearance(RoleAppearance *appearance)
{
	if (NULL != appearance)
	{
		appearance->shengong_used_imageid = m_shengong_param.used_imageid;
	}
}

void ShengongManager::OnRoleLevelChange(int level)
{
	m_shengong_param.level = level;

	if (m_shengong_param.IsShengongActived())
	{
		this->SendShengongInfo();
	}
}

void ShengongManager::Update(time_t now_second)
{
 	if (0 != m_shengong_param.clear_upgrade_time && now_second > m_shengong_param.clear_upgrade_time)
 	{
 		m_shengong_param.grade_bless_val = 0;
 		m_shengong_param.clear_upgrade_time = 0;
 		this->SendShengongInfo();
 	}
}

void ShengongManager::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		return;
	}

	if (!m_shengong_param.IsShengongActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_SHENGONG);
		if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetLevel() >= fun_open_cfg->role_level && m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id))
			{
				ShengongFunction::ActiveShengong(m_role);
			}
		}
	}
}

// 对敌人的技能特效
void ShengongManager::OnHurtOther(Character *target, int skill_id, int &injure, int target_index, int &passive_flag)
{
	if(NULL == target)
	{
		return;
	}

	unsigned long long now_time_ms = ServerLogic::GetInstServerLogic()->GetLocalTimeMs();

	// 光剑
	static const int SKILL_ID1 = 1;
	UNSTD_STATIC_CHECK(ShengongParam::SKILL_COUNT > SKILL_ID1);
	if (m_shengong_param.skill_level_list[SKILL_ID1] > 0)
	{
		const ShengongSkillConifg *skill_cfg = LOGIC_CONFIG->GetShengongConfig().GetSkillCfg(SKILL_ID1, m_shengong_param.skill_level_list[SKILL_ID1]);
		if (NULL != skill_cfg)
		{
			if (now_time_ms > m_shengong_param.skill_last_colddown_time[SKILL_ID1] || target_index > 0)
			{
				if (0 == target_index)
				{
					m_shengong_param.skill_last_colddown_time[SKILL_ID1] = now_time_ms + skill_cfg->param_c;
				}
				
				if (target_index < skill_cfg->param_a)
				{
					passive_flag |= (1 << EffectBase::PASSIVE_FLAG_SHENGONG_GUANGJIAN);
					injure += (int)(m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FUJIA_SHANGHAI) * (skill_cfg->param_b * ROLE_ATTR_PER));
				}
			}
		}
	}
	

	// 诛魔
	static const int SKILL_ID2 = 2;
	UNSTD_STATIC_CHECK(ShengongParam::SKILL_COUNT > SKILL_ID2);
	if (m_shengong_param.skill_level_list[SKILL_ID2] > 0 && now_time_ms > m_shengong_param.skill_last_colddown_time[SKILL_ID2])
	{
		const ShengongSkillConifg *skill_cfg = LOGIC_CONFIG->GetShengongConfig().GetSkillCfg(SKILL_ID2, m_shengong_param.skill_level_list[SKILL_ID2]);
		if (NULL != skill_cfg)
		{
			if (Obj::OBJ_TYPE_MONSTER == target->GetObjType())
			{
				if (rand() % 10000 < skill_cfg->param_a)
				{
					m_shengong_param.skill_last_colddown_time[SKILL_ID2] = now_time_ms + skill_cfg->param_c;
					passive_flag |= (1 << EffectBase::PASSIVE_FLAG_SHENGONG_ZHUMO);

					EffectBuff *effect_buff = new EffectBuff(m_role->GetId(), 2, skill_cfg->param_b, 1);
					effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
					int value = (int)(m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FUJIA_SHANGHAI) * (skill_cfg->param_d * ROLE_ATTR_PER));
					effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FUJIA_SHANGHAI, value, skill_cfg->param_d);
					effect_buff->SetClientEffectType(EffectBase::ECT_UPGRADE_SHENGONG_ZHUMO);
					m_role->AddEffect(effect_buff);

					EffectSpecialState *effect_state = new EffectSpecialState(m_role->GetId(), 2, skill_cfg->param_b, EBT_SHENGGONG_ZHUMO, 1);
					effect_state->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
					m_role->AddEffect(effect_state);
				}
			}
		}
	}

	// 必杀
	static const int SKILL_ID3 = 3;
	UNSTD_STATIC_CHECK(ShengongParam::SKILL_COUNT > SKILL_ID3);
	if (m_shengong_param.skill_level_list[SKILL_ID3] > 0)
	{
		const ShengongSkillConifg *skill_cfg = LOGIC_CONFIG->GetShengongConfig().GetSkillCfg(SKILL_ID3, m_shengong_param.skill_level_list[SKILL_ID3]);
		if (NULL != skill_cfg)
		{
			int current_hp = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
			int max_hp = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
			if (current_hp < max_hp * (skill_cfg->param_a * ROLE_ATTR_PER))
			{
				injure +=  (int)(m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FUJIA_SHANGHAI) * (skill_cfg->param_b * ROLE_ATTR_PER));
			}
		}
	}
}

void ShengongManager::SendShengongInfo()
{
	Protocol::SCShengongInfo mi;
	mi.star_level = m_shengong_param.star_level;
	mi.shengong_level = m_shengong_param.level;
	mi.grade = m_shengong_param.grade;
	mi.grade_bless_val = m_shengong_param.grade_bless_val;
	mi.clear_upgrade_time = m_shengong_param.clear_upgrade_time;
	mi.used_imageid = m_shengong_param.used_imageid;
	mi.active_image_flag = m_shengong_param.active_image_flag;
	mi.shuxingdan_count = m_shengong_param.shuxingdan_count;
	mi.chengzhangdan_count = m_shengong_param.chengzhangdan_count;
	mi.active_special_image_flag = m_shengong_param.active_special_image_flag;
	mi.equip_skill_level = m_shengong_param.equip_skill_level;
	memcpy(mi.equip_level_list, m_shengong_param.equip_level_list, sizeof(mi.equip_level_list));
	memcpy(mi.skill_level_list, m_shengong_param.skill_level_list, sizeof(mi.skill_level_list));
	memcpy(mi.special_img_grade_list, m_shengong_param.special_img_grade_list, sizeof(mi.special_img_grade_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mi, sizeof(mi));
}

int ShengongManager::GetShengongAppeID()
{
	return m_shengong_param.used_imageid;
}

bool ShengongManager::ActiveImage(int imageid, bool recalc)
{
	if (imageid <= 0 || imageid >= ShengongParam::MAX_IMAGE_ID) return false;

	m_shengong_param.ActiveImage(imageid);

	if (recalc)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENGONG);
	}

	return true;
}

bool ShengongManager::UseImage(int imageid)
{
	if (imageid < SPECIAL_IMG_START_ID)
	{
		if (!m_shengong_param.IsImageActive(imageid))
		{
			m_role->NoticeNum(errornum::EN_SHENGONG_IMG_NOT_ACTIVE);
			return false;
		}
	}
	else
	{
		if (!m_shengong_param.IsSpecialImageActive(imageid - SPECIAL_IMG_START_ID))
		{
			m_role->NoticeNum(errornum::EN_SHENGONG_IMG_NOT_ACTIVE);
			return false;
		}
	}

	m_shengong_param.used_imageid = imageid;

	m_role->RefreshApperance(true);

	this->SendShengongInfo();

	return true;
}

bool ShengongManager::UnUseImage(int imageid)
{
	if (imageid != m_shengong_param.used_imageid)
	{
		return false;
	}

	m_shengong_param.used_imageid = 0;

	m_role->RefreshApperance(true);

	this->SendShengongInfo();

	return true;
}

bool ShengongManager::ActiveSpecialImage(int imageid, bool is_notify)
{
	if (0 != (m_shengong_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SPECIAL_IMG_ALREADY_ACTIVE);
		}

		return false;
	}

	const ShengongSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetShengongConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	m_shengong_param.active_special_image_flag |= (LL_ONE_BIT << imageid);
	m_role->GetImgFuling()->OnPutOnImg(JINGJIE_TYPE_SHENGONG, imageid);
	++m_shengong_param.special_img_grade_list[imageid];
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENGONG);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_SHENGONG, imageid, true);
	JinjiesysFuncHelper::Instance().OnActiveSpecialImg(m_role, JINJIE_TYPE_SHENGONG, imageid);
	this->UseImage(SPECIAL_IMG_START_ID + imageid);

	return true;
}

bool ShengongManager::UnActiveSpecialImage(int imageid)
{
	if (0 == (m_shengong_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		return false;
	}

	const ShengongSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetShengongConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	unsigned long long temp_flag = ~(LL_ONE_BIT << imageid);
	m_shengong_param.active_special_image_flag &= temp_flag;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENGONG);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_SHENGONG, imageid, false);

	if (this->UnUseImage(SPECIAL_IMG_START_ID + imageid))
	{
		this->UseImage(1); //默认再给一个
	}

	return true;
}

void ShengongManager::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		double rate = 0.0;						// 属性加成万分比

		CharIntAttrs other_per_add_attr;

		{
			// 等级加成
			const ShengongLevelConfig *level_cfg = LOGIC_CONFIG->GetShengongConfig().GetLevelConfig(m_shengong_param.level);
			if (NULL != level_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += level_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += level_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += level_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += level_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += level_cfg->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += level_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += level_cfg->jianren;
			}
		}

		{
			// 阶数加成  
			const ShengongGradeConfig * grade_config = LOGIC_CONFIG->GetShengongConfig().GetGradeConfig(m_shengong_param.grade);
			if (NULL != grade_config)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += grade_config->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += grade_config->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += grade_config->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += grade_config->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += grade_config->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += grade_config->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += grade_config->jianren;

				// 祝福值加成
				if (m_shengong_param.grade_bless_val > 0)
				{
					const ShengongGradeConfig * next_grade_config = LOGIC_CONFIG->GetShengongConfig().GetGradeConfig(m_shengong_param.grade + 1);
					const ShengongGradeConfig * curr_grade_cfg = LOGIC_CONFIG->GetShengongConfig().GetGradeConfig(m_shengong_param.grade);
					if (NULL != next_grade_config && NULL != curr_grade_cfg)
					{
						double rate = (((double)m_shengong_param.grade_bless_val) / curr_grade_cfg->bless_val_limit) * (next_grade_config->bless_addition * ROLE_ATTR_PER);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)((next_grade_config->maxhp - grade_config->maxhp) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)((next_grade_config->gongji - grade_config->gongji) * rate);
					}
				}
			}

			// 特殊形象万分比
			int special_img_per_add = JinjieSysRewardMgr::Instance().GetJinjieSpecialImgExtraAddPer(m_role, JINJIE_TYPE_SHENGONG);
			if (special_img_per_add > 0)
			{
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * ROLE_ATTR_PER * special_img_per_add);
			}
		}

		//{
		//	// 星级加成  
		//	const ShengongUpStarExpCfg * star_level_config = LOGIC_CONFIG->GetShengongConfig().GetUpStarExpCfg(m_shengong_param.star_level);
		//	if (NULL != star_level_config) 
		//	{
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += star_level_config->maxhp;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += star_level_config->gongji;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += star_level_config->fangyu;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += star_level_config->mingzhong;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += star_level_config->shanbi;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += star_level_config->baoji;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += star_level_config->jianren;
		//	}
		//}

		{
			// 装备加成
			int active_equip_grade = LOGIC_CONFIG->GetShengongConfig().GetActiveEquipGrade();
			if (active_equip_grade <= m_shengong_param.grade)
			{
				for (int i = 0; i < ShengongParam::EQUIP_COUNT; ++i)
				{
					const ShengongEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetShengongConfig().GetOldEquipCfg(i);

					if (NULL != old_equip_cfg)
					{
						int level = m_shengong_param.old_equip_level_list[i];
						if (level >= 0 && level < old_equip_cfg->max_level)
						{
							rate += old_equip_cfg->equip_level_cfg_list[level].add_percent;
						}
					}
				}
				for (int i = 0; i < ShengongParam::EQUIP_COUNT; ++i)
				{
					const ShengongEquipConifg *equip_cfg = LOGIC_CONFIG->GetShengongConfig().GetEquipCfg(i);

					if (NULL != equip_cfg)
					{
						int level = m_shengong_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							rate += equip_cfg->equip_level_cfg_list[level].add_percent;
						}
					}
				}
			}

			{
				// 勋章加成
				rate += m_role->GetXunZhangManager()->GetShengongAddPer();

				// 星座星魂加成
				int xinhun_add_per = 0;
				m_role->GetChineseZodiac()->GetXingHunTotalAddPer(NULL, NULL, NULL, &xinhun_add_per, NULL, NULL, NULL);
				rate += xinhun_add_per;

				// 成长丹加成，只对阶数和等级属性有效
				// 			if (m_shengong_param.chengzhangdan_count > 0)
				// 			{
				// 				int percent = LOGIC_CONFIG->GetShengongConfig().GetChengZhangDanPercent() * m_shengong_param.chengzhangdan_count;
				// 				if (percent > 0)
				// 				{
				// 					rate += percent;
				// 				}
				// 			}
			}

			rate *= ROLE_ATTR_PER;
			if (rate > 0)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * rate);
			}

			if (active_equip_grade <= m_shengong_param.grade)
			{
				for (int i = 0; i < ShengongParam::EQUIP_COUNT; ++i)
				{
					const ShengongEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetShengongConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_shengong_param.old_equip_level_list[i];
						if (level >= 0 && level < old_equip_cfg->max_level)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += old_equip_cfg->equip_level_cfg_list[level].maxhp;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += old_equip_cfg->equip_level_cfg_list[level].gongji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += old_equip_cfg->equip_level_cfg_list[level].fangyu;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += old_equip_cfg->equip_level_cfg_list[level].mingzhong;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += old_equip_cfg->equip_level_cfg_list[level].shanbi;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += old_equip_cfg->equip_level_cfg_list[level].baoji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += old_equip_cfg->equip_level_cfg_list[level].jianren;
						}
					}
				}
				for (int i = 0; i < ShengongParam::EQUIP_COUNT; ++i)
				{
					const ShengongEquipConifg *equip_cfg = LOGIC_CONFIG->GetShengongConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_shengong_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += equip_cfg->equip_level_cfg_list[level].maxhp;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += equip_cfg->equip_level_cfg_list[level].gongji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += equip_cfg->equip_level_cfg_list[level].fangyu;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += equip_cfg->equip_level_cfg_list[level].mingzhong;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += equip_cfg->equip_level_cfg_list[level].shanbi;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += equip_cfg->equip_level_cfg_list[level].baoji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += equip_cfg->equip_level_cfg_list[level].jianren;
						}
					}
				}
			}
		}

		{
			// 特殊形象
			for (int i = 0; i <= ShengongParam::MAX_SPECIAL_IMAGE_ID; ++i)
			{
				if (0 != (m_shengong_param.active_special_image_flag & (LL_ONE_BIT << i)))
				{
					// 特殊形象进阶
					const int grade = m_shengong_param.special_img_grade_list[i];

					const ShengongSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetShengongConfig().GetSpecialImgUpgradeCfg(i, grade);
					if (NULL != upgrade_cfg)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += upgrade_cfg->maxhp;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += upgrade_cfg->gongji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += upgrade_cfg->fangyu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += upgrade_cfg->mingzhong;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += upgrade_cfg->shanbi;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += upgrade_cfg->baoji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += upgrade_cfg->jianren;
					}
				}
			}
		}

		{
			// 属性丹
			if (m_shengong_param.shuxingdan_count > 0)
			{
				const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_SHENGONG, 0);
				if (NULL != cfg_item)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * m_shengong_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * m_shengong_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * m_shengong_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * m_shengong_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * m_shengong_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * m_shengong_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * m_shengong_param.shuxingdan_count;
				}
			}
		}

		{
			// 技能属性
			for (int i = 0; i < ShengongParam::SKILL_COUNT; i++)
			{
				if (m_shengong_param.skill_level_list[i] > 0)
				{
					const ShengongSkillConifg *skill_cfg = LOGIC_CONFIG->GetShengongConfig().GetSkillCfg(i, m_shengong_param.skill_level_list[i]);
					if (NULL != skill_cfg)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += skill_cfg->maxhp;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += skill_cfg->gongji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += skill_cfg->fangyu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += skill_cfg->mingzhong;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += skill_cfg->shanbi;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += skill_cfg->baoji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += skill_cfg->jianren;
						m_other_capability += skill_cfg->capability;
					}
				}
			}
		}

		// 阶数百分比加成
		{
			const ShengongOtherConfig &other_cfg = LOGIC_CONFIG->GetShengongConfig().GetOtherCfg();
			if (m_shengong_param.grade >= other_cfg.extra_attrs_per_grade && other_cfg.extra_attrs_per > 0)
			{
				for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_BEGIN; i < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAX; ++i)
				{
					m_attrs_add.m_attrs[i] += static_cast<Attribute>(m_attrs_add.m_attrs[i] * ROLE_ATTR_PER * other_cfg.extra_attrs_per);
				}
			}
		}

		// 其他百分比属性加成，与上面的全属性加成加算
		{
			m_attrs_add.AddAttrs(&other_per_add_attr);
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_SHENGONG, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_SHENGONG, m_other_capability);

	//策划需求，神弓的战力算入女神战力中
	m_role->GetCapability()->SetCap(CAPABILITY_TYPE_XIANNV, m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_XIANNV) + m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENGONG));

	m_shengong_param.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENGONG);

	base_add.Add(m_attrs_add.m_attrs);
}

ShengongParam * ShengongManager::GetShengongParam()
{
	return &m_shengong_param;
}

void ShengongManager::PrintShengong(const char *reason, int param1, int param2, int param3, int param4, int param5)
{
	UNSTD_STATIC_CHECK(4 == ShengongParam::EQUIP_COUNT);
	UNSTD_STATIC_CHECK(4 == ShengongParam::SKILL_COUNT);

	gamelog::g_log_shengong.printf(LL_INFO, "Shengong role(%d,%s) %s(%d,%d,%d,%d,%d) "
		"level:%d, grade:%d,%d, used_imageid:%d shuxingdan_count:%d chengzhangdan_count:%d, image_flag:%d, special_image_flag:%d"
		"equip_info_list:%d, %d, %d, %d"
		"skill_level_list:%d, %d, %d, %d",
		m_role->GetUID(), m_role->GetName(),
		reason, param1, param2, param3, param4, param5,
		(int)m_shengong_param.level,
		(int)m_shengong_param.grade, (int)m_shengong_param.grade_bless_val,
		(int)m_shengong_param.used_imageid,
		(int)m_shengong_param.shuxingdan_count, (int)m_shengong_param.chengzhangdan_count,
		(int)m_shengong_param.active_image_flag, (int)m_shengong_param.active_special_image_flag,
		(int)m_shengong_param.equip_level_list[0], (int)m_shengong_param.equip_level_list[1],
		(int)m_shengong_param.equip_level_list[2], (int)m_shengong_param.equip_level_list[3],
		(int)m_shengong_param.skill_level_list[0], (int)m_shengong_param.skill_level_list[1], (int)m_shengong_param.skill_level_list[2], (int)m_shengong_param.skill_level_list[3]);
}

void ShengongManager::OnCompleteTask(TaskID task_id)
{
	if (m_shengong_param.IsShengongActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_SHENGONG);

	if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day && fun_open_cfg->task_id == task_id)
	{
		ShengongFunction::ActiveShengong(m_role);
	}
}

void ShengongManager::OnRoleUpLevel(int level)
{
	if (m_shengong_param.IsShengongActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_SHENGONG);

	if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day && level >= fun_open_cfg->role_level)
	{
		ShengongFunction::ActiveShengong(m_role);
	}
}

bool ShengongManager::OnUseShuxingdan(int slot_idx, int use_count)
{
	const ShengongGradeConfig *grade_cfg = LOGIC_CONFIG->GetShengongConfig().GetGradeConfig(m_shengong_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_SHENGONG_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= ShengongParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_shengong_param.IsSpecialImageActive(i))
			continue;

		const ShengongSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetShengongConfig().GetSpecialImgUpgradeCfg(i,m_shengong_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->shuxingdan_count;
		}
	}

	if (m_shengong_param.shuxingdan_count + use_count > grade_cfg->shuxingdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_SHENGONG_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_SHENGONG, 0);
	if (NULL == cfg_item)
	{
		return false;
	}

	if (m_shengong_param.shuxingdan_count + use_count > cfg_item->use_limit_num)
	{
		m_role->NoticeNum(errornum::EN_SHENGONG_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_shengong_param.shuxingdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENGONG);
	this->SendShengongInfo();

	return true;
}

bool ShengongManager::OnUseChengzhangdan(int use_count)
{
	const ShengongGradeConfig *grade_cfg = LOGIC_CONFIG->GetShengongConfig().GetGradeConfig(m_shengong_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= ShengongParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_shengong_param.IsSpecialImageActive(i))
			continue;

		const ShengongSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetShengongConfig().GetSpecialImgUpgradeCfg(i,m_shengong_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->chengzhangdan_count;
		}
	}

	if (m_shengong_param.chengzhangdan_count + use_count > grade_cfg->chengzhangdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_shengong_param.chengzhangdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENGONG);
	this->SendShengongInfo();

	return true;
}

int ShengongManager::RefreshShengongMinEquipLevel()
{
	int min = m_shengong_param.equip_level_list[0];

	for (int i = 0; i < ShengongParam::EQUIP_COUNT; ++i)
	{
		min = m_shengong_param.equip_level_list[i] < min ? m_shengong_param.equip_level_list[i] : min;
	}

	return min;
}