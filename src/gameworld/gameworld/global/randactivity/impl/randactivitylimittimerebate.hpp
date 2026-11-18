#ifndef __RANDACTIVITY_LIMIT_TIME_REBATE_HPP__ 
#define __RANDACTIVITY_LIMIT_TIME_REBATE_HPP__

#include "global/randactivity/randactivity.hpp"

class RandActivityLimitTimeRebate : public RandActivity
{
public:
	RandActivityLimitTimeRebate(RandActivityManager *rand_activity_manager);
	virtual ~RandActivityLimitTimeRebate();
};

// 跨服称号计算定时器
class CrossFishingCalcTopTimerCallback : public ITimerCallback
{
public:
	CrossFishingCalcTopTimerCallback(int rank, int uid);
	virtual ~CrossFishingCalcTopTimerCallback();

	virtual void OnTimer();
	virtual void Free() { delete this; }

private:

	int m_rank;
	int m_uid;
};

#endif	//__RANDACTIVITY_LIMIT_TIME_REBATE_HPP__