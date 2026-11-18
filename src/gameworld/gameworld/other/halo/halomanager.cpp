#include "halomanager.hpp"
#include "gamelog.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "protocal/msghalo.hpp"
#include "scene/scene.h"
#include "haloconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/joinlimitconfig.hpp"
#include "config/shuxingdanconfig.hpp"
#include "servercommon/vipdef.hpp"
#include "other/halo/halofunction.hpp"
#include "globalconfig/globalconfig.h"
#include "serverlogic.h"
#include "effect/skilleffect/effectbuff.hpp"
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

HaloManager::HaloManager()
	: m_role(NULL),m_other_capability(0), m_last_add_fangyu(0)
{
	
}

HaloManager::~HaloManager()
{

}

void HaloManager::Init(Role *role, const HaloParam &halo_param)
{
	m_role = role;
	m_halo_param = halo_param;

	if (!m_halo_param.IsHaloActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_HALO);
		if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id) || m_role->GetLevel() >= fun_open_cfg->role_level)
			{
				HaloFunction::ActiveHalo(m_role, false);
			}
		}
	}

	if (halo_param.old_grade_bless_val != 0)
	{
		m_halo_param.grade_bless_val = halo_param.old_grade_bless_val;
		m_halo_param.old_grade_bless_val = 0;
	}
}

void HaloManager::GetOtherInitParam(HaloParam *param)
{
	*param = m_halo_param;
}

void HaloManager::GetRoleAppearance(RoleAppearance *appearance)
{
	if (NULL != appearance)
	{
		appearance->halo_used_imageid = m_halo_param.used_imageid;
	}
}

void HaloManager::OnRoleLevelChange(int level)
{
	m_halo_param.level = level;

	if (m_halo_param.IsHaloActived())
	{
		this->SendHaloInfo();
	}
}

void HaloManager::Update(time_t now_second)
{
 	if (0 != m_halo_param.clear_upgrade_time && now_second > m_halo_param.clear_upgrade_time)
 	{
 		m_halo_param.grade_bless_val = 0;
 		m_halo_param.clear_upgrade_time = 0;
 		this->SendHaloInfo();
 	}

	this->OnHaloSkillEffect(now_second);
}

void HaloManager::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid)
	{
		return;
	}

	if (!m_halo_param.IsHaloActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_HALO);
		if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetLevel() > fun_open_cfg->role_level || m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id))
			{
				HaloFunction::ActiveHalo(m_role);
			}
		}
	}
}

void HaloManager::OnHurtOther(int &injure, int &passive_flag)
{
	// 神罚...原来是神弓的技能，现在移到给光环使用
	static const int SKILL_ID0 = 0;

	if (m_halo_param.skill_level_list[SKILL_ID0] > 0)
	{
		const HaloSkillConifg *skill_cfg = LOGIC_CONFIG->GetHaloConfig().GetSkillCfg(SKILL_ID0, m_halo_param.skill_level_list[SKILL_ID0]);
		if (NULL != skill_cfg)
		{
			// 神罚
			if (rand() % 10000 < skill_cfg->param_a)
			{
				passive_flag |= (1 << EffectBase::PASSIVE_FLAG_SHENGONG_SHENGA);
				injure += (int)(m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FUJIA_SHANGHAI) * (skill_cfg->param_b * ROLE_ATTR_PER));
			}
		}
	}
}

//技能特效
void HaloManager::OnHaloSkillEffect(time_t now_sec)
{
	if(!m_role->IsAlive())
	{
		return;
	}

	unsigned long long now_time_ms = ServerLogic::GetInstServerLogic()->GetLocalTimeMs();
	// 回春
	static const int SKILL_ID2 = 2;
	UNSTD_STATIC_CHECK(HaloParam::SKILL_COUNT > SKILL_ID2);
	if (m_halo_param.skill_level_list[SKILL_ID2] > 0 && static_cast<unsigned int>(now_time_ms) > m_halo_param.skill_last_colddown_time[SKILL_ID2])
	{
		const HaloSkillConifg *skill_cfg = LOGIC_CONFIG->GetHaloConfig().GetSkillCfg(SKILL_ID2, m_halo_param.skill_level_list[SKILL_ID2]);
		if (NULL != skill_cfg)
		{
			m_halo_param.skill_last_colddown_time[SKILL_ID2] = static_cast<unsigned int>(now_time_ms) + skill_cfg->param_a;

			int current_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
			int max_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
			if (current_hp < max_hp)
			{
				int change_hp = skill_cfg->param_b;
				if (skill_cfg->param_b > max_hp - current_hp)
				{
					change_hp = max_hp - current_hp;
				}
				
				m_role->ChangeHp(&change_hp, true);
			}
		}
	}

	// 不屈
	static const int SKILL_ID3 = 3;
	UNSTD_STATIC_CHECK(HaloParam::SKILL_COUNT > SKILL_ID3);
	if (m_halo_param.skill_level_list[SKILL_ID3] > 0)
	{
		const HaloSkillConifg *skill_cfg = LOGIC_CONFIG->GetHaloConfig().GetSkillCfg(SKILL_ID3, m_halo_param.skill_level_list[SKILL_ID3]);
		if (NULL != skill_cfg)
		{
			int current_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
			int max_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
			
			int add_fangyu_per = (int)(max_hp * (skill_cfg->param_a * ROLE_ATTR_PER));
			if (add_fangyu_per > 0)
			{
				int add_fangyu = (int)(((max_hp - current_hp) / add_fangyu_per) * skill_cfg->param_b);

				if (m_last_add_fangyu != add_fangyu)
				{
					m_last_add_fangyu = add_fangyu;

					if (add_fangyu <= 0)
					{
						m_role->GetEffectList()->FindAndRemoveEffect(EffectBase::EFFECT_TYPE_ATTRBUFF, EBT_ADD_FANGYU, m_role->GetId(), EffectBase::PRODUCT_METHOD_SKILL, SKILL_ID3);
					}
					else
					{
						EffectBuff *effect_buff = new EffectBuff(m_role->GetId(), SKILL_ID3, 7200000, (char)m_halo_param.skill_level_list[SKILL_ID3]);
						effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_5);
						effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU, add_fangyu, 0);
						m_role->AddEffect(effect_buff);
					}
				}
			}
		}
	}
}

void HaloManager::SendHaloInfo()
{
	Protocol::SCHaloInfo mi;
	mi.halo_level = m_halo_param.level;
	mi.grade = m_halo_param.grade;
	mi.star_level = m_halo_param.star_level;
	mi.clear_upgrade_time = m_halo_param.clear_upgrade_time;
	mi.used_imageid = m_halo_param.used_imageid;
	mi.active_image_flag = m_halo_param.active_image_flag;
	mi.shuxingdan_count = m_halo_param.shuxingdan_count;
	mi.chengzhangdan_count = m_halo_param.chengzhangdan_count;
	mi.grade_bless_val = m_halo_param.grade_bless_val;
	mi.active_special_image_flag = m_halo_param.active_special_image_flag;
	mi.equip_skill_level = m_halo_param.equip_skill_level;
	memcpy(mi.equip_level_list, m_halo_param.equip_level_list, sizeof(mi.equip_level_list));
	memcpy(mi.skill_level_list, m_halo_param.skill_level_list, sizeof(mi.skill_level_list));
	memcpy(mi.special_img_grade_list, m_halo_param.special_img_grade_list, sizeof(mi.special_img_grade_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mi, sizeof(mi));
}

int HaloManager::GetHaloAppeID()
{
	return m_halo_param.used_imageid;
}

bool HaloManager::ActiveImage(int imageid, bool recalc)
{
	if (imageid <= 0 || imageid >= HaloParam::MAX_IMAGE_ID) return false;

	m_halo_param.ActiveImage(imageid);

	if (recalc)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_HALO);
	}

	return true;
}

bool HaloManager::UseImage(int imageid)
{
	if (imageid < SPECIAL_IMG_START_ID)
	{
		if (!m_halo_param.IsImageActive(imageid))
		{
			m_role->NoticeNum(errornum::EN_HALO_IMG_NOT_ACTIVE);
			return false;
		}
	}
	else
	{
		if (!m_halo_param.IsSpecialImageActive(imageid - SPECIAL_IMG_START_ID))
		{
			m_role->NoticeNum(errornum::EN_HALO_IMG_NOT_ACTIVE);
			return false;
		}
	}

	m_halo_param.used_imageid = imageid;

	m_role->RefreshApperance(true);

	this->SendHaloInfo();

	return true;
}

bool HaloManager::UnUseImage(int imageid)
{
	if (imageid != m_halo_param.used_imageid)
	{
		return false;
	}

	m_halo_param.used_imageid = 0;

	m_role->RefreshApperance(true);

	this->SendHaloInfo();

	return true;
}

bool HaloManager::ActiveSpecialImage(int imageid, bool is_notify)
{
	if (0 != (m_halo_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SPECIAL_IMG_ALREADY_ACTIVE);
		}

		return false;
	}

	const HaloSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetHaloConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	m_halo_param.active_special_image_flag |= (LL_ONE_BIT << imageid);
	m_role->GetImgFuling()->OnPutOnImg(JINGJIE_TYPE_HALO, imageid);
	++m_halo_param.special_img_grade_list[imageid];
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_HALO);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_HALO, imageid, true);
	JinjiesysFuncHelper::Instance().OnActiveSpecialImg(m_role, JINJIE_TYPE_HALO, imageid);

	this->UseImage(SPECIAL_IMG_START_ID + imageid);

	return true;
}

bool HaloManager::UnActiveSpecialImage(int imageid)
{
	if (0 == (m_halo_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		return false;
	}

	const HaloSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetHaloConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	int temp_flag = ~(1 << imageid);
	m_halo_param.active_special_image_flag &= temp_flag;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_HALO);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_HALO, imageid, false);

	if (this->UnUseImage(SPECIAL_IMG_START_ID + imageid))
	{
		this->UseImage(1); //默认再给一个
	}

	return true;
}

void HaloManager::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		double rate = 0.0;						// 属性加成万分比
		CharIntAttrs other_per_add_attr;

		{
			// 等级加成
			const HaloLevelConfig *level_cfg = LOGIC_CONFIG->GetHaloConfig().GetLevelConfig(m_halo_param.level);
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
			const HaloGradeConfig * grade_config = LOGIC_CONFIG->GetHaloConfig().GetGradeConfig(m_halo_param.grade);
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
				if (m_halo_param.grade_bless_val > 0)
				{
					const HaloGradeConfig * next_grade_config = LOGIC_CONFIG->GetHaloConfig().GetGradeConfig(m_halo_param.grade + 1);
					const HaloGradeConfig * curr_grade_config = LOGIC_CONFIG->GetHaloConfig().GetGradeConfig(m_halo_param.grade);
					if (NULL != next_grade_config && NULL != curr_grade_config && curr_grade_config->bless_val_limit > 0)
					{
						double rate = (((double)m_halo_param.grade_bless_val) / curr_grade_config->bless_val_limit) * (next_grade_config->bless_addition * ROLE_ATTR_PER);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)((next_grade_config->maxhp - grade_config->maxhp) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)((next_grade_config->gongji - grade_config->gongji) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)((next_grade_config->fangyu - grade_config->fangyu) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)((next_grade_config->mingzhong - grade_config->mingzhong) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)((next_grade_config->shanbi - grade_config->shanbi) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)((next_grade_config->baoji - grade_config->baoji) * rate);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)((next_grade_config->jianren - grade_config->jianren) * rate);
					}
				}
			}

			// 特殊形象万分比
			int special_img_per_add = JinjieSysRewardMgr::Instance().GetJinjieSpecialImgExtraAddPer(m_role, JINJIE_TYPE_HALO);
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
		//	const HaloUpStarExpCfg * star_level_config = LOGIC_CONFIG->GetHaloConfig().GetUpStarExpCfg(m_halo_param.star_level);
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
			// 光环装备
			int active_equip_grade = LOGIC_CONFIG->GetHaloConfig().GetActiveEquipGrade();
			if (active_equip_grade <= m_halo_param.grade)
			{
				for (int i = 0; i < HaloParam::EQUIP_COUNT; ++i)
				{
					const HaloEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetHaloConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_halo_param.old_equip_level_list[i];
						if (level >= 0 && level < old_equip_cfg->max_level)
						{
							rate += old_equip_cfg->level_cfg[level].add_percent;
						}
					}
				}

				for (int i = 0; i < HaloParam::EQUIP_COUNT; ++i)
				{
					const HaloEquipConifg *equip_cfg = LOGIC_CONFIG->GetHaloConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_halo_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							rate += equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
			}

			{
				// 勋章加成
				rate += m_role->GetXunZhangManager()->GetHaloAddPer();

				// 星座星魂加成
				int xinhun_add_per = 0;
				m_role->GetChineseZodiac()->GetXingHunTotalAddPer(NULL, NULL, &xinhun_add_per, NULL, NULL, NULL, NULL);
				rate += xinhun_add_per;

				// 成长丹加成，只对阶数和等级属性有效
				// 			if (m_halo_param.chengzhangdan_count > 0)
				// 			{
				// 				int percent = LOGIC_CONFIG->GetHaloConfig().GetChengZhangDanPercent() * m_halo_param.chengzhangdan_count;
				// 				if (percent > 0)
				// 				{
				// 					rate += percent;
				// 				}
				// 				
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

			if (active_equip_grade <= m_halo_param.grade)
			{
				for (int i = 0; i < HaloParam::EQUIP_COUNT; ++i)
				{
					const HaloEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetHaloConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_halo_param.old_equip_level_list[i];
						if (level >= 0 && level < old_equip_cfg->max_level)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += old_equip_cfg->level_cfg[level].maxhp;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += old_equip_cfg->level_cfg[level].gongji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += old_equip_cfg->level_cfg[level].fangyu;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += old_equip_cfg->level_cfg[level].mingzhong;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += old_equip_cfg->level_cfg[level].shanbi;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += old_equip_cfg->level_cfg[level].baoji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += old_equip_cfg->level_cfg[level].jianren;
						}
					}
				}

				for (int i = 0; i < HaloParam::EQUIP_COUNT; ++i)
				{
					const HaloEquipConifg *equip_cfg = LOGIC_CONFIG->GetHaloConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_halo_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += equip_cfg->level_cfg[level].maxhp;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += equip_cfg->level_cfg[level].gongji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += equip_cfg->level_cfg[level].fangyu;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += equip_cfg->level_cfg[level].mingzhong;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += equip_cfg->level_cfg[level].shanbi;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += equip_cfg->level_cfg[level].baoji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += equip_cfg->level_cfg[level].jianren;
						}
					}
				}
			}
		}

		{
			// 特殊形象
			for (int i = 0; i <= HaloParam::MAX_SPECIAL_IMAGE_ID; ++i)
			{
				if (0 != (m_halo_param.active_special_image_flag & (LL_ONE_BIT << i)))
				{
					// 特殊形象进阶
					const int grade = m_halo_param.special_img_grade_list[i];

					const HaloSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetHaloConfig().GetSpecialImgUpgradeCfg(i, grade);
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
			if (m_halo_param.shuxingdan_count > 0)
			{
				const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_HALO, 0);
				if (NULL != cfg_item)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * m_halo_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * m_halo_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * m_halo_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * m_halo_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * m_halo_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * m_halo_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * m_halo_param.shuxingdan_count;
				}
			}
		}

		{
			// 技能属性
			for (int i = 0; i < HaloParam::SKILL_COUNT; i++)
			{
				if (m_halo_param.skill_level_list[i] > 0)
				{
					const HaloSkillConifg *skill_cfg = LOGIC_CONFIG->GetHaloConfig().GetSkillCfg(i, m_halo_param.skill_level_list[i]);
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
			const HaloOtherConfig &other_cfg = LOGIC_CONFIG->GetHaloConfig().GetOtherCfg();

			if (m_halo_param.grade >= other_cfg.extra_attrs_per_grade && other_cfg.extra_attrs_per > 0)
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

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_HALO, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_HALO, m_other_capability);

	m_halo_param.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_HALO);

	base_add.Add(m_attrs_add.m_attrs);
}

HaloParam * HaloManager::GetHaloParam()
{
	return &m_halo_param;
}

void HaloManager::PrintHalo(const char *reason, int param1, int param2, int param3, int param4, int param5)
{
	UNSTD_STATIC_CHECK(4 == HaloParam::EQUIP_COUNT);
	UNSTD_STATIC_CHECK(4 == HaloParam::SKILL_COUNT);

	gamelog::g_log_halo.printf(LL_INFO, "Halo role(%d,%s) %s(%d,%d,%d,%d,%d) "
		"level:%d, grade:%d,%d, used_imageid:%d shuxingdan_count:%d chengzhangdan_count:%d, image_flag:%d, special_image_flag:%d"
		"equip_level_list:%d, %d, %d, %d"
		"skill_level_list:%d, %d, %d, %d",
		m_role->GetUID(), m_role->GetName(),
		reason, param1, param2, param3, param4, param5,
		(int)m_halo_param.level,
		(int)m_halo_param.grade, (int)m_halo_param.grade_bless_val,
		(int)m_halo_param.used_imageid,
		(int)m_halo_param.shuxingdan_count, (int)m_halo_param.chengzhangdan_count,
		(int)m_halo_param.active_image_flag, (int)m_halo_param.active_special_image_flag,
		(int)m_halo_param.equip_level_list[0], (int)m_halo_param.equip_level_list[1], (int)m_halo_param.equip_level_list[2], (int)m_halo_param.equip_level_list[3],
		(int)m_halo_param.skill_level_list[0], (int)m_halo_param.skill_level_list[1], (int)m_halo_param.skill_level_list[2], (int)m_halo_param.skill_level_list[3]);
}

void HaloManager::OnCompleteTask(TaskID task_id)
{
	if (m_halo_param.IsHaloActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_HALO);
	if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day && fun_open_cfg->task_id == task_id)
	{
		HaloFunction::ActiveHalo(m_role);
	}
}

void HaloManager::OnRoleUpLevel(int level)
{
	if (m_halo_param.IsHaloActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_HALO);
	if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day && level >= fun_open_cfg->role_level)
	{
		HaloFunction::ActiveHalo(m_role);
	}
}

bool HaloManager::OnUseShuxingdan(int slot_idx, int use_count)
{
	const HaloGradeConfig *grade_cfg = LOGIC_CONFIG->GetHaloConfig().GetGradeConfig(m_halo_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_HALO_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= HaloParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_halo_param.IsSpecialImageActive(i))
			continue;

		const HaloSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetHaloConfig().GetSpecialImgUpgradeCfg(i,m_halo_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->shuxingdan_count;
		}
	}

	if (m_halo_param.shuxingdan_count + use_count > grade_cfg->shuxingdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_HALO_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_HALO, 0);
	if (NULL == cfg_item)
	{
		return false;
	}

	if (m_halo_param.shuxingdan_count + use_count > cfg_item->use_limit_num)
	{
		m_role->NoticeNum(errornum::EN_HALO_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_halo_param.shuxingdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_HALO);
	this->SendHaloInfo();

	return true;
}

bool HaloManager::OnUseChengzhangdan(int use_count)
{
	const HaloGradeConfig *grade_cfg = LOGIC_CONFIG->GetHaloConfig().GetGradeConfig(m_halo_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= HaloParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_halo_param.IsSpecialImageActive(i))
			continue;

		const HaloSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetHaloConfig().GetSpecialImgUpgradeCfg(i,m_halo_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->chengzhangdan_count;
		}
	}

	if (m_halo_param.chengzhangdan_count + use_count > grade_cfg->chengzhangdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_halo_param.chengzhangdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_HALO);
	this->SendHaloInfo();

	return true;
}

int HaloManager::RefreshHaloMinEquipLevel()
{
	int min = m_halo_param.equip_level_list[0];

	for (int i = 1; i < HaloParam::EQUIP_COUNT; ++i)
	{
		min = m_halo_param.equip_level_list[i] < min ? m_halo_param.equip_level_list[i] : min;
	}

	return min;
}