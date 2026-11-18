#include "crossactivitymining.hpp"
#include "servercommon/serverconfig/crossminingconfig.hpp"
#include "crossuser/crossuser.h"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "crossserver.h"
#include "crossserver/engineadapter.h"

CrossActivityMining::CrossActivityMining(CrossActivityManager *cross_activity_manager)
	: CrossActivity(cross_activity_manager, CROSS_ACTIVITY_TYPE_MINING), m_open_cfg_idx(0)
{
}

CrossActivityMining::~CrossActivityMining()
{
}

void CrossActivityMining::Init()
{
	m_status_end_time = this->CalcActivityNextOpenTime();
	m_is_init_finish = true;
}

void CrossActivityMining::Update(unsigned long interval, time_t now_second)
{
	CrossActivity::Update(interval, now_second);

	if (ACTIVITY_STATUS_OPEN != m_activity_status)
	{
		return;
	}
}

void CrossActivityMining::OnDayChange()
{
}

void CrossActivityMining::OnCrossUserLogin(CrossUser *cross_user)
{
	if (NULL == cross_user) return;

	if (ACTIVITY_STATUS_CLOSE == m_activity_status)
	{
		return;
	}

	UserID user_id = IntToUid(cross_user->GetCrossUid());
	if (CROSS_ACTIVITY_TYPE_MINING != GetCrossUserCrossActivityType(user_id))
	{
		return;
	}

	crossgameprotocal::CrossGameCrossActivityGotoScene cg_cross_act_goto_scene;
	cg_cross_act_goto_scene.cross_uid = cross_user->GetCrossUid();
	cg_cross_act_goto_scene.cross_activity_type = CROSS_ACTIVITY_TYPE_MINING;
	
	CrossServer::GetInstCrossServer()->SendToHiddenGameWorld((const char*)&cg_cross_act_goto_scene, sizeof(cg_cross_act_goto_scene));
}

bool CrossActivityMining::CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id)
{
	return true;
}

time_t CrossActivityMining::CalcActivityNextOpenTime()
{
	if (!CrossMiningConfig::Instance().GetOtherCfg().is_open)
	{
		return 0;
	}

	CrossMiningActivityOpenTimeInfo cfg_list[CROSS_ACTIVITY_OPEN_TIME_CFG_MAX_COUNT];
	int cfg_count = CrossMiningConfig::Instance().GetOpenActivityConfigList(cfg_list);

	int min_interval = INT_MAX;
	int min_locate_idx = 0;
	for (int index = 0; index < cfg_count; ++index)
	{
		CrossMiningActivityOpenTimeInfo &open_cfg = cfg_list[index];
		int interval = EngineAdapter::Instance().NextWeekInterval(open_cfg.activity_week_day,
			open_cfg.activity_ready_time / 100, open_cfg.activity_ready_time % 100, 0);

		if (interval < min_interval)
		{
			min_interval = interval;
			min_locate_idx = index;
		}
	}

	m_open_cfg_idx = min_locate_idx;

	return EngineAdapter::Instance().Time() + min_interval;
}

void CrossActivityMining::OnChangeToNextStatus()
{
	if (!CrossMiningConfig::Instance().GetOtherCfg().is_open)
	{
		m_activity_status = ACTIVITY_STATUS_CLOSE;
		m_status_end_time = 0;
		return;
	}

	// 设置默认的等待时间跟开启时间
	int ready_dur_s = CROSS_ACTIVITY_DEFAULT_READY_TIME_S;
	int open_dur_s = CROSS_ACTIVITY_DEFAULT_OPEN_TIME_S;

	CrossMiningActivityOpenTimeInfo *open_cfg = CrossMiningConfig::Instance().GetActivityOpenTimeInfo(m_open_cfg_idx);
	if (NULL != open_cfg)
	{
		ready_dur_s = open_cfg->ready_dur_s;
		open_dur_s = open_cfg->open_dur_s;
	}

	if (ACTIVITY_STATUS_CLOSE == m_activity_status)
	{
		int standby_time = ready_dur_s;
		if (standby_time > 0)
		{
			m_activity_status = ACTIVITY_STATUS_STANDY;
			m_status_end_time = EngineAdapter::Instance().Time() + ready_dur_s;
		}
		else
		{
			m_activity_status = ACTIVITY_STATUS_OPEN;
			m_status_end_time = EngineAdapter::Instance().Time() + open_dur_s;

			this->ClearRankTitle();
		}
	}
	else if (ACTIVITY_STATUS_STANDY == m_activity_status)
	{
		m_activity_status = ACTIVITY_STATUS_OPEN;
		m_status_end_time = EngineAdapter::Instance().Time() + open_dur_s;

		this->ClearRankTitle();
	}
	else
	{
		m_activity_status = ACTIVITY_STATUS_CLOSE;
		m_status_end_time = this->CalcActivityNextOpenTime();
	}
}

void CrossActivityMining::OnReceiveInfoSync(crossgameprotocal::GameCrossMiningInfoSync * mis)
{
	if (NULL == mis) return;

	crossgameprotocal::CrossGameMiningInfoSync cgmis;

	cgmis.uid = UidToInt(LongLongToUniqueUserID(mis->unique_user_id).user_id);
	cgmis.get_score = mis->get_score;
	cgmis.rank = mis->rank;

	CrossServer::GetInstCrossServer()->SendToGameWorld(LongLongToUniqueUserID(mis->unique_user_id), (const char*)&cgmis, sizeof(cgmis));
}

void CrossActivityMining::ClearRankTitle()
{
	crossgameprotocal::CrossGameMiningInfoSync cgmis;

	for (int i = 1; i <= CROSS_MINING_TOP_RANK_COUNT_MAX; ++i)
	{
		cgmis.rank = i;
		cgmis.uid = 0;

		CrossServer::GetInstCrossServer()->SendToAllGameWorld((const char *)&cgmis, sizeof(cgmis));
	}
}
