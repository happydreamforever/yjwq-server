#ifndef __ACTIVITY_WEDDING_APPLY_HPP__
#define __ACTIVITY_WEDDING_APPLY_HPP__

#include "global/activity/activity.hpp"

class ActivityWeddingApply : public Activity
{
public:
	ActivityWeddingApply(ActivityManager *activity_manager);
	virtual ~ActivityWeddingApply();

	virtual void Update(unsigned long interval, time_t now_second);

private:
	int old_activity_status;
};

#endif // __ACTIVITY_WEDDING_APPLY_HPP__

