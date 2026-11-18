#include "other/roleactivity/roleactivity.hpp"
#include "other/route/mailroute.hpp"
#include "item/knapsack.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "protocal/msgactivity.hpp"
#include "engineadapter.h"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"

void RoleActivity::OnRACrazyGiftReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CRAZY_GIFT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CRAZY_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_CRAZY_GIFT_REQ_TYPE_INFO:
		{
			this->SendRACrazyGiftInfo();
		}
		break;

	case Protocol::RA_CRAZY_GIFT_REQ_TYPE_BUY:
		{
			this->OnRACrazyGiftBuyGift(param1, param2);
		}
		break;

	default:
		break;
	}
}

void RoleActivity::OnRACrazyGiftBuyGift(int gift_type, int seq)
{
	if (gift_type < 0 || gift_type >= RA_CRAZY_GIFT_GIFT_TYPE_MAX || seq < 0 || seq >= RA_CRAZY_GIFT_CFG_COUNT_MAX)
	{
		return;
	}

	const RandActivityCrazyGiftCfg::GiftCfg *gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetCrazyGiftCfg(gift_type, seq);
	if (nullptr == gift_cfg)
	{
		return;
	}

	if (m_activity_info.ra_crazy_gift_gift_buy_info_list[gift_type].buy_times_list[seq] >= gift_cfg->max_buy_times)
	{
		m_role->NoticeNum(errornum::EN_RA_CRAZY_GIFT_BUY_GIFT_TIMES_LIMIT);
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(gift_cfg->need_gold, "RoleActivity::OnRACrazyGiftBuyGift"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	++m_activity_info.ra_crazy_gift_gift_buy_info_list[gift_type].buy_times_list[seq];

	if (m_role->GetKnapsack()->CheckEmptyGridNoLessThan(gift_cfg->item_count))
	{
		m_role->GetKnapsack()->PutList(gift_cfg->item_count, gift_cfg->reward_item_list, PUT_REASON_RA_CRAZY_GIFT_BUY);
	}
	else
	{
		static MailContentParam contentparam; contentparam.Reset();

		for (int i = 0; i < gift_cfg->item_count && i < MAX_ATTACHMENT_ITEM_NUM; ++i)
		{
			contentparam.AddItem(gift_cfg->reward_item_list[i]);
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_crazy_gift_mail_content,
			RAND_ACTIVITY_TYPE_CRAZY_GIFT);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}

	this->SendRACrazyGiftInfo();
}

void RoleActivity::SendRACrazyGiftInfo()
{
	static Protocol::SCRACrazyGiftInfo cgi;

	UNSTD_STATIC_CHECK(sizeof(cgi.gift_buy_info_list) == sizeof(m_activity_info.ra_crazy_gift_gift_buy_info_list));
	memcpy(cgi.gift_buy_info_list, m_activity_info.ra_crazy_gift_gift_buy_info_list, sizeof(cgi.gift_buy_info_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cgi, sizeof(cgi));
}
