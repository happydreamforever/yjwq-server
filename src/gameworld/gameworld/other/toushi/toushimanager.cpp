#include "toushimanager.hpp"
#include "gamelog.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "protocal/msgtoushi.hpp"
#include "scene/scene.h"
#include "config/logicconfigmanager.hpp"
#include "other/toushi/toushiconfig.hpp"
#include "config/joinlimitconfig.hpp"
#include "servercommon/vipdef.hpp"
#include "other/toushi/toushifunction.hpp"
#include "serverlogic.h"
#include "config/shuxingdanconfig.hpp"
#include "task/taskrecorder.h"
#include "other/capability/capability.hpp"
#include "global/guild/guild.hpp"
#include "gameworld/config/sharedconfig/sharedconfig.h"
#include "other/dressingroom/dressingroomconfig.hpp"
#include "other/dressingroom/dressingroommgr.hpp"
#include "other/jinjiesys/jinjiesysfunchelper.hpp"
#include "other/jinjiesysreward/jinjiesysrewardmgr.hpp"

TouShiManager::TouShiManager()
	: m_role(nullptr),  m_other_capability(0)
{
}

TouShiManager::~TouShiManager()
{

}

void TouShiManager::Init(Role *role, const TouShiParam &toushi_param)
{
	m_role = role;
	m_toushi_param = toushi_param;

}

void TouShiManager::GetOtherInitParam(TouShiParam *param)
{
	*param = m_toushi_param;
}

void TouShiManager::GetRoleAppearance(RoleAppearance *appearance)
{
	if (nullptr != appearance)
	{
		appearance->toushi_used_imageid = m_toushi_param.temporary_imageid > 0 ? m_toushi_param.temporary_imageid : m_toushi_param.used_imageid;
	}
}

void TouShiManager::OnRoleLevelChange(int level)
{
	m_toushi_param.level = level;

	if (m_toushi_param.IsTouShiActived())
	{
		this->SendTouShiInfo();
	}
}

void TouShiManager::Update(time_t now_second)
{
	if (0 != m_toushi_param.clear_upgrade_timestamp && now_second > m_toushi_param.clear_upgrade_timestamp)
	{
		m_toushi_param.grade_bless_val = 0;
		m_toushi_param.clear_upgrade_timestamp = 0;
		this->SendTouShiInfo();
	}

	if (0 != m_toushi_param.temporary_imageid_invalid_time && static_cast<unsigned int>(now_second) > m_toushi_param.temporary_imageid_invalid_time)
	{
		if (0 != m_toushi_param.temporary_imageid_has_select)
		{
			m_toushi_param.temporary_imageid = 0;
			m_toushi_param.temporary_imageid_has_select = 0;
			this->SendTouShiInfo();

			{
				Protocol::SCTouShiAppeChange mac;
				mac.objid = m_role->GetId();
				mac.toushi_appeid = m_toushi_param.used_imageid;

				if (nullptr != m_role->GetScene()) 
				{
					m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
				}

				m_role->RefreshApperance(false);
			}
		}
	}
}

void TouShiManager::OnRoleLogin()
{
	this->CheckActive();
}

void TouShiManager::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		this->CheckActive();
	}
}

void TouShiManager::CheckActive()
{
	if (!m_toushi_param.IsTouShiActived())
	{
		int opengame_day = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerDayIndex() + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_TOUSHI);
		if (nullptr != fun_open_cfg &&  opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetLevel() >= fun_open_cfg->role_level || m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id))
			{
				TouShiFunction::ActiveTouShi(m_role);
			}
		}
	}
}

void TouShiManager::OnHurtOther(Character *target, int skill_id, int &injure, int target_index, int &passive_flag)
{

}

void TouShiManager::SendTouShiInfo()
{
	Protocol::SCTouShiInfo mi;
	mi.toushi_level = m_toushi_param.level;
	mi.grade = m_toushi_param.grade;
	mi.grade_bless_val = m_toushi_param.grade_bless_val;
	mi.clear_upgrade_time = m_toushi_param.clear_upgrade_timestamp;
	mi.used_imageid = m_toushi_param.used_imageid;
	mi.active_image_flag = m_toushi_param.active_image_flag;
	mi.shuxingdan_count = m_toushi_param.shuxingdan_count;
	mi.chengzhangdan_count = m_toushi_param.chengzhangdan_count;
	mi.active_special_image_flag = m_toushi_param.active_special_image_flag;
	mi.temporary_imageid = m_toushi_param.temporary_imageid;
	mi.temporary_imageid_has_select = m_toushi_param.temporary_imageid_has_select;
	mi.temporary_imageid_invalid_time = m_toushi_param.temporary_imageid_invalid_time;
	mi.star_level = m_toushi_param.star_level;
	memcpy(mi.special_img_grade_list, m_toushi_param.special_img_grade_list, sizeof(mi.special_img_grade_list));

	SEND_TO_ROLE(m_role, mi);
}

int TouShiManager::GetTouShiAppeID()
{
	return m_toushi_param.used_imageid;
}

bool TouShiManager::ActiveImage(int imageid, bool recalc)
{
	if (imageid <= 0 || imageid >= TouShiParam::MAX_IMAGE_ID) return false;

	m_toushi_param.ActiveImage(imageid);

	if (recalc)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TOUSHI);
	}

	return true;
}

bool TouShiManager::UseImage(int imageid)
{
	if (imageid < SPECIAL_IMG_START_ID)
	{
		if (!m_toushi_param.IsImageActive(imageid))
		{
			m_role->NoticeNum(errornum::EN_TOUSHI_IMG_NOT_ACTIVE);
			return false;
		}
	}
	else
	{
		if (!m_toushi_param.IsSpecialImageActive(imageid - SPECIAL_IMG_START_ID))
		{
			m_role->NoticeNum(errornum::EN_TOUSHI_IMG_NOT_ACTIVE);
			return false;
		}
	}

	m_toushi_param.used_imageid = imageid;

	if (0 != m_toushi_param.temporary_imageid)
	{
		m_toushi_param.temporary_imageid = 0;
	}

	{
		Protocol::SCTouShiAppeChange mac;
		mac.objid = m_role->GetId();
		mac.toushi_appeid = m_toushi_param.used_imageid;
		
		if (nullptr != m_role->GetScene()) 
		{
			m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
		}

		m_role->RefreshApperance(false);
	}

	this->SendTouShiInfo();

	return true;
}

bool TouShiManager::UnUseImage(int imageid)
{
	if (imageid != m_toushi_param.used_imageid)
	{
		return false;
	}

	m_toushi_param.used_imageid = 0;

	{
		Protocol::SCTouShiAppeChange mac;
		mac.objid = m_role->GetId();
		mac.toushi_appeid = m_toushi_param.used_imageid;

		if (nullptr != m_role->GetScene()) 
		{
			m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
		}
	}

	this->SendTouShiInfo();

	return true;
}

bool TouShiManager::ActiveSpecialImage(int imageid, bool is_notify)
{
	if (0 != (m_toushi_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SPECIAL_IMG_ALREADY_ACTIVE);
		}

		return false;
	}

	const TouShiSpecialImgCfg *cfg_item = TOUSHI_CFG().GetSpecialImgCfg(imageid);
	if (nullptr == cfg_item)
	{
		return false;
	}

	m_toushi_param.active_special_image_flag |= (LL_ONE_BIT << imageid);
	++ m_toushi_param.special_img_grade_list[imageid];

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TOUSHI);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_TOUSHI, imageid, true);
	JinjiesysFuncHelper::Instance().OnActiveSpecialImg(m_role, JINJIE_TYPE_TOUSHI, imageid);
	this->UseImage(SPECIAL_IMG_START_ID + imageid);

	return true;
}

bool TouShiManager::UnActiveSpecialImage(int imageid)
{
	if (0 == (m_toushi_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		return false;
	}

	const TouShiSpecialImgCfg *cfg_item = TOUSHI_CFG().GetSpecialImgCfg(imageid);
	if (nullptr == cfg_item)
	{
		return false;
	}

	int temp_flag = ~(1 << imageid);
	m_toushi_param.active_special_image_flag &= temp_flag;
	m_toushi_param.special_img_grade_list[imageid] = 0;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TOUSHI);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_TOUSHI, imageid, false);

	if (this->UnUseImage(SPECIAL_IMG_START_ID + imageid))
	{
		this->UseImage(1); //默认再给一个
	}

	return true;
}

void TouShiManager::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		double rate = 0.0;										//所有属性加成万分比

		CharIntAttrs other_per_add_attr;

		{
			// 等级加成
			const TouShiLevelConfig *level_cfg = TOUSHI_CFG().GetLevelConfig(m_toushi_param.level);
			if (nullptr != level_cfg)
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
			const TouShiGradeConfig * grade_config = TOUSHI_CFG().GetGradeConfig(m_toushi_param.grade);
			if (nullptr != grade_config)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += grade_config->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += grade_config->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += grade_config->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += grade_config->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += grade_config->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += grade_config->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += grade_config->jianren;

				// 祝福值加成
				if (m_toushi_param.grade_bless_val > 0)
				{
					const TouShiGradeConfig * next_grade_config = TOUSHI_CFG().GetGradeConfig(m_toushi_param.grade + 1);
					const TouShiGradeConfig * curr_grade_cfg = TOUSHI_CFG().GetGradeConfig(m_toushi_param.grade);
					if (nullptr != next_grade_config && nullptr != curr_grade_cfg && curr_grade_cfg->bless_val_limit > 0)
					{
						double rate = (((double)m_toushi_param.grade_bless_val) / curr_grade_cfg->bless_val_limit) * (next_grade_config->bless_addition * ROLE_ATTR_PER);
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
			int special_img_per_add = JinjieSysRewardMgr::Instance().GetJinjieSpecialImgExtraAddPer(m_role, JINJIE_TYPE_TOUSHI);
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

		{
			// 头饰装备
			int active_equip_grade = TOUSHI_CFG().GetActiveEquipGrade();
			if (active_equip_grade <= m_toushi_param.grade)
			{
				for (int i = 0; i < TouShiParam::EQUIP_COUNT; ++i)
				{
					const TouShiEquipConifg *equip_cfg = TOUSHI_CFG().GetEquipCfg(i);
					if (nullptr != equip_cfg)
					{
						int level = m_toushi_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							rate += equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
			}

			//{
			//	// 至宝加成
			//	rate += m_role->GetZhiBaoManager()->GetTouShiAddPer();

			//	// 勋章加成
			//	rate += m_role->GetXunZhangManager()->GetTouShiAddPer();

			//	// 星座星魂加成
			//	int xinhun_add_per = 0;
			//	m_role->GetChineseZodiac()->GetXingHunTotalAddPer(&xinhun_add_per, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
			//	rate += xinhun_add_per;

			//}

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

			if (active_equip_grade <= m_toushi_param.grade)
			{
				for (int i = 0; i < TouShiParam::EQUIP_COUNT; ++i)
				{
					const TouShiEquipConifg *equip_cfg = TOUSHI_CFG().GetEquipCfg(i);
					if (nullptr != equip_cfg)
					{
						int level = m_toushi_param.equip_level_list[i];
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
			for (int i = 0; i <= TouShiParam::MAX_SPECIAL_IMAGE_ID; ++i)
			{
				if (0 != (m_toushi_param.active_special_image_flag & (LL_ONE_BIT << i)))
				{

					// 特殊形象进阶
					const int grade = m_toushi_param.special_img_grade_list[i];

					const TouShiSpecialImgUpgradeCfg *upgrade_cfg = TOUSHI_CFG().GetSpecialImgUpgradeCfg(i, grade);
					if (nullptr != upgrade_cfg)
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
			if (m_toushi_param.shuxingdan_count > 0)
			{
				const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_TOUSHI, 0);
				if (nullptr != cfg_item)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * m_toushi_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * m_toushi_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * m_toushi_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * m_toushi_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * m_toushi_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * m_toushi_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * m_toushi_param.shuxingdan_count;
				}
			}
		}

		{
			// 技能属性
			for (int i = 0; i < TouShiParam::SKILL_COUNT; i++)
			{
				if (m_toushi_param.skill_level_list[i] > 0)
				{
					const TouShiSkillConifg *skill_cfg = TOUSHI_CFG().GetSkillCfg(i, m_toushi_param.skill_level_list[i]);
					if (nullptr != skill_cfg)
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
			const TouShiOtherConfig &other_cfg = LOGIC_CONFIG->GetTouShiConfig().GetOtherCfg();
			if (m_toushi_param.grade >= other_cfg.extra_attrs_per_grade && other_cfg.extra_attrs_per > 0)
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

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_TOUSHI, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_TOUSHI, m_other_capability);

	m_toushi_param.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_TOUSHI);

	base_add.Add(m_attrs_add.m_attrs);
}

TouShiParam * TouShiManager::GetTouShiParam()
{
	return &m_toushi_param;
}

void TouShiManager::PrintTouShi(const char *reason, int param1, int param2, int param3, int param4, int param5)
{
	UNSTD_STATIC_CHECK(4 == TouShiParam::EQUIP_COUNT);
	UNSTD_STATIC_CHECK(4 == TouShiParam::SKILL_COUNT);

	gamelog::g_log_toushi.printf(LL_INFO, "TouShi role(%d,%s) %s(%d,%d,%d,%d,%d) "
		"flag:%d, level:%d, grade:%d,%d, used_imageid:%d shuxingdan_count:%d chengzhangdan_count:%d, image_flag:%d, special_image_flag:%d"
		"equip_level_list:%d, %d, %d, %d"
		"skill_level_list:%d, %d, %d, %d",
		m_role->GetUID(), m_role->GetName(),
		reason, param1, param2, param3, param4, param5,
		(int)m_toushi_param.toushi_flag, (int)m_toushi_param.level,
		(int)m_toushi_param.grade, (int)m_toushi_param.grade_bless_val,
		(int)m_toushi_param.used_imageid,
		(int)m_toushi_param.shuxingdan_count, (int)m_toushi_param.chengzhangdan_count,
		(int)m_toushi_param.active_image_flag, (int)m_toushi_param.active_special_image_flag,
		(int)m_toushi_param.equip_level_list[0], (int)m_toushi_param.equip_level_list[1], (int)m_toushi_param.equip_level_list[2], (int)m_toushi_param.equip_level_list[3],
		(int)m_toushi_param.skill_level_list[0], (int)m_toushi_param.skill_level_list[1], (int)m_toushi_param.skill_level_list[2], (int)m_toushi_param.skill_level_list[3]);
}

void TouShiManager::OnCompleteTask(TaskID task_id)
{
	this->CheckActive();
}

void TouShiManager::OnRoleUpLevel(int level)
{
	this->CheckActive();
}

bool TouShiManager::OnUseShuxingdan(int slot_idx, int use_count)
{
	const TouShiGradeConfig *grade_cfg = TOUSHI_CFG().GetGradeConfig(m_toushi_param.grade);
	if (nullptr == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_TOUSHI_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= TouShiParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_toushi_param.IsSpecialImageActive(i))
			continue;
		
		const TouShiSpecialImgUpgradeCfg *special_img_grade_cfg = TOUSHI_CFG().GetSpecialImgUpgradeCfg(i,m_toushi_param.special_img_grade_list[i]);
		if (nullptr != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->shuxingdan_count;
		}
	}
	
	if ((m_toushi_param.shuxingdan_count + use_count) > (grade_cfg->shuxingdan_limit + special_img_add_count))
	{
		m_role->NoticeNum(errornum::EN_TOUSHI_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_TOUSHI, 0);
	if (nullptr == cfg_item)
	{
		return false;
	}

	if (m_toushi_param.shuxingdan_count + use_count > cfg_item->use_limit_num)
	{
		m_role->NoticeNum(errornum::EN_TOUSHI_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_toushi_param.shuxingdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TOUSHI);
	this->SendTouShiInfo();

	return true;
}

int TouShiManager::RefreshTouShiMinEquipLevel()
{
	int min = m_toushi_param.equip_level_list[0];

	for (int i = 1; i < TouShiParam::EQUIP_COUNT; ++i)
	{
		min = m_toushi_param.equip_level_list[i] < min ? m_toushi_param.equip_level_list[i] : min;
	}

	return min;
}
