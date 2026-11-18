#include "activityjinghuahusong.hpp"
#include "scene/speciallogic/worldspecial/jinghuahusongmgr.hpp"
#include "engineadapter.h"

ActivityJinghuaHusong::ActivityJinghuaHusong(ActivityManager *activity_manager)
	: Activity(activity_manager, ACTIVITY_TYPE_JINGHUA_HUSONG)
{
	
}

ActivityJinghuaHusong::~ActivityJinghuaHusong()
{

}

void ActivityJinghuaHusong::OnActivityStatusChange(int from_status, int to_status)
{
	Activity::OnActivityStatusChange(from_status, to_status);
	switch (to_status)
	{
	case ACTIVITY_STATUS_OPEN:
		{
			JingHuaHuSongMgr::Instance().SetNextRefreshTime(static_cast<UInt32>(EngineAdapter::Instance().Time()));
		}
		break;

	case ACTIVITY_STATUS_CLOSE:
		{
			JingHuaHuSongMgr::Instance().OnFinish();
		}
		break;

	default:
		break;
	}
}

