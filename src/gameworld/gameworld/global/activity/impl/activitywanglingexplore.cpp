#include "activitywanglingexplore.h"

ActivityWangLingExplore::ActivityWangLingExplore(ActivityManager *activity_manager)
: Activity(activity_manager, ACTIVITY_TYPE_WANGLINGEXPLORE)
{

}

ActivityWangLingExplore::~ActivityWangLingExplore()
{

}

void ActivityWangLingExplore::OnActivityStatusChange(int from_status, int to_status)
{
	Activity::OnActivityStatusChange(from_status, to_status);
}