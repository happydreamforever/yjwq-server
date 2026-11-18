#include "randactivitylimittimerebate.hpp"
#include "gameworld/global/worldstatus/worldstatus.hpp"
RandActivityLimitTimeRebate::RandActivityLimitTimeRebate(RandActivityManager *rand_activity_manager) : RandActivity(rand_activity_manager, RAND_ACTIVITY_TYPE_LIMIT_TIME_REBATE)
{

}

RandActivityLimitTimeRebate::~RandActivityLimitTimeRebate()
{

}



CrossFishingCalcTopTimerCallback::CrossFishingCalcTopTimerCallback(int rank, int uid) : m_rank(rank), m_uid(uid)
{

}

CrossFishingCalcTopTimerCallback::~CrossFishingCalcTopTimerCallback()
{
}

void CrossFishingCalcTopTimerCallback::OnTimer()
{
	WorldStatus::Instance().SetCrossFishingTopRankUid(m_rank, m_uid);
}
