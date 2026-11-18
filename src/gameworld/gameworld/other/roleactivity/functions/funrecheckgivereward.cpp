#include "other/roleactivity/roleactivity.hpp"
#include "world.h"
#include "engineadapter.h"
#include "gamecommon.h"
#include "obj/character/role.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/route/mailroute.hpp"
#include "servercommon/string/gameworldstr.h"
#include "globalconfig/globalconfig.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "other/vip/vipconfig.hpp"
#include "global/team/team.hpp"
#include "other/vip/vip.hpp"
#include "other/capability/capability.hpp"
#include "item/itempool.h"

// --------------------------------------------------------------------------------------------------------
// 随机活动结束时初发奖励
// --------------------------------------------------------------------------------------------------------
void RoleActivity::RACheckBipinCapTotalGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_total_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_total_fetch_reward_flag & (1 << i)))
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_bipin_cap_total_history_max_value < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_total_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapTotalGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_total_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}
}

void RoleActivity::RACheckShakeMoneyGiveReward()
{
	if (m_activity_info.ra_shakemoney_history_chongzhi_num <= 0)
	{
		return;
	}

	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_shakemoney_begin_timestamp) + 1;
	const RandActivityShakeMoneyConfig *shake_money_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetShakeMoneyCfg(opengame_day);
	if (NULL == shake_money_cfg)
	{
		return;
	}

	int can_fetch_num = (m_activity_info.ra_shakemoney_history_chongzhi_num * shake_money_cfg->chongzhi_return / 100) - m_activity_info.ra_shakemoney_fetched_num;
	int max_can_fetch_num = shake_money_cfg->return_max - m_activity_info.ra_shakemoney_fetched_num;
	can_fetch_num = can_fetch_num > max_can_fetch_num ? max_can_fetch_num : can_fetch_num;

	if (can_fetch_num <= 0)
	{
		return;
	}

	m_activity_info.ra_shakemoney_fetched_num = 0;
	m_activity_info.ra_shakemoney_history_chongzhi_num = 0;

	static MailContentParam contentparam; contentparam.Reset();
	contentparam.gold = can_fetch_num;

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_shake_money_reward_content);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckShakeMoneyGiveReward::user[%d, %s], gold[%d]",
			m_role->GetUID(), m_role->GetName(), contentparam.gold);
	}
}

void RoleActivity::RACheckBuyOneGetOneFreeReward()
{
	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), (time_t)m_activity_info.ra_buy_one_get_one_free_join_timestamp) + 1;

	for (int i = 0; i < RAND_ACTIVITY_BUY_ONE_GET_ONE_FREE_ITEM_MAX_COUNT; i++)
	{
		if (0 != (m_activity_info.ra_buy_one_get_one_free_buy_flag & (LL_ONE_BIT << i)) && 0 == (m_activity_info.ra_buy_one_get_one_free_fetch_reward_flag & (LL_ONE_BIT << i)))
		{
			const BuyOneGetOneFreeItemCfg* cfg = LOGIC_CONFIG->GetRandActivityCfg().GetBuyOneGetOneFreeCfg(opengame_day, i);
			if (NULL != cfg)
			{
				static MailContentParam contentparam; contentparam.Reset();

				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg->free_reward_item.item_id);
				if (NULL == reward_item_base)
				{
					continue;;
				}

				contentparam.item_list[0].item_id = cfg->free_reward_item.item_id;
				contentparam.item_list[0].num = cfg->free_reward_item.num;
				contentparam.item_list[0].is_bind = cfg->free_reward_item.is_bind ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_BUY_ONE_GET_ONE_FREE);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

					gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckBuyOneGetOneFreeReward::user[%d %s], reward[%s]", m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&cfg->free_reward_item, NULL));
				}
			}

			m_activity_info.ra_buy_one_get_one_free_fetch_reward_flag |= (LL_ONE_BIT << i);
		}
	}

	m_activity_info.ra_buy_one_get_one_free_buy_flag = 0;
	m_activity_info.ra_buy_one_get_one_free_fetch_reward_flag = 0;
}

void RoleActivity::RACheckVersionContinueChongzhiGiveReward()
{
	bool is_first_log = false;

	// 通过邮箱发放达标未领取奖励
	for (int index = 1; index <= m_activity_info.ra_version_continue_chongzhi_days; ++index)
	{
		if (0 == (m_activity_info.ra_version_continue_chongzhi_can_fetch_reward_flag & (1 << index)))	// 奖励未达标
		{
			break;
		}

		if (0 != (m_activity_info.ra_version_continue_chongzhi_has_fetch_reward_flag & (1 << index)))	// 奖励已领取
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();
		const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetVersionContinueChargeRewardInfoWithdayindex(index, false, true);
		if (NULL == continue_chongzhi_info_cfg)
		{
			continue;
		}

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_chongzhi_info_cfg->reward_item.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = continue_chongzhi_info_cfg->reward_item.item_id;
			contentparam.item_list[0].num = continue_chongzhi_info_cfg->reward_item.num;
			contentparam.item_list[0].is_bind = (continue_chongzhi_info_cfg->reward_item.is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_version_continue_mail_content, RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE);
			if (length > 0)
			{

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				if (!is_first_log)
				{
					is_first_log = true;

					gamelog::g_log_rand_activity.buff_printf("RACheckVersionContinueChongzhiGiveReward::user[%d, %s], reward: ",
						m_role->GetUID(), m_role->GetName());
				}

				gamelog::g_log_rand_activity.buff_printf("(index[%d], reward_item[%s]) ", index, ItemConfigDataLog(&continue_chongzhi_info_cfg->reward_item, NULL));
			}
		}
	}

	if (is_first_log)
	{
		gamelog::g_log_rand_activity.commit_buff(LL_INFO);
	}

	m_activity_info.ra_version_continue_chongzhi_can_fetch_reward_flag = 0;
	m_activity_info.ra_version_continue_chongzhi_has_fetch_reward_flag = 0;
}

void RoleActivity::RACheckBipinCapEquipGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_equip_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_equip_fetch_reward_flag & (1 << i)))
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_bipin_cap_equip_history_max_value < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_equip_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapEquipGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_equip_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}
}

void RoleActivity::RACheckBipinCapXiaNvGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_xiannv_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_xiannv_fetch_reward_flag & (1 << i)))
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_bipin_cap_xiannv_history_max_value < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_xiannv_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapXiaNvGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_xiannv_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}
}

void RoleActivity::RACheckBipinCapJingMaiGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_jingmai_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_jingmai_fetch_reward_flag & (1 << i)))
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_bipin_cap_jingmai_history_max_value < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_jingmai_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapJingMaiGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_jingmai_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}
}

void RoleActivity::RACheckBipinCapMountGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_mount_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_mount_fetch_reward_flag & (1 << i)))
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_bipin_cap_mount_history_max_value < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_mount_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapMountGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_mount_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}
}

void RoleActivity::RACheckBipinCapWingGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_wing_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_wing_fetch_reward_flag & (1 << i)))
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_bipin_cap_wing_history_max_value < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_wing_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapWingGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_wing_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}
}

void RoleActivity::RACheckConsumeGoldFanliGiveReward()
{
	if (m_activity_info.ra_consume_gold_fanli_consume_gold > 0)
	{
		int fanli_rate = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeGoldFanliRate();

		int fanli_gold = static_cast<int>(fanli_rate * 1.0 / 100 * m_activity_info.ra_consume_gold_fanli_consume_gold);
		if (fanli_gold > 0)
		{
			static MailContentParam contentparam; contentparam.Reset();

			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_GOLD] = fanli_gold;

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_consume_gold_fanli_reward_content,
				m_activity_info.ra_consume_gold_fanli_consume_gold, fanli_gold);

			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		m_activity_info.ra_consume_gold_fanli_consume_gold = 0;
	}
}

void RoleActivity::RACheckTotalConsumeGoldGiveReward()
{
	if (m_activity_info.ra_total_consume_gold_consume_num > 0)
	{
		const RandActivityTotalConsumeGoldCfg *diff_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetDiffTotalConsumeGoldRewardCfg();
		if (NULL == diff_cfg) return;

		for (int i = 0; i < diff_cfg->cfg_count; ++i)
		{

			UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOTAL_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_total_consume_gold_fetch_reward_flag) * 8);
			if (0 != (m_activity_info.ra_total_consume_gold_fetch_reward_flag & (1 << i)))
			{
				continue;
			}

			const RandActivityTotalConsumeGoldCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTotalConsumeGoldRewardCfg(i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_total_consume_gold_consume_num < cfg_item->need_consume_gold)
			{
				break;
			}

			static MailContentParam contentparam; contentparam.Reset();

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_consume_gold_reward_content, cfg_item->need_consume_gold);
				if (length > 0)
				{
					m_activity_info.ra_total_consume_gold_fetch_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}

		m_activity_info.ra_total_consume_gold_consume_num = 0;
		m_activity_info.ra_total_consume_gold_fetch_reward_flag = 0;
		this->SendRATotalConsumeGoldInfo();
	}
}

void RoleActivity::RACheckKillBossReward()
{
	const RandActivityKillBossCfg &kill_boss_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKillBossRewardCfg();

	if (m_activity_info.ra_kill_boss_kill_count >= kill_boss_cfg.need_kill_boss_count)
	{
		if (kill_boss_cfg.need_kill_boss_count <= 0) return;

		int can_fetch_num = m_activity_info.ra_kill_boss_kill_count / kill_boss_cfg.need_kill_boss_count;
		if (can_fetch_num > 0)
		{
			static MailContentParam contentparam; contentparam.Reset();

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(kill_boss_cfg.reward_item.item_id);
			if (NULL != reward_item_base)
			{
				if (can_fetch_num >= reward_item_base->GetPileLimit())
				{
					can_fetch_num = reward_item_base->GetPileLimit();
				}

				contentparam.item_list[0].item_id = kill_boss_cfg.reward_item.item_id;
				contentparam.item_list[0].num = can_fetch_num;
				contentparam.item_list[0].is_bind = (kill_boss_cfg.reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_kill_boss_reward_content, m_activity_info.ra_kill_boss_kill_count);
				if (length > 0)
				{
					m_activity_info.ra_kill_boss_kill_count = 0;
					this->SendRAKillBossInfo();

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}
}

void RoleActivity::RACheckChestshopGiveReward()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_CHESTSHOP_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_chestshop_fetch_reward_flag) * 8);

	if (m_activity_info.ra_chestshop_xunbao_times > 0)
	{
		int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetChestshopRewardCfgCount();
		for (int i = 0; i < reward_count; ++i)
		{
			if (0 == (m_activity_info.ra_chestshop_fetch_reward_flag & (1 << i)))
			{
				const RandActivityChestShopCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetChestshopCfgBySeq(i);
				if (NULL != cfg_item && m_activity_info.ra_chestshop_xunbao_times >= cfg_item->need_chestshop_times)
				{
					const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
					if (NULL != reward_item_base)
					{
						static MailContentParam contentparam; contentparam.Reset();

						contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
						contentparam.item_list[0].num = cfg_item->reward_item.num;
						contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
						contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

						int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_chestshop_reward_content, cfg_item->need_chestshop_times);
						if (length > 0)
						{
							m_activity_info.ra_chestshop_fetch_reward_flag |= (1 << i);

							MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
						}
					}
				}
			}
		}

		m_activity_info.ra_chestshop_xunbao_times = 0;
		m_activity_info.ra_chestshop_fetch_reward_flag = 0;
		this->SendRAChestshopInfo();
	}
}

void RoleActivity::RACheckTotalChargeDayGiveReward()
{
	if (m_activity_info.ra_total_charge_day_count <= 0)
	{
		return;
	}

	for (int charge_day = m_activity_info.ra_total_charge_day_count; charge_day > 0; --charge_day)
	{
		const RandActivityTotalChargeDayCfg::TotalChargeDayItem *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalChargeDayCfgWithDayCount(charge_day);
		if (NULL == cfg)
		{
			continue;
		}

		if (0 != (m_activity_info.ra_total_charge_day_reward_has_fetch_flag & (1 << cfg->seq)))
		{
			continue;
		}

		UNSTD_STATIC_CHECK(RandActivityTotalChargeDayCfg::TotalChargeDayItem::REWARD_ITEM_MAX_COUT <= MAX_ATTACHMENT_ITEM_NUM);

		// 发邮件奖励 - 扣除数据
		static MailContentParam contentparam; contentparam.Reset();

		int reward_item_count = 0;
		for (int i = 0; i < cfg->reward_count && reward_item_count < MAX_ATTACHMENT_ITEM_NUM; ++i)
		{
			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg->reward_item_list[i].item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[reward_item_count].item_id = cfg->reward_item_list[i].item_id;
				contentparam.item_list[reward_item_count].num = cfg->reward_item_list[i].num;
				contentparam.item_list[reward_item_count].is_bind = (cfg->reward_item_list[i].is_bind) ? 1 : 0;
				contentparam.item_list[reward_item_count].invalid_time = reward_item_base->CalInvalidTime();
				++reward_item_count;
			}
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge_day_reward_content,
			RAND_ACTIVITY_TYPE_TOTAL_CHARGE_DAY, charge_day);
		if (length > 0)
		{
			m_activity_info.ra_total_charge_day_reward_has_fetch_flag |= (1 << cfg->seq);

			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			std::string reward_item_list_str;
			ItemConfigDataListLog(reward_item_list_str, cfg->reward_count, cfg->reward_item_list);

			gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckTotalChargeDayGiveReward::user[%d, %s], seq[%d], reward_flag[%d], reward_item_list[%s]",
				m_role->GetUID(), m_role->GetName(), cfg->seq, m_activity_info.ra_total_charge_day_reward_has_fetch_flag, reward_item_list_str.c_str());
		}
	}

	m_activity_info.ra_total_charge_day_count = 0;
	SendRATotalChargeDayInfo();
}


void RoleActivity::RACheckLoginGiftGiveReward()
{
	if (m_activity_info.ra_login_gift_login_days > 0)
	{
		// 累计奖励
		if (0 == m_activity_info.ra_login_gift_has_fetch_accumulate_reward)
		{
			const RandActivityLoginGiftCfg *login_gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftCfg();
			if (NULL == login_gift_cfg)
			{
				return;
			}

			if (m_activity_info.ra_login_gift_login_days >= login_gift_cfg->need_accumulate_days)
			{
				const ItemBase *reward_item_base = ITEMPOOL->GetItem(login_gift_cfg->accumulate_reward.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = login_gift_cfg->accumulate_reward.item_id;
					contentparam.item_list[0].num = login_gift_cfg->accumulate_reward.num;
					contentparam.item_list[0].is_bind = (login_gift_cfg->accumulate_reward.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
						m_activity_info.ra_login_gift_login_days);
					if (length > 0)
					{

						m_activity_info.ra_login_gift_has_fetch_accumulate_reward = 1;

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}

		{
			// 普通奖励
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag) * 8);

			for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
			{
				if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag & (1 << seq)))
				{
					continue;
				}

				const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg(seq);
				if (NULL == cfg_item)
				{
					break;
				}

				if (m_activity_info.ra_login_gift_login_days < cfg_item->need_login_days)
				{
					break;
				}

				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->common_reward_item.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = cfg_item->common_reward_item.item_id;
					contentparam.item_list[0].num = cfg_item->common_reward_item.num;
					contentparam.item_list[0].is_bind = (cfg_item->common_reward_item.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
						m_activity_info.ra_login_gift_login_days);
					if (length > 0)
					{

						m_activity_info.ra_login_gift_fetch_common_reward_flag |= (1 << seq);

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}

		{
			// vip奖励
			int vip_level = m_role->GetVip()->GetVipLevel();
			int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

			if (can_fetch_reward)
			{
				UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag) * 8);

				for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
				{
					if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag & (1 << seq)))
					{
						continue;
					}

					const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg(seq);
					if (NULL == cfg_item)
					{
						break;
					}

					if (m_activity_info.ra_login_gift_login_days < cfg_item->need_login_days)
					{
						break;
					}

					const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->vip_reward_item.item_id);
					if (NULL != reward_item_base)
					{
						static MailContentParam contentparam; contentparam.Reset();

						contentparam.item_list[0].item_id = cfg_item->vip_reward_item.item_id;
						contentparam.item_list[0].num = cfg_item->vip_reward_item.num;
						contentparam.item_list[0].is_bind = (cfg_item->vip_reward_item.is_bind) ? 1 : 0;
						contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

						int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
							m_activity_info.ra_login_gift_login_days);
						if (length > 0)
						{

							m_activity_info.ra_login_gift_fetch_vip_reward_flag |= (1 << seq);

							MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
						}
					}
				}
			}
		}
	}
}

void RoleActivity::RACheckLoginGiftGiveReward_0()
{
	if (m_activity_info.ra_login_gift_login_days_0 > 0)
	{
		//// 累计奖励
		//if (0 == m_activity_info.ra_login_gift_has_fetch_accumulate_reward_0)
		//{
		//	const RandActivityLoginGiftCfg *login_gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftCfg_0();
		//	if (NULL == login_gift_cfg)
		//	{
		//		return;
		//	}

		//	if (m_activity_info.ra_login_gift_login_days >= login_gift_cfg->need_accumulate_days)
		//	{
		//		const ItemBase *reward_item_base = ITEMPOOL->GetItem(login_gift_cfg->accumulate_reward.item_id);
		//		if (NULL != reward_item_base)
		//		{
		//			static MailContentParam contentparam; contentparam.Reset();

		//			contentparam.item_list[0].item_id = login_gift_cfg->accumulate_reward.item_id;
		//			contentparam.item_list[0].num = login_gift_cfg->accumulate_reward.num;
		//			contentparam.item_list[0].is_bind = (login_gift_cfg->accumulate_reward.is_bind) ? 1 : 0;
		//			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
		//				m_activity_info.ra_login_gift_login_days);
		//			if (length > 0)
		//			{

		//				m_activity_info.ra_login_gift_has_fetch_accumulate_reward = 1;

		//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		//			}
		//		}
		//	}
		//}

		{
			// 普通奖励
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag_0) * 8);

			for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
			{
				if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag_0 & (1 << seq)))
				{
					continue;
				}

				const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_0(seq);
				if (NULL == cfg_item)
				{
					break;
				}

				if (m_activity_info.ra_login_gift_login_days_0 < cfg_item->need_login_days)
				{
					break;
				}

				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->common_reward_item.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = cfg_item->common_reward_item.item_id;
					contentparam.item_list[0].num = cfg_item->common_reward_item.num;
					contentparam.item_list[0].is_bind = (cfg_item->common_reward_item.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
						m_activity_info.ra_login_gift_login_days_0);
					if (length > 0)
					{

						m_activity_info.ra_login_gift_fetch_common_reward_flag_0 |= (1 << seq);

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}

		//{
		//	// vip奖励
		//	int vip_level = m_role->GetVip()->GetVipLevel();
		//	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

		//	if (can_fetch_reward)
		//	{
		//		UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag_0) * 8);

		//		for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
		//		{
		//			if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag_0 & (1 << seq)))
		//			{
		//				continue;
		//			}

		//			const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_0(seq);
		//			if (NULL == cfg_item)
		//			{
		//				break;
		//			}

		//			if (m_activity_info.ra_login_gift_login_days_0 < cfg_item->need_login_days)
		//			{
		//				break;
		//			}

		//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->vip_reward_item.item_id);
		//			if (NULL != reward_item_base)
		//			{
		//				static MailContentParam contentparam; contentparam.Reset();

		//				contentparam.item_list[0].item_id = cfg_item->vip_reward_item.item_id;
		//				contentparam.item_list[0].num = cfg_item->vip_reward_item.num;
		//				contentparam.item_list[0].is_bind = (cfg_item->vip_reward_item.is_bind) ? 1 : 0;
		//				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		//				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
		//					m_activity_info.ra_login_gift_login_days_0);
		//				if (length > 0)
		//				{

		//					m_activity_info.ra_login_gift_fetch_vip_reward_flag_0 |= (1 << seq);

		//					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		//				}
		//			}
		//		}
		//	}
		//}
	}
}

void RoleActivity::RACheckLoginGiftGiveReward_1()
{
	if (m_activity_info.ra_login_gift_login_days_1 > 0)
	{
		//// 累计奖励
		//if (0 == m_activity_info.ra_login_gift_has_fetch_accumulate_reward_1)
		//{
		//	const RandActivityLoginGiftCfg *login_gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftCfg_1();
		//	if (NULL == login_gift_cfg)
		//	{
		//		return;
		//	}

		//	if (m_activity_info.ra_login_gift_login_days >= login_gift_cfg->need_accumulate_days)
		//	{
		//		const ItemBase *reward_item_base = ITEMPOOL->GetItem(login_gift_cfg->accumulate_reward.item_id);
		//		if (NULL != reward_item_base)
		//		{
		//			static MailContentParam contentparam; contentparam.Reset();

		//			contentparam.item_list[0].item_id = login_gift_cfg->accumulate_reward.item_id;
		//			contentparam.item_list[0].num = login_gift_cfg->accumulate_reward.num;
		//			contentparam.item_list[0].is_bind = (login_gift_cfg->accumulate_reward.is_bind) ? 1 : 0;
		//			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
		//				m_activity_info.ra_login_gift_login_days);
		//			if (length > 0)
		//			{

		//				m_activity_info.ra_login_gift_has_fetch_accumulate_reward = 1;

		//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		//			}
		//		}
		//	}
		//}

		{
			// 普通奖励
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag_1) * 8);

			for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
			{
				if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag_1 & (1 << seq)))
				{
					continue;
				}

				const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_1(seq);
				if (NULL == cfg_item)
				{
					break;
				}

				if (m_activity_info.ra_login_gift_login_days_1 < cfg_item->need_login_days)
				{
					break;
				}

				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->common_reward_item.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = cfg_item->common_reward_item.item_id;
					contentparam.item_list[0].num = cfg_item->common_reward_item.num;
					contentparam.item_list[0].is_bind = (cfg_item->common_reward_item.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
						m_activity_info.ra_login_gift_login_days_1);
					if (length > 0)
					{

						m_activity_info.ra_login_gift_fetch_common_reward_flag_1 |= (1 << seq);

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}

		//{
		//	// vip奖励
		//	int vip_level = m_role->GetVip()->GetVipLevel();
		//	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

		//	if (can_fetch_reward)
		//	{
		//		UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag_1) * 8);

		//		for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
		//		{
		//			if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag_1 & (1 << seq)))
		//			{
		//				continue;
		//			}

		//			const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_1(seq);
		//			if (NULL == cfg_item)
		//			{
		//				break;
		//			}

		//			if (m_activity_info.ra_login_gift_login_days_1 < cfg_item->need_login_days)
		//			{
		//				break;
		//			}

		//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->vip_reward_item.item_id);
		//			if (NULL != reward_item_base)
		//			{
		//				static MailContentParam contentparam; contentparam.Reset();

		//				contentparam.item_list[0].item_id = cfg_item->vip_reward_item.item_id;
		//				contentparam.item_list[0].num = cfg_item->vip_reward_item.num;
		//				contentparam.item_list[0].is_bind = (cfg_item->vip_reward_item.is_bind) ? 1 : 0;
		//				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		//				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
		//					m_activity_info.ra_login_gift_login_days_1);
		//				if (length > 0)
		//				{

		//					m_activity_info.ra_login_gift_fetch_vip_reward_flag_1 |= (1 << seq);

		//					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		//				}
		//			}
		//		}
		//	}
		//}
	}
}

void RoleActivity::RACheckLoginGiftGiveReward_2()
{
	if (m_activity_info.ra_login_gift_login_days_2 > 0)
	{
		//// 累计奖励
		//if (0 == m_activity_info.ra_login_gift_has_fetch_accumulate_reward_2)
		//{
		//	const RandActivityLoginGiftCfg *login_gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftCfg_2();
		//	if (NULL == login_gift_cfg)
		//	{
		//		return;
		//	}

		//	if (m_activity_info.ra_login_gift_login_days >= login_gift_cfg->need_accumulate_days)
		//	{
		//		const ItemBase *reward_item_base = ITEMPOOL->GetItem(login_gift_cfg->accumulate_reward.item_id);
		//		if (NULL != reward_item_base)
		//		{
		//			static MailContentParam contentparam; contentparam.Reset();

		//			contentparam.item_list[0].item_id = login_gift_cfg->accumulate_reward.item_id;
		//			contentparam.item_list[0].num = login_gift_cfg->accumulate_reward.num;
		//			contentparam.item_list[0].is_bind = (login_gift_cfg->accumulate_reward.is_bind) ? 1 : 0;
		//			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
		//				m_activity_info.ra_login_gift_login_days);
		//			if (length > 0)
		//			{

		//				m_activity_info.ra_login_gift_has_fetch_accumulate_reward = 1;

		//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		//			}
		//		}
		//	}
		//}

		{
			// 普通奖励
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag_2) * 8);

			for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
			{
				if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag_2 & (1 << seq)))
				{
					continue;
				}

				const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_2(seq);
				if (NULL == cfg_item)
				{
					break;
				}

				if (m_activity_info.ra_login_gift_login_days_2 < cfg_item->need_login_days)
				{
					break;
				}

				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->common_reward_item.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = cfg_item->common_reward_item.item_id;
					contentparam.item_list[0].num = cfg_item->common_reward_item.num;
					contentparam.item_list[0].is_bind = (cfg_item->common_reward_item.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
						m_activity_info.ra_login_gift_login_days_2);
					if (length > 0)
					{

						m_activity_info.ra_login_gift_fetch_common_reward_flag_2 |= (1 << seq);

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}

		//{
		//	// vip奖励
		//	int vip_level = m_role->GetVip()->GetVipLevel();
		//	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

		//	if (can_fetch_reward)
		//	{
		//		UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag_2) * 8);

		//		for (int seq = 0; seq < RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT; ++seq)
		//		{
		//			if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag_2 & (1 << seq)))
		//			{
		//				continue;
		//			}

		//			const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_2(seq);
		//			if (NULL == cfg_item)
		//			{
		//				break;
		//			}

		//			if (m_activity_info.ra_login_gift_login_days_2 < cfg_item->need_login_days)
		//			{
		//				break;
		//			}

		//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->vip_reward_item.item_id);
		//			if (NULL != reward_item_base)
		//			{
		//				static MailContentParam contentparam; contentparam.Reset();

		//				contentparam.item_list[0].item_id = cfg_item->vip_reward_item.item_id;
		//				contentparam.item_list[0].num = cfg_item->vip_reward_item.num;
		//				contentparam.item_list[0].is_bind = (cfg_item->vip_reward_item.is_bind) ? 1 : 0;
		//				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		//				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_login_gift_reward_content,
		//					m_activity_info.ra_login_gift_login_days_2);
		//				if (length > 0)
		//				{

		//					m_activity_info.ra_login_gift_fetch_vip_reward_flag_2 |= (1 << seq);

		//					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		//				}
		//			}
		//		}
		//	}
		//}
	}
}


void RoleActivity::RACheckStoneTotalLevelGiveReward()
{
	if (m_activity_info.ra_stone_uplevel_fetch_reward_flag == m_activity_info.ra_stone_uplevel_can_reward_flag)
	{
		return;
	}

	int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetStoneTotalLevelRewardCfgCount();
	for (int i = 0; i < reward_count; ++i)
	{
		UNSTD_STATIC_CHECK(RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_stone_uplevel_can_reward_flag) * 8);
		UNSTD_STATIC_CHECK(RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_stone_uplevel_fetch_reward_flag) * 8);

		if (0 != (m_activity_info.ra_stone_uplevel_can_reward_flag & (LL_ONE_BIT << i)) &&
			0 == (m_activity_info.ra_stone_uplevel_fetch_reward_flag & (LL_ONE_BIT << i)))
		{
			const RandActivityStoneUplevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetStoneUplevelCfgBySeq(i);
			if (NULL != cfg_item)
			{
				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
					contentparam.item_list[0].num = cfg_item->reward_item.num;
					contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_stone_total_level_reward_content,
						cfg_item->need_total_stone_level);
					if (length > 0)
					{
						m_activity_info.ra_stone_uplevel_fetch_reward_flag |= (LL_ONE_BIT << i);

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}
	}

	m_activity_info.ra_stone_uplevel_can_reward_flag = 0;
	this->SendRAStoneUplevelInfo();
}

void RoleActivity::RACheckMountUpgradeGiveReward()
{
	//if (m_activity_info.ra_mount_upgrade_fetch_reward_flag == m_activity_info.ra_mount_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetMountUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++ i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mount_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mount_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_mount_upgrade_can_reward_flag & (1 << i)) && 
	//		0 == (m_activity_info.ra_mount_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_mount_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityMountUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMountUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}
	//			
	//			if (0 == (m_activity_info.ra_mount_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_mount_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_mount_upgrade_reward_content, cfg_item->need_mount_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_mount_upgrade_can_reward_flag = 0;
	//this->SendRAMountUpgradeInfo();
}

void RoleActivity::RACheckMentalityTotalLevelGiveReward()
{
	if (m_activity_info.ra_mentality_total_level_fetch_reward_flag == m_activity_info.ra_mentality_total_level_can_reward_flag)
	{
		return;
	}

	int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetMentalityTotalLevelRewardCfgCount();
	for (int i = 0; i < reward_count; ++i)
	{
		UNSTD_STATIC_CHECK(RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mentality_total_level_can_reward_flag) * 8);
		UNSTD_STATIC_CHECK(RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mentality_total_level_fetch_reward_flag) * 8);

		if (0 != (m_activity_info.ra_mentality_total_level_can_reward_flag & (1 << i)) &&
			0 == (m_activity_info.ra_mentality_total_level_fetch_reward_flag & (1 << i)))
		{
			const RandActivityMentalityTotalLevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMentalityTotalLevelCfgBySeq(i);
			if (NULL != cfg_item)
			{
				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
				if (NULL != reward_item_base)
				{
					static MailContentParam contentparam; contentparam.Reset();

					contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
					contentparam.item_list[0].num = cfg_item->reward_item.num;
					contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
					contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_mentality_total_level_reward_content,
						cfg_item->need_mentality_total_level);
					if (length > 0)
					{
						m_activity_info.ra_mentality_total_level_fetch_reward_flag |= (1 << i);

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}
			}
		}
	}

	m_activity_info.ra_mentality_total_level_can_reward_flag = 0;
	this->SendRAMentalityTotalLevelInfo();
}

void RoleActivity::RACheckWingUpgradeGiveReward()
{
	//if (m_activity_info.ra_wing_upgrade_fetch_reward_flag == m_activity_info.ra_wing_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetWingUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++ i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_wing_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_wing_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_wing_upgrade_can_reward_flag & (LL_ONE_BIT << i)) && 
	//		0 == (m_activity_info.ra_wing_upgrade_fetch_reward_flag & (LL_ONE_BIT << i)))
	//	{
	//		const RandActivityWingUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetWingUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			m_activity_info.ra_wing_upgrade_fetch_reward_flag |= (LL_ONE_BIT << i);

	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_wing_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_wing_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_wing_upgrade_reward_content, cfg_item->need_wing_grade);
	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_wing_upgrade_can_reward_flag = 0;
	//this->SendRAWingUpgradeInfo();
}

void RoleActivity::RACheckQuanminQifuGiveReward()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_VIP_QIFU_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_quanmin_qifu_fetch_reward_flag) * 8);

	if (m_activity_info.ra_quanmin_qifu_qifu_times > 0)
	{
		int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetVipQifuRewardCfgCount();
		for (int i = 0; i < reward_count; ++i)
		{
			if (0 == (m_activity_info.ra_quanmin_qifu_fetch_reward_flag & (1 << i)))
			{
				const RandActivityQuanminQifuCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetQuanminQifuCfgBySeq(i);
				if (NULL != cfg_item && m_activity_info.ra_quanmin_qifu_qifu_times >= cfg_item->need_qifu_times)
				{
					const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
					if (NULL != reward_item_base)
					{
						static MailContentParam contentparam; contentparam.Reset();

						contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
						contentparam.item_list[0].num = cfg_item->reward_item.num;
						contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
						contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

						int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_quanmin_qifu_reward_content,
							cfg_item->need_qifu_times);
						if (length > 0)
						{
							m_activity_info.ra_chestshop_fetch_reward_flag |= (1 << i);

							MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
						}
					}
				}
			}
		}

		m_activity_info.ra_quanmin_qifu_qifu_times = 0;
		m_activity_info.ra_quanmin_qifu_fetch_reward_flag = 0;
		this->SendRAQuanminQifuInfo();
	}
}

void RoleActivity::RACheckBipinCapShenzhuangGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag & (1 << i))
			&& m_activity_info.ra_bipin_cap_shenzhuang_history_max_value > 0)
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHUANG) < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam;
			contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapShenzhuangGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}

	m_activity_info.ra_bipin_cap_shenzhuang_history_max_value = 0;
}

void RoleActivity::RACheckBipinCapJinglingGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag & (1 << i))
			&& m_activity_info.ra_bipin_cap_jingling_history_max_value > 0)
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING, i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING) < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam;
			contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapJinglingGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}

	m_activity_info.ra_bipin_cap_jingling_history_max_value = 0;
}

void RoleActivity::RACheckBipinCapWashGiveReweard()
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_wash_fetch_reward_flag) * 8);

	for (int i = 0; i < RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 == (m_activity_info.ra_bipin_cap_wash_fetch_reward_flag & (1 << i))
			&& m_activity_info.ra_bipin_cap_wash_history_max_value > 0)
		{
			const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH, i);
			if (NULL == cfg_item)
			{
				break;
			}

			const int rank_val1 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_MENTALITY);
			const int rank_val2 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_GEM);
			const int rank_val3 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_WASH);

			if ((rank_val1 + rank_val2 + rank_val3) < cfg_item->need_capability)
			{
				break;
			}

			static MailContentParam contentparam;
			contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_gold_bind;

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_all_reward_content, RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH);
			if (length > 0)
			{
				m_activity_info.ra_bipin_cap_wash_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckBipinCapWashGiveReweard::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
					m_role->GetUID(), m_role->GetName(), i, m_activity_info.ra_bipin_cap_wash_fetch_reward_flag,
					cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
			}
		}
	}

	m_activity_info.ra_bipin_cap_wash_history_max_value = 0;
}

void RoleActivity::RACheckTotalCharge3RewardCheck()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_3))
	{
		return;
	}

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_3), EngineAdapter::Instance().Time());
	int count = LOGIC_CONFIG->GetRandActivityCfg().GetTotalCharge3CfgCount(day_index);

	for (int i = 0; i < count; ++i)
	{
		const RandActivityTotalCharge3Cfg::ConfigItem *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalCharge3Cfg(day_index, i);
		if (NULL == cfg)
		{
			continue;
		}

		if (m_activity_info.ra_total_charge_3_cur_total_charge < cfg->need_chongzhi_num)
		{
			continue;
		}

		if (0 != (m_activity_info.ra_total_charge_3_cur_has_fetch_flag & (1 << cfg->seq)))
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();

		for (int reward_index = 0; reward_index < MAX_ATTACHMENT_ITEM_NUM; ++reward_index)
		{
			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg->reward_item[reward_index].item_id);
			if (NULL != reward_item_base)
			{
				contentparam.item_list[reward_index].item_id = cfg->reward_item[reward_index].item_id;
				contentparam.item_list[reward_index].num = cfg->reward_item[reward_index].num;
				contentparam.item_list[reward_index].is_bind = (cfg->reward_item[reward_index].is_bind) ? 1 : 0;
				contentparam.item_list[reward_index].invalid_time = reward_item_base->CalInvalidTime();
			}
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge3_reward_content, cfg->need_chongzhi_num);
		if (length > 0)
		{
			// 消耗
			m_activity_info.ra_total_charge_3_cur_has_fetch_flag |= (1 << cfg->seq);

			// 给予
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::RACheckTotalCharge3RewardCheck user[%d, %s] chongzhi_num[%d], reward_flag[%d], reward_item_1[%s] reward_item_2[%s] reward_item_3[%s]",
				m_role->GetUID(), m_role->GetName(), cfg->need_chongzhi_num, m_activity_info.ra_total_charge_3_cur_has_fetch_flag, ItemConfigDataLog(&cfg->reward_item[0], NULL),
				ItemConfigDataLog(&cfg->reward_item[1], NULL), ItemConfigDataLog(&cfg->reward_item[2], NULL));
		}
	}
}

void RoleActivity::RACheckRoleUplevelGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_ROLE_UPLEVEL);
}

void RoleActivity::RACheckPataGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_PATA);
}

void RoleActivity::RACheckExpFbGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_EXP_FB);
}

void RoleActivity::RACheckUpgradeMountGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_MOUNT);
}

void RoleActivity::RACheckUpgradeFootprintGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT);
}

void RoleActivity::RACheckUpgradeWingGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_WING);
}

void RoleActivity::RACheckUpgradeShengongGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG);
}

void RoleActivity::RACheckUpgradeShenyiGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_SHENYI);
}

void RoleActivity::RACheckFirstChargeTuanUpgradeGiveReweard()
{
	//	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN);
}

void RoleActivity::RACheckDayTotalChargeUpgradeGiveReweard()
{
	//	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_DAY_TOTAL_CHARGE);
}

void RoleActivity::RACheckMountUpgradeTotalGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_TOTAL);
}

void RoleActivity::RACheckFootprintUpgradeTotalGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_TOTAL);
}

void RoleActivity::RACheckWingUpgradeTotalGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_WING_TOTAL);
}

void RoleActivity::RACheckShengongUpgradeTotalGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_TOTAL);
}

void RoleActivity::RACheckShenyiUpgradeTotalGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_TOTAL);
}

void RoleActivity::RACheckMountUpgradeRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK);
}

void RoleActivity::RACheckFootprintUpgradeRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK);
}

void RoleActivity::RACheckWingUpgradeRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK);
}

void RoleActivity::RACheckShengongUpgradeRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK);
}

void RoleActivity::RACheckShenyiUpgradeRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK);
}

void RoleActivity::RACheckEquipStrengthTotalLevelGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_EQUIP_STRENGTH_TOTAL_LEVEL);
}

void RoleActivity::RACheckStoneTotalLevelGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL);
}

void RoleActivity::RACheckHaloCapabilityRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_HALO_CAPA_RANK);
}

void RoleActivity::RACheckStoneTotalLevelRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK);
}

void RoleActivity::RACheckBossKillerGiveReweard()
{
	this->RACheckOpenServerBossKillerGiveReweard(RAND_ACTIVITY_TYPE_BOSS_KILLER);
}

void RoleActivity::RACheckXianNvTotalRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_XIANNV_RANK);
}

void RoleActivity::RACheckJingLingTotalRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_JINGLING_RANK);
}

void RoleActivity::RACheckFightMountTotalRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK);
}

void RoleActivity::RACheckRoleTotalCapRankGiveReweard()
{
	this->RACheckOpenServerGiveReweard(RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK);
}

void RoleActivity::RACheckXianyuanTreasMailReward()
{
	int count = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCount();
	for (int i = 0; i < count && i < RAND_ACTIVITY_XIANYUAN_TREAS_COUNT; ++i)
	{
		if (m_activity_info.ra_xianyuan_treas_list[i].buy_day_index <= 0)
		{
			continue;
		}

		int act_last_days = LOGIC_CONFIG->GetRandActivityCfg().GetActivityLastedDays(RAND_ACTIVITY_TYPE_XIANYUAN_TREAS);
		if (m_activity_info.ra_xianyuan_treas_list[i].num >= (act_last_days - m_activity_info.ra_xianyuan_treas_list[i].buy_day_index))
		{
			continue;
		}

		const RandActivityXianyuanTreasConfig *xianyuan_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCfg(i);
		if (NULL == xianyuan_cfg)
		{
			continue;
		}

		if (m_activity_info.ra_xianyuan_treas_list[i].num >= xianyuan_cfg->max_reward_day)
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();

		contentparam.item_list[0].item_id = xianyuan_cfg->reward_item.item_id;
		contentparam.item_list[0].num = xianyuan_cfg->reward_item.num;
		contentparam.item_list[0].is_bind = (xianyuan_cfg->reward_item.is_bind) ? 1 : 0;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_xianyuan_treas_reward_content,
			xianyuan_cfg->seq);

		if (length > 0)
		{
			++m_activity_info.ra_xianyuan_treas_list[i].num;

			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::RaCheckXianyuanTReasMailReward user[%d, %s], seq[%d], act_last_days[%d], num[%d], item_id[%d]",
				m_role->GetUID(), m_role->GetName(), i, act_last_days, m_activity_info.ra_xianyuan_treas_list[i].num, xianyuan_cfg->reward_item.item_id);

		}
	}

	this->SendRaXianyuanTreasInfo();
}

void RoleActivity::RACheckKingdrawReturnReward()
{
	int join_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_level_lottery_timestamp) + 1;

	for (int level = 0; level < RA_KING_DRAW_LEVEL_COUNT; ++level)
	{
		for (int seq = 0; seq < LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawReturnRewardCfgCount(level) && seq < RA_KING_DRAW_MAX_RETURN_REWARD; ++seq)
		{
			const RandActivityKingDrawReturnRewardStageCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawReturnRewardCfg(level, seq, join_day);
			if (NULL == cfg)
			{
				continue;
			}

			int flag_seq = seq + level * RandActivityKingDrawReturnRewardCfg::KING_DRAW_RETURN_REWARD_COUNT_PER_STAGE;
			if (static_cast<int>(m_activity_info.ra_kingdraw_draw_times[level]) >= cfg->draw_times && (0 == (m_activity_info.ra_kingdraw_reward_flag & (1 << flag_seq))))
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = cfg->reward_item.item_id;
				contentparam.item_list[0].num = cfg->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg->reward_item.is_bind) ? 1 : 0;

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_king_draw_return_reward_content, cfg->draw_times);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

					m_activity_info.ra_kingdraw_reward_flag |= (1 << flag_seq);
				}

				LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_KING_DRAW, m_role->GetUID(), m_role->GetName(), cfg->reward_item.item_id, cfg->reward_item.num);
			}
		}
	}
}

void RoleActivity::RACheckLevelLotteryReward()
{
	int join_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_level_lottery_timestamp) + 1;
	const std::map<int, RandActivityLevelLotteryTotalTimesCfg > &total_times_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryOpengameDayRewardCfg(join_day);
	if (total_times_cfg.empty())
	{
		return;
	}

	for (std::map<int, RandActivityLevelLotteryTotalTimesCfg>::const_iterator iter = total_times_cfg.begin();
		iter != total_times_cfg.end(); ++iter)
	{
		if (m_activity_info.ra_lottery_buy_total_times < iter->second.total_times)
		{
			continue;
		}

		if (0 != (m_activity_info.ra_lottery_fetch_reward_flag & (1 << iter->second.reward_index)))
		{
			continue;
		}

		if (m_role->GetVip()->GetVipLevel() < iter->second.reward_index)
		{
			continue;
		}

		m_activity_info.ra_lottery_fetch_reward_flag |= (1 << iter->second.reward_index);

		static MailContentParam contentparam; contentparam.Reset();

		for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
		{
			contentparam.item_list[i].item_id = iter->second.reward[i].item_id;
			contentparam.item_list[i].num = iter->second.reward[i].num;
			contentparam.item_list[i].is_bind = iter->second.reward[i].is_bind;
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward, RAND_ACTIVITY_TYPE_LEVEL_LOTTERY);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}
}

void RoleActivity::RACheckZhenbaogeReward()
{
	for (int seq = 0; seq < RAND_ACTIVITY_ZHENBAOGE_SERVER_MAX_SEQ && seq < 16; ++seq)
	{
		const RandActivityZhenBaoGeServerConfig *server_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeServerCfg(seq);
		if (NULL == server_cfg)
		{
			continue;
		}

		if (0 != (m_activity_info.ra_zhenbaoge_refresh_gift_fetch_flag & (1 << seq)))
		{
			continue;
		}

		int cur_times = m_activity_info.ra_zhenbaoge_refresh_times;
		if (cur_times < server_cfg->can_fetch_times)
		{
			continue;
		}

		if (m_role->GetVip()->GetVipLevel() < server_cfg->vip_limit)
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();

		contentparam.item_list[0].item_id = server_cfg->reward_item.item_id;
		contentparam.item_list[0].num = server_cfg->reward_item.num;
		contentparam.item_list[0].is_bind = server_cfg->reward_item.is_bind;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward, RAND_ACTIVITY_TYPE_ZHENBAOGE);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			m_activity_info.ra_zhenbaoge_refresh_gift_fetch_flag |= 1 << seq;
		}
	}
}

void RoleActivity::RACheckMoneyTreeReward()
{
	int join_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_level_lottery_timestamp) + 1;
	for (int seq = 0; seq < RA_MONEY_TREE_SERVER_REWARD_CFG_COUNT && seq < 32; ++seq)
	{
		const RandActivityMoneyTreeServerRewardConfig *cur_server_money_tree_cfg
			= LOGIC_CONFIG->GetRandActivityCfg().GetTreeServerCfgWithServerMoneyTreeTimes(m_activity_info.ra_money_tree_total_times, join_day);
		if (NULL == cur_server_money_tree_cfg)
		{
			continue;
		}

		if (seq > cur_server_money_tree_cfg->seq)
		{
			continue;
		}

		if ((m_activity_info.ra_money_tree_server_reward_has_fetch_reward_flag & (1 << seq)) > 0)
		{
			continue;
		}

		if (!m_role->GetKnapsack()->HaveSpace())
		{
			continue;
		}

		const RandActivityMoneyTreeServerRewardConfig *cur_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeServerCfgWithReq(seq, join_day);
		if (NULL == cur_tree_cfg)
		{
			continue;
		}

		if (m_role->GetVip()->GetVipLevel() < cur_tree_cfg->vip_limit)
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();

		contentparam.item_list[0].item_id = cur_tree_cfg->reward_item.item_id;
		contentparam.item_list[0].num = cur_tree_cfg->reward_item.num;
		contentparam.item_list[0].is_bind = cur_tree_cfg->reward_item.is_bind;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward, RAND_ACTIVITY_TYPE_MONEY_TREE);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			m_activity_info.ra_money_tree_server_reward_has_fetch_reward_flag |= (1 << seq);
		}
	}
}

void RoleActivity::RACheckLimitTimeRebateReward()
{
	const RandActivityLimitTimeRebateCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeRebateCfg();
	if (NULL != cfg)
	{
		for (int cfg_index = 0; cfg_index < cfg->cfg_count && cfg_index < RA_LIMIT_TIME_REBATE_MAX_CFG_COUNT; cfg_index++)
		{
			if (0 != (m_activity_info.ra_limit_time_rebate_reward_flag & (1 << cfg_index)))
			{
				continue;
			}

			int satisfied_day = 0;
			for (int day = 0; day < m_activity_info.ra_limit_time_rebate_total_chongzhi_days && day < RA_LIMIT_TIME_REBATE_MAX_DAY; day++)
			{
				if (m_activity_info.ra_limit_time_rebate_chongzhi_list[day] >= cfg->cfg_list[cfg_index].chongzhi_cout)
				{
					satisfied_day++;
				}
			}

			if (cfg->cfg_list[cfg_index].need_day <= satisfied_day)
			{
				static MailContentParam contentparam; contentparam.Reset();

				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg->cfg_list[cfg_index].reward_item.item_id);
				if (NULL == reward_item_base)
				{
					continue;;
				}

				contentparam.item_list[0].item_id = cfg->cfg_list[cfg_index].reward_item.item_id;
				contentparam.item_list[0].num = cfg->cfg_list[cfg_index].reward_item.num;
				contentparam.item_list[0].is_bind = cfg->cfg_list[cfg_index].reward_item.is_bind ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward, RAND_ACTIVITY_TYPE_LIMIT_TIME_REBATE);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

					gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckLimitTimeRebateReward::user[%d %s], reward[%s]", m_role->GetUID(), m_role->GetName(),
						ItemConfigDataLog(&cfg->cfg_list[cfg_index].reward_item, NULL));
				}
			}

			m_activity_info.ra_limit_time_rebate_reward_flag |= (1 << cfg_index);
		}
	}

	m_activity_info.ra_limit_time_rebate_cur_day_is_chongzhi = 0;
	m_activity_info.ra_limit_time_rebate_total_chongzhi_days = 0;
	m_activity_info.ra_limit_time_rebate_reward_flag = 0;
	m_activity_info.ra_limit_time_rebate_cur_day_chongzhi = 0;
	memset(m_activity_info.ra_limit_time_rebate_chongzhi_list, 0, sizeof(m_activity_info.ra_limit_time_rebate_chongzhi_list));

	this->SendLimitTimeRebateInfo();
}

void RoleActivity::RACheckHaloUpgradeGiveReward()
{
	//if (m_activity_info.ra_halo_upgrade_fetch_reward_flag == m_activity_info.ra_halo_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetHaloUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count && i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_halo_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_halo_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_halo_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_halo_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetHaloUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			m_activity_info.ra_halo_upgrade_fetch_reward_flag |= (1 << i);

	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_halo_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_halo_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->rare_reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->rare_reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->rare_reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_halo_upgrade_reward_content,
	//				RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW, cfg_item->need_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_halo_upgrade_can_reward_flag = 0;
	//this->SendRAHaloUpgradeInfo();
}

void RoleActivity::RACheckFootPrintUpgradeGiveReward()
{
	//if (m_activity_info.ra_footprint_upgrade_fetch_reward_flag == m_activity_info.ra_footprint_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetFootPrintUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count && i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_footprint_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_footprint_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_footprint_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_footprint_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetFootPrintUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			m_activity_info.ra_footprint_upgrade_fetch_reward_flag |= (1 << i);

	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_footprint_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_footprint_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->rare_reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->rare_reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->rare_reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_footprint_upgrade_reward_content,
	//				RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW, cfg_item->need_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_footprint_upgrade_can_reward_flag = 0;
	//this->SendRAFootprintUpgradeInfo();
}

void RoleActivity::RACheckFightMountUpgradeGiveReward()
{
	//if (m_activity_info.ra_fightmount_upgrade_fetch_reward_flag == m_activity_info.ra_fightmount_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetFightmountUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count && i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_fightmount_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_fightmount_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_fightmount_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_fightmount_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetFightMountUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			m_activity_info.ra_fightmount_upgrade_fetch_reward_flag |= (1 << i);

	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_fightmount_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_fightmount_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->rare_reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->rare_reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->rare_reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_fightmount_upgrade_reward_content,
	//				RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW, cfg_item->need_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_fightmount_upgrade_can_reward_flag = 0;
	//this->SendRAFightMountUpgradeInfo();
}

void RoleActivity::RACheckShengongUpgradeGiveReward()
{
	//if (m_activity_info.ra_shengong_upgrade_fetch_reward_flag == m_activity_info.ra_shengong_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetShengongUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count && i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shengong_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shengong_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_shengong_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_shengong_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShengongUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			m_activity_info.ra_shengong_upgrade_fetch_reward_flag |= (1 << i);

	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{								
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_shengong_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_shengong_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);

	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_shengong_upgrade_reward_content,
	//				RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW, cfg_item->need_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_shengong_upgrade_can_reward_flag = 0;
	//this->SendRAShengongUpgradeInfo();
}

void RoleActivity::RACheckShenyiUpgradeGiveReward()
{
	//if (m_activity_info.ra_shenyi_upgrade_fetch_reward_flag == m_activity_info.ra_shenyi_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetShenyiUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count && i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shenyi_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shenyi_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_shenyi_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_shenyi_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShenyiUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			m_activity_info.ra_shenyi_upgrade_fetch_reward_flag |= (1 << i);

	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_shenyi_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_shenyi_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);

	//				if (NULL != rare_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_shenyi_upgrade_reward_content,
	//				RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW, cfg_item->need_grade);
	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_shenyi_upgrade_can_reward_flag = 0;
	//this->SendRAShenyiUpgradeInfo();
}

void RoleActivity::RACheckYaoShiUpgradeGiveReward()
{
	//if (m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag == m_activity_info.ra_yaoshi_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetYaoShiUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_yaoshi_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_yaoshi_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityYaoShiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetYaoShiUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_yaoshi_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_yaoshi_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_yaoshi_upgrade_reward_content, cfg_item->need_yaoshi_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_yaoshi_upgrade_can_reward_flag = 0;
	//this->SendRAYaoShiUpgradeInfo();
}

void RoleActivity::RACheckTouShiUpgradeGiveReward()
{
	//if (m_activity_info.ra_toushi_upgrade_fetch_reward_flag == m_activity_info.ra_toushi_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetTouShiUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_toushi_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_toushi_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_toushi_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_toushi_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_toushi_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityTouShiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTouShiUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_toushi_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_toushi_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_toushi_upgrade_reward_content, cfg_item->need_toushi_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_toushi_upgrade_can_reward_flag = 0;
	//this->SendRATouShiUpgradeInfo();
}

void RoleActivity::RACheckQiLinBiUpgradeGiveReward()
{
	//if (m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag == m_activity_info.ra_qilinbi_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetQiLinBiUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_qilinbi_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_qilinbi_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityQiLinBiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetQiLinBiUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_qilinbi_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_qilinbi_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_qilinbi_upgrade_reward_content, cfg_item->need_qilinbi_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_qilinbi_upgrade_can_reward_flag = 0;
	//this->SendRAQiLinBiUpgradeInfo();
}

void RoleActivity::RACheckMaskUpgradeGiveReward()
{
	//if (m_activity_info.ra_mask_upgrade_fetch_reward_flag == m_activity_info.ra_mask_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetMaskUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mask_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mask_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_mask_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_mask_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_mask_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityMaskUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMaskUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_mask_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_mask_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_mask_upgrade_reward_content, cfg_item->need_mask_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_mask_upgrade_can_reward_flag = 0;
	//this->SendRAMaskUpgradeInfo();
}

void RoleActivity::RACheckXianBaoUpgradeGiveReward()
{
	//if (m_activity_info.ra_xianbao_upgrade_fetch_reward_flag == m_activity_info.ra_xianbao_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetXianBaoUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_xianbao_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_xianbao_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_xianbao_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_xianbao_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_xianbao_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityXianBaoUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetXianBaoUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_xianbao_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_xianbao_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_xianbao_upgrade_reward_content, cfg_item->need_xianbao_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_xianbao_upgrade_can_reward_flag = 0;
	//this->SendRAXianBaoUpgradeInfo();
}




void RoleActivity::RACheckLingZhuUpgradeGiveReward()
{
	//if (m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag == m_activity_info.ra_lingzhu_upgrade_can_reward_flag)
	//{
	//	return;
	//}

	//int reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetLingZhuUpgradeRewardCfgCount();
	//for (int i = 0; i < reward_count; ++i)
	//{
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_lingzhu_upgrade_can_reward_flag) * 8);
	//	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag) * 8);

	//	if (0 != (m_activity_info.ra_lingzhu_upgrade_can_reward_flag & (1 << i)) &&
	//		0 == (m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag & (1 << i)))
	//	{
	//		m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag |= (1 << i);

	//		const RandActivityLingZhuUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingZhuUpgradeCfgBySeq(i);
	//		if (NULL != cfg_item)
	//		{
	//			static MailContentParam contentparam; contentparam.Reset();

	//			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	//			if (NULL != reward_item_base)
	//			{
	//				contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//				contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//				contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//				contentparam.item_list[contentparam.item_count].invalid_time = reward_item_base->CalInvalidTime();
	//				++contentparam.item_count;
	//			}

	//			if (0 == (m_activity_info.ra_lingzhu_upgrade_rare_fetch_reward_flag & (1 << i)))
	//			{
	//				m_activity_info.ra_lingzhu_upgrade_rare_fetch_reward_flag |= (1 << i);

	//				const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
	//				if (NULL != rare_reward_item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
	//				{
	//					contentparam.item_list[contentparam.item_count].item_id = cfg_item->reward_item.item_id;
	//					contentparam.item_list[contentparam.item_count].num = cfg_item->reward_item.num;
	//					contentparam.item_list[contentparam.item_count].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
	//					contentparam.item_list[contentparam.item_count].invalid_time = rare_reward_item_base->CalInvalidTime();
	//					++contentparam.item_count;
	//				}
	//			}

	//			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_lingzhu_upgrade_reward_content, cfg_item->need_lingzhu_grade);

	//			if (contentparam.item_count > 0 && length > 0)
	//			{
	//				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	//			}
	//		}
	//	}
	//}

	//m_activity_info.ra_lingzhu_upgrade_can_reward_flag = 0;
	//this->SendRALingZhuUpgradeInfo();
}

void RoleActivity::ReissueMiJingXunBao3FetchPersonalReward()
{

	int total_reward_num = LOGIC_CONFIG->GetRandActivityCfg().GetMiJingXunBao3TotalRewardNum();
	for (int i = 0; i < total_reward_num; ++i)
	{
		if (0 != (m_activity_info.ra_mijingxunbao3_personal_reward_flag & (1 << i)))
		{
			continue;
		}
		else
		{
			const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityMiJingXunBao3PersonalRewardCfg(i, m_activity_info.ra_mijingxunbao3_role_chou_times);
			if (nullptr == reward_cfg)
			{
				return;
			}

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = reward_cfg->reward_item.item_id;
				contentparam.item_list[0].num = reward_cfg->reward_item.num;
				contentparam.item_list[0].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_MIJINGXUNBAO3);
				if (length > 0)
				{
					m_activity_info.ra_mijingxunbao3_personal_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	m_activity_info.ra_mijingxunbao3_role_chou_times = 0;
	m_activity_info.ra_mijingxunbao3_personal_reward_flag = 0;

	this->SendRAMiJingXunBao3Info();
}

void RoleActivity::ReissueHuanLeZaDanFetchPersonalReward()
{

	int total_reward_num = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeZaDanTotalRewardNum();
	for (int i = 0; i < total_reward_num; ++i)
	{
		if (0 != (m_activity_info.ra_huanlezadan_personal_reward_flag & (1 << i)))
		{
			continue;
		}
		else
		{
			const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityHuanLeZaDanPersonalRewardCfg(i, m_activity_info.ra_huanlezadan_role_chou_times);
			if (nullptr == reward_cfg)
			{
				return;
			}

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = reward_cfg->reward_item.item_id;
				contentparam.item_list[0].num = reward_cfg->reward_item.num;
				contentparam.item_list[0].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_HUANLE_ZADAN);
				if (length > 0)
				{
					m_activity_info.ra_huanlezadan_personal_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	m_activity_info.ra_huanlezadan_role_chou_times = 0;
	m_activity_info.ra_huanlezadan_personal_reward_flag = 0;

	this->SendRAHuanLeZaDanInfo();
}

void RoleActivity::ReissueHuanLeYaoJiangFetchPersonalReward()
{

	int total_reward_num = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeYaoJiangTotalRewardNum();
	for (int i = 0; i < total_reward_num; ++i)
	{
		if (0 != (m_activity_info.ra_huanleyaojiang_personal_reward_flag & (1 << i)))
		{
			continue;
		}
		else
		{
			const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityHuanLeYaoJiangPersonalRewardCfg(i, m_activity_info.ra_huanleyaojiang_role_chou_times);
			if (nullptr == reward_cfg)
			{
				return;
			}

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = reward_cfg->reward_item.item_id;
				contentparam.item_list[0].num = reward_cfg->reward_item.num;
				contentparam.item_list[0].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG);
				if (length > 0)
				{
					m_activity_info.ra_huanleyaojiang_personal_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	m_activity_info.ra_huanleyaojiang_role_chou_times = 0;
	m_activity_info.ra_huanleyaojiang_personal_reward_flag = 0;

	this->SendRAHuanLeYaoJiangInfo();
}

void RoleActivity::ReissueHuanLeYaoJiang2FetchPersonalReward()
{
	int total_reward_num = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeYaoJiang2TotalRewardNum();
	for (int i = 0; i < total_reward_num; ++i)
	{
		if (0 != (m_activity_info.ra_huanleyaojiang_2_personal_reward_flag & (1 << i)))
		{
			continue;
		}
		else
		{
			const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityHuanLeYaoJiang2PersonalRewardCfg(i, m_activity_info.ra_huanleyaojiang_2_role_chou_times);
			if (nullptr == reward_cfg)
			{
				return;
			}

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = reward_cfg->reward_item.item_id;
				contentparam.item_list[0].num = reward_cfg->reward_item.num;
				contentparam.item_list[0].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG);
				if (length > 0)
				{
					m_activity_info.ra_huanleyaojiang_2_personal_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	m_activity_info.ra_huanleyaojiang_2_role_chou_times = 0;
	m_activity_info.ra_huanleyaojiang_2_personal_reward_flag = 0;

	this->SendRAHuanLeYaoJiang2Info();
}

void RoleActivity::OnRAExpenseNiceGiftCheckGiveReward()
{
	int total_num = LOGIC_CONFIG->GetRandActivityCfg().GetEepenseNiceGiftTotalStageNum();

	for (int i = 0; i < total_num; ++i)
	{
		if (0 == (m_activity_info.ra_expense_nice_gift_grand_total_can_fetch_flag & (1 << i)))
		{
			continue;
		}

		if (0 != (m_activity_info.ra_expense_nice_gift_grand_total_has_fetch_flag & (1 << i)))
		{
			continue;
		}

		ItemConfigData *rewared_list = nullptr;
		bool ret = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftTotalFetchReward(&rewared_list, i);

		if (ret && nullptr != rewared_list)
		{
			static MailContentParam contentparam; contentparam.Reset();
		
			for (int j = 0; j < MAX_ATTACHMENT_ITEM_NUM; ++j)
			{
				const ItemBase *reward_item_base = ITEMPOOL->GetItem(rewared_list[j].item_id);
				if (nullptr != reward_item_base)
				{
					contentparam.item_list[j].item_id = rewared_list[j].item_id;
					contentparam.item_list[j].num = rewared_list[j].num;
					contentparam.item_list[j].is_bind = (rewared_list[j].is_bind) ? 1 : 0;
					contentparam.item_list[j].invalid_time = reward_item_base->CalInvalidTime();
				}
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT);
			if (length > 0)
			{
				m_activity_info.ra_expense_nice_gift_grand_total_has_fetch_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}
	}

	m_activity_info.ra_expense_nice_gift_grand_total_has_fetch_flag = 0;
	m_activity_info.ra_expense_nice_gift_grand_total_can_fetch_flag = 0;

	this->SendRAExpenseNiceGiftInfo();
}

void RoleActivity::CheckRAOfflineSingleChargeReward0()
{
	const RandActivityOfflineSingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetOfflineSingleChargeCfg0(m_activity_info.ra_offline_single_charge_max_value_0, m_activity_info.ra_offline_single_charge_join_timestamp_0);
	if (NULL == sc_cfg)
	{
		return;
	}

	// 拿最高档奖励
	if (RandActivityOfflineSingleChargeCfg::REWARD_TYPE_MAX_GIFT == sc_cfg->reward_type)
	{
		// 单笔充值达到要求，发放奖励
		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(sc_cfg->reward_item.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = sc_cfg->reward_item.item_id;
			contentparam.item_list[0].num = sc_cfg->reward_item.num;
			contentparam.item_list[0].is_bind = (sc_cfg->reward_item.is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_single_charge_reward_content, m_activity_info.ra_offline_single_charge_max_value_0);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0);

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge::user[%d, %s], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
		}
	}

	m_activity_info.ra_offline_single_charge_max_value_0 = -1;
	memset(m_activity_info.ra_offline_single_charge_reward_times_list_0, 0, sizeof(m_activity_info.ra_offline_single_charge_reward_times_list_0));
}

void RoleActivity::CheckRAOfflineSingleChargeReward1()
{
	const RandActivityOfflineSingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetOfflineSingleChargeCfg1(m_activity_info.ra_offline_single_charge_max_value_1, m_activity_info.ra_offline_single_charge_join_timestamp_1);
	if (NULL == sc_cfg)
	{
		return;
	}

	// 拿最高档奖励
	if (RandActivityOfflineSingleChargeCfg::REWARD_TYPE_MAX_GIFT == sc_cfg->reward_type)
	{
		// 单笔充值达到要求，发放奖励
		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(sc_cfg->reward_item.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = sc_cfg->reward_item.item_id;
			contentparam.item_list[0].num = sc_cfg->reward_item.num;
			contentparam.item_list[0].is_bind = (sc_cfg->reward_item.is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_single_charge_reward_content, m_activity_info.ra_offline_single_charge_max_value_1);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1);

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge::user[%d, %s], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
		}
	}

	m_activity_info.ra_offline_single_charge_max_value_1 = -1;
	memset(m_activity_info.ra_offline_single_charge_reward_times_list_1, 0, sizeof(m_activity_info.ra_offline_single_charge_reward_times_list_1));
}

void RoleActivity::CheckRAOfflineSingleChargeReward2()
{
	const RandActivityOfflineSingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetOfflineSingleChargeCfg2(m_activity_info.ra_offline_single_charge_max_value_2, m_activity_info.ra_offline_single_charge_join_timestamp_2);
	if (NULL == sc_cfg)
	{
		return;
	}

	// 拿最高档奖励
	if (RandActivityOfflineSingleChargeCfg::REWARD_TYPE_MAX_GIFT == sc_cfg->reward_type)
	{
		// 单笔充值达到要求，发放奖励
		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(sc_cfg->reward_item.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = sc_cfg->reward_item.item_id;
			contentparam.item_list[0].num = sc_cfg->reward_item.num;
			contentparam.item_list[0].is_bind = (sc_cfg->reward_item.is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_single_charge_reward_content, m_activity_info.ra_offline_single_charge_max_value_2);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2);

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge::user[%d, %s], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
		}
	}

	m_activity_info.ra_offline_single_charge_max_value_2 = -1;
	memset(m_activity_info.ra_offline_single_charge_reward_times_list_2, 0, sizeof(m_activity_info.ra_offline_single_charge_reward_times_list_2));
}

void RoleActivity::CheckRAOfflineTotalChargeReward0()
{
	const RandActivityOfflineTotalChargeCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalOfflineChargeCfg0(m_activity_info.ra_offline_total_charge_begin_timestamp_0);
	if (nullptr != cfg)
	{
		int begin_index = cfg->chongzhi_list_count > RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT ? RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT : cfg->chongzhi_list_count;
		for (int i = begin_index - 1; i >= 0; --i)
		{
			const RandActivityOfflineTotalChargeCfg::ConfigItem &cfg_item = cfg->chongzhi_list[i];
			if (cfg_item.reward_type != RandActivityOfflineTotalChargeCfg::REWARD_TYPE_MAX_GIFT)
			{
				break;
			}

			if (m_activity_info.ra_offline_total_charge_cur_total_charge_0 >= cfg_item.need_chongzhi_num)
			{
				if (0 == (m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_0 & (1 << cfg_item.seq)))
				{
					static MailContentParam contentparam; contentparam.Reset();

					for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
					{
						const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item.reward_item[i].item_id);
						if (nullptr != reward_item_base)
						{
							contentparam.AddItem(cfg_item.reward_item[i]);
						}
					}

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_total_charge_reward_content, cfg_item.need_chongzhi_num);
					if (length > 0)
					{
						m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_0 |= 1 << cfg_item.seq;

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

						gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAOfflineSingleChargeCheckCharge0::user[%d, %s], reward_item[0][%s],reward_item[1][%s],reward_item[2][%s]",
							m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&cfg_item.reward_item[0], NULL), ItemConfigDataLog(&cfg_item.reward_item[1], NULL),
							ItemConfigDataLog(&cfg_item.reward_item[2], NULL));

						break;
					}
				}
			}
		}
	}

	m_activity_info.ra_offline_total_charge_cur_total_charge_0 = 0;
	m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_0 = 0;
}

void RoleActivity::CheckRAOfflineTotalChargeReward1()
{
	const RandActivityOfflineTotalChargeCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalOfflineChargeCfg1(m_activity_info.ra_offline_total_charge_begin_timestamp_1);
	if (nullptr != cfg)
	{
		int begin_index = cfg->chongzhi_list_count > RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT ? RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT : cfg->chongzhi_list_count;
		for (int i = begin_index - 1; i >= 0; --i)
		{
			const RandActivityOfflineTotalChargeCfg::ConfigItem &cfg_item = cfg->chongzhi_list[i];
			if (cfg_item.reward_type != RandActivityOfflineTotalChargeCfg::REWARD_TYPE_MAX_GIFT)
			{
				break;
			}

			if (m_activity_info.ra_offline_total_charge_cur_total_charge_1 >= cfg_item.need_chongzhi_num)
			{
				if (0 == (m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_1 & (1 << cfg_item.seq)))
				{
					static MailContentParam contentparam; contentparam.Reset();

					for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
					{
						const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item.reward_item[i].item_id);
						if (nullptr != reward_item_base)
						{
							contentparam.AddItem(cfg_item.reward_item[i]);
						}
					}

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_total_charge_reward_content, cfg_item.need_chongzhi_num);
					if (length > 0)
					{
						m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_1 |= 1 << cfg_item.seq;

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

						gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAOfflineSingleChargeCheckCharge1::user[%d, %s], reward_item[0][%s],reward_item[1][%s],reward_item[2][%s]",
							m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&cfg_item.reward_item[0], NULL), ItemConfigDataLog(&cfg_item.reward_item[1], NULL),
							ItemConfigDataLog(&cfg_item.reward_item[2], NULL));

						break;
					}
				}
			}
		}
	}

	m_activity_info.ra_offline_total_charge_cur_total_charge_1 = 0;
	m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_1 = 0;
}

void RoleActivity::CheckRAOfflineTotalChargeReward2()
{
	const RandActivityOfflineTotalChargeCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalOfflineChargeCfg2(m_activity_info.ra_offline_total_charge_begin_timestamp_1);
	if (nullptr != cfg)
	{
		int begin_index = cfg->chongzhi_list_count > RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT ? RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT : cfg->chongzhi_list_count;
		for (int i = begin_index - 1; i >= 0; --i)
		{
			const RandActivityOfflineTotalChargeCfg::ConfigItem &cfg_item = cfg->chongzhi_list[i];
			if (cfg_item.reward_type != RandActivityOfflineTotalChargeCfg::REWARD_TYPE_MAX_GIFT)
			{
				break;
			}

			if (m_activity_info.ra_offline_total_charge_cur_total_charge_2 >= cfg_item.need_chongzhi_num)
			{
				if (0 == (m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_2 & (1 << cfg_item.seq)))
				{
					static MailContentParam contentparam; contentparam.Reset();

					for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
					{
						const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item.reward_item[i].item_id);
						if (nullptr != reward_item_base)
						{
							contentparam.AddItem(cfg_item.reward_item[i]);
						}
					}

					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_total_charge_reward_content, cfg_item.need_chongzhi_num);
					if (length > 0)
					{
						m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_2 |= 1 << cfg_item.seq;

						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

						gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAOfflineSingleChargeCheckCharge2::user[%d, %s], reward_item[0][%s],reward_item[1][%s],reward_item[2][%s]",
							m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&cfg_item.reward_item[0], NULL), ItemConfigDataLog(&cfg_item.reward_item[1], NULL),
							ItemConfigDataLog(&cfg_item.reward_item[2], NULL));

						break;
					}
				}
			}
		}
	}

	m_activity_info.ra_offline_total_charge_cur_total_charge_2 = 0;
	m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_2 = 0;
}

void RoleActivity::RACheckVersionTotalChargeGiveReward()
{
	int last_activity_got_max_seq = LOGIC_CONFIG->GetRandActivityCfg().GetVersionTotalChargeSeqWithCharge(m_activity_info.ra_version_total_charge_value);
	if (last_activity_got_max_seq < 0)
	{
		return;
	}

	for (int seq = 0; seq <= last_activity_got_max_seq; ++seq)
	{
		if (0 != (m_activity_info.ra_version_total_charge_reward_has_fetch_flag & (1 << seq)))
		{
			continue;
		}

		const RandActivityTotalChargeRewardConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetVersionTotalChargeRewardWithSeq(seq);
		if (nullptr == cfg_item)
		{
			return;
		}

		{
			// 发邮件
			static MailContentParam contentparam; contentparam.Reset();

			int reward_item_count = 0;
			for (int i = 0; i < cfg_item->item_count && reward_item_count < MAX_ATTACHMENT_ITEM_NUM; ++i)
			{
				const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->item_list[i].item_id);
				if (nullptr != reward_item_base)
				{
					contentparam.item_list[reward_item_count].item_id = cfg_item->item_list[i].item_id;
					contentparam.item_list[reward_item_count].num = cfg_item->item_list[i].num;
					contentparam.item_list[reward_item_count].is_bind = (cfg_item->item_list[i].is_bind) ? 1 : 0;
					contentparam.item_list[reward_item_count].invalid_time = reward_item_base->CalInvalidTime();
					++reward_item_count;
				}
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge_bu_reward_content,
				RAND_ACTIVITY_TYPE_VERSIONS_GRAND_TOTAL_CHARGE);
			if (length > 0)
			{
				m_activity_info.ra_version_total_charge_reward_has_fetch_flag |= (1 << seq);
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		{
			// 日志
			std::string get_item_log;
			ItemConfigDataListLog(get_item_log, cfg_item->item_count, cfg_item->item_list);

			gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckVersionTotalChargeGiveReward user[%d, %s], level[%d], reward_seq[%d], reward_flag[%d], item_list[%s]",
				m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), seq, m_activity_info.ra_version_total_charge_reward_has_fetch_flag, get_item_log.c_str());

			//ROLE_LOG_QUICK6(LOG_TYPE_RAND_ACTIVITY_TOTAL_CHONGZHI, m_role, seq, m_activity_info.ra_version_total_charge_reward_has_fetch_flag, nullptr, nullptr);
		}
	}
}

void RoleActivity::OnRAExpenseNiceGift2CheckGiveReward()
{
	const int max_seq = LOGIC_CONFIG->GetRandActivityCfg().GetEepenseNiceGift2RewardCfgSeqMax();

	for (int i = 0; i <= max_seq; ++i)
	{
		if (0 == (m_activity_info.ra_expense_nice_gift2_grand_total_can_fetch_flag & (1 << i)))
		{
			continue;
		}

		if (0 != (m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag & (1 << i)))
		{
			continue;
		}

		int activity_day_interval = GetDayIndex(m_activity_info.ra_expense_nice_gift2_begin_timestamp, m_activity_info.ra_expense_nice_gift_join_timestamp) + 1;

		const RandActivityExpenseNiceGift2GrandTotal::RewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGift2GrandTotalReward(i, activity_day_interval);

		if (reward_cfg != nullptr)
		{
			static MailContentParam contentparam; contentparam.Reset();

			for (int j = 0; j < reward_cfg->reward_item_count && j < MAX_ATTACHMENT_ITEM_NUM; ++j)
			{
				const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item_list[j].item_id);
				if (nullptr != reward_item_base)
				{
					contentparam.item_list[j].item_id = reward_cfg->reward_item_list[j].item_id;
					contentparam.item_list[j].num = reward_cfg->reward_item_list[j].num;
					contentparam.item_list[j].is_bind = (reward_cfg->reward_item_list[j].is_bind) ? 1 : 0;
					contentparam.item_list[j].invalid_time = reward_item_base->CalInvalidTime();
				}
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT_2);
			if (length > 0)
			{
				m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}
	}

	m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag = 0;
	m_activity_info.ra_expense_nice_gift2_grand_total_can_fetch_flag = 0;

	this->SendRAExpenseNiceGift2Info();
}
