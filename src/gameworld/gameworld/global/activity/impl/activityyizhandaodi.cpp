#include "activityyizhandaodi.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/yizhandaodiconfig.hpp"
#include "global/worldstatus/worldstatus.hpp"

ActivityYiZhanDaoDi::ActivityYiZhanDaoDi(ActivityManager *activity_manager)
	: Activity(activity_manager, ACTIVITY_TYPE_YIZHANDAODI), m_room_count(0)
{
	
}

ActivityYiZhanDaoDi::~ActivityYiZhanDaoDi()
{

}

void ActivityYiZhanDaoDi::CheckFirstThreeRankUser(YiZhanDaoDiUserRankItem rank_list[], int list_len)
{
	if (list_len != YIZHANDAODI_REWARD_TITLE_RANK_COUNT)
	{
		return;
	}

	YiZhanDaoDiUserRankItem sort_list[YIZHANDAODI_REWARD_TITLE_RANK_COUNT];

	int left_count = 0, right_count = 0;
	for (int i = 0; i < YIZHANDAODI_REWARD_TITLE_RANK_COUNT; ++i)
	{
		if (m_total_rank_list[left_count].jisha_count < rank_list[right_count].jisha_count)
		{
			sort_list[i] = rank_list[right_count++];
		}
		else
		{
			sort_list[i] = m_total_rank_list[left_count++];
		}
	}


	for (int i = 0; i < YIZHANDAODI_REWARD_TITLE_RANK_COUNT; ++i)
	{
		m_total_rank_list[i] = sort_list[i];
	}

	++m_room_count;
	if (m_room_count >= ACTIVITY_ROOM_MAX)
	{
		m_room_count = 0;

		for (int i = 0; i < YIZHANDAODI_REWARD_TITLE_RANK_COUNT; ++i)
		{
			WorldStatus::Instance().SetYiZhanDaoDiKingUserId(UidToInt(m_total_rank_list[i].user_id), i);
		}

		WorldStatus::Instance().SendYizhanDaoDiKingUserId(NULL);
	}
}

void ActivityYiZhanDaoDi::OnActivityStatusChange(int from_status, int to_status)
{
	if (to_status == ACTIVITY_STATUS_CLOSE)
	{
		for (int i = 0; i < YIZHANDAODI_REWARD_TITLE_RANK_COUNT; ++i)
		{
			m_total_rank_list[i].jisha_count = 0;
			m_total_rank_list[i].dead_count = 0;
			memset(m_total_rank_list[i].user_name, 0, sizeof(m_total_rank_list[i].user_name));
			m_total_rank_list[i].user_id = UserID();
		}
	}

	Activity::OnActivityStatusChange(from_status, to_status);
}

bool ActivityYiZhanDaoDi::IsRecordRoomStatus(int *activity_sceneid)
{
	Posi enterpos(0, 0);
	if (NULL != activity_sceneid) *activity_sceneid = LOGIC_CONFIG->GetYiZhanDaoDiConfig().GetEnterPos(&enterpos);
	return true;
}


