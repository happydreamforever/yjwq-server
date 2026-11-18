#include "randactivitymarryme.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "world.h"
#include "obj/character/role.h"

RandActivityMarryMe::RandActivityMarryMe(RandActivityManager *rand_activity_manager)
: RandActivity(rand_activity_manager, RAND_ACTIVITY_TYPE_MARRY_ME)
{

}

RandActivityMarryMe::~RandActivityMarryMe()
{

}

void RandActivityMarryMe::Init(const RandActivityData &data)
{
	RandActivity::Init(data);

	UNSTD_STATIC_CHECK(sizeof(m_data_param) <= sizeof(data.data));

	m_data_param = *((ActivityDataParam *)data.data);
}

void RandActivityMarryMe::GetInitParam(RandActivityData *data)
{
	RandActivity::GetInitParam(data);

	UNSTD_STATIC_CHECK(sizeof(m_data_param) <= sizeof(data->data));

	*((ActivityDataParam *)data->data) = m_data_param;
}

void RandActivityMarryMe::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
}

void RandActivityMarryMe::OnSpecialActivityStatusChange(int from_status, int to_status)
{
	RandActivity::OnSpecialActivityStatusChange(from_status, to_status);

	if (ACTIVITY_STATUS_OPEN == to_status)
	{
		m_data_param.couple_count = 0;
		m_data_param.reward_title_count = 0;

		for (int index = 0; index < RA_MARRY_SHOW_COUPLE_COUNT_MAX; ++ index)
		{
			m_data_param.oga_show_couple_list[index].Reset();
		}
	}
}

void RandActivityMarryMe::OnRoleRewardTitle(Role *role, Role *propose_role)
{
	int index = -1;
	for (int i = 0; i < RA_MARRY_SHOW_COUPLE_COUNT_MAX; i++)
	{
		if (!m_data_param.oga_show_couple_list[i].is_valid())
		{
			index = i;
			break;
		}
	}

	if (index >= 0 && index < RA_MARRY_SHOW_COUPLE_COUNT_MAX && NULL != role && NULL != propose_role)
	{
		m_data_param.oga_show_couple_list[index].SetCouple(role->GetUID(), propose_role->GetUID());
		m_data_param.reward_title_count++;
	}
}

bool RandActivityMarryMe::IsRewardCountLimit()
{
	//if (LOGIC_CONFIG->GetRandActivityCfg().IsMarryMeRewardCountLimit(m_data_param.reward_title_count))
	//{
	//	return true;
	//}

	return false;
}

int RandActivityMarryMe::GetCoupleInfoList(CoupleInfo couple_info_list[RA_MARRY_SHOW_COUPLE_COUNT_MAX])
{
	if (NULL == couple_info_list)
	{
		return 0;
	}
	else
	{
		memcpy(couple_info_list, m_data_param.oga_show_couple_list, sizeof(couple_info_list[0]) * RA_MARRY_SHOW_COUPLE_COUNT_MAX);
	}

	return m_data_param.reward_title_count;
}
