#include "other/roleactivity/roleactivity.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "obj/character/role.h"
#include "engineadapter.h"

void RoleActivity::OnRAChongzhiRank2Chongzhi(int gold_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_RANK_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_RANK_2);

	m_activity_info.ra_chongzhi_rank2_chongzhi_num += gold_num;
	m_activity_info.ra_chongzhi_rank2_chongzhi_last_timestamp = static_cast<int>(EngineAdapter::Instance().Time());

	this->SendRAChongzhiRank2Info();
}

void RoleActivity::SendRAChongzhiRank2Info()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_RANK_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_RANK_2);

	Protocol::SCRAChongzhiRank2Info czai;

	czai.chongzhi_num = m_activity_info.ra_chongzhi_rank2_chongzhi_num;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&czai, sizeof(czai));
}
