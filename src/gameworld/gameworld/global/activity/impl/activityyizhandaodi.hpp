#ifndef __ACTIVITY_YIZHANDAODI_HPP__
#define __ACTIVITY_YIZHANDAODI_HPP__

#include "global/activity/activity.hpp"

class ActivityYiZhanDaoDi : public Activity
{
public:
	ActivityYiZhanDaoDi(ActivityManager *activity_manager);
	virtual ~ActivityYiZhanDaoDi();

	void CheckFirstThreeRankUser(YiZhanDaoDiUserRankItem rank_list[], int list_len);
	virtual void OnActivityStatusChange(int from_status, int to_status);

protected:
	virtual bool IsRecordRoomStatus(int *activity_sceneid = NULL);

private:
	int m_room_count;

	YiZhanDaoDiUserRankItem m_total_rank_list[YIZHANDAODI_REWARD_TITLE_RANK_COUNT];
};

#endif // __ACTIVITY_YIZHANDAODI_HPP__

