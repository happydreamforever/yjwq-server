#include "mountmanager.hpp"
#include "gamelog.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "protocal/msgmount.hpp"
#include "scene/scene.h"
#include "config/logicconfigmanager.hpp"
#include "other/mount/mountopconfig.hpp"
#include "config/joinlimitconfig.hpp"
#include "servercommon/vipdef.hpp"
#include "other/mount/mountfunction.hpp"
#include "serverlogic.h"
#include "config/shuxingdanconfig.hpp"
#include "task/taskrecorder.h"
#include "other/capability/capability.hpp"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "other/multimount/multimount.hpp"
#include "other/xunzhang/xunzhangmanager.hpp"
#include "other/zhibao/zhibaomanager.hpp"
#include "other/chinesezodiac/chinesezodiac.hpp"
#include "other/imgfuling/imgfuling.hpp"
#include "servercommon/imgfulingdef.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "config/activityconfig/guildbattleconfignew.hpp"
#include "global/guild/guild.hpp"
#include "global/guild/guildmanager.hpp"
#include "gameworld/config/sharedconfig/sharedconfig.h"
#include "other/dressingroom/dressingroomconfig.hpp"
#include "other/dressingroom/dressingroommgr.hpp"
#include "other/xianzunka/xianzunka.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "other/multimount/multimount.hpp"
#include "other/jinjiesys/jinjiesysfunchelper.hpp"
#include "other/jinjiesysreward/jinjiesysrewardmgr.hpp"

MountManager::MountManager()
	: m_role(NULL),  m_other_capability(0)
{
}

MountManager::~MountManager()
{

}

void MountManager::Init(Role *role, const MountParam &mount_param)
{
	m_role = role;
	m_mount_param = mount_param;

	if (!m_mount_param.IsMountActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_MOUNT);
		if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day)
		{
			if (m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id) || m_role->GetLevel() >= fun_open_cfg->role_level)
			{
				MountFunction::ActiveMount(m_role, false);
			}
		}
	}

	if (mount_param.old_grade_bless_val != 0)
	{
		m_mount_param.grade_bless_val = mount_param.old_grade_bless_val;
		m_mount_param.old_grade_bless_val = 0;
	}
}

void MountManager::GetOtherInitParam(MountParam *param)
{
	*param = m_mount_param;
}

void MountManager::GetRoleAppearance(RoleAppearance *appearance)
{
	if (NULL != appearance)
	{
		appearance->mount_used_imageid = m_mount_param.temporary_imageid > 0 ? m_mount_param.temporary_imageid : m_mount_param.used_imageid;
	}
}

void MountManager::OnRoleLevelChange(int level)
{
	m_mount_param.level = level;

	if (m_mount_param.IsMountActived())
	{
		this->SendMountInfo();
	}
}

void MountManager::Update(time_t now_second)
{
	if (0 != m_mount_param.clear_upgrade_timestamp && now_second > m_mount_param.clear_upgrade_timestamp)
	{
		m_mount_param.grade_bless_val = 0;
		m_mount_param.clear_upgrade_timestamp = 0;
		this->SendMountInfo();
	}

	if (0 != m_mount_param.temporary_imageid_invalid_time && static_cast<unsigned int>(now_second) > m_mount_param.temporary_imageid_invalid_time)
	{
		if (0 != m_mount_param.temporary_imageid_has_select)
		{
			m_mount_param.temporary_imageid = 0;
			m_mount_param.temporary_imageid_has_select = 0;
			this->SendMountInfo();

			if (this->IsOnMount())
			{
				Protocol::SCMountAppeChange mac;
				mac.objid = m_role->GetId();
				mac.mount_appeid = m_mount_param.used_imageid;

				if (NULL != m_role->GetScene()) 
				{
					m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
				}

				m_role->RefreshApperance(false);
			}
		}
	}
}

void MountManager::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		if (!m_mount_param.IsMountActived())
		{
			unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
			unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
			int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

			const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_MOUNT);
			if (nullptr != fun_open_cfg &&  opengame_day >= fun_open_cfg->opengame_day)
			{
				if (m_role->GetLevel() >= fun_open_cfg->role_level || m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id))
				{
					MountFunction::ActiveMount(m_role);
				}
			}
		}
	}
}

void MountManager::OnHurtOther(Character *target, int skill_id, int &injure, int target_index, int &passive_flag)
{
	if (m_mount_param.skill_level_list[0] <= 0) return;

	const MountSkillConifg *skill_cfg = LOGIC_CONFIG->GetMountOpConfig().GetSkillCfg(0, m_mount_param.skill_level_list[0]);
	if (NULL == skill_cfg)
	{
		return;
	}

	unsigned long long now_sec_ms = ServerLogic::GetInstServerLogic()->GetLocalTimeMs();

	if (now_sec_ms < m_mount_param.skill0_last_colddown_time)
	{
		return;
	}

	if (rand() % 10000 >= skill_cfg->param_b)
	{
		return;
	}

	m_mount_param.skill0_last_colddown_time = now_sec_ms + skill_cfg->param_a;

	passive_flag |= (1 << EffectBase::PASSIVE_FLAG_MOUNT_JIANTA);

	int rate = skill_cfg->param_c;
	
	if (m_mount_param.skill_level_list[3] > 0)
	{
		const MountSkillConifg *skill3_cfg = LOGIC_CONFIG->GetMountOpConfig().GetSkillCfg(3, m_mount_param.skill_level_list[3]);
		if (NULL != skill3_cfg)
		{
			rate += skill3_cfg->param_a;
			passive_flag |= (1 << EffectBase::PASSIVE_FLAG_MOUNT_NUTA);
		}
	}

	injure += (int)(injure * (rate * ROLE_ATTR_PER));
}

bool MountManager::GoonMount(bool goon_mount, bool notify, bool is_force)
{
	if (Role::MOVE_MODE_FLY == m_role->GetMoveMode())
	{
		if (notify) m_role->NoticeNum(errornum::EN_MOUNT_CANNOT_GOON_IN_FLY);
		return false;
	}

	bool old_is_mount = this->IsOnMount();

	if (goon_mount) // 上坐骑
	{
		if (old_is_mount)
		{
			//if (notify) m_role->NoticeNum(errornum::EN_MOUNT_ALREADY_ON_MOUNT);
			return false;
		}

		if (!is_force && !m_role->GetRoleStatusManager()->CanMountOn())
		{
			//if (notify) m_role->NoticeNum(errornum::EN_MOUNT_CANNOT_MOUNTON);
			return false;
		}

		if (m_role->GetFightMountManager()->IsOnFightMount())
		{
			m_role->GetFightMountManager()->GoonFightMount(false, false);
		}

		if (m_role->GetMultiMount()->IsOnMount())
		{
			m_role->GetMultiMount()->UnRideMount();
		}

		m_mount_param.OnMount();
	}
	else // 下坐骑
	{
		if (!old_is_mount)
		{
			//if (notify) m_role->NoticeNum(errornum::EN_MOUNT_NOT_ON_MOUNT);
			return false;
		}

		m_mount_param.OffMount();
	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);

	this->SendMountInfo();

	{
		Protocol::SCMountAppeChange mac;
		mac.objid = m_role->GetId();
		mac.mount_appeid = this->GetMountAppeID();

		if (NULL != m_role->GetScene()) 
		{
			m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
		}
	}

	return true;
}

void MountManager::SendMountInfo()
{
	Protocol::SCMountInfo mi;
	mi.mount_flag = m_mount_param.mount_flag;
	mi.mount_level = m_mount_param.level;
	mi.grade = m_mount_param.grade;
	mi.grade_bless_val = m_mount_param.grade_bless_val;
	mi.clear_upgrade_time = m_mount_param.clear_upgrade_timestamp;
	mi.used_imageid = m_mount_param.used_imageid;
	mi.active_image_flag = m_mount_param.active_image_flag;
	mi.shuxingdan_count = m_mount_param.shuxingdan_count;
	mi.chengzhangdan_count = m_mount_param.chengzhangdan_count;
	mi.active_special_image_flag = m_mount_param.active_special_image_flag;
	mi.temporary_imageid = m_mount_param.temporary_imageid;
	mi.temporary_imageid_has_select = m_mount_param.temporary_imageid_has_select;
	mi.temporary_imageid_invalid_time = m_mount_param.temporary_imageid_invalid_time;
	mi.star_level = m_mount_param.star_level;
	mi.equip_skill_level = m_mount_param.equip_skill_level;
	memcpy(mi.equip_level_list, m_mount_param.equip_level_list, sizeof(mi.equip_level_list));
	memcpy(mi.skill_level_list, m_mount_param.skill_level_list, sizeof(mi.skill_level_list));
	memcpy(mi.special_img_grade_list, m_mount_param.special_img_grade_list, sizeof(mi.special_img_grade_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mi, sizeof(mi));
}

int MountManager::GetMountAppeID()
{
	if (this->IsOnMount())
	{
		return m_mount_param.temporary_imageid > 0 ? m_mount_param.temporary_imageid : m_mount_param.used_imageid;
	}

	return 0;
}

bool MountManager::ActiveImage(int imageid, bool recalc)
{
	if (imageid <= 0 || imageid >= MountParam::MAX_IMAGE_ID) return false;

	m_mount_param.ActiveImage(imageid);

	if (recalc)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	}

	return true;
}

bool MountManager::UseImage(int imageid)
{
	if (imageid < SPECIAL_IMG_START_ID)
	{
		if (!m_mount_param.IsImageActive(imageid))
		{
			m_role->NoticeNum(errornum::EN_MOUNT_IMG_NOT_ACTIVE);
			return false;
		}
	}
	else
	{
		if (!m_mount_param.IsSpecialImageActive(imageid - SPECIAL_IMG_START_ID))
		{
			m_role->NoticeNum(errornum::EN_MOUNT_IMG_NOT_ACTIVE);
			return false;
		}
	}

	m_mount_param.used_imageid = imageid;

	if (0 != m_mount_param.temporary_imageid)
	{
		m_mount_param.temporary_imageid = 0;
	}

	if (this->IsOnMount())
	{
		Protocol::SCMountAppeChange mac;
		mac.objid = m_role->GetId();
		mac.mount_appeid = m_mount_param.used_imageid;
		
		if (NULL != m_role->GetScene()) 
		{
			m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
		}

		m_role->RefreshApperance(false);
	}

	this->SendMountInfo();

	return true;
}

bool MountManager::UnUseImage(int imageid)
{
	if (imageid != m_mount_param.used_imageid)
	{
		return false;
	}

	m_mount_param.used_imageid = 0;

	if (this->IsOnMount())
	{
		Protocol::SCMountAppeChange mac;
		mac.objid = m_role->GetId();
		mac.mount_appeid = m_mount_param.used_imageid;

		if (NULL != m_role->GetScene()) 
		{
			m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
		}
	}

	this->SendMountInfo();

	return true;
}

bool MountManager::ActiveSpecialImage(int imageid, bool is_notify)
{
	if (0 != (m_mount_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SPECIAL_IMG_ALREADY_ACTIVE);
		}

		return false;
	}

	const MountSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetMountOpConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	m_mount_param.active_special_image_flag |= (LL_ONE_BIT << imageid);
	m_role->GetImgFuling()->OnPutOnImg(JINGJIE_TYPE_MOUNT, imageid);
	++ m_mount_param.special_img_grade_list[imageid];
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_MOUNT, imageid, true);
	JinjiesysFuncHelper::Instance().OnActiveSpecialImg(m_role, JINJIE_TYPE_MOUNT, imageid);

	this->UseImage(SPECIAL_IMG_START_ID + imageid);

	return true;
}

bool MountManager::UnActiveSpecialImage(int imageid)
{
	if (0 == (m_mount_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		return false;
	}

	const MountSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetMountOpConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	int temp_flag = ~(1 << imageid);
	m_mount_param.active_special_image_flag &= temp_flag;
	m_mount_param.special_img_grade_list[imageid] = 0;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_MOUNT, imageid, false);

	if (this->UnUseImage(SPECIAL_IMG_START_ID + imageid))
	{
		this->UseImage(1); //默认再给一个
	}

	return true;
}

void MountManager::CheckGuildBattleSpecailImage(bool force_unactive)
{
	// 跨服就不检测了
	if (nullptr == m_role || m_role->IsInCross()) return;

	int image_id = LOGIC_CONFIG->GetGuildBattleConfigNew().GuildBattleGetOtherCfg().mount_special_image_id;

	if (force_unactive)
	{
		this->UnActiveSpecialImage(image_id);
		return;
	}

	int role_guild_id = m_role->GetGuildID();
	if (role_guild_id != INVALID_GUILD_ID && role_guild_id == WorldStatus::Instance().GetGBMengzhuGuildID())
	{
		Guild *guild = GuildManager::Instance().GetGuild(role_guild_id);
		if (nullptr != guild)
		{
			if (m_role->GetUID() == guild->GetGuildMemberManager().GetTuanZhangUid())
			{
				this->ActiveSpecialImage(image_id);
				return;
			}
		}
	}

	this->UnActiveSpecialImage(image_id);
}

void MountManager::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		double rate = 0.0;										//所有属性加成万分比

		CharIntAttrs other_per_add_attr;

		{
			// 等级加成
			const MountLevelConfig *level_cfg = LOGIC_CONFIG->GetMountOpConfig().GetLevelConfig(m_mount_param.level);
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
			CharIntAttrs grade_attrs;

			// 阶数加成
			const MountGradeConfig * grade_config = LOGIC_CONFIG->GetMountOpConfig().GetGradeConfig(m_mount_param.grade);
			if (NULL != grade_config)
			{
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += grade_config->maxhp;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += grade_config->gongji;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += grade_config->fangyu;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += grade_config->mingzhong;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += grade_config->shanbi;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += grade_config->baoji;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += grade_config->jianren;

				if (!m_role->GetMultiMount()->IsOnMount()) // 没有上双人坐骑，才按这边坐骑的速度来算
				{
					grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED] += grade_config->movespeed;
				}

				// 祝福值加成
				if (m_mount_param.grade_bless_val > 0)
				{
					const MountGradeConfig * next_grade_config = LOGIC_CONFIG->GetMountOpConfig().GetGradeConfig(m_mount_param.grade + 1);
					const MountGradeConfig * curr_grade_cfg = LOGIC_CONFIG->GetMountOpConfig().GetGradeConfig(m_mount_param.grade);
					if (NULL != next_grade_config && NULL != curr_grade_cfg && curr_grade_cfg->bless_val_limit > 0)
					{
						double rate = (((double)m_mount_param.grade_bless_val) / curr_grade_cfg->bless_val_limit) * (next_grade_config->bless_addition * ROLE_ATTR_PER);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)((next_grade_config->maxhp - grade_config->maxhp) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)((next_grade_config->gongji - grade_config->gongji) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)((next_grade_config->fangyu - grade_config->fangyu) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)((next_grade_config->mingzhong - grade_config->mingzhong) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)((next_grade_config->shanbi - grade_config->shanbi) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)((next_grade_config->baoji - grade_config->baoji) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)((next_grade_config->jianren - grade_config->jianren) * rate);
					}
				}
			}

			// 特殊形象万分比
			int special_img_per_add = JinjieSysRewardMgr::Instance().GetJinjieSpecialImgExtraAddPer(m_role, JINJIE_TYPE_MOUNT);
			if (special_img_per_add > 0)
			{
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * ROLE_ATTR_PER * special_img_per_add);
			}

			// 仙尊卡加成
			{
				const int add_grade_attrs_per = m_role->GetXianZunKa()->GetAddMountGradeAttrsPer();
				for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_BEGIN; i < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAX; ++i)
				{
					if (CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED == i) continue;

					grade_attrs.m_attrs[i] += static_cast<Attribute>(grade_attrs.m_attrs[i] * ROLE_ATTR_PER * add_grade_attrs_per);
				}
			}

			m_attrs_add.Add(grade_attrs.m_attrs);
		}

		//{
		//	// 星级加成  
		//	const MountUpStarExpCfg * star_level_config = LOGIC_CONFIG->GetMountOpConfig().GetUpStarExpCfg(m_mount_param.star_level);
		//	if (NULL != star_level_config) 
		//	{
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += star_level_config->maxhp;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += star_level_config->gongji;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += star_level_config->fangyu;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += star_level_config->mingzhong;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += star_level_config->shanbi;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += star_level_config->baoji;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += star_level_config->jianren;

		//		if (!m_role->GetMultiMount()->IsOnMount()) // 没有上双人坐骑，才按这边坐骑的速度来算
		//		{
		//			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED] += star_level_config->movespeed;
		//		}
		//	}
		//}

		{
			// 坐骑装备
			int active_equip_grade = LOGIC_CONFIG->GetMountOpConfig().GetActiveEquipGrade();
			if (active_equip_grade <= m_mount_param.grade)
			{
				for (int i = 0; i < MountParam::EQUIP_COUNT; ++i)
				{
					const MountEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetMountOpConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_mount_param.old_equip_level_list[i];
						if (level >= 0 && level < old_equip_cfg->max_level)
						{
							rate += old_equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
				for (int i = 0; i < MountParam::EQUIP_COUNT; ++i)
				{
					const MountEquipConifg *equip_cfg = LOGIC_CONFIG->GetMountOpConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_mount_param.equip_level_list[i];
						if (level >= 0 && level < equip_cfg->max_level)
						{
							rate += equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
			}

			{
				// 至宝加成
				rate += m_role->GetZhiBaoManager()->GetMountAddPer();

				// 勋章加成
				rate += m_role->GetXunZhangManager()->GetMountAddPer();

				// 星座星魂加成
				int xinhun_add_per = 0;
				m_role->GetChineseZodiac()->GetXingHunTotalAddPer(&xinhun_add_per, NULL, NULL, NULL, NULL, NULL, NULL);
				rate += xinhun_add_per;

				// 成长丹加成，只对阶数和等级属性有效
				// 			if (m_mount_param.chengzhangdan_count > 0)
				// 			{
				// 				int percent = LOGIC_CONFIG->GetMountOpConfig().GetChengZhangDanPercent() * m_mount_param.chengzhangdan_count;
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

			if (active_equip_grade <= m_mount_param.grade)
			{
				for (int i = 0; i < MountParam::EQUIP_COUNT; ++i)
				{
					const MountEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetMountOpConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_mount_param.old_equip_level_list[i];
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
				for (int i = 0; i < MountParam::EQUIP_COUNT; ++i)
				{
					const MountEquipConifg *equip_cfg = LOGIC_CONFIG->GetMountOpConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_mount_param.equip_level_list[i];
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
			for (int i = 0; i <= MountParam::MAX_SPECIAL_IMAGE_ID; ++i)
			{
				if (0 != (m_mount_param.active_special_image_flag & (LL_ONE_BIT << i)))
				{

					// 特殊形象进阶
					const int grade = m_mount_param.special_img_grade_list[i];

					const MountSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetMountOpConfig().GetSpecialImgUpgradeCfg(i, grade);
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
			if (m_mount_param.shuxingdan_count > 0)
			{
				const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_MOUNT, 0);
				if (NULL != cfg_item)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * m_mount_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * m_mount_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * m_mount_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * m_mount_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * m_mount_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * m_mount_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * m_mount_param.shuxingdan_count;
				}
			}
		}

		{
			// 技能属性
			for (int i = 0; i < MountParam::SKILL_COUNT; i++)
			{
				if (m_mount_param.skill_level_list[i] > 0)
				{
					const MountSkillConifg *skill_cfg = LOGIC_CONFIG->GetMountOpConfig().GetSkillCfg(i, m_mount_param.skill_level_list[i]);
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

		// 阶数加成百分比
		{
			const MountOtherConfig &other_cfg = LOGIC_CONFIG->GetMountOpConfig().GetOtherCfg();

			if (m_mount_param.grade >= other_cfg.extra_attrs_per_grade && other_cfg.extra_attrs_per > 0)
			{
				for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP; i < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAX; ++i)
				{
					if (CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED == i) continue;

					m_attrs_add.m_attrs[i] += static_cast<Attribute>(m_attrs_add.m_attrs[i] * ROLE_ATTR_PER *  other_cfg.extra_attrs_per);
				}
			}
		}

		// 其他百分比属性加成，与上面的全属性加成加算
		{
			m_attrs_add.AddAttrs(&other_per_add_attr);
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_MOUNT, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_MOUNT, m_other_capability);

	m_mount_param.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_MOUNT);

	if (this->IsOnMount())		// 如果骑乘就全加
	{
		base_add.Add(m_attrs_add.m_attrs);
	}
	else
	{
		for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP; i <= CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN; ++i)
		{
			base_add.m_attrs[i] += m_attrs_add.m_attrs[i];
		}
	}
}

bool MountManager::IsOnMount()
{
	return m_mount_param.IsOnMount();
}

MountParam * MountManager::GetMountParam()
{
	return &m_mount_param;
}

void MountManager::PrintMount(const char *reason, int param1, int param2, int param3, int param4, int param5)
{
	UNSTD_STATIC_CHECK(4 == MountParam::EQUIP_COUNT);
	UNSTD_STATIC_CHECK(4 == MountParam::SKILL_COUNT);

	gamelog::g_log_mount.printf(LL_INFO, "Mount role(%d,%s) %s(%d,%d,%d,%d,%d) "
		"flag:%d, level:%d, grade:%d,%d, used_imageid:%d shuxingdan_count:%d chengzhangdan_count:%d, image_flag:%d, special_image_flag:%d"
		"equip_level_list:%d, %d, %d, %d"
		"skill_level_list:%d, %d, %d, %d",
		m_role->GetUID(), m_role->GetName(),
		reason, param1, param2, param3, param4, param5,
		(int)m_mount_param.mount_flag, (int)m_mount_param.level,
		(int)m_mount_param.grade, (int)m_mount_param.grade_bless_val,
		(int)m_mount_param.used_imageid,
		(int)m_mount_param.shuxingdan_count, (int)m_mount_param.chengzhangdan_count,
		(int)m_mount_param.active_image_flag, (int)m_mount_param.active_special_image_flag,
		(int)m_mount_param.equip_level_list[0], (int)m_mount_param.equip_level_list[1], (int)m_mount_param.equip_level_list[2], (int)m_mount_param.equip_level_list[3],
		(int)m_mount_param.skill_level_list[0], (int)m_mount_param.skill_level_list[1], (int)m_mount_param.skill_level_list[2], (int)m_mount_param.skill_level_list[3]);
}

void MountManager::OnCompleteTask(TaskID task_id)
{
	if (m_mount_param.IsMountActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_MOUNT);

	if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day && fun_open_cfg->task_id == task_id)
	{
		MountFunction::ActiveMount(m_role);
	}
}

void MountManager::OnRoleUpLevel(int level)
{
	if (m_mount_param.IsMountActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_MOUNT);
	if (nullptr != fun_open_cfg && opengame_day >= fun_open_cfg->opengame_day && level >= fun_open_cfg->role_level)
	{
		MountFunction::ActiveMount(m_role);
	}
}

bool MountManager::OnUseShuxingdan(int slot_idx, int use_count)
{
	const MountGradeConfig *grade_cfg = LOGIC_CONFIG->GetMountOpConfig().GetGradeConfig(m_mount_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_MOUNT_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= MountParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_mount_param.IsSpecialImageActive(i))
			continue;
		
		const MountSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetMountOpConfig().GetSpecialImgUpgradeCfg(i,m_mount_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->shuxingdan_count;
		}
	}
	
	if ((m_mount_param.shuxingdan_count + use_count) > (grade_cfg->shuxingdan_limit + special_img_add_count))
	{
		m_role->NoticeNum(errornum::EN_MOUNT_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_MOUNT, 0);
	if (NULL == cfg_item)
	{
		return false;
	}

	if (m_mount_param.shuxingdan_count + use_count > cfg_item->use_limit_num)
	{
		m_role->NoticeNum(errornum::EN_MOUNT_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_mount_param.shuxingdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	this->SendMountInfo();

	return true;
}

bool MountManager::OnUseChengzhangdan(int use_count)
{
	const MountGradeConfig *grade_cfg = LOGIC_CONFIG->GetMountOpConfig().GetGradeConfig(m_mount_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= MountParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_mount_param.IsSpecialImageActive(i))
			continue;

		const MountSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetMountOpConfig().GetSpecialImgUpgradeCfg(i,m_mount_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->chengzhangdan_count;
		}
	}

	if ((m_mount_param.chengzhangdan_count + use_count) > (grade_cfg->chengzhangdan_limit + special_img_add_count))
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_mount_param.chengzhangdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	this->SendMountInfo();

	return true;
}

bool MountManager::UseTemporaryImage(int imageid)
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (0 != m_mount_param.temporary_imageid_invalid_time && now_sec > m_mount_param.temporary_imageid_invalid_time)
	{
		m_role->NoticeNum(errornum::EN_MOUNT_TEMPORARY_IMAGE_TIME_LIMIT);
		return false;
	}

	if(0 != imageid && 0 != m_mount_param.temporary_imageid_has_select && imageid != m_mount_param.temporary_imageid_has_select)
	{
		return false;
	}

	m_mount_param.temporary_imageid = imageid;

	if (0 != imageid && 0 == m_mount_param.temporary_imageid_has_select)
	{
		m_mount_param.temporary_imageid_has_select = imageid;
	}

	if (0 != imageid && 0 == m_mount_param.temporary_imageid_invalid_time)
	{
		m_mount_param.temporary_imageid_invalid_time = now_sec + LOGIC_CONFIG->GetMountOpConfig().GetTemporaryImageValidTime();
	}

	if (this->IsOnMount())
	{
		Protocol::SCMountAppeChange mac;
		mac.objid = m_role->GetId();
		mac.mount_appeid = m_mount_param.temporary_imageid > 0 ? m_mount_param.temporary_imageid : m_mount_param.used_imageid;

		if (NULL != m_role->GetScene()) 
		{
			m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&mac, sizeof(mac));
		}

		m_role->RefreshApperance(false);
	}

	this->SendMountInfo();

	return true;
}

bool MountManager::MountCanFly()
{
	return false;
// 	if (!LOGIC_CONFIG->GetMountOpConfig().MountCanFly(m_mount_param.flyup_use_imageid))
// 	{
// 		return false;
// 	}
// 	
// 	if (!m_role->GetScene()->InCommonScene() || m_role->GetScene()->InCangBaoMiJing() || m_role->GetScene()->InShiFangShiJie() || m_role->GetScene()->InQinYuanScene())
// 	{
// 		m_role->NoticeNum(errornum::EN_MOUNT_CUR_SCENE_CAN_NOT_FLY);
// 		return false;
// 	}
// 
// 	if (m_role->GetMultiMount()->IsOnMount())
// 	{
// 		m_role->NoticeNum(errornum::EN_MULTI_MOUNT_CANNOT_FLY);
// 		return false;
// 	}
// 
// 	return true;
}


int MountManager::RefreshMountMinEquipLevel()
{
	int min = m_mount_param.equip_level_list[0];

	for (int i = 1; i < MountParam::EQUIP_COUNT; ++i)
	{
		min = m_mount_param.equip_level_list[i] < min ? m_mount_param.equip_level_list[i] : min;
	}

	return min;
}