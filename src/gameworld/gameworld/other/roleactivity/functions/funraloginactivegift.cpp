#include "other/roleactivity/roleactivity.hpp"
#include "other/vip/vip.hpp"
#include "item/knapsack.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "protocal/msgactivity.hpp"
#include "engineadapter.h"
#include "servercommon/errornum.h"

void RoleActivity::OnRALoginActiveGiftReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_ACTIVE_GIFT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_ACTIVE_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_LOGIN_ACTIVE_GIFT_REQ_TYPE_INFO :
		{
			this->SendRALoginActiveGiftInfo();
		}
		break;

	case Protocol::RA_LOGIN_ACTIVE_GIFT_REQ_TYPE_FETCH:
		{
			this->OnRALoginActiveGiftFetchLoginReward(param1, param2);
		}
		break;
	}
}

void RoleActivity::OnRALoginActiveGiftFetchLoginReward(int gift_type, int seq)
{
	if (gift_type < 0 || gift_type >= RA_LOGIN_ACTIVE_GIFT_TYPE_MAX || seq < 0 || seq >= RAND_ACTIVITY_LOGIN_ACTIVE_CFG_COUNT_MAX)
	{
		return;
	}

	const RandActivityLoginActiveGiftCfg::GiftCfg *gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLoginActiveGiftCfg(gift_type, seq);
	if (nullptr == gift_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(gift_cfg->item_count))
	{
		m_role->NoticeNum(errornum::EN_HAS_NO_SPACING);
		return;
	}

	if (RA_LOGIN_ACTIVE_GIFT_TYPE_LOGIN == gift_cfg->gift_type)
	{
		if (0 != (m_activity_info.ra_login_active_gift_login_fetch_flag & (1 << seq)))
		{
			m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
			return;
		}

		m_activity_info.ra_login_active_gift_login_fetch_flag |= (1 << seq);
	}
	else if (RA_LOGIN_ACTIVE_GIFT_TYPE_VIP == gift_cfg->gift_type)
	{
		if (m_role->GetVip()->GetVipLevel() < gift_cfg->condition_param)
		{
			m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
			return;
		}

		if (0 != (m_activity_info.ra_login_active_gift_vip_fetch_flag & (1 << seq)))
		{
			m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
			return;
		}

		m_activity_info.ra_login_active_gift_vip_fetch_flag |= (1 << seq);
	}
	else if (RA_LOGIN_ACTIVE_GIFT_TYPE_TOTAL_LOGIN == gift_cfg->gift_type)
	{
		if (m_activity_info.ra_login_active_gift_login_days < gift_cfg->condition_param)
		{
			m_role->NoticeNum(errornum::EN_LOGIN_DAY_COUNT_DISSATISFY);
			return;
		}

		if (0 != (m_activity_info.ra_login_active_gift_total_login_fetch_falg & (1 << seq)))
		{
			m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
			return;
		}

		m_activity_info.ra_login_active_gift_total_login_fetch_falg |= (1 << seq);
	}	
	
	m_role->GetKnapsack()->PutList(gift_cfg->item_count, gift_cfg->reward_item_list, PUT_REASON_RA_LOGIN_ACTIVE_GIFT_FETCH_REWARD);

	this->SendRALoginActiveGiftInfo();
}

void RoleActivity::OnRALoginActiveGiftLogin()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_ACTIVE_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_ACTIVE_GIFT);

	if (0 == m_activity_info.ra_login_active_gift_today_is_login)
	{
		m_activity_info.ra_login_active_gift_today_is_login = 1;
		++m_activity_info.ra_login_active_gift_login_days;
	}

	this->SendRALoginActiveGiftInfo();
}

void RoleActivity::SendRALoginActiveGiftInfo()
{
	static Protocol::SCRALoginActiveGiftInfo lagi;

	lagi.is_today_login = m_activity_info.ra_login_active_gift_today_is_login;
	lagi.total_login_days = m_activity_info.ra_login_active_gift_login_days;
	lagi.login_fetch_flag = m_activity_info.ra_login_active_gift_login_fetch_flag;
	lagi.vip_fetch_flag = m_activity_info.ra_login_active_gift_vip_fetch_flag;
	lagi.total_login_fetch_flag = m_activity_info.ra_login_active_gift_total_login_fetch_falg;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&lagi, sizeof(lagi));
}
