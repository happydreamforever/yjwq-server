#ifndef __ACTIVITY_JINGHUA_HUSONG_HPP__
#define __ACTIVITY_JINGHUA_HUSONG_HPP__

#include "global/activity/activity.hpp"

class ActivityJinghuaHusong : public Activity
{
public:
	ActivityJinghuaHusong(ActivityManager *activity_manager);
	virtual ~ActivityJinghuaHusong();

	virtual void OnActivityStatusChange(int from_status, int to_status);
};

#endif // __ACTIVITY_JINGHUA_HUSONG_HPP__


