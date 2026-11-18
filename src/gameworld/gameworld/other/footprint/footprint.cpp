#include "footprint.hpp"
#include "footprintconfig.hpp"
#include "gamelog.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "config/logicconfigmanager.hpp"
#include "config/joinlimitconfig.hpp"
#include "config/shuxingdanconfig.hpp"
#include "other/event/eventhandler.hpp"
#include "other/capability/capability.hpp"
#include "serverlogic.h"
#include "task/taskrecorder.h"
#include "other/xunzhang/xunzhangmanager.hpp"
#include "protocal/msgrole.h"
#include "item/knapsack.h"
#include "servercommon/string/gameworldstr.h"
#include "world.h"
#include "other/sublock/sublock.hpp"
#include "item/itempool.h"
#include "other/rolegoal/rolegoal.hpp"
#include "other/rolegoal/rolegoalconfig.hpp"
#include "servercommon/commondata.hpp"
#include "other/upgradeskill/upgradeskillconfig.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "other/chinesezodiac/chinesezodiac.hpp"
#include "other/imgfuling/imgfuling.hpp"
#include "servercommon/imgfulingdef.hpp"
#include "gameworld/config/sharedconfig/sharedconfig.h"
#include "other/dressingroom/dressingroomconfig.hpp"
#include "other/dressingroom/dressingroommgr.hpp"
#include "other/jinjiesys/jinjiesysfunchelper.hpp"
#include "other/jinjiesysreward/jinjiesysrewardmgr.hpp"

FootPrint::FootPrint() : m_role(NULL), m_other_capability(0), m_last_add_fangyu(0)
{

}

FootPrint::~FootPrint()
{

}

void FootPrint::Init(Role *role, const FootprintParam &halo_param)
{
	m_role = role;
	m_footprint_param = halo_param;

	if (!m_footprint_param.IsFootprintActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_FOOTPRINT);
		if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id) || m_role->GetLevel() >= fun_open_cfg->role_level)
			{
				this->ActiveFootprint(false);
			}
		}
	}
}

void FootPrint::GetOtherInitParam(FootprintParam *param)
{
	*param = m_footprint_param;
}

void FootPrint::GetRoleAppearance(RoleAppearance *appearance)
{
	if (NULL != appearance)
	{
		appearance->footprint_used_imageid = m_footprint_param.used_imageid;
	}
}

void FootPrint::OnRoleLevelChange(int level)
{
	m_footprint_param.level = level;

	if (m_footprint_param.IsFootprintActived())
	{
		this->SendFootprintInfo();
	}
}

void FootPrint::Update(time_t now_second)
{
 	if (0 != m_footprint_param.clear_upgrade_time && now_second > m_footprint_param.clear_upgrade_time)
 	{
 		m_footprint_param.grade_bless_val = 0;
 		m_footprint_param.clear_upgrade_time = 0;
 		this->SendFootprintInfo();
 	}
}

void FootPrint::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		return;
	}

	if (!m_footprint_param.IsFootprintActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_FOOTPRINT);
		if (nullptr != fun_open_cfg &&  opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetLevel() >= fun_open_cfg->role_level || m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id))
			{
				this->ActiveFootprint();
			}
		}
	}
}

void FootPrint::SendFootprintInfo()
{
	Protocol::SCFootprintInfo mi;
	mi.footprint_level = m_footprint_param.level;
	mi.grade = m_footprint_param.grade;
	mi.star_level = m_footprint_param.star_level;
	mi.clear_upgrade_time = m_footprint_param.clear_upgrade_time;
	mi.used_imageid = m_footprint_param.used_imageid;
	mi.active_image_flag = m_footprint_param.active_image_flag;
	mi.shuxingdan_count = m_footprint_param.shuxingdan_count;
	mi.chengzhangdan_count = m_footprint_param.chengzhangdan_count;
	mi.grade_bless_val = m_footprint_param.grade_bless_val;
	mi.active_special_image_flag = m_footprint_param.active_special_image_flag;
	mi.equip_skill_level = m_footprint_param.equip_skill_level;
	memcpy(mi.equip_level_list, m_footprint_param.equip_level_list, sizeof(mi.equip_level_list));
	memcpy(mi.skill_level_list, m_footprint_param.skill_level_list, sizeof(mi.skill_level_list));
	memcpy(mi.special_img_grade_list, m_footprint_param.special_img_grade_list, sizeof(mi.special_img_grade_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mi, sizeof(mi));
}

int FootPrint::GetFootprintAppeID()
{
	return m_footprint_param.used_imageid;
}

int FootPrint::GetHurtDecPercent()
{
	static const int SKILL_ID0 = 0;
	UNSTD_STATIC_CHECK(FootprintParam::SKILL_COUNT > SKILL_ID0);

	const FootprintSkillConifg *skill0_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(SKILL_ID0, m_footprint_param.skill_level_list[SKILL_ID0]);
	if (NULL != skill0_cfg && skill0_cfg->param_a > 0)
	{
		return skill0_cfg->param_a;
	}

	return 0;
}

void FootPrint::OperationReq(const Protocol::CSFootprintOperate *req)
{
	if (NULL == req) return;
	
	switch (req->operate_type)
	{
	case Protocol::FOOTPRINT_OPERATE_TYPE_INFO_REQ:
	{
		this->SendFootprintInfo();
	}
	break;

	case Protocol::FOOTPRINT_OPERATE_TYPE_UP_GRADE:
	{
		for (int i = 0; i < req->param_1; ++i)
		{
			int old_level = m_footprint_param.grade;
			bool ret = this->Upgrade(1 == req->param_2);

			if (!ret || old_level != m_footprint_param.grade)
			{
				m_role->SendOperateResult(Protocol::SCOperateResult::OP_FOOTPRINT_UPGRADE, 0);
				break;
			}
		}

		if (req->param_1 > 0)
		{
			m_role->SendOperateResult(Protocol::SCOperateResult::OP_FOOTPRINT_UPGRADE, 1);
		}
	}
	break;

	case Protocol::FOOTPRINT_OPERATE_TYPE_USE_IMAGE:
	{
		this->UseImage(req->param_1);
	}
	break;

	case Protocol::FOOTPRINT_OPERATE_TYPE_UP_LEVEL_EQUIP:
	{
		 this->UplevelEquip(req->param_1);
	}
	break;

	case Protocol::FOOTPRINT_OPERATE_TYPE_UP_STAR:
	{
		int old_grade = m_footprint_param.grade;
		const FootprintGradeConfig * grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(old_grade);
		if (NULL == grade_cfg) return;

		int max_up_star_stuff_times = grade_cfg->pack_num;

		for (int i = 0; i < req->param_3 && i < max_up_star_stuff_times; i++)
		{
			bool ret = this->UpStarLevel(req->param_1, req->param_2, req->param_3);
			if (!ret || old_grade != m_footprint_param.grade)
			{
				m_role->SendOperateResult(Protocol::SCOperateResult::OP_FOOTPRINT_UPSTAR, 0);
				return;
			}
		}

		m_role->SendOperateResult(Protocol::SCOperateResult::OP_FOOTPRINT_UPSTAR, 1);
	}
	break;

	case Protocol::FOOTPRINT_OPERATE_TYPE_UP_LEVEL_SKILL:
	{
		this->UplevelSkill(req->param_1, 0 != req->param_2);
	}
	break;

	case Protocol::FOOTPRINT_OPERATE_TYPE_UP_SPECIAL_IMAGE:
	{
		this->FootprintSpecialImgUpgrade(req->param_1);
	}
	break;

	default:
		break;
	}
}

bool FootPrint::ActiveImage(int imageid, bool recalc)
{
	if (imageid <= 0 || imageid >= FootprintParam::MAX_IMAGE_ID) return false;

	m_footprint_param.ActiveImage(imageid);

	if (recalc)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	}

	return true;
}

bool FootPrint::UseImage(int imageid)
{
	if (imageid < SPECIAL_IMG_START_ID)
	{
		if (!m_footprint_param.IsImageActive(imageid))
		{
			m_role->NoticeNum(errornum::EN_FOOTPRINT_IMG_NOT_ACTIVE);
			return false;
		}
	}
	else
	{
		if (!m_footprint_param.IsSpecialImageActive(imageid - SPECIAL_IMG_START_ID))
		{
			m_role->NoticeNum(errornum::EN_FOOTPRINT_IMG_NOT_ACTIVE);
			return false;
		}
	}

	m_footprint_param.used_imageid = imageid;

	m_role->RefreshApperance(true);

	this->SendFootprintInfo();

	return true;
}

bool FootPrint::UnUseImage(int imageid)
{
	if (imageid != m_footprint_param.used_imageid)
	{
		return false;
	}

	m_footprint_param.used_imageid = 0;

	m_role->RefreshApperance(true);

	this->SendFootprintInfo();

	return true;
}

bool FootPrint::ActiveSpecialImage(int imageid, bool is_notify)
{
	if (0 != (m_footprint_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SPECIAL_IMG_ALREADY_ACTIVE);
		}

		return false;
	}

	const FootprintSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetFootPrintConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	m_footprint_param.active_special_image_flag |= (LL_ONE_BIT << imageid);
	m_role->GetImgFuling()->OnPutOnImg(JINGJIE_TYPE_FOOT_PRINT, imageid);
	++m_footprint_param.special_img_grade_list[imageid];

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_FOOTPRINT, imageid, true);
	JinjiesysFuncHelper::Instance().OnActiveSpecialImg(m_role, JINJIE_TYPE_FOOTPRINT, imageid);

	this->UseImage(SPECIAL_IMG_START_ID + imageid);

	return true;
}

bool FootPrint::UnActiveSpecialImage(int imageid)
{
	if (0 == (m_footprint_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		return false;
	}

	const FootprintSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetFootPrintConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	int temp_flag = ~(1 << imageid);
	m_footprint_param.active_special_image_flag &= temp_flag;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_FOOTPRINT, imageid, false);

	if (this->UnUseImage(SPECIAL_IMG_START_ID + imageid))
	{
		this->UseImage(1); //默认再给一个
	}

	return true;
}

void FootPrint::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		double rate = 0.0;						// 属性加成万分比
		CharIntAttrs other_per_add_attr;

		{
			// 等级加成
			const FootprintLevelConfig *level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetLevelConfig(m_footprint_param.level);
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
			const FootprintGradeConfig * grade_config = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(m_footprint_param.grade);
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
				if (m_footprint_param.grade_bless_val > 0)
				{
					const FootprintGradeConfig * next_grade_config = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(m_footprint_param.grade + 1);
					const FootprintGradeConfig * curr_grade_config = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(m_footprint_param.grade);

					if (NULL != next_grade_config && NULL != curr_grade_config && curr_grade_config->bless_val_limit > 0)
					{
						double rate = (((double)m_footprint_param.grade_bless_val) / curr_grade_config->bless_val_limit) * (next_grade_config->bless_addition * ROLE_ATTR_PER);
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
			int special_img_per_add = JinjieSysRewardMgr::Instance().GetJinjieSpecialImgExtraAddPer(m_role, JINJIE_TYPE_FOOTPRINT);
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
		//	const FootprintUpStarExpCfg * star_level_config = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(m_footprint_param.star_level);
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
			// 装备
			int active_equip_grade = LOGIC_CONFIG->GetFootPrintConfig().GetActiveEquipGrade();
			if (active_equip_grade <= m_footprint_param.grade)
			{
				for (int i = 0; i < FootprintParam::EQUIP_COUNT; ++i)
				{
					const FootprintEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_footprint_param.old_equip_level_list[i];
						if (level >= 0 && level < old_equip_cfg->max_level)
						{
							rate += old_equip_cfg->level_cfg[level].add_percent;
						}
					}
				}

				for (int i = 0; i < FootprintParam::EQUIP_COUNT; ++i)
				{
					const FootprintEquipConifg *equip_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_footprint_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							rate += equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
			}

			{
				// 勋章加成
				rate += m_role->GetXunZhangManager()->GetFootprintAddPer();

				// 星座星魂加成
				int xinhun_add_per = 0;
				m_role->GetChineseZodiac()->GetXingHunTotalAddPer(NULL, NULL, NULL, NULL, NULL, NULL, &xinhun_add_per);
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

			if (active_equip_grade <= m_footprint_param.grade)
			{
				for (int i = 0; i < FootprintParam::EQUIP_COUNT; ++i)
				{
					const FootprintEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_footprint_param.old_equip_level_list[i];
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

				for (int i = 0; i < FootprintParam::EQUIP_COUNT; ++i)
				{
					const FootprintEquipConifg *equip_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_footprint_param.equip_level_list[i];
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
			for (int i = 0; i <= FootprintParam::MAX_SPECIAL_IMAGE_ID; ++i)
			{
				if (0 != (m_footprint_param.active_special_image_flag & (LL_ONE_BIT << i)))
				{
					// 特殊形象进阶
					const int grade = m_footprint_param.special_img_grade_list[i];

					const FootprintSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSpecialImgUpgradeCfg(i, grade);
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
			if (m_footprint_param.shuxingdan_count > 0)
			{
				const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_FOOTPRINT, 0);
				if (NULL != cfg_item)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * m_footprint_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * m_footprint_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * m_footprint_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * m_footprint_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * m_footprint_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * m_footprint_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * m_footprint_param.shuxingdan_count;
				}
			}
		}

		{
			// 技能属性
			for (int i = 0; i < FootprintParam::SKILL_COUNT; i++)
			{
				if (m_footprint_param.skill_level_list[i] > 0)
				{
					const FootprintSkillConifg *skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(i, m_footprint_param.skill_level_list[i]);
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

		// 进阶百分比加成
		{
			const FootprintOtherConfig &other_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetOtherCfg();
			if (m_footprint_param.grade >= other_cfg.extra_attrs_per_grade && other_cfg.extra_attrs_per > 0)
			{
				for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_BEGIN; i < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAX; ++i)
				{
					m_attrs_add.m_attrs[i] += static_cast<Attribute>(m_attrs_add.m_attrs[i] * ROLE_ATTR_PER  *  other_cfg.extra_attrs_per);
				}
			}
		}

		// 其他百分比属性加成，与上面的全属性加成加算
		{
			m_attrs_add.AddAttrs(&other_per_add_attr);
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_FOOTPRINT, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_FOOTPRINT, m_other_capability);

	m_footprint_param.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_FOOTPRINT);

	base_add.Add(m_attrs_add.m_attrs);
}

FootprintParam * FootPrint::GetFootprintParam()
{
	return &m_footprint_param;
}

void FootPrint::PrintFootprint(const char *reason, int param1, int param2, int param3, int param4, int param5)
{
	UNSTD_STATIC_CHECK(4 == FootprintParam::EQUIP_COUNT);
	UNSTD_STATIC_CHECK(4 == FootprintParam::SKILL_COUNT);

	gamelog::g_log_footprint.printf(LL_INFO, "Footprint role(%d,%s) %s(%d,%d,%d,%d,%d) "
		"level:%d, grade:%d,%d, used_imageid:%d shuxingdan_count:%d chengzhangdan_count:%d, image_flag:%d, special_image_flag:%d"
		"equip_level_list:%d, %d, %d, %d"
		"skill_level_list:%d, %d, %d, %d",
		m_role->GetUID(), m_role->GetName(),
		reason, param1, param2, param3, param4, param5,
		(int)m_footprint_param.level,
		(int)m_footprint_param.grade, (int)m_footprint_param.grade_bless_val,
		(int)m_footprint_param.used_imageid,
		(int)m_footprint_param.shuxingdan_count, (int)m_footprint_param.chengzhangdan_count,
		(int)m_footprint_param.active_image_flag, (int)m_footprint_param.active_special_image_flag,
		(int)m_footprint_param.equip_level_list[0], (int)m_footprint_param.equip_level_list[1], (int)m_footprint_param.equip_level_list[2], (int)m_footprint_param.equip_level_list[3],
		(int)m_footprint_param.skill_level_list[0], (int)m_footprint_param.skill_level_list[1], (int)m_footprint_param.skill_level_list[2], (int)m_footprint_param.skill_level_list[3]);
}

void FootPrint::OnCompleteTask(TaskID task_id)
{
	if (m_footprint_param.IsFootprintActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_FOOTPRINT);

	if (nullptr != fun_open_cfg && fun_open_cfg->task_id == task_id && opengame_day >= fun_open_cfg->opengame_day)
	{
		this->ActiveFootprint();
	}
}

void FootPrint::OnRoleUpLevel(int level)
{
	if (m_footprint_param.IsFootprintActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_FOOTPRINT);

	if (nullptr != fun_open_cfg && level >= fun_open_cfg->role_level && opengame_day >= fun_open_cfg->opengame_day)
	{
		this->ActiveFootprint();
	}
}

bool FootPrint::OnUseShuxingdan(int slot_idx, int use_count)
{
	const FootprintGradeConfig *grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(m_footprint_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0; i <= FootprintParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_footprint_param.IsSpecialImageActive(i))
			continue;

		const FootprintSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSpecialImgUpgradeCfg(i, m_footprint_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->shuxingdan_count;
		}
	}

	if (m_footprint_param.shuxingdan_count + use_count > grade_cfg->shuxingdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_FOOTPRINT, 0);
	if (NULL == cfg_item)
	{
		return false;
	}

	if (m_footprint_param.shuxingdan_count + use_count > cfg_item->use_limit_num)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_footprint_param.shuxingdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	this->SendFootprintInfo();

	return true;
}

bool FootPrint::OnUseChengzhangdan(int use_count)
{
	const FootprintGradeConfig *grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(m_footprint_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0; i <= FootprintParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_footprint_param.IsSpecialImageActive(i))
			continue;

		const FootprintSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSpecialImgUpgradeCfg(i, m_footprint_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->chengzhangdan_count;
		}
	}

	if (m_footprint_param.chengzhangdan_count + use_count > grade_cfg->chengzhangdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_footprint_param.chengzhangdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	this->SendFootprintInfo();

	return true;
}

int FootPrint::RefreshFootprintMinEquipLevel()
{
	int min = m_footprint_param.equip_level_list[0];

	for (int i = 1; i < FootprintParam::EQUIP_COUNT; ++i)
	{
		min = m_footprint_param.equip_level_list[i] < min ? m_footprint_param.equip_level_list[i] : min;
	}

	return min;
}

bool FootPrint::Upgrade(bool is_auto_buy)
{
	Knapsack *knapsack = m_role->GetKnapsack();
	if (NULL == knapsack) return false;

	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	if (!m_footprint_param.IsFootprintActived())
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_NOT_EXIST);
		return false;
	}

	short old_grade = m_footprint_param.grade;
	short old_bless_val = m_footprint_param.grade_bless_val;

	const FootprintGradeConfig * curr_grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(old_grade);
	if (NULL == curr_grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_CANNOT_UPGRADE);
		return false;
	}

	const FootprintGradeConfig * target_grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(old_grade + 1);
	if (NULL == target_grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_CANNOT_UPGRADE);
		return false;
	}

	const FootprintUpGradeProbConfig * upgrade_prob_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpGradeProbConfig(old_grade, old_bless_val);
	if (NULL == upgrade_prob_cfg)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_CANNOT_UPGRADE);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; 
	consume_list.Reset();

	{
		// 进阶符
		int stuff_count = 0;
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

		short upgrade_stuff_num = m_role->GetKnapsack()->Count(curr_grade_cfg->upgrade_stuff2_id);
		// 如果有限时进阶丹, 则优先使用
		if (upgrade_stuff_num > 0)
		{
			stuff_list[stuff_count].item_id = curr_grade_cfg->upgrade_stuff2_id;
			stuff_list[stuff_count].num = upgrade_stuff_num >= curr_grade_cfg->upgrade_stuff_count ? curr_grade_cfg->upgrade_stuff_count : upgrade_stuff_num;
			stuff_list[stuff_count].buyable = is_auto_buy ? true : false;

			++stuff_count;
		}
		// 如果限时进阶丹用完了，还不够一次批量使用，就使用普通进阶丹
		if (upgrade_stuff_num < curr_grade_cfg->upgrade_stuff_count && stuff_count < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM)
		{
			stuff_list[stuff_count].item_id = curr_grade_cfg->upgrade_stuff_id;
			stuff_list[stuff_count].num = curr_grade_cfg->upgrade_stuff_count - upgrade_stuff_num;
			stuff_list[stuff_count].buyable = is_auto_buy ? true : false;

			++stuff_count;
		}

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			return false;
		}
	}

	int use_coin = curr_grade_cfg->coin;
	bool is_use_not_bind_gold = false;

	if (consume_list.count <= 0 && consume_list.need_gold_num <= 0 && consume_list.need_bind_gold_num <= 0) return false;

	{
		// 检查金币和元宝
		Money *money = knapsack->GetMoney();
		if (!money->AllCoinMoreThan(use_coin))
		{
			m_role->NoticeNum(errornum::EN_COIN_NOT_ENOUGH);
			return false;
		}

		if (consume_list.need_bind_gold_num > 0  && !money->GoldBindMoreThan(consume_list.need_bind_gold_num))
		{
			is_use_not_bind_gold = true;
			if (consume_list.need_gold_num > 0 && !money->GoldMoreThan(consume_list.need_gold_num))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return false;
			}
		}
	}

	{
		// 物品
		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "FootprintUpgrade")) return false;

		// 元宝
		if (is_use_not_bind_gold)
		{
			if (consume_list.need_gold_num > 0) 
			{
				long long consume_gold = consume_list.need_gold_num, consume_gold_bind = 0;
				if (!knapsack->GetMoney()->UseGold(consume_list.need_gold_num, "FootprintUpgrade")) return false;

				EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
			}
		}
		else
		{
			if (consume_list.need_bind_gold_num > 0) 
			{
				long long consume_gold = 0, consume_gold_bind = consume_list.need_bind_gold_num;
				if (!knapsack->GetMoney()->UseGoldBind(consume_list.need_bind_gold_num, "FootprintUpgrade")) return false;

				EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
			}
		}

		// 铜钱
		if (use_coin > 0)
		{
			if (!knapsack->GetMoney()->UseAllCoin(use_coin, "FootprintUpgrade"))
			{
				return false;
			}
		}
	}

	{
		// 生效
		int rand_val = rand() % 10000;
		bool succeeded = false;
		if (rand_val < upgrade_prob_cfg->succ_rate || m_footprint_param.grade_bless_val >= curr_grade_cfg->bless_val_limit)
		{
			succeeded = true;
		}

		if (!succeeded)
		{
 			// 记录进阶第一次增加祝福值的时间，用于判断清0祝福值,大于5阶时使用
 			if (1 == curr_grade_cfg->is_clear_bless && 0 == m_footprint_param.clear_upgrade_time)
 			{
				const int CLEAR_BLESS_VAL_TIME_HOUR = 6;
				unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
 				m_footprint_param.clear_upgrade_time = now_sec + EngineAdapter::Instance().NextDayInterval(CLEAR_BLESS_VAL_TIME_HOUR, 0, 0);
 			}

			m_footprint_param.grade_bless_val += upgrade_prob_cfg->RandAddBlessVal();
			m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);	

			if (m_footprint_param.grade_bless_val > curr_grade_cfg->bless_val_limit)
			{
				m_footprint_param.grade_bless_val = curr_grade_cfg->bless_val_limit;
			}
		}
		else
		{
			m_footprint_param.grade++;
			m_footprint_param.grade_bless_val = 0;
 			m_footprint_param.clear_upgrade_time = 0;

			const FootprintSkillConifg *skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(0, m_footprint_param.skill_level_list[0] + 1);
			if (NULL != skill_cfg && m_footprint_param.grade >= skill_cfg->halo_grade)
			{
				m_footprint_param.skill_level_list[0]++;
			}

			this->ActiveImage(target_grade_cfg->active_image_id, false);
			this->UseImage(target_grade_cfg->active_image_id);

			m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);		

			if (target_grade_cfg->is_broadcast)
			{
				int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_footprint_upgrade, 
					UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp(), target_grade_cfg->client_grade, target_grade_cfg->grade);
				if (sendlen > 0) 
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	this->SendFootprintInfo();
	this->PrintFootprint("FootprintUpgrade", old_grade, old_bless_val);

	EventHandler::Instance().OnFootprintUpgrade(m_role, old_grade, m_footprint_param.grade);

	return true;
}

bool FootPrint::UplevelEquip(int equip_idx)
{
	if (equip_idx < 0 || equip_idx >= FootprintParam::EQUIP_COUNT)
	{
		return false;
	}

	if (m_role->GetKnapsack()->IsLock() || m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	if (!m_footprint_param.IsFootprintActived())
	{
		return false;
	}

	const FootprintEquipConifg *equip_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetEquipCfg(equip_idx);
	if (NULL == equip_cfg)
	{
		return false;
	}
	
	short level = m_footprint_param.equip_level_list[equip_idx];
	if (level >= equip_cfg->max_level - 1)
	{
		m_role->NoticeNum(errornum::EN_EQUIP_LEVEL_MAX);
		return false;
	}

	short old_level = level;

	if (m_footprint_param.grade < LOGIC_CONFIG->GetFootPrintConfig().GetActiveEquipGrade())
	{
		return false;
	}

	// 消耗
	if (!m_role->GetKnapsack()->ConsumeItem(equip_cfg->level_cfg[level].item.item_id, equip_cfg->level_cfg[level].item.num, "FootprintEquipUplevel"))
	{
		return false;
	}

	// 结算

	m_footprint_param.equip_level_list[equip_idx]++;

	bool is_active_upgrade_skill = false;
	int min_equip_level = this->RefreshFootprintMinEquipLevel();
	if (LOGIC_CONFIG->GetFootPrintConfig().GetActiveEquipSkillLevel() <= min_equip_level)
	{
		int equip_skill_level = LOGIC_CONFIG->GetFootPrintConfig().GetEquipSkillLevel(min_equip_level);
		if (equip_skill_level > 0 && equip_skill_level > m_footprint_param.equip_skill_level)
		{
			m_footprint_param.equip_skill_level = equip_skill_level;
			is_active_upgrade_skill = true;
		}
	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	this->SendFootprintInfo();

	if (is_active_upgrade_skill)
	{
		CommonDataParam *common_data = m_role->GetCommonDataParam();
		if (NULL != common_data)
		{
			if (0 == (common_data->upgrade_skill_skill_active_flag & (1 << UpGradeSkillConfig::SKILL_TYPE_FOOTPRINT)))
			{
				common_data->upgrade_skill_skill_active_flag |= (1 << UpGradeSkillConfig::SKILL_TYPE_FOOTPRINT);
				if (-1 == common_data->upgrade_skill_next_skill_index)
				{
					common_data->upgrade_skill_next_skill_index = UpGradeSkillConfig::SKILL_TYPE_FOOTPRINT;
				}

				m_role->SendGradeSkillInfo(m_role);
			}
		}
	}

	this->PrintFootprint("UplevelEquip", old_level);

	return true;
}

bool FootPrint::UpStarLevel(short stuff_index, short is_auto_buy, int loop_times)
{
	//if (stuff_index < 0 || stuff_index >= FootprintParam::MAX_UP_STAR_ITEM_COUNT)
	//	return false;

	//Knapsack *knapsack = m_role->GetKnapsack();
	//if (knapsack->IsLock() || m_role->GetSublock()->CheckHasLock())
	//{
	//	m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
	//	return false;
	//}

	//if (!m_footprint_param.IsFootprintActived())
	//{
	//	m_role->NoticeNum(errornum::EN_FOOTPRINT_NOT_EXIST);
	//	return false;
	//}

	//short old_star_level = m_footprint_param.star_level;
	//short old_grade = m_footprint_param.grade;
	//int old_bless_val = m_footprint_param.grade_bless_val;

	//const FootprintUpStarExpCfg * curr_star_level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(old_star_level);
	//if (NULL == curr_star_level_cfg)
	//{
	//	return false;
	//}

	//const FootprintUpStarExpCfg * next_star_level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(old_star_level + 1);
	//if (NULL == next_star_level_cfg)
	//{
	//	return false;
	//}

	//const FootprintUpStarStuffCfg * up_star_stuff_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarStuffCfg(stuff_index);
	//if (NULL == up_star_stuff_cfg)
	//{
	//	return false;
	//}

	//const ItemBase *item_base = ITEMPOOL->GetItem(up_star_stuff_cfg->up_star_item_id);
	//if (NULL == item_base)
	//{
	//	return false;
	//}

	//static ItemExtern::ItemConsumeList consume_list;
	//consume_list.Reset();

	//ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	//stuff_list[0].item_id = up_star_stuff_cfg->up_star_item_id;
	//stuff_list[0].num = 1;
	//stuff_list[0].buyable = 1 == is_auto_buy ? true : false;

	//if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
	//{
	//	return false;
	//}

	//bool is_use_not_bind_gold = false;
	//if (consume_list.count <= 0 && consume_list.need_gold_num <= 0 && consume_list.need_bind_gold_num <= 0) return false;

	//{
	//	// 检查金币和元宝
	//	Money *money = knapsack->GetMoney();
	//	if (consume_list.need_bind_gold_num > 0 && !money->GoldBindMoreThan(consume_list.need_bind_gold_num))
	//	{
	//		is_use_not_bind_gold = true;
	//		if (consume_list.need_gold_num > 0 && !money->GoldMoreThan(consume_list.need_gold_num))
	//		{
	//			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
	//			return false;
	//		}
	//	}
	//}

	//{
	//	// 物品
	//	if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "HaloUpStarLevel")) return false;

	//	// 元宝
	//	if (is_use_not_bind_gold)
	//	{
	//		if (consume_list.need_gold_num > 0)
	//		{
	//			long long consume_gold = consume_list.need_gold_num, consume_gold_bind = 0;
	//			if (!knapsack->GetMoney()->UseGold(consume_gold, "HaloUpStarLevel")) return false;

	//			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
	//		}

	//	}
	//	else
	//	{
	//		if (consume_list.need_bind_gold_num > 0)
	//		{
	//			long long consume_gold = 0, consume_gold_bind = consume_list.need_bind_gold_num;
	//			if (!knapsack->GetMoney()->UseGoldBind(consume_gold_bind, "HaloUpStarLevel")) return false;

	//			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
	//		}
	//	}
	//}

	//// 结算
	//{
	//	int rand_value = rand() % 10000;
	//	if (rand_value < up_star_stuff_cfg->baoji_per)
	//	{
	//		m_footprint_param.grade_bless_val += up_star_stuff_cfg->star_exp * up_star_stuff_cfg->baoji_mul;
	//	}
	//	else
	//	{
	//		m_footprint_param.grade_bless_val += up_star_stuff_cfg->star_exp;
	//	}

	//	int up_star_need_exp = curr_star_level_cfg->up_star_level_exp;
	//	while (m_footprint_param.grade_bless_val >= up_star_need_exp)
	//	{
	//		const FootprintUpStarExpCfg * next_star_level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(m_footprint_param.star_level + 1);
	//		if (NULL == next_star_level_cfg || up_star_need_exp <= 0)
	//		{
	//			m_footprint_param.grade_bless_val = 0;
	//			break;
	//		}

	//		m_footprint_param.grade_bless_val -= up_star_need_exp;
	//		m_footprint_param.star_level++;

	//		if ((m_footprint_param.grade - 1) != (m_footprint_param.star_level / 10) && (m_footprint_param.grade - 1) < (m_footprint_param.star_level / 10))
	//		{
	//			m_footprint_param.grade = (m_footprint_param.star_level / 10) + 1;

	//			const FootprintGradeConfig * grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(m_footprint_param.grade);
	//			if (NULL != grade_cfg)
	//			{
	//				this->ActiveImage(grade_cfg->active_image_id, false);
	//				this->UseImage(grade_cfg->active_image_id);
	//				if (grade_cfg->is_broadcast)
	//				{
	//					int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_footprint_upgrade,
	//						UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp(), grade_cfg->client_grade, grade_cfg->grade);
	//					if (sendlen > 0)
	//					{
	//						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
	//					}
	//				}
	//			}

	//			const FootprintSkillConifg *skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(0, m_footprint_param.skill_level_list[0] + 1);
	//			if (NULL != skill_cfg && m_footprint_param.grade >= skill_cfg->halo_grade)
	//			{
	//				m_footprint_param.skill_level_list[0]++;
	//			}
	//		}

	//		up_star_need_exp = next_star_level_cfg->up_star_level_exp;
	//	}

	//	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	//	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_IMG_FULING);			//形象赋灵增加百分比进阶属性
	//}

	//this->SendFootprintInfo();

	//this->PrintFootprint("FootprintUpgrade", old_star_level, old_bless_val);

	//EventHandler::Instance().OnFootprintUpgrade(m_role, old_grade, m_footprint_param.grade);
	//EventHandler::Instance().OnFootprintUpStar(m_role, old_star_level, m_footprint_param.star_level);

	return true;
}

bool FootPrint::UplevelSkill(int skill_idx, bool is_auto_buy)
{
	if (skill_idx < 0 || skill_idx >= FootprintParam::SKILL_COUNT)
	{
		return false;
	}

	if (m_role->GetKnapsack()->IsLock() || m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	if (!m_footprint_param.IsFootprintActived())
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_NOT_EXIST);
		return false;
	}

	const FootprintSkillConifg *target_skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(skill_idx, m_footprint_param.skill_level_list[skill_idx] + 1);
	if (NULL == target_skill_cfg)
	{
		return false;
	}

	if (0 == target_skill_cfg->skill_type)
	{
		return false;
	}

	if (target_skill_cfg->halo_grade > m_footprint_param.grade)
	{
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();

	{
		// 升级材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = target_skill_cfg->uplevel_stuff_id;
		stuff_list[0].num = target_skill_cfg->uplevel_stuff_num;
		stuff_list[0].buyable = is_auto_buy ? true : false;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
		{
			return false;
		}
	}

	{
		// 物品
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "HaloSkillUplevel")) return false;

		// 元宝
		if (consume_list.need_gold_num > 0)
		{
			if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_gold_num, "FootprintSkillUplevel")) return false;
			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}

	short skill_level = m_footprint_param.skill_level_list[skill_idx];
	m_footprint_param.skill_level_list[skill_idx]++;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
	this->SendFootprintInfo();

	this->PrintFootprint("UplevelSkill", skill_idx, skill_level);

	return true;
}

bool FootPrint::FootprintSpecialImgUpgrade(short special_img_id)
{
	if (special_img_id <= 0 || special_img_id > FootprintParam::MAX_SPECIAL_IMAGE_ID)
	{
		return false;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	if (!m_footprint_param.IsSpecialImageActive(special_img_id))
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_IMG_NOT_ACTIVE);
		return false;
	}

	const int old_grade = m_footprint_param.special_img_grade_list[special_img_id];
	if (old_grade >= FootprintParam::MAX_UPGRADE_LIMIT)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_SPECIAL_IMG_GRADE_LIMIT);
		return false;
	}

	const FootprintSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSpecialImgUpgradeCfg(special_img_id, old_grade + 1);
	if (NULL == upgrade_cfg)
	{
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();

	{
		// 进阶符
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = upgrade_cfg->stuff_id;
		stuff_list[0].num = upgrade_cfg->stuff_num;
		stuff_list[0].buyable = false;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
		{
			m_role->NoticeNum(errornum::EN_ITEM_FUNC_ITEM_COMPOSE_NOT_ENOUGH);
			return false;
		}
	}

	{
		// 物品
		if (consume_list.count > 0 &&
			!knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "FootprintSpecialImgUpgrade"))
		{
			return false;
		}
	}

	// 生效
	++m_footprint_param.special_img_grade_list[special_img_id];

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);

	this->SendFootprintInfo();

	this->PrintFootprint("FootprintSpecialImgUpgrade", old_grade, m_footprint_param.special_img_grade_list[special_img_id]);

	return true;
}

bool FootPrint::UpOneGrade(int valid_min_grade, int valid_max_grade, int return_item_id, int return_item_num)
{
	if (!m_footprint_param.IsFootprintActived())
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_NOT_EXIST);
		return false;
	}

	if (m_footprint_param.grade < valid_min_grade)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_UP_ONE_GRADE_LIMIT);
		return false;
	}
	else if (m_footprint_param.grade > valid_max_grade)
	{
		const ItemBase *item_base = ITEMPOOL->GetItem(return_item_id);
		if (item_base != nullptr)
		{
			for (int loop_time = 0; return_item_num > 0 && loop_time < 1000; ++loop_time)
			{
				int put_num = return_item_num > item_base->GetPileLimit() ? item_base->GetPileLimit() : return_item_num;
				return_item_num -= put_num;

				ItemConfigData return_item(return_item_id, true, put_num);
				m_role->GetKnapsack()->PutOrMail(return_item, PUT_REASON_FOOTPRINT_UPGRADE_ONE_RETURN);
			}

			return true;
		}

		return false;
	}

	int old_grade = m_footprint_param.grade;
	int old_bless_val = m_footprint_param.grade_bless_val;

	const FootprintGradeConfig * curr_grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(old_grade);
	if (NULL == curr_grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_CANNOT_UPGRADE);
		return false;
	}

	const FootprintGradeConfig * target_grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(old_grade + 1);
	if (NULL == target_grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_FOOTPRINT_CANNOT_UPGRADE);
		return false;
	}

	{
		m_footprint_param.grade++;
		m_footprint_param.grade_bless_val = 0;
		m_footprint_param.clear_upgrade_time = 0;

		const FootprintSkillConifg *skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(0, m_footprint_param.skill_level_list[0] + 1);
		if (NULL != skill_cfg && m_footprint_param.grade >= skill_cfg->halo_grade)
		{
			m_footprint_param.skill_level_list[0]++;
		}

		this->ActiveImage(target_grade_cfg->active_image_id, false);
		this->UseImage(target_grade_cfg->active_image_id);

		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);

		if (target_grade_cfg->is_broadcast)
		{
			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_footprint_upgrade,
				UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp(), target_grade_cfg->client_grade, target_grade_cfg->grade);
			if (sendlen > 0)
			{
				if (target_grade_cfg->client_grade >= 5)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
				else
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	this->PrintFootprint("FootPrintUpgrade", old_grade, old_bless_val);

	EventHandler::Instance().OnFootprintUpgrade(m_role, old_grade, m_footprint_param.grade);

	return true;
}

bool FootPrint::ActiveFootprint(bool is_recal)
{
	if (!m_footprint_param.IsFootprintActived())
	{
		m_footprint_param.star_level = 0;
		m_footprint_param.level = m_role->GetLevel();
		m_footprint_param.grade = 1;
		m_footprint_param.grade_bless_val = 0;

		const FootprintGradeConfig *grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(1);
		if (NULL != grade_cfg)
		{
			this->ActiveImage(grade_cfg->active_image_id, false);
			this->UseImage(grade_cfg->active_image_id);
		}

		const FootprintSkillConifg *skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(0, 1);
		if (NULL != skill_cfg && m_footprint_param.grade >= skill_cfg->halo_grade && (0 == m_footprint_param.skill_level_list[0]))
		{
			m_footprint_param.skill_level_list[0] = 1;
		}

		if (is_recal)
		{
			m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
		}

		this->SendFootprintInfo();

		this->PrintFootprint("ActiveFootprint");

		m_role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_FOOTPRINT, 0, 0);
	}

	return true;
}

bool FootPrint::GMResetGrade()
{
	m_footprint_param.grade = 1;
	m_footprint_param.grade_bless_val = 0;

	this->SendFootprintInfo();

	return true;
}

int FootPrint::UplevelAndSaveBless(Role *role, int add_star)
{
	FootPrint *footprint_mgr = role->GetFootPrint();
	if (NULL == footprint_mgr)
	{
		return -1;
	}

	FootprintParam *footprint_param = footprint_mgr->GetFootprintParam();
	if (NULL == footprint_param)
	{
		return -2;
	}

	if (!footprint_param->IsFootprintActived())
	{
		return -3;
	}

	short old_star_level = footprint_param->star_level;
	short old_grade = footprint_param->grade;
	int old_bless_val = footprint_param->grade_bless_val;

	const FootprintUpStarExpCfg * curr_star_level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(old_star_level);
	if (NULL == curr_star_level_cfg)
	{
		return -4;
	}

	const FootprintUpStarExpCfg * next_star_level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(old_star_level + 1);
	if (NULL == next_star_level_cfg)
	{
		return -5;
	}

	{
		int temp_star_level = add_star + static_cast<int>(footprint_param->star_level);

		//不能超过上限
		if (temp_star_level > LOGIC_CONFIG->GetFootPrintConfig().GetMaxStarLevel())
		{
			footprint_param->star_level = LOGIC_CONFIG->GetFootPrintConfig().GetMaxStarLevel();
			footprint_param->grade_bless_val = 0;
		}
		else
		{
			footprint_param->star_level += add_star;
			footprint_param->grade_bless_val = old_bless_val;
		}

		if ((footprint_param->grade - 1) != (footprint_param->star_level / 10) && (footprint_param->grade - 1) < (footprint_param->star_level / 10))
		{
			footprint_param->grade = (footprint_param->star_level / 10) + 1;

			for (int index = old_grade + 1; index <= footprint_param->grade; ++index)
			{
				const FootprintGradeConfig * grade_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetGradeConfig(index);
				if (NULL != grade_cfg)
				{
					role->GetFootPrint()->ActiveImage(grade_cfg->active_image_id, false);
					role->GetFootPrint()->UseImage(grade_cfg->active_image_id);
					if (grade_cfg->is_broadcast)
					{
						int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_footprint_upgrade,
							UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), grade_cfg->client_grade, grade_cfg->grade);
						if (sendlen > 0)
						{
							World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
						}
					}
				}
			}

			const FootprintSkillConifg *skill_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetSkillCfg(0, footprint_param->skill_level_list[0] + 1);
			if (NULL != skill_cfg && footprint_param->grade >= skill_cfg->halo_grade)
			{
				footprint_param->skill_level_list[0]++;
			}
		}

		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_FOOTPRINT);
		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_IMG_FULING);			//形象赋灵增加百分比进阶属性
	}

	role->GetFootPrint()->SendFootprintInfo();

	role->GetFootPrint()->PrintFootprint("FootprintUpgrade", old_star_level, old_bless_val);

	EventHandler::Instance().OnFootprintUpgrade(role, old_grade, footprint_param->grade);
	EventHandler::Instance().OnFootprintUpStar(role, old_star_level, footprint_param->star_level);

	role->GetFootPrint()->PrintFootprint(__FUNCTION__, old_grade, old_bless_val);

	return footprint_param->star_level;
}

bool FootPrint::CheckCanUpGrade(Role* role)
{
	if (NULL == role)
	{
		return false;
	}

	FootprintParam* footprint_param = role->GetFootPrint()->GetFootprintParam();
	if (NULL == footprint_param)
	{
		return false;
	}

	if (!footprint_param->IsFootprintActived())
	{
		return false;
	}

	const FootprintUpStarExpCfg * next_star_level_cfg = LOGIC_CONFIG->GetFootPrintConfig().GetUpStarExpCfg(footprint_param->star_level + 1);
	if (NULL == next_star_level_cfg)
	{
		return false;
	}

	return true;
}

