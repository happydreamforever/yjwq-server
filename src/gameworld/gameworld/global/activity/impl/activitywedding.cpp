

#include "activitywedding.hpp"
#include "servercommon/qingyuandef.hpp"
#include "scene/speciallogic/worldspecial/specialhunyan.hpp"
#include "config/logicconfigmanager.hpp"
#include "world.h"
#include "servercommon/struct/global/worldstatus2param.hpp"
#include "gameworld/global/worldstatus2/worldstatus2.hpp"
#include "other/qingyuan/qingyuanconfig.hpp"

ActivityWedding::ActivityWedding(ActivityManager *activity_manager)
	: Activity(activity_manager, ACTIVITY_TYPE_WEDDING), old_activity_status(0)
{
	
}

ActivityWedding::~ActivityWedding()
{

}

void ActivityWedding::Update(unsigned long interval, time_t now_second)
{
	/*
	*	婚宴每天可以开启23场（1:00-23:00）
	*	按配置进入对应的活动状态
	*	在每个时间段内如果有预约婚宴开启婚宴副本
	*/
	WeddingParam &wedding_param = WorldStatus2::Instance().GetWeddingParam();
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int zero_time =static_cast<unsigned int>(GetZeroTime(now));

	int cur_wedding_seq = -1;

	const WeddingYuYueTimeCfg &time_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTime();

	// 计算当前时间对应婚礼索引
	for (int i = WEDDING_YUYUE_TIME_MAX - 1; i >= 0; -- i)
	{
		if (now >= zero_time + time_cfg.cfg_list[i].apply_time)
		{
			cur_wedding_seq = time_cfg.cfg_list[i].seq;
			break;
		}
	}

	if (cur_wedding_seq < 0 || cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX)
	{
		return;
	}

	// 计算婚宴时间戳
	unsigned int begin_time = time_cfg.cfg_list[cur_wedding_seq].begin_time;
	unsigned int standby_time = time_cfg.cfg_list[cur_wedding_seq].begin_time + hunyan_cfg.standby_s;
	unsigned int end_time = time_cfg.cfg_list[cur_wedding_seq].end_time;

	if (!wedding_param.yuyue_info[cur_wedding_seq].is_has_done)
	{
		if (now >= zero_time + begin_time &&
			now <= zero_time + end_time &&
			0 != wedding_param.yuyue_info[cur_wedding_seq].role_id &&
			0 != wedding_param.yuyue_info[cur_wedding_seq].lover_role_id)
		{		
			SpecialHunyan *hunyan_scene = World::GetInstWorld()->GetSceneManager()->GetSpecialHunyan(COMMON_SCENE_KEY, true);
			
			if (NULL != hunyan_scene && m_next_status_switch_time == 0)
			{
				m_activity_status = ACTIVITY_STATUS_STANDY;
				// 设置活动准备时间戳
				m_next_status_switch_time = zero_time + standby_time;
				hunyan_scene->OnHunyanStandBy();
			}
		}
	}

	SpecialHunyan *hunyan_scene = World::GetInstWorld()->GetSceneManager()->GetSpecialHunyan(COMMON_SCENE_KEY);
	if (NULL != hunyan_scene && now >= m_next_status_switch_time)
	{
		if (ACTIVITY_STATUS_STANDY == m_activity_status)
		{
			m_activity_status = ACTIVITY_STATUS_OPEN;
			// 设置活动结束时间戳
			m_next_status_switch_time = zero_time + end_time;
			hunyan_scene->OnHunyanStart();
		}
		// 关闭活动
		else if (ACTIVITY_STATUS_OPEN == m_activity_status)
		{
			m_activity_status = ACTIVITY_STATUS_CLOSE;
			hunyan_scene->OnHunyanStop();
			m_next_status_switch_time = 0;
		}
	}

	// 活动时间已过，设置活动关闭状态
	if (now > (zero_time + end_time) && m_activity_status != ACTIVITY_STATUS_CLOSE)
	{
		m_activity_status = ACTIVITY_STATUS_CLOSE;
	}
	
	// 活动状态改变通知
	if (old_activity_status != m_activity_status)
	{
		this->NotfiyActivityStatus(true);
		old_activity_status = m_activity_status;
	}
}

inline bool ActivityWedding::IsValidHunyanIdx(int hunyan_idx)
{
	return hunyan_idx >= 0 && hunyan_idx < WEDDING_HUNYAN_MAX_COUNT;
}

bool ActivityWedding::AddRoleIdIntoGuestList(int uid, int hunyan_idx)
{
	if (!IsValidHunyanIdx(hunyan_idx))
	{
		return false;
	}
	auto iter = guest_role_id_list[hunyan_idx].find(uid);
	if (iter != guest_role_id_list[hunyan_idx].end())
	{
		// 已在宾客列表
		return false;
	}
	guest_role_id_list[hunyan_idx].insert(uid);
	return true;
}

bool ActivityWedding::RemoveRoleIdIntoGuestList(int uid, int hunyan_idx)
{
	if (!IsValidHunyanIdx(hunyan_idx))
	{
		return false;
	}
	auto iter = guest_role_id_list[hunyan_idx].find(uid);
	if (iter != guest_role_id_list[hunyan_idx].end())
	{
		guest_role_id_list[hunyan_idx].erase(iter);
		return true;
	}

	return false;
}

bool ActivityWedding::RoleIdIsInGuestList(int uid, int hunyan_idx)
{
	if (!IsValidHunyanIdx(hunyan_idx))
	{
		return false;
	}
	auto iter = guest_role_id_list[hunyan_idx].find(uid);
	if (iter != guest_role_id_list[hunyan_idx].end())
	{
		return true;
	}
	return false;
}

void ActivityWedding::ClearGuestListByHunyanIdx(int hunyan_idx)
{
	guest_role_id_list[hunyan_idx].clear();
}

const std::set<int>& ActivityWedding::GetGuestListByIdx(int hunyan_idx)
{
	return guest_role_id_list[hunyan_idx];
}

