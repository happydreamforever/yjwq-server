#include "gameworld/other/roleactivity/roleactivity.hpp"
#include "gameworld/scene/activityshadow/activityshadow.hpp"
#include "gameworld/engineadapter.h"
#include "gameworld/item/itempool.h"
#include "gameworld/item/knapsack.h"
#include "gameworld/obj/character/role.h"
#include "gameworld/config/logicconfigmanager.hpp"
#include "gameworld/config/activityconfig/randactivityconfig.hpp"
#include "gameworld/other/route/mailroute.hpp"

#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"

void RoleActivity::OnRAExpenseNiceGift2OperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT_2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT_2);

	switch (opera_type)
	{
	case Protocol::RA_EXPENSE_NICE_GIFT2_OPERA_TYPE_QUERY_INFO:
		{
			this->SendRAExpenseNiceGift2Info();
		}
		break;

	case Protocol::RA_EXPENSE_NICE_GIFT2_OPERA_TYPE_YAO:
		{
			this->OnRAExpenseNiceGift2YaoJiang();
		}
		break;

	case Protocol::RA_EXPENSE_NICE_GIFT2_OPERA_TYPE_FETCH_TOTAL_REWARD:
		{
			this->OnRAExpenseNiceGift2FetchGrandTotalReward(param);
		}
		break;

	case Protocol::RA_EXPENSE_NICE_GIFT2_OPERA_TYPE_FETCH_REWARD:
		{
			this->OnRAExpenseNiceGift2FetchReward();
		}
		break;
	}

}

void RoleActivity::SendRAExpenseNiceGift2Info()
{
	Protocol::SCRAExpenseNiceGift2Info scraengi;

	scraengi.grand_total_consume_gold_num = m_activity_info.ra_expense_nice_gift2_consume_gold_num;
	scraengi.yao_jiang_num = m_activity_info.ra_expense_nice_gift2_rest_choujiang_times;
	scraengi.reward_has_fetch_flag = m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag;
	scraengi.reward_can_fetch_flag = m_activity_info.ra_expense_nice_gift2_grand_total_can_fetch_flag;
	scraengi.get_choujiang_times = m_activity_info.ra_expense_nice_gift2_get_choujiang_times;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scraengi, sizeof(scraengi));
}

void RoleActivity::OnRAExpenseNiceGift2YaoJiang()
{
	if (m_activity_info.ra_expense_nice_gift2_rest_choujiang_times <= 0)
	{
		m_role->NoticeNum(errornum::EN_EXPENSE_NICE_GIFT_NOT_TIMES);
		return;
	}

	const RandActivityExpenseNiceGift2LotteryDrawCfg::RewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2LotteryDrawReward();
	if (nullptr == reward_cfg)
	{
		return;
	}

	m_activity_info.ra_expense_nice_gift2_reward_num = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2RewardNum(reward_cfg->num_type);
	if (0 == m_activity_info.ra_expense_nice_gift2_reward_num)
	{
		return;
	}

	--m_activity_info.ra_expense_nice_gift2_rest_choujiang_times;
	m_activity_info.ra_expense_nice_gift2_reward_seq = reward_cfg->seq;

	Protocol::SCRAExpenseNiceGift2ResultInfo scraengri;
	scraengri.reward_item_id = reward_cfg->reward_item.item_id;
	scraengri.reward_item_num = m_activity_info.ra_expense_nice_gift2_reward_num;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scraengri, sizeof(scraengri));

	this->SendRAExpenseNiceGift2Info();
}

void RoleActivity::OnRAExpenseNiceGift2FetchReward()
{
	const RandActivityExpenseNiceGift2LotteryDrawCfg::RewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2RewardCfgBySeq(m_activity_info.ra_expense_nice_gift2_reward_seq);
	if (nullptr == reward_cfg)
	{
		return;
	}

	const ItemBase *itembase = ItemPool::Instance()->GetItem(reward_cfg->reward_item.item_id);
	if (nullptr == itembase)
	{
		return;
	}

	int pile_limit = itembase->GetPileLimit();

	int need_grid = m_activity_info.ra_expense_nice_gift2_reward_num / pile_limit;

	if ((m_activity_info.ra_expense_nice_gift2_reward_num % pile_limit) != 0)
	{
		++need_grid;
	}

	ItemConfigData reward_item(reward_cfg->reward_item.item_id, reward_cfg->reward_item.is_bind, m_activity_info.ra_expense_nice_gift2_reward_num);

	// 消耗
	{
		m_activity_info.ra_expense_nice_gift2_reward_seq = 0;
		m_activity_info.ra_expense_nice_gift2_reward_num = 0;
	}

	// 给予
	if (m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_grid))
	{
		m_role->GetKnapsack()->Put(reward_item, PUT_REASON_EXPENSE_NICE_GIFT_REWARD);
	}
	else
	{
		static MailContentParam contentparam; contentparam.Reset();

		contentparam.item_list[contentparam.item_count].item_id = reward_item.item_id;
		contentparam.item_list[contentparam.item_count].num = m_activity_info.ra_expense_nice_gift2_reward_num;
		contentparam.item_list[contentparam.item_count].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
		contentparam.item_list[contentparam.item_count].invalid_time = itembase->CalInvalidTime();
		++contentparam.item_count;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_expense_nice_gift_mail_content);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAExpenseNiceGiftYaoJiang user[%d, %s] reward_item_id[%d] reward_iten_num[%d] consume_gold_num[%d]",
		m_role->GetUID(), m_role->GetName(), (int)reward_cfg->reward_item.item_id, m_activity_info.ra_expense_nice_gift2_reward_num, (int)m_activity_info.ra_expense_nice_gift2_consume_gold_num);
}

void RoleActivity::OnRAExpenseNiceGift2FetchGrandTotalReward(int seq)
{
	if (0 == (m_activity_info.ra_expense_nice_gift2_grand_total_can_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int activity_day_interval = GetDayIndex(m_activity_info.ra_expense_nice_gift2_begin_timestamp, m_activity_info.ra_expense_nice_gift_join_timestamp) + 1;

	const RandActivityExpenseNiceGift2GrandTotal::RewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2GrandTotalReward(seq, activity_day_interval);
	if (nullptr == reward_cfg)
	{
		return;
	}

	if (m_activity_info.ra_expense_nice_gift2_consume_gold_num < reward_cfg->need_consume_gold)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag |= 1 << seq;

	if (m_role->GetKnapsack()->CheckEmptyGridNoLessThan(MAX_ATTACHMENT_ITEM_NUM))
	{
		m_role->GetKnapsack()->PutList(reward_cfg->reward_item_count, reward_cfg->reward_item_list, PUT_REASON_EXPENSE_NICE_GIFT_REWARD);
	}
	else
	{
		static MailContentParam contentparam; contentparam.Reset();

		for (int i = 0; i < reward_cfg->reward_item_count && i < MAX_ATTACHMENT_ITEM_NUM && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM; ++i)
		{
			const ItemBase *item_base = ITEMPOOL->GetItem(reward_cfg->reward_item_list[i].item_id);
			if (item_base != nullptr)
			{
				contentparam.item_list[contentparam.item_count].item_id = reward_cfg->reward_item_list[i].item_id;
				contentparam.item_list[contentparam.item_count].num = reward_cfg->reward_item_list[i].num;
				contentparam.item_list[contentparam.item_count].is_bind = (reward_cfg->reward_item_list[i].is_bind) ? 1 : 0;
				contentparam.item_list[contentparam.item_count].invalid_time = item_base->CalInvalidTime();
				++contentparam.item_count;
			}
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_expense_nice_gift_mail_content);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}

	this->SendRAExpenseNiceGift2Info();
}

void RoleActivity::OnRAExpenseNiceGift2ConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT_2);

	m_activity_info.ra_expense_nice_gift2_consume_gold_num += consume_gold;
	m_activity_info.ra_expense_nice_gift_join_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	const int max_active_reward_seq = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2MaxActiveRewardSeq((int)m_activity_info.ra_expense_nice_gift2_consume_gold_num);

	// 从1开始
	for (int i = 1; i <= max_active_reward_seq; ++i)
	{
		m_activity_info.ra_expense_nice_gift2_grand_total_can_fetch_flag |= (1 << i);
	}

	const int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2ConsumeGoldNum();
	const int expense_nice_gift_max_choujiang_times_limit = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2MaxChoujiangTimes();

	if (m_activity_info.ra_expense_nice_gift2_get_choujiang_times < expense_nice_gift_max_choujiang_times_limit && need_gold > 0)
	{
		consume_gold += m_activity_info.ra_expense_nice_gift2_rest_consume_gold_num;

		if (consume_gold >= need_gold)
		{
			const int old_get_choujiang_times = m_activity_info.ra_expense_nice_gift2_get_choujiang_times;
			m_activity_info.ra_expense_nice_gift2_get_choujiang_times += consume_gold / need_gold;

			if (m_activity_info.ra_expense_nice_gift2_get_choujiang_times > expense_nice_gift_max_choujiang_times_limit)
			{
				m_activity_info.ra_expense_nice_gift2_get_choujiang_times = expense_nice_gift_max_choujiang_times_limit;
			}

			if (m_activity_info.ra_expense_nice_gift2_rest_choujiang_times > expense_nice_gift_max_choujiang_times_limit)
			{
				m_activity_info.ra_expense_nice_gift2_rest_choujiang_times = expense_nice_gift_max_choujiang_times_limit;
			}

			m_activity_info.ra_expense_nice_gift2_rest_choujiang_times += m_activity_info.ra_expense_nice_gift2_get_choujiang_times - old_get_choujiang_times;
			m_activity_info.ra_expense_nice_gift2_rest_consume_gold_num = consume_gold % need_gold;
		}
		else if (consume_gold > 0 && consume_gold < need_gold)
		{
			m_activity_info.ra_expense_nice_gift2_rest_consume_gold_num = consume_gold;
		}
	}

	this->SendRAExpenseNiceGift2Info();
}
