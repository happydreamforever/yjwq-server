

#include "activityweddingapply.hpp"
#include "servercommon/qingyuandef.hpp"
#include "config/logicconfigmanager.hpp"
#include "world.h"
#include "servercommon/struct/global/worldstatus2param.hpp"
#include "gameworld/global/worldstatus2/worldstatus2.hpp"
#include "other/qingyuan/qingyuanconfig.hpp"

ActivityWeddingApply::ActivityWeddingApply(ActivityManager *activity_manager)
	: Activity(activity_manager, ACTIVITY_TYPE_WEDDING_APPLY), old_activity_status(0)
{
	
}

ActivityWeddingApply::~ActivityWeddingApply()
{

}

void ActivityWeddingApply::Update(unsigned long interval, time_t now_second)
{
	WeddingParam &wedding_param = WorldStatus2::Instance().GetWeddingParam();
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int zero_time =static_cast<unsigned int>(GetZeroTime(now));

	int cur_wedding_seq = -1;

	const WeddingYuYueTimeCfg &time_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTime();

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

	unsigned int begin_standby_time = time_cfg.cfg_list[cur_wedding_seq].apply_time;
	if (!wedding_param.yuyue_info[cur_wedding_seq].is_has_done)
	{
		if (now >= zero_time +  begin_standby_time &&
			now <= zero_time + begin_standby_time + 3600 - (hunyan_cfg.standby_s + hunyan_cfg.start_s) &&
			0 != wedding_param.yuyue_info[cur_wedding_seq].role_id &&
			0 != wedding_param.yuyue_info[cur_wedding_seq].lover_role_id)
		{		
			if (ACTIVITY_STATUS_CLOSE == m_activity_status)
			{
				m_activity_status = ACTIVITY_STATUS_STANDY;
				m_next_status_switch_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + hunyan_cfg.standby_s + hunyan_cfg.start_s;
			}
		}
	}

	if (ACTIVITY_STATUS_STANDY == m_activity_status && now >= m_next_status_switch_time)
	{
		m_activity_status = ACTIVITY_STATUS_CLOSE;
		m_next_status_switch_time = 0;
	}

	if (old_activity_status != m_activity_status)
	{
		this->NotfiyActivityStatus(true);
		old_activity_status = m_activity_status;
	}
}

