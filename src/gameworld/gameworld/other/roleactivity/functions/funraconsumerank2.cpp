#include "other/roleactivity/roleactivity.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "obj/character/role.h"
#include "engineadapter.h"

void RoleActivity::OnRAConsumeGoldRank2ConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK_2);

	m_activity_info.ra_consume_gold_rank2_consume_gold_num += consume_gold;
	m_activity_info.ra_consume_gold_rank2_consume_last_timestamp = static_cast<int>(EngineAdapter::Instance().Time());

	this->SendRAConsumeGoldRank2Info();
}

void RoleActivity::SendRAConsumeGoldRank2Info()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK_2);

	Protocol::SCRAConsumeGoldRank2Info cai;

	cai.consume_gold_num = m_activity_info.ra_consume_gold_rank2_consume_gold_num;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cai, sizeof(cai));
}
