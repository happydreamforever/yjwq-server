#include "other/roleactivity/roleactivity.hpp"
#include "world.h"
#include "engineadapter.h"
#include "gamecommon.h"
#include "obj/character/role.h"
#include "obj/otherobj/gatherobj.h"
#include "obj/character/monster.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "monster/monsterpool.h"
#include "scene/scene.h"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "task/taskpool.h"
#include "gameworld/monster/drop/droppool.hpp"
#include "other/event/eventhandler.hpp"
#include "other/route/mailroute.hpp"
#include "servercommon/noticenum.h"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"
#include "config/logicconfigmanager.hpp"
#include "other/vip/vipconfig.hpp"
#include "config/activityconfig/goldturntableconfig.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "config/activityconfig/opengameactivityconfig.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "protocal/msgactivity.hpp"
#include "protocal/msgrole.h"
#include "gameworld/gamelog.h"
#include "item/itempool.h"
#include "global/guild/guildmanager.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "gameworld/gameworld/global/guild/guild.hpp"
#include "gameworld/gameworld/global/usercache/usercache.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "global/rank/topranker.hpp"
#include "global/randactivity/impl/randactivityluckroll.hpp"
#include "global/randactivity/impl/randactivityserverpanicbuy.hpp"
#include "global/randactivity/impl/randactivityshouyouyuxiang.hpp"
#include "global/rank/rankmanager.hpp"
#include "global/randactivity/impl/randactivitycornucopia.hpp"
#include "global/randactivity/impl/randactivitylevellottery.hpp"
#include "global/randactivity/impl/randactivitychongzhiniuegg.hpp"
#include "global/randactivity/impl/randactivityzhenbaoge.hpp"
#include "global/randactivity/impl/randactivitymoneytree.hpp"
#include "global/randactivity/impl/randactivityspecialappearancepassiverank.hpp"
#include "global/randactivity/impl/randactivityspecialappearancerank.hpp"
#include "global/randactivity/impl/randactivitymine.hpp"
#include "global/randactivity/impl/randactivityarmyday.hpp"
#include "global/randactivity/impl/randactivitymoneytree2.hpp"
#include "global/randactivity/impl/randactivityzhenbaoge2.hpp"
#include "global/randactivity/impl/randactivitypromotingposition.hpp"
#include "global/randactivity/impl/randactivityblackmarket.hpp"
#include "global/randactivity/impl/randactivitymarryme.hpp"
#include "global/randactivity/impl/randactivitygoldenpig.hpp"
#include "global/randactivity/impl/randactivityrushbuying.hpp"
#include "global/randactivity/impl/randactivitytianmingdivination.hpp"
#include "global/randactivity/impl/randactivitylighttowerexplore.hpp"
#include "global/randactivity/impl/randactivitykingdraw.hpp"
#include "global/randactivity/impl/randactivityextremelucky.hpp"
#include "global/randactivity/impl/randactivitymaphunt.h"
#include "global/randactivity/impl/randactivityfanfan.hpp"
#include "gameworld/gameworld/item/itembase.h"
#include "gameworld/gameworld/item/gift/defgift.hpp"
#include "equipment/equipmentmanager.h"
#include "item/knapsack.h"
#include "other/rank/rankshadow.h"
#include "other/mentality/mentality.hpp"
#include "other/vip/vip.hpp"
#include "other/chestshop/rolechestshop.hpp"
#include "other/shop/roleshop.hpp"
#include "other/capability/capability.hpp"
#include "other/daycounter/daycounter.hpp"
#include "other/activedegree/activedegree.hpp"
#include "other/sublock/sublock.hpp"
#include "other/mount/mountmanager.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "equipment/stonemananger.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/halo/halomanager.hpp"
#include "other/footprint/footprint.hpp"
#include "other/shengong/shengongmanager.hpp"
#include "other/shenyi/shenyimanager.hpp"
#include "other/fb/rolepatafb.hpp"
#include "other/fb/roledailyfb.hpp"
#include "config/activityconfig/chongzhiconfig.hpp"
#include "other/yaoshi/yaoshimanager.hpp"
#include "other/toushi/toushimanager.hpp"
#include "other/qilinbi/qilinbimanager.hpp"
#include "global/randactivity/impl/randactivityguagua.hpp"
#include "config/activityconfig/chongzhiconfig.hpp"
#include "other/mask/maskmanager.hpp"
#include "other/xianbao/xianbaomanager.hpp"
#include "other/lingzhu/lingzhumanager.hpp"
#include "other/lingchong/lingchongmanager.hpp"
#include "other/linggong/linggongmanager.hpp"
#include "other/lingqi/lingqimanager.hpp"
#include "other/qingyuan/qingyuanconfig.hpp"

// --------------------------------------------------------------------------------------------------------
// 随机活动
// --------------------------------------------------------------------------------------------------------
// ------------------------------
// 巡游
// ------------------------------
void RoleActivity::OnMarryReserveReq(int reserve_index, int marry_level, int rune_index)
{

}

void RoleActivity::OnMarryXunyouOpera(int opera_type)
{

}

void RoleActivity::OnMarryHunyanInvite(int be_invite_uid, int rune_index, bool is_free_invite)
{

}

void RoleActivity::AddMarryXunyouMeiguiUseTimes(int times)
{

}

void RoleActivity::OnBuyXunyouOpera(int op_type)
{

}

void RoleActivity::SendXunyouOperaInfo()
{

}

// ------------------------------
// 约会
// ------------------------------
void RoleActivity::OnDatingInviteReq(const UserID &target_user_id, bool is_specific_invite)
{

}

void RoleActivity::OnDatingInviteCheckTarget(const UserID &req_user_id, bool is_specific_invite)
{

}

void RoleActivity::OnDatingInviteAck(const UserID &req_user_id, bool is_agree)
{

}

void RoleActivity::OnDatingConsume(ggprotocal::DatingConsume *dc)
{

}

void RoleActivity::OnDatingReward(ggprotocal::DatingReward *dr)
{

}

void RoleActivity::OnDatingUpdateAddExp(ggprotocal::DatingUpdateAddExp *duae)
{

}

void RoleActivity::OnDatingDaycountCheck(ggprotocal::DatingDaycountCheck *ddc)
{

}

void RoleActivity::OnMountUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAMountUpgradeReward();
	}
}

void RoleActivity::OnWingUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAWingUpgradeReward();
	}
}

void RoleActivity::OnHaloUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAHaloUpgradeReward();
	}
}

void RoleActivity::OnFootPrintUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAFootPrintUpgradeReward();
	}
}

void RoleActivity::OnFightMountUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAFightMountUpgradeReward();
	}
}

void RoleActivity::OnShengongUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAShengongUpgradeReward();
	}
}

void RoleActivity::OnShenyiUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAShenyiUpgradeReward();
	}
}

void RoleActivity::OnYaoShiUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAYaoShiUpgradeReward();
	}
}

void RoleActivity::OnTouShiUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRATouShiUpgradeReward();
	}
}

void RoleActivity::OnQiLinBiUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAQiLinBiUpgradeReward();
	}
}

void RoleActivity::OnMaskUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAMaskUpgradeReward();
	}
}

void RoleActivity::OnXianBaoUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRAXianBaoUpgradeReward();
	}
}

void RoleActivity::OnLingZhuUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRALingZhuUpgradeReward();
	}
}

void RoleActivity::OnLingChongUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRALingChongUpgradeReward();
	}
}

void RoleActivity::OnLingGongUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRALingGongUpgradeReward();
	}
}

void RoleActivity::OnLingQiUpgrade(int old_grade, int to_grade)
{
	if (to_grade > old_grade)
	{
		this->CheckRALingQiUpgradeReward();
	}
}

void RoleActivity::OnVipQifu(int qifu_type, int qifu_times)
{
	if (qifu_type > QIFU_TYPE_INVALID && qifu_type < QIFU_TYPE_MAX)
	{
		this->RAQuanminQifuAddQifuTimes(qifu_times);
	}
}

void RoleActivity::OnJoinGuild(GuildID guild_id)
{
	this->SendGuildFbInfo();
	this->SyncGuildFbStatus();
	this->SyncGuildBeastInfo();
	this->SyncGuildBonfireStatus();
}

// ------------------------------
// 幸运转盘
// ------------------------------
void RoleActivity::OnRALuckyRollOperaReq(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LUCKY_ROLL))
	{
		m_role->NoticeNum(errornum::EN_CLOSE_LUCKYROLL_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LUCKY_ROLL);

	switch (opera_type)
	{
	case Protocol::RA_LUCKY_ROLL_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRALuckyRollActivityInfo();
	}
	break;

	case Protocol::RA_LUCKY_ROLL_OPERA_TYPE_ROLL:
	{
		// 抽奖逻辑
		this->OnRALuckyRollRoll();
	}
	break;

	case Protocol::RA_LUCKY_ROLL_OPERA_TYPE_10_COUNT_ROLL:
	{
		for (int i = 0; i < RAND_ACTIVITY_TEN_COUNT_ROLL; ++i)
		{
			this->OnRALuckyRollRoll();
		}
	}
	break;

	case Protocol::RA_LUCKY_ROLL_OPERA_TYPE_FETCH_EXTRA_REWARD:
	{
		this->OnRALuckyRollFetchExtralReward();
	}
	break;

	default:
		break;
	}
}


void RoleActivity::OnRALuckyRollRoll()
{
	const RandActivityLuckyRollCfg *luckyroll_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLuckyRollCfg();
	if (NULL == luckyroll_cfg)
	{
		return;
	}

	RandActivityLuckRoll *lucky_roll = RandActivityManager::Instance().GetRandActivityLuckRoll();
	if (NULL == lucky_roll)
	{
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(luckyroll_cfg->cfg.unit_roll_consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	int reward_seq = 0;

	const RandActivityLuckyRollRewardCfg *hit_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().RandLuckyRollYaojiangRewardCfg(lucky_roll->GetGoldPoll(), &reward_seq);
	if (NULL == hit_reward_cfg)
	{
		return;
	}

	long long reward_bind_gold = 0, old_gold_poll = lucky_roll->GetGoldPoll();
	if (LUCKY_ROLL_REWARD_TYPE_GOLD == hit_reward_cfg->reward_type)
	{
		reward_bind_gold = static_cast<long long>(lucky_roll->GetGoldPoll() * hit_reward_cfg->gold_percent * 1.0 / 100);
		if (reward_bind_gold <= 0)
		{
			return;
		}
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(luckyroll_cfg->cfg.unit_roll_consume_gold, "luckyroll_consume"))
	{
		return;
	}

	if (LUCKY_ROLL_REWARD_TYPE_GOLD == hit_reward_cfg->reward_type)
	{
		m_role->GetKnapsack()->GetMoney()->AddGold(reward_bind_gold, "luckyroll_receive");
		lucky_roll->AddGoldPoll(-reward_bind_gold);
	}
	else
	{
		m_role->GetKnapsack()->Put(hit_reward_cfg->reward_item, PUT_REASON_LUCKYROLL);
	}

	lucky_roll->AddGoldPoll(luckyroll_cfg->cfg.unit_enter_gold_pool_num);
	++m_activity_info.lucky_roll_activity_roll_times;

	{
		// 日志
		gamelog::g_log_rand_activity.printf(LL_INFO, "OnLuckyRollActivityRoll::user[%d, %s], use_gold[%d], roll_times[%d], reward_type[%d], "
			"reward_gold_bind[%lld], old_gold_poll[%lld], new_gold_poll[%lld], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), luckyroll_cfg->cfg.unit_roll_consume_gold, m_activity_info.lucky_roll_activity_roll_times, hit_reward_cfg->reward_type,
			reward_bind_gold, old_gold_poll, lucky_roll->GetGoldPoll(), ItemConfigDataLog(&hit_reward_cfg->reward_item, NULL));
	}

	if (hit_reward_cfg->is_broadcast)
	{
		LuckyRollRewardRecord record;
		record.user_id = m_role->GetUID();
		m_role->GetName(record.user_name);
		record.reward_type = hit_reward_cfg->reward_type;
		record.num = hit_reward_cfg->reward_item.num;
		record.item_id = hit_reward_cfg->reward_item.item_id;
		record.gold = static_cast<int>(reward_bind_gold);
		record.time_stamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		lucky_roll->AddRewardRecord(record);

		//传闻
		{
			if (LUCKY_ROLL_REWARD_TYPE_GOLD == hit_reward_cfg->reward_type)
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_luck_roll_reward_gold_notice, m_role->GetUID(),
					m_role->GetName(), (int)m_role->GetCamp(), static_cast<int>(reward_bind_gold));
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
			else
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_luck_roll_reward_item_notice, m_role->GetUID(),
					m_role->GetName(), (int)m_role->GetCamp(), (int)hit_reward_cfg->reward_item.item_id);
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	this->SendRALuckyRollRollResult(reward_seq);
	this->SendRALuckyRollActivityInfo();
}


void RoleActivity::OnRALuckyRollFetchExtralReward()
{
	RandActivityLuckRoll *lucky_roll = RandActivityManager::Instance().GetRandActivityLuckRoll();
	if (NULL == lucky_roll)
	{
		return;
	}

	const RandActivityLuckyRollCfg *luckyroll_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLuckyRollCfg();
	if (NULL == luckyroll_cfg)
	{
		return;
	}

	if (m_activity_info.lucky_roll_activity_roll_times < luckyroll_cfg->cfg.extra_reward_need_times)
	{
		m_role->NoticeNum(errornum::EN_LUCKYROLL_TIMES_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	int old_roll_times = m_activity_info.lucky_roll_activity_roll_times;

	m_activity_info.lucky_roll_activity_roll_times -= luckyroll_cfg->cfg.extra_reward_need_times;
	m_role->GetKnapsack()->Put(luckyroll_cfg->cfg.extra_reward_item, PUT_REASON_LUCKYROLL_EXTRAL);
	this->SendRALuckyRollActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnLuckyRollFetchExtralReward::user[%d, %s], old_roll_times[%d], new_roll_times[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), old_roll_times, m_activity_info.lucky_roll_activity_roll_times, ItemConfigDataLog(&luckyroll_cfg->cfg.extra_reward_item, NULL));
}

void RoleActivity::SendRALuckyRollActivityInfo()
{
	Protocol::SCLuckyRollActivityInfo lrai;
	lrai.roll_times = m_activity_info.lucky_roll_activity_roll_times;

	RandActivityLuckRoll *lucky_roll_activity = RandActivityManager::Instance().GetRandActivityLuckRoll();
	if (NULL != lucky_roll_activity)
	{
		lrai.gold_poll = static_cast<int>(lucky_roll_activity->GetGoldPoll());
		lrai.record_count = lucky_roll_activity->GetRewardRecordList(lrai.record_list);
	}

	int send_len = sizeof(lrai) - sizeof(lrai.record_list) + sizeof(lrai.record_list[0]) * lrai.record_count;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&lrai, send_len);
}

void RoleActivity::SendRALuckyRollRollResult(int reward_index)
{
	Protocol::SCLuckyRollActivityRollResult lrarr;
	lrarr.reward_index = reward_index;

	unsigned int send_len = sizeof(lrarr);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&lrarr, send_len);
}

// ------------------------------
// 全服疯狂抢购
// ------------------------------
void RoleActivity::OnRAServerPanicBuyOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SERVER_PANIC_BUY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SERVER_PANIC_BUY);

	switch (opera_type)
	{
	case Protocol::RA_SERVER_PANIC_BUY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAServerPanicBuyInfo();
	}
	break;

	case Protocol::RA_SERVER_PANIC_BUY_OPERA_TYPE_BUY_ITEM:
	{
		this->OnRAServerPanicBuyReq(param);
	}
	break;
	}
}

void RoleActivity::SendRAServerPanicBuyInfo()
{
	static Protocol::SCRAServerPanicBuyInfo spbai;

	RandActivityServerPanicBuy *rand_activity = RandActivityManager::Instance().GetRandActivityServerPanicBuy();
	if (NULL != rand_activity)
	{
		rand_activity->GetBuyItemNumList(spbai.server_buy_numlist);
	}

	memcpy(spbai.user_buy_numlist, m_activity_info.ra_server_panic_buy_numlist, sizeof(spbai.user_buy_numlist));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&spbai, sizeof(spbai));
}

void RoleActivity::OnRAServerPanicBuyReq(int item_idx)
{
	if (item_idx < 0 || item_idx >= RAND_ACTIVITY_SERVER_PANIC_BUY_ITEM_MAX_COUNT)
	{
		return;
	}

	const RandActivityServerPanicBuyCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetServerPanicBuyItemCfg(item_idx);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_server_panic_buy_numlist[item_idx] >= cfg_item->personal_limit_buy_count)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_PERSONAL_BUY_NUM_LIMIT);
		return;
	}

	RandActivityServerPanicBuy *rand_activity = RandActivityManager::Instance().GetRandActivityServerPanicBuy();
	if (NULL == rand_activity)
	{
		return;
	}

	if (rand_activity->GetBuyNum(item_idx) >= cfg_item->server_limit_buy_count)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_SERVER_BUY_NUM_LIMIT);
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(cfg_item->gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(cfg_item->gold_price, "RandActivityServerPanicBuy"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	rand_activity->OnBuyItem(item_idx);
	++m_activity_info.ra_server_panic_buy_numlist[item_idx];

	// 给予
	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_SERVER_PANIC_BUY);

	this->SendRAServerPanicBuyInfo();
}

// ------------------------------
// 个人疯狂抢购
// ------------------------------
void RoleActivity::OnRAPersonalPanicBuyOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PERSONAL_PANIC_BUY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_PERSONAL_PANIC_BUY);

	switch (opera_type)
	{
	case Protocol::RA_PERSONAL_PANIC_BUY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAPersonalPanicBuyInfo();
	}
	break;

	case Protocol::RA_PERSONAL_PANIC_BUY_OPERA_TYPE_BUY_ITEM:
	{
		this->OnRAPersonalPanicBuyReq(param);
	}
	break;
	}
}

void RoleActivity::SendRAPersonalPanicBuyInfo()
{
	static Protocol::SCRAPersonalPanicBuyInfo ppbai;
	memcpy(ppbai.buy_numlist, m_activity_info.ra_personal_panic_buy_numlist, sizeof(ppbai.buy_numlist));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ppbai, sizeof(ppbai));
}

void RoleActivity::OnRAPersonalPanicBuyReq(int item_idx)
{
	if (item_idx < 0 || item_idx >= RAND_ACTIVITY_PERSONAL_PANIC_BUY_ITEM_MAX_COUNT)
	{
		return;
	}

	const RandActivityPersonalPanicBuyCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetPersonalPanicBuyItemCfg(item_idx);
	if (nullptr == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_personal_panic_buy_numlist[item_idx] >= cfg_item->limit_buy_count)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_PERSONAL_BUY_NUM_LIMIT);
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(cfg_item->gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(cfg_item->gold_price, "RandActivityPersonalPanicBuy"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	{
		// 传闻;
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_panic_buy,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
		}
	}

	++m_activity_info.ra_personal_panic_buy_numlist[item_idx];

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_PERSONAL_PANIC_BUY);

	this->SendRAPersonalPanicBuyInfo();
}

// ------------------------------
// 单日充值返利
// ------------------------------
void RoleActivity::OnRADayChongZhiFanLiOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_FANLI))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_FANLI);

	switch (opera_type)
	{
	case Protocol::RA_DAY_CHONGZHI_FANLI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRADayChongZhiFanLiInfo();
	}
	break;

	case Protocol::RA_DAY_CHONGZHI_FANLI_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRADayChongZhiFanLiFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRADayChongZhiFanLiFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_DAY_CHONGZHI_FANLI_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_DAY_CHONGZHI_FANLI_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityDayChongZhiFanLiCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetDayChongZhiFanLiRewardCfg(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_day_chongzhi_fanli_chongzhi_num < cfg_item->need_gold)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (NULL != ITEMPOOL->GetItem(cfg_item->reward_item.item_id))
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	// 消耗
	m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag |= (1 << reward_seq);

	// 结算
	{
		if (cfg_item->reward_gold > 0)
		{
			m_role->GetKnapsack()->GetMoney()->AddGold(cfg_item->reward_gold, "RandActivityDayChongzhifanli");
		}

		if (cfg_item->reward_bind_gold > 0)
		{
			m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_bind_gold, "RandActivityDayChongzhifanli");
		}

		if (NULL != ITEMPOOL->GetItem(cfg_item->reward_item.item_id))
		{
			m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_DAY_CHONGZHI_FANLI_REWARD);
		}
	}

	this->SendRADayChongZhiFanLiInfo();

	m_role->NoticeNum(noticenum::NT_RAND_ACTIVITY_FETCH_REWARD_SUCC);
}

void RoleActivity::RACheckDayChongZhiFanLiReward()
{
	if (m_activity_info.ra_day_chongzhi_fanli_chongzhi_num > 0)
	{
		int day_chongzhi_fanli_reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetDayChongZhiFanLiRewardCfgCount();
		for (int i = 0; i < day_chongzhi_fanli_reward_count; ++i)
		{
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_DAY_CHONGZHI_FANLI_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag) * 8);

			if (0 != (m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag & (1 << i)))
			{
				continue;
			}

			const RandActivityDayChongZhiFanLiCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetDayChongZhiFanLiRewardCfg(i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_day_chongzhi_fanli_chongzhi_num < cfg_item->need_gold)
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
			}

			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_GOLD] = cfg_item->reward_gold;
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = cfg_item->reward_bind_gold;

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_day_chongzhi_fanli_reward_content, cfg_item->need_gold);
			if (length > 0)
			{
				m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag |= (1 << i);

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}
	}

	m_activity_info.ra_day_chongzhi_fanli_chongzhi_num = 0;
	m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag = 0;
	this->SendRADayChongZhiFanLiInfo();
}

void RoleActivity::SendRADayChongZhiFanLiInfo()
{
	Protocol::SCRADayChongZhiFanLiInfo czflai;
	czflai.chongzhi_gold = m_activity_info.ra_day_chongzhi_fanli_chongzhi_num;
	czflai.fetch_reward_flag = m_activity_info.ra_day_chongzhi_fanli_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&czflai, sizeof(czflai));
}

void RoleActivity::OnRADayChongZhiFanLiAddChongZhi(long long chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_FANLI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_FANLI);

	m_activity_info.ra_day_chongzhi_fanli_chongzhi_num += static_cast<int>(chongzhi);
	this->SendRADayChongZhiFanLiInfo();
}

// ------------------------------
// 单日消费
// ------------------------------
void RoleActivity::OnRADayConsumeGoldOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CONSUME_GOLD))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CONSUME_GOLD);

	switch (opera_type)
	{
	case Protocol::RA_DAY_CONSUME_GOLD_TYPE_QUERY_INFO:
	{
		this->SendRADayConsumeGoldInfo();
	}
	break;

	case Protocol::RA_DAY_CONSUME_GOLD_TYPE_FETCH_REWARD:
	{
		this->OnRADayConsumeGoldFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRADayConsumeGoldFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_DAY_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_day_consume_gold_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_DAY_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_day_consume_gold_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityDayConsumeGoldCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetDayConsumeGoldRewardCfg(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_day_consume_gold_consume_num < cfg_item->need_consume_gold)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	m_activity_info.ra_day_consume_gold_fetch_reward_flag |= (1 << reward_seq);

	// 结算
	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_DAY_CONSUME_GOLD_REWARD);

	this->SendRADayConsumeGoldInfo();

	m_role->NoticeNum(noticenum::NT_RAND_ACTIVITY_FETCH_REWARD_SUCC);
}


void RoleActivity::SendRADayConsumeGoldInfo()
{
	Protocol::SCRADayConsumeGoldInfo dcgi;
	dcgi.consume_gold = m_activity_info.ra_day_consume_gold_consume_num;
	dcgi.fetch_reward_flag = m_activity_info.ra_day_consume_gold_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&dcgi, sizeof(dcgi));
}

void RoleActivity::OnRADayConsumeGoldAddConsume(long long consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CONSUME_GOLD))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CONSUME_GOLD);

	m_activity_info.ra_day_consume_gold_consume_num += static_cast<int>(consume_gold);
	this->SendRADayConsumeGoldInfo();
}

void RoleActivity::RACheckDayConsumeGoldReward()
{
	if (m_activity_info.ra_day_consume_gold_consume_num > 0)
	{
		int day_consume_gold_reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetDayConsumeGoldRewardCfgCount();
		for (int i = 0; i < day_consume_gold_reward_count; ++i)
		{
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_DAY_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_day_consume_gold_fetch_reward_flag) * 8);

			if (0 != (m_activity_info.ra_day_consume_gold_fetch_reward_flag & (1 << i)))
			{
				continue;
			}

			const RandActivityDayConsumeGoldCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetDayConsumeGoldRewardCfg(i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_day_consume_gold_consume_num < cfg_item->need_consume_gold)
			{
				break;
			}

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_day_consume_gold_reward_content, cfg_item->need_consume_gold);
				if (length > 0)
				{
					m_activity_info.ra_day_consume_gold_fetch_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	m_activity_info.ra_day_consume_gold_consume_num = 0;
	m_activity_info.ra_day_consume_gold_fetch_reward_flag = 0;

	this->SendRADayConsumeGoldInfo();
}

// ------------------------------
// 奇珍异宝
// ------------------------------
void RoleActivity::OnRAChestshopOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHESTSHOP))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHESTSHOP);

	switch (opera_type)
	{
	case Protocol::RA_CHESTSHOP_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAChestshopInfo();
	}
	break;

	case Protocol::RA_CHESTSHOP_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAChestshopFetchReward(param);
	}
	break;
	}
}


void RoleActivity::SendRAChestshopInfo()
{
	Protocol::SCRAChestshopInfo csi;
	csi.chestshop_times = m_activity_info.ra_chestshop_xunbao_times;
	csi.fetch_reward_flag = m_activity_info.ra_chestshop_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&csi, sizeof(csi));
}

void RoleActivity::OnRAChestshopFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_CHESTSHOP_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_chestshop_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_CHESTSHOP_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_chestshop_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityChestShopCfg::ConfigItem *reward_cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetChestshopCfgBySeq(reward_seq);
	if (NULL == reward_cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_chestshop_xunbao_times < reward_cfg_item->need_chestshop_times)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_chestshop_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(reward_cfg_item->reward_item, PUT_REASON_RA_CHESTSHOP_REWARD);

	this->SendRAChestshopInfo();
}

void RoleActivity::RAChestshopAddXunbaoTimes(int times)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHESTSHOP))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHESTSHOP);

	m_activity_info.ra_chestshop_xunbao_times += times;
	this->SendRAChestshopInfo();
}

// ------------------------------
// 单日活跃奖励
// ------------------------------
void RoleActivity::OnRADayActiveDegreeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_ACTIVIE_DEGREE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_ACTIVIE_DEGREE);

	switch (opera_type)
	{
	case Protocol::RA_DAY_ACTIVE_DEGREE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRADayActiveDegreeInfo();
	}
	break;

	case Protocol::RA_DAY_ACTIVE_DEGREE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRADayActiveDegreeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRADayActiveDegreeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_DAY_ACTIVE_DEGREE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_day_active_degree_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_DAY_ACTIVE_DEGREE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_day_active_degree_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityDayActiveDegreeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetDayActiveRewardRewardCfg(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_day_active_degree_active_count < cfg_item->need_active)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	m_activity_info.ra_day_active_degree_fetch_reward_flag |= (1 << reward_seq);

	// 结算
	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_DAY_ACTIVE_DEGREE_REWARD);

	this->SendRADayActiveDegreeInfo();

	m_role->NoticeNum(noticenum::NT_RAND_ACTIVITY_FETCH_REWARD_SUCC);
}

void RoleActivity::SendRADayActiveDegreeInfo()
{
	Protocol::SCRADayActiveDegreeInfo dari;
	dari.active_degree = m_activity_info.ra_day_active_degree_active_count;
	dari.fetch_reward_flag = m_activity_info.ra_day_active_degree_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&dari, sizeof(dari));
}

void RoleActivity::OnRADayActiveDegreeActiveDegreeChange()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_ACTIVIE_DEGREE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_ACTIVIE_DEGREE);

	// 	int total_active_degree = m_role->GetActiveDegree()->GetTodayCompeleteCount();
	//
	// 	if (total_active_degree > m_activity_info.ra_day_active_degree_active_count)
	// 	{
	// 		m_activity_info.ra_day_active_degree_active_count = total_active_degree;
	//
	// 		this->SendRADayActiveDegreeInfo();
	// 	}
}

void RoleActivity::RACheckDayActiveDegreeGiveReward()
{
	if (m_activity_info.ra_day_active_degree_active_count > 0)
	{
		int day_active_reward_reward_count = LOGIC_CONFIG->GetRandActivityCfg().GetDayActiveDegreeCfgRewardCfgCount();
		for (int i = 0; i < day_active_reward_reward_count; ++i)
		{
			UNSTD_STATIC_CHECK(RAND_ACTIVITY_DAY_ACTIVE_DEGREE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_day_active_degree_fetch_reward_flag) * 8);

			if (0 != (m_activity_info.ra_day_active_degree_fetch_reward_flag & (1 << i)))
			{
				continue;
			}

			const RandActivityDayActiveDegreeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetDayActiveRewardRewardCfg(i);
			if (NULL == cfg_item)
			{
				break;
			}

			if (m_activity_info.ra_day_active_degree_active_count < cfg_item->need_active)
			{
				break;
			}

			const ItemBase *reward_item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
			if (NULL != reward_item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();

				contentparam.item_list[0].item_id = cfg_item->reward_item.item_id;
				contentparam.item_list[0].num = cfg_item->reward_item.num;
				contentparam.item_list[0].is_bind = (cfg_item->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_day_active_degree_reward_content, cfg_item->need_active);
				if (length > 0)
				{
					m_activity_info.ra_day_active_degree_fetch_reward_flag |= (1 << i);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
	}

	m_activity_info.ra_day_active_degree_active_count = 0;
	m_activity_info.ra_day_active_degree_fetch_reward_flag = 0;

	this->SendRADayActiveDegreeInfo();
}

void RoleActivity::SetRADayActivityDegree(int degree)
{
	m_activity_info.ra_day_active_degree_active_count = degree;

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_ACTIVIE_DEGREE))
	{
		return;
	}

	this->SendRADayActiveDegreeInfo();
}

// ------------------------------
// 宝石升级
// ------------------------------
void RoleActivity::OnRAStoneUplevelOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_STONE_UPLEVEL))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_STONE_UPLEVEL);

	switch (opera_type)
	{
	case Protocol::RA_STONE_UPLEVEL_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAStoneUplevelInfo();
	}
	break;

	case Protocol::RA_STONE_UPLEVEL_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAStoneUplevelFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAStoneUplevelInfo()
{
	Protocol::SCRAStoneUplevelInfo rasuli;
	rasuli.total_level = m_role->GetStoneManager()->GetTotalStoneLevel();
	rasuli.can_fetch_reward_flag = m_activity_info.ra_stone_uplevel_can_reward_flag;
	rasuli.fetch_reward_flag = m_activity_info.ra_stone_uplevel_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&rasuli, sizeof(rasuli));
}

void RoleActivity::OnRAStoneUplevelFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_stone_uplevel_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_stone_uplevel_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_stone_uplevel_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityStoneUplevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetStoneUplevelCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetStoneManager()->GetTotalStoneLevel() < cfg_item->need_total_stone_level)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_stone_uplevel_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_STONE_UPLEVEL_REWARD);

	this->SendRAStoneUplevelInfo();
}

void RoleActivity::CheckRAStoneUplevelReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_STONE_UPLEVEL))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_STONE_UPLEVEL);

	for (int i = 0; i < RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_stone_uplevel_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityStoneUplevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetStoneUplevelCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetStoneManager()->GetTotalStoneLevel() < cfg_item->need_total_stone_level)
		{
			break;
		}

		m_activity_info.ra_stone_uplevel_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	this->SendRAStoneUplevelInfo();
}

// ------------------------------
// 坐骑进阶
// ------------------------------
void RoleActivity::OnRAMountUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MOUNT_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MOUNT_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_MOUNT_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMountUpgradeInfo();
	}
	break;

	case Protocol::RA_MOUNT_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAMountUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAMountUpgradeInfo()
{
	Protocol::SCRAMountUpgradeInfo mugi;

	mugi.mount_grade = m_role->GetMountManager()->GetMountParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_mount_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_mount_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_mount_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRAMountUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mount_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mount_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_mount_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_mount_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_mount_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityMountUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMountUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetMountManager()->GetMountParam()->grade < cfg_item->need_mount_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_mount_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_MOUNT_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_mount_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_mount_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_MOUNT_UPGRADE_REWARD);
		}
	}

	this->SendRAMountUpgradeInfo();
}

void RoleActivity::CheckRAMountUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MOUNT_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MOUNT_UPGRADE);

	MountManager *mount_mng = m_role->GetMountManager();
	if (NULL == mount_mng)
	{
		return;
	}

	MountParam *mount_param = mount_mng->GetMountParam();
	if (NULL == mount_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_mount_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_mount_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityMountUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMountUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (mount_param->grade < cfg_item->need_mount_grade)
		{
			break;
		}

		m_activity_info.ra_mount_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记 ug11活动期间只能领取一次
	//if (old_can_fetch_reward_flag != m_activity_info.ra_mount_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_mount_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAMountUpgradeInfo();
}

// ------------------------------
// 根骨全身等级
// ------------------------------
void RoleActivity::OnRAMentalityTotalLevelOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MENTALITY_TOTAL_LEVEL))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MENTALITY_TOTAL_LEVEL);

	switch (opera_type)
	{
	case Protocol::RA_MENTALITY_TOTAL_LEVEL_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMentalityTotalLevelInfo();
	}
	break;

	case Protocol::RA_MENTALITY_TOTAL_LEVEL_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAMentalityTotalLevelFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAMentalityTotalLevelInfo()
{
	Protocol::SCRAMentalityUplevelInfo muli;
	muli.total_mentality_level = m_role->GetMentality()->GetTotalGenguMaxLevel();
	muli.can_fetch_reward_flag = m_activity_info.ra_mentality_total_level_can_reward_flag;
	muli.fetch_reward_flag = m_activity_info.ra_mentality_total_level_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&muli, sizeof(muli));
}

void RoleActivity::OnRAMentalityTotalLevelFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mentality_total_level_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mentality_total_level_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_mentality_total_level_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_MENTALITY_HAS_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityMentalityTotalLevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMentalityTotalLevelCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetMentality()->GetTotalGenguMaxLevel() < cfg_item->need_mentality_total_level)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_mentality_total_level_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_MENTALITY_TOTAL_LEVEL_REWARD);

	this->SendRAMentalityTotalLevelInfo();
}

void RoleActivity::CheckRAMentalityTotalLevelReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MENTALITY_TOTAL_LEVEL))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MENTALITY_TOTAL_LEVEL);

	for (int i = 0; i < RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_mentality_total_level_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityMentalityTotalLevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMentalityTotalLevelCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetMentality()->GetTotalGenguMaxLevel() < cfg_item->need_mentality_total_level)
		{
			break;
		}

		m_activity_info.ra_mentality_total_level_can_reward_flag |= (1 << cfg_item->seq);
	}

	this->SendRAMentalityTotalLevelInfo();
}

// ------------------------------
// 羽翼进化
// ------------------------------
void RoleActivity::OnRAWingUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_WING_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_WING_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_WING_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAWingUpgradeInfo();
	}
	break;

	case Protocol::RA_WING_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAWingUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAWingUpgradeInfo()
{
	Protocol::SCRAWingUpgradeInfo wugi;

	wugi.jinghua = m_role->GetWing()->GetWingParam()->grade;
	wugi.can_fetch_reward_flag = m_activity_info.ra_wing_upgrade_can_reward_flag;
	wugi.fetch_reward_flag = m_activity_info.ra_wing_upgrade_fetch_reward_flag;
	wugi.rare_reward_fetch_flag = m_activity_info.ra_wing_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&wugi, sizeof(wugi));
}

void RoleActivity::OnRAWingUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_wing_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_wing_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_wing_upgrade_can_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_wing_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_wing_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityWingUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetWingUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetWing()->GetWingParam()->grade < cfg_item->need_wing_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_wing_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_WING_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_wing_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_wing_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_WING_UPGRADE_REWARD);
		}
	}

	this->SendRAWingUpgradeInfo();
}

void RoleActivity::CheckRAWingUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_WING_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_WING_UPGRADE);

	//const long long old_can_fetch_flag = m_activity_info.ra_wing_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_wing_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityWingUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetWingUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetWing()->GetWingParam()->grade < cfg_item->need_wing_grade)
		{
			break;
		}

		m_activity_info.ra_wing_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_wing_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_wing_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAWingUpgradeInfo();
}

// ------------------------------
// Boss击杀
// ------------------------------
void RoleActivity::OnRAKillBossOperaReq(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_KILL_BOSS))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_KILL_BOSS);

	switch (opera_type)
	{
	case Protocol::RA_KILL_BOSS_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAKillBossInfo();
	}
	break;

	case Protocol::RA_KILL_BOSS_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAKillBossFetchReward();
	}
	break;
	}
}

void RoleActivity::OnRAKillBossFetchReward()
{
	if (m_activity_info.ra_kill_boss_kill_count <= 0)
	{
		return;
	}

	const RandActivityKillBossCfg &kill_boss_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKillBossRewardCfg();

	if (m_activity_info.ra_kill_boss_kill_count < kill_boss_cfg.need_kill_boss_count)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 结算
	if (kill_boss_cfg.need_kill_boss_count <= 0) return;

	int can_fetch_num = m_activity_info.ra_kill_boss_kill_count / kill_boss_cfg.need_kill_boss_count;
	if (can_fetch_num <= 0)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(kill_boss_cfg.reward_item.item_id);
	if (NULL == item_base)
	{
		return;
	}

	ItemConfigData reward_item = kill_boss_cfg.reward_item;

	if (can_fetch_num >= item_base->GetPileLimit())
	{
		can_fetch_num = item_base->GetPileLimit();
	}

	reward_item.num = can_fetch_num;

	m_activity_info.ra_kill_boss_kill_count -= (kill_boss_cfg.need_kill_boss_count * can_fetch_num);

	m_role->GetKnapsack()->Put(reward_item, PUT_REASON_RA_KILL_BOSS_REWARD);

	this->SendRAKillBossInfo();

	m_role->NoticeNum(noticenum::NT_RAND_ACTIVITY_FETCH_REWARD_SUCC);
}

void RoleActivity::SendRAKillBossInfo()
{
	Protocol::SCRAKillBossInfo kbi;
	kbi.kill_count = m_activity_info.ra_kill_boss_kill_count;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&kbi, sizeof(kbi));
}

void RoleActivity::OnRAKillBossCountChange()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_KILL_BOSS))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_KILL_BOSS);

	m_activity_info.ra_kill_boss_kill_count += 1;

	this->SendRAKillBossInfo();
}

// ------------------------------
// 全民祈福
// ------------------------------
void RoleActivity::OnRAQuanminQifuOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_QUANMIN_QIFU))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_QUANMIN_QIFU);

	switch (opera_type)
	{
	case Protocol::RA_QUANMIN_QIFU_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAQuanminQifuInfo();
	}
	break;

	case Protocol::RA_QUANMIN_QIFU_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAQuanminQifuFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAQuanminQifuInfo()
{
	Protocol::SCRAQuanminQifuInfo vqi;
	vqi.qifu_fetch_flag = m_activity_info.ra_quanmin_qifu_fetch_reward_flag;
	vqi.qifu_times = m_activity_info.ra_quanmin_qifu_qifu_times;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&vqi, sizeof(vqi));
}

void RoleActivity::OnRAQuanminQifuFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_VIP_QIFU_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_quanmin_qifu_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_VIP_QIFU_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_quanmin_qifu_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityQuanminQifuCfg::ConfigItem *reward_cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetQuanminQifuCfgBySeq(reward_seq);
	if (NULL == reward_cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_quanmin_qifu_qifu_times < reward_cfg_item->need_qifu_times)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_quanmin_qifu_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(reward_cfg_item->reward_item, PUT_REASON_RA_QUANMIN_QIFU_REWARD);

	this->SendRAQuanminQifuInfo();
}

void RoleActivity::RAQuanminQifuAddQifuTimes(int qifu_times)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_QUANMIN_QIFU))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_QUANMIN_QIFU);

	m_activity_info.ra_quanmin_qifu_qifu_times += qifu_times;
	this->SendRAQuanminQifuInfo();
}

// ------------------------------
// 手有余香
// ------------------------------
void RoleActivity::OnRAShouYouYuXiangOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHOUYOU_YUXIANG))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHOUYOU_YUXIANG);

	switch (opera_type)
	{
	case Protocol::RA_SHOUYOU_YUXIANG_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAShouYouYuXiangInfo();
	}
	break;

	case Protocol::RA_SHOUYOU_YUXIANG_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAShouYouYuXiangFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRAShouYouYuXiangFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_SHOUYOU_YUXIANG_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_shouyou_yuxiang_fetch_reward_flag) * 8);

	if (0 == m_activity_info.ra_shouyou_yuxiang_give_flowers_flag)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_GIVE_FLOWER);
		return;
	}

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_SHOUYOU_YUXIANG_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_shouyou_yuxiang_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityShouYouYuXiangCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShouYouYuXiangRewardCfg(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	RandActivityShouYouYuXiang *shouyou_yuxiang = RandActivityManager::Instance().GetRandActivityShouYouYuXiang();
	if (NULL == shouyou_yuxiang)
	{
		return;
	}

	if (shouyou_yuxiang->GetTotalFlowerNum() < cfg_item->need_flower)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	m_activity_info.ra_shouyou_yuxiang_fetch_reward_flag |= (1 << reward_seq);

	// 结算
	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_SHOUYOU_YUXIANG_REWARD);

	this->SendRAShouYouYuXiangInfo();

	m_role->NoticeNum(noticenum::NT_RAND_ACTIVITY_FETCH_REWARD_SUCC);
}

void RoleActivity::SendRAShouYouYuXiangInfo()
{
	RandActivityShouYouYuXiang *shouyou_yuxiang = RandActivityManager::Instance().GetRandActivityShouYouYuXiang();
	if (NULL == shouyou_yuxiang)
	{
		return;
	}

	Protocol::SCRAShouYouYuXiangInfo syyxi;
	syyxi.shouyou_yuxiang_fetch_flag = m_activity_info.ra_shouyou_yuxiang_fetch_reward_flag;
	syyxi.shouyou_yuxiang_give_flower_flag = m_activity_info.ra_shouyou_yuxiang_give_flowers_flag;
	syyxi.shouyou_yuxiang_flower_num = shouyou_yuxiang->GetTotalFlowerNum();
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&syyxi, sizeof(syyxi));
}

void RoleActivity::OnRAShouYouYuXiangGiveFlower(int flower_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHOUYOU_YUXIANG))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHOUYOU_YUXIANG);

	RandActivityShouYouYuXiang *shouyou_yuxiang = RandActivityManager::Instance().GetRandActivityShouYouYuXiang();
	if (NULL != shouyou_yuxiang)
	{
		shouyou_yuxiang->AddFlowerNum(flower_num);
	}

	m_activity_info.ra_shouyou_yuxiang_give_flowers_flag = 1;

	this->SendRAShouYouYuXiangInfo();
}

void RoleActivity::OnRAShouYouYuXiangOnDayChange()
{
	m_activity_info.ra_shouyou_yuxiang_fetch_reward_flag = 0;
	m_activity_info.ra_shouyou_yuxiang_give_flowers_flag = 0;
	this->SendRAShouYouYuXiangInfo();
}

// ------------------------------
// 比拼各种战力
// ------------------------------
void RoleActivity::OnRABipinSendForenotice()
{
	if (m_role->GetLevel() < 130)
	{
		return;
	}

	if (0 != m_activity_info.ra_today_has_send_bipin_mail)
	{
		return;
	}

	m_activity_info.ra_today_has_send_bipin_mail = 1;

	// 用户切换天的时候，根据开服第几天，通知用户
	int open_day_index = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time());
	if (open_day_index >= 0 && open_day_index < 7)
	{
		int ra_type = RandActivityManager::Instance().GetSevenDayBipinCurOpenType();
		if (-1 == ra_type) return;

		const RandActivityOpenServerRewardItemConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityOpenServerRewardConfig(ra_type, 1);
		if (NULL == cfg || 0 == cfg->reward_item_list[0].item_id)
		{
			return;
		}

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg->reward_item_list[0].item_id);
		if (NULL != item_base && ItemBase::I_TYPE_GIFT == item_base->GetItemType())
		{
			// 确定是固定礼包
			GiftItem * gift_item = (GiftItem *)item_base;
			if (GiftItem::GIFT_TYPE_DEF != gift_item->GetSubType()) return;

			DefGift * def_gift = (DefGift *)item_base;

			// 取礼包的倒数第二个物品id
			//int item_count = 0;
			//for (int i = 0; i < GiftItem::GIFT_ITEM_MAX_NUM; i++)
			//{
			//	ItemConfigData * gift_item_data = def_gift->GetGiftItemItem(i);
			//	if (NULL != gift_item_data && 0 != gift_item_data->item_id)
			//	{
			//		item_count++;
			//	}
			//}

			//改成取第一个物品
			ItemConfigData * gift_item_data = def_gift->GetGiftItemItem(0);
			if (NULL == gift_item_data || 0 == gift_item_data->item_id) return;

			static MailContentParam contentparam; contentparam.Reset();

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_bipin_day_change_mail_content, ra_type, gift_item_data->item_id);
			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}
	}
}

void RoleActivity::OnRABipinCapTotalOperaReq(int opera_type, int param)
{
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapTotalFetchReward(param);
	}
	break;
	}
}


void RoleActivity::OnRABipinCapEquipOperaReq(int opera_type, int param)
{

	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapEquipFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapXianNvOperaReq(int opera_type, int param)
{

	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapXianNvFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapJingMaiOperaReq(int opera_type, int param)
{

	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapJingmaiFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapMountOperaReq(int opera_type, int param)
{
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapMountFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapWingOperaReq(int opera_type, int param)
{

	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapWingFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapShenzhuangOperaReq(int opera_type, int param)
{
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapShenzhuangFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapJinglingOperaReq(int opera_type, int param)
{
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapJinglingFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRABipinCapWashlOperaReq(int opera_type, int param)
{
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRABipinCapabilityInfo(activity_type);
	}
	break;

	case Protocol::RA_BIPIN_CAPABILITY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRABipinCapWashlFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRABipinCapabilityInfo(int activity_type)
{
	static Protocol::SCRABipinCapabilityInfo bpci;
	bpci.bipin_activity_type = activity_type;

	bool can_send = false;
	int rank_type = -1;

	switch (activity_type)
	{
	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL:
	{
		can_send = true;
		bpci.capability = m_activity_info.ra_bipin_cap_total_history_max_value;
		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_total_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_CAPABILITY_ALL;
	}
	break;

	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP:
	{
		can_send = true;
		bpci.capability = m_activity_info.ra_bipin_cap_equip_history_max_value;
		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_equip_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_EQUIP;
	}
	break;

	//case RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV:
	//	{
	//		can_send = true;
	//		bpci.capability = m_activity_info.ra_bipin_cap_xiannv_history_max_value;
	//		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_xiannv_fetch_reward_flag;
	//		RankManager::Instance().GetPersonRank()->GetBipinTopUserInfo(activity_type, HISTORY_CAPABILITY_TYPE_XIANNV, bpci.all_camp_top_user_info_list);
	//	}
	//	break;

	//case RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI:
	//	{
	//		can_send = true;
	//		bpci.capability = m_activity_info.ra_bipin_cap_jingmai_history_max_value;
	//		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_jingmai_fetch_reward_flag;
	//		RankManager::Instance().GetPersonRank()->GetBipinTopUserInfo(activity_type, HISTORY_CAPABILITY_TYPE_MENTALITY, bpci.all_camp_top_user_info_list);
	//	}
	//	break;

	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT:
	{
		can_send = true;
		bpci.capability = m_activity_info.ra_bipin_cap_mount_history_max_value;
		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_mount_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_MOUNT;
	}
	break;

	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING:
	{
		can_send = true;
		bpci.capability = m_activity_info.ra_bipin_cap_wing_history_max_value;
		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_wing_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_WING;
	}
	break;

	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG:
	{
		can_send = true;
		const int rank_val1 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHUANG);
		const int rank_val2 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHOU_WEAPON);
		bpci.capability = rank_val1 + rank_val2;

		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_CAPABILITY_SHENZHUANG;
	}
	break;

	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING:
	{
		can_send = true;
		bpci.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING);
		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_CAPABILITY_JINGLING;
	}
	break;

	case RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH:
	{
		can_send = true;
		const int rank_val1 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_MENTALITY);
		const int rank_val2 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_GEM);
		const int rank_val3 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_WASH);
		bpci.capability = rank_val1 + rank_val2 + rank_val3;
		bpci.fetch_reward_flag = m_activity_info.ra_bipin_cap_wash_fetch_reward_flag;
		rank_type = PERSON_RANK_TYPE_CAPABILITY_WASH;
	}
	break;
	}

	if (rank_type < 0)
	{
		return;
	}

	memset(bpci.top_user_info_list, 0, sizeof(bpci.top_user_info_list));
	this->GetBipinTopUserInfo(rank_type, Protocol::TOP_COUNT, bpci.top_user_info_list);

	if (can_send)
	{
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&bpci, sizeof(bpci));
	}
}

void RoleActivity::OnRABipinCapTotalFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT) return;

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_total_fetch_reward_flag) * 8);

	if (0 != (m_activity_info.ra_bipin_cap_total_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_bipin_cap_total_history_max_value < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	m_activity_info.ra_bipin_cap_total_fetch_reward_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapTotal");
	}

	this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapTotalFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_bipin_cap_total_fetch_reward_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapEquipFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT) return;

	int &cap_flag = m_activity_info.ra_bipin_cap_equip_fetch_reward_flag;
	int &cap_value = m_activity_info.ra_bipin_cap_equip_history_max_value;
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP;

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(cap_flag) * 8);

	if (0 != (cap_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(activity_type, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (cap_value < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	cap_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapTotal");
	}

	this->SendRABipinCapabilityInfo(activity_type);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapEquipFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, cap_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapXianNvFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT) return;

	int &cap_flag = m_activity_info.ra_bipin_cap_xiannv_fetch_reward_flag;
	int &cap_value = m_activity_info.ra_bipin_cap_xiannv_history_max_value;
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV;

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(cap_flag) * 8);

	if (0 != (cap_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(activity_type, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (cap_value < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	cap_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapTotal");
	}

	this->SendRABipinCapabilityInfo(activity_type);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapXianNvFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, cap_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapJingmaiFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT) return;

	int &cap_flag = m_activity_info.ra_bipin_cap_jingmai_fetch_reward_flag;
	int &cap_value = m_activity_info.ra_bipin_cap_jingmai_history_max_value;
	int activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI;

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(cap_flag) * 8);

	if (0 != (cap_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(activity_type, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (cap_value < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	cap_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapTotal");
	}

	this->SendRABipinCapabilityInfo(activity_type);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapJingmaiFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, cap_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapWingFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT) return;

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_wing_fetch_reward_flag) * 8);

	if (0 != (m_activity_info.ra_bipin_cap_wing_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_bipin_cap_wing_history_max_value < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	m_activity_info.ra_bipin_cap_wing_fetch_reward_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapWing");
	}

	this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapWingFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_bipin_cap_wing_fetch_reward_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapMountFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT) return;

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_mount_fetch_reward_flag) * 8);

	if (0 != (m_activity_info.ra_bipin_cap_mount_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_bipin_cap_mount_history_max_value < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	m_activity_info.ra_bipin_cap_mount_fetch_reward_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapMount");
	}

	this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapMountFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_bipin_cap_mount_fetch_reward_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapShenzhuangFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag) * 8);

	if (0 != (m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	int sz_capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHUANG);
	int szlq_capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_SHENZHOU_WEAPON);
	const int tottal_capability = sz_capability + szlq_capability;

	if (tottal_capability < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapShenzhuang");
	}

	this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapShenzhuangFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapJinglingFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag) * 8);

	if (0 != (m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING) < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapJingling");
	}

	this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapJinglingFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::OnRABipinCapWashlFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_bipin_cap_wash_fetch_reward_flag) * 8);

	if (0 != (m_activity_info.ra_bipin_cap_wash_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityAllBipinCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetAllBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH, seq);
	if (NULL == cfg_item)
	{
		return;
	}

	const int rank_val1 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_MENTALITY);
	const int rank_val2 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_GEM);
	const int rank_val3 = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_WASH);

	if ((rank_val1 + rank_val2 + rank_val3) < cfg_item->need_capability)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->reward_item.item_id);
	if (NULL != item_base)
	{
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
	}

	m_activity_info.ra_bipin_cap_wash_fetch_reward_flag |= (1 << seq);

	if (NULL != item_base)
	{
		m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_BIPIN_CAPABILITY);
	}

	if (cfg_item->reward_gold_bind > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->reward_gold_bind, "RABipinCapWash");
	}

	this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRABipinCapWashlFetchReward::user[%d, %s], seq[%d], reward_flag[%d], gold_bind[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_bipin_cap_mount_fetch_reward_flag,
		cfg_item->reward_gold_bind, ItemConfigDataLog(&cfg_item->reward_item, NULL));
}

void RoleActivity::GetBipinTopUserInfo(int rank_type, const int max_user, Protocol::TopUserInfo topuser_list[Protocol::TOP_COUNT])
{
	if (rank_type < PERSON_RANK_TYPE_CAPABILITY_ALL || rank_type >= PERSON_RANK_TYPE_MAX || max_user > PERSON_RANK_MAX_SIZE)
	{
		return;
	}

	int activity_type = -1;
	switch (rank_type)
	{
	case PERSON_RANK_TYPE_CAPABILITY_ALL:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL;
	}
	break;

	case PERSON_RANK_TYPE_EQUIP:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP;
	}
	break;

	case PERSON_RANK_TYPE_MOUNT:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT;
	}
	break;

	case PERSON_RANK_TYPE_WING:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING;
	}
	break;

	case PERSON_RANK_TYPE_CAPABILITY_SHENZHUANG:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG;
	}
	break;

	case PERSON_RANK_TYPE_CAPABILITY_JINGLING:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING;
	}
	break;

	case PERSON_RANK_TYPE_CAPABILITY_WASH:
	{
		activity_type = RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH;
	}
	break;
	}

	if (activity_type < 0)
	{
		return;
	}

	UserID user_id_list[PERSON_RANK_MAX_SIZE];
	int rank_count = RankManager::Instance().GetPersonRank()->GetRankTopUser(rank_type, max_user, user_id_list);

	const RandActivityRankBipinCfg *bipin_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(activity_type);
	if (NULL == bipin_cfg)
	{
		return;
	}

	if (!RandActivityManager::Instance().IsSyncRankData(activity_type))
	{
		PersonRankItem rank_item[Protocol::TOP_COUNT];
		RandActivityManager::Instance().GetRandActivityBipinRank3(activity_type, rank_item);

		for (int i = 0; i < rank_count && i < Protocol::TOP_COUNT && i < max_user; ++i)
		{
			if (rank_item[i].rank_value < bipin_cfg->need_capability)
			{
				continue;
			}

			topuser_list[i].uid = UidToInt(rank_item[i].user_id);
			topuser_list[i].prof = rank_item[i].prof;
			UNSTD_STATIC_CHECK(sizeof(topuser_list[i].name) == sizeof(rank_item[i].user_name));
			memcpy(topuser_list[i].name, rank_item[i].user_name, sizeof(topuser_list[i].name));
			topuser_list[i].capability = rank_item[i].rank_value;
			topuser_list[i].avatar_timestamp = rank_item[i].flexible_ll;
		}
	}

	else
	{
		for (int i = 0; i < rank_count && i < Protocol::TOP_COUNT && i < max_user; ++i)
		{
			const PersonRankItem *rank_item = RankManager::Instance().GetPersonRank()->GetPersonRankItem(rank_type, user_id_list[i]);
			if (NULL == rank_item)
			{
				continue;
			}

			if (rank_item->rank_value < bipin_cfg->need_capability)
			{
				continue;
			}

			UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(rank_item->user_id);
			if (NULL == user_node)
			{
				continue;
			}

			topuser_list[i].uid = UidToInt(rank_item->user_id);
			topuser_list[i].prof = rank_item->prof;
			UNSTD_STATIC_CHECK(sizeof(topuser_list[i].name) == sizeof(rank_item->user_name));
			memcpy(topuser_list[i].name, rank_item->user_name, sizeof(topuser_list[i].name));
			topuser_list[i].capability = rank_item->rank_value;
			topuser_list[i].avatar_timestamp = user_node->avatar_timestamp;
		}
	}
}

void RoleActivity::GmResetBipinData()
{
	m_activity_info.ra_bipin_cap_total_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_total_fetch_reward_flag = 0;
	m_activity_info.ra_bipin_cap_equip_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_equip_fetch_reward_flag = 0;
	m_activity_info.ra_bipin_cap_mount_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_mount_fetch_reward_flag = 0;
	m_activity_info.ra_bipin_cap_wing_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_wing_fetch_reward_flag = 0;
	m_activity_info.ra_bipin_cap_shenzhuang_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_shenzhuang_fetch_reward_flag = 0;
	m_activity_info.ra_bipin_cap_jingling_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_jingling_fetch_reward_flag = 0;
	m_activity_info.ra_bipin_cap_wing_begin_timestamp = 0;
	m_activity_info.ra_bipin_cap_wash_fetch_reward_flag = 0;
}

void RoleActivity::OnRACappabilityChange(int cap_type)
{
	{
		// 随机活动比拼总战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_TAOTAL);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_total_history_max_value)
				{
					m_activity_info.ra_bipin_cap_total_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_TOTAL);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_EQUIPMENT == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼装备战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_EQUIPMENT);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_equip_history_max_value)
				{
					m_activity_info.ra_bipin_cap_equip_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_EQUIP);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_XIANNV == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼仙女战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_XIANNV);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_xiannv_history_max_value)
				{
					m_activity_info.ra_bipin_cap_xiannv_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_XIANNV);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_MENTALITY == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼经脉战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_MENTALITY);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_jingmai_history_max_value)
				{
					m_activity_info.ra_bipin_cap_jingmai_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGMAI);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_WING == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼羽翼战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_WING);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_wing_history_max_value)
				{
					m_activity_info.ra_bipin_cap_wing_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WING);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_MOUNT == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比坐骑装战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_MOUNT);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_mount_history_max_value)
				{
					m_activity_info.ra_bipin_cap_mount_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_MOUNT);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_SHENZHUANG == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼神装战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_SHENZHUANG);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_shenzhuang_history_max_value)
				{
					m_activity_info.ra_bipin_cap_shenzhuang_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_SHENGZHUANG);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_JINGLING == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼精灵战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_JINGLING);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_jingling_history_max_value)
				{
					m_activity_info.ra_bipin_cap_jingling_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_JINGLING);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}

	if (HISTORY_CAPABILITY_TYPE_WASH == Capability::GetHistoryType(cap_type))
	{
		// 随机活动比拼精炼战力
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH);

			const HistoryCapItem *history_cap_item = m_role->GetHistoryMaxCapability(HISTORY_CAPABILITY_TYPE_WASH);
			if (NULL != history_cap_item)
			{
				if (history_cap_item->max_cap > m_activity_info.ra_bipin_cap_wash_history_max_value)
				{
					m_activity_info.ra_bipin_cap_wash_history_max_value = history_cap_item->max_cap;
					this->SendRABipinCapabilityInfo(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH);

					const RandActivityRankBipinCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetRankBipinCfg(RAND_ACTIVITY_TYPE_BP_CAPABILITY_WASH);
					if (NULL != cfg_item && history_cap_item->max_cap >= cfg_item->need_capability)
					{
						m_role->GetRankShadow()->ForceSyncData();

						PersonRank *person_rank = RankManager::Instance().GetPersonRank();
						if (NULL != person_rank)
						{
							person_rank->ForceSnapshot();
						}
					}
				}
			}
		}
	}
}

// ------------------------------
// 充值回馈
// ------------------------------
void RoleActivity::OnRAChargeRepaymentOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHARGE_REPAYMENT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHARGE_REPAYMENT);

	switch (opera_type)
	{
	case Protocol::RA_CHARGE_REPAYMENT_OPERA_TYPE_QUERY_INFO:
	{
		this->SendChargeRepaymentInfo();
	}
	break;

	case Protocol::RA_CHARGE_REPAYMENT_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAChargeRepaymentFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRAChargeRepaymentFetchReward(int seq)
{
	const RandActivityChargeRepaymentCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetChargeRepaymentCfgWithSeq(seq);
	if (NULL == cfg_item)
	{
		m_role->NoticeNum(errornum::EN_CHARGE_REPAYMENT_NO_CFG);
		return;
	}

	if (0 == (m_activity_info.ra_charge_repayment_reward_active_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_CHARGE_REPAYMENT_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_charge_repayment_reward_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_CHARGE_REPAYMENT_HAS_FETCHED);
		return;
	}

	{
		// 扣除次数
		m_activity_info.ra_charge_repayment_reward_fetch_flag |= (1 << seq);

		// 发放奖励
		m_role->GetKnapsack()->GetMoney()->AddGoldBind(cfg_item->bind_gold_repayment, "ChargeRepaymentFetchReward");

		this->SendChargeRepaymentInfo();
	}
}

void RoleActivity::OnRAChargeRewardActive(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHARGE_REPAYMENT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHARGE_REPAYMENT);

	m_activity_info.ra_charge_repayment_history_charge += static_cast<int>(gold_num);

	const RandActivityChargeRepaymentCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetChargeRepaymentCfgWithCharge(m_activity_info.ra_charge_repayment_history_charge);
	if (NULL == cfg_item)
	{
		this->SendChargeRepaymentInfo(); // 累积充值数改变了，要通知客户端
		return;
	}

	for (int seq = cfg_item->seq; seq >= 0; --seq)
	{
		if (0 == (m_activity_info.ra_charge_repayment_reward_active_flag & (1 << seq)))
		{
			m_activity_info.ra_charge_repayment_reward_active_flag |= (1 << seq);
		}
	}

	this->SendChargeRepaymentInfo();
}

void RoleActivity::SendChargeRepaymentInfo()
{
	static Protocol::SCChargeRewardInfo cri;
	cri.reward_active_flag = m_activity_info.ra_charge_repayment_reward_active_flag;
	cri.reward_fetch_flag = m_activity_info.ra_charge_repayment_reward_fetch_flag;
	cri.history_charge_during_act = m_activity_info.ra_charge_repayment_history_charge;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cri, sizeof(cri));
}

// ------------------------------
// 聚宝盆
// ------------------------------
void RoleActivity::OnRACornucopiaOperaReq(int opera_type)
{
	int activity_type = RAND_ACTIVITY_TYPE_CORNUCOPIA;

	if (!ActivityShadow::Instance().IsRandActivityOpen(activity_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(activity_type);

	switch (opera_type)
	{
	case Protocol::RA_CORNUCOPIA_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRACornucopiaInfo();
	}
	break;

	case Protocol::RA_CORNUCOPIA_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAFetchCornucopiaReward();
	}
	break;

	case Protocol::RA_CORNUCOPIA_OPERA_TYPE_FETCH_REWARD_INFO:
	{
		this->OnRAFetchCornucopiaRewardInfo();
	}
	break;
	}
}

void RoleActivity::SendRACornucopiaInfo()
{
	RandActivityCornucopia *ra_cornucopia = RandActivityManager::Instance().GetRandActivityCornucopia(RAND_ACTIVITY_TYPE_CORNUCOPIA);
	if (NULL != ra_cornucopia)
	{
		static Protocol::SCRACornucopiaFetchInfo cwmfmi;
		cwmfmi.history_chongzhi = m_activity_info.ra_cornucopia_history_charge;
		cwmfmi.reward_lun = m_activity_info.ra_cornucopia_current_lun;
		cwmfmi.record_count = ra_cornucopia->GetRewardRecordList(cwmfmi.record_list);

		int send_len = sizeof(cwmfmi) - sizeof(cwmfmi.record_list[0]) * (RAND_ACTIVITY_CORNUCOPIA_RECORD_MAX_COUNT - cwmfmi.record_count);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cwmfmi, send_len);
	}
}

void RoleActivity::OnRAFetchCornucopiaReward()
{
	const RandActivityCornucopiaCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetCornucopiaCfg(m_activity_info.ra_cornucopia_current_lun);
	if (NULL == cfg_item)
	{
		m_role->NoticeNum(errornum::EN_ALL_REWARD_HAS_FETCHED);
		return;
	}

	if (m_activity_info.current_lun_reward_gold > 0)
	{
		return;
	}

	if (cfg_item->need_total_charge > m_activity_info.ra_cornucopia_history_charge) // 当前充值额度未达到下级奖励要求
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_WANT_MONEY_HAS_NOT_ENOUGH_CHARGE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(cfg_item->need_put_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (0 == m_activity_info.current_lun_reward_gold && cfg_item->max_reward_gold - cfg_item->min_reward_gold + 1 > 0)
	{
		m_activity_info.current_lun_reward_gold = cfg_item->min_reward_gold + rand() % (cfg_item->max_reward_gold - cfg_item->min_reward_gold + 1);
	}

	if (m_activity_info.current_lun_reward_gold <= 0)
	{
		return;
	}

	m_role->GetKnapsack()->GetMoney()->UseGold(cfg_item->need_put_gold, "RACornucopiaFetchReward", false);

	Protocol::SCRACornucopiaFetchReward msg;
	msg.get_reward_gold = m_activity_info.current_lun_reward_gold;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&msg, sizeof(msg));
}

void RoleActivity::OnRAFetchCornucopiaRewardInfo()
{
	const RandActivityCornucopiaCfg *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetCornucopiaCfg(m_activity_info.ra_cornucopia_current_lun);
	if (NULL == cfg_item)
	{
		m_role->NoticeNum(errornum::EN_ALL_REWARD_HAS_FETCHED);
		return;
	}

	if (cfg_item->need_total_charge > m_activity_info.ra_cornucopia_history_charge) // 当前充值额度未达到下级奖励要求
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_WANT_MONEY_HAS_NOT_ENOUGH_CHARGE);
		return;
	}

	if (0 == m_activity_info.current_lun_reward_gold)
	{
		return;
	}

	RandActivityCornucopia *ra_cornucopia = RandActivityManager::Instance().GetRandActivityCornucopia(RAND_ACTIVITY_TYPE_CORNUCOPIA);
	if (NULL == ra_cornucopia)
	{
		return;
	}

	int old_lun = m_activity_info.ra_cornucopia_current_lun;

	++m_activity_info.ra_cornucopia_current_lun;

	m_role->GetKnapsack()->GetMoney()->AddGold(m_activity_info.current_lun_reward_gold, "RACornucopiaReward");

	if (cfg_item->is_broadcast)
	{
		{
			// 保存记录
			static RACornucopiaRewardRecord record; record.Reset();
			record.user_id = m_role->GetUID();
			m_role->GetName(record.user_name);
			record.reward_gold = static_cast<short>(m_activity_info.current_lun_reward_gold);
			record.camp = m_role->GetCamp();
			record.need_put_gold = cfg_item->need_put_gold;
			ra_cornucopia->AddRewardRecord(record);
		}

		{
			// 传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_cornucopia_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), m_activity_info.current_lun_reward_gold);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
			}
		}

		this->SendRACornucopiaInfo();
	}

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAFetchCornucopiaReward::user[%d, %s], lun[%d], reward_gold[%d]",
		m_role->GetUID(), m_role->GetName(), old_lun, m_activity_info.current_lun_reward_gold);

	m_activity_info.current_lun_reward_gold = 0;
}
// ------------------------------
// 新聚宝盆
// ------------------------------
void RoleActivity::OnRANewCornucopiaOperaReq(int opera_type, int param)
{
	if (0 == opera_type)
	{
		this->SendRANewCornucopiaInfo();
	}
	else
	{
		this->OnRAFetchNewCornucopiaReward(param);
	}
}

void RoleActivity::SendRANewCornucopiaInfo()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NEW_CORNUCOPIA))
	{
		return;
	}

	this->NewCornucopiaUpdateTaskInfo();
	m_activity_info.new_cornucopia_day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_NEW_CORNUCOPIA), EngineAdapter::Instance().Time());

	Protocol::SCRANewCornucopiaInfo pro;
	pro.cornucopia_value = m_activity_info.new_cornucopia_value;
	pro.total_cornucopia_value = WorldStatus::Instance().GetCommonData().new_cornucopia_total_value;
	pro.cornucopia_day_index = m_activity_info.new_cornucopia_day_index;
	pro.cornucopia_total_reward_flag = m_activity_info.new_cornucopia_total_reward_flag;
	memcpy(pro.new_cornucopia_task_value_list, m_activity_info.new_cornucopia_task_value_list, sizeof(pro.new_cornucopia_task_value_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
}

void RoleActivity::OnRAFetchNewCornucopiaReward(int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NEW_CORNUCOPIA))
	{
		return;
	}

	const RandActivityNewCornucopiaTotalConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityNewCornucopiaTotalConfig(seq);
	if (NULL == cfg)
	{
		return;
	}

	if (WorldStatus::Instance().GetCommonData().new_cornucopia_total_value < cfg->cornucopia_value)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CORNUCOPIA_VALUE_LIMIT);
		return;
	}

	if (m_activity_info.new_cornucopia_total_reward_flag & (1 << seq))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->Put(cfg->reward_item, PUT_REASON_NEW_CORNUCOPIA))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.new_cornucopia_total_reward_flag |= (1 << seq);

	this->SendRANewCornucopiaInfo();
}

void RoleActivity::NewCornucopiaUpdateTaskInfo()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_MOUNT_UPGRADE] = (char)m_role->GetMountManager()->GetMountParam()->grade;
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_HALO_UPGRADE] = (char)m_role->GetHalo()->GetHaloParam()->grade;
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_WING_UPGRADE] = (char)m_role->GetWing()->GetWingParam()->grade;
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_SHENGONG_UPGRADE] = (char)m_role->GetShengong()->GetShengongParam()->grade;
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_SHENYI_UPGRADE] = (char)m_role->GetShenyi()->GetShenyiParam()->grade;
}

void RoleActivity::OnAttackWorldBoss()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_WORLD_BOSS] = 1;
}

void RoleActivity::OnCompleteDailyTask(int complete_times)
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_DAILY_TASK] += (char)complete_times;
}

void RoleActivity::OnCompleteGuildTask()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_GUILD_TASK]++;
}

void RoleActivity::OnEnterCrossTeamFb()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_CROSS_TEAM_FB]++;
}

void RoleActivity::OnAcceptHusongTask()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_HUSONG]++;
}

void RoleActivity::OnEnterCross1v1()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_CROSS_1V1]++;
}

void RoleActivity::OnEnterPhaseFB()
{
	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_UPGRADE_FB]++;
}

void RoleActivity::GmSetNewCornucopiaTaskValue(int cornucopia_task_type, int value)
{
	if (cornucopia_task_type < 0 || cornucopia_task_type >= RA_NEW_CORNUCOPIA_TASK_TYPE_MAX)
	{
		return;
	}

	m_activity_info.new_cornucopia_task_value_list[cornucopia_task_type] = (char)value;
	this->SendRANewCornucopiaInfo();
}

// ------------------------------
// 单笔充值（不同天数奖励不同）
// ------------------------------
void RoleActivity::OnRADanbiChongzhiOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DANBI_CHONGZHI))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DANBI_CHONGZHI);

	switch (opera_type)
	{
	case Protocol::RA_DANBI_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRADanbiChongzhiInfo();
	}
	break;

	case Protocol::RA_DANBI_CHONGZHI_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRADanbiChongzhiFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRADanbiChongzhiCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DANBI_CHONGZHI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DANBI_CHONGZHI);

	int day_index = GetDayIndex(ActivityShadow::Instance().GetActivityBeginTime(RAND_ACTIVITY_TYPE_DANBI_CHONGZHI), EngineAdapter::Instance().Time());
	const RandActivityDanbiChongzhiRewardCfg *danbi_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetDanbiChongzhiRewardByChongzhi(day_index, chongzhi);

	if (NULL != danbi_cfg)
	{
		this->m_activity_info.ra_danbi_chongzhi_reward_can_fetch_flag |= (1 << danbi_cfg->reward_seq);

		this->SendRADanbiChongzhiInfo();
	}
}

void RoleActivity::SendRADanbiChongzhiInfo()
{
	static Protocol::SCRADanbiChongzhiInfo dbcz;
	dbcz.reward_can_fetch_flag = m_activity_info.ra_danbi_chongzhi_reward_can_fetch_flag;
	dbcz.reward_fetch_flag = m_activity_info.ra_danbi_chongzhi_reward_has_fetch_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&dbcz, sizeof(dbcz));
}

void RoleActivity::OnRADanbiChongzhiFetchReward(int seq)
{
	if (seq < 0 || seq >= RAND_ACTIVITY_DANBI_CHONGZHI_REWARD_CFG_MAX_COUNT_PER_DAY)
	{
		return;
	}

	if (0 == (m_activity_info.ra_danbi_chongzhi_reward_can_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_DANBI_CHONGZHI_REWARD_HAS_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_danbi_chongzhi_reward_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_DANBI_CHONGZHI_REWARD_HAS_FETCH);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_DANBI_CHONGZHI), EngineAdapter::Instance().Time());
	const RandActivityDanbiChongzhiRewardCfg *danbi_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetDanbiChongzhiRewardBySeq(day_index, seq);
	if (NULL == danbi_cfg)
	{
		return;
	}

	// 消耗
	m_activity_info.ra_danbi_chongzhi_reward_has_fetch_flag |= (1 << seq);

	// 发奖励
	m_role->GetKnapsack()->Put(danbi_cfg->reward_item, PUT_REASON_RA_DANBI_CHONGZHI_REWARD);

	this->SendRADanbiChongzhiInfo();

	// 传闻
	int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_chongzhi_danbi_chongzhi_reward_content,
		m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), danbi_cfg->need_chongzhi_num, danbi_cfg->reward_item.item_id);
	if (length > 0)
	{
		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
	}

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRADanbiChongzhiFetchReward::user[%d, %s], seq[%d], reward_flag[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_danbi_chongzhi_reward_has_fetch_flag,
		ItemConfigDataLog(&danbi_cfg->reward_item, NULL));
}

// ------------------------------
// 累计充值（天数）活动
// ------------------------------
void RoleActivity::OnRATotalChargeDayOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_DAY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_DAY);

	switch (opera_type)
	{
	case Protocol::RA_TOTAL_CHONGZHI_DAY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATotalChargeDayInfo();
	}
	break;

	case Protocol::RA_TOTAL_CHONGZHI_DAY_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRATotalChargeDayFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRATotalChargeDayCheckChongzhi(long long chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_DAY))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_DAY);

	if (0 != m_activity_info.ra_total_charge_day_today_has_charged)
	{
		return;
	}

	m_activity_info.ra_total_charge_day_today_has_charged = 1;

	if (m_activity_info.ra_total_charge_day_count < 127)
	{
		++m_activity_info.ra_total_charge_day_count;
	}

	SendRATotalChargeDayInfo();
}

void RoleActivity::SendRATotalChargeDayInfo()
{
	static Protocol::SCRATotalChargeDayInfo sc_info;
	sc_info.charge_day_count = m_activity_info.ra_total_charge_day_count;
	sc_info.reward_has_fetch_flag = m_activity_info.ra_total_charge_day_reward_has_fetch_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&sc_info, sizeof(sc_info));
}

void RoleActivity::OnRATotalChargeDayFetchReward(int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_DAY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	if (seq < 0 || seq > RAND_ACTIVITY_TOTAL_CHARGE_DAY_CFG_MAX_SEQ)
	{
		return;
	}

	if (0 != (m_activity_info.ra_total_charge_day_reward_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RA_TOTAL_CHARGE_DAY_REWARD_HAS_FETCH);
		return;
	}

	const RandActivityTotalChargeDayCfg::TotalChargeDayItem *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalChargeDayCfgWithSeq(seq);
	if (NULL == cfg)
	{
		m_role->NoticeNum(errornum::EN_RA_TOTAL_CHARGE_DAY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (m_activity_info.ra_total_charge_day_count < cfg->need_recharge_day)
	{
		m_role->NoticeNum(errornum::EN_RA_TOTAL_CHARGE_DAY_REWARD_NOT_ACTIVE);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(cfg->reward_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_total_charge_day_reward_has_fetch_flag |= (1 << seq);
	m_role->GetKnapsack()->PutList(cfg->reward_count, cfg->reward_item_list, PUT_REASON_RA_TOTAL_CHARGE_DAY);

	SendRATotalChargeDayInfo();

	std::string reward_item_list_str;
	ItemConfigDataListLog(reward_item_list_str, cfg->reward_count, cfg->reward_item_list);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRATotalChargeDayFetchReward::user[%d, %s], seq[%d], reward_flag[%d], reward_item_list[%s]",
		m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_total_charge_day_reward_has_fetch_flag,
		reward_item_list_str.c_str());
}


void RoleActivity::OnRATomorrwRewardOperaReq(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOMORROW_REWARD))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOMORROW_REWARD);

	switch (opera_type)
	{
	case Protocol::RA_TOMORROW_REWARD_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATomorrowRewardInfo();
	}
	break;

	case Protocol::RA_TOMORROW_REWARD_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRATomorrowRewardFetchReward();
	}
	break;
	}
}

void RoleActivity::SendRATomorrowRewardInfo(int reward_index)
{
	Protocol::SCRATomorrowRewardInfo scratrif;
	scratrif.reward_count = m_activity_info.ra_tomorrow_reward_count;
	scratrif.reward_index = reward_index;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scratrif, sizeof(scratrif));
}

void RoleActivity::OnRATomorrowRewardFetchReward()
{
	if (m_activity_info.ra_tomorrow_reward_count <= 0)
	{
		m_role->NoticeNum(errornum::EN_RA_TOMORROW_REWARD_COUNT_LIMIT);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityTomorrowRewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTomorrowRandomRewardCfg();
	if (NULL == reward_cfg)
	{
		return;
	}

	// 消耗，生效
	if (m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_RA_TOMORROW_REWARD))
	{
		--m_activity_info.ra_tomorrow_reward_count;

		SendRATomorrowRewardInfo(reward_cfg->index);

		if (reward_cfg->is_broadcast) // 传闻
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_tomorrow_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), reward_cfg->reward_item.item_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRATomorrowRewardFetchReward::user[%d, %s] tomorrow_reward_count[%d] reward_index[%d] reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), m_activity_info.ra_tomorrow_reward_count, reward_cfg->index, ItemConfigDataLog(&reward_cfg->reward_item, NULL));
	}
}

// ------------------------------
// 充值双倍奖励
// ------------------------------
void RoleActivity::OnRADoubleCharge(long long gold_num)
{
	int charge_num = static_cast<int>(gold_num);

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_DOUBLE_2))
	{
		this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_DOUBLE_2);

		// 双倍充值，发放奖励
		int precent = 0;

		if (1 == m_activity_info.ra_charge_reward_is_first)
		{
			precent = LOGIC_CONFIG->GetRandActivityCfg().GetChargeRewardPrecent(0, charge_num);
		}
		else
		{
			precent = LOGIC_CONFIG->GetRandActivityCfg().GetChargeRewardPrecent(1, charge_num);
		}

		m_activity_info.ra_charge_reward_is_first = 0;

		static MailContentParam contentparam; contentparam.Reset();

		if (precent > 0)
		{
			contentparam.gold = (charge_num * precent) / 100;
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_double_charge_content, charge_num, contentparam.gold);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRADoubleCharge::user[%d, %s], charge_reward_gold[%d]",
				m_role->GetUID(), m_role->GetName(), contentparam.gold);
		}
	}
}

// ------------------------------
// 充值排行
// ------------------------------
void RoleActivity::OnRAChongzhiRankChongzhi(int gold_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_RANK);

	m_activity_info.ra_chongzhi_rank_chongzhi_num += gold_num;
	m_activity_info.ra_chongzhi_rank_chongzhi_last_timestamp = static_cast<int>(EngineAdapter::Instance().Time());
	this->SendRAChongzhiRankInfo();
}

void RoleActivity::SendRAChongzhiRankInfo()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_RANK);

	Protocol::SCRAChongzhiRankInfo czai;
	czai.chongzhi_num = m_activity_info.ra_chongzhi_rank_chongzhi_num;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&czai, sizeof(czai));
}

// ------------------------------
// 消费排行
// ------------------------------
void RoleActivity::OnRAConsumeGoldRankConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK);

	m_activity_info.ra_consume_gold_rank_consume_gold_num += consume_gold;
	m_activity_info.ra_consume_gold_rank_consume_last_timestamp = static_cast<int>(EngineAdapter::Instance().Time());
	this->SendRAConsumeGoldRankInfo();
}

void RoleActivity::SendRAConsumeGoldRankInfo()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_RANK);

	Protocol::SCRAConsumeGoldRankInfo cai;
	cai.consume_gold_num = m_activity_info.ra_consume_gold_rank_consume_gold_num;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cai, sizeof(cai));
}

// ------------------------------
// 每日消费排行
// ------------------------------
void RoleActivity::OnRADayConsumeRankConsumeGold(int gold_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CONSUME_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CONSUME_RANK);

	m_activity_info.ra_day_consume_rank_gold_num += gold_num;
	m_activity_info.ra_day_consume_rank_consume_last_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	this->SendRADayConsumeRankInfo();

	{
		m_role->GetRankShadow()->ForceSyncData();

		PersonRank *person_rank = RankManager::Instance().GetPersonRank();
		if (NULL != person_rank)
		{
			person_rank->ForceSnapshot();
		}
	}
}

void RoleActivity::SendRADayConsumeRankInfo()
{
	Protocol::SCRADayConsumeRankInfo radcri;
	radcri.gold_num = m_activity_info.ra_day_consume_rank_gold_num;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&radcri, sizeof(radcri));
}

void RoleActivity::RAResetDayConsumeRankGoldNum()
{
	m_activity_info.ra_day_consume_rank_gold_num = 0;
	this->SendRADayConsumeRankInfo();
}

// ------------------------------
// 消费返利
// ------------------------------
void RoleActivity::OnRAConsumeGoldFanliConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_FANLI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_FANLI);

	m_activity_info.ra_consume_gold_fanli_consume_gold += consume_gold;
	this->SendRAConsumeGoldFanliInfo();
}

void RoleActivity::SendRAConsumeGoldFanliInfo()
{
	Protocol::SCRAConsumeGoldFanliInfo flai;
	flai.consume_gold = m_activity_info.ra_consume_gold_fanli_consume_gold;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&flai, sizeof(flai));
}

// ------------------------------
// 登录奖励
// ------------------------------
void RoleActivity::OnRALoginGiftOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_INFO:
	{
		this->SendRALoginGiftInfo();
	}
	break;

	case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_COMMON_REWARD:
	{
		this->OnRALoginGiftFetchCommonReward(param);
	}
	break;

	case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_VIP_REWARD:
	{
		this->OnRALoginGiftFetchVipReward(param);
	}
	break;

	case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_ACCUMULATE_REWARD:
	{
		this->OnRALoginGiftFetchAccumulateReward();
	}
	break;
	}
}

void RoleActivity::OnRALoginGiftLogin()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT);

	if (EngineAdapter::Instance().DayID() != m_activity_info.ra_login_gift_last_login_dayid)
	{
		m_activity_info.ra_login_gift_last_login_dayid = EngineAdapter::Instance().DayID();
		++m_activity_info.ra_login_gift_login_days;
		this->SendRALoginGiftInfo();
	}
}

void RoleActivity::SendRALoginGiftInfo()
{
	Protocol::SCRALoginGiftInfo raligi;
	raligi.login_days = m_activity_info.ra_login_gift_login_days;
	raligi.has_login = m_activity_info.ra_login_gift_last_login_dayid;
	raligi.has_fetch_accumulate_reward = m_activity_info.ra_login_gift_has_fetch_accumulate_reward;
	raligi.fetch_common_reward_flag = m_activity_info.ra_login_gift_fetch_common_reward_flag;
	raligi.fetch_vip_reward_flag = m_activity_info.ra_login_gift_fetch_vip_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&raligi, sizeof(raligi));
}

void RoleActivity::OnRALoginGiftFetchCommonReward(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_common_reward_flag |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->common_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo();
}

void RoleActivity::OnRALoginGiftFetchVipReward(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	int vip_level = m_role->GetVip()->GetVipLevel();
	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

	if (!can_fetch_reward)
	{
		m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_vip_reward_flag |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->vip_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo();
}

void RoleActivity::OnRALoginGiftFetchAccumulateReward()
{
	if (0 != m_activity_info.ra_login_gift_has_fetch_accumulate_reward)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg *login_gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftCfg();
	if (NULL == login_gift_cfg)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days < login_gift_cfg->need_accumulate_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_has_fetch_accumulate_reward = 1;

	m_role->GetKnapsack()->Put(login_gift_cfg->accumulate_reward, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo();
}

// ------------------------------
// 登录奖励 2231
// ------------------------------
void RoleActivity::OnRALoginGiftOperaReq_0(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT_0))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT_0);

	switch (opera_type)
	{
		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_INFO:
			{
				this->SendRALoginGiftInfo_0();
			}
			break;

		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_COMMON_REWARD:
			{
				this->OnRALoginGiftFetchCommonReward_0(param);
			}
			break;

		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_VIP_REWARD:
			{
				//this->OnRALoginGiftFetchVipReward_0(param);
			}
			break;
	}
}

void RoleActivity::OnRALoginGiftLogin_0()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT_0))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT_0);

	if (EngineAdapter::Instance().DayID() != m_activity_info.ra_login_gift_last_login_dayid_0)
	{
		m_activity_info.ra_login_gift_last_login_dayid_0 = EngineAdapter::Instance().DayID();
		++m_activity_info.ra_login_gift_login_days_0;
	}

	this->SendRALoginGiftInfo_0();
}

void RoleActivity::SendRALoginGiftInfo_0()
{
	Protocol::SCRALoginGiftInfo_0 raligi;
	raligi.login_days = m_activity_info.ra_login_gift_login_days_0;
	raligi.has_login = m_activity_info.ra_login_gift_last_login_dayid_0;
	//raligi.has_fetch_accumulate_reward = m_activity_info.ra_login_gift_has_fetch_accumulate_reward_0;
	raligi.fetch_common_reward_flag = m_activity_info.ra_login_gift_fetch_common_reward_flag_0;
	raligi.fetch_vip_reward_flag = m_activity_info.ra_login_gift_fetch_vip_reward_flag_0;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&raligi, sizeof(raligi));
}

void RoleActivity::OnRALoginGiftFetchCommonReward_0(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag_0) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag_0 & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_0(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days_0 < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_common_reward_flag_0 |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->common_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo_0();
}

void RoleActivity::OnRALoginGiftFetchVipReward_0(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag_0) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	int vip_level = m_role->GetVip()->GetVipLevel();
	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

	if (!can_fetch_reward)
	{
		m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag_0 & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_0(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days_0 < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_vip_reward_flag_0 |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->vip_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo_0();
}

// ------------------------------
// 登录奖励 2232
// ------------------------------
void RoleActivity::OnRALoginGiftOperaReq_1(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT_1))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT_1);

	switch (opera_type)
	{
		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_INFO:
			{
				this->SendRALoginGiftInfo_1();
			}
			break;

		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_COMMON_REWARD:
			{
				this->OnRALoginGiftFetchCommonReward_1(param);
			}
			break;

		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_VIP_REWARD:
			{
				//this->OnRALoginGiftFetchVipReward_1(param);
			}
			break;
	}
}

void RoleActivity::OnRALoginGiftLogin_1()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT_1))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT_1);

	if (EngineAdapter::Instance().DayID() != m_activity_info.ra_login_gift_last_login_dayid_1)
	{
		m_activity_info.ra_login_gift_last_login_dayid_1 = EngineAdapter::Instance().DayID();
		++m_activity_info.ra_login_gift_login_days_1;
	}

	this->SendRALoginGiftInfo_1();
}

void RoleActivity::SendRALoginGiftInfo_1()
{
	Protocol::SCRALoginGiftInfo_1 raligi;
	raligi.login_days = m_activity_info.ra_login_gift_login_days_1;
	raligi.has_login = m_activity_info.ra_login_gift_last_login_dayid_1;
	//raligi.has_fetch_accumulate_reward = m_activity_info.ra_login_gift_has_fetch_accumulate_reward_1;
	raligi.fetch_common_reward_flag = m_activity_info.ra_login_gift_fetch_common_reward_flag_1;
	raligi.fetch_vip_reward_flag = m_activity_info.ra_login_gift_fetch_vip_reward_flag_1;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&raligi, sizeof(raligi));
}

void RoleActivity::OnRALoginGiftFetchCommonReward_1(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag_1) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag_1 & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_1(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days_1 < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_common_reward_flag_1 |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->common_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo_1();
}

void RoleActivity::OnRALoginGiftFetchVipReward_1(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag_1) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	int vip_level = m_role->GetVip()->GetVipLevel();
	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

	if (!can_fetch_reward)
	{
		m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag_1 & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_1(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days_1 < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_vip_reward_flag_1 |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->vip_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo_1();
}


// ------------------------------
// 登录奖励 2233
// ------------------------------
void RoleActivity::OnRALoginGiftOperaReq_2(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT_2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT_2);

	switch (opera_type)
	{
		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_INFO:
			{
				this->SendRALoginGiftInfo_2();
			}
			break;

		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_COMMON_REWARD:
			{
				this->OnRALoginGiftFetchCommonReward_2(param);
			}
			break;

		case Protocol::RA_LOGIN_GIFT_OPERA_TYPE_FETCH_VIP_REWARD:
			{
				//this->OnRALoginGiftFetchVipReward_2(param);
			}
			break;
	}
}

void RoleActivity::OnRALoginGiftLogin_2()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LOGIN_GIFT_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LOGIN_GIFT_2);

	if (EngineAdapter::Instance().DayID() != m_activity_info.ra_login_gift_last_login_dayid_2)
	{
		m_activity_info.ra_login_gift_last_login_dayid_2 = EngineAdapter::Instance().DayID();
		++m_activity_info.ra_login_gift_login_days_2;
	}
	this->SendRALoginGiftInfo_2();
}

void RoleActivity::SendRALoginGiftInfo_2()
{
	Protocol::SCRALoginGiftInfo_2 raligi;
	raligi.login_days = m_activity_info.ra_login_gift_login_days_2;
	raligi.has_login = m_activity_info.ra_login_gift_last_login_dayid_2;
	//raligi.has_fetch_accumulate_reward = m_activity_info.ra_login_gift_has_fetch_accumulate_reward_2;
	raligi.fetch_common_reward_flag = m_activity_info.ra_login_gift_fetch_common_reward_flag_2;
	raligi.fetch_vip_reward_flag = m_activity_info.ra_login_gift_fetch_vip_reward_flag_2;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&raligi, sizeof(raligi));
}

void RoleActivity::OnRALoginGiftFetchCommonReward_2(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_common_reward_flag_2) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_common_reward_flag_2 & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_2(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days_2 < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_common_reward_flag_2 |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->common_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo_2();
}

void RoleActivity::OnRALoginGiftFetchVipReward_2(int seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_login_gift_fetch_vip_reward_flag_2) * 8);

	if (seq < 0 || seq >= RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	int vip_level = m_role->GetVip()->GetVipLevel();
	int can_fetch_reward = (0 != LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_RA_LOGIN_GIFT_VIP_REWARD));

	if (!can_fetch_reward)
	{
		m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
		return;
	}

	if (0 != (m_activity_info.ra_login_gift_fetch_vip_reward_flag_2 & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityLoginGiftCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLoginGiftRewardCfg_2(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_login_gift_login_days_2 < cfg_item->need_login_days)
	{
		m_role->NoticeNum(errornum::EN_ROLE_GOAL_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_login_gift_fetch_vip_reward_flag_2 |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->vip_reward_item, PUT_REASON_RA_LOGIN_GIFT_REWARD);

	this->SendRALoginGiftInfo_2();
}

// ------------------------------
// 仙盟比拼
// ------------------------------
void RoleActivity::SendRAXianMengBiPinInfo()
{
	Protocol::SCRAXianMengBiPinInfo xmbpi;
	xmbpi.xianmeng_bipin_kill_boss_count = 0;

	Guild *guild = GuildManager::Instance().GetGuild(m_role->GetUserId());
	if (NULL != guild)
	{
		xmbpi.xianmeng_bipin_kill_boss_count = guild->GetXianmengBipinKillWorldBoss();
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&xmbpi, sizeof(xmbpi));
}

// ------------------------------
// 仙盟崛起
// ------------------------------
void RoleActivity::SendRAXianMengJueQiInfo()
{
	Protocol::SCRAXianMengJueQiInfo xmjqi;
	xmjqi.xianmeng_jueqi_increase_capability = 0;

	Guild *guild = GuildManager::Instance().GetGuild(m_role->GetUserId());
	if (NULL != guild)
	{
		xmjqi.xianmeng_jueqi_increase_capability = guild->GetDayIncreaseCapability();
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&xmjqi, sizeof(xmjqi));
}

// ------------------------------
// 累计消费
// ------------------------------
void RoleActivity::OnRATotalConsumeGoldOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CONSUME_GOLD))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CONSUME_GOLD);

	switch (opera_type)
	{
	case Protocol::RA_TOTAL_CONSUME_GOLD_TYPE_QUERY_INFO:
	{
		this->SendRATotalConsumeGoldInfo();
	}
	break;

	case Protocol::RA_TOTAL_CONSUME_GOLD_TYPE_FETCH_REWARD:
	{
		this->OnRATotalConsumeGoldFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRATotalConsumeGoldInfo()
{
	Protocol::SCRATotalConsumeGoldInfo tcgi;
	tcgi.consume_gold = m_activity_info.ra_total_consume_gold_consume_num;
	tcgi.fetch_reward_flag = m_activity_info.ra_total_consume_gold_fetch_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tcgi, sizeof(tcgi));
}

void RoleActivity::OnRATotalConsumeGoldAddConsume(long long consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CONSUME_GOLD))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CONSUME_GOLD);

	m_activity_info.ra_total_consume_gold_consume_num += static_cast<int>(consume_gold);
	this->SendRATotalConsumeGoldInfo();
}

void RoleActivity::OnRATotalConsumeGoldFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOTAL_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_total_consume_gold_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_TOTAL_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_total_consume_gold_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	const RandActivityTotalConsumeGoldCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTotalConsumeGoldRewardCfg(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_total_consume_gold_consume_num < cfg_item->need_consume_gold)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	m_activity_info.ra_total_consume_gold_fetch_reward_flag |= (1 << reward_seq);

	// 结算
	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_TOTAL_CONSUME_GOLD_REWARD);

	this->SendRATotalConsumeGoldInfo();

	m_role->NoticeNum(noticenum::NT_RAND_ACTIVITY_FETCH_REWARD_SUCC);
}

// ------------------------------
// 单笔充值（充值某个固定额度就给）
// ------------------------------
void RoleActivity::OnRASingleChargeCheckCharge(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHARGE))
	{
		return;
	}

	const RandActivitySingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChargeCfg(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_single_charge_reward_content, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRASingleChargeCheckCharge2(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHARGE_2))
	{
		return;
	}

	const RandActivitySingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChargeCfg2(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_single_charge_reward_content2, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge2::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRASingleChargeCheckCharge3(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHARGE_3))
	{
		return;
	}

	const RandActivitySingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChargeCfg3(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_single_charge_reward_content3, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge3::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRASingleChargeCheckCharge4(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHARGE_4))
	{
		return;
	}

	const RandActivitySingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChargeCfg4(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_single_charge_reward_content4, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge4::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRASingleChargeCheckCharge5(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHARGE_5))
	{
		return;
	}

	const RandActivitySingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChargeCfg5(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_single_charge_reward_content5, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRASingleChargeCheckCharge5::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

// ------------------------------
// 累计充值 (区分前7天，7-15天等）
// ------------------------------
void RoleActivity::OnRATotalChargeOperaReq(int opera_type, int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE);

	switch (opera_type)
	{
	case Protocol::RA_TOTAL_CHARGE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATotalChargeInfo();
	}
	break;

	case Protocol::RA_TOTAL_CHARGE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRATotalChargeFetchReward(seq);
	}
	break;
	}
}

void RoleActivity::OnRATotalChargeCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE);

	m_activity_info.ra_total_charge_value += (int)chongzhi;

	this->SendRATotalChargeInfo();
}

void RoleActivity::RACheckTotalChargeGiveReward()
{
	int last_activity_got_max_seq = LOGIC_CONFIG->GetRandActivityCfg().GetTotalChargeSeqWithCharge(m_activity_info.ra_total_charge_value);
	if (last_activity_got_max_seq < 0)
	{
		return;
	}

	for (int seq = 0; seq <= last_activity_got_max_seq; ++seq)
	{
		if (0 != (m_activity_info.ra_total_charge_reward_has_fetch_flag & (1 << seq)))
		{
			continue;
		}

		const RandActivityTotalChargeRewardConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTotalChargeRewardWithSeq(seq);
		if (NULL == cfg_item)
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
				if (NULL != reward_item_base)
				{
					contentparam.item_list[reward_item_count].item_id = cfg_item->item_list[i].item_id;
					contentparam.item_list[reward_item_count].num = cfg_item->item_list[i].num;
					contentparam.item_list[reward_item_count].is_bind = (cfg_item->item_list[i].is_bind) ? 1 : 0;
					contentparam.item_list[reward_item_count].invalid_time = reward_item_base->CalInvalidTime();
					++reward_item_count;
				}
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge_bu_reward_content,
				RAND_ACTIVITY_TYPE_TOTAL_CHARGE);
			if (length > 0)
			{
				m_activity_info.ra_total_charge_reward_has_fetch_flag |= (1 << seq);
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		{
			// 日志
			std::string get_item_log;
			ItemConfigDataListLog(get_item_log, cfg_item->item_count, cfg_item->item_list);

			gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckTotalChargeGiveReward user[%d, %s], level[%d], reward_seq[%d], reward_flag[%d], item_list[%s]",
				m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), seq, m_activity_info.ra_total_charge_reward_has_fetch_flag, get_item_log.c_str());

			ROLE_LOG_QUICK6(LOG_TYPE_RAND_ACTIVITY_TOTAL_CHONGZHI, m_role, seq, m_activity_info.ra_total_charge_reward_has_fetch_flag, NULL, NULL);
		}
	}
}

void RoleActivity::SendRATotalChargeInfo()
{
	Protocol::SCRATotalChargeInfo tcgi;
	tcgi.reward_has_fetch_flag = m_activity_info.ra_total_charge_reward_has_fetch_flag;
	tcgi.total_charge_value = m_activity_info.ra_total_charge_value;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tcgi, sizeof(tcgi));
}

void RoleActivity::OnRATotalChargeFetchReward(int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE))
	{
		return;
	}

	if (seq < 0 || seq >= static_cast<int>(sizeof(m_activity_info.ra_total_charge_reward_has_fetch_flag) * 8))
	{
		return;
	}

	if (0 != (m_activity_info.ra_total_charge_reward_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_ALREADY_FETCH_REWARD);
		return;
	}

	const RandActivityTotalChargeRewardConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTotalChargeRewardWithSeq(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_total_charge_value < cfg_item->need_chongzhi)
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_TOTAL_CHONGZHI_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(cfg_item->item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_total_charge_reward_has_fetch_flag |= (1 << seq);
	this->SendRATotalChargeInfo();

	m_role->GetKnapsack()->PutList(cfg_item->item_count, cfg_item->item_list, PUT_REASON_RA_TOTAL_CHARGE);

	if (cfg_item->item_count > 0)
	{
		// 累计充值传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_total_charge_reward_chuanwen_content,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), cfg_item->need_chongzhi);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
		}
	}

	{
		// 日志
		std::string get_item_log;
		ItemConfigDataListLog(get_item_log, cfg_item->item_count, cfg_item->item_list);

		gamelog::g_log_roleactivity.printf(LL_INFO, "OnRATotalChargeFetchReward user[%d, %s], level[%d], reward_seq[%d], reward_flag[%d], item_list[%s]",
			m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), seq, m_activity_info.ra_total_charge_reward_has_fetch_flag, get_item_log.c_str());

		ROLE_LOG_QUICK6(LOG_TYPE_RAND_ACTIVITY_TOTAL_CHONGZHI, m_role, seq, m_activity_info.ra_total_charge_reward_has_fetch_flag, NULL, NULL);
	}
}

// ------------------------------
// 每日充值排行榜
// ------------------------------
void RoleActivity::OnRADayChongzhiRankAddChongzhi(int gold_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAY_CHONGZHI_RANK);

	m_activity_info.ra_day_chongzhi_rank_gold_num += gold_num;
	m_activity_info.ra_day_chongzhi_rank_chongzhi_last_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	this->SendRADayChongzhiRankInfo();

	{
		m_role->GetRankShadow()->ForceSyncData();

		PersonRank *person_rank = RankManager::Instance().GetPersonRank();
		if (NULL != person_rank)
		{
			person_rank->ForceSnapshot();
		}
	}
}

void RoleActivity::SendRADayChongzhiRankInfo()
{
	Protocol::SCRADayChongzhiRankInfo radcri;
	radcri.gold_num = m_activity_info.ra_day_chongzhi_rank_gold_num;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&radcri, sizeof(radcri));
}

void RoleActivity::RAResetDayChongzhiRankGoldNum()
{
	m_activity_info.ra_day_chongzhi_rank_gold_num = 0;
	this->SendRADayChongzhiRankInfo();
}

// ------------------------------
// 装备强化
// ------------------------------
void RoleActivity::CheckRAEquipStrengthenReward(int strengthen_level)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EQUIP_STRENGTHEN))
	{
		return;
	}

	const RandActivityEquipStrengthenCfg::ConfigItem *item_config = LOGIC_CONFIG->GetRandActivityCfg().GetEquipStrengthRewardCfg(strengthen_level);
	if (NULL == item_config || 0 == item_config->item_count)
	{
		return;
	}

	static MailContentParam contentparam; contentparam.Reset();

	for (int i = 0; i < item_config->item_count && i < MAX_ATTACHMENT_ITEM_NUM; ++i)
	{
		const ItemBase *item_base = ITEMPOOL->GetItem(item_config->item_list[i].item_id);
		if (NULL == item_base)
		{
			continue;
		}

		contentparam.item_list[i].item_id = item_config->item_list[i].item_id;
		contentparam.item_list[i].num = item_config->item_list[i].num;
		contentparam.item_list[i].is_bind = item_config->item_list[i].is_bind;
		contentparam.item_list[i].invalid_time = item_base->CalInvalidTime();
	}

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_strengthen_reward_content, strengthen_level);

	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	}
}


void RoleActivity::OnGetTitleOwnerInfo()
{
	static Protocol::SCTitleOwnerInfo toi;
	toi.xianjiezhizhun_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_CAPABILITY, toi.xianjiezhizhun_owner_name);
	toi.junlintianxia_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_LEVEL, toi.junlintianxia_owner_name);
	toi.qingshihongyan_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_XIANNV, toi.qingshihongyan_owner_name);
	toi.fengliutitang_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_CHARM_MALE, toi.fengliutitang_owner_name);
	toi.guosetianxiang_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_CHARM_FEMALE, toi.guosetianxiang_owner_name);
	toi.kunlunzhanshen_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_CAPABILITY_CAMP_1, toi.kunlunzhanshen_owner_name);
	toi.penglaizhanshen_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_CAPABILITY_CAMP_2, toi.penglaizhanshen_owner_name);
	toi.cangqiongzhanshen_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_CAPABILITY_CAMP_3, toi.cangqiongzhanshen_owner_name);
	toi.weizhencangqiong_onwer_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_QUNXIANLUANDOU, toi.weizhencangqiong_owner_name);
	toi.bosshunter_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_KILL_WORLDBOSS, toi.bosshunter_owner_name);
	toi.tianxiawushuang_owner_uid = TopRanker::Instance().GetTopUser(RANK_TOP_TYPE_ZHANSHENDIAN, toi.tianxiawushuang_owner_name);

	{
		toi.wangchengchengzhu_owner_uid = 0;
		memset(toi.wangchengchengzhu_owner_name, 0, sizeof(toi.wangchengchengzhu_owner_name));

		UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(WorldStatus::Instance().GetGCZChengzhuID());
		if (NULL != user_node)
		{
			toi.wangchengchengzhu_owner_uid = user_node->uid;
			user_node->GetName(toi.wangchengchengzhu_owner_name);
		}
	}

	{
		toi.zuiqiangxianmeng_owner_uid = 0;
		memset(toi.zuiqiangxianmeng_owner_name, 0, sizeof(toi.zuiqiangxianmeng_owner_name));

		UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(WorldStatus::Instance().GetXianmengzhanMengZhu());
		if (NULL != user_node)
		{
			toi.zuiqiangxianmeng_owner_uid = user_node->uid;
			user_node->GetName(toi.zuiqiangxianmeng_owner_name);
		}
	}

	{
		toi.xiongbatianxia_owner_uid = 0;
		memset(toi.xiongbatianxia_owner_name, 0, sizeof(toi.xiongbatianxia_owner_name));

		UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(WorldStatus::Instance().GetChallengeFieldKingUserId());
		if (NULL != user_node)
		{
			toi.xiongbatianxia_owner_uid = user_node->uid;
			user_node->GetName(toi.xiongbatianxia_owner_name);
		}
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&toi, sizeof(toi));
}

//--------------------------------------------------------
//限时积分兑换稀有装备
//--------------------------------------------------------
void RoleActivity::OnRATimeLimitExchangeEquiOperaReq(int oper_type, int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIME_LIMIT_EXCHANGE_EQUIP))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TIME_LIMIT_EXCHANGE_EQUIP);

	if (Protocol::RA_TIME_LIMIT_EXCHANGE_OPERA_TYPE_QUERY == oper_type)
	{
		this->SendRATimeLimitExchangeEquiInfo();
	}

	else if (Protocol::RA_TIME_LIMIT_EXCHANGE_OPERA_TYPE_EXCHANGE == oper_type)
	{
		if (seq >= TIME_LIMIT_EXCHANGE_ITEM_COUNT || seq < 0)
		{
			return;
		}

		const RandActivityTimeLimitExchangeConfig *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTimeLimitExchangeEquiCfg(seq);
		if (NULL == cfg_item)
		{
			return;
		}

		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}

		int need_score = -1;
		int exchange_count = m_activity_info.ra_time_limit_exchange_exchange_equi_times_list[seq];
		if (exchange_count >= 0 && cfg_item->double_count > 0)
		{
			int double_count = exchange_count / cfg_item->double_count;
			if (double_count >= 32)
			{
				return;
			}

			need_score = cfg_item->need_score << double_count;
		}

		if (need_score <= 0)
		{
			return;
		}

		const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(cfg_item->item.item_id);
		if (NULL == equip)
		{
			return;
		}

		//检查消耗寻宝装备积分
		{
			if (need_score > m_role->GetRoleShop()->GetChestShopShengwang())
			{
				m_role->NoticeNum(errornum::EN_SHENGWANG_NOT_ENOUGH);
				return;
			}

			m_role->GetRoleShop()->AddChestShopShengwang((-1 * need_score), "FunrandActivity");
		}

		++m_activity_info.ra_time_limit_exchange_exchange_equi_times_list[seq];

		m_role->GetKnapsack()->Put(cfg_item->item, PUT_REASON_RA_CONVERT_SHOP);

		gamelog::g_log_rand_activity.printf(LL_INFO, "[OnRATimeLimitExchangeEquiOperaReq][user[%d %s] convert_item[id:%d, num:%d], need_score[%d], times[%d]",
			UidToInt(m_role->GetUserId()), m_role->GetName(), cfg_item->item.item_id, cfg_item->item.num, need_score, m_activity_info.ra_time_limit_exchange_exchange_equi_times_list[seq]);

		this->SendRATimeLimitExchangeEquiInfo();
	}
}

void RoleActivity::SendRATimeLimitExchangeEquiInfo()
{
	Protocol::SCRATimeLimitExchangeEquiInfo cmd;

	UNSTD_STATIC_CHECK(sizeof(cmd.ra_time_limit_exchange_exchange_times_list) == sizeof(m_activity_info.ra_time_limit_exchange_exchange_equi_times_list));
	memcpy(cmd.ra_time_limit_exchange_exchange_times_list, m_activity_info.ra_time_limit_exchange_exchange_equi_times_list, sizeof(cmd.ra_time_limit_exchange_exchange_times_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

//随机活动--兑换精灵
void RoleActivity::OnRATimeLimitExchangeJLOperaReq(int oper_type, int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIME_LIMIT_EXCHANGE_JL))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TIME_LIMIT_EXCHANGE_JL);

	if (Protocol::RA_TIME_LIMIT_EXCHANGE_OPERA_TYPE_QUERY == oper_type)
	{
		this->SendRATimeLimitExchangeJLInfo();
	}

	else if (Protocol::RA_TIME_LIMIT_EXCHANGE_OPERA_TYPE_EXCHANGE == oper_type)
	{
		if (seq >= TIME_LIMIT_EXCHANGE_ITEM_COUNT || seq < 0)
		{
			return;
		}

		const RandActivityTimeLimitExchangeConfig *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTimeLimitExchangeJLCfg(seq);
		if (NULL == cfg_item)
		{
			return;
		}

		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}

		int need_score = 0;
		int exchange_count = m_activity_info.ra_time_limit_exchange_exchange_jl_times_list[seq];
		if (exchange_count >= 0 && cfg_item->double_count > 0)
		{
			int double_count = exchange_count / cfg_item->double_count;
			if (double_count >= 32)
			{
				return;
			}

			need_score = cfg_item->need_score << double_count;
		}

		if (need_score <= 0)
		{
			return;
		}

		const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(cfg_item->item.item_id);
		if (NULL == equip)
		{
			return;
		}

		//检查消耗猎取功勋积分
		{
			if (need_score > m_role->GetRoleShop()->GetChestShopGongXun())
			{
				m_role->NoticeNum(errornum::EN_GONGXUN_NOT_ENOUGH);
				return;
			}

			m_role->GetRoleShop()->AddChestShopGongXun((-1 * need_score), "FunrandActivity");
		}

		++m_activity_info.ra_time_limit_exchange_exchange_jl_times_list[seq];

		//放入背包
		m_role->GetKnapsack()->Put(cfg_item->item, PUT_REASON_RA_CONVERT_SHOP);

		gamelog::g_log_rand_activity.printf(LL_INFO, "[OnRATimeLimitExchangeJLOperaReq][user[%d %s] convert_item[id:%d, num:%d], need_score[%d], times[%d]",
			UidToInt(m_role->GetUserId()), m_role->GetName(), cfg_item->item.item_id, cfg_item->item.num, need_score, m_activity_info.ra_time_limit_exchange_exchange_jl_times_list[seq]);

		this->SendRATimeLimitExchangeJLInfo();
	}
}

void RoleActivity::SendRATimeLimitExchangeJLInfo()
{
	Protocol::SCRATimeLimitExchangeJLInfo cmd;

	UNSTD_STATIC_CHECK(sizeof(cmd.ra_time_limit_exchange_exchange_times_list) == sizeof(m_activity_info.ra_time_limit_exchange_exchange_jl_times_list));
	memcpy(cmd.ra_time_limit_exchange_exchange_times_list, m_activity_info.ra_time_limit_exchange_exchange_jl_times_list, sizeof(cmd.ra_time_limit_exchange_exchange_times_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

void RoleActivity::RAResetExchangTimes()
{
	memset(m_activity_info.ra_time_limit_exchange_exchange_equi_times_list, 0, sizeof(m_activity_info.ra_time_limit_exchange_exchange_equi_times_list));
	memset(m_activity_info.ra_time_limit_exchange_exchange_jl_times_list, 0, sizeof(m_activity_info.ra_time_limit_exchange_exchange_jl_times_list));

	this->SendRATimeLimitExchangeEquiInfo();
	this->SendRATimeLimitExchangeJLInfo();
}


//--------------------------------------------------------
//金银塔抽奖
//--------------------------------------------------------
void RoleActivity::OnRALevelLotteryOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LEVEL_LOTTERY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LEVEL_LOTTERY);

	switch (opera_type)
	{
	case Protocol::RA_LEVEL_LOTTERY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRALevelLotteryInfo();
	}
	break;

	case Protocol::RA_LEVEL_LOTTERY_OPERA_TYPE_DO_LOTTERY:
	{
		this->OnRALevelLotteryDoLottery(param);
	}
	break;

	case Protocol::RA_LEVEL_LOTTERY_OPERA_TYPE_FETCHE_TOTAL_REWARD:
	{
		this->OnRALevelLotteryFetchTotalTimesReward(param);
	}
	break;

	case Protocol::RA_LEVEL_LOTTERY_OPERA_TYPE_ACTIVITY_INFO:
	{
		this->SendRALevelLotteryActivityInfo();
	}
	break;

	}
}

void RoleActivity::SendRALevelLotteryInfo()
{
	RandActivityLevelLottery *level_lottery_activity = RandActivityManager::Instance().GetRandActivityLevelLottery();
	if (NULL != level_lottery_activity)
	{
		Protocol::SCRALevelLotteryInfo cmd;
		cmd.lottery_cur_level = m_activity_info.ra_level_lottery_cur_level;

		cmd.history_count = level_lottery_activity->GetLotteryHistoryList(cmd.history_list);

		if (cmd.history_count >= 0)
		{
			int send_len = sizeof(cmd) - (RA_LEVEL_LOTTERY_HISTORY_MAX_COUNT - cmd.history_count) * sizeof(cmd.history_list[0]);
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&cmd, send_len);
		}
	}
}

void RoleActivity::SendRALevelLotteryActivityInfo()
{
	Protocol::SCRALevelLotteryActivityInfo cmd;
	cmd.ra_level_lottery_free_buy_times = m_activity_info.ra_level_lottery_free_buy_times;
	cmd.ra_lottery_next_free_timestamp = m_activity_info.ra_lottery_next_free_timestamp;
	cmd.ra_lottery_buy_total_times = m_activity_info.ra_lottery_buy_total_times;
	cmd.ra_lottery_fetch_reward_flag = m_activity_info.ra_lottery_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(Protocol::SCRALevelLotteryActivityInfo));
}

void RoleActivity::OnRALevelLotteryDoLottery(int times)
{
	if (times <= 0 || times > RA_LEVEL_LOTTERY_REWARD_MAX_COUNT)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LEVEL_LOTTERY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	bool is_use_item = false;
	if (times == 10)
	{
		if (m_role->GetKnapsack()->HasItem(LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryConsumeItem()))
		{
			is_use_item = true;
		}
	}

	RandActivityLevelLottery *level_lottery_activity = RandActivityManager::Instance().GetRandActivityLevelLottery();
	if (NULL == level_lottery_activity)
	{
		return;
	}

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	const RandActivityLevelLotteryOtherCfg &other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryOhterCfg();

	Protocol::SCRALevelLotteryRewardList cmd;
	cmd.reward_count = 0;

	for (int index = 0; index < times; ++index)
	{
		const int server_chou_times = level_lottery_activity->GetServerChouTimes();
		const int level = m_activity_info.ra_level_lottery_cur_level;

		// 如果没有保底奖励才进行随机奖励
		const RandActivityAdditionLotteryConfig::ConfigItem *lottery_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryBaodiRewardCfg(server_chou_times);
		if (NULL != lottery_cfg)
		{
			level_lottery_activity->ClearServerChouTimes();
		}
		else
		{
			lottery_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryRandomRewardCfg(level);
		}

		if (NULL == lottery_cfg)
		{
			continue;
		}

		int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryNeedGold(level);
		if (need_gold <= 0)
		{
			continue;
		}

		if (30 == times && is_use_item)
		{
			need_gold = 0;
		}

		if (1 == times && other_cfg.free_interval > 0 && other_cfg.free_times > 0)
		{
			if (m_activity_info.ra_level_lottery_free_buy_times < other_cfg.free_times && now_sec > m_activity_info.ra_lottery_next_free_timestamp)
			{
				need_gold = 0;
			}
		}

		if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			break;
		}

		if (!m_role->GetKnapsack()->HaveSpace())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			break;
		}

		// 消耗
		if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "randactivity_level_lottery"))
		{
			return;
		}

		if (!is_use_item && 0 == need_gold)
		{
			m_activity_info.ra_level_lottery_free_buy_times++;

			if (m_activity_info.ra_level_lottery_free_buy_times >= other_cfg.free_times)
			{
				int next_day_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0);
				if (next_day_interval > other_cfg.free_interval)
				{
					m_activity_info.ra_lottery_next_free_timestamp = now_sec + next_day_interval;
				}
				else
				{
					m_activity_info.ra_lottery_next_free_timestamp = now_sec + other_cfg.free_interval;
				}
			}
			else
			{
				m_activity_info.ra_lottery_next_free_timestamp = now_sec + other_cfg.free_interval;
			}
		}

		// 结算
		m_role->GetKnapsack()->Put(lottery_cfg->reward_item, PUT_REASON_RA_LEVEL_LOTTERY);
		m_activity_info.ra_level_lottery_cur_level = lottery_cfg->to_level;
		m_activity_info.ra_lottery_buy_total_times++;

		if (lottery_cfg->is_broadcast)
		{
			// 抽奖传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_level_lottery_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_LEVEL_LOTTERY, lottery_cfg->reward_item.item_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}

		}

		// 非免费增加全服抽奖次数
		if (is_use_item || need_gold > 0)
		{
			level_lottery_activity->AddServerChouTimes(1);
		}

		if (lottery_cfg->is_record_history)
		{
			// 增加抽奖记录
			level_lottery_activity->AddLotteryHistoryItem(m_role, lottery_cfg->reward_index);
		}

		cmd.lottery_reward_list[cmd.reward_count++] = (char)lottery_cfg->reward_index;

		gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnRALevelLotteryDoLottery user[%d, %s], reward_index[%d], level [%d] -> [%d], reward[%s]",
			m_role->GetUID(), m_role->GetName(), lottery_cfg->reward_index, lottery_cfg->level, lottery_cfg->to_level, ItemConfigDataLog(&lottery_cfg->reward_item, NULL));

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_LEVEL_LOTTERY, m_role->GetUID(), m_role->GetName(), lottery_cfg->reward_item.item_id, lottery_cfg->reward_item.num);
	}

	// 有抽到东西才下发协议
	if (cmd.reward_count > 0)
	{
		if (is_use_item)
		{
			m_role->GetKnapsack()->ConsumeItem(LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryConsumeItem(), 1, "RoleActivity::LotteryDoLottery");
		}

		int send_len = sizeof(cmd) - (RA_LEVEL_LOTTERY_REWARD_MAX_COUNT - cmd.reward_count) * sizeof(cmd.lottery_reward_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&cmd, send_len);

		this->SendRALevelLotteryInfo();
	}

	this->SendRALevelLotteryActivityInfo();
}

void RoleActivity::OnRALevelLotteryFetchTotalTimesReward(int times)
{
	const RandActivityLevelLotteryTotalTimesCfg *lottery_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLevelLotteryTotalTimesRewardCfg(times);
	if (NULL == lottery_cfg) return;

	if (m_activity_info.ra_lottery_buy_total_times < lottery_cfg->total_times)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_LOTTERY_TOTAL_TIMES_LIMIT);
		return;
	}

	if (0 != (m_activity_info.ra_lottery_fetch_reward_flag & (1 << lottery_cfg->reward_index)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_LOTTERY_HAS_FETCH_LIMIT);
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < lottery_cfg->vip_level_limit)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_LOTTERY_VIP_LIMIT);
		return;
	}

	m_activity_info.ra_lottery_fetch_reward_flag |= (1 << lottery_cfg->reward_index);
	m_role->GetKnapsack()->PutListOrMail(lottery_cfg->reward, PUT_REASON_RA_LEVEL_LOTTERY);

	this->SendRALevelLotteryActivityInfo();
}

//--------------------------------------------------------
// 充值扭蛋
//--------------------------------------------------------
void RoleActivity::OnRAChongZhiNiuEggOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_NIU_EGG))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_NIU_EGG);

	switch (opera_type)
	{
	case Protocol::RA_CHONGZHI_NIU_EGG_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRANiuEggInfo();
	}
	break;

	case Protocol::RA_CHONGZHI_NIU_EGG_OPERA_TYPE_CHOU:
	{
		this->OnRANiuEggChou(param);
	}
	break;

	case Protocol::RA_CHONGZHI_NIU_EGG_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRANiuEggFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRANiuEggInfo()
{
	RandActivityChongzhiNiuEgg *niuegg = RandActivityManager::Instance().GetRandActivityNiuEgg();
	if (NULL != niuegg)
	{
		static Protocol::SCRANiuEggInfo cmd;
		cmd.server_total_niu_egg_times = m_activity_info.ra_niu_egg_times;
		cmd.cur_can_niu_egg_chongzhi_value = m_activity_info.ra_niu_egg_cur_chongzhi_value;
		cmd.server_reward_has_fetch_reward_flag = m_activity_info.ra_niu_egg_server_reward_has_fetch_reward_flag;

		cmd.history_count = niuegg->GetNiueggChouHistoryList(cmd.history_list);
		if (cmd.history_count >= 0)
		{
			int send_len = sizeof(cmd) - (RA_LEVEL_LOTTERY_HISTORY_MAX_COUNT - cmd.history_count) * sizeof(cmd.history_list[0]);
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&cmd, send_len);
		}
	}
}

void RoleActivity::OnRANiuEggChou(int times)
{
	if (times <= 0 || times > Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT)
	{
		return;
	}

	const int need_charge_gold = LOGIC_CONFIG->GetRandActivityCfg().GetNiuEggNeedCharge() * times;
	if (need_charge_gold <= 0)
	{
		return;
	}

	if (m_activity_info.ra_niu_egg_cur_chongzhi_value < static_cast<unsigned int>(need_charge_gold))
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_NIUEGG_LEFT_CHARGE_LIMIT);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(times))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	RandActivityChongzhiNiuEgg *niu_egg_act = RandActivityManager::Instance().GetRandActivityNiuEgg();
	if (NULL == niu_egg_act)
	{
		return;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRANiuEggChou user[%d, %s], times[%d], consume_charge[%d], reward[",
		m_role->GetUID(), m_role->GetName(), times, need_charge_gold);

	//static RandActivityNiuEggChouRewardConfig reward_list[Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT];
	int reward_count = 0;
	static short reward_seq_list[Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT];
	memset(reward_seq_list, -1, sizeof(reward_seq_list));

	int server_chou_times = niu_egg_act->GetServerTotalNiuEggTimes();

	for (int i = 0; i < times; ++i)
	{
		const RandActivityNiuEggChouRewardConfig::RANiuEggConfigItem *niu_egg_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetNiuEggBaodiRewardCfg(server_chou_times);
		if (NULL != niu_egg_cfg)
		{
			niu_egg_act->ClearNiuEggTimes();
		}
		else
		{
			niu_egg_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomNiuEggRewardCfg();
		}

		if (NULL == niu_egg_cfg)
		{
			continue;
		}

		reward_seq_list[reward_count] = niu_egg_cfg->req;
		++reward_count;

		++server_chou_times;

		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&niu_egg_cfg->reward_item, NULL));
	}

	if (reward_count != times)
	{
		gamelog::g_log_roleactivity.clear_buff();
		return;
	}

	// 消耗
	m_activity_info.ra_niu_egg_cur_chongzhi_value -= need_charge_gold;

	for (int i = 0; i < reward_count && i < Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT; ++i)
	{
		const RandActivityNiuEggChouRewardConfig::RANiuEggConfigItem *reward_item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetNiuRewardCfgWithReq(reward_seq_list[i]);
		if (NULL == reward_item_cfg || !m_role->GetKnapsack()->Put(reward_item_cfg->reward_item, PUT_REASON_RA_CHONGZHI_NIUEGG_REWARD))
		{
			continue;
		}

		if (reward_item_cfg->is_broadcast) // 配置了需要发传闻
		{
			niu_egg_act->AddNiuEggChouHistoryItem(m_role, reward_item_cfg->req);

			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_chongzhi_niuegg_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_CHONGZHI_NIU_EGG, reward_item_cfg->reward_item.item_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_CHONGZHI_NIU_EGG, m_role->GetUID(), m_role->GetName(), reward_item_cfg->reward_item.item_id, reward_item_cfg->reward_item.num);
	}

	niu_egg_act->AddTotalNiuEggTimes(times);
	m_activity_info.ra_niu_egg_times += times;

	{
		static Protocol::SCRANiuEggChouResultInfo cmd;
		cmd.reward_req_list_count = reward_count;

		UNSTD_STATIC_CHECK(sizeof(cmd.reward_req_list) == sizeof(reward_seq_list));
		memcpy(cmd.reward_req_list, reward_seq_list, sizeof(cmd.reward_req_list));

		int len = sizeof(cmd) - (Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT - cmd.reward_req_list_count) * sizeof(cmd.reward_req_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&cmd, len);
	}

	this->SendRANiuEggInfo();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::OnRANiuEggFetchReward(int req)
{
	RandActivityChongzhiNiuEgg *niu_egg_act = (RandActivityChongzhiNiuEgg *)RandActivityManager::Instance().GetRandActivityNiuEgg();
	if (NULL == niu_egg_act)
	{
		return;
	}

	const RandActivityNiuEggServerRewardConfig::RANiuEggConfigItem *cur_server_niu_cfg =
		LOGIC_CONFIG->GetRandActivityCfg().GetNiuServerCfgWithServerNiuTimes(m_activity_info.ra_niu_egg_times);
	if (NULL == cur_server_niu_cfg)
	{
		return;
	}

	if (req < 0 || req > cur_server_niu_cfg->req)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_NIUEGG_TIMES_LIMIT);
		return;
	}

	if ((m_activity_info.ra_niu_egg_server_reward_has_fetch_reward_flag & (1 << req)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_NIUEGG_HAS_FATCHED);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityNiuEggServerRewardConfig::RANiuEggConfigItem *cur_niu_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetNiuServerCfgWithReq(req);
	if (NULL == cur_niu_cfg)
	{
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < cur_niu_cfg->vip_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_NIUEGG_VIP_LIMIT);
		return;
	}

	if (m_role->GetKnapsack()->Put(cur_niu_cfg->reward_item, PUT_REASON_RA_CHONGZHI_NIUEGG_REWARD))
	{
		m_activity_info.ra_niu_egg_server_reward_has_fetch_reward_flag |= (1 << req);
		this->SendRANiuEggInfo();

		gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRANiuEggFetchReward user[%d, %s], req[%d], reward[%s]",
			m_role->GetUID(), m_role->GetName(), req, ItemConfigDataLog(&cur_niu_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRaZhenbaogeOperReq(int opera, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ZHENBAOGE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ZHENBAOGE);

	switch (opera)
	{
	case Protocol::RA_ZHENBAOGE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRaZhenbaogeInfo();
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPERA_TYPE_BUY:
	{
		this->OnRaZhenbaogeBuy(param);
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPEAR_TYPE_BUY_ALL:
	{
		this->OnRaZhenbaogeBuyAll();
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPEAR_TYPE_FLUSH:
	{
		this->OnRaZhenbaogeFlush(false, false);
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPEAR_TYPE_RARE_FLUSH:
	{
		this->OnRaZhenbaogeRareFlush();
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPERA_TYPE_FETCH_SERVER_GIFT:
	{
		this->OnRazhenbaogeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRaZhenbaogeInfo()
{
	Protocol::SCRAZhenbaogeInfo scrazbgi;

	RandActivityZhenBaoGe *zhenbaoge_activity = (RandActivityZhenBaoGe *)RandActivityManager::Instance().GetRandActivityZhenBaoGe();
	if (NULL != zhenbaoge_activity)
	{
		memcpy(scrazbgi.zhenbaoge_item_list, m_activity_info.ra_zhenbaoge_item_list, sizeof(scrazbgi.zhenbaoge_item_list));
		scrazbgi.zhenbaoge_refresh_gift_fetch_flag = m_activity_info.ra_zhenbaoge_refresh_gift_fetch_flag;
		scrazbgi.cur_flush_times = m_activity_info.ra_zhenbaoge_refresh_times;
		scrazbgi.reserve_sh = 0;
		scrazbgi.zhenbaoge_next_flush_timetamp = m_activity_info.ra_zhenbaoge_next_free_flush_timestamp;

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scrazbgi, sizeof(scrazbgi));
	}
}

void RoleActivity::OnRaZhenbaogeBuy(int index)
{
	if (index < 0 || index >= RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT)
	{
		return;
	}

	int seq = m_activity_info.ra_zhenbaoge_item_list[index];
	if (seq <= 0)
	{
		m_role->NoticeNum(errornum::EN_ZHENBAOGE_NOT_REFRESH);
		return;
	}

	const RandActivityZhenBaoGeConfig *zhenbaoge_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeCfg(seq);
	if (NULL == zhenbaoge_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(zhenbaoge_cfg->buy_consume_gold, "RoleActivity::OnRaZhenbaogeBuy"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_activity_info.ra_zhenbaoge_item_list[index] = 0;

	bool ret = m_role->GetKnapsack()->Put(zhenbaoge_cfg->reward_item, PUT_REASON_RA_ZHENBAOGE_REWARD);

	this->SendRaZhenbaogeInfo();
	this->OnRaZhenbaogeCheckAllBuyGift();

	LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_ZHENBAOGE, m_role->GetUID(), m_role->GetName(), zhenbaoge_cfg->reward_item.item_id, zhenbaoge_cfg->reward_item.num);

	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaZhenbaogeBuy user[%d, %s] index[%d] seq[%d] item[%s] ret[%d]",
		m_role->GetUID(), m_role->GetName(), index, seq, ItemConfigDataLog(&zhenbaoge_cfg->reward_item, NULL), ret ? 1 : 0);
}

void RoleActivity::OnRaZhenbaogeBuyAll()
{
	int total_consume_gold = 0;
	int count = 0;
	RandActivityZhenBaoGeConfig temp_item_list[RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT];

	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++i)
	{
		if (m_activity_info.ra_zhenbaoge_item_list[i] > 0)
		{
			const RandActivityZhenBaoGeConfig *zhenbaoge_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeCfg(m_activity_info.ra_zhenbaoge_item_list[i]);
			if (NULL == zhenbaoge_cfg)
			{
				return;
			}

			temp_item_list[i] = *zhenbaoge_cfg;
			total_consume_gold += zhenbaoge_cfg->buy_consume_gold;
			++count;
		}
	}

	if (total_consume_gold <= 0)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_HAVE_ALL_BUY);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(total_consume_gold, "RoleActivity::OnRaZhenbaogeBuyAll"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRaZhenbaogeBuyAll user[%d, %s] consume_gold[%d] item[",
		m_role->GetUID(), m_role->GetName(), total_consume_gold);

	for (int index = 0; index < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++index)
	{
		if (temp_item_list[index].seq > 0)
		{
			if (m_role->GetKnapsack()->Put(temp_item_list[index].reward_item, PUT_REASON_RA_ZHENBAOGE_REWARD))
			{
				m_activity_info.ra_zhenbaoge_item_list[index] = 0;
				LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_ZHENBAOGE, m_role->GetUID(), m_role->GetName(), temp_item_list[index].reward_item.item_id, temp_item_list[index].reward_item.num);
				gamelog::g_log_roleactivity.buff_printf("%s", ItemConfigDataLog(&temp_item_list[index].reward_item, NULL));
			}
		}
	}

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	this->OnRaZhenbaogeCheckAllBuyGift();
	this->SendRaZhenbaogeInfo();
}

bool RoleActivity::OnRaZhenbaogeFlush(bool is_free, bool flush_for_rare)
{
	RandActivityZhenBaoGe *zhenbaoge_activity = (RandActivityZhenBaoGe *)RandActivityManager::Instance().GetRandActivityZhenBaoGe();
	if (NULL == zhenbaoge_activity)
	{
		return false;
	}

	int consume_gold = 0;
	bool has_get_rare_item = false;

	if (!is_free)
	{
		consume_gold = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeFlushConsumeGold();
	}

	RandActivityZhenBaoGeConfig temp_result[RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT];

	const int server_chou_times = zhenbaoge_activity->GetServerReflushTimes();

	bool ret = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeRandomResult(m_activity_info.ra_zhenbaoge_add_weight_list,
		RAND_ACTIVITY_ZHENBAOGE_ADD_WEIGHT_COUNT, is_free, temp_result, RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT, server_chou_times);
	if (!ret)
	{
		return false;
	}

	// 消耗
	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRaZhenbaogeFlush"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return false;
	}

	if (is_free)
	{
		const tm *local_time = EngineAdapter::Instance().LocalTime();
		unsigned int interval = 0;

		if (0 == local_time->tm_hour % 2)
		{
			interval = (EngineAdapter::Instance().NextHourInterval(0, 0)) + SECOND_PER_HOUR;
		}
		else
		{
			interval = (EngineAdapter::Instance().NextHourInterval(0, 0));
		}

		m_activity_info.ra_zhenbaoge_next_free_flush_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + interval;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRaZhenbaogeFlush user[%d, %s] is_free[%d] flush_for_rare[%d] consume_gold[%d] item_seq[",
		m_role->GetUID(), m_role->GetName(), is_free, flush_for_rare, consume_gold);

	// 给予
	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++i)
	{
		m_activity_info.ra_zhenbaoge_item_list[i] = (short)temp_result[i].seq;

		if (temp_result[i].is_rare)
		{
			has_get_rare_item = true;

			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_zhenbaoge_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_ZHENBAOGE, temp_result[i].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_roleactivity.buff_printf("(%d)", m_activity_info.ra_zhenbaoge_item_list[i]);
	}

	if (!is_free)
	{
		const RandActivityZhenBaoGeFlushRewardCfg *flush_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenBaoGeFlushReward();
		if (flush_reward_cfg != nullptr)
		{
			m_role->GetKnapsack()->PutOrMail(flush_reward_cfg->reward_item, PUT_REASON_RA_ZHENBAOGE_FLUSH_REWARD);
		}

		// 全服次数
		zhenbaoge_activity->AddServerReflushTimes();

		m_activity_info.ra_zhenbaoge_refresh_times++;
		this->OnRaZhenbaogeAddWeight();
	}

	if (!flush_for_rare)
	{
		this->SendRaZhenbaogeInfo();
	}

	if (!is_free && !flush_for_rare)
	{
		m_role->NoticeNum(errornum::EN_ZHENBAOGE_HAD_REFRESH);
	}

	this->OnRaZhenbaogeCheckResetWeight();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	return (!has_get_rare_item);
}

void RoleActivity::OnRaZhenbaogeRareFlush()
{
	int times = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeAutoFlushTimes();
	int consume_gold = times * LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeFlushConsumeGold();
	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(static_cast<long long>(consume_gold)))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	for (int i = 0; i < times; ++i)
	{
		bool flush_has_rare = this->OnRaZhenbaogeFlush(false, true);
		if (!flush_has_rare)
		{
			break;
		}
	}

	m_role->NoticeNum(errornum::EN_ZHENBAOGE_HAD_REFRESH);
	this->SendRaZhenbaogeInfo();
}

void RoleActivity::OnRazhenbaogeFetchReward(int seq)
{
	const RandActivityZhenBaoGeServerConfig *server_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeServerCfg(seq);
	if (NULL == server_cfg)
	{
		return;
	}

	if ((m_activity_info.ra_zhenbaoge_refresh_gift_fetch_flag & (1 << seq)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_HAVE_FETCH);
		return;
	}

	int cur_times = m_activity_info.ra_zhenbaoge_refresh_times;
	if (cur_times < server_cfg->can_fetch_times)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_TIMES_NOT_ENOUGH);
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < server_cfg->vip_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_VIP_LIMIT);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (m_role->GetKnapsack()->Put(server_cfg->reward_item, PUT_REASON_RA_ZHENBAOGE_REWARD))
	{
		m_activity_info.ra_zhenbaoge_refresh_gift_fetch_flag |= 1 << seq;
		this->SendRaZhenbaogeInfo();

		gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRazhenbaogeFetchReward user[%d, %s] reward_item[%s] flag[%d]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&server_cfg->reward_item, NULL), m_activity_info.ra_zhenbaoge_refresh_gift_fetch_flag);
	}
}

void RoleActivity::OnRaZhenbaogeCheckAllBuyGift()
{
	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++i)
	{
		if (m_activity_info.ra_zhenbaoge_item_list[i] > 0)
		{
			return;
		}
	}

	const ItemConfigData reward_item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeAllBuyReward();

	m_role->GetKnapsack()->PutOrMail(reward_item_cfg, PUT_REASON_RA_ZHENBAOGE_REWARD);
}

void RoleActivity::OnRaZhenbaogeAddWeight()
{
	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ADD_WEIGHT_COUNT; ++i)
	{
		const RandActivityZhenBaoGeAddWeightConfig *add_weight_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaogeAddWeight(i);
		if (NULL == add_weight_cfg)
		{
			continue;
		}

		if (m_activity_info.ra_zhenbaoge_add_weight_list[i].seq == add_weight_cfg->seq)
		{
			m_activity_info.ra_zhenbaoge_add_weight_list[i].weight += add_weight_cfg->add_weight;
		}
	}
}

void RoleActivity::OnRaZhenbaogeCheckResetWeight()
{
	for (int item_index = 0; item_index < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++item_index)
	{
		for (int weight_index = 0; weight_index < RAND_ACTIVITY_ZHENBAOGE_ADD_WEIGHT_COUNT; ++weight_index)
		{
			if (m_activity_info.ra_zhenbaoge_item_list[item_index] == m_activity_info.ra_zhenbaoge_add_weight_list[weight_index].seq)
			{
				m_activity_info.ra_zhenbaoge_add_weight_list[weight_index].weight = 0;
			}
		}
	}
}

void RoleActivity::OnRaMiJingXunBaoOperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MIJINGXUNBAO))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MIJINGXUNBAO);

	switch (opera_type)
	{
	case Protocol::RA_MIJINGXUNBAO_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMiJingXunBaoInfo();
	}
	break;

	case Protocol::RA_MIJINGXUNBAO_OPERA_TYPE_TAO:
	{
		this->OnRAMiJingXunBaoTao(param);
	}
	break;

	case Protocol::RA_MIJINGXUNBAO_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAMiJingXunBaoFetchPersonalReward(param);
	}
	break;

	}
}

void RoleActivity::OnRAMiJingXunBaoTao(int type)
{
	if (type < RA_MIJINGXUNBAO_CHOU_TYPE_1 || type >= RA_MIJINGXUNBAO_CHOU_TYPE_MAX)
	{
		return;
	}

	int consume_gold = 0;
	bool is_free_tao = false;
	int tao_times = 0;

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	RandActivityConfig &randactivity_cfg = LOGIC_CONFIG->GetRandActivityCfg();

	unsigned int cooldown_interval = randactivity_cfg.GetMiJingXunBaoInterval() * SECOND_PER_MIN;							// 淘宝冷却时间

	consume_gold = randactivity_cfg.GetMiJingXunBaoTaoGold(type);
	if (consume_gold <= 0)
	{
		return;
	}

	bool has_item = false;
	ItemID item_id = 0;

	if (RA_MIJINGXUNBAO_CHOU_TYPE_1 == type)                    //获得淘宝花费的金币
	{
		tao_times = 1;

		if (nowtime >= m_activity_info.ra_mijingxunbao_next_free_tao_timestamp)
		{
			is_free_tao = true;
			consume_gold = 0;
		}
	}
	else if (RA_MIJINGXUNBAO_CHOU_TYPE_10 == type)
	{
		tao_times = 10;
	}
	else if (RA_MIJINGXUNBAO_CHOU_TYPE_50 == type)
	{
		tao_times = 50;

		item_id = LOGIC_CONFIG->GetRandActivityCfg().GetMiJingXunBaoTaoItem();
		if (m_role->GetKnapsack()->HasItem(item_id))
		{
			has_item = true;
			consume_gold = 0;
		}
	}
	else
	{
		return;
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int reward_count = tao_times;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, reward_count))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	if (reward_count > Protocol::SC_MiJingXunBaoTao_MAX_TIMES)
	{
		return;
	}

	static RandActivityMiJingXunBaoConfig reward_item_list[Protocol::SC_MiJingXunBaoTao_MAX_TIMES];

	bool ret = randactivity_cfg.GetMiJingXunBaoRandomResult(m_activity_info.ra_mijingxunbao_add_weight_list, randactivity_cfg.GetMiJingXunBaoAutoWeightAddCount(), is_free_tao, reward_item_list, reward_count);
	if (!ret)
	{
		return;
	}

	// 物品
	if (RA_MIJINGXUNBAO_CHOU_TYPE_50 == type)
	{
		if (has_item)
		{
			if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, "RoleActivity::OnRAMiJingXunBaoTao"))
			{
				return;
			}
		}
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRAMiJingXunBaoTao"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//刷新下次免费淘宝时间
	if (is_free_tao)
	{
		m_activity_info.ra_mijingxunbao_next_free_tao_timestamp = nowtime + cooldown_interval;
		m_activity_info.ra_mijingxunbao_role_chou_times += tao_times;
		this->SendRAMiJingXunBaoInfo();

		// 免费单抽绑定
		reward_item_list[0].reward_item.is_bind = true;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAMiJingXunBaoTao user[%d, %s] is_free_tao[%d] consume_gold[%d] type[%d]",
		m_role->GetUID(), m_role->GetName(), (int)is_free_tao, consume_gold, type);

	static Protocol::SCRAMiJingXunBaoTaoResultInfo scramjxbtri;
	scramjxbtri.count = reward_count;

	ChestItemInfo item_list[Protocol::SC_MiJingXunBaoTao_MAX_TIMES];
	int list_num = 0;

	//给予
	for (int i = 0; i < reward_count && i < Protocol::SC_MiJingXunBaoTao_MAX_TIMES; ++i)
	{
		item_list[i].Reset();

		item_list[i].item_id = reward_item_list[i].reward_item.item_id;
		item_list[i].num = reward_item_list[i].reward_item.num;
		item_list[i].is_bind = reward_item_list[i].reward_item.is_bind;

		++list_num;
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, list_num, item_list, "OnRAMiJingXunBaoTao");

	for (int index = 0; index < reward_count && index < Protocol::SC_MiJingXunBaoTao_MAX_TIMES; ++index)
	{
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&reward_item_list[index].reward_item, NULL));

		scramjxbtri.mijingxunbao_tao_seq[index] = reward_item_list[index].seq;
		if (reward_item_list[index].is_rare)
		{
			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_mijingxunbao_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)reward_item_list[index].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	//发送淘宝获得的物品信息
	{
		int send_len = sizeof(scramjxbtri) - sizeof(scramjxbtri.mijingxunbao_tao_seq[0]) * (Protocol::SC_MiJingXunBaoTao_MAX_TIMES - scramjxbtri.count);
		if (send_len > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbtri, send_len);
		}
	}

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::OnRAMiJingXunBaoFetchPersonalReward(int seq)
{
	const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityMiJingXunBaoPersonalRewardCfg(seq, m_activity_info.ra_mijingxunbao_role_chou_times);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_mijingxunbao_personal_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_mijingxunbao_personal_reward_flag |= 1 << seq;

	m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_MIJINGXUNBAO_REWARD);

	this->SendRAMiJingXunBaoInfo();

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAMiJingXunBaoFetchPersonalReward user[%d, %s] reward_flag[%d] reward_item_id[%d] reward_item_num[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_mijingxunbao_personal_reward_flag, reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
}

void RoleActivity::SendRAMiJingXunBaoInfo()
{
	Protocol::SCRAMiJingXunBaoInfo scramjxbi;
	scramjxbi.ra_mijingxunbao_next_free_tao_timestamp = m_activity_info.ra_mijingxunbao_next_free_tao_timestamp;
	scramjxbi.chou_times = m_activity_info.ra_mijingxunbao_role_chou_times;
	scramjxbi.reward_flag = m_activity_info.ra_mijingxunbao_personal_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbi, sizeof(scramjxbi));
}

void RoleActivity::OnRaJiSuChongZhanGiveReward(const int charge_value)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_JISUCHPONGZHAN))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_JISUCHPONGZHAN);

	const RandActivityJiSuChongZhanConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetJiSuChongZhanRewardCfg(charge_value);
	if (NULL == reward_cfg)
	{
		return;
	}

	static MailContentParam contentparam;
	contentparam.Reset();

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
	if (NULL != reward_item_base)
	{
		contentparam.item_list[0].item_id = reward_cfg->reward_item.item_id;
		contentparam.item_list[0].num = reward_cfg->reward_item.num;
		contentparam.item_list[0].is_bind = (reward_cfg->reward_item.is_bind) ? 1 : 0;
		contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
	}

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_jisuchongzhan_reward_content, charge_value);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRaJiSuChongZhanGiveReward::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&reward_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRAChongzhiMoneyTreeOperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MONEY_TREE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MONEY_TREE);

	switch (opera_type)
	{
	case Protocol::RA_MONEY_TREE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRaMoneyTreeInfo();
	}
	break;

	case Protocol::RA_MONEY_TREE_OPERA_TYPE_CHOU:
	{
		this->OnRaMoneyTreeChou(param);
	}
	break;

	case Protocol::RA_MONEY_TREE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRaMoneyTreeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRaMoneyTreeInfo()
{
	RandActivityMoneyTree *money_tree_act = (RandActivityMoneyTree *)RandActivityManager::Instance().GetRandActivityMoneyTree();
	if (NULL == money_tree_act)
	{
		return;
	}

	Protocol::SCRAMoneyTreeInfo ramti;
	ramti.server_reward_has_fetch_reward_flag = m_activity_info.ra_money_tree_server_reward_has_fetch_reward_flag;
	ramti.money_tree_total_times = m_activity_info.ra_money_tree_total_times;
	ramti.money_tree_free_timestamp = m_activity_info.ra_money_tree_free_timestamp;
	ramti.server_total_pool_gold = money_tree_act->GetServerTotalPoolGold();

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ramti, sizeof(ramti));
}

void RoleActivity::OnRaMoneyTreeChou(int times)
{
	if (times <= 0 || times > Protocol::SC_RA_MONEYTREE_CHOU_MAX_COUNT_LIMIT)
	{
		return;
	}

	int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeNeedGold() * times;
	if (need_gold <= 0)
	{
		return;
	}

	RandActivityMoneyTree *money_tree_act = (RandActivityMoneyTree *)RandActivityManager::Instance().GetRandActivityMoneyTree();
	if (NULL == money_tree_act)
	{
		return;
	}

	bool is_free = false;
	if (1 == times)
	{
		int free_times = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeFreeTimes();
		if (m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_MONEY_TREE_COUNT, free_times))
		{
			int free_interval = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeFreeInterval();
			if (static_cast<unsigned int>(EngineAdapter::Instance().Time()) >= m_activity_info.ra_money_tree_free_timestamp + free_interval)
			{
				m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_MONEY_TREE_COUNT);
				need_gold = 0;
				is_free = true;
				m_activity_info.ra_money_tree_free_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
			}
		}
	}

	bool is_use_item = false;
	if (times == 10)
	{
		ItemID need_item = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeConsumeItem();
		if (m_role->GetKnapsack()->HasItem(need_item))
		{
			is_use_item = true;
			need_gold = 0;
		}
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(times))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 检查消耗
	if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRaMoneyTreeChou user[%d, %s], times[%d], need_gold[%d], reward[",
		m_role->GetUID(), m_role->GetName(), times, need_gold);

	static RandActivityMoneyTreeRewardConfig reward_list[Protocol::SC_RA_MONEYTREE_CHOU_MAX_COUNT_LIMIT];

	bool has_got_pool_gold = false;

	int server_chou_times = money_tree_act->GetServerTotalRockMoneyTreeTimes();

	for (int i = 0; i < times; ++i)
	{
		// 保底奖励配置优先
		const RandActivityMoneyTreeRewardConfig *money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeBaodiRewardCfg(server_chou_times);
		if (NULL != money_tree_cfg)
		{
			money_tree_act->ClearRockMoneyTreeTimes();
		}
		else
		{
			if (has_got_pool_gold || is_free)
			{
				money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomMoneyTreeItemRewardCfg();
			}
			else
			{
				money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomMoneyTreeRewardCfg();
			}
		}

		if (NULL == money_tree_cfg)
		{
			gamelog::g_log_roleactivity.clear_buff();
			return;
		}

		if (money_tree_cfg->prize_pool_percent > 0)
		{
			has_got_pool_gold = true;
		}

		reward_list[i] = *money_tree_cfg;

		++server_chou_times;

		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&money_tree_cfg->reward_item, NULL));
	}

	static Protocol::SCRAMoneyTreeChouResultInfo ramtcri;
	ramtcri.reward_req_list_count = times;

	// 消耗
	if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnRaMoneyTreeChou"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (is_use_item)
	{
		if (!m_role->GetKnapsack()->ConsumeItem(LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeConsumeItem(), 1, "RoleActivity::OnRaMoneyTreeChou"))
		{
			return;
		}
	}

	// 给予
	int put_into_pool_gold = times * LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeIntoGold();

	for (int i = 0; i < times; ++i)
	{
		int reward_gold = 0;
		if (reward_list[i].prize_pool_percent > 0)
		{
			reward_gold = money_tree_act->GetServerTotalPoolGold() * reward_list[i].prize_pool_percent / 100;

			money_tree_act->DecTotalPoolGold(reward_gold);
			m_role->GetKnapsack()->GetMoney()->AddGold(reward_gold, "RoleActivity::OnRaMoneyTreeChou");
		}
		else
		{
			m_role->GetKnapsack()->Put(reward_list[i].reward_item, PUT_REASON_RA_MONEY_TREE_REWARD);
		}

		ramtcri.reward_req_list[i] = static_cast<char>(reward_list[i].seq);

		if (reward_list[i].is_broadcast) // 配置了需要发传闻
		{
			// 传闻
			int length = 0;

			if (reward_list[i].prize_pool_percent > 0)	// 元宝
			{
				length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_money_tree_reward_content_gold,
					m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_MONEY_TREE, (money_tree_act->GetServerTotalPoolGold() * reward_list[i].prize_pool_percent / 100));
			}
			else	// 道具
			{
				length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_money_tree_reward_content_item,
					m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_MONEY_TREE, reward_list[i].reward_item.item_id);
			}

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_roleactivity.buff_printf("(%s) (gold: %d), ", ItemConfigDataLog(&reward_list[i].reward_item, NULL), reward_gold);

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_MONEY_TREE, m_role->GetUID(), m_role->GetName(), reward_list[i].reward_item.item_id, reward_list[i].reward_item.num);
	}

	int len = sizeof(ramtcri) - (Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT - ramtcri.reward_req_list_count) * sizeof(ramtcri.reward_req_list[0]);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&ramtcri, len);

	m_activity_info.ra_money_tree_total_times += times;
	if (need_gold > 0)
	{
		money_tree_act->AddTotalPoolGold(put_into_pool_gold);
		money_tree_act->AddTotalTotalMoneyTreeTimes(times);
	}

	this->SendRaMoneyTreeInfo();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::OnRaMoneyTreeFetchReward(int seq)
{
	RandActivityMoneyTree *money_tree_act = (RandActivityMoneyTree *)RandActivityManager::Instance().GetRandActivityMoneyTree();
	if (NULL == money_tree_act)
	{
		return;
	}

	const RandActivityMoneyTreeServerRewardConfig *cur_server_money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTreeServerCfgWithServerMoneyTreeTimes(m_activity_info.ra_money_tree_total_times);
	if (NULL == cur_server_money_tree_cfg)
	{
		return;
	}

	if (seq > cur_server_money_tree_cfg->seq)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_MONEYTREE_TIMES_LIMIT);
		return;
	}

	if ((m_activity_info.ra_money_tree_server_reward_has_fetch_reward_flag & (1 << seq)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_MONEYTREE_HAS_FATCHED);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityMoneyTreeServerRewardConfig *cur_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTreeServerCfgWithReq(seq);
	if (NULL == cur_tree_cfg)
	{
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < cur_tree_cfg->vip_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_MONEYTREE_VIP_LIMIT);
		return;
	}

	if (m_role->GetKnapsack()->Put(cur_tree_cfg->reward_item, PUT_REASON_RA_MONEY_TREE_REWARD))
	{
		m_activity_info.ra_money_tree_server_reward_has_fetch_reward_flag |= (1 << seq);
		this->SendRaMoneyTreeInfo();

		gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaMoneyTreeFetchReward user[%d, %s], req[%d], reward[%s]",
			m_role->GetUID(), m_role->GetName(), seq, ItemConfigDataLog(&cur_tree_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRADailyLoveChongzhi(const int charge_value)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAILY_LOVE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAILY_LOVE);

	if (0 == m_activity_info.ra_daily_love_daily_first_flag)
	{
		return;
	}

	const RandActivityDailyLoveConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetDailyLoveRewardPrecent();
	if (nullptr == reward_cfg)
	{
		return;
	}

	m_activity_info.ra_daily_love_daily_first_flag = 0;

	static MailContentParam contentparam; contentparam.Reset();

	contentparam.gold = charge_value * reward_cfg->reward_gold_per / 100;

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_daily_love_reward_content, charge_value, contentparam.gold);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRADailyLoveChongzhi::user[%d, %s],charge_value[%d] charge_reward_gold[%d]",
			m_role->GetUID(), m_role->GetName(), charge_value, contentparam.gold);
	}


}

void RoleActivity::OnRAKingDrawOperaReq(int opera_type, int param1, int param2)	// param1是level，param2是times或翻牌下标
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_KING_DRAW))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_KING_DRAW);

	switch (opera_type)
	{
	case Protocol::RA_KING_DRAW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendKingDrawInfo();
	}
	break;

	case Protocol::RA_KING_DRAW_OPERA_TYPE_PLAY_ONCE:
	{
		this->OnKingDrawPlayOnce(param1, param2);
	}
	break;

	case Protocol::RA_KING_DRAW_OPERA_TYPE_PLAY_TIMES:
	{
		this->OnKingDrawPlayTimes(param1, param2);
	}
	break;

	case Protocol::RA_KING_DRAW_OPERA_TYPE_REFRESH_CARD:
	{
		this->OnKingDrawRefreshCard(param1);
	}
	break;

	case Protocol::RA_KING_DRAW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnKingDrawFetchReward(param1, param2);
	}
	break;
	}
}

void RoleActivity::SendKingDrawInfo()
{
	static Protocol::SCRAKingDrawInfo kdi;

	memcpy(kdi.draw_times, m_activity_info.ra_kingdraw_draw_times, sizeof(kdi.draw_times));
	kdi.return_reward_flag = m_activity_info.ra_kingdraw_reward_flag;
	UNSTD_STATIC_CHECK(sizeof(kdi.card_list) == sizeof(m_activity_info.ra_kingdraw_card_list));
	memcpy(kdi.card_list, m_activity_info.ra_kingdraw_card_list, sizeof(kdi.card_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&kdi, sizeof(kdi));
}

void RoleActivity::OnKingDrawPlayOnce(int level, int index)
{
	if (level < 0 || level >= RA_KING_DRAW_LEVEL_COUNT || index < 0 || index >= RA_KING_DRAW_MAX_SHOWED_COUNT) // index 是翻牌下标，范围：[0, 8]
	{
		return;
	}

	// 判断该index是否已翻牌，-1代表未翻牌
	if (m_activity_info.ra_kingdraw_card_list[level].reward_list[index] != -1)
	{
		return;
	}

	RandActivityKingDraw *king_draw_act = (RandActivityKingDraw *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_KING_DRAW);
	if (NULL == king_draw_act)
	{
		return;
	}

	// 获得翻牌所需的元宝和随机奖励
	int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawPlayOnceGold(level);

	// 保底奖励优先
	const int server_chou_times = king_draw_act->GetServerChouTimes();
	const RandActivityKingDrawRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawBaodiRewardCfg(level, server_chou_times);
	if (NULL != reward_cfg)
	{
		king_draw_act->ClearServerChouTimes();
	}
	else
	{
		reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawRandomRewardCfg(level, m_activity_info.ra_kingdraw_self_weight_list[level]);
	}

	if (NULL == reward_cfg || need_gold <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, 1))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnKingDrawPlayOnce");

	// 修改翻牌的下标
	m_activity_info.ra_kingdraw_card_list[level].reward_list[index] = reward_cfg->seq;

	// 发奖励
	ChestItemInfo reward_item[MODE_1_COUNT];
	for (int i = 0; i < MODE_1_COUNT; ++i)
	{
		reward_item[i].Reset();
		{
			reward_item[i].item_id = reward_cfg->reward_item.item_id;
			reward_item[i].num = reward_cfg->reward_item.num;
			reward_item[i].is_bind = reward_cfg->reward_item.is_bind;
		}
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, 1, reward_item, "OnKingDraw");

	// 修改玩家的自增权重
	{
		bool is_reset = false;
		for (int i = 0; i < RA_KING_DRAW_MAX_SELF_WEIGTH_COUNT; ++i)
		{
			if (reward_cfg->seq == m_activity_info.ra_kingdraw_self_weight_list[level][i].seq)
			{
				is_reset = true;
			}
		}

		if (is_reset)
		{
			this->KingDrawResetWeight(level);
		}
		else
		{
			this->KingDrawAddWeight(level);
		}
	}

	// 发传闻
	if (reward_cfg->is_rare)
	{
		int length = 0;

		length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_king_draw_reward_content,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)reward_cfg->reward_item.item_id);

		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	// 全服次数
	king_draw_act->AddServerChouTimes(1);

	++m_activity_info.ra_kingdraw_draw_times[level];
	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnKingDrawPlayOnce user[%d, %s], reward_seq[%d], level[%d], reward[%s]",
		m_role->GetUID(), m_role->GetName(), reward_cfg->seq, level, ItemConfigDataLog(&reward_cfg->reward_item, NULL));

	this->SendKingDrawInfo();

	LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_KING_DRAW, m_role->GetUID(), m_role->GetName(), reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
}

void RoleActivity::OnKingDrawPlayTimes(int level, int times)
{
	if (times < 2 || times > RA_KING_DRAW_MAX_REWARD_COUNT || level < 0 || level >= RA_KING_DRAW_LEVEL_COUNT)	// 一次的另有协议
	{
		return;
	}

	RandActivityKingDraw *king_draw_act = (RandActivityKingDraw *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_KING_DRAW);
	if (NULL == king_draw_act)
	{
		return;
	}

	static Protocol::SCRAKingDrawMultiReward kdmr;
	kdmr.reward_count = 0;

	static ChestItemInfo chest_shop_reward_item[RA_KING_DRAW_MAX_REWARD_COUNT];
	//static 变量一定要清理
	memset(chest_shop_reward_item, 0, sizeof(chest_shop_reward_item));

	// 查看宝物仓库是否还有空位
	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, times))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	// 3层30抽，可用道具
	bool is_use_item = false;
	if (times == RA_KING_DRAW_MAX_REWARD_COUNT && level == RA_KING_DRAW_LEVEL_COUNT - 1)
	{
		if (m_role->GetKnapsack()->HasItem(LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawConsumeItem()))
		{
			is_use_item = true;
		}
	}

	gamelog::g_log_rand_activity.buff_printf("RoleActivity::onKingDrawPlayTimes user[%d, %s], play level[%d], times[%d], is_use_item[%d], rewards: ",
		m_role->GetUID(), m_role->GetName(), level, times, is_use_item);

	bool is_first_use = true;

	int server_chou_times = king_draw_act->GetServerChouTimes();

	int reward_count = 0;
	for (int index = 0; index < times; ++index)
	{
		// 获得翻牌所需的元宝和随机奖励
		int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawPlayOnceGold(level);

		const RandActivityKingDrawRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawBaodiRewardCfg(level, server_chou_times);
		if (NULL != reward_cfg)
		{
			king_draw_act->ClearServerChouTimes();
		}
		else
		{
			reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawRandomRewardCfg(level, m_activity_info.ra_kingdraw_self_weight_list[level]);
		}

		if (NULL == reward_cfg || need_gold <= 0)
		{
			continue;
		}

		if (!is_use_item)
		{
			if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				break;
			}

			m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnKingDrawPlayTimes");
		}
		else if (is_first_use)
		{
			is_first_use = false;

			if (!m_role->GetKnapsack()->ConsumeItem(LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawConsumeItem(), 1, "RoleActivity::OnKingDrawPlayTimes"))
			{
				is_use_item = false;
				continue;
			}
		}

		// 发奖励
		{
			chest_shop_reward_item[index].item_id = reward_cfg->reward_item.item_id;
			chest_shop_reward_item[index].num = reward_cfg->reward_item.num;
			chest_shop_reward_item[index].is_bind = reward_cfg->reward_item.is_bind;
		}

		if (is_use_item)
		{
			chest_shop_reward_item[reward_count].is_bind = true;
		}
		++reward_count;

		if (kdmr.reward_count < RA_KING_DRAW_MAX_REWARD_COUNT)	// 判断是否越界
		{
			kdmr.reward_seq_list[kdmr.reward_count++] = reward_cfg->seq;
		}

		// 修改玩家的自增权重
		{
			bool is_reset = false;
			for (int i = 0; i < RA_KING_DRAW_MAX_SELF_WEIGTH_COUNT; ++i)
			{
				if (reward_cfg->seq == m_activity_info.ra_kingdraw_self_weight_list[level][i].seq)
				{
					is_reset = true;
				}
			}

			if (is_reset)
			{
				this->KingDrawResetWeight(level);
			}
			else
			{
				this->KingDrawAddWeight(level);
			}
		}

		++server_chou_times;

		// 发传闻
		if (reward_cfg->is_rare)
		{
			int length = 0;

			length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_king_draw_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)reward_cfg->reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_rand_activity.buff_printf("(reward_seq[%d] reward[%s])", reward_cfg->seq, ItemConfigDataLog(&reward_cfg->reward_item, NULL));

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_KING_DRAW, m_role->GetUID(), m_role->GetName(), reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
	}

	// 抽奖结果先下发再onbuyitemlist
	{
		static Protocol::SCChestShopItemListPerBuy per_buy_list;

		per_buy_list.shop_type = CHEST_SHOP_TYPE_EQUIP;
		per_buy_list.mode = 0;
		per_buy_list.count = times;
		memcpy(per_buy_list.item_list, chest_shop_reward_item, sizeof(chest_shop_reward_item));

		int length = sizeof(per_buy_list) - sizeof(per_buy_list.item_list) + sizeof(ChestItemInfo) * per_buy_list.count;
		if (length > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&per_buy_list, length);
		}
	}

	//全服次数
	king_draw_act->AddServerChouTimes(times);

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, reward_count, chest_shop_reward_item, "OnKingDraw");
	m_activity_info.ra_kingdraw_draw_times[level] += times;

	gamelog::g_log_rand_activity.commit_buff(LL_INFO);

	if (kdmr.reward_count > 0)
	{
		kdmr.is_use_item = (int)is_use_item;
		int send_len = sizeof(kdmr) - (RA_KING_DRAW_MAX_REWARD_COUNT - kdmr.reward_count) * sizeof(kdmr.reward_seq_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&kdmr, send_len);
	}

	this->SendKingDrawInfo();
}

void RoleActivity::OnKingDrawRefreshCard(int level)
{
	if (level < 0 || level >= RA_KING_DRAW_LEVEL_COUNT)
	{
		return;
	}

	m_activity_info.ra_kingdraw_card_list[level].Reset();	// 刷新当前level的牌

	this->SendKingDrawInfo();
}

void RoleActivity::OnKingDrawFetchReward(int level, int seq)
{
	if (level < 0 || level >= RA_KING_DRAW_LEVEL_COUNT)
	{
		return;
	}

	int cfg_count = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawReturnRewardCfgCount(level);
	if (cfg_count <= 0 || seq < 0 || seq >= cfg_count || seq >= RandActivityKingDrawReturnRewardCfg::KING_DRAW_RETURN_REWARD_COUNT_PER_STAGE)
	{
		return;
	}

	const RandActivityKingDrawReturnRewardStageCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawReturnRewardCfg(level, seq);
	if (NULL != cfg)
	{
		if (static_cast<int>(m_activity_info.ra_kingdraw_draw_times[level]) < cfg->draw_times)
		{
			return;
		}

		if (0 != (m_activity_info.ra_kingdraw_reward_flag & (1 << (seq + level * RandActivityKingDrawReturnRewardCfg::KING_DRAW_RETURN_REWARD_COUNT_PER_STAGE))))
		{
			return;
		}

		m_activity_info.ra_kingdraw_reward_flag |= (1 << (seq + level * RandActivityKingDrawReturnRewardCfg::KING_DRAW_RETURN_REWARD_COUNT_PER_STAGE));
		m_role->GetKnapsack()->PutOrMail(cfg->reward_item, PUT_REASON_KING_DRAW_RETURN_REWARD);

		this->SendKingDrawInfo();

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_KING_DRAW, m_role->GetUID(), m_role->GetName(), cfg->reward_item.item_id, cfg->reward_item.num);
	}
}

void RoleActivity::KingDrawAddWeight(int level)
{
	if (level < 0 || level >= RA_KING_DRAW_LEVEL_COUNT)
	{
		return;
	}

	int self_weigth_cfg_count = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawSelfWeigthCfgCount(level);

	for (int seq = 0; seq < RA_KING_DRAW_MAX_SELF_WEIGTH_COUNT && seq < self_weigth_cfg_count; ++seq)
	{
		const RandActivitySelfWeightConfig * weight_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawSelfWeightCfg(level, seq);
		if (NULL != weight_cfg)
		{
			m_activity_info.ra_kingdraw_self_weight_list[level][seq].auto_weight_add += weight_cfg->auto_add_weight;
		}
	}
}

void RoleActivity::KingDrawResetWeight(int level)
{
	if (level < 0 || level >= RA_KING_DRAW_LEVEL_COUNT)
	{
		return;
	}

	int self_weight_cfg_count = LOGIC_CONFIG->GetRandActivityCfg().GetKingDrawSelfWeigthCfgCount(level);

	for (int seq = 0; seq < self_weight_cfg_count && seq < RA_KING_DRAW_MAX_SELF_WEIGTH_COUNT; ++seq)
	{
		m_activity_info.ra_kingdraw_self_weight_list[level][seq].auto_weight_add = 0;
	}
}

void RoleActivity::OnRATotalCharge3CheckChongzhi(int chongzhi)
{
	if (chongzhi <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_3))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_3);

	m_activity_info.ra_total_charge_3_cur_total_charge += chongzhi;

	this->RACheckTotalCharge3RewardCheck();

	this->OnSendTotalCharge3Info();
}

void RoleActivity::OnSendTotalCharge3Info()
{
	static Protocol::SCRATotalCharge3Info tci;
	tci.cur_total_charge = m_activity_info.ra_total_charge_3_cur_total_charge;
	tci.cur_total_charge_has_fetch_flag = m_activity_info.ra_total_charge_3_cur_has_fetch_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tci, sizeof(tci));
}

void RoleActivity::OnPassiveUseSpecialAppearanceCard()
{
	if (!RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK);

	++m_activity_info.ra_special_appearance_card_passive_use_times;

	RandActivitySpecialAppearancePassiveRank *app_rank_activity = (RandActivitySpecialAppearancePassiveRank*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK);
	if (NULL != app_rank_activity)
	{
		app_rank_activity->UpdateRankUser(m_role, m_activity_info.ra_special_appearance_card_passive_use_times);
	}
}

void RoleActivity::OnUseSpecialAppearanceCard()
{
	if (!RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_RANK))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_RANK);

	++m_activity_info.ra_special_appearance_card_use_times;

	RandActivitySpecialAppearanceRank *app_rank_activity = (RandActivitySpecialAppearanceRank*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_RANK);
	if (NULL != app_rank_activity)
	{
		app_rank_activity->UpdateRankUser(m_role, m_activity_info.ra_special_appearance_card_use_times);
	}
}

void RoleActivity::SendRASpecialAppearanceInfo()
{
	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_RANK);

	if (!RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_RANK))
	{
		return;
	}

	RandActivitySpecialAppearanceRank *app_rank_activity = (RandActivitySpecialAppearanceRank*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_RANK);
	if (NULL != app_rank_activity)
	{
		Protocol::SCRASpecialAppearanceInfo rasai;
		rasai.role_change_times = m_activity_info.ra_special_appearance_card_use_times;
		rasai.rank_count = app_rank_activity->GetRankList(rasai.rank_list);

		int send_len = sizeof(rasai) - (RA_SPECIAL_APPEARANCE_RANK_MAX_COUNT - rasai.rank_count) * sizeof(rasai.rank_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&rasai, send_len);
	}
}

void RoleActivity::RACheckSpecialAppearacePassiveJoinReward()
{
	if (m_activity_info.ra_special_appearance_card_passive_use_times <= 0)
	{
		return;
	}

	if (m_activity_info.ra_special_appearance_passive_has_got_join_reward > 0)
	{
		return;
	}

	const ItemConfigData &join_reward = LOGIC_CONFIG->GetRandActivityCfg().GetAppearacePassiveRankJoinReward();
	const ItemBase *item_base = ITEMPOOL->GetItem(join_reward.item_id);
	if (NULL != item_base)
	{
		static MailContentParam contentparam; contentparam.Reset();
		contentparam.item_list[0].item_id = join_reward.item_id;
		contentparam.item_list[0].num = join_reward.num;
		contentparam.item_list[0].is_bind = join_reward.is_bind;
		contentparam.item_list[0].invalid_time = item_base->CalInvalidTime();

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_appearace_passive_rank_join_reward_content);
		if (length > 0)
		{
			m_activity_info.ra_special_appearance_passive_has_got_join_reward = 1;
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::RACheckSpecialAppearacePassiveJoinReward user %d %s, change_num %d, reward %s,",
				UidToInt(m_role->GetUserId()), m_role->GetName(), m_activity_info.ra_special_appearance_card_passive_use_times, ItemConfigDataLog(&join_reward, NULL));
		}
	}
}

void RoleActivity::RACheckSpecialAppearaceJoinReward()
{
	if (m_activity_info.ra_special_appearance_card_use_times <= 0)
	{
		return;
	}

	if (m_activity_info.ra_special_appearance_has_got_join_reward > 0)
	{
		return;
	}

	const ItemConfigData &join_reward = LOGIC_CONFIG->GetRandActivityCfg().GetAppearaceRankJoinReward();
	const ItemBase *item_base = ITEMPOOL->GetItem(join_reward.item_id);
	if (NULL != item_base)
	{
		static MailContentParam contentparam; contentparam.Reset();
		contentparam.item_list[0].item_id = join_reward.item_id;
		contentparam.item_list[0].num = join_reward.num;
		contentparam.item_list[0].is_bind = join_reward.is_bind;
		contentparam.item_list[0].invalid_time = item_base->CalInvalidTime();

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_appearace_rank_join_reward_content);
		if (length > 0)
		{
			m_activity_info.ra_special_appearance_has_got_join_reward = 1;
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::RACheckSpecialAppearaceJoinReward user %d %s, change_num %d, reward %s,",
				UidToInt(m_role->GetUserId()), m_role->GetName(), m_activity_info.ra_special_appearance_card_use_times, ItemConfigDataLog(&join_reward, NULL));
		}
	}
}

void RoleActivity::SendRASpecialAppearancePassiveInfo()
{
	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK);

	if (!RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK))
	{
		return;
	}

	RandActivitySpecialAppearancePassiveRank *app_rank_activity = (RandActivitySpecialAppearancePassiveRank *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK);
	if (NULL != app_rank_activity)
	{
		Protocol::SCRASpecialAppearancePassiveInfo rasai;
		rasai.role_change_times = m_activity_info.ra_special_appearance_card_passive_use_times;
		rasai.rank_count = app_rank_activity->GetRankList(rasai.rank_list);

		int send_len = sizeof(rasai) - (RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT - rasai.rank_count) * sizeof(rasai.rank_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&rasai, send_len);
	}
}

void RoleActivity::OnKillAnyMonster(UInt16 monster_id)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ANY_MONSTER_DROP)
		&& !ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ANY_MONSTER_DROP2)
		&& !ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NATIONAL_DAY))
	{
		return;
	}

	unsigned int now_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int next_drop_time = m_activity_info.ra_any_monster_drop_last_timestamp + LOGIC_CONFIG->GetRandActivityCfg().GetAnyMonsterDropLimitDropTime();

	if (now_time < next_drop_time)
	{
		return;
	}

	DROPPOOL->DropHelper(LOGIC_CONFIG->GetRandActivityCfg().GetAnyMonsterDropID(), m_role->GetScene(), m_role->GetPos(), m_role->GetUserId(), m_role->GetProf(), monster_id, false, false, NULL);

	m_activity_info.ra_any_monster_drop_last_timestamp = now_time;
}

bool RoleActivity::OnUseAnyMonsterDropActivityItem(ItemID item_id, int num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ANY_MONSTER_DROP)
		&& !ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ANY_MONSTER_DROP2))
	{
		m_role->NoticeNum(errornum::EN_RA_MONSTER_DROP_ITEM_USE_LIMIT);
		return false;
	}

	const RandActivityAnyMonsterDropConfig *drop_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetAndyMonsterDropCfg(item_id);
	if (NULL == drop_cfg)
	{
		return false;
	}

	int day_limit_rate = LOGIC_CONFIG->GetRandActivityCfg().GetAnyMonsterDropDayLimitRate();
	if (m_activity_info.ra_any_monster_drop_today_add_rate >= day_limit_rate)
	{
		m_role->NoticeNum(errornum::EN_RA_MONSTER_DROP_ITEM_USE_TIMES_LIMIT);
		return false;
	}

	m_activity_info.ra_any_monster_drop_today_add_rate += (drop_cfg->add_attr_rate * num);
	m_activity_info.ra_any_monster_drop_total_add_rate += (drop_cfg->add_attr_rate * num);

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_RAND_ACTIVITY);

	return true;
}

void RoleActivity::RACheckTotalCharge4RewardCheck()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_4))
	{
		return;
	}

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_4), EngineAdapter::Instance().Time());
	int count = LOGIC_CONFIG->GetRandActivityCfg().GetTotalCharge4CfgCount(day_index);

	for (int i = 0; i < count; ++i)
	{
		const RandActivityTotalCharge4Cfg::ConfigItem *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalCharge4Cfg(day_index, i);
		if (NULL == cfg)
		{
			continue;
		}

		if (m_activity_info.ra_total_charge_4_cur_total_charge < cfg->need_chongzhi_num)
		{
			continue;
		}

		if (0 != (m_activity_info.ra_total_charge_4_cur_has_fetch_flag & (1 << cfg->seq)))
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

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge4_reward_content, cfg->need_chongzhi_num);
		if (length > 0)
		{
			// 消耗
			m_activity_info.ra_total_charge_4_cur_has_fetch_flag |= (1 << cfg->seq);

			// 给予
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::RACheckTotalCharge4RewardCheck user[%d, %s] chongzhi_num[%d], reward_flag[%d], reward_item_1[%s] reward_item_2[%s] reward_item_3[%s]",
				m_role->GetUID(), m_role->GetName(), cfg->need_chongzhi_num, m_activity_info.ra_total_charge_4_cur_has_fetch_flag, ItemConfigDataLog(&cfg->reward_item[0], NULL),
				ItemConfigDataLog(&cfg->reward_item[1], NULL), ItemConfigDataLog(&cfg->reward_item[2], NULL));
		}
	}
}

void RoleActivity::OnRATotalCharge4CheckChongzhi(int chongzhi)
{
	if (chongzhi <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_4))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_4);

	m_activity_info.ra_total_charge_4_cur_total_charge += chongzhi;

	this->RACheckTotalCharge4RewardCheck();

	this->OnSendTotalCharge4Info();
}

void RoleActivity::OnSendTotalCharge4Info()
{
	static Protocol::SCRATotalCharge4Info tci;
	tci.cur_total_charge = m_activity_info.ra_total_charge_4_cur_total_charge;
	tci.cur_total_charge_has_fetch_flag = m_activity_info.ra_total_charge_4_cur_has_fetch_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tci, sizeof(tci));
}

void RoleActivity::OnRAMineOperaReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MINE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MINE);

	switch (opera_type)
	{
	case Protocol::RA_MINE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMineAllInfo();
	}
	break;

	case Protocol::RA_MINE_OPERA_REFRESH:
	{
		if (param1 > 0 && param2 > 0)
		{
			int is_get_target = 0;

			for (int i = 0; i < param2 && i < 100; ++i)
			{
				bool ret = this->OnRAMineRefresh(true, param1, &is_get_target);
				if (!ret || is_get_target > 0)
				{
					m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_MINE_REFRESH, 0);
					return;
				}
			}

			if (param2 > 0)
			{
				m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_MINE_REFRESH, 1);
			}
		}
		else
		{
			this->OnRAMineRefresh();
		}
	}
	break;

	case Protocol::RA_MINE_OPERA_GATHER:
	{
		this->OnRAGatherMine(param1);
	}
	break;

	case Protocol::RA_MINE_OPERA_FETCH_SERVER_REWARD:
	{
		this->OnRAMineFetchReward(param1);
	}
	break;

	case Protocol::RA_MINE_OPERA_EXCHANGE_REWARD:
	{
		this->OnRAMineExchangeReward(param1);
	}
	break;
	}
}

void RoleActivity::SendRAMineAllInfo()
{
	static Protocol::SCRAMineAllInfo mai;
	RandActivityMine *mine_activity = (RandActivityMine*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MINE);
	if (NULL == mine_activity)
	{
		return;
	}

	mai.total_refresh_times = mine_activity->GetTotalRefreshTimes();
	mai.role_refresh_times = m_activity_info.ra_mine_role_refresh_times;
	mai.free_gather_times = m_activity_info.ra_mine_free_gather_times;
	mai.next_refresh_time = m_activity_info.ra_mine_next_refresh_time;
	mai.cur_reward_fetch_flag = m_activity_info.ra_mine_cur_reward_fetch_flag;
	mai.reward_begin_index = mine_activity->GetRewardBeginIndex();
	mai.reward_end_index = mine_activity->GetRewardEndIndex();
	memcpy(mai.gather_count_list, m_activity_info.ra_mine_gather_count_list, sizeof(mai.gather_count_list));
	memcpy(mai.mine_cur_type_list, m_activity_info.ra_mine_type_list, sizeof(mai.mine_cur_type_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&mai, sizeof(mai));
}

bool RoleActivity::OnRAMineRefresh(bool is_use_gold, int target_seq, int *is_get_target)
{
	if (is_use_gold)
	{
		// 检查
		if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(LOGIC_CONFIG->GetRandActivityCfg().GetMineRefreshGold()))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
	}
	else
	{
		if (EngineAdapter::Instance().Time() < m_activity_info.ra_mine_next_refresh_time)
		{
			return false;
		}
	}

	RandActivityMine *mine_act = (RandActivityMine *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MINE);
	if (nullptr == mine_act)
	{
		return false;
	}

	const int server_chou_times = mine_act->GetTotalRefreshTimes();

	// 获取
	memset(m_activity_info.ra_mine_type_list, 0, sizeof(m_activity_info.ra_mine_type_list));
	int mine_refresh_count = LOGIC_CONFIG->GetRandActivityCfg().GetMineRefreshCount();

	if (!LOGIC_CONFIG->GetRandActivityCfg().GetMineRefreshResult(m_activity_info.ra_mine_type_list, mine_refresh_count, m_activity_info.ra_mine_role_refresh_times, server_chou_times))
	{
		return false;
	}

	if (is_use_gold)
	{
		// 消耗
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(LOGIC_CONFIG->GetRandActivityCfg().GetMineRefreshGold(), "RoleActivity::OnMineRefresh"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}

		++m_activity_info.ra_mine_role_refresh_times;		// 增加个人换矿次数
	}

	// 刷新下一次自动刷时间
	m_activity_info.ra_mine_next_refresh_time = (unsigned int)EngineAdapter::Instance().Time() + RA_MINE_REFRESH_TIME_INTERVAL;

	// 传闻
	for (int index = 0; index < RA_MINE_MAX_REFRESH_COUNT; ++index)
	{
		const RandActivityMineInfoStageConfig *mine_info = LOGIC_CONFIG->GetRandActivityCfg().GetMineInfoCfg(m_activity_info.ra_mine_type_list[index] - RA_MINE_TYPES_BEGIN);
		if (NULL == mine_info)
		{
			continue;
		}

		if (target_seq >= 0 && nullptr != is_get_target && (mine_info->seq == target_seq || mine_info->is_broadcast))
		{
			*is_get_target = 1;
		}

		if (mine_info->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_mine_role_refresh_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), mine_info->seq);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	// 非免费增加全服抽奖次数
	if (is_use_gold)
	{
		mine_act->AddTotalRefreshTimes();
	}

	// 发送
	this->SendRAMineAllInfo();

	// 日志
	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnMineRefresh user[%d, %s], is_use_gold[%d], total_refresh_times[%d], role_refresh_times[%d]",
		m_role->GetUID(), m_role->GetName(), is_use_gold, m_activity_info.ra_mine_role_refresh_times, m_activity_info.ra_mine_role_refresh_times);

	return true;
}

void RoleActivity::OnRAGatherMine(int index)
{
	if (index < 0 || index >= RA_MINE_MAX_REFRESH_COUNT)
	{
		return;
	}

	RandActivityMine *mine_activity = (RandActivityMine*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MINE);
	if (NULL == mine_activity)
	{
		return;
	}

	int mine_type_index = m_activity_info.ra_mine_type_list[index] - RA_MINE_TYPES_BEGIN;

	bool is_use_gold = false;

	if (m_activity_info.ra_mine_free_gather_times > 0)	// 免费挖
	{
		++m_activity_info.ra_mine_gather_count_list[mine_type_index];
		m_activity_info.ra_mine_type_list[index] = 0;

		--m_activity_info.ra_mine_free_gather_times;
	}
	else	// 元宝挖
	{
		const RandActivityMineInfoStageConfig *mine_info = LOGIC_CONFIG->GetRandActivityCfg().GetMineInfoCfg(mine_type_index);
		if (NULL == mine_info)
		{
			return;
		}

		// 消耗
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(mine_info->need_gold, "RoleActivity::OnGrabMine"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		is_use_gold = true;

		++m_activity_info.ra_mine_gather_count_list[mine_type_index];
		m_activity_info.ra_mine_type_list[index] = 0;
	}

	m_role->NoticeNum(noticenum::NT_MINE_GATHER_SUCC);

	// 发送
	this->SendRAMineAllInfo();

	// 日志
	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnGatherMine user[%d, %s], seq[%d], is_use_gold[%d]",
		m_role->GetUID(), m_role->GetName(), mine_type_index, is_use_gold);
}

void RoleActivity::OnRAMineFetchReward(int index)
{
	const RandActivityMineServerRewardStageConfig *server_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMineServerRewardCfg(index);
	if (NULL == server_reward_cfg)
	{
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < server_reward_cfg->vip_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_MINE_FETCH_SERVER_REWARD_VIP_LIMIT);
		return;
	}

	// 检查
	if (m_activity_info.ra_mine_role_refresh_times < server_reward_cfg->total_refresh_times)
	{
		return;
	}

	if (m_role->GetLevel() < LOGIC_CONFIG->GetRandActivityCfg().GetMineFetchServerRewardLevel())
	{
		m_role->NoticeNum(errornum::EN_RA_MINE_FETCH_SERVER_REWARD_LEVEL_LIMIT);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (0 == (m_activity_info.ra_mine_cur_reward_fetch_flag & (1 << index)))	// 如果未领取
	{

		m_activity_info.ra_mine_cur_reward_fetch_flag |= (1 << index);

		// 发放
		m_role->GetKnapsack()->Put(server_reward_cfg->reward_item, PUT_REASON_MINE_FETCH_SERVER_REWARD);

		// 发送
		this->SendRAMineAllInfo();

		// 日志
		gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnFetchServerReward user[%d, %s], seq[%d], fetch_flag[%d], reward[%s]",
			m_role->GetUID(), m_role->GetName(), index, m_activity_info.ra_mine_cur_reward_fetch_flag, ItemConfigDataLog(&server_reward_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRAMineExchangeReward(int index)
{
	if (index < 0 || index >= RA_MINE_MAX_CFG_COUNT)
	{
		return;
	}

	const RandActivityMineInfoStageConfig *mine_info = LOGIC_CONFIG->GetRandActivityCfg().GetMineInfoCfg(index);
	if (NULL == mine_info)
	{
		return;
	}

	// 检查
	if (m_activity_info.ra_mine_gather_count_list[index] < mine_info->exchange_need_num)
	{
		m_role->NoticeNum(errornum::EN_RA_MINE_EXCHANGE_COUNT_NOT_ENOUGH);
		return;
	}

	// 消耗
	m_activity_info.ra_mine_gather_count_list[index] -= mine_info->exchange_need_num;

	// 发放
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		// 背包不足，邮件发送
		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(mine_info->exchange_item.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = mine_info->exchange_item.item_id;
			contentparam.item_list[0].num = mine_info->exchange_item.num;
			contentparam.item_list[0].is_bind = (mine_info->exchange_item.is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_mine_exchange_reward_content);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}

		m_role->NoticeNum(errornum::EN_RA_MINE_EXCHANGE_REWARD_SEND_BY_MAIL);

	}
	else
	{
		m_role->GetKnapsack()->Put(mine_info->exchange_item, PUT_REASON_MINE_EXCANGE);
	}

	// 发送
	this->SendRAMineAllInfo();

	// 日志
	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnExchangeReward user[%d, %s], seq[%d], reward[%s]",
		m_role->GetUID(), m_role->GetName(), index, ItemConfigDataLog(&mine_info->exchange_item, NULL));

	LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_MINE, m_role->GetUID(), m_role->GetName(), mine_info->exchange_item.item_id, mine_info->exchange_item.num);
}

void RoleActivity::OnRAGuaGuaOperaReq(int opera_type, int param1)	// param1是刮奖区域下标，或者是刮奖多次的类型（10次或50次）
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GUAGUA))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_GUAGUA);

	switch (opera_type)
	{
	case Protocol::RA_GUAGUA_OPERA_TYPE_QUERY_INFO:
	{
		this->SendGuaGuaInfo();
	}
	break;

	case Protocol::RA_GUAGUA_OPERA_TYPE_PLAY_TIMES:
	{
		this->OnGuaGuaPlayTimes(param1);
	}
	break;

	case Protocol::RA_GUAGUA_OPREA_TYPE_FETCH_REWARD:
	{
		this->OnGuaGuaFetchReward((unsigned int)param1);
	}
	break;

	}
}

void RoleActivity::SendGuaGuaInfo()
{
	static Protocol::SCRAGuaGuaInfo ggi;

	ggi.guagua_acc_count = m_activity_info.ra_guagua_acc_count;
	ggi.guagua_acc_reward_has_fetch_flag = m_activity_info.ra_guagua_acc_reward_has_fetch_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&ggi, sizeof(ggi));
}

void RoleActivity::OnGuaGuaPlayTimes(int type)				// type是刮奖多次的类型（10或50）
{
	// 获取刮的次数
	int times = 0;

	switch (type)
	{
	case RA_GUAGUA_PLAY_ONE_TIME:
		times = 1;
		break;

	case RA_GUAGUA_PLAY_TEN_TIMES:
		times = 10;
		break;

	case RA_GUAGUA_PLAY_THIRTY_TIMES:
		times = 30;
		break;
	}

	if (times <= 0 || times > RA_GUAGUA_MAX_REWARD_COUNT)
	{
		return;
	}

	//unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());	
	//bool is_free = false;
	//if (1 == times && RA_GUAGUA_PLAY_ONE_TIME == type)
	//{
	//	if (nowtime > m_activity_info.ra_guagua_next_free_time)
	//	{
	//		is_free = true;
	//	}
	//}

	bool is_use_item = false;
	if (RA_GUAGUA_PLAY_THIRTY_TIMES == type)
	{
		if (m_role->GetKnapsack()->HasItem(LOGIC_CONFIG->GetRandActivityCfg().GetGuaGuaRollItemID()))
		{
			is_use_item = true;
		}
	}

	// 获得刮奖所需的元宝
	int need_gold = 0;

	if (!is_use_item)
	{
		need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetGuaGuaPlayTimesGold(type);
		if (need_gold <= 0)
		{
			return;
		}
	}

	RandActivityGuaGua *activity = (RandActivityGuaGua *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_GUAGUA);
	if (nullptr == activity)
	{
		return;
	}

	// 检查元宝是否足够
	if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 检查寻宝仓库背包是否足够
	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, RA_GUAGUA_REWARD_COUNT_PER_AREA * times))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	static Protocol::SCRAGuaGuaMultiReward ggmr;
	ggmr.reward_count = 0;
	ggmr.is_bind = 0;

	static RandActivityGuaGuaConfig guagua_cfg;
	int is_win = 0;

	gamelog::g_log_rand_activity.buff_printf("RoleActivity::OnGuaGuaPlayTimes user[%d, %s], play times[%d], need_gold[%d] rewards: ",
		m_role->GetUID(), m_role->GetName(), times, need_gold);

	static ChestItemInfo reward_item[RA_GUAGUA_MAX_REWARD_COUNT];
	for (int i = 0; i < RA_GUAGUA_MAX_REWARD_COUNT; ++i)
	{
		ggmr.reward_seq_list[i] = -1;
		reward_item[i].Reset();
	}

	// 获得随机奖励
	for (int i = 0; i < times && i < RA_GUAGUA_MAX_REWARD_COUNT; ++i)
	{
		activity->AddRollTimes();
		if (!LOGIC_CONFIG->GetRandActivityCfg().GetGuaGuaRandomRewardCfg(&guagua_cfg, &is_win, activity->GetRollTimes()))
		{
			return;
		}

		ggmr.reward_seq_list[i] = is_win ? guagua_cfg.seq : -1;

		if (NULL != ITEMPOOL->GetItem(guagua_cfg.reward_item.item_id))
		{
			reward_item[i].item_id = guagua_cfg.reward_item.item_id;
			reward_item[i].num = guagua_cfg.reward_item.num;
			reward_item[i].is_bind = guagua_cfg.reward_item.is_bind;
			reward_item[i].has_lucky = guagua_cfg.is_special;
			LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_GUAGUA, m_role->GetUID(), m_role->GetName(), guagua_cfg.reward_item.item_id, guagua_cfg.reward_item.num);
		}

		gamelog::g_log_rand_activity.buff_printf("time[%d]: reward_seq[%d], ", i + 1, ggmr.reward_seq_list[ggmr.reward_count]);

		gamelog::g_log_rand_activity.buff_printf("(reward_%d[%s]) ", i, ItemConfigDataLog(&guagua_cfg.reward_item, NULL));

		if (ggmr.reward_count < RA_KING_DRAW_MAX_REWARD_COUNT) { ++ggmr.reward_count; }
	}

	int	reward_count = ggmr.reward_count;

	// 消耗道具
	if (is_use_item)
	{
		m_role->GetKnapsack()->ConsumeItem(LOGIC_CONFIG->GetRandActivityCfg().GetGuaGuaRollItemID(), 1, __FUNCTION__);
	}
	// 消耗元宝
	else
	{
		m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "OnGuaGuaPlayTimes");
	}

	// 发奖励
	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, reward_count, reward_item, "OnGuaGuaPlayTimes");

	// 传闻
	for (int i = 0; i < reward_count; ++i)
	{
		if (reward_item[i].has_lucky)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_guagua_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), reward_item[i].item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
			}
		}
	}
	// 抽奖累计次数
	m_activity_info.ra_guagua_acc_count += times;

	this->SendGuaGuaInfo();

	if (ggmr.reward_count > 0)
	{
		int send_len = sizeof(ggmr) - (RA_KING_DRAW_MAX_REWARD_COUNT - ggmr.reward_count) * sizeof(ggmr.reward_seq_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ggmr, send_len);
	}

	gamelog::g_log_rand_activity.commit_buff(LL_INFO);

	int total_gold = 0;
	int fifty_chou_times = 0;
	int ten_chou_times = 0;
	int one_chou_times = 0;

	if (50 == times)
	{
		fifty_chou_times++;
	}
	else if (10 == times)
	{
		ten_chou_times++;
	}
	else
	{
		one_chou_times++;
	}

	if (need_gold > 0)
	{
		total_gold += need_gold;
	}

	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnGuaGuaPlayTimes, user[%d, %s], total_gold[%d], fifty_chou_times[%d], ten_chou_times[%d], one_chou_times[%d]",
		m_role->GetUID(), m_role->GetName(), total_gold, fifty_chou_times, ten_chou_times, one_chou_times);
}

void RoleActivity::OnGuaGuaFetchReward(unsigned int reward_index)
{
	const RandActivityGuaGuaAccConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetGuaGuaAccRewardByIndex(reward_index);
	if ((reward_index < 0) || (NULL == cfg) || (m_activity_info.ra_guagua_acc_count < cfg->acc_count))
	{
		m_role->NoticeNum(errornum::EN_GUAGUA_REWARD_HAS_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_guagua_acc_reward_has_fetch_flag & (1 << reward_index)))	// reward_index: 0~n
	{
		m_role->NoticeNum(errornum::EN_GUAGUA_REWARD_HAS_FETCH);
		return;
	}

	/*
	* 1、通过索引访问配置的累计次数
	* 2、配置的累计次数与数据库的累计次数比较
	* 3、将相应位置1, 表示可以领取
	* 4、发送新的数据给客户端
	*/
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}
	m_activity_info.ra_guagua_acc_reward_has_fetch_flag |= (1 << reward_index);

	// 发奖励
	static  ItemConfigData reward_item;
	reward_item.item_id = cfg->reward_item.item_id;
	reward_item.num = cfg->reward_item.num;
	reward_item.is_bind = cfg->reward_item.is_bind;
	m_role->GetKnapsack()->Put(reward_item, PUT_REASON_GUAGUA);
	this->SendGuaGuaInfo();
}

void RoleActivity::RACheckGuaGuaAccReward()
{
	const RandActivityGuaGuaAccConfig *cfg = NULL;
	for (int reward_index = 0; reward_index < RA_GUAGUA_ACC_REWARD_COUNT; ++reward_index)
	{
		cfg = LOGIC_CONFIG->GetRandActivityCfg().GetGuaGuaAccRewardByIndex(reward_index);
		if ((NULL == cfg) || (m_activity_info.ra_guagua_acc_count < cfg->acc_count)) continue;						// 能否领取

		if (0 == (m_activity_info.ra_guagua_acc_reward_has_fetch_flag & (1 << reward_index)))						// 未领取
		{
			if (cfg->reward_item.num > 0)
			{
				MailContentParam contentparam; contentparam.Reset();
				contentparam.AddItem(cfg->reward_item.item_id, cfg->reward_item.num, cfg->reward_item.is_bind);
				int length_1 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_guagua_acc_reward_mail);
				if (length_1 > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					m_activity_info.ra_guagua_acc_reward_has_fetch_flag |= (1 << reward_index);						// 已领取
				}
			}
		}
	}
	m_activity_info.ra_guagua_acc_count = 0;
}

void RoleActivity::OnRATianMingDivinationOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIANMING_DIVINATION))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TIANMING_DIVINATION);

	switch (opera_type)
	{
	case Protocol::RA_TIANMING_DIVINATION_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATianMingDivinationActivityInfo();
	}
	break;

	case Protocol::RA_TIANMING_DIVINATION_OPERA_TYPE_ADD_LOT_TIMES:
	{
		this->OnRATianMingDivinationAddLotTimes(param1);	// param1是竹签下标
	}
	break;

	case Protocol::RA_TIANMING_DIVINATION_OPERA_TYPE_RESET_ADD_LOT_TIMES:
	{
		this->OnRATianMingDivinationResetAddLotTimes();
	}
	break;

	case Protocol::RA_TIANMING_DIVINATION_OPERA_TYPE_START_CHOU:
	{
		this->OnRATianMingDivinationStartChou(param1);
	}
	break;
	}

}

int RoleActivity::GetRATianMingDivinationTotalAddLotTimes()
{
	int total_times = 0;
	for (int i = 0; i < RA_TIANMING_LOT_COUNT; ++i)
	{
		total_times += (m_activity_info.ra_tianming_add_lot_times_list[i] - 1);
	}

	return total_times;
}

void RoleActivity::SendRATianMingDivinationActivityInfo()
{
	static Protocol::SCRATianMingDivinationInfo tmdi;
	tmdi.free_chou_times = m_activity_info.ra_tianming_free_chou_times;

	for (int i = 0; i < RA_TIANMING_LOT_COUNT; ++i)
	{
		tmdi.add_lots_list[i] = m_activity_info.ra_tianming_add_lot_times_list[i];
	}

	for (int i = 0; i < RA_TIANMING_REWARD_HISTORY_COUNT; ++i)
	{
		tmdi.reward_history_item_count_list[i].seq = m_activity_info.ra_tianming_reward_history_list[i].seq;
		tmdi.reward_history_item_count_list[i].add_lot = m_activity_info.ra_tianming_reward_history_list[i].add_lot;
	}

	tmdi.reward_history_list_cur_index = m_activity_info.ra_tianming_reward_history_list_cur_index;

	unsigned int send_len = sizeof(tmdi);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tmdi, send_len);

}

void RoleActivity::OnRATianMingDivinationAddLotTimes(int lot_index)
{
	if (lot_index < 0 || lot_index >= RA_TIANMING_LOT_COUNT)
	{
		return;
	}

	if (m_activity_info.ra_tianming_add_lot_times_list[lot_index] == RAND_ACTIVITY_TIANMING_DIVINATION_EVERY_LOT_MAX_ADD_TIMES + 1)	// 初始倍数为1
	{
		m_role->NoticeNum(errornum::EN_RA_TIAN_MING_DIVINATION_MAX_ADD_LOT);
		return;
	}

	if (m_role->GetSublock()->CheckHasLock())
	{
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	int total_add_lot = this->GetRATianMingDivinationTotalAddLotTimes();
	const RandActivityTianMingDivinationGoldConsumeConfig * tianming_gold_consume_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationGoldConsumeCfg(total_add_lot + 1);
	if (NULL == tianming_gold_consume_cfg)
	{
		m_role->NoticeNum(errornum::EN_RA_TIAN_MING_DIVINATION_ALL_MAX_ADD_LOT);
		return;
	}

	int need_gold = tianming_gold_consume_cfg->add_consume_gold;
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnRATianMingDivinationAddLotTimes"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	++m_activity_info.ra_tianming_add_lot_times_list[lot_index];
	this->SendRATianMingDivinationActivityInfo();
}

void RoleActivity::OnRATianMingDivinationResetAddLotTimes()
{
	for (int i = 0; i < RA_TIANMING_LOT_COUNT; ++i)
	{
		m_activity_info.ra_tianming_add_lot_times_list[i] = 1;
	}

	this->SendRATianMingDivinationActivityInfo();
}

void RoleActivity::OnRATianMingDivinationStartChou(int roll_times)
{
	if (roll_times < 0 || roll_times > RA_TIANGMING_ROLL_TIMES_MAX)
	{
		return;
	}

	int total_add_lot = this->GetRATianMingDivinationTotalAddLotTimes();
	const RandActivityTianMingDivinationGoldConsumeConfig *tianming_gold_consume_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationGoldConsumeCfg(total_add_lot);
	if (NULL == tianming_gold_consume_cfg)
	{
		return;
	}

	RandActivityTianMingDivination *tianming_activity = (RandActivityTianMingDivination *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_TIANMING_DIVINATION);
	if (NULL == tianming_activity)
	{
		return;
	}

	int need_gold = tianming_gold_consume_cfg->chou_consume_gold * roll_times;
	bool use_free_chou = false;

	if (1 == roll_times)
	{
		if (0 == total_add_lot && m_activity_info.ra_tianming_free_chou_times < LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationFreeChouTimes())
		{
			use_free_chou = true;
			need_gold = 0;
		}
	}

	if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int begin_index = tianming_activity->GetRefreshBeginIndex();
	int end_index = tianming_activity->GetRefreshEndIndex();
	if (end_index - begin_index >= RAND_ACTIVITY_TIANMING_DIVINATION_OPENGAME_DAY_INTERVAL || end_index <= begin_index)
	{
		return;
	}

	// 检查寻宝仓库背包是否足够
	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, roll_times))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	int reward_count = 0;
	int reward_seq_list[RA_TIANGMING_ROLL_TIMES_MAX] = { 0 };
	int lot_index = -1;
	int lot_seq_list[RA_TIANGMING_ROLL_TIMES_MAX] = { 0 };

	int total_weight = 0;
	int max_seq = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationRewardMaxSeq();

	{
		for (int seq = begin_index; seq < end_index && seq < max_seq && seq < RAND_ACTIVITY_TIANMING_DIVINATION_REWARD_MAX_SEQ; ++seq)
		{
			const RandActivityTianMingDivinationRewardConfig *tianming_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationRewardCfg(seq);
			if (NULL == tianming_reward_cfg)
			{
				continue;
			}

			total_weight += tianming_reward_cfg->weight;
		}
	}

	if (total_weight <= 0) return;

	for (int i = 0; i < roll_times && i < RA_TIANGMING_ROLL_TIMES_MAX && reward_count < RA_TIANGMING_ROLL_TIMES_MAX &&  lot_index < RA_TIANGMING_ROLL_TIMES_MAX; ++i)
	{
		const int server_chou_times = tianming_activity->GetServerChouTimes();
		const RandActivityTianMingDivinationRewardConfig *tianming_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationBaodiRewardCfg(server_chou_times);

		if (NULL != tianming_reward_cfg)
		{
			reward_seq_list[reward_count++] = tianming_reward_cfg->seq;
			if (tianming_reward_cfg->can_add_lot)
			{
				++lot_index;
				lot_seq_list[lot_index] = tianming_reward_cfg->seq;
			}
		}
		else
		{
			int rand_value = rand() % total_weight;
			for (int seq = begin_index; seq < end_index && seq < max_seq && seq < RAND_ACTIVITY_TIANMING_DIVINATION_REWARD_MAX_SEQ; ++seq)
			{
				tianming_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationRewardCfg(seq);
				if (NULL == tianming_reward_cfg)
				{
					continue;
				}

				if (tianming_reward_cfg->can_add_lot)
				{
					++lot_index;
					lot_seq_list[lot_index] = tianming_reward_cfg->seq;
				}

				if (rand_value < tianming_reward_cfg->weight)
				{
					reward_seq_list[reward_count++] = seq;
					break;
				}

				rand_value -= tianming_reward_cfg->weight;
			}
		}
	}

	if (reward_count < 0)
	{
		return;
	}

	//const ItemBase *reward_item_base = ITEMPOOL->GetItem(tianming_reward_cfg->reward_item.item_id);
	//if (NULL == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	//{
	//	return;
	//}

	//if (reward_item_base->GetPileLimit() <= 0) return;

	//int need_empty_slot_num = reward_count / reward_item_base->GetPileLimit();
	//if (reward_count % reward_item_base->GetPileLimit() > 0)
	//{
	//	++need_empty_slot_num;
	//}

	/*
	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (use_free_chou)	// 消耗免费次数
	{
		++ m_activity_info.ra_tianming_free_chou_times;
	}
	else
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnRATianMingDivinationStartChou"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	for (int i = 0; i < reward_lot; ++ i)
	{
		m_role->GetKnapsack()->Put(tianming_reward_cfg->reward_item, PUT_REASON_TIAN_MING_DIVINATION_REWARD);
	}
	*/

	if (use_free_chou)	// 消耗免费次数
	{
		++m_activity_info.ra_tianming_free_chou_times;
	}
	else
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnRATianMingDivinationStartChou"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		// 增加全服次数
		tianming_activity->AddServerChouTimes(1);
	}

	int chest_item_info_count = 0;
	static ChestItemInfo chest_item_info_list[RA_TIANGMING_ROLL_TIMES_MAX];
	memset(chest_item_info_list, 0, sizeof(chest_item_info_list));

	// 奖励结果
	static Protocol::SCTianMingDivinationActivityStartChouResult tmdcr;
	tmdcr.item_count = 0;

	// 活动参与日志
	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRATianMingDivinationStartChou user[%d, %s], reward_item_list[,",
		m_role->GetUID(), m_role->GetName());

	for (int i = 0; i < reward_count && chest_item_info_count < RA_TIANGMING_ROLL_TIMES_MAX; ++i)
	{
		const RandActivityTianMingDivinationRewardConfig *tianming_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTianMingDivinationRewardCfg(reward_seq_list[i]);
		if (tianming_reward_cfg != NULL)
		{
			int reward_item_num_multiple = 1;			//默认奖励倍数

			{
				if (total_add_lot > 0 && tianming_reward_cfg->can_add_lot)
				{
					for (int lot_idx = 0; lot_idx < lot_index && lot_idx < RA_TIANMING_LOT_COUNT; ++lot_idx)
					{
						if (lot_seq_list[lot_idx] == tianming_reward_cfg->seq)
						{
							reward_item_num_multiple = m_activity_info.ra_tianming_add_lot_times_list[lot_index];
							break;
						}
					}
				}

				// 10倍加注传闻
				if (reward_item_num_multiple > RAND_ACTIVITY_TIANMING_DIVINATION_EVERY_LOT_MAX_ADD_TIMES)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_tian_ming_divination_reward_content,
						m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)tianming_reward_cfg->reward_item.item_id);
					if (length > 0)
					{
						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
					}
				}
			}

			chest_item_info_list[chest_item_info_count].item_id = tianming_reward_cfg->reward_item.item_id;
			chest_item_info_list[chest_item_info_count].num = tianming_reward_cfg->reward_item.num * reward_item_num_multiple;
			chest_item_info_list[chest_item_info_count].is_bind = tianming_reward_cfg->reward_item.is_bind;
			if (use_free_chou) chest_item_info_list[chest_item_info_count].is_bind = true;

			// 抽检结果
			if (tmdcr.item_count < RA_TIANGMING_ROLL_TIMES_MAX)
			{
				tmdcr.item_info_list[tmdcr.item_count].item_id = chest_item_info_list[chest_item_info_count].item_id;
				tmdcr.item_info_list[tmdcr.item_count].num = chest_item_info_list[chest_item_info_count].num;
				tmdcr.item_info_list[tmdcr.item_count].is_bind = chest_item_info_list[chest_item_info_count].is_bind;
				++tmdcr.item_count;
			}

			++chest_item_info_count;

			LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_TIANMING_DIVINATION, m_role->GetUID(), m_role->GetName(), 
				tianming_reward_cfg->reward_item.item_id, chest_item_info_list[chest_item_info_count].num);

			gamelog::g_log_roleactivity.buff_printf("%s ", ItemConfigDataLog(&tianming_reward_cfg->reward_item, NULL));
		}
	}

	gamelog::g_log_roleactivity.buff_printf(" ], free chou times[%d]", m_activity_info.ra_tianming_free_chou_times);
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	if (tmdcr.item_count > 0 && reward_count > 0)
	{
		tmdcr.last_reward_seq = reward_seq_list[reward_count - 1];
		int length = UNSTD_OFFSETOFF(Protocol::SCTianMingDivinationActivityStartChouResult, item_info_list) + tmdcr.item_count * sizeof(tmdcr.item_info_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tmdcr, length);
	}

	// 发放奖励到寻宝仓库
	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, chest_item_info_count, chest_item_info_list, "OnRATianMingDivinationStartChou");

	// 更新卜卦奖励历史记录
	for (int i = 0; i < reward_count; ++i)
	{
		m_activity_info.ra_tianming_reward_history_list[(int)m_activity_info.ra_tianming_reward_history_list_cur_index].seq = reward_seq_list[i];

		int reward_item_num_multiple = 1;			//默认奖励倍数
		{
			for (int lot_idx = 0; lot_idx < lot_index && lot_idx < RA_TIANMING_LOT_COUNT; ++i)
			{
				if (lot_seq_list[lot_idx] == reward_seq_list[i])
				{
					reward_item_num_multiple = m_activity_info.ra_tianming_add_lot_times_list[lot_index];
					break;
				}
			}
		}

		m_activity_info.ra_tianming_reward_history_list[(int)m_activity_info.ra_tianming_reward_history_list_cur_index].add_lot = reward_item_num_multiple;
		++m_activity_info.ra_tianming_reward_history_list_cur_index;
		m_activity_info.ra_tianming_reward_history_list_cur_index %= RA_TIANMING_REWARD_HISTORY_COUNT;
	}

	this->SendRATianMingDivinationActivityInfo();	
}

//void RoleActivity::SendRATianMingDivinationStartChouResult(int reward_index)
//{
//	static Protocol::SCTianMingDivinationActivityStartChouResult tmdascr;
//	tmdascr.reward_index = reward_index;
//	tmdascr.reserve_sh = 0;
//
//	unsigned int send_len = sizeof(tmdascr);
//	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tmdascr, send_len);
//}

void RoleActivity::OnRAFanFanOperaReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_FANFAN))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_FANFAN);

	switch (opera_type)
	{
	case Protocol::RA_FANFAN_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAFanFanAllInfo();
	}
	break;

	case Protocol::RA_FANFAN_OPERA_TYPE_FAN_ONCE:
	{
		this->OnRAFanFanPlayOnce(param1);
	}
	break;

	case Protocol::RA_FANFAN_OPERA_TYPE_FAN_ALL:
	{
		this->OnRAFanFanGetAll();
	}
	break;

	case Protocol::RA_FANFAN_OPERA_TYPE_REFRESH:
	{
		if (param1 > 0 && param2 >= 0)
		{
			int is_get_target = 0;

			for (int i = 0; i < 1; ++i)
			{
				bool ret = this->OnRAFanFanRefresh(true, param2, &is_get_target);
				this->OnRAFanFanPlayOnce(RandomNum(RA_FANFAN_CARD_COUNT));		// 自动翻一次

				if (!ret || is_get_target > 0)
				{
					m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_FANFAN_REFRESH, 0);
					return;
				}
			}

			m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_FANFAN_REFRESH, 1);
		}
		else
		{
			this->OnRAFanFanRefresh(0 != param1);
		}
	}
	break;

	case Protocol::RA_FANFAN_OPERA_TYPE_WORD_EXCHANGE:
	{
		this->OnRAFanFanWordExchange(param1);
	}
	break;

	case Protocol::RA_FANFAN_OPERA_TYPE_LEICHOU_EXCHANGE:
	{
		this->OnRAFanFanLeichouExchange(param1);
	}
	break;
	}
}

void RoleActivity::SendRAFanFanAllInfo()
{
	static Protocol::SCRAFanFanAllInfo ffai;

	ffai.ra_fanfan_next_refresh_time = m_activity_info.ra_fanfan_next_refresh_time;
	ffai.ra_fanfan_hidden_word_info = m_activity_info.ra_fanfan_hidden_word_info;
	ffai.ra_fanfan_cur_free_times = m_activity_info.ra_fanfan_cur_free_times;
	ffai.ra_fanfan_leichou_times = m_activity_info.ra_fanfan_leichou_times;
	ffai.ra_fanfan_reward_flag = m_activity_info.ra_fanfan_reward_flag;
	memcpy(ffai.ra_fanfan_card_type_list, m_activity_info.ra_fanfan_card_type_list, sizeof(ffai.ra_fanfan_card_type_list));
	memcpy(ffai.ra_fanfan_word_active_info_list, m_activity_info.ra_fanfan_word_active_info_list, sizeof(ffai.ra_fanfan_word_active_info_list));
	memset(ffai.reserve_ch, 0, sizeof(ffai.reserve_ch));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ffai, sizeof(ffai));
}

void RoleActivity::OnRAFanFanPlayOnce(int index)
{
	// 检查
	if (index < 0 || index >= RA_FANFAN_CARD_COUNT)
	{
		return;
	}

	if (m_activity_info.ra_fanfan_card_type_list[index] != RA_FANFAN_CARD_TYPE_HIDDEN)
	{
		return;
	}

	int fan_once_need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanOnceNeedGold();
	bool is_free_fan = (m_activity_info.ra_fanfan_cur_free_times > 0);

	if (!is_free_fan && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(fan_once_need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	RAFanFanHiddenWordInfo &hidden_word_info = m_activity_info.ra_fanfan_hidden_word_info;
	if (!hidden_word_info.IsValid())
	{
		return;
	}

	int hidden_word_real_seq = hidden_word_info.hidden_word_seq - RA_FANFAN_CARD_TYPE_WORD_BEGIN;
	RAFanFanWordActiveInfo &word_active_info = m_activity_info.ra_fanfan_word_active_info_list[hidden_word_real_seq];

	if (word_active_info.active_count > RAFanFanWordActiveInfo::MAX_WORD_ACTIVE_COUNT)
	{
		m_role->NoticeNum(errornum::EN_RA_FANFAN_WORD_REWARD_FULL);
		return;
	}

	// 重算概率
	int letter_occur_rate_tmp = m_activity_info.ra_fanfan_cur_letter_occur_rate;
	{
		int cur_fan_cards = 0;
		for (int i = 0; i < RA_FANFAN_CARD_COUNT; ++i)
		{
			if (m_activity_info.ra_fanfan_card_type_list[i] != RA_FANFAN_CARD_TYPE_HIDDEN)
			{
				++cur_fan_cards;
			}
		}

		if (cur_fan_cards >= RA_FANFAN_CARD_COUNT)
		{
			return;
		}

		// 每10次才会出一个字
		int active_phase = cur_fan_cards / 10;
		bool is_letter_active = word_active_info.IsLetterActive(active_phase);

		if (is_letter_active)
		{
			letter_occur_rate_tmp = 0;
		}
		else
		{
			if (m_activity_info.ra_fanfan_hidden_word_info.GetHiddenLetterCount() > 0)
			{
				if (0 == (cur_fan_cards + 1) % 10)
				{
					letter_occur_rate_tmp = 100;
				}
				else
				{
					letter_occur_rate_tmp += LOGIC_CONFIG->GetRandActivityCfg().GetFanFanWordIncreaseRate();
				}
			}
		}
	}

	// 获取翻牌情况
	int is_reward_word = 0;
	int reward_seq = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanRandomRewardSeq(letter_occur_rate_tmp, &is_reward_word);
	if (reward_seq < 0)
	{
		return;
	}

	const RandActivityFanFanItemInfo *item_info = NULL;
	if (!is_reward_word)
	{
		if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, 1))
		{
			m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
			return;
		}

		item_info = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanItemInfoCfg(reward_seq - RA_FANFAN_CARD_TYPE_ITEM_BEGIN);
		if (NULL == item_info)
		{
			return;
		}
	}

	// 消耗
	if (is_free_fan)
	{
		--m_activity_info.ra_fanfan_cur_free_times;
	}
	else
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(fan_once_need_gold, "RoleActivity::OnRAFanFanPlayOnce"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	// 给予
	if (is_reward_word)
	{
		int letter_active_index = word_active_info.ActiveWord();
		hidden_word_info.hidden_letter_pos_list[letter_active_index] = index + RAFanFanHiddenWordInfo::POS_BEGIN;

		m_activity_info.ra_fanfan_card_type_list[index] = hidden_word_info.hidden_word_seq;
		m_activity_info.ra_fanfan_cur_letter_occur_rate = 0;
	}
	else
	{

		static ChestItemInfo item_list;
		item_list.Reset();

		item_list.item_id = item_info->reward_item.item_id;
		item_list.num = item_info->reward_item.num;
		item_list.is_bind = item_info->reward_item.is_bind;

		m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, 1, &item_list, "RoleActivity::OnRAFanFanPlayOnce");

		// 传闻
		if (item_info->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_fanfan_reward_item_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)item_info->reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		m_activity_info.ra_fanfan_card_type_list[index] = reward_seq;
		m_activity_info.ra_fanfan_cur_letter_occur_rate = letter_occur_rate_tmp;
	}

	++m_activity_info.ra_fanfan_leichou_times;
	// 发送
	this->SendRAFanFanAllInfo();

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRAFanFanPlayOnce user[%d, %s], index[%d], fan_once_need_gold[%d], is_free_fan[%d], free_times[%d], cur_letter_occur_rate[%d], is_reward_word[%d], reward_seq[%d], hidden_word_seq[%d], word_active_flag[%d], word_active_count[%d]",
		m_role->GetUID(), m_role->GetName(), index, fan_once_need_gold, (int)is_free_fan, m_activity_info.ra_fanfan_cur_free_times, m_activity_info.ra_fanfan_cur_letter_occur_rate,
		(int)is_reward_word, reward_seq, hidden_word_info.hidden_word_seq, word_active_info.active_flag, word_active_info.active_count);
}

void RoleActivity::OnRAFanFanGetAll()
{
	// 检查
	for (int index = 0; index < RA_FANFAN_MAX_WORD_COUNT; ++index)
	{
		RAFanFanWordActiveInfo &word_active_info = m_activity_info.ra_fanfan_word_active_info_list[index];

		if (word_active_info.active_count > RAFanFanWordActiveInfo::MAX_WORD_ACTIVE_COUNT)
		{
			m_role->NoticeNum(errornum::EN_RA_FANFAN_WORD_REWARD_FULL);
			return;
		}
	}

	int fan_once_need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanOnceNeedGold();
	int need_fan_times = 0;
	int need_gold_fan_times = 0;

	for (int index = 0; index < RA_FANFAN_CARD_COUNT; ++index)
	{
		if (RA_FANFAN_CARD_TYPE_HIDDEN == m_activity_info.ra_fanfan_card_type_list[index])
		{
			++need_fan_times;
		}
	}

	if (0 == need_fan_times)
	{
		m_role->NoticeNum(errornum::EN_RA_FANFAN_CARD_LIST_FULL);
		return;
	}

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, need_fan_times))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	if (need_fan_times > m_activity_info.ra_fanfan_cur_free_times)
	{
		need_gold_fan_times = need_fan_times - m_activity_info.ra_fanfan_cur_free_times;
	}

	if (need_gold_fan_times > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(fan_once_need_gold * need_gold_fan_times))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 临时卡组，模拟给予
	unsigned char card_type_list_tmp[RA_FANFAN_CARD_COUNT];
	memcpy(card_type_list_tmp, m_activity_info.ra_fanfan_card_type_list, sizeof(card_type_list_tmp));

	RAFanFanHiddenWordInfo hidden_word_tmp; hidden_word_tmp.Reset();
	hidden_word_tmp = m_activity_info.ra_fanfan_hidden_word_info;
	if (!hidden_word_tmp.IsValid())
	{
		return;
	}

	{
		// 给字组
		int hidden_word_count = m_activity_info.ra_fanfan_hidden_word_info.GetHiddenLetterCount();
		for (int index = 0, put_word_times = 0; index < RA_FANFAN_CARD_COUNT && put_word_times < hidden_word_count; ++index)
		{
			if (RA_FANFAN_CARD_TYPE_HIDDEN == card_type_list_tmp[index])
			{
				card_type_list_tmp[index] = hidden_word_tmp.hidden_word_seq;

				int put_word_index = RA_FANFAN_LETTER_COUNT_PER_WORD - put_word_times - 1;
				hidden_word_tmp.hidden_letter_pos_list[put_word_index] = index + RAFanFanHiddenWordInfo::POS_BEGIN;

				++put_word_times;
			}
		}

		// 给物品
		for (int index = 0; index < RA_FANFAN_CARD_COUNT; ++index)
		{
			if (RA_FANFAN_CARD_TYPE_HIDDEN == card_type_list_tmp[index])
			{
				int reward_seq = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanRandomRewardSeq(0, NULL);
				if (reward_seq <= 0)
				{
					return;
				}

				card_type_list_tmp[index] = reward_seq;
			}
		}

		// 打乱单字顺序
		int swap_times = 0;
		int loop_times = 0;
		while (swap_times < hidden_word_count && loop_times++ < 50)
		{
			int rand_pos = rand() % RA_FANFAN_CARD_COUNT;

			if (card_type_list_tmp[rand_pos] >= RA_FANFAN_CARD_TYPE_ITEM_BEGIN && card_type_list_tmp[rand_pos] < RA_FANFAN_CARD_TYPE_WORD_BEGIN &&
				RA_FANFAN_CARD_TYPE_HIDDEN == m_activity_info.ra_fanfan_card_type_list[rand_pos])
			{
				int put_word_index = RA_FANFAN_LETTER_COUNT_PER_WORD - swap_times - 1;
				int put_word_real_pos = hidden_word_tmp.hidden_letter_pos_list[put_word_index] - RAFanFanHiddenWordInfo::POS_BEGIN;

				int car_type_tmp = card_type_list_tmp[rand_pos];
				card_type_list_tmp[rand_pos] = card_type_list_tmp[put_word_real_pos];
				card_type_list_tmp[put_word_real_pos] = car_type_tmp;

				hidden_word_tmp.hidden_letter_pos_list[put_word_index] = rand_pos + RAFanFanHiddenWordInfo::POS_BEGIN;

				++swap_times;
			}
		}
	}

	static ChestItemInfo item_list[RA_FANFAN_CARD_COUNT];
	for (int i = 0; i < RA_FANFAN_CARD_COUNT; ++i)
	{
		item_list[i].Reset();
	}

	int reward_count = 0;
	for (; reward_count < RA_FANFAN_CARD_COUNT && reward_count < RA_FANFAN_CARD_COUNT; ++reward_count)
	{
		if (RA_FANFAN_CARD_TYPE_HIDDEN == card_type_list_tmp[reward_count])
		{
			return;
		}

		int reward_seq = card_type_list_tmp[reward_count];
		if (reward_seq >= RA_FANFAN_CARD_TYPE_ITEM_BEGIN && reward_seq < RA_FANFAN_CARD_TYPE_ITEM_BEGIN + RA_FANFAN_MAX_ITEM_COUNT)
		{
			const RandActivityFanFanItemInfo *item_info = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanItemInfoCfg(reward_seq - RA_FANFAN_CARD_TYPE_ITEM_BEGIN);
			if (NULL == item_info)
			{
				return;
			}

			item_list[reward_count].item_id = item_info->reward_item.item_id;
			item_list[reward_count].num = item_info->reward_item.num;
			item_list[reward_count].is_bind = item_info->reward_item.is_bind;
		}
	}

	// 消耗
	if (need_gold_fan_times > 0)
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(fan_once_need_gold * need_gold_fan_times, "RoleActivity::OnRAFanFanGetAll"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		m_activity_info.ra_fanfan_cur_free_times = 0;
	}
	else
	{
		m_activity_info.ra_fanfan_cur_free_times -= need_fan_times;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAFanFanGetAll user[%d %s], need_fan_times[%d], need_gold_fan_times[%d], cur_free_times[%d], once_need_gold[%d], reward_count[%d], hidden_word_seq[%d] reward: ",
		m_role->GetUID(), m_role->GetName(), need_fan_times, need_gold_fan_times, m_activity_info.ra_fanfan_cur_free_times, fan_once_need_gold, reward_count, hidden_word_tmp.hidden_word_seq);

	// 给予
	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, reward_count, item_list, "RoleActivity::OnRAFanFanGetAll");

	// 修改卡组
	RAFanFanWordActiveInfo &word_active_info = m_activity_info.ra_fanfan_word_active_info_list[hidden_word_tmp.hidden_word_seq - RA_FANFAN_CARD_TYPE_WORD_BEGIN];
	word_active_info.ClearActiveFlag();
	++word_active_info.active_count;

	// 如果原本就没有隐藏字，那么不应该多加一次激活次数
	if (m_activity_info.ra_fanfan_hidden_word_info.GetHiddenLetterCount() <= 0)
	{
		--word_active_info.active_count;
	}

	m_activity_info.ra_fanfan_hidden_word_info = hidden_word_tmp;
	memcpy(m_activity_info.ra_fanfan_card_type_list, card_type_list_tmp, sizeof(m_activity_info.ra_fanfan_card_type_list));

	// 清零概率
	m_activity_info.ra_fanfan_cur_letter_occur_rate = 0;
	m_activity_info.ra_fanfan_leichou_times += need_fan_times;
	// 发送
	this->SendRAFanFanAllInfo();

	// 循环只做传闻和日志用
	for (int index = 0; index < RA_FANFAN_CARD_COUNT; ++index)
	{
		int reward_seq = card_type_list_tmp[index];
		if (reward_seq >= RA_FANFAN_CARD_TYPE_ITEM_BEGIN && reward_seq < RA_FANFAN_CARD_TYPE_ITEM_BEGIN + RA_FANFAN_MAX_ITEM_COUNT)
		{
			const RandActivityFanFanItemInfo *item_info = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanItemInfoCfg(reward_seq - RA_FANFAN_CARD_TYPE_ITEM_BEGIN);
			if (NULL == item_info)
			{
				continue;
			}

			if (item_info->is_broadcast)
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_fanfan_reward_item_content,
					m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)item_info->reward_item.item_id);

				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}

			gamelog::g_log_roleactivity.buff_printf("(%s) ", ItemConfigDataLog(&item_info->reward_item, NULL));
		}
	}

	// 日志
	gamelog::g_log_roleactivity.buff_printf("word_active_flag[%d], word_active_count[%d]", word_active_info.active_flag, word_active_info.active_count);
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

bool RoleActivity::OnRAFanFanRefresh(bool is_use_gold, int target, int *is_get_target)
{
	// 检查
	if (!is_use_gold && EngineAdapter::Instance().Time() < m_activity_info.ra_fanfan_next_refresh_time)
	{
		return false;
	}

	int refresh_need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanRefreshNeedGold();
	if (is_use_gold && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(refresh_need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return false;
	}

	RandActivityFanFan *fanfan_act = (RandActivityFanFan *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_FANFAN);
	if (nullptr == fanfan_act)
	{
		return false;
	}

	const int server_chou_times = fanfan_act->GetServerChouTimes();

	// 获取临时隐藏字组
	RAFanFanHiddenWordInfo hidden_word_info_tmp = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanRandomHiddenWord(m_activity_info.ra_fanfan_role_refresh_times, server_chou_times);
	if (!hidden_word_info_tmp.IsValid())
	{
		return false;
	}

	// 消耗
	if (is_use_gold && !m_role->GetKnapsack()->GetMoney()->UseGold(refresh_need_gold, "RoleActivity::OnRAFanFanRefresh"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return false;
	}

	// 给予
	m_activity_info.ra_fanfan_hidden_word_info = hidden_word_info_tmp;

	if (target >= 0 && nullptr != is_get_target)
	{
		if (hidden_word_info_tmp.hidden_word_seq - RA_FANFAN_CARD_TYPE_WORD_BEGIN == target)
		{
			*is_get_target = 1;
		}
	}

	for (int index = 0; index < RA_FANFAN_MAX_WORD_COUNT; ++index)
	{
		m_activity_info.ra_fanfan_word_active_info_list[index].ClearActiveFlag();
	}

	for (int index = 0; index < RA_FANFAN_CARD_COUNT; ++index)
	{
		m_activity_info.ra_fanfan_card_type_list[index] = RA_FANFAN_CARD_TYPE_HIDDEN;
	}

	if (is_use_gold)
	{
		// 增加全服次数
		fanfan_act->IncreaseServerChouTimes();

		++m_activity_info.ra_fanfan_role_refresh_times;
	}
	else
	{
		m_activity_info.ra_fanfan_next_refresh_time = (unsigned int)EngineAdapter::Instance().Time() + LOGIC_CONFIG->GetRandActivityCfg().GetFanFanAutoRefreshInterval() * SECOND_PER_HOUR;
	}

	// 发送
	this->SendRAFanFanAllInfo();

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRAFanFanRefresh user[%d, %s], is_use_gold[%d], refresh_need_gold[%d], fanfan_next_refresh_time[%d], hidden_word_seq[%d], role_refresh_times[%d]",
		m_role->GetUID(), m_role->GetName(), is_use_gold, refresh_need_gold, m_activity_info.ra_fanfan_next_refresh_time, hidden_word_info_tmp.hidden_word_seq, m_activity_info.ra_fanfan_role_refresh_times);

	return true;
}

void RoleActivity::OnRAFanFanWordExchange(int index)
{
	// 检查
	if (index < 0 || index >= RA_FANFAN_MAX_WORD_COUNT)
	{
		return;
	}

	RAFanFanWordActiveInfo &word_active_info = m_activity_info.ra_fanfan_word_active_info_list[index];
	if (word_active_info.active_count <= 0)
	{
		m_role->NoticeNum(errornum::EN_RA_FANFAN_WORD_NOT_ACTIVE);
		return;
	}

	const RandActivityFanFanWordInfo *word_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanWordInfoCfg(index);
	if (NULL == word_info_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	--word_active_info.active_count;

	// 给予
	m_role->GetKnapsack()->Put(word_info_cfg->exchange_item, PUT_REASON_FANFAN_EXCHANGE_WORD_REWARD);

	// 发送
	static Protocol::SCRAFanFanWordExchangeResult ffwer;
	ffwer.index = (short)index;
	ffwer.active_count = word_active_info.active_count;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ffwer, sizeof(ffwer));

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRAFanFanWordExchange user[%d, %s], index[%d], active_count[%d], reward[%s]",
		m_role->GetUID(), m_role->GetName(), index, word_active_info.active_count, ItemConfigDataLog(&word_info_cfg->exchange_item, NULL));
}

void RoleActivity::OnRAFanFanLeichouExchange(int index)
{
	if (index < 0)
	{
		return;
	}

	int choujiang_times = m_activity_info.ra_fanfan_leichou_times;

	const RandActivityFanFanBaodiConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanBaodi(index);
	if (NULL != cfg && 0 == (m_activity_info.ra_fanfan_reward_flag &(1 << index)) && cfg->choujiang_times <= choujiang_times)
	{
		if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}
		else
		{
			m_role->GetKnapsack()->Put(cfg->reward_item, PUT_REASON_FANFAN_EXCHANGE_WORD_REWARD);
			m_activity_info.ra_fanfan_reward_flag |= (1 << index);
			this->SendRAFanFanAllInfo();
		}
	}

	return;
}

void RoleActivity::RACheckFanFanGiveReward()
{
	bool is_reward = false;
	bool is_first_log = true;
	static MailContentParam contentparam; contentparam.Reset();

	for (int index = 0; index < RA_FANFAN_MAX_WORD_COUNT; ++index)
	{
		// 检查字组激活情况
		RAFanFanWordActiveInfo &word_active_info = m_activity_info.ra_fanfan_word_active_info_list[index];
		if (word_active_info.active_count <= 0)
		{
			continue;
		}

		const RandActivityFanFanWordInfo *word_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanWordInfoCfg(index);
		if (NULL == word_info_cfg)
		{
			continue;
		}

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(word_info_cfg->exchange_item.item_id);
		if (NULL == reward_item_base)
		{
			continue;
		}

		is_reward = true;

		// 发邮件
		int item_index = 0;
		for (int i = 0; i < word_active_info.active_count; ++i)
		{
			contentparam.item_list[item_index].item_id = word_info_cfg->exchange_item.item_id;
			contentparam.item_list[item_index].num = word_info_cfg->exchange_item.num;
			contentparam.item_list[item_index].is_bind = (word_info_cfg->exchange_item.is_bind) ? 1 : 0;
			contentparam.item_list[item_index].invalid_time = reward_item_base->CalInvalidTime();

			++item_index;

			if (item_index >= MAX_ATTACHMENT_ITEM_NUM)
			{
				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_fanfan_exchange_word_reward_content, index);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}

				item_index = 0;
				contentparam.Reset();
			}
		}

		if (item_index > 0)
		{
			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_fanfan_exchange_word_reward_content, index);
			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		{
			// 可以把奖励叠加的算法，较繁琐，不用
			/*int total_item_num = word_info_cfg->exchange_item.num * word_active_info.active_count;
			int pile_count = 0;

			pile_count = total_item_num / reward_item_base->GetPileLimit();
			if (total_item_num % reward_item_base->GetPileLimit() != 0)
			{
				++ pile_count;
			}

			static MailContentParam contentparam; contentparam.Reset();
			int item_index = 0;

			contentparam.item_list[item_index].item_id = word_info_cfg->exchange_item.item_id;
			contentparam.item_list[item_index].num = total_item_num - reward_item_base->GetPileLimit() * (pile_count - 1);
			contentparam.item_list[item_index].is_bind = (word_info_cfg->exchange_item.is_bind) ? 1 : 0;
			contentparam.item_list[item_index].invalid_time = reward_item_base->CalInvalidTime();

			++ item_index;

			for (int i = 1; i < pile_count; ++ i)
			{
				contentparam.item_list[item_index].item_id = word_info_cfg->exchange_item.item_id;
				contentparam.item_list[item_index].num = reward_item_base->GetPileLimit();
				contentparam.item_list[item_index].is_bind = (word_info_cfg->exchange_item.is_bind) ? 1 : 0;
				contentparam.item_list[item_index].invalid_time = reward_item_base->CalInvalidTime();

				++ item_index;
				if (item_index >= MAX_ATTACHMENT_ITEM_NUM)
				{
					int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_fanfan_exchange_word_reward_content, index);
					if (length > 0)
					{
						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}

					item_index = 0;
					contentparam.Reset();
				}
			}

			if (item_index > 0)
			{
				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_fanfan_exchange_word_reward_content, index);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}*/
		}

		// 日志
		if (is_first_log)
		{
			gamelog::g_log_roleactivity.buff_printf("RoleActivity::RACheckFanFanGiveReward user[%d, %s] give_reward: ", m_role->GetUID(), m_role->GetName());
			is_first_log = false;
		}

		gamelog::g_log_roleactivity.buff_printf("(index[%d], reward_count[%d], reward[%s]) ",
			index, word_active_info.active_count, ItemConfigDataLog(&word_info_cfg->exchange_item, NULL));

		// 清零激活次数，避免下次重复领
		word_active_info.active_count = 0;
	}

	if (is_reward)
	{
		gamelog::g_log_roleactivity.commit_buff(LL_INFO);
	}
}

void RoleActivity::OnRAContinueChongzhiOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI);

	switch (opera_type)
	{
	case Protocol::RA_CONTINUE_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAContinueChongzhiActivityInfo();
	}
	break;

	case Protocol::RA_CONTINUE_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnRAContinueChongzhiFetchReward(param1);
	}
	break;

	case Protocol::RA_CONTINUE_CHONGZHI_OPEAR_TYPE_FETCH_EXTRA_REWARD:
	{
		this->OnRAContinueChongzhiFetchExtraReward();
	}
	break;
	}
}

void RoleActivity::OnRAContinueChongzhiAddChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI);

	m_activity_info.ra_continue_chongzhi_today_chongzhi += (unsigned int)chongzhi;

	if (m_activity_info.ra_continue_chongzhi_is_activity_over)
	{
		this->SendRAContinueChongzhiActivityInfo();
		return;
	}

	// 获取当前天
	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI), EngineAdapter::Instance().Time()) + 1;

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindex(day_index);
	if (NULL == continue_chongzhi_info_cfg)
	{
		return;
	}

	if (m_activity_info.ra_continue_chongzhi_today_chongzhi >= continue_chongzhi_info_cfg->need_chongzhi && m_activity_info.ra_continue_chongzhi_days < day_index)
	{
		m_activity_info.ra_continue_chongzhi_days = day_index;

		// 激活特殊奖励
		if (m_activity_info.ra_continue_chongzhi_days == LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiFetchExtraRewardNeedDays())
		{
			m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag |= (1 << 0);
		}

		// 激活每日充值达标奖励
		m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag |= (1 << day_index);
	}

	this->SendRAContinueChongzhiActivityInfo();
}

void RoleActivity::SendRAContinueChongzhiActivityInfo()
{
	static Protocol::SCRAContinueChongzhiInfo cczi;
	cczi.today_chongzhi = m_activity_info.ra_continue_chongzhi_today_chongzhi;
	cczi.can_fetch_reward_flag = m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag;
	cczi.has_fetch_reward_falg = m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag;
	cczi.continue_chongzhi_days = m_activity_info.ra_continue_chongzhi_days;
	cczi.is_activity_over = m_activity_info.ra_continue_chongzhi_is_activity_over;
	cczi.reserve_sh = 0;

	unsigned int send_len = sizeof(cczi);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cczi, send_len);
}

void RoleActivity::OnRAContinueChongzhiFetchReward(int day_index)
{
	if (day_index <= 0 || day_index > RA_CONTINUE_CHONGZHI_MAX_DAY_INDEX)
	{
		return;
	}

	if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag & (1 << day_index)))	// 对应的位为1代表可领取
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_HAS_FETCH);
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindex(day_index);
	if (NULL == continue_chongzhi_info_cfg)
	{
		return;
	}

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_chongzhi_info_cfg->reward_item.item_id);
	if (NULL == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	{
		return;
	}

	if (reward_item_base->GetPileLimit() <= 0) return;

	int need_empty_slot_num = 1;
	need_empty_slot_num = continue_chongzhi_info_cfg->reward_item.num / reward_item_base->GetPileLimit();
	if (continue_chongzhi_info_cfg->reward_item.num % reward_item_base->GetPileLimit() > 0)
	{
		++need_empty_slot_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->Put(continue_chongzhi_info_cfg->reward_item, PUT_REASON_CONTINUE_CHONGZHI_FETCH_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag |= (1 << day_index);

	this->SendRAContinueChongzhiActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAContinueChongzhiFetchReward::user[%d, %s], index[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), day_index, ItemConfigDataLog(&continue_chongzhi_info_cfg->reward_item, NULL));
}

void RoleActivity::OnRAContinueChongzhiFetchExtraReward()
{
	if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag & (1 << 0)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag & (1 << 0)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_HAS_FETCH);
		return;
	}

	const ItemConfigData & item_data = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChonghziExtraReward();

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(item_data.item_id);
	if (NULL == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	{
		return;
	}

	if (reward_item_base->GetPileLimit() <= 0) return;

	int need_empty_slot_num = 1;
	need_empty_slot_num = item_data.num / reward_item_base->GetPileLimit();
	if (item_data.num % reward_item_base->GetPileLimit() > 0)
	{
		++need_empty_slot_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->Put(item_data, PUT_REASON_CONTINUE_CHONGZHI_FETCH_EXTRA_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag |= (1 << 0);	// 将特殊奖励领取标记置0

	this->SendRAContinueChongzhiActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAContinueChongzhiFetchExtraReward::user[%d, %s], index[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), 0, ItemConfigDataLog(&item_data, NULL));
}

void RoleActivity::OnRAContinueConsumeOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME);

	switch (opera_type)
	{
	case Protocol::RA_CONTINUME_CONSUME_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAContinueConsumeActivityInfo();
	}
	break;

	case Protocol::RA_CONTINUE_CONSUME_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnRAContinueConsumeFetchTodayReward();
	}
	break;

	case Protocol::RA_CONTINUE_CONSUME_OPEAR_TYPE_FETCH_EXTRA_REWARD:
	{
		this->OnRAContinueConsumeFetchExtraReward();
	}
	break;
	}
}

void RoleActivity::OnRAContinueConsumeConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME);

	unsigned int old_total_gold = m_activity_info.ra_continue_consume_today_consume_gold_total;
	m_activity_info.ra_continue_consume_today_consume_gold_total += consume_gold;
	m_activity_info.ra_continue_consume_cur_consume_gold += consume_gold;

	m_activity_info.ra_continue_consume_the_last_time_consume_day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME), EngineAdapter::Instance().Time()) + 1;

	const RandActivityContinueConsumeRewardConfig * continue_consume_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeRewardInfoWithdayindex(m_activity_info.ra_continue_consume_the_last_time_consume_day_index);
	if (NULL == continue_consume_reward_cfg)
	{
		return;
	}

	if ((m_activity_info.ra_continue_consume_today_consume_gold_total >= continue_consume_reward_cfg->need_consume_gold) && (old_total_gold < continue_consume_reward_cfg->need_consume_gold))
	{
		++m_activity_info.ra_continue_consume_total_days;
		int need_days = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeFetchExtraRewardNeedDays();
		if (need_days <= 0)
		{
			return;
		}

		if ((m_activity_info.ra_continue_consume_days % need_days) == (need_days - 1))
		{
			++m_activity_info.ra_continue_consume_extra_reward_num;
		}

		++m_activity_info.ra_continue_consume_days;
	}

	this->SendRAContinueConsumeActivityInfo();
}

void RoleActivity::SendRAContinueConsumeActivityInfo()
{
	static Protocol::SCRAContinueConsumeInfo cci;
	cci.today_consume_gold_total = m_activity_info.ra_continue_consume_today_consume_gold_total;
	cci.cur_consume_gold = m_activity_info.ra_continue_consume_cur_consume_gold;
	cci.continue_consume_total_days = m_activity_info.ra_continue_consume_total_days;
	cci.continue_consume_days = m_activity_info.ra_continue_consume_days;
	cci.current_day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME), EngineAdapter::Instance().Time()) + 1;
	cci.extra_reward_num = m_activity_info.ra_continue_consume_extra_reward_num;

	unsigned int send_len = sizeof(cci);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cci, send_len);
}

void RoleActivity::OnRAContinueConsumeFetchTodayReward()
{
	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME), EngineAdapter::Instance().Time()) + 1;
	if (m_activity_info.ra_continue_consume_the_last_time_consume_day_index != day_index)
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CONSUME_NOT_CONSUME_ANY_GOLD);
		return;
	}

	const RandActivityContinueConsumeRewardConfig * continue_consume_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeRewardInfoWithdayindex(day_index);
	if (NULL == continue_consume_reward_cfg)
	{
		return;
	}

	if (m_activity_info.ra_continue_consume_cur_consume_gold < continue_consume_reward_cfg->need_consume_gold)
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CONSUME_NOT_REACH_NEED_CONSUME_GOLD);
		return;
	}

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_consume_reward_cfg->reward_item.item_id);
	if (NULL == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	{
		return;
	}

	if (continue_consume_reward_cfg->need_consume_gold <= 0 || reward_item_base->GetPileLimit() <= 0) return;

	int reward_num = m_activity_info.ra_continue_consume_cur_consume_gold / continue_consume_reward_cfg->need_consume_gold;

	int need_empty_slot_num = 1;
	need_empty_slot_num = (continue_consume_reward_cfg->reward_item.num * reward_num) / reward_item_base->GetPileLimit();
	if (continue_consume_reward_cfg->reward_item.num % reward_item_base->GetPileLimit() > 0)
	{
		++need_empty_slot_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	for (int i = 0; i < reward_num; i++)
	{
		m_role->GetKnapsack()->Put(continue_consume_reward_cfg->reward_item, PUT_REASON_CONTINUE_CONSUME_FETCH_REWARD);
	}

	int consume_gold_to_log = m_activity_info.ra_continue_consume_cur_consume_gold;
	m_activity_info.ra_continue_consume_cur_consume_gold -= (reward_num * continue_consume_reward_cfg->need_consume_gold);
	if (m_activity_info.ra_continue_consume_cur_consume_gold < 0)
	{
		m_activity_info.ra_continue_consume_cur_consume_gold = 0;
	}

	this->SendRAContinueConsumeActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAContinueConsumeFetchTodayReward::user[%d, %s], reward_num[%d] reward_item[%s], day_index[%d], need_consume_gold[%d], real_consume_gold[%d]",
		m_role->GetUID(), m_role->GetName(), reward_num, ItemConfigDataLog(&continue_consume_reward_cfg->reward_item, NULL), day_index, continue_consume_reward_cfg->need_consume_gold, consume_gold_to_log);
}

void RoleActivity::OnRAContinueConsumeFetchExtraReward()
{
	if (m_activity_info.ra_continue_consume_extra_reward_num <= 0)
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CONSUME_REWARD_NOT_ACTIVE);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(m_activity_info.ra_continue_consume_extra_reward_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const ItemConfigData * item_data = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeExtraReward();
	if (NULL == item_data)
	{
		return;
	}

	for (int i = 0; i < m_activity_info.ra_continue_consume_extra_reward_num; ++i)
	{
		m_role->GetKnapsack()->Put(*item_data, PUT_REASON_CONTINUE_CONSUME_FETCH_EXTRA_REWARD);
	}

	int reward_count_to_log = m_activity_info.ra_continue_consume_extra_reward_num;
	m_activity_info.ra_continue_consume_extra_reward_num = 0;

	this->SendRAContinueConsumeActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAContinueConsumeFetchExtraReward::user[%d, %s], reward_item[%s], reward_count[%d]",
		m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(item_data, NULL), reward_count_to_log);
}

void RoleActivity::RACheckContinueChongzhiGiveReward()
{
	bool is_first_log = false;

	// 邮箱发放特殊奖励
	if (0 != (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag & (1 << 0)) &&
		0 == (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag & (1 << 0)))
	{
		const ItemConfigData & item_data = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChonghziExtraReward();
		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(item_data.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = item_data.item_id;
			contentparam.item_list[0].num = item_data.num;
			contentparam.item_list[0].is_bind = (item_data.is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_continue_chongzhi_reward_content, RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI);
			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				is_first_log = true;

				gamelog::g_log_rand_activity.buff_printf("RACheckContinueChongzhiGiveReward::user[%d, %s], index[%d], reward_item[%s] ",
					m_role->GetUID(), m_role->GetName(), 0, ItemConfigDataLog(&item_data, NULL));
			}
		}
	}

	// 通过邮箱发放达标未领取奖励
	for (int index = 1; index <= m_activity_info.ra_continue_chongzhi_days; ++index)
	{
		if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag & (1 << index)))	// 奖励未达标
		{
			break;
		}

		if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag & (1 << index)))	// 奖励已领取
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();
		const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindex(index);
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

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_continue_chongzhi_reward_content, RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI);
			if (length > 0)
			{

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				if (!is_first_log)
				{
					is_first_log = true;

					gamelog::g_log_rand_activity.buff_printf("RACheckContinueChongzhiGiveReward::user[%d, %s], reward: ",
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

	m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag = 0;
	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag = 0;
}

void RoleActivity::RACheckContinueChongzhiGiveRewardChu()
{
	bool is_first_log = false;

	// 通过邮箱发放达标未领取奖励
	for (int index = 1; index <= m_activity_info.ra_continue_chongzhi_days_chu; ++index)
	{
		if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_chu & (1 << index)))	// 奖励未达标
		{
			break;
		}

		if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_chu & (1 << index)))	// 奖励已领取
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();
		const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindexChu(index, false, true);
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

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_continue_chongzhi_reward_content, RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_CHU);
			if (length > 0)
			{

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				if (!is_first_log)
				{
					is_first_log = true;

					gamelog::g_log_rand_activity.buff_printf("RACheckContinueChongzhiGiveRewardChu::user[%d, %s], reward: ",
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

	m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_chu = 0;
	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_chu = 0;
}

void RoleActivity::RACheckContinueChongzhiGiveRewardGao()
{
	bool is_first_log = false;

	// 通过邮箱发放达标未领取奖励
	for (int index = 1; index <= m_activity_info.ra_continue_chongzhi_days_gao; ++index)
	{
		if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_gao & (1 << index)))	// 奖励未达标
		{
			break;
		}

		if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_gao & (1 << index)))	// 奖励已领取
		{
			continue;
		}

		static MailContentParam contentparam; contentparam.Reset();
		const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindexGao(index, false, true);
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

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_continue_chongzhi_reward_content, RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_GAO);
			if (length > 0)
			{

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				if (!is_first_log)
				{
					is_first_log = true;

					gamelog::g_log_rand_activity.buff_printf("RACheckContinueChongzhiGiveRewardGao::user[%d, %s], reward: ",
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

	m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_gao = 0;
	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_gao = 0;
}

void RoleActivity::RACheckContinueConsumeGiveReward(bool is_activity_over)
{
	bool is_first_log = false;

	const RandActivityContinueConsumeRewardConfig * continue_consume_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeRewardInfoWithdayindex(m_activity_info.ra_continue_consume_the_last_time_consume_day_index);
	if (NULL == continue_consume_reward_cfg)
	{
		return;
	}

	if (m_activity_info.ra_continue_consume_cur_consume_gold < continue_consume_reward_cfg->need_consume_gold)
	{
		return;
	}

	if (continue_consume_reward_cfg->need_consume_gold <= 0) return;

	int reward_num = m_activity_info.ra_continue_consume_cur_consume_gold / continue_consume_reward_cfg->need_consume_gold;

	static MailContentParam contentparam; contentparam.Reset();
	const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_consume_reward_cfg->reward_item.item_id);
	if (NULL != reward_item_base)
	{
		contentparam.item_list[0].item_id = continue_consume_reward_cfg->reward_item.item_id;
		contentparam.item_list[0].num = continue_consume_reward_cfg->reward_item.num * reward_num;
		contentparam.item_list[0].is_bind = (continue_consume_reward_cfg->reward_item.is_bind) ? 1 : 0;
		contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_continue_consume_reward_content, RAND_ACTIVITY_TYPE_CONTINUE_CONSUME);
		if (length > 0)
		{
			m_activity_info.ra_continue_consume_cur_consume_gold = 0;

			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			is_first_log = true;

			gamelog::g_log_rand_activity.buff_printf("RACheckContinueConsumeGiveReward::user[%d, %s] reward_num[%d] reward_item[%s] ",
				m_role->GetUID(), m_role->GetName(), reward_num, ItemConfigDataLog(&continue_consume_reward_cfg->reward_item, NULL));
		}
	}

	// 邮箱发放特殊奖励
	if (m_activity_info.ra_continue_consume_extra_reward_num > 0 && is_activity_over)
	{
		const ItemConfigData * item_data = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeExtraReward();
		if (NULL == item_data)
		{
			return;
		}

		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(item_data->item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = item_data->item_id;
			contentparam.item_list[0].num = item_data->num * m_activity_info.ra_continue_consume_extra_reward_num;
			contentparam.item_list[0].is_bind = (item_data->is_bind) ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_continue_consume_reward_content, RAND_ACTIVITY_TYPE_CONTINUE_CONSUME);
			if (length > 0)
			{
				int reward_count_to_log = m_activity_info.ra_continue_consume_extra_reward_num;
				m_activity_info.ra_continue_consume_extra_reward_num = 0;

				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				if (!is_first_log)
				{
					is_first_log = true;
					gamelog::g_log_rand_activity.buff_printf("RACheckContinueConsumeGiveReward::user[%d, %s], ", m_role->GetUID(), m_role->GetName());
				}

				gamelog::g_log_rand_activity.buff_printf("extra_reward_item[%s], extra_reward_count[%d]", ItemConfigDataLog(item_data, NULL), reward_count_to_log);
			}
		}
	}

	if (is_first_log)
	{
		gamelog::g_log_rand_activity.commit_buff(LL_INFO);
	}
}

void RoleActivity::OnRaArmyDayOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ARMY_DAY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ARMY_DAY);

	switch (opera_type)
	{
	case Protocol::RA_ARMY_DAY_OPERA_TYPE_INFO:
	{
		this->SendArmyDayInfo();
	}
	break;

	case Protocol::RA_ARMY_DAY_OPERA_TYPE_EXCHANGE_FLAG:
	{
		this->OnRaArmyDayExchangeFlag(param1);
	}
	break;

	case Protocol::RA_ARMY_DAY_OPERA_TYPE_EXCHANGE_ITEM:
	{
		this->OnRaArmyDayExchangeItem(param1);
	}
	break;
	}
}

void RoleActivity::SendArmyDayInfo()
{
	RandActivityArmyDay * army_day_activity = (RandActivityArmyDay *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_ARMY_DAY);
	if (NULL == army_day_activity)
	{
		return;
	}

	Protocol::SCRAArmyDayInfo cmd;

	cmd.belong_army_side = m_activity_info.ra_army_day_belong_army_side;
	cmd.exchange_flag = m_activity_info.ra_army_day_active_degree_exchange_flag;
	UNSTD_STATIC_CHECK(sizeof(cmd.army_day_own_flags_list) == sizeof(m_activity_info.ra_army_day_flags_list));
	memcpy(cmd.army_day_own_flags_list, m_activity_info.ra_army_day_flags_list, sizeof(cmd.army_day_own_flags_list));
	memcpy(cmd.army_day_own_score_list, m_activity_info.ra_army_day_score_list, sizeof(cmd.army_day_own_score_list));

	army_day_activity->GetAllArmyScoreInfoList(cmd.army_day_all_score_list);

	unsigned int send_len = sizeof(cmd);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, send_len);
}

void RoleActivity::OnRaArmyDayExchangeFlag(int seq)
{
	if (seq < 0 || seq >= RA_ARMY_DAY_ACTIVE_DEGREE_EXCHANGE_NUM)
	{
		return;
	}

	if (0 != (m_activity_info.ra_army_day_active_degree_exchange_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_ARMY_DAY_EXCHANGE_LIMIT);
		return;
	}

	const RandActivityArmyDayExchangeFlagConfig *flag_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetArmyDayExhangeFlagCfg(seq);
	if (NULL == flag_cfg)
	{
		return;
	}

	if (m_role->GetActiveDegree()->GetTotalDegree() < flag_cfg->need_active_degree)
	{
		m_role->NoticeNum(errornum::EN_ARMY_DAY_ACTIVITY_DEGREE_NOT_ENOUGH);
		return;
	}

	RandActivityArmyDay *army_day_activity = (RandActivityArmyDay *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_ARMY_DAY);
	if (NULL == army_day_activity)
	{
		return;
	}

	// 消耗、给予
	m_activity_info.ra_army_day_active_degree_exchange_flag |= (1 << seq);

	for (int i = 0; i < flag_cfg->reward_flag_num && RA_ARMY_DAY_ARMY_SIDE_NUM > 0; ++i)
	{

		int rand_army_side = rand() % RA_ARMY_DAY_ARMY_SIDE_NUM;

		++m_activity_info.ra_army_day_flags_list[rand_army_side];
	}

	this->SendArmyDayInfo();
}

void RoleActivity::OnRaArmyDayExchangeItem(int army_side)
{
	if (army_side < 0 || army_side >= RA_ARMY_DAY_ARMY_SIDE_NUM)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityArmyDayExchangeItemConfig *exchange_item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetArmyDayExhangeItemCfg(army_side);
	if (NULL == exchange_item_cfg)
	{
		return;
	}

	RandActivityArmyDay *army_day_activity = (RandActivityArmyDay *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_ARMY_DAY);
	if (NULL == army_day_activity)
	{
		return;
	}

	// 消耗、给予
	int temp = m_activity_info.ra_army_day_flags_list[army_side] - 1;
	if (temp < 0)
	{
		m_role->NoticeNum(errornum::EN_ARMY_DAY_FLAG_NOT_ENOUGH);
		return;
	}

	--m_activity_info.ra_army_day_flags_list[army_side];
	++m_activity_info.ra_army_day_score_list[army_side];
	army_day_activity->OnAddArmyScore(army_side, 1);

	if (!m_role->GetKnapsack()->Put(exchange_item_cfg->reward_item, PUT_REASON_ARMY_DAY_EXCHANGE_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	this->OnRaArmyDayCalBelongSide();
	this->SendArmyDayInfo();
}

void RoleActivity::OnRaArmyDayCalBelongSide()
{
	int belong_side = INVALID_ARMY_SIDE;
	int max_score_count = 0;

	for (int i = 0; i < RA_ARMY_DAY_ARMY_SIDE_NUM; ++i)
	{
		if (m_activity_info.ra_army_day_score_list[i] > max_score_count)
		{
			max_score_count = m_activity_info.ra_army_day_score_list[i];
			belong_side = i;
		}
	}

	m_activity_info.ra_army_day_belong_army_side = belong_side;
}

void RoleActivity::OnRaCheckArmyDayWinnerGiveReward()
{
	if (INVALID_ARMY_SIDE == m_activity_info.ra_army_day_belong_army_side)
	{
		return;
	}

	RandActivityArmyDay *army_day_activity = (RandActivityArmyDay *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_ARMY_DAY);
	if (NULL == army_day_activity)
	{
		return;
	}

	if (INVALID_ARMY_SIDE != army_day_activity->GetWinAmrySide() && m_activity_info.ra_army_day_belong_army_side == army_day_activity->GetWinAmrySide())
	{
		const ItemConfigData reward_item = LOGIC_CONFIG->Instance()->GetRandActivityCfg().GetArmyDayWinReward();

		static MailContentParam contentparam; contentparam.Reset();
		contentparam.item_list[0].item_id = reward_item.item_id;
		contentparam.item_list[0].num = reward_item.num;
		contentparam.item_list[0].is_bind = reward_item.is_bind;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_army_day_win_army_reward_content);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRaArmyDayGiveWinSideReward::user[%d, %s], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&reward_item, NULL));
		}

		m_activity_info.ra_army_day_belong_army_side = INVALID_ARMY_SIDE;		// 领取后重置以免重复领取
	}
}

void RoleActivity::OnRACirculationChongzhiOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI);

	switch (opera_type)
	{
	case Protocol::RA_CIRCULATION_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRACirculationChongzhiActivityInfo();
	}
	break;

	case Protocol::RA_CIRCULATION_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnRACirculationChongzhiFetchReward(param1);
	}
	break;
	}
}

void RoleActivity::OnRACirculationChongzhiChongzhiGold(int chongzhi_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI);

	m_activity_info.ra_circulation_chongzhi_total_chongzhi += chongzhi_gold;
	m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold += chongzhi_gold;

	this->SendRACirculationChongzhiActivityInfo();
}

void RoleActivity::SendRACirculationChongzhiActivityInfo()
{
	static Protocol::SCRACirculationChongzhiInfo cci;
	cci.total_chongzhi = m_activity_info.ra_circulation_chongzhi_total_chongzhi;
	cci.cur_chongzhi = m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold;

	unsigned int send_len = sizeof(cci);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cci, send_len);
}

void RoleActivity::OnRACirculationChongzhiFetchReward(int reward_seq)
{
	const RandActivityCirculationChongzhiStageRewardConfig * reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetCirculationChongzhiRewardCfg(reward_seq);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold < reward_cfg->need_chongzhi_gold)
	{
		m_role->NoticeNum(errornum::EN_CIRCULATION_CHONGZHI_NOT_REACH_NEED_CHONGZHI_GOLD);
		return;
	}

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
	if (NULL == reward_item_base)
	{
		return;
	}

	if (reward_cfg->need_chongzhi_gold <= 0) return;
	int reward_num = m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold / reward_cfg->need_chongzhi_gold;
	int can_reward_num = reward_item_base->GetPileLimit() / reward_cfg->reward_item.num;

	reward_num = reward_num > can_reward_num ? can_reward_num : reward_num;

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	ItemConfigData item_to_give(reward_cfg->reward_item.item_id, reward_cfg->reward_item.is_bind, reward_num * reward_cfg->reward_item.num);

	m_role->GetKnapsack()->Put(item_to_give, PUT_REASON_CIRCULATION_CHONGZHI_FETCH_REWARD);

	int chongzhi_gold_to_log = m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold;
	m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold -= (reward_num * reward_cfg->need_chongzhi_gold);

	if (m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold < 0)
	{
		m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold = 0;
	}

	this->SendRACirculationChongzhiActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRACirculationChongzhiFetchReward::user[%d, %s], reward_num[%d] reward_item[%s], reward_seq[%d], need_chongzhi_gold[%d], real_chongzhi_gold[%d]",
		m_role->GetUID(), m_role->GetName(), reward_num, ItemConfigDataLog(&reward_cfg->reward_item, NULL), reward_seq, reward_cfg->need_chongzhi_gold, chongzhi_gold_to_log);
}

void RoleActivity::RACheckCirculationChongzhiGiveReward()
{
	const RandActivityCirculationChongzhiStageRewardConfig * reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetCirculationChongzhiRewardCfg(0);		// 默认只给首个物品奖励
	if (NULL == reward_cfg)
	{
		return;
	}

	if (m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold < reward_cfg->need_chongzhi_gold)
	{
		return;
	}

	if (reward_cfg->need_chongzhi_gold <= 0) return;
	int reward_num = m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold / reward_cfg->need_chongzhi_gold;

	static MailContentParam contentparam; contentparam.Reset();
	const ItemBase *reward_item_base = ITEMPOOL->GetItem(reward_cfg->reward_item.item_id);
	if (NULL != reward_item_base && reward_item_base->GetPileLimit() > 0)
	{
		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_circulation_chongzhi_reward_content, RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI);
		if (length > 0)
		{
			int real_item_count = reward_cfg->reward_item.num * reward_num;
			int pile_limit = reward_item_base->GetPileLimit();
			int mail_count = real_item_count / (MAX_ATTACHMENT_ITEM_NUM * pile_limit) + 1;

			for (int i = 0; i < mail_count; ++i)
			{
				bool is_send_finish = false;
				for (int item_count = 0; item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
				{
					ItemConfigData put_item(reward_cfg->reward_item);
					if (real_item_count > pile_limit)
					{
						put_item.num = pile_limit;
						real_item_count -= pile_limit;

						contentparam.AddItem(put_item);
					}
					else
					{
						put_item.num = real_item_count;

						contentparam.AddItem(put_item);

						is_send_finish = true;
						break;
					}
				}

				MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, contentparam);

				contentparam.item_count = 0;
				memset(contentparam.item_list, 0, sizeof(contentparam.item_list));

				if (is_send_finish)
				{
					break;
				}
			}

			gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckCirculationChongzhiGiveReward::user[%d, %s] reward_num[%d] reward_item[%s] ",
				m_role->GetUID(), m_role->GetName(), reward_num, ItemConfigDataLog(&reward_cfg->reward_item, NULL));
		}
	}

	m_activity_info.ra_circulation_chongzhi_cur_chongzhi_gold = 0;
}

void RoleActivity::OnRAExtremeLuckyOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXTREME_LUCKY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXTREME_LUCKY);

	switch (opera_type)
	{
	case Protocol::RA_EXTREME_LUCKY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAExtremeLuckyAllInfo();
	}
	break;

	case Protocol::RA_EXTREME_LUCKY_OPERA_TYPE_GLOD_FLUSH:
	{
		this->OnRAExtremeLuckyFlush(false);
	}
	break;

	case Protocol::RA_EXTREME_LUCKY_OPERA_TYPE_DRAW:
	{
		this->OnRAExtremeLuckyDraw();
	}
	break;

	case Protocol::RA_EXTREME_LUCKY_OPREA_TYPE_AUTO_FLUSH:
	{
		this->ExtremeLuckyCheckAndFlush();
	}
	break;

	case Protocol::RA_EXTREME_LUCKY_OPREA_TYPE_FETCH_REWARD:
	{
		this->RAExtremeLuckyCheckReturnReward(param1);
	}
	break;
	}
}

void RoleActivity::SendRAExtremeLuckyAllInfo()
{
	Protocol::SCRAExtremeLuckyAllInfo cmd;
	cmd.next_flush_timestamp = m_activity_info.ra_extreme_lucky_next_flush_timestamp;
	cmd.free_draw_times = m_activity_info.ra_extreme_lucky_day_free_draw_times;
	cmd.cur_total_draw_times = m_activity_info.ra_extreme_lucky_cur_total_draw_times;
	cmd.gold_draw_times = m_activity_info.ra_extreme_lucky_cur_gold_draw_times;
	cmd.total_draw_times = m_activity_info.ra_extreme_lucky_total_draw_times;
	cmd.return_reward_flag = m_activity_info.ra_extreme_lucky_return_reward_flag;
	memcpy(cmd.cur_item_info_list, m_activity_info.ra_extreme_lucky_item_list, sizeof(cmd.cur_item_info_list));

	unsigned int send_len = sizeof(cmd);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&cmd, send_len);
}

void RoleActivity::SendRAExtremeLuckySingleInfo(int index)
{
	Protocol::SCRAExtremeLuckySingleInfo cmd;
	cmd.cur_total_draw_times = m_activity_info.ra_extreme_lucky_cur_total_draw_times;
	cmd.gold_draw_times = m_activity_info.ra_extreme_lucky_cur_gold_draw_times;
	cmd.free_draw_times = m_activity_info.ra_extreme_lucky_day_free_draw_times;
	cmd.total_draw_times = m_activity_info.ra_extreme_lucky_total_draw_times;
	cmd.return_reward_flag = m_activity_info.ra_extreme_lucky_return_reward_flag;
	memcpy(&cmd.single_item_info, &m_activity_info.ra_extreme_lucky_item_list[index], sizeof(cmd.single_item_info));

	unsigned int length = sizeof(cmd);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char *)&cmd, length);
}

void RoleActivity::OnRAExtremeLuckyFlush(bool is_free)
{
	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	int flush_need_gold = 0;
	unsigned int time_now = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (is_free)
	{
		if (m_activity_info.ra_extreme_lucky_next_flush_timestamp > time_now)
		{
			return;
		}
	}
	else
	{
		flush_need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetExtremeLuckyFlushNeedGold();

		if (flush_need_gold <= 0 || !knapsack->GetMoney()->GoldMoreThan(flush_need_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	RandActivityExtremeLucky *exterme_lucky_act = (RandActivityExtremeLucky *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_EXTREME_LUCKY);
	if (NULL == exterme_lucky_act)
	{
		return;
	}

	static RAExtremeLuckyRewardInfo temp_list[RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT];
	memset(temp_list, 0, sizeof(temp_list));

	const int server_flush_times = exterme_lucky_act->GetServerFlushTimes();

	if (!LOGIC_CONFIG->GetRandActivityCfg().GetExtremLuckyFlushRewardList(m_activity_info.ra_extreme_lucky_flush_times, temp_list,
		RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT, server_flush_times))
	{
		return;
	}

	// 消耗
	if (is_free)
	{
		m_activity_info.ra_extreme_lucky_next_flush_timestamp = time_now + RA_EXTREME_LUCKY_NEXT_FLUSH_INTERVAL * SECOND_PER_HOUR;
	}
	else
	{
		if (!knapsack->GetMoney()->UseGold(flush_need_gold, "OnRAExtremeLuckyFlush"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		//增加全服次数
		exterme_lucky_act->AddServerFlushTimes(1);

		++m_activity_info.ra_extreme_lucky_flush_times;
	}

	m_activity_info.ra_extreme_lucky_cur_total_draw_times = 0;		// 重置当前抽奖次数
	m_activity_info.ra_extreme_lucky_cur_gold_draw_times = 0;
	memcpy(m_activity_info.ra_extreme_lucky_item_list, temp_list, sizeof(m_activity_info.ra_extreme_lucky_item_list));

	this->SendRAExtremeLuckyAllInfo();
}

void RoleActivity::OnRAExtremeLuckyForceFlush()
{
	RandActivityExtremeLucky *exterme_lucky_act = (RandActivityExtremeLucky *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_EXTREME_LUCKY);
	if (NULL == exterme_lucky_act)
	{
		return;
	}

	static RAExtremeLuckyRewardInfo temp_list[RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT];
	memset(temp_list, 0, sizeof(temp_list));

	const int server_flush_times = exterme_lucky_act->GetServerFlushTimes();

	if (!LOGIC_CONFIG->GetRandActivityCfg().GetExtremLuckyFlushRewardList(m_activity_info.ra_extreme_lucky_flush_times, temp_list,
		RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT, server_flush_times))
	{
		return;
	}

	exterme_lucky_act->AddServerFlushTimes(1);

	++m_activity_info.ra_extreme_lucky_flush_times;
	m_activity_info.ra_extreme_lucky_cur_total_draw_times = 0;		// 重置当前抽奖次数
	m_activity_info.ra_extreme_lucky_cur_gold_draw_times = 0;

	memcpy(m_activity_info.ra_extreme_lucky_item_list, temp_list, sizeof(m_activity_info.ra_extreme_lucky_item_list));

	this->SendRAExtremeLuckyAllInfo();
}

void RoleActivity::ExtremeLuckyCheckAndFlush()
{
	int valid_count = 0;

	for (int i = 0; i < RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT; ++i)
	{
		if (0 == m_activity_info.ra_extreme_lucky_item_list[i].has_fetch)
		{
			++valid_count;
		}
	}

	if (valid_count <= 0)
	{
		this->OnRAExtremeLuckyForceFlush();
	}
}

void RoleActivity::OnRAExtremeLuckyDraw()
{
	if (m_activity_info.ra_extreme_lucky_cur_total_draw_times >= RA_EXTREME_LUCKY_DRAW_CONSUME_GOLD_CFG_COUNT)
	{
		return;
	}

	int draw_need_glod = LOGIC_CONFIG->GetRandActivityCfg().GetExtremeLuckyDrawConsumeByDrawTimes(m_activity_info.ra_extreme_lucky_cur_gold_draw_times + 1);
	bool is_free = false;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, 1))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (m_activity_info.ra_extreme_lucky_day_free_draw_times < LOGIC_CONFIG->GetRandActivityCfg().GetExtremeLuckyFreeDrawTimes())
	{
		draw_need_glod = 0;
		is_free = true;
	}

	if (draw_need_glod > 0 && !knapsack->GetMoney()->GoldMoreThan(draw_need_glod))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 模拟抽奖
	int total_weight = 0;

	for (int i = 0; i < RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT; ++i)
	{
		if (0 == m_activity_info.ra_extreme_lucky_item_list[i].has_fetch && 0 == m_activity_info.ra_extreme_lucky_item_list[i].invalid)
		{
			total_weight += m_activity_info.ra_extreme_lucky_item_list[i].weight;	// 可抽取的权重
		}
	}

	if (total_weight <= 0)
	{
		return;
	}

	int result_index = -1;
	int rand_weight = rand() % total_weight;

	for (int j = 0; j < RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT; ++j)
	{
		if (0 == m_activity_info.ra_extreme_lucky_item_list[j].invalid && 0 == m_activity_info.ra_extreme_lucky_item_list[j].has_fetch)
		{
			if (rand_weight < m_activity_info.ra_extreme_lucky_item_list[j].weight)
			{
				result_index = j;
				break;
			}

			rand_weight -= m_activity_info.ra_extreme_lucky_item_list[j].weight;
		}
	}

	if (result_index < 0 || result_index >= RA_EXTREME_LUCKY_PER_TURN_REWARD_COUNT)
	{
		return;
	}

	const RandActivityExtremeLuckyDrawRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetExtremeLuckyRewardCfg(m_activity_info.ra_extreme_lucky_item_list[result_index].seq);
	if (NULL == reward_cfg)
	{
		return;
	}

	// 消耗
	{
		if (is_free)
		{
			++m_activity_info.ra_extreme_lucky_day_free_draw_times;
		}
		else
		{
			if (draw_need_glod <= 0 || !knapsack->GetMoney()->UseGold(draw_need_glod, "OnRAExtremeLuckyDraw"))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}

			++m_activity_info.ra_extreme_lucky_cur_gold_draw_times;
			++m_activity_info.ra_extreme_lucky_total_draw_times;
		}

		++m_activity_info.ra_extreme_lucky_cur_total_draw_times;
		m_activity_info.ra_extreme_lucky_item_list[result_index].has_fetch = 1;
	}

	// 给予
	static ChestItemInfo item_list[MODE_1_COUNT];

	item_list[0].item_id = reward_cfg->reward_item.item_id;
	item_list[0].num = reward_cfg->reward_item.num;
	item_list[0].is_bind = reward_cfg->reward_item.is_bind;

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, MODE_1_COUNT, item_list, "RoleActivity::OnRAExtremeLuckyDraw");

	if (reward_cfg->is_rare)
	{
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_extreme_lucky_reward_content,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)reward_cfg->reward_item.item_id);

		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	this->SendRAExtremeLuckySingleInfo(result_index);

	LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_EXTREME_LUCKY, m_role->GetUID(), m_role->GetName(), reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);

}

void RoleActivity::RAExtremeLuckyCheckReturnReward(int seq)
{
	const RandActivityExtremeLuckyReturnRewardStageCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetExtremeLuckyReturnRewardCfg(seq);
	if (NULL != cfg)
	{
		if (m_activity_info.ra_extreme_lucky_total_draw_times < cfg->draw_times)
		{
			return;
		}

		if (0 != (m_activity_info.ra_extreme_lucky_return_reward_flag & (1 << seq)))
		{
			return;
		}

		m_activity_info.ra_extreme_lucky_return_reward_flag |= (1 << seq);
		m_role->GetKnapsack()->PutOrMail(cfg->reward_item, PUT_REASON_EXTREME_LUCKY_RETURN_REWARD);

		this->SendRAExtremeLuckySingleInfo(seq);
	}
}

void RoleActivity::OnRaMiJingXunBao2OperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MIJINGXUNBAO2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MIJINGXUNBAO2);

	switch (opera_type)
	{
	case Protocol::RA_MIJINGXUNBAO_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMiJingXunBao2Info();
	}
	break;

	case Protocol::RA_MIJINGXUNBAO_OPERA_TYPE_TAO:
	{
		this->OnRAMiJingXunBao2Tao(param);
	}
	break;

	}
}

void RoleActivity::OnRAMiJingXunBao2Tao(int type)
{
	if (type < RA_MIJINGXUNBAO_CHOU_TYPE_1 || type >= RA_MIJINGXUNBAO_CHOU_TYPE_MAX)
	{
		return;
	}

	int consume_gold = 0;
	bool is_free_tao = false;
	int tao_times = 0;

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	RandActivityConfig &randactivity_cfg = LOGIC_CONFIG->GetRandActivityCfg();

	unsigned int cooldown_interval = randactivity_cfg.GetMiJingXunBao2Interval() * SECOND_PER_MIN;							// 淘宝冷却时间

	consume_gold = randactivity_cfg.GetMiJingXunBao2TaoGold(type);
	if (consume_gold <= 0)
	{
		return;
	}

	bool has_item = false;
	ItemID item_id = 0;

	if (RA_MIJINGXUNBAO_CHOU_TYPE_1 == type)                    //获得淘宝花费的金币
	{
		tao_times = 1;

		if (nowtime >= m_activity_info.ra_mijingxunbao2_next_free_tao_timestamp)
		{
			is_free_tao = true;
			consume_gold = 0;
		}
	}
	else if (RA_MIJINGXUNBAO_CHOU_TYPE_10 == type)
	{
		tao_times = 10;
	}
	else if (RA_MIJINGXUNBAO_CHOU_TYPE_50 == type)
	{
		tao_times = 50;

		item_id = LOGIC_CONFIG->GetRandActivityCfg().GetMiJingXunBao2TaoItem();
		if (m_role->GetKnapsack()->HasItem(item_id))
		{
			has_item = true;
			consume_gold = 0;
		}
	}
	else
	{
		return;
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int reward_count = tao_times;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, reward_count))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_SPACE);
		return;
	}

	if (reward_count > Protocol::SC_MiJingXunBaoTao_MAX_TIMES)
	{
		return;
	}

	static RandActivityMiJingXunBaoConfig reward_item_list[Protocol::SC_MiJingXunBaoTao_MAX_TIMES];

	bool ret = randactivity_cfg.GetMiJingXunBao2RandomResult(m_activity_info.ra_mijingxunbao2_add_weight_list,
		randactivity_cfg.GetMiJingXunBao2AutoWeightAddCount(), is_free_tao, reward_item_list, reward_count);
	if (!ret)
	{
		return;
	}

	// 物品
	if (RA_MIJINGXUNBAO_CHOU_TYPE_50 == type)
	{
		if (has_item)
		{
			if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, "RoleActivity::OnRAMiJingXunBaoTao2"))
			{
				return;
			}
		}
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRAMiJingXunBaoTao2"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//刷新下次免费淘宝时间
	if (is_free_tao)
	{
		m_activity_info.ra_mijingxunbao2_next_free_tao_timestamp = nowtime + cooldown_interval;
		this->SendRAMiJingXunBao2Info();

		// 免费单抽绑定
		reward_item_list[0].reward_item.is_bind = true;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAMiJingXunBao2Tao user[%d, %s] is_free_tao[%d] consume_gold[%d] type[%d]",
		m_role->GetUID(), m_role->GetName(), (int)is_free_tao, consume_gold, type);

	static Protocol::SCRAMiJingXunBao2TaoResultInfo scramjxbtri;
	scramjxbtri.count = reward_count;

	ChestItemInfo item_list[Protocol::SC_MiJingXunBaoTao_MAX_TIMES];
	int list_num = 0;

	//给予
	for (int i = 0; i < reward_count && i < Protocol::SC_MiJingXunBaoTao_MAX_TIMES; ++i)
	{
		item_list[i].Reset();

		item_list[i].item_id = reward_item_list[i].reward_item.item_id;
		item_list[i].num = reward_item_list[i].reward_item.num;
		item_list[i].is_bind = reward_item_list[i].reward_item.is_bind;

		++list_num;
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, list_num, item_list, "OnRAMiJingXunBaoTao2");

	for (int index = 0; index < reward_count; ++index)
	{
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&reward_item_list[index].reward_item, NULL));

		scramjxbtri.mijingxunbao_tao_seq[index] = reward_item_list[index].seq;
		if (reward_item_list[index].is_rare)
		{
			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_mijingxunbao2_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)reward_item_list[index].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	//发送淘宝获得的物品信息
	{
		int send_len = sizeof(scramjxbtri) - sizeof(scramjxbtri.mijingxunbao_tao_seq[0]) * (Protocol::SC_MiJingXunBaoTao_MAX_TIMES - scramjxbtri.count);
		if (send_len > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbtri, send_len);
		}
	}

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::SendRAMiJingXunBao2Info()
{
	Protocol::SCRAMiJingXunBao2Info scramjxbi;
	scramjxbi.ra_mijingxunbao_next_free_tao_timestamp = m_activity_info.ra_mijingxunbao2_next_free_tao_timestamp;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbi, sizeof(scramjxbi));
}

void RoleActivity::OnRAChongzhiMoneyTree2OperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MONEY_TREE2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MONEY_TREE2);

	switch (opera_type)
	{
	case Protocol::RA_MONEY_TREE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRaMoneyTree2Info();
	}
	break;

	case Protocol::RA_MONEY_TREE_OPERA_TYPE_CHOU:
	{
		this->OnRaMoneyTree2Chou(param);
	}
	break;

	case Protocol::RA_MONEY_TREE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRaMoneyTree2FetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRaMoneyTree2Info()
{
	RandActivityMoneyTree2 *money_tree2_act = (RandActivityMoneyTree2 *)RandActivityManager::Instance().GetRandActivityMoneyTree2();
	if (NULL == money_tree2_act)
	{
		return;
	}

	Protocol::SCRAMoneyTree2Info ramti;
	ramti.server_reward_has_fetch_reward_flag = m_activity_info.ra_money_tree2_server_reward_has_fetch_reward_flag;
	ramti.server_total_money_tree_times = money_tree2_act->GetServerTotalRockMoneyTreeTimes();
	ramti.server_total_pool_gold = money_tree2_act->GetServerTotalPoolGold();

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ramti, sizeof(ramti));
}

void RoleActivity::OnRaMoneyTree2Chou(int times)
{
	if (times <= 0 || times > Protocol::SC_RA_MONEYTREE_CHOU_MAX_COUNT_LIMIT)
	{
		return;
	}

	int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTree2NeedGold() * times;
	if (need_gold <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(times))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 检查消耗
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRaMoneyTree2Chou user[%d, %s], times[%d], need_gold[%d], reward[",
		m_role->GetUID(), m_role->GetName(), times, need_gold);

	static RandActivityMoneyTreeRewardConfig reward_list[Protocol::SC_RA_MONEYTREE_CHOU_MAX_COUNT_LIMIT];

	bool has_got_pool_gold = false;

	for (int i = 0; i < times; ++i)
	{
		const RandActivityMoneyTreeRewardConfig *money_tree_cfg = NULL;
		if (has_got_pool_gold)
		{
			money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomMoneyTree2ItemRewardCfg();
		}
		else
		{
			money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomMoneyTree2RewardCfg();
		}

		if (NULL == money_tree_cfg)
		{
			gamelog::g_log_roleactivity.clear_buff();
			return;
		}

		if (money_tree_cfg->prize_pool_percent > 0)
		{
			has_got_pool_gold = true;
		}

		reward_list[i] = *money_tree_cfg;
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&money_tree_cfg->reward_item, NULL));
	}

	RandActivityMoneyTree2 *money_tree2_act = (RandActivityMoneyTree2 *)RandActivityManager::Instance().GetRandActivityMoneyTree2();
	if (NULL == money_tree2_act)
	{
		return;
	}

	static Protocol::SCRAMoneyTree2ChouResultInfo ramtcri;
	ramtcri.reward_req_list_count = times;

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RoleActivity::OnRaMoneyTree2Chou"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 给予
	int put_into_pool_gold = times * LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTree2IntoGold();

	for (int i = 0; i < times; ++i)
	{
		int reward_gold = 0;
		if (reward_list[i].prize_pool_percent > 0)
		{
			reward_gold = money_tree2_act->GetServerTotalPoolGold() * reward_list[i].prize_pool_percent / 100;

			money_tree2_act->DecTotalPoolGold(reward_gold);
			m_role->GetKnapsack()->GetMoney()->AddGold(reward_gold, "RoleActivity::OnRaMoneyTree2Chou");
		}
		else
		{
			m_role->GetKnapsack()->Put(reward_list[i].reward_item, PUT_REASON_RA_MONEY_TREE2_REWARD);
		}

		ramtcri.reward_req_list[i] = static_cast<char>(reward_list[i].seq);

		if (reward_list[i].is_broadcast) // 配置了需要发传闻
		{
			// 传闻
			int length = 0;

			if (reward_list[i].prize_pool_percent > 0)	// 元宝
			{
				length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_money_tree2_reward_content_gold,
					m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_MONEY_TREE2, (money_tree2_act->GetServerTotalPoolGold() * reward_list[i].prize_pool_percent / 100));
			}
			else	// 道具
			{
				length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_money_tree2_reward_content_item,
					m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_MONEY_TREE2, reward_list[i].reward_item.item_id);
			}

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_roleactivity.buff_printf("(%s) (gold: %d), ", ItemConfigDataLog(&reward_list[i].reward_item, NULL), reward_gold);
	}

	int len = sizeof(ramtcri) - (Protocol::SC_RA_NIUEGG_CHOU_MAX_COUNT_LIMIT - ramtcri.reward_req_list_count) * sizeof(ramtcri.reward_req_list[0]);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (char*)&ramtcri, len);

	money_tree2_act->AddTotalTotalMoneyTreeTimes(times);
	if (need_gold > 0)
	{
		money_tree2_act->AddTotalPoolGold(put_into_pool_gold);
	}

	this->SendRaMoneyTree2Info();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

}

void RoleActivity::OnRaMoneyTree2FetchReward(int seq)
{
	RandActivityMoneyTree2 *money_tree2_act = (RandActivityMoneyTree2 *)RandActivityManager::Instance().GetRandActivityMoneyTree2();
	if (NULL == money_tree2_act)
	{
		return;
	}

	const RandActivityMoneyTreeServerRewardConfig *cur_server_money_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTreeServerCfgWithServerMoneyTree2Times(
		money_tree2_act->GetServerTotalRockMoneyTreeTimes());
	if (NULL == cur_server_money_tree_cfg)
	{
		return;
	}

	if (seq > cur_server_money_tree_cfg->seq)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_MONEYTREE_TIMES_LIMIT);
		return;
	}

	if ((m_activity_info.ra_money_tree2_server_reward_has_fetch_reward_flag & (1 << seq)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_MONEYTREE_HAS_FATCHED);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityMoneyTreeServerRewardConfig *cur_tree_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMoneyTree2ServerCfgWithReq(seq);
	if (NULL == cur_tree_cfg)
	{
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < cur_tree_cfg->vip_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_SERVER_MONEYTREE_VIP_LIMIT);
		return;
	}

	if (m_role->GetKnapsack()->Put(cur_tree_cfg->reward_item, PUT_REASON_RA_MONEY_TREE_REWARD))
	{
		m_activity_info.ra_money_tree2_server_reward_has_fetch_reward_flag |= (1 << seq);
		this->SendRaMoneyTree2Info();

		gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaMoneyTree2FetchReward user[%d, %s], req[%d], reward[%s]",
			m_role->GetUID(), m_role->GetName(), seq, ItemConfigDataLog(&cur_tree_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRaNationalDayOpeReq(int opera, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NATIONAL_DAY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_NATIONAL_DAY);

	switch (opera)
	{
	case Protocol::RA_NATIONAL_DAY_OPERA_TYPE_EXCHANGE:
	{
		this->OnRaNationalDayExchange(param);
	}
	break;
	}
}

void RoleActivity::OnRaNationalDayExchange(int seq)
{
	const RandActivityNationalDayConfig *reward = LOGIC_CONFIG->GetRandActivityCfg().GetNationalDayRewardCfg(seq);
	if (NULL == reward)
	{
		return;
	}

	if (reward->consume_count < 0)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();

	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	int stuff_count = 0;

	for (; stuff_count < reward->consume_count;)
	{
		stuff_list[stuff_count].item_id = reward->consume_item_list[stuff_count].item_id;
		stuff_list[stuff_count].num = reward->consume_item_list[stuff_count].num;
		stuff_list[stuff_count].buyable = false;
		++stuff_count;
	}

	if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list))
	{
		m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
		return;
	}

	// 消耗
	if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "OnRaNationalDayExchange"))
	{
		return;
	}

	knapsack->Put(reward->reward_item, PUT_REASON_RA_NATIONAL_DAY_EXCHANGE);

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRaNationalDayExchange::user[%d, %s], item[%s]", m_role->GetUID(), m_role->GetName(),
		ItemConfigDataLog(&reward->reward_item, NULL));
}

void RoleActivity::OnRaZhenbaoge2OperReq(int opera, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ZHENBAOGE2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ZHENBAOGE2);

	switch (opera)
	{
	case Protocol::RA_ZHENBAOGE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRaZhenbaoge2Info();
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPERA_TYPE_BUY:
	{
		this->OnRaZhenbaoge2Buy(param);
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPEAR_TYPE_BUY_ALL:
	{
		this->OnRaZhenbaoge2BuyAll();
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPEAR_TYPE_FLUSH:
	{
		this->OnRaZhenbaoge2Flush(false, false);
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPEAR_TYPE_RARE_FLUSH:
	{
		this->OnRaZhenbaoge2RareFlush();
	}
	break;

	case Protocol::RA_ZHENBAOGE_OPERA_TYPE_FETCH_SERVER_GIFT:
	{
		this->OnRazhenbaoge2FetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRaZhenbaoge2Info()
{
	Protocol::SCRAZhenbaoge2Info scrazbgi;

	RandActivityZhenBaoGe2 *zhenbaoge2_activity = (RandActivityZhenBaoGe2 *)RandActivityManager::Instance().GetRandActivityZhenBaoGe2();
	if (NULL != zhenbaoge2_activity)
	{
		memcpy(scrazbgi.zhenbaoge_item_list, m_activity_info.ra_zhenbaoge2_item_list, sizeof(scrazbgi.zhenbaoge_item_list));
		scrazbgi.zhenbaoge_server_fetch_flag = m_activity_info.ra_zhenbaoge2_server_fetch_flag;
		scrazbgi.cur_server_flush_times = m_activity_info.ra_zhenbaoge2_flush_times;
		scrazbgi.reserve_sh = 0;
		scrazbgi.zhenbaoge_next_flush_timetamp = m_activity_info.ra_zhenbaoge2_next_free_flush_timestamp;

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scrazbgi, sizeof(scrazbgi));
	}
}

void RoleActivity::OnRaZhenbaoge2Buy(int index)
{
	if (index < 0 || index >= RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT)
	{
		return;
	}

	int seq = m_activity_info.ra_zhenbaoge2_item_list[index];
	if (seq <= 0)
	{
		return;
	}

	const RandActivityZhenBaoGeConfig *zhenbaoge2_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2Cfg(seq);
	if (NULL == zhenbaoge2_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(zhenbaoge2_cfg->buy_consume_gold, "RoleActivity::OnRaZhenbaoge2Buy"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_activity_info.ra_zhenbaoge2_item_list[index] = 0;

	bool ret = m_role->GetKnapsack()->Put(zhenbaoge2_cfg->reward_item, PUT_REASON_RA_ZHENBAOGE2_REWARD);

	LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_ZHENBAOGE2, m_role->GetUID(), m_role->GetName(), zhenbaoge2_cfg->reward_item.item_id, zhenbaoge2_cfg->reward_item.num);

	this->SendRaZhenbaoge2Info();
	this->OnRaZhenbaoge2CheckAllBuyGift();

	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaZhenbaoge2Buy user[%d, %s] index[%d] seq[%d] item[%s] ret[%d]",
		m_role->GetUID(), m_role->GetName(), index, seq, ItemConfigDataLog(&zhenbaoge2_cfg->reward_item, NULL), ret ? 1 : 0);
}

void RoleActivity::OnRaZhenbaoge2BuyAll()
{
	int total_consume_gold = 0;
	int count = 0;
	RandActivityZhenBaoGeConfig temp_item_list[RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT];

	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++i)
	{
		if (m_activity_info.ra_zhenbaoge2_item_list[i] > 0)
		{
			const RandActivityZhenBaoGeConfig *zhenbaoge_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2Cfg(m_activity_info.ra_zhenbaoge2_item_list[i]);
			if (NULL == zhenbaoge_cfg)
			{
				return;
			}

			temp_item_list[i] = *zhenbaoge_cfg;
			total_consume_gold += zhenbaoge_cfg->buy_consume_gold;
			++count;
		}
	}

	if (total_consume_gold <= 0)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_HAVE_ALL_BUY);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(total_consume_gold, "RoleActivity::OnRaZhenbaoge2BuyAll"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRaZhenbaoge2BuyAll user[%d, %s] consume_gold[%d] item[",
		m_role->GetUID(), m_role->GetName(), total_consume_gold);

	for (int index = 0; index < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++index)
	{
		if (temp_item_list[index].seq > 0)
		{
			if (m_role->GetKnapsack()->Put(temp_item_list[index].reward_item, PUT_REASON_RA_ZHENBAOGE2_REWARD))
			{
				m_activity_info.ra_zhenbaoge2_item_list[index] = 0;
				LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_ZHENBAOGE2, m_role->GetUID(), m_role->GetName(), temp_item_list[index].reward_item.item_id, temp_item_list[index].reward_item.num);
				gamelog::g_log_roleactivity.buff_printf("%s", ItemConfigDataLog(&temp_item_list[index].reward_item, NULL));
			}
		}
	}

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	this->OnRaZhenbaoge2CheckAllBuyGift();
	this->SendRaZhenbaoge2Info();
}

bool RoleActivity::OnRaZhenbaoge2Flush(bool is_free, bool flush_for_rare)
{
	RandActivityZhenBaoGe2 *zhenbaoge2_activity = (RandActivityZhenBaoGe2 *)RandActivityManager::Instance().GetRandActivityZhenBaoGe2();
	if (NULL == zhenbaoge2_activity)
	{
		return false;
	}

	int consume_gold = 0;
	bool has_get_rare_item = false;

	if (!is_free)
	{
		consume_gold = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2FlushConsumeGold();
	}

	const int server_chou_times = zhenbaoge2_activity->GetServerReflushTimes();

	RandActivityZhenBaoGeConfig temp_result[RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT];

	bool ret = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2RandomResult(m_activity_info.ra_zhenbaoge2_add_weight_list,
		RAND_ACTIVITY_ZHENBAOGE_ADD_WEIGHT_COUNT, is_free, temp_result, RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT, server_chou_times);
	if (!ret)
	{
		return false;
	}

	// 消耗
	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRaZhenbaoge2Flush"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return false;
	}

	if (is_free)
	{
		const tm *local_time = EngineAdapter::Instance().LocalTime();
		unsigned int interval = 0;

		if (0 == local_time->tm_hour % 2)
		{
			interval = (EngineAdapter::Instance().NextHourInterval(0, 0)) + SECOND_PER_HOUR;
		}
		else
		{
			interval = (EngineAdapter::Instance().NextHourInterval(0, 0));
		}

		m_activity_info.ra_zhenbaoge2_next_free_flush_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + interval;
	}

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRaZhenbaoge2Flush user[%d, %s] is_free[%d] flush_for_rare[%d] consume_gold[%d] item_seq[",
		m_role->GetUID(), m_role->GetName(), is_free, flush_for_rare, consume_gold);

	// 给予
	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++i)
	{
		m_activity_info.ra_zhenbaoge2_item_list[i] = (short)temp_result[i].seq;

		if (temp_result[i].is_rare)
		{
			has_get_rare_item = true;

			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_zhenbaoge2_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_ZHENBAOGE2, temp_result[i].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_roleactivity.buff_printf("(%d)", m_activity_info.ra_zhenbaoge2_item_list[i]);
	}

	if (!is_free)
	{
		++m_activity_info.ra_zhenbaoge2_flush_times;
		zhenbaoge2_activity->AddServerReflushTimes();

		this->OnRaZhenbaoge2AddWeight();
	}

	if (!flush_for_rare)
	{
		this->SendRaZhenbaoge2Info();
	}

	this->OnRaZhenbaoge2CheckResetWeight();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	return (!has_get_rare_item);
}

void RoleActivity::OnRaZhenbaoge2RareFlush()
{
	int times = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2AutoFlushTimes();
	int consume_gold = times * LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2FlushConsumeGold();
	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(static_cast<long long>(consume_gold)))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	for (int i = 0; i < times; ++i)
	{
		bool flush_has_rare = this->OnRaZhenbaoge2Flush(false, true);
		if (!flush_has_rare)
		{
			break;
		}
	}

	this->SendRaZhenbaoge2Info();
}

void RoleActivity::OnRazhenbaoge2FetchReward(int seq)
{
	const RandActivityZhenBaoGeServerConfig *server_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2ServerCfg(seq);
	if (NULL == server_cfg)
	{
		return;
	}

	RandActivityZhenBaoGe2 *zhenbaoge2_activity = (RandActivityZhenBaoGe2 *)RandActivityManager::Instance().GetRandActivityZhenBaoGe2();
	if (NULL == zhenbaoge2_activity)
	{
		return;
	}

	if ((m_activity_info.ra_zhenbaoge2_server_fetch_flag & (1 << seq)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_HAVE_FETCH);
		return;
	}

	int cur_times = m_activity_info.ra_zhenbaoge2_flush_times;
	if (cur_times < server_cfg->can_fetch_times)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_TIMES_NOT_ENOUGH);
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < server_cfg->vip_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOGE_VIP_LIMIT);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (m_role->GetKnapsack()->Put(server_cfg->reward_item, PUT_REASON_RA_ZHENBAOGE2_REWARD))
	{
		m_activity_info.ra_zhenbaoge2_server_fetch_flag |= (1 << seq);
		this->SendRaZhenbaoge2Info();

		gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRazhenbaoge2FetchReward user[%d, %s] reward_item[%s] flag[%d]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&server_cfg->reward_item, NULL), m_activity_info.ra_zhenbaoge2_server_fetch_flag);
	}
}

void RoleActivity::OnRaZhenbaoge2CheckAllBuyGift()
{
	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++i)
	{
		if (m_activity_info.ra_zhenbaoge2_item_list[i] > 0)
		{
			return;
		}
	}

	static MailContentParam contentparam; contentparam.Reset();
	const ItemConfigData reward_item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2AllBuyReward();

	contentparam.item_list[0].item_id = reward_item_cfg.item_id;
	contentparam.item_list[0].num = reward_item_cfg.num;
	contentparam.item_list[0].is_bind = (reward_item_cfg.is_bind) ? 1 : 0;

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_xianyuan_treas_all_buy_content, RAND_ACTIVITY_TYPE_ZHENBAOGE2);

	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaZhenbaoge2CheckAllBuyGift user[%d, %s] reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&reward_item_cfg, NULL));
	}
}

void RoleActivity::OnRaZhenbaoge2AddWeight()
{
	for (int i = 0; i < RAND_ACTIVITY_ZHENBAOGE_ADD_WEIGHT_COUNT; ++i)
	{
		const RandActivityZhenBaoGeAddWeightConfig *add_weight_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetZhenbaoge2AddWeight(i);
		if (NULL == add_weight_cfg)
		{
			continue;
		}

		if (m_activity_info.ra_zhenbaoge2_add_weight_list[i].seq == add_weight_cfg->seq)
		{
			m_activity_info.ra_zhenbaoge2_add_weight_list[i].weight += add_weight_cfg->add_weight;
		}
	}
}

void RoleActivity::OnRaZhenbaoge2CheckResetWeight()
{
	for (int item_index = 0; item_index < RAND_ACTIVITY_ZHENBAOGE_ITEM_COUNT; ++item_index)
	{
		for (int weight_index = 0; weight_index < RAND_ACTIVITY_ZHENBAOGE_ADD_WEIGHT_COUNT; ++weight_index)
		{
			if (m_activity_info.ra_zhenbaoge2_item_list[item_index] == m_activity_info.ra_zhenbaoge2_add_weight_list[weight_index].seq)
			{
				m_activity_info.ra_zhenbaoge2_add_weight_list[weight_index].weight = 0;
			}
		}
	}
}

void RoleActivity::OnRAPromotingPositionOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PROMOTING_POSITION))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_PROMOTING_POSITION);

	switch (opera_type)
	{
	case Protocol::RA_PROMOTING_POSITION_OPERA_TYPE_ALL_INFO:
	{
		this->SendRAPromotingPositionAllInfo();
	}
	break;

	case Protocol::RA_PROMOTING_POSITION_OPERA_TYPE_PLAY:
	{
		this->OnRAPromotingPositionPlay(param1);
	}
	break;

	case Protocol::RA_PROMOTING_POSITION_OPERA_FETCH_REWARD:
	{
		this->OnRAPromotingPositionFetchReward(param1);
	}
	break;
	}
}

void RoleActivity::SendRAPromotingPositionAllInfo()
{
	static Protocol::SCRAPromotingPositionAllInfo ppai;

	ppai.next_free_timestamp = m_activity_info.ra_promoting_position_next_free_timestamp;
	ppai.play_times = m_activity_info.ra_promoting_position_play_times;
	ppai.reserve_sh = 0;
	ppai.reward_flag = static_cast<int>(m_activity_info.ra_promoting_position_reward_flag);
	ppai.start_pos = m_activity_info.ra_promoting_position_start_pos;
	if (RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE == m_activity_info.ra_promoting_position_start_pos.circle_type)
	{
		m_activity_info.ra_promoting_position_start_pos.Reset();		// 内圈抽奖完，重置抽奖位置
	}

	int send_len = sizeof(ppai);

	RandActivityPromotingPosition *activity = (RandActivityPromotingPosition*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PROMOTING_POSITION);
	if (NULL != activity)
	{
		ppai.records_count = activity->GetRewardRecordsList(ppai.record_list);

		if (ppai.records_count >= 0)
		{
			send_len -= (RA_PROMOTION_POSITION_REWARD_RECORDS_MAX_COUNT - ppai.records_count) * sizeof(ppai.record_list[0]);
		}
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ppai, send_len);
}

void RoleActivity::OnRAPromotingPositionPlay(int times)
{
	if (1 != times && RA_PROMOTION_POSITION_MULTIPLAY_TIMES != times)
	{
		return;
	}

	// 检查寻宝仓库位置是否足够
	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, times * 2))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	RandActivityPromotingPosition *promoting_position_activity = (RandActivityPromotingPosition *)RandActivityManager::Instance().ForceGetRandActivity(
		RAND_ACTIVITY_TYPE_PROMOTING_POSITION);

	if (NULL == promoting_position_activity)
	{
		return;
	}

	int server_chou_times = promoting_position_activity->GetServerChouTimes();

	// 检查消耗物并消耗，然后获取抽奖类型（不同类型权重不一样）
	bool is_use_gold = false;
	bool is_use_item = false;
	int play_type = RA_PROMOTING_POSITION_PLAY_TYPE_INVALID;
	int use_gold = 0;

	if (1 == times)		// 单次抽奖优先级：免费 > 使用额外次数 > 使用元宝
	{
		if (m_activity_info.ra_promoting_position_next_free_timestamp <= static_cast<unsigned int>(EngineAdapter::Instance().Time()))
		{
			m_activity_info.ra_promoting_position_next_free_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionFreePlayInterval() * SECOND_PER_HOUR;
			play_type = RA_PROMOTING_POSITION_PLAY_TYPE_FREE;
		}
		//else if (m_activity_info.ra_promoting_position_extra_times > 0)
		//{
		//	-- m_activity_info.ra_promoting_position_extra_times;
		//	play_type = RA_PROMOTING_POSITION_PLAY_TYPE_EXTRA_TIMES;
		//}
		else
		{
			use_gold = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionPlayOnceGold();

			if (!m_role->GetKnapsack()->GetMoney()->UseGold(use_gold, "RoleActivity::OnRAPromotingPositionPlay"))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
			else
			{
				is_use_gold = true;
				play_type = RA_PROMOTING_POSITION_PLAY_TYPE_GOLD;
			}
		}
	}
	else if (RA_PROMOTION_POSITION_MULTIPLAY_TIMES == times)		// 多次抽奖优先级：使用额外次数 > 使用物品 > 使用元宝
	{
		//if (m_activity_info.ra_promoting_position_extra_times >= RA_PROMOTION_POSITION_MULTIPLAY_TIMES)
		//{
		//	m_activity_info.ra_promoting_position_extra_times -= RA_PROMOTION_POSITION_MULTIPLAY_TIMES;
		//	play_type = RA_PROMOTING_POSITION_PLAY_TYPE_EXTRA_TIMES;
		//}
		if (m_role->GetKnapsack()->ConsumeItem(LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPosition10TimesUseItem(), 1, "RoleActivity::OnRAPromotingPositionPlay"))
		{
			is_use_item = true;
			play_type = RA_PROMOTING_POSITION_PLAY_TYPE_USE_ITEM;
		}
		else
		{
			use_gold = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionPlay10TimesGold();

			if (!m_role->GetKnapsack()->GetMoney()->UseGold(use_gold, "RoleActivity::OnRAPromotingPositionPlay"))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
			else
			{
				is_use_gold = true;
				play_type = RA_PROMOTING_POSITION_PLAY_TYPE_GOLD;
			}
		}
	}

	int split_position = 0;		// 双开位置，仅发送给客户端用
	int reward_count = 0;
	RAPromotingPositionRewardInfo reward_info_list[RA_PROMOTION_POSITION_MULTIPLAY_TIMES * 2]; memset(reward_info_list, 0, sizeof(reward_info_list));

	// 抽取time次奖励
	for (int round = 0; round < times; ++round)
	{
		// 由于现在抽中内圈立马自动在内圈抽一个而且需要重置位置--但客户端需要知道在内圈转，所以之前的人在发协议之后清掉
		// 告诉客户端的理应用其他协议发送才不会导致bug
		if (RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE == m_activity_info.ra_promoting_position_start_pos.circle_type)
		{
			m_activity_info.ra_promoting_position_start_pos.Reset();
		}

		// 首先检测保底抽奖
		const RandActivityPromotingPositionConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionBaodiReward(server_chou_times);
		if (NULL != reward_cfg)
		{
			//保底的一定是内圈的，运营要求不区分内外墙保底
			this->RAPromotingPositionGiveRewardHelper(reward_cfg->seq, RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE, reward_info_list, reward_count);

			++m_activity_info.ra_promoting_position_play_times;
		}
		else
		{
			const RandActivityPromotingPositionConfig * outside_cfg = NULL;
			if (RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE == m_activity_info.ra_promoting_position_start_pos.circle_type)
			{
				outside_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionOutsideCfg(static_cast<int>(m_activity_info.ra_promoting_position_start_pos.position));
				if (NULL != outside_cfg && RA_PROMOTING_POSITION_REWARD_TYPE_INSIDE == outside_cfg->reward_type)	//如果是内圈奖励
				{
					m_activity_info.ra_promoting_position_start_pos.circle_type = RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE;
				}
			}

			if (RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE == m_activity_info.ra_promoting_position_start_pos.circle_type)
			{
				int begin_index = promoting_position_activity->GetOutsideBeginIndex();
				int end_index = promoting_position_activity->GetOutsideEndIndex();
				if (end_index - begin_index >= RA_PROMOTING_POSITION_OUTSIDE_REWARD_MAX_SEQ || end_index <= begin_index)
				{
					return;
				}

				const RandActivityPromotingPositionConfig * reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomPromotingPositionReward(begin_index, end_index, play_type, RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE);

				if (NULL != reward_cfg)
				{
					++m_activity_info.ra_promoting_position_play_times;

					if (RA_PROMOTING_POSITION_REWARD_TYPE_SPLIT == reward_cfg->reward_type)			// 对于双开的奖励，重新摇两次奖
					{
						split_position = 1;
						m_activity_info.ra_promoting_position_start_pos.circle_type = RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE;
						m_activity_info.ra_promoting_position_start_pos.position = static_cast<short>(reward_cfg->seq);
						this->SendRAPromotingPositionAllInfo();
						m_activity_info.ra_promoting_position_start_pos.Reset();

						for (int i = 0; i < 2; ++i)
						{
							const RandActivityPromotingPositionConfig * reward_cfg_extra =
								LOGIC_CONFIG->GetRandActivityCfg().GetRandomPromotingPositionReward(begin_index, end_index, play_type, RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE, true);

							if (NULL != reward_cfg_extra)
							{
								this->RAPromotingPositionGiveRewardHelper(reward_cfg_extra->seq, RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE, reward_info_list, reward_count);
							}
						}
					}
					else		// 对于其它类型的奖励，直接给予
					{
						this->RAPromotingPositionGiveRewardHelper(reward_cfg->seq, RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE, reward_info_list, reward_count);
					}
				}
			}
			else if (RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE == m_activity_info.ra_promoting_position_start_pos.circle_type)
			{
				int begin_index = promoting_position_activity->GetInsideBeginIndex();
				int end_index = promoting_position_activity->GetInsideEndIndex();
				if (end_index - begin_index >= RA_PROMOTING_POSITION_INSIDE_REWARD_MAX_SEQ || end_index <= begin_index)
				{
					return;
				}

				const RandActivityPromotingPositionConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandomPromotingPositionReward(begin_index, end_index, play_type, RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE);

				if (reward_cfg != NULL)
				{
					++m_activity_info.ra_promoting_position_play_times;

					this->RAPromotingPositionGiveRewardHelper(reward_cfg->seq, RA_PROMOTING_POSITION_CIRCLE_TYPE_INSIDE, reward_info_list, reward_count);
				}
			}
		}

		++server_chou_times;
	}

	// 增加全服抽奖次数
	if (is_use_gold || is_use_item)
	{
		promoting_position_activity->AddServerChouTimes(times);
	}

	// 日志
	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAPromotingPositionPlay user[%d %s], play_times[%d], play_type[%d], use_gold[%d], cur_extra_times[%d], use_item[%d], reward_seq[",
		m_role->GetUID(), m_role->GetName(), times, play_type, (is_use_gold ? use_gold : 0), m_activity_info.ra_promoting_position_extra_times, (is_use_item ? LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPosition10TimesUseItem() : 0));

	for (int count = 0; count < reward_count; ++count)
	{
		gamelog::g_log_roleactivity.buff_printf("(%d %s)", static_cast<int>(reward_info_list[count].seq), (RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE == reward_info_list[count].circle_type) ? "out" : "in");
	}

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	// 发送
	{
		if (0 == split_position)
		{
			this->SendRAPromotingPositionAllInfo();
		}

		static Protocol::SCRAPromotingPositionRewardInfo ppri;

		ppri.split_position = split_position;
		ppri.reward_count = reward_count;
		memcpy(ppri.reward_info_list, reward_info_list, sizeof(ppri.reward_info_list));

		int send_len = sizeof(ppri) - (RA_PROMOTION_POSITION_MULTIPLAY_TIMES * 2 - ppri.reward_count) * sizeof(ppri.reward_info_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ppri, send_len);
	}
}

void RoleActivity::RAPromotingPositionGiveRewardHelper(int seq, int circle_type, RAPromotingPositionRewardInfo reward_info_list[RA_PROMOTION_POSITION_MULTIPLAY_TIMES * 2], int &reward_count)
{
	if (NULL == reward_info_list || reward_count < 0)
	{
		return;
	}

	const RandActivityPromotingPositionConfig * reward_cfg = NULL;
	if (RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE == circle_type)
	{
		reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionOutsideCfg(seq);
	}
	else
	{
		reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionInsideCfg(seq);
	}

	if (NULL == reward_cfg)
	{
		return;
	}

	switch (reward_cfg->reward_type)
	{
	case RA_PROMOTING_POSITION_REWARD_TYPE_GOLD:
	{
		m_activity_info.ra_promoting_position_start_pos.circle_type = circle_type;
		m_activity_info.ra_promoting_position_start_pos.position = static_cast<short>(reward_cfg->seq);		// 设置下一次的开始位置

		int add_gold = static_cast<int>((1 + reward_cfg->reward_gold_rate * 0.01) * LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionPlayOnceGold());
		m_role->GetKnapsack()->GetMoney()->AddGold(add_gold, "RoleActivity::CheckRAPromotingPositionGiveReward");

		if (reward_cfg->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_promoting_position_reward_gold_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), add_gold);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}

			// 增加抽奖记录
			RandActivityPromotingPosition *activity = (RandActivityPromotingPosition*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PROMOTING_POSITION);
			if (NULL != activity)
			{
				RAPromotingPositionRewardInfo reward_info;
				reward_info.circle_type = circle_type;
				reward_info.seq = static_cast<short>(seq);

				activity->AddRewardRecord(m_role, reward_info);
			}
		}
	}
	break;

	case RA_PROMOTING_POSITION_REWARD_TYPE_ITEM:
	{
		m_activity_info.ra_promoting_position_start_pos.circle_type = circle_type;
		m_activity_info.ra_promoting_position_start_pos.position = static_cast<short>(reward_cfg->seq);		// 设置下一次的开始位置

		//ItemConfigData reward_item = reward_cfg->reward_item;
		ChestItemInfo reward_item[MODE_1_COUNT]; memset(reward_item, 0, sizeof(reward_item));

		int count = 0;
		reward_item[count].item_id = reward_cfg->reward_item.item_id;
		reward_item[count].num = reward_cfg->reward_item.num;
		reward_item[count].is_bind = reward_cfg->reward_item.is_bind;
		++count;

		m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, count, reward_item, "RoleActivity::CheckRAPromotingPositionGiveReward");

		if (reward_cfg->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_promoting_position_reward_item_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), reward_cfg->reward_item.item_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}

			// 增加抽奖记录
			RandActivityPromotingPosition *activity = (RandActivityPromotingPosition*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PROMOTING_POSITION);
			if (NULL != activity)
			{
				RAPromotingPositionRewardInfo reward_info;
				reward_info.circle_type = circle_type;
				reward_info.seq = static_cast<short>(seq);

				activity->AddRewardRecord(m_role, reward_info);
			}
		}
	}
	break;

	case RA_PROMOTING_POSITION_REWARD_TYPE_INSIDE:		// 内圈奖励，仅把抽奖位置移动到内圈起点
	{
		m_activity_info.ra_promoting_position_start_pos.circle_type = RA_PROMOTING_POSITION_CIRCLE_TYPE_OUTSIDE;
		m_activity_info.ra_promoting_position_start_pos.position = static_cast<short>(seq);
	}
	break;
	}

	// 存储奖励信息
	if (reward_count < RA_PROMOTION_POSITION_MULTIPLAY_TIMES * 2)
	{
		reward_info_list[reward_count].seq = static_cast<short>(seq);
		reward_info_list[reward_count].circle_type = circle_type;
		reward_count++;
	}
}

void RoleActivity::OnRAPromotingPositionChongzhiGold(int chongzhi_gold)
{
	//if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PROMOTING_POSITION))
	//{
	//	return;
	//}

	//this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_PROMOTING_POSITION);

	//m_activity_info.ra_promoting_position_chongzhi_gold += chongzhi_gold;

	//int one_time_need_chongzhi_gold = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionExtraTimePerChongzhi();
	//int add_times = 0;
	//if (one_time_need_chongzhi_gold > 0)
	//{
	//	add_times = m_activity_info.ra_promoting_position_chongzhi_gold / one_time_need_chongzhi_gold;
	//}

	//if (add_times > 0)
	//{
	//	int extra_times = m_activity_info.ra_promoting_position_extra_times + add_times;
	//	if (extra_times > USHRT_MAX)
	//	{
	//		extra_times = USHRT_MAX;
	//	}
	//	m_activity_info.ra_promoting_position_extra_times = extra_times;

	//	m_activity_info.ra_promoting_position_chongzhi_gold -= add_times * one_time_need_chongzhi_gold;

	//	this->SendRAPromotingPositionAllInfo();
	//}

	//gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRAPromotingPositionChongzhiGold user[%d %s], chongzhi_gold[%d], cur_chongzhi_gold[%d], cur_extra_times[%d]",
	//	m_role->GetUID(), m_role->GetName(), chongzhi_gold, m_activity_info.ra_promoting_position_chongzhi_gold, m_activity_info.ra_promoting_position_extra_times);
}

void RoleActivity::OnRAPromotingPositionFetchReward(int seq)
{
	RandActivityPromotingPosition *promoting_position_activity =
		(RandActivityPromotingPosition *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PROMOTING_POSITION);
	if (NULL == promoting_position_activity)
	{
		return;
	}

	int begin_index = promoting_position_activity->GetRewardBeginIndex();
	int end_index = promoting_position_activity->GetRewardEndIndex();
	if (end_index - begin_index >= RA_PROMOTION_POSITION_REWARD_CFG_INTERVAL || end_index <= begin_index ||
		seq >= end_index || seq < begin_index)
	{
		return;
	}

	const RandActivityPromotingPositionRewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetPromotingPositionRewardCfg(seq);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < reward_cfg->vip_limit)
	{
		return;
	}

	// 检查
	if (m_activity_info.ra_promoting_position_play_times < reward_cfg->play_times)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (0 == (m_activity_info.ra_promoting_position_reward_flag & (1 << (seq - begin_index))))	// 如果未领取
	{
		m_activity_info.ra_promoting_position_reward_flag |= (1 << (seq - begin_index));

		// 发放
		m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_PROMOTING_POSITION_REWARD);

		// 发送
		this->SendRAPromotingPositionAllInfo();

		// 日志
		gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnRAPromotingPositionFetchReward user[%d, %s], seq[%d], fetch_flag[%d], reward[%s]",
			m_role->GetUID(), m_role->GetName(), seq, m_activity_info.ra_promoting_position_reward_flag, ItemConfigDataLog(&reward_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRABlackMarketOperaReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BLACK_MARKET))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BLACK_MARKET);

	switch (opera_type)
	{
	case Protocol::RA_BLACK_MARKET_OPERA_TYPE_ALL_INFO:
	{
		this->SendRABlackMarketAllInfo();
	}
	break;

	case Protocol::RA_BLACK_MARKET_OPERA_TYPE_OFFER:
	{
		this->OnRABlackMarketOfferItem(param1, param2);
	}
	break;
	}
}

void RoleActivity::SendRABlackMarketAllInfo()
{
	static Protocol::SCRABlackMarketAllInfo bmai;

	RandActivityBlackMarket* activity = (RandActivityBlackMarket*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_BLACK_MARKET);
	if (NULL != activity)
	{
		RABlackMarketItemInfo item_info_list[RA_BLACK_MARKET_MAX_ITEM_COUNT];

		activity->GetItemInfoList(item_info_list);

		for (int index = 0; index < RA_BLACK_MARKET_MAX_ITEM_COUNT; ++index)
		{
			bmai.item_info_list[index].seq = item_info_list[index].seq;
			bmai.item_info_list[index].cur_price = item_info_list[index].cur_price;
			bmai.item_info_list[index].buyer_uid = item_info_list[index].buyer_uid;
			memset(bmai.item_info_list[index].buyer_name, 0, sizeof(bmai.item_info_list[index].buyer_name));

			UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(item_info_list[index].buyer_uid, false);
			if (NULL != user_node)
			{
				user_node->GetName(bmai.item_info_list[index].buyer_name);
			}
		}

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&bmai, sizeof(bmai));
	}
}

void RoleActivity::OnRABlackMarketOfferItem(int index, int price)
{
	RandActivityBlackMarket* activity = (RandActivityBlackMarket*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_BLACK_MARKET);
	if (NULL == activity)
	{
		return;
	}

	if (activity->OnRoleOfferItem(m_role, index, price))
	{
		this->SendRABlackMarketAllInfo();
	}
}

void RoleActivity::OnRaTreasuresMallOperaReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TREASURES_MALL))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BLACK_MARKET);

	switch (opera_type)
	{
	case Protocol::RA_TREASURES_MALL_OPERA_TYPE_REQ_INFO:
	{
		this->SendTreasuresMallAllInfo();
	}
	break;

	case Protocol::RA_TREASURES_MALL_OPERA_TYPE_BUY:
	{
		this->OnRaTreasuresMallBuy(param1);
	}
	break;

	case Protocol::RA_TREASURES_MALL_OPERA_TYPE_EXCHANGE:
	{
		this->OnRaTreasuresMallExchange(param1);
	}
	break;
	}
}

void RoleActivity::SendTreasuresMallAllInfo()
{
	static Protocol::SCRATreasuresMallAllInfo cmd;

	cmd.cur_score = m_activity_info.ra_treasures_mall_score;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}

void RoleActivity::OnRaTreasuresMallBuy(int item_index)
{
	const RandActivityTreasuresMallBuyConfig::BuyItemConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTreasuresMallBuyRewardCfg(item_index);
	if (NULL == reward_cfg)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!knapsack->GetMoney()->GoldMoreThan(reward_cfg->cost_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!knapsack->GetMoney()->UseGold(reward_cfg->cost_gold, "OnRaTreasuresMallBuy"))
	{
		return;
	}

	knapsack->Put(reward_cfg->reward_item, PUT_REASON_TREASURES_MALL_BUY);

	m_activity_info.ra_treasures_mall_score += reward_cfg->get_score;

	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaTreasuresMallBuy user[%d %s], reward_item[%s] now_score[%d] add_score[%d]",
		m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&reward_cfg->reward_item, NULL), m_activity_info.ra_treasures_mall_score, reward_cfg->get_score);

	this->SendTreasuresMallAllInfo();
}

void RoleActivity::OnRaTreasuresMallExchange(int exchange_index)
{
	const RandActivityTreasuresMallExchangeConfig::ExchangeItemConfig *exchange_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTreasuresMallExchangeRewardCfg(exchange_index);
	if (NULL == exchange_cfg)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (m_activity_info.ra_treasures_mall_score - exchange_cfg->need_score < 0)
	{
		m_role->NoticeNum(errornum::EN_RA_ZHENBAOSHANGCHENG_SCORE_NOT_ENOUGH);
		return;
	}

	m_activity_info.ra_treasures_mall_score -= exchange_cfg->need_score;

	knapsack->Put(exchange_cfg->reward_item, PUT_REASON_TREASURES_MALL_EXCHANGE);

	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaTreasuresMallBuy user[%d %s], reward_item[%s] now_score[%d] dec_score[%d]",
		m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&exchange_cfg->reward_item, NULL), m_activity_info.ra_treasures_mall_score, exchange_cfg->need_score);

	this->SendTreasuresMallAllInfo();
}

//-------------------------------
// 开服活动
//-------------------------------
void RoleActivity::OnRAOpenServerOperaReq(int ra_type, int opera_type, int param1, int param2)
{
	if (ra_type < RAND_ACTIVITY_TYPE_OPEN_SERVER_BEGIN || ra_type > RAND_ACTIVITY_TYPE_OPEN_SERVER_END)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(ra_type))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(ra_type);

	int sub_index = ra_type - RAND_ACTIVITY_TYPE_OPEN_SERVER_BEGIN;
	if (sub_index < 0 || sub_index >= OPEN_SERVER_ACTIVITY_COUNT)
	{
		return;
	}

	OpenServerSubActivityInfo &info = m_activity_info.open_server_sub_info_list[sub_index];

	switch (opera_type)
	{
	case Protocol::RA_OPEN_SERVER_OPERA_TYPE_REQ_INFO:
		this->SendRAOpenServerInfo(ra_type, info.reward_flag);
		break;

	case Protocol::RA_OPEN_SERVER_OPERA_TYPE_FETCH:
	{
		int reward_seq = param1;
		const RandActivityOpenServerRewardItemConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityOpenServerRewardConfig(ra_type, reward_seq);
		if (NULL == cfg)
		{
			return;
		}

		if (info.reward_flag & (1 << reward_seq))
		{
			m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_FETCHED);
			return;
		}

		if (!this->RACheckOpenServerFetchCond(ra_type, cfg))
		{
			m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_COND_LIMIT);
			return;
		}

		if (!m_role->GetKnapsack()->PutList(cfg->reward_item_count, cfg->reward_item_list, PUT_REASON_OPENGAME_ACTIVITY))
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}

		info.reward_flag |= (1 << reward_seq);

		gamelog::g_log_roleactivity.printf(LL_INFO, "RAOpenServerFetchReward user[%d, %s], level[%d], ra_type[%d], reward_flag[%d]",
			m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), ra_type, (int)info.reward_flag);

		this->SendRAOpenServerInfo(ra_type, info.reward_flag);
	}
	break;

	case Protocol::RA_OPEN_SERVER_OPERA_TYPE_REQ_BOSS_INFO:
	{
		this->SendRAOpenServerBossInfo();
	}
	break;

	case Protocol::RA_OPEN_SERVER_OPERA_TYPE_FETCH_BOSS:
	{
		this->OnFetchOpenGameKillBossReward(param1);
	}
	break;

	case Protocol::RA_OPEN_SERVER_OPERA_TYPE_FETCH_BATTE_INFO:
	{
		this->SendRAOpenServerBattleInfo();
	}
	break;
	}
}

void RoleActivity::SendRAOpenServerInfo(int ra_type, int reward_flag)
{
	{
		Protocol::SCRAOpenServerRankInfo pro_rank;
		pro_rank.rand_activity_type = ra_type;
		int top_rank_type = RANK_TOP_TYPE_MOUNT;

		if (RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_MOUNT;
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_FOOTPRINT;
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_WING;
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_SHENGONG;
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_SHENYI;
		}
		else if (RAND_ACTIVITY_TYPE_HALO_CAPA_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_HALO;
		}
		else if (RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_STONE_TOTAL_LEVEL;
		}
		else if (RAND_ACTIVITY_TYPE_XIANNV_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_XIANNV;
		}
		else if (RAND_ACTIVITY_TYPE_JINGLING_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_JINGLING;
		}
		else if (RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_FIGHT_MOUNT;
		}
		else if (RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK == ra_type)
		{
			top_rank_type = RANK_TOP_TYPE_CAPABILITY;
		}

		{
			Protocol::SCRAOpenServerInfo pro;
			pro.rand_activity_type = ra_type;
			pro.reward_flag = reward_flag;
			pro.complete_flag = 0;
			pro.today_chongzhi_role_count = WorldStatus::Instance().GetCommonData().today_chongzhi_role_count;

			for (int i = 1; i < RAND_ACTIVITY_OPEN_SERVER_REWARD_COUNT_MAX; i++)
			{
				const RandActivityOpenServerRewardItemConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityOpenServerRewardConfig(ra_type, i);
				if (NULL == cfg)
				{
					break;
				}

				if (this->RACheckOpenServerFetchCond(ra_type, cfg))
				{
					pro.complete_flag |= (1 << i);
				}
			}

			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
		}

		const int OGA_RANK_COUNT = 20;
		int get_user_count = 0;
		UserID user_list[OGA_RANK_COUNT];


		pro_rank.self_rank = 999999;
		PersonRank *person_rank = RankManager::Instance().GetPersonRank();
		if (NULL != person_rank)
		{
			get_user_count = person_rank->GetRankTopUser(TopRanker::Instance().GetPersonRankType(top_rank_type), OGA_RANK_COUNT, user_list);

			for (int i = 0; i < get_user_count && i < OGA_RANK_COUNT; ++i)
			{
				if (user_list[i] == m_role->GetUserId())
				{
					pro_rank.self_rank = i;
					break;
				}
			}
		}

		// pro_rank.self_rank = TopRanker::Instance().GetTopRankIndex(top_rank_type, m_role->GetUID());
		pro_rank.top1_uid = TopRanker::Instance().GetTopUser(top_rank_type, pro_rank.top1_name, &pro_rank.top1_sex, &pro_rank.top1_prof, &pro_rank.top1_avatar_timestamp);

		pro_rank.top1_param = 0;
		PersonRankItem * rank_top1_item = RankManager::Instance().GetPersonRank()->GetTopOneItemByRankType(TopRanker::Instance().GetPersonRankType(top_rank_type));
		if (NULL != rank_top1_item)
		{
			pro_rank.top1_param = (int)(rank_top1_item->rank_value);
		}

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro_rank, sizeof(pro_rank));
	}

	// 全服进阶补充信息
	{
		Protocol::SCRAOpenServerUpgradeInfo pro;
		pro.rand_activity_type = ra_type;

		if (RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_TOTAL == ra_type)
		{
			memcpy(pro.total_upgrade_record_list, WorldStatus::Instance().GetCommonData().total_upgrade_mount_record_list, sizeof(pro.total_upgrade_record_list));
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_TOTAL == ra_type)
		{
			memcpy(pro.total_upgrade_record_list, WorldStatus::Instance().GetCommonData().total_upgrade_footprint_record_list, sizeof(pro.total_upgrade_record_list));
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_WING_TOTAL == ra_type)
		{
			memcpy(pro.total_upgrade_record_list, WorldStatus::Instance().GetCommonData().total_upgrade_wing_record_list, sizeof(pro.total_upgrade_record_list));
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_TOTAL == ra_type)
		{
			memcpy(pro.total_upgrade_record_list, WorldStatus::Instance().GetCommonData().total_upgrade_shengong_record_list, sizeof(pro.total_upgrade_record_list));
		}
		else if (RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_TOTAL == ra_type)
		{
			memcpy(pro.total_upgrade_record_list, WorldStatus::Instance().GetCommonData().total_upgrade_shenyi_record_list, sizeof(pro.total_upgrade_record_list));
		}
		else
		{
			return;
		}

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
	}
}

void RoleActivity::SendRAOpenServerBossInfo()
{
	Protocol::SCRAOpenServerBossInfo boss_info;

	boss_info.oga_kill_boss_flag = m_activity_info.oga_kill_boss_flag;
	boss_info.oga_kill_boss_reward_flag = m_activity_info.oga_kill_boss_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&boss_info, sizeof(boss_info));
}

void RoleActivity::SendOpenGameGiftShopBuyInfo()
{
	Protocol::SCRAOpenGameGiftShopBuyInfo gift_info;

	gift_info.oga_gift_shop_flag = m_activity_info.oga_gift_shop_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&gift_info, sizeof(gift_info));
}

void RoleActivity::SendRAOpenServerBattleInfo()
{
	Protocol::SCRAOpenServerBattleInfo battel_info;

	battel_info.qunxian_uid = WorldStatus::Instance().GetOpenServerQunxianID();
	battel_info.guildbatte_uid = WorldStatus::Instance().GetOpenServerGuildBattelID();
	battel_info.gongchengzhan_uid = WorldStatus::Instance().GetOpenServerGCZID();
	battel_info.territorywar_uid = WorldStatus::Instance().GetOpenServerTerritoryWarID();

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&battel_info, sizeof(battel_info));
}

bool RoleActivity::RACheckOpenServerFetchCond(int ra_type, const RandActivityOpenServerRewardItemConfig *cfg)
{
	if (NULL == cfg)
	{
		return false;
	}

	switch (ra_type)
	{
	case RAND_ACTIVITY_TYPE_ROLE_UPLEVEL:
		if (m_role->GetLevel() < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_PATA:
		if (m_role->GetRolePataFB()->GetPassLevel() < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_EXP_FB:
		if (m_role->GetRoleDailyFb()->GetExpFbHistoryEnterTimes() < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT:
		if (m_role->GetMountManager()->GetMountParam()->grade < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT:
		if (m_role->GetFootPrint()->GetFootprintParam()->grade < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_WING:
		if (m_role->GetWing()->GetWingParam()->grade < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG:
		if (m_role->GetShengong()->GetShengongParam()->grade < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI:
		if (m_role->GetShenyi()->GetShenyiParam()->grade < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN:
		if (m_activity_info.day_chongzhi < cfg->cond1) return false;
		if (WorldStatus::Instance().GetCommonData().today_chongzhi_role_count < cfg->cond2) return false;
		break;

	case RAND_ACTIVITY_TYPE_DAY_TOTAL_CHARGE:
		if (m_activity_info.day_chongzhi < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_TOTAL:
		if (cfg->cond1 <= 0 || cfg->cond1 >= MAX_UPGRADE_RECORD_COUNT) return false;
		if (WorldStatus::Instance().GetCommonData().total_upgrade_mount_record_list[cfg->cond1] < cfg->cond2) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_TOTAL:
		if (cfg->cond1 <= 0 || cfg->cond1 >= MAX_UPGRADE_RECORD_COUNT) return false;
		if (WorldStatus::Instance().GetCommonData().total_upgrade_footprint_record_list[cfg->cond1] < cfg->cond2) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_WING_TOTAL:
		if (cfg->cond1 <= 0 || cfg->cond1 >= MAX_UPGRADE_RECORD_COUNT) return false;
		if (WorldStatus::Instance().GetCommonData().total_upgrade_wing_record_list[cfg->cond1] < cfg->cond2) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_TOTAL:
		if (cfg->cond1 <= 0 || cfg->cond1 >= MAX_UPGRADE_RECORD_COUNT) return false;
		if (WorldStatus::Instance().GetCommonData().total_upgrade_shengong_record_list[cfg->cond1] < cfg->cond2) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_TOTAL:
		if (cfg->cond1 <= 0 || cfg->cond1 >= MAX_UPGRADE_RECORD_COUNT) return false;
		if (WorldStatus::Instance().GetCommonData().total_upgrade_shenyi_record_list[cfg->cond1] < cfg->cond2) return false;
		break;

	case RAND_ACTIVITY_TYPE_EQUIP_STRENGTH_TOTAL_LEVEL:
		if (m_role->GetEquipmentManager()->GetTotalStrengthen() < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL:
		if (m_role->GetStoneManager()->GetTotalStoneLevel() < cfg->cond1) return false;
		break;

	case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetMountManager()->GetMountParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetFootPrint()->GetFootprintParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetWing()->GetWingParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetShengong()->GetShengongParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetShenyi()->GetShenyiParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_HALO_CAPA_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetHalo()->GetHaloParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetStoneManager()->GetTotalStoneLevel() < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_XIANNV_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_XIANNV) < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_JINGLING_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_JINGLING) < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetFightMountManager()->GetFightMountParam()->grade < cfg->cond2)
		{
			return false;
		}
	}
	break;
	case RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK:
	{
		if (cfg->cond2 == 0 || m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_TOTAL) < cfg->cond2)
		{
			return false;
		}
	}
	break;

	case RAND_ACTIVITY_TYPE_BOSS_KILLER:
		return false;
		break;
	}

	return true;
}

void RoleActivity::RACheckOpenServerGiveReweard(int ra_type)
{
	int sub_index = ra_type - RAND_ACTIVITY_TYPE_OPEN_SERVER_BEGIN;
	if (sub_index < 0 || sub_index >= OPEN_SERVER_ACTIVITY_COUNT)
	{
		return;
	}

	OpenServerSubActivityInfo &info = m_activity_info.open_server_sub_info_list[sub_index];
	if (0 == info.join_timestamp)
	{
		return;
	}

	info.join_timestamp = 0;

	const RandActivityOpenServerRewardItemConfig *cfg = NULL;

	for (int i = 1; i < RAND_ACTIVITY_OPEN_SERVER_REWARD_COUNT_MAX; i++)
	{
		if (0 == (info.reward_flag & (1 << i)))
		{
			cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityOpenServerRewardConfig(ra_type, i);
			if (NULL == cfg)
			{
				break;
			}

			if (!this->RACheckOpenServerFetchCond(ra_type, cfg))
			{
				continue;
			}

			info.reward_flag |= (1 << i);

			static MailContentParam contentparam; contentparam.Reset();

			for (int k = 0; k < cfg->reward_item_count && k < MAX_ATTACHMENT_ITEM_NUM; k++)
			{
				const ItemBase *item_base = ITEMPOOL->GetItem(cfg->reward_item_list[k].item_id);
				if (NULL != item_base)
				{
					contentparam.item_list[contentparam.item_count].item_id = cfg->reward_item_list[k].item_id;
					contentparam.item_list[contentparam.item_count].num = cfg->reward_item_list[k].num;
					contentparam.item_list[contentparam.item_count].is_bind = cfg->reward_item_list[k].is_bind;
					contentparam.item_list[contentparam.item_count].invalid_time = item_base->CalInvalidTime();
					contentparam.item_count++;
				}
			}

			int length = 0;
			switch (ra_type)
			{
			case RAND_ACTIVITY_TYPE_ROLE_UPLEVEL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_role_uplevel_content);
				break;

			case RAND_ACTIVITY_TYPE_PATA:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_pata_content);
				break;

			case RAND_ACTIVITY_TYPE_EXP_FB:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_exp_fb_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_mount_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_footprint_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_WING:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_wing_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_shengong_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_shenyi_content);
				break;

			case RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_first_charge_tuan_content);
				break;

			case RAND_ACTIVITY_TYPE_DAY_TOTAL_CHARGE:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_day_total_charge_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_TOTAL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_mount_total_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_TOTAL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_footprint_total_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_WING_TOTAL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_wing_total_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_TOTAL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_shengong_total_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_TOTAL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_shenyi_total_content);
				break;

			case RAND_ACTIVITY_TYPE_EQUIP_STRENGTH_TOTAL_LEVEL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_equip_strength_level_total_content);
				break;

			case RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_stone_level_total_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_MOUNT_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_mount_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_FOOTPRINT_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_footprint_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_WING_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_wing_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENGONG_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_shengong_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_UPGRADE_SHENYI_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_shenyi_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_HALO_CAPA_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_equip_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_STONE_TOTAL_LEVEL_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_stone_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_XIANNV_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_xiannv_cap_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_JINGLING_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_jingling_cap_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_FIGHT_MOUNT_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_upgrade_fight_mount_rank_unclaimed_content);
				break;

			case RAND_ACTIVITY_TYPE_TOTAL_CAP_RANK:
				length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_cap_rank_unclaimed_content);
				break;
			}

			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}
	}

	gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckOpenServerGiveReweard user[%d, %s], level[%d], ra_type[%d], reward_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), ra_type, (int)info.reward_flag);
}

void RoleActivity::RACheckOpenServerBossKillerGiveReweard(int ra_type)
{
	if (RAND_ACTIVITY_TYPE_BOSS_KILLER != ra_type)
	{
		return;
	}

	if (0 == m_activity_info.oga_kill_boss_join_timestamp)
	{
		return;
	}

	m_activity_info.oga_kill_boss_join_timestamp = 0;

	for (int i = 0; i < OGA_BOSS_REWARD_MAX_SEQ && i < 32; i++)
	{
		if ((m_activity_info.oga_kill_boss_reward_flag & (1 << i)) != 0)
		{
			continue;
		}

		const OGAKillBossReward *reward = LOGIC_CONFIG->GetOpenGameActivityCfg().GetKillBossReward(i);
		if (NULL == reward || reward->reward_item.item_id <= 0)
		{
			continue;
		}

		if (0 < reward->boss_seq_1 && reward->boss_seq_1 < OGA_BOSS_REWARD_MAX_SEQ)
		{
			if (0 == (m_activity_info.oga_kill_boss_flag & (static_cast<long long>(1) << reward->boss_seq_1)))
			{
				continue;
			}
		}

		if (0 < reward->boss_seq_2 && reward->boss_seq_2 < OGA_BOSS_REWARD_MAX_SEQ)
		{
			if (0 == (m_activity_info.oga_kill_boss_flag & (static_cast<long long>(1) << reward->boss_seq_2)))
			{
				continue;
			}
		}

		if (0 < reward->boss_seq_3 && reward->boss_seq_3 < OGA_BOSS_REWARD_MAX_SEQ)
		{
			if (0 == (m_activity_info.oga_kill_boss_flag & (static_cast<long long>(1) << reward->boss_seq_3)))
			{
				continue;
			}
		}

		if (0 < reward->boss_seq_4 && reward->boss_seq_4 < OGA_BOSS_REWARD_MAX_SEQ)
		{
			if (0 == (m_activity_info.oga_kill_boss_flag & (static_cast<long long>(1) << reward->boss_seq_4)))
			{
				continue;
			}
		}
		m_activity_info.oga_kill_boss_reward_flag |= (1 << i);

		// 邮件补发boss猎手奖励
		{
			static MailContentParam contentparam; contentparam.Reset();
			contentparam.AddItem(reward->reward_item.item_id, reward->reward_item.num, reward->reward_item.is_bind);

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_boss_killer_total_content);

			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckOpenServerGiveReweard user[%d, %s], level[%d], ra_type[%d], reward_flag[%d]",
			m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), ra_type, (int)m_activity_info.oga_kill_boss_reward_flag);
	}

}

void RoleActivity::OnRAItemCollectionOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ITEM_COLLECTION))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	switch (opera_type)
	{
	case Protocol::RA_ITEM_COLLECTION_OPERA_TYPE_QUERY_INFO:
	{
		this->SendCollectExchangeInfo();
	}
	break;

	case Protocol::RA_ITEM_COLLECTION_OPERA_TYPE_EXCHANGE:
	{
		this->OnRAItemCollectionExchange(param1);
	}
	break;
	}
}

void RoleActivity::OnRAItemCollectionExchange(int seq)
{
	if (m_role->GetSublock()->CheckHasLock())
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityItemCollectionRewardCfg::ConfigItem *reward_config = LOGIC_CONFIG->GetRandActivityCfg().GetItemCollectionRewardCfg(seq);
	if (NULL == reward_config) return;

	if (seq < 0 || seq >= RAND_ACTIVITY_ITEM_COLLECTION_REWARD_MAX_COUNT)
	{
		return;
	}

	if (m_activity_info.collection_exchange_times[seq] >= reward_config->exchange_times_limit)
	{
		m_role->NoticeNum(errornum::NT_CONVERTSHOP_CONVERT_COUNT_LIMIT);
		return;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	short stuff_count = 0;
	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

	for (int i = 0; i < reward_config->stuff_count && i < RandActivityItemCollectionRewardCfg::MAX_COLLECTION_STUFF_COUNT; i++)
	{
		if (reward_config->stuff_id_list[i].item_id > 0)
		{
			stuff_list[stuff_count].item_id = reward_config->stuff_id_list[i].item_id;
			stuff_list[stuff_count].num = reward_config->stuff_id_list[i].num;
			stuff_list[stuff_count].buyable = false;
			++stuff_count;
		}
	}

	if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
	{
		return;
	}

	if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "RoleActivity::OnRAItemCollectionOperaReq"))
	{
		return;
	}

	int grid_index = -1;
	if (!m_role->GetKnapsack()->Put(reward_config->reward_item, PUT_REASON_ITEM_COLLECTION_REWARD, &grid_index))
	{
		return;
	}

	m_activity_info.collection_exchange_times[seq]++;
	this->SendCollectExchangeInfo();

	m_role->NoticeNum(noticenum::NT_CONVERTSHOP_CONVERT_SUCC);

	// 日志
	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnRAItemCollectionOperaReq user[%d, %s], seq[%d], reward[%s]",
		m_role->GetUID(), m_role->GetName(), seq, ItemConfigDataLog(&reward_config->reward_item, NULL));
}

void RoleActivity::OnRaRefineOperaReq(int opera_type)
{
	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXP_REFINE);

	switch (opera_type)
	{
	case Protocol::RA_EXP_REFINE_OPERA_TYPE_BUY_EXP:
	{
		this->OnRARefineExpReq();
	}
	break;

	case Protocol::RA_EXP_REFINE_OPERA_TYPE_FETCH_REWARD_GOLD:
	{
		this->OnRAFetchRewardGold();
	}
	break;

	case Protocol::RA_EXP_REFINE_OPERA_TYPE_GET_INFO:
	{
		this->SendRAExpRefineInfo();
	}
	break;
	}
}

void RoleActivity::OnRARefineExpReq()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXP_REFINE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	const RandActivityExpRefineRewardCfg *exp_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityExpRefineRewardCfg(m_activity_info.refine_today_buy_time);
	if (NULL == exp_cfg)
	{
		m_role->NoticeNum(errornum::EN_EXP_REFINE_TODAY_TIME_MAX);
		return;
	}

	if (m_role->GetVip()->GetVipLevel() < exp_cfg->vip_level_limit)
	{
		m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
		return;
	}

	if (exp_cfg->consume_gold <= 0 || exp_cfg->reward_exp <= 0)
	{
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(exp_cfg->consume_gold, "ExpRefine"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int old_exchange_times = m_activity_info.refine_today_buy_time;
	++m_activity_info.refine_today_buy_time;

	// 给予
	m_role->AddExp(exp_cfg->reward_exp, "ExpRefine");
	m_activity_info.refine_reward_gold += exp_cfg->consume_gold;

	this->SendRAExpRefineInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "ExpRefine user %d %s, old_exchange_times %d, consume_gold %d reward_exp %lld",
		m_role->GetUID(), m_role->GetName(), old_exchange_times, exp_cfg->consume_gold, exp_cfg->reward_exp);
}

void RoleActivity::OnRAFetchRewardGold()
{
	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXP_REFINE))
	{
		return;
	}

	int reward_gold = m_activity_info.refine_reward_gold;
	if (0 >= reward_gold)
	{
		return;
	}

	m_role->GetKnapsack()->GetMoney()->AddGold(reward_gold, "ExpRefine");
	m_activity_info.refine_reward_gold = 0;

	this->SendRAExpRefineInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "ExpRefine user %d %s, fetch_reward_gold_bind %d", m_role->GetUID(), m_role->GetName(), reward_gold);
}

void RoleActivity::SendRAExpRefineInfo()
{
	Protocol::SCRAExpRefineInfo efi;

	efi.refine_today_buy_time = m_activity_info.refine_today_buy_time;
	efi.reserve_ch = 0;
	efi.refine_reward_gold = m_activity_info.refine_reward_gold;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&efi, sizeof(efi));
}

void RoleActivity::OnRARedEnvelopeGiftConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RED_ENVELOPE_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_RED_ENVELOPE_GIFT);

	// 获取当前天
	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_RED_ENVELOPE_GIFT), EngineAdapter::Instance().Time());
	if (day_index >= 0 && day_index < RAND_ACTIVITY_HONGBAO_HAOLI_MAX_COUNT)
	{
		m_activity_info.ra_red_envelope_gift_consume_gold_num_list[day_index] += consume_gold;
	}
	this->SendRARedEnvelopeGiftInfo();
}

void RoleActivity::FetchRedEnvelopeGiftDiamond(int day_index)
{
	// 活动还在开启中，不可以领
	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RED_ENVELOPE_GIFT))
	{
		return;
	}

	if (day_index < 0 || day_index >= RAND_ACTIVITY_HONGBAO_HAOLI_MAX_COUNT)
	{
		return;
	}

	if (0 != (m_activity_info.ra_red_envelope_gift_reward_flag & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CHARGE_REPAYMENT_HAS_FETCHED);
		return;
	}

	m_activity_info.ra_red_envelope_gift_reward_flag |= (1 << day_index);

	// 发放奖励
	const RandActivityRedEnvelopeGiftCfg &red_envelope_gift_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRedEnvelopeGiftCfg();
	m_role->GetKnapsack()->GetMoney()->AddGold(static_cast<int>(m_activity_info.ra_red_envelope_gift_consume_gold_num_list[day_index] * red_envelope_gift_cfg.percent / 10000), "FetchRedEnvelopeGiftDiamond");

	this->SendRARedEnvelopeGiftInfo();
}

void RoleActivity::SendRARedEnvelopeGiftInfo()
{
	Protocol::SCRARedEnvelopeGiftInfo pro;
	for (int i = 0; i < RAND_ACTIVITY_HONGBAO_HAOLI_MAX_COUNT; i++)
	{
		pro.consume_gold_num_list[i] = m_activity_info.ra_red_envelope_gift_consume_gold_num_list[i];
	}
	pro.reward_flag = m_activity_info.ra_red_envelope_gift_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
}

void RoleActivity::OnRAMarryMeOperaReq(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MARRY_ME))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	switch (opera_type)
	{
	case Protocol::RA_MARRYME_REQ_INFO:
	{
		this->SendRAMarryMeAllInfo();
	}
	break;

	default:
		break;
	}
}

void RoleActivity::SendRAMarryMeAllInfo()
{
	static Protocol::SCRAMarryMeAllInfo ramm;

	RandActivityMarryMe* activity = (RandActivityMarryMe*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MARRY_ME);
	if (NULL != activity)
	{
		CoupleInfo couple_list[RA_MARRY_SHOW_COUPLE_COUNT_MAX];

		int count = activity->GetCoupleInfoList(couple_list);

		int real_cout = 0;
		for (int index = 0; index < count && index < RA_MARRY_SHOW_COUPLE_COUNT_MAX; ++index)
		{
			ramm.counp_list[index].propose_id = couple_list[index].propose_id;
			UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(couple_list[index].propose_id, false);
			if (NULL != user_node)
			{
				user_node->GetName(ramm.counp_list[index].propose_name);

				ramm.counp_list[index].proposer_sex = user_node->sex;
			}

			ramm.counp_list[index].accept_proposal_id = couple_list[index].accept_proposal_id;
			user_node = UserCacheManager::Instance().GetUserNode(couple_list[index].accept_proposal_id, false);
			if (NULL != user_node)
			{
				user_node->GetName(ramm.counp_list[index].accept_proposal_name);

				ramm.counp_list[index].accept_proposal_sex = user_node->sex;
			}

			real_cout++;
		}

		ramm.cur_couple_count = real_cout;
		int send_len = sizeof(ramm) - sizeof(ramm.counp_list[0]) * (RA_MARRY_SHOW_COUPLE_COUNT_MAX - real_cout);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ramm, send_len);
	}
}

void RoleActivity::OnMarry(Role *target, int hunli_type)
{
	if (NULL == target || hunli_type < 0 || hunli_type >= QINGYUAN_HUNLI_MAX_TYPE)
	{
		return;
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MARRY_ME))
	{
		this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MARRY_ME);
		target->GetRoleActivity()->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MARRY_ME);

		m_activity_info.ra_marry_me_complete_huili_flag |= ( 1 << hunli_type);
		target->GetRoleActivity()->m_activity_info.ra_marry_me_complete_huili_flag |= (1 << hunli_type);

		bool is_reward_self = true;
		bool is_reward_target = true;

		{
			const int total_hunli_type_count = LOGIC_CONFIG->GetQingyuanCfg().GetHunliTypeCount();
			for (int i = 0; i < total_hunli_type_count && i < QINGYUAN_HUNLI_MAX_TYPE; ++i)
			{
				if (0 == (m_activity_info.ra_marry_me_complete_huili_flag & (1 << i)))
				{
					is_reward_self = false;
				}

				if (0 == (target->GetRoleActivity()->m_activity_info.ra_marry_me_complete_huili_flag & (1 << i)))
				{
					is_reward_target = false;
				}
			}
		}

		RandActivityMarryMe* activity = (RandActivityMarryMe*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MARRY_ME);
		if (NULL != activity && (is_reward_self || is_reward_target))
		{
			activity->AddCoupleCount();
			if (!activity->IsRewardCountLimit())
			{
				const ItemConfigData *reward_item = LOGIC_CONFIG->GetRandActivityCfg().GetMarryMeRewardItem(hunli_type);
				if (nullptr != reward_item)
				{
					const ItemBase *item_base = ITEMPOOL->GetItem(reward_item->item_id);
					if (NULL != item_base)
					{
						static MailContentParam contentparam;
						contentparam.Reset();
						contentparam.item_list[0].item_id = reward_item->item_id;
						contentparam.item_list[0].num = reward_item->num;
						contentparam.item_list[0].is_bind = (reward_item->is_bind) ? 1 : 0;
						contentparam.item_list[0].invalid_time = item_base->CalInvalidTime();

						int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_marry_me, reward_item->item_id);
						if (length > 0)
						{
							bool reward_title = false;

							if (is_reward_self && 0 == m_activity_info.ra_marry_me_fetch_title_reward)
							{
								reward_title = true;
								MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
								m_activity_info.ra_marry_me_fetch_title_reward = 1;
							}

							RoleActivityParam *target_param = target->GetRoleActivity()->GetParam();
							if (is_reward_target && nullptr != target_param && 0 == target_param->ra_marry_me_fetch_title_reward)
							{
								reward_title = true;
								MailRoute::MailToUser(target->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
								target_param->ra_marry_me_fetch_title_reward = 1;
							}

							if (reward_title)
							{
								activity->OnRoleRewardTitle(target, m_role);
							}
						}
					}
				}
			}
		}
	}
}

void RoleActivity::AddTurntableScore(long long consume_gold)
{
	const GoldTurntableOtherCfg *cfg = LOGIC_CONFIG->GetGoldTurntableConfig().GetOtherCfg();
	if (NULL == cfg || consume_gold <= 0)
	{
		return;
	}

	m_activity_info.gold_turntable_score += static_cast<int>(consume_gold);
	WorldStatus::Instance().AddGoldTurntablePool(cfg->per_transform * consume_gold / 100);

	if (cfg->sigle_cj_gold > 0 || m_activity_info.gold_turntable_score / cfg->sigle_cj_gold > 0)
	{
		this->SendGoldTurntableInfo();
	}
}

void RoleActivity::SendGoldTurntableInfo()
{
	Protocol::SCGoldTurntableInfo pro;
	pro.gold_num = WorldStatus::Instance().GetGoldTurntablePool();
	const GoldTurntableOtherCfg *cfg = LOGIC_CONFIG->GetGoldTurntableConfig().GetOtherCfg();
	if (pro.gold_num < cfg->min_pool)
	{
		WorldStatus::Instance().SetGoldTurntablePool(cfg->min_pool);
		pro.gold_num = cfg->min_pool;
	}

	pro.chou_jiang_times = 0;
	if (cfg->sigle_cj_gold > 0)
	{
		pro.chou_jiang_times = m_activity_info.gold_turntable_score / cfg->sigle_cj_gold;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&pro, sizeof(pro));
}

void RoleActivity::GoldTurntableChouJiang()
{
	const GoldTurntableOtherCfg *cfg = LOGIC_CONFIG->GetGoldTurntableConfig().GetOtherCfg();
	if (NULL == cfg) return;

	if (m_activity_info.gold_turntable_score < cfg->sigle_cj_gold || m_activity_info.gold_turntable_score <= 0) return;

	m_activity_info.gold_turntable_score -= cfg->sigle_cj_gold;

	const GoldTurntableRewardPoolCfg *reward = LOGIC_CONFIG->GetGoldTurntableConfig().RandRewardCfg();
	if (NULL != reward)
	{
		long long add_gold = reward->rewrad_gold;
		add_gold += reward->jianchi_per * WorldStatus::Instance().GetGoldTurntablePool() / 100;
		if (add_gold > 0)
		{
			m_role->GetKnapsack()->GetMoney()->AddGold(add_gold, "ZhuanPan");

			if (0 != reward->broadcast)
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_gold_turntable_notice,
					m_role->GetUID(), m_role->GetName(), m_role->GetCamp());
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}

		WorldStatus::Instance().AddGoldTurntablePool(-add_gold);
		if (WorldStatus::Instance().GetGoldTurntablePool() < cfg->min_pool)
		{
			WorldStatus::Instance().SetGoldTurntablePool(cfg->min_pool);
		}

		if (0 != reward->item.item_id)
		{
			m_role->GetKnapsack()->PutOrMail(reward->item, PUT_REASON_YUANBAO_ZHUANPAN);
		}

		Protocol::SCGoldTurntableReward pro;
		pro.index = reward->index;
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&pro, sizeof(pro));

		this->SendGoldTurntableInfo();
	}
}

// 连充特惠初-------------------------
void RoleActivity::OnRAContinueChongzhiOperaReqChu(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_CHU))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_CHU);

	switch (opera_type)
	{
	case Protocol::RA_CONTINUE_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAContinueChongzhiActivityInfoChu();
	}
	break;

	case Protocol::RA_CONTINUE_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnRAContinueChongzhiFetchRewardChu(param1);
	}
	break;
	}
}

void RoleActivity::OnRAContinueChongzhiAddChongzhiChu(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_CHU))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_CHU);

	m_activity_info.ra_continue_chongzhi_today_chongzhi_chu += (unsigned int)chongzhi;

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_CHU), EngineAdapter::Instance().Time()) + 1;
	if (m_activity_info.ra_continue_chongzhi_days_chu >= day_index || 1 == m_activity_info.ra_is_lei_chongzhi_chu)
	{
		this->SendRAContinueChongzhiActivityInfoChu();
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindexChu(m_activity_info.ra_continue_chongzhi_days_chu + 1, true, false);
	if (NULL == continue_chongzhi_info_cfg)
	{
		return;
	}

	if (m_activity_info.ra_continue_chongzhi_today_chongzhi_chu >= continue_chongzhi_info_cfg->need_chongzhi)
	{
		m_activity_info.ra_continue_chongzhi_days_chu++;
		m_activity_info.ra_is_lei_chongzhi_chu = 1;

		// 激活每日充值达标奖励
		m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_chu |= (1 << m_activity_info.ra_continue_chongzhi_days_chu);
	}

	this->SendRAContinueChongzhiActivityInfoChu();
}

void RoleActivity::SendRAContinueChongzhiActivityInfoChu()
{
	static Protocol::SCRAContinueChongzhiInfoChu cczi;
	cczi.today_chongzhi = m_activity_info.ra_continue_chongzhi_today_chongzhi_chu;
	cczi.can_fetch_reward_flag = m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_chu;
	cczi.has_fetch_reward_falg = m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_chu;
	cczi.continue_chongzhi_days = m_activity_info.ra_continue_chongzhi_days_chu;
	cczi.reserve1 = 0;
	cczi.reserve2 = 0;

	unsigned int send_len = sizeof(cczi);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cczi, send_len);
}

void RoleActivity::OnRAContinueChongzhiFetchRewardChu(int day_index)
{
	if (day_index <= 0 || day_index > static_cast<int>(m_activity_info.ra_continue_chongzhi_days_chu))
	{
		return;
	}

	if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_chu & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_chu & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_HAS_FETCH);
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindexChu(day_index, false, false);
	if (NULL == continue_chongzhi_info_cfg)
	{
		return;
	}

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_chongzhi_info_cfg->reward_item.item_id);
	if (NULL == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	{
		return;
	}

	if (reward_item_base->GetPileLimit() <= 0) return;

	int need_empty_slot_num = 1;
	need_empty_slot_num = continue_chongzhi_info_cfg->reward_item.num / reward_item_base->GetPileLimit();
	if (continue_chongzhi_info_cfg->reward_item.num % reward_item_base->GetPileLimit() > 0)
	{
		++need_empty_slot_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->Put(continue_chongzhi_info_cfg->reward_item, PUT_REASON_CONTINUE_CHONGZHI_FETCH_REWARD_CHU))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_chu |= (1 << day_index);

	this->SendRAContinueChongzhiActivityInfoChu();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAContinueChongzhiFetchRewardChu::user[%d, %s], index[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), day_index, ItemConfigDataLog(&continue_chongzhi_info_cfg->reward_item, NULL));
}

// 连充特惠高-----------------------------------
void RoleActivity::OnRAContinueChongzhiOperaReqGao(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_GAO))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_GAO);

	switch (opera_type)
	{
	case Protocol::RA_CONTINUE_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAContinueChongzhiActivityInfoGao();
	}
	break;

	case Protocol::RA_CONTINUE_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnRAContinueChongzhiFetchRewardGao(param1);
	}
	break;
	}
}

void RoleActivity::OnRAContinueChongzhiAddChongzhiGao(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_GAO))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_GAO);

	m_activity_info.ra_continue_chongzhi_today_chongzhi_gao += (unsigned int)chongzhi;

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI_GAO), EngineAdapter::Instance().Time()) + 1;
	if (m_activity_info.ra_continue_chongzhi_days_gao >= day_index || 1 == m_activity_info.ra_is_lei_chongzhi_gao)
	{
		this->SendRAContinueChongzhiActivityInfoGao();
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindexGao(m_activity_info.ra_continue_chongzhi_days_gao + 1, true, false);
	if (NULL == continue_chongzhi_info_cfg)
	{
		return;
	}

	if (m_activity_info.ra_continue_chongzhi_today_chongzhi_gao >= continue_chongzhi_info_cfg->need_chongzhi)
	{
		m_activity_info.ra_continue_chongzhi_days_gao++;
		m_activity_info.ra_is_lei_chongzhi_gao = 1;

		// 激活每日充值达标奖励
		m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_gao |= (1 << m_activity_info.ra_continue_chongzhi_days_gao);
	}

	this->SendRAContinueChongzhiActivityInfoGao();
}

void RoleActivity::SendRAContinueChongzhiActivityInfoGao()
{
	static Protocol::SCRAContinueChongzhiInfoGao cczi;
	cczi.today_chongzhi = m_activity_info.ra_continue_chongzhi_today_chongzhi_gao;
	cczi.can_fetch_reward_flag = m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_gao;
	cczi.has_fetch_reward_falg = m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_gao;
	cczi.continue_chongzhi_days = m_activity_info.ra_continue_chongzhi_days_gao;
	cczi.reserve1 = 0;
	cczi.reserve2 = 0;

	unsigned int send_len = sizeof(cczi);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cczi, send_len);
}

void RoleActivity::OnRAContinueChongzhiFetchRewardGao(int day_index)
{
	if (day_index <= 0 || day_index > static_cast<int>(m_activity_info.ra_continue_chongzhi_days_gao))
	{
		return;
	}

	if (0 == (m_activity_info.ra_continue_chongzhi_can_fetch_reward_flag_gao & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_gao & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_HAS_FETCH);
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueChongzhiRewardInfoWithdayindexGao(day_index, false, false);
	if (NULL == continue_chongzhi_info_cfg)
	{
		return;
	}

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_chongzhi_info_cfg->reward_item.item_id);
	if (NULL == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	{
		return;
	}

	if (reward_item_base->GetPileLimit() <= 0) return;

	int need_empty_slot_num = 1;
	need_empty_slot_num = continue_chongzhi_info_cfg->reward_item.num / reward_item_base->GetPileLimit();
	if (continue_chongzhi_info_cfg->reward_item.num % reward_item_base->GetPileLimit() > 0)
	{
		++need_empty_slot_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->Put(continue_chongzhi_info_cfg->reward_item, PUT_REASON_CONTINUE_CHONGZHI_FETCH_REWARD_GAO))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_continue_chongzhi_has_fetch_reward_flag_gao |= (1 << day_index);

	this->SendRAContinueChongzhiActivityInfoGao();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAContinueChongzhiFetchRewardGao::user[%d, %s], index[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), day_index, ItemConfigDataLog(&continue_chongzhi_info_cfg->reward_item, NULL));
}

void RoleActivity::OnRAGoldenPigOperateReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GOLDEN_PIG))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	switch (opera_type)
	{
	case Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_OPERATE_TYPE_REQ_INFO:
		this->SendRAGoldenPigSummonInfo();
		break;

	case Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_OPERATE_TYPE_SUMMON:
		this->OnRASummonGoldenPigReq(param);
		break;

	default:
		break;
	}
}

void RoleActivity::SendRAGoldenPigSummonInfo()
{
	RandActivityGoldenPig *activity = (RandActivityGoldenPig *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_GOLDEN_PIG);
	if (NULL == activity)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	const RandActivityGoldenPigOtherCfg *other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigOtherCfg();
	if (NULL == other_cfg || other_cfg->gold_consume <= 0)
	{
		return;
	}

	Protocol::SCGoldenPigSendInfo golden_pig_info;
	golden_pig_info.summon_credit = m_activity_info.ra_golden_pig_summon_credit / other_cfg->gold_consume;
	golden_pig_info.current_chongzhi = m_activity_info.ra_golden_pig_chongzhi;
	golden_pig_info.activity_end_time = activity->GetEndTime();

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&golden_pig_info, sizeof(golden_pig_info));
}

void RoleActivity::RAGoldenPigSendBossState()
{
	RandActivityGoldenPig *activity = (RandActivityGoldenPig *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_GOLDEN_PIG);
	if (NULL == activity)
	{
		return;
	}

	Protocol::SCGoldenPigBossState golden_pig_boss_state;
	golden_pig_boss_state.boss_state[Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_JUNIOR] =
		activity->GetGoldenPigBossState(Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_JUNIOR);
	golden_pig_boss_state.boss_state[Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_MEDIUM] =
		activity->GetGoldenPigBossState(Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_MEDIUM);
	golden_pig_boss_state.boss_state[Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_SENIOR] =
		activity->GetGoldenPigBossState(Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_SENIOR);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&golden_pig_boss_state, sizeof(golden_pig_boss_state));
}

void RoleActivity::OnRASummonGoldenPigReq(int param)
{
	if (param < Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_JUNIOR || param > Protocol::CSGoldenPigOperateReq::GOLDEN_PIG_SUMMON_TYPE_SENIOR)
	{
		return;
	}

	const RandActivityGoldenPigOtherCfg *other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}

	if (m_activity_info.ra_golden_pig_summon_credit < other_cfg->gold_consume * other_cfg->summon_cfg_list[param].summon_consume)
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	RandActivityGoldenPig *activity = (RandActivityGoldenPig *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_GOLDEN_PIG);
	if (NULL == activity)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	if (RandActivityGoldenPig::GOLDEN_PIG_STATE_EXIST == activity->GetGoldenPigBossState(param))
	{
		m_role->NoticeNum(errornum::EN_GOLDEN_PIG_EXIST);
		return;
	}

	// 消耗
	m_activity_info.ra_golden_pig_summon_credit -= other_cfg->gold_consume * other_cfg->summon_cfg_list[param].summon_consume;

	// 给与
	int boss_id = -1;
	ItemConfigData *item = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigRewardCfg(param, RandActivityGoldenPigRewardCfg::GOLDEN_PIG_REWARD_TYPE_SUMMON, boss_id);

	if (NULL != item && MONSTERPOOL->IsMonsterExist(boss_id))
	{
		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->scene_id, 0);
		if (NULL != scene)
		{
			Monster *monster = MONSTERPOOL->CreateMonster(boss_id, scene, other_cfg->summon_cfg_list[param].summon_pos);
			if (NULL != monster)
			{
				activity->SetGoldenPigBossSummonTime(param, static_cast<unsigned int>(EngineAdapter::Instance().Time()));
				activity->SetGoldenPigBossState(param, RandActivityGoldenPig::GOLDEN_PIG_STATE_EXIST);
				activity->SetGoldenPigBossObjID(param, monster->GetId());

				static MailContentParam contentparam;
				contentparam.Reset();
				int item_count = 0;

				contentparam.item_list[item_count].item_id = item->item_id;
				contentparam.item_list[item_count].num = item->num;
				contentparam.item_list[item_count].is_bind = (item->is_bind) ? 1 : 0;

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_summon_golden_pig_reward_content, boss_id);

				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}

				length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_summon_golden_pig,
					m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), boss_id, param);

				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}

				this->SendRAGoldenPigSummonInfo();
				World::GetInstWorld()->GetSceneManager()->OnRAGoldenPigSendBossState();
			}
		}
	}
}

void RoleActivity::OnKillGoldenPigBoss(int summon_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GOLDEN_PIG))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	const RandActivityGoldenPigOtherCfg *other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}

	int boss_id = -1;
	ItemConfigData *item = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigRewardCfg(summon_type, RandActivityGoldenPigRewardCfg::GOLDEN_PIG_REWARD_TYPE_KILLER, boss_id);

	if (NULL == item || boss_id == -1)
	{
		return;
	}

	RandActivityGoldenPig *activity = (RandActivityGoldenPig *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_GOLDEN_PIG);
	if (NULL == activity)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	activity->SetGoldenPigBossSummonTime(summon_type, 0);
	activity->SetGoldenPigBossState(summon_type, RandActivityGoldenPig::GOLDEN_PIG_STATE_NOT_EXIST);

	static MailContentParam contentparam;
	contentparam.Reset();
	int item_count = 0;

	contentparam.item_list[item_count].item_id = item->item_id;
	contentparam.item_list[item_count].num = item->num;
	contentparam.item_list[item_count].is_bind = (item->is_bind) ? 1 : 0;

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_kill_golden_reward_content, boss_id);

	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	}

	World::GetInstWorld()->GetSceneManager()->OnRAGoldenPigSendBossState();
}

void RoleActivity::OnRAOpenServerInvestOperateReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OPEN_SERVER_INVEST))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	switch (opera_type)
	{
	case Protocol::RA_OPEN_SERVER_INVEST_TYPE_INFO_REQ:
		this->SendRAOpenServerInvestInfo();
		break;
	case Protocol::RA_OPEN_SERVER_INVEST_TYPE_INVEST:
		this->OnRAInvest(param1);
		break;
	case Protocol::RA_OPEN_SERVER_INVEST_TYPE_FECTH_REWARD:
		this->OnRAOpenServerInvestFetchReward(param1, param2);
		break;
	default:
		break;
	}
}

void RoleActivity::SendRAOpenServerInvestInfo()
{
	Protocol::SCOpenServerInvestInfo invest_info;
	invest_info.reward_flag = m_activity_info.ra_open_server_invest_reward_flag;

	RandActivity *activty = RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_OPEN_SERVER_INVEST);
	if (NULL == activty)
	{
		return;
	}

	for (int i = 0; i < RandActivityOpenServerInvestOtherCfg::MAX_INVEST_TYPE; ++i)
	{
		const RandActivityOpenServerInvestOtherCfg *other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAServerInvestOtherCfg(i);
		if (NULL != other_cfg)
		{
			invest_info.time_limit[i] = other_cfg->invest_limit_time * 60 * 60 + activty->GetBeginTime();
		}

		invest_info.finish_param[i] = m_activity_info.ra_open_server_invest_reward_param[i];
	}

	invest_info.finish_param[RandActivityOpenServerInvestOtherCfg::INVEST_TPYE_BIPIN]++;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&invest_info, sizeof(invest_info));
}

void RoleActivity::OnRAInvest(int type)
{
	const RandActivityOpenServerInvestOtherCfg *other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAServerInvestOtherCfg(type);
	if (NULL == other_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_open_server_invest_reward_flag & (1 << (type * 8))))
	{
		m_role->NoticeNum(errornum::EN_OPEN_SERVER_INVEST_HAD_INVEST);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(other_cfg->consume, "OpenserverInvest"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 给予
	m_activity_info.ra_open_server_invest_reward_flag |= (1 << type * 8);

	{
		// 传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_openserver_invest,
			m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), type);

		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	m_role->GetKnapsack()->PutOrMail(other_cfg->reward_item, PUT_REASON_OPEN_SERVER_INVEST);

	this->AddOpenServerInvestFinishParam(RandActivityOpenServerInvestOtherCfg::INVEST_TYPE_ACTIVE, m_role->GetActiveDegree()->GetTotalDegree());

	this->SendRAOpenServerInvestInfo();
}

void RoleActivity::OnRAOpenServerInvestFetchReward(int type, int seq)
{
	const RandActivityOpenServerInvestRewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAServerInvestRewardCfg(type, seq);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_open_server_invest_reward_flag & (1 << (type * 8 + seq + 1))))
	{
		m_role->NoticeNum(errornum::EN_OPEN_SERVER_INVEST_REWARD);
		return;
	}

	if (seq > 0 && 0 == (m_activity_info.ra_open_server_invest_reward_flag & (1 << (type * 8 + seq))))
	{
		m_role->NoticeNum(errornum::EN_OPEN_SERVER_INVEST_LAST_REWARD);
		return;
	}

	if (seq == 0 && 0 == (m_activity_info.ra_open_server_invest_reward_flag & (1 << (type * 8))))
	{
		m_role->NoticeNum(errornum::EN_OPEN_SERVER_INVEST_NOT_INVEST);
		return;
	}

	// 检查限制
	if (static_cast<int>(m_activity_info.ra_open_server_invest_reward_param[type]) < reward_cfg->param &&
		RandActivityOpenServerInvestOtherCfg::INVEST_TPYE_BIPIN != type)
	{
		m_role->NoticeNum(errornum::EN_OPEN_SERVER_INVEST_UNFINISH);
		return;
	}

	if (static_cast<int>(m_activity_info.ra_open_server_invest_reward_param[type]) + 1 < reward_cfg->param &&
		RandActivityOpenServerInvestOtherCfg::INVEST_TPYE_BIPIN == type)
	{
		m_role->NoticeNum(errornum::EN_OPEN_SERVER_INVEST_UNFINISH);
		return;
	}

	// 给予
	m_activity_info.ra_open_server_invest_reward_flag |= (1 << (type * 8 + seq + 1));
	if (NULL != reward_cfg->reward_item_list)
	{
		m_role->GetKnapsack()->PutListOrMail(reward_cfg->reward_item_list, PUT_REASON_OPEN_SERVER_INVEST);
	}

	{
		// 传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_openserver_invest_reward,
			m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), type);

		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	this->SendRAOpenServerInvestInfo();
}

void RoleActivity::AddOpenServerInvestFinishParam(int type, int active_score)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OPEN_SERVER_INVEST))
	{
		return;
	}

	const RandActivityOpenServerInvestOtherCfg *other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAServerInvestOtherCfg(type);
	if (NULL == other_cfg)
	{
		return;
	}

	if (type < RandActivityOpenServerInvestOtherCfg::INVEST_TYPE_BOSS || type >= RandActivityOpenServerInvestOtherCfg::MAX_INVEST_TYPE)
	{
		return;
	}

	if (0 == (m_activity_info.ra_open_server_invest_reward_flag & (1 << (type * 8))))
	{
		return;
	}

	const RandActivityOpenServerInvestRewardCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAServerInvestRewardCfg(type, RAND_ACTIVITY_OPEN_SERVER_INVEST_MAX_COUNT - 1);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (RandActivityOpenServerInvestOtherCfg::INVEST_TYPE_ACTIVE == type)
	{
		if (active_score >= other_cfg->active_reward_limit && m_activity_info.ra_open_server_invest_reward_param[type] <= reward_cfg->param
			&& 0 == m_activity_info.ra_open_server_invest_is_add_active_param)
		{
			m_activity_info.ra_open_server_invest_is_add_active_param = 1;
			m_activity_info.ra_open_server_invest_reward_param[type]++;

			this->SendRAOpenServerInvestInfo();
		}
	}
	else if (m_activity_info.ra_open_server_invest_reward_param[type] <= reward_cfg->param)
	{
		m_activity_info.ra_open_server_invest_reward_param[type]++;

		this->SendRAOpenServerInvestInfo();
	}
}

void RoleActivity::AddXingzuoYijiGatherBox(int type)
{
	if (type >= 0 && type < XINGZUOYIJI_BOX_TYPE_MAX)
	{
		m_activity_info.xingzuoyiji_gather_box_num[type]++;
	}
}

void RoleActivity::OnRASingleChongZhiOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHONGZHI))
	{
		return;
	}

	switch (opera_type)
	{
	case Protocol::RA_SINGLE_CHONGZHI_OPERA_TYPE_INFO:
		this->SendSingleChongZhiAllInfo();
		break;

	case Protocol::RA_SINGLE_CHONGZHI_OPERA_TYPE_FETCH_REWARD:
		this->OnRASingleChongZhiFetchReward(param1);
		break;
	}
}

void RoleActivity::OnRASingleChongZhiFetchReward(int seq)
{
	if (!(m_activity_info.ra_single_chongzhi_reward_flag & (1 << seq)))
	{
		return;
	}

	const RandActivitySingleChongZhiRewardCfg::ItemConfig *item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChongZhiCfgBySeq(seq);
	if (NULL == item_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_role->GetKnapsack()->GetMoney()->AddGold(item_cfg->reward_gold, "RandActivitySingleChongZhi");
	m_role->GetKnapsack()->Put(item_cfg->reward_item, PUT_REASON_SINGLE_CHONGZHI_REWAED);

	m_activity_info.ra_single_chongzhi_reward_flag &= ~(1 << seq);
	m_activity_info.ra_single_chongzhi_is_reward_flag |= (1 << seq);

	this->SendSingleChongZhiAllInfo();

	return;
}

void RoleActivity::OnRASingleChongZhiGiveReward()
{
	for (int i = 0; i < RAND_ACTIVITY_SINGLE_CHONGZHI_MAX_CFG; ++i)
	{
		if (m_activity_info.ra_single_chongzhi_reward_flag & (1 << i))
		{
			const RandActivitySingleChongZhiRewardCfg::ItemConfig *item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChongZhiCfgBySeq(i);
			if (NULL == item_cfg)
			{
				continue;
			}

			const ItemBase *item_base = ITEMPOOL->GetItem(item_cfg->reward_item.item_id);
			if (NULL != item_base)
			{
				static MailContentParam contentparam; contentparam.Reset();
				contentparam.item_list[0].item_id = item_cfg->reward_item.item_id;
				contentparam.item_list[0].num = item_cfg->reward_item.num;
				contentparam.item_list[0].is_bind = (item_cfg->reward_item.is_bind) ? 1 : 0;
				contentparam.item_list[0].invalid_time = item_base->CalInvalidTime();
				contentparam.gold = item_cfg->reward_gold;

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_single_chongzhi_reward_content, item_cfg->need_gold);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

					gamelog::g_log_rand_activity.printf(LL_INFO, "RandActivitySingleChongzhiRoll::Reward user %d %s, reward_item %d, reward_num %d, reward_gold %d",
						m_role->GetUID(), m_role->GetName(), item_cfg->reward_item.item_id, item_cfg->reward_item.num, item_cfg->reward_gold);

					m_activity_info.ra_single_chongzhi_reward_flag &= ~(1 << i);
					m_activity_info.ra_single_chongzhi_is_reward_flag |= (1 << i);
				}
			}
		}
	}

	m_activity_info.ra_single_chongzhi_reward_flag = 0;
	m_activity_info.ra_single_chongzhi_is_reward_flag = 0;
	this->SendSingleChongZhiAllInfo();

	return;
}

void RoleActivity::SendSingleChongZhiAllInfo()
{
	static Protocol::SCRASingleChongZhiInfo sczi;

	sczi.fetch_reward_flag = m_activity_info.ra_single_chongzhi_reward_flag;
	sczi.is_fetch_reward_flag = m_activity_info.ra_single_chongzhi_is_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&sczi, sizeof(sczi));
	return;
}

void RoleActivity::OnRASingleChongZhiAddChongZhi(int gold_num)
{
	if (gold_num < 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHONGZHI))
	{
		return;
	}

	const RandActivitySingleChongZhiRewardCfg::ItemConfig *item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetSingleChongZhiCfgByGoldNum(gold_num);
	if (NULL == item_cfg)
	{
		return;
	}

	if (m_activity_info.ra_single_chongzhi_is_reward_flag & (1 << item_cfg->seq))
	{
		return;
	}

	m_activity_info.ra_single_chongzhi_reward_flag |= (1 << (item_cfg->seq));

	this->SendSingleChongZhiAllInfo();

	return;
}

void RoleActivity::OnRaXianyuanTreasOperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_XIANYUAN_TREAS))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_XIANYUAN_TREAS);

	switch (opera_type)
	{
	case Protocol::RA_XIANYUAN_TREAS_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRaXianyuanTreasInfo();
	}
	break;

	case Protocol::RA_XIANYUAN_TREAS_OPERA_TYPE_BUY:
	{
		this->OnRaXianyuanTreasBuy(param);
	}
	break;

	case Protocol::RA_XIANYUAN_TREAS_OPERA_TYPE_BUY_ALL:
	{
		this->OnRaXianyuanTreasBuyAll();
	}
	break;

	case Protocol::RA_XIANYUAN_TREAS_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRaXianyuanTreasFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRaXianyuanTreasInfo()
{
	Protocol::SCRAXianyuanTreasInfo scraxyti;

	scraxyti.all_buy_gift_fetch_flag = m_activity_info.ra_xianyuan_treas_all_buy_gift_fetch_flag;
	memcpy(scraxyti.xianyuan_list, m_activity_info.ra_xianyuan_treas_list, sizeof(scraxyti.xianyuan_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scraxyti, sizeof(scraxyti));
}

void RoleActivity::OnRaXianyuanTreasBuy(int seq)
{
	const RandActivityXianyuanTreasConfig *xianyuan_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCfg(seq);
	if (NULL == xianyuan_cfg)
	{
		return;
	}

	if (m_activity_info.ra_xianyuan_treas_list[seq].buy_day_index > 0)
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_ALREADY_BUY);
		return;
	}

	int act_last_days = LOGIC_CONFIG->GetRandActivityCfg().GetActivityLastedDays(RAND_ACTIVITY_TYPE_XIANYUAN_TREAS);
	if (act_last_days > LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasBuyLimitDay())
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_PASS_BUY_DAY);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(xianyuan_cfg->consume_gold, "RoleActivity::OnRaXianyuanTreasBuy"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_activity_info.ra_xianyuan_treas_list[seq].buy_day_index = act_last_days;
	m_activity_info.ra_xianyuan_treas_list[seq].num = 0;

	this->OnRaXianyuanTreasFetchAllBuyGift();

	this->SendRaXianyuanTreasInfo();

	// log
// 	ROLE_LOG_QUICK10(LOG_TYPE_RAND_ACTIVITY_XIANYUAN_TREAS, m_role, seq, NULL, "single_buy",
// 		NULL, xianyuan_cfg->consume_gold, act_last_days, NULL, NULL);

	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaXianyuanTreasBuy user[%d, %s], seq[%d], act_real_open_day[%d], buy_day_index[%d], consume_gold[%d]",
		m_role->GetUID(), m_role->GetName(), seq, act_last_days, m_activity_info.ra_xianyuan_treas_list[seq].buy_day_index, xianyuan_cfg->consume_gold);
}

void RoleActivity::OnRaXianyuanTreasBuyAll()
{
	int total_consume_gold = 0;

	int act_last_days = LOGIC_CONFIG->GetRandActivityCfg().GetActivityLastedDays(RAND_ACTIVITY_TYPE_XIANYUAN_TREAS);
	if (act_last_days > LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasBuyLimitDay())
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_PASS_BUY_DAY);
		return;
	}

	int count = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCount();
	for (int i = 0; i < count && i < RAND_ACTIVITY_XIANYUAN_TREAS_COUNT; ++i)
	{
		const RandActivityXianyuanTreasConfig *xianyuan_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCfg(i);
		if (NULL == xianyuan_cfg)
		{
			return;
		}

		if (m_activity_info.ra_xianyuan_treas_list[i].buy_day_index <= 0)
		{
			total_consume_gold += xianyuan_cfg->consume_gold;
		}
	}

	if (total_consume_gold <= 0)
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_HAVE_ALL_BUY);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(total_consume_gold, "RoleActivity::OnRaXianyuanTreasBuy"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	for (int index = 0; index < count && index < RAND_ACTIVITY_XIANYUAN_TREAS_COUNT; ++index)
	{
		if (m_activity_info.ra_xianyuan_treas_list[index].buy_day_index <= 0)
		{
			m_activity_info.ra_xianyuan_treas_list[index].buy_day_index = act_last_days;
		}
	}

	this->OnRaXianyuanTreasFetchAllBuyGift();

	this->SendRaXianyuanTreasInfo();

	// log
// 	ROLE_LOG_QUICK10(LOG_TYPE_RAND_ACTIVITY_XIANYUAN_TREAS, m_role, NULL, NULL, "all_buy",
// 		NULL, total_consume_gold, act_last_days, NULL, NULL);

	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaXianyuanTreasBuyAll user[%d, %s], total_consume_gold[%d], act_last_days[%d]",
		m_role->GetUID(), m_role->GetName(), total_consume_gold, act_last_days);
}

void RoleActivity::OnRaXianyuanTreasFetchReward(int seq)
{
	const RandActivityXianyuanTreasConfig *xianyuan_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCfg(seq);
	if (NULL == xianyuan_cfg)
	{
		return;
	}

	if (m_activity_info.ra_xianyuan_treas_list[seq].buy_day_index <= 0)
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_NO_BUY);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	int act_last_days = LOGIC_CONFIG->GetRandActivityCfg().GetActivityLastedDays(RAND_ACTIVITY_TYPE_XIANYUAN_TREAS);
	if (m_activity_info.ra_xianyuan_treas_list[seq].num > (act_last_days - m_activity_info.ra_xianyuan_treas_list[seq].buy_day_index))
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_ALREADY_FETCH);
		return;
	}

	if (m_activity_info.ra_xianyuan_treas_list[seq].num >= xianyuan_cfg->max_reward_day)
	{
		m_role->NoticeNum(errornum::EN_RA_XIANYUAN_TREAS_GIFT_FULL);
		return;
	}

	if (m_role->GetKnapsack()->Put(xianyuan_cfg->reward_item, PUT_REASON_RA_XIANYUAN_TREAS_REWARD))
	{
		++m_activity_info.ra_xianyuan_treas_list[seq].num;
		this->SendRaXianyuanTreasInfo();
	}

	// log
	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::OnRaXianyuanTreasFetchReward user[%d, %s], seq[%d], act_last_days[%d], num[%d]",
		m_role->GetUID(), m_role->GetName(), seq, act_last_days, m_activity_info.ra_xianyuan_treas_list[seq].num);
}

void RoleActivity::OnRaXianyuanTreasFetchAllBuyGift()
{
	if (m_activity_info.ra_xianyuan_treas_all_buy_gift_fetch_flag >= 1)
	{
		return;
	}

	for (int i = 0; i < LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasCount(); ++i)
	{
		if (m_activity_info.ra_xianyuan_treas_list[i].buy_day_index <= 0)
		{
			return;
		}
	}

	static MailContentParam contentparam; contentparam.Reset();
	const ItemConfigData reward_item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetXianyuanTreasAllBuyReward();

	contentparam.item_list[0].item_id = reward_item_cfg.item_id;
	contentparam.item_list[0].num = reward_item_cfg.num;
	contentparam.item_list[0].is_bind = (reward_item_cfg.is_bind) ? 1 : 0;

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_xianyuan_treas_all_buy_content,
		RAND_ACTIVITY_TYPE_XIANYUAN_TREAS);

	if (length > 0)
	{
		m_activity_info.ra_xianyuan_treas_all_buy_gift_fetch_flag = 1;
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	}

	gamelog::g_log_roleactivity.printf(LL_INFO, "RoleActivity::RaCheckXianyuanTReasMailReward user[%d, %s], xianyuan_treas_all_buy_gift_fetch_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_xianyuan_treas_all_buy_gift_fetch_flag);
}

void RoleActivity::OnRARushBuyingOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RUSH_BUYING))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_RUSH_BUYING);

	switch (opera_type)
	{
	case Protocol::RA_RUSH_BUYING_OPERA_TYPE_QUERY_ALL_INFO:
	{
		this->SendRARushBuyingAllInfo();
	}
	break;

	case Protocol::RA_RUSH_BUYING_OPERA_TYPE_BUY_ITEM:
	{
		this->OnRARushBuyingBuyItem(param1);
	}
	break;
	}
}

void RoleActivity::SendRARushBuyingAllInfo()
{
	RandActivityRushBuying *rush_buying_act = (RandActivityRushBuying*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_RUSH_BUYING);
	if (NULL == rush_buying_act)
	{
		return;
	}

	static Protocol::SCRARushBuyingAllInfo rrbai;

	rrbai.reserve_sh = 0;
	rrbai.buy_phase = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingPhase(EngineAdapter::Instance().Time());
	rrbai.item_count = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingSaleItemsCount(rrbai.buy_phase);
	rrbai.buy_end_timestamp = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingPhaseBeginTimestamp(rrbai.buy_phase) + LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingDuration() * SECOND_PER_MIN;

	short server_items_buy_times[RA_RUSH_BUYING_SALES_ITEMS_COUNT]; memset(server_items_buy_times, 0, sizeof(server_items_buy_times));
	rush_buying_act->GetServerItemBuyTimes(server_items_buy_times, RA_RUSH_BUYING_SALES_ITEMS_COUNT);

	for (int i = 0; i < rrbai.item_count && i < RA_RUSH_BUYING_SALES_ITEMS_COUNT; ++i)
	{
		rrbai.item_buy_times_list[i].server_buy_times = server_items_buy_times[i];
		rrbai.item_buy_times_list[i].role_buy_times = m_activity_info.ra_rush_buying_item_buying_times[i];
	}

	int send_len = sizeof(rrbai) - (RA_RUSH_BUYING_SALES_ITEMS_COUNT - rrbai.item_count) * sizeof(rrbai.item_buy_times_list[0]);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rrbai, send_len);
}

void RoleActivity::OnRARushBuyingBuyItem(int index)
{
	// 检查
	if (m_activity_info.ra_rush_buying_cur_pahse < 0)
	{
		m_role->NoticeNum(errornum::EN_RA_RUSH_BUYING_NOT_IN_TIME);
		return;
	}

	int items_count = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingSaleItemsCount(m_activity_info.ra_rush_buying_cur_pahse);

	if (index < 0 || index >= items_count || index >= RA_RUSH_BUYING_SALES_ITEMS_COUNT)
	{
		return;
	}

	{
		unsigned int cur_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		unsigned int buying_begin_timestamp = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingPhaseBeginTimestamp(m_activity_info.ra_rush_buying_cur_pahse);
		unsigned int buying_duration = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingDuration() * SECOND_PER_MIN;

		if (cur_timestamp < buying_begin_timestamp || cur_timestamp >= buying_begin_timestamp + buying_duration)
		{
			m_role->NoticeNum(errornum::EN_RA_RUSH_BUYING_NOT_IN_TIME);
			return;
		}
	}

	RandActivityRushBuying *rush_buying_act = (RandActivityRushBuying*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_RUSH_BUYING);
	if (NULL == rush_buying_act)
	{
		return;
	}

	const RandActivityRushBuyingPhaseConfig::SaleItemConfig * sale_item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingSaleItemCfg(m_activity_info.ra_rush_buying_cur_pahse, index);
	if (NULL == sale_item_cfg)
	{
		return;
	}

	if (m_activity_info.ra_rush_buying_item_buying_times[index] >= sale_item_cfg->role_buy_times_limit || m_activity_info.ra_rush_buying_item_buying_times[index] >= RA_RUSH_BUYING_MAX_ROLE_BUYING_TIMES)
	{
		m_role->NoticeNum(errornum::EN_RA_RUSH_BUYING_ROLE_BUY_TIMES_FULL);
		return;
	}

	if (rush_buying_act->GetServerItemBuyTimes(index) >= sale_item_cfg->server_buy_times_limit)
	{
		m_role->NoticeNum(errornum::EN_RA_RUSH_BUYING_SERVER_BUY_TIMES_FULL);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_HAS_NO_SPACING);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(sale_item_cfg->sale_price, "RoleActivity::OnRARushBuyingBuyItem"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 给予
	m_role->GetKnapsack()->Put(sale_item_cfg->sale_item, PUT_REASON_RA_RUSH_BUYING_BUY_ITEM);

	m_role->NoticeNum(noticenum::NT_RUSH_BUYING_BUY_ITEM_SUCC);

	++m_activity_info.ra_rush_buying_item_buying_times[index];
	rush_buying_act->AddServerItemBuyTimes(index);

	// 发送
	this->SendRARushBuyingAllInfo();

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, " RoleActivity::OnRARushBuyingBuyItem user[%d %s], buy_phase[%d], item_index[%d], item[%s], use_gold[%d], role_buy_times[%d], server_buy_times[%d]", m_role->GetUID(), m_role->GetName(),
		m_activity_info.ra_rush_buying_cur_pahse, index, ItemConfigDataLog(&sale_item_cfg->sale_item, NULL), sale_item_cfg->sale_price, m_activity_info.ra_rush_buying_item_buying_times[index], rush_buying_act->GetServerItemBuyTimes(index));
}

void RoleActivity::OnRaMapHuntOperaReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MAP_HUNT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MAP_HUNT);

	switch (opera_type)
	{
	case Protocol::RA_MAP_HUNT_OPERA_TYPE_ALL_INFO:
	{
		this->SendRAMapHuntInfo();
	}
	break;

	case Protocol::RA_MAP_HUNT_OPERA_TYPE_FLUSH:
	{
		bool is_get = true;
		this->OnRaMapHuntFlush(false, is_get);
	}
	break;

	case Protocol::RA_MAP_HUNT_OPERA_TYPE_AUTO_FLUSH:
	{
		for (int i = 0; i < param2; ++i)
		{
			bool is_get = false;
			bool ret = this->OnRaMapHuntQuicklyFlush(param1, is_get);
			if (!ret || is_get)
			{
				m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_MAPHUNT_AUTO_FLUSH, 0);
				return;
			}
		}

		if (param2 > 0)
		{
			m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_MAPHUNT_AUTO_FLUSH, 1);
		}

		if (0 == param2)
		{
			m_role->SendOperateResult(Protocol::SCOperateResult::OP_RA_MAPHUNT_AUTO_FLUSH, 0);
		}
	}
	break;

	case Protocol::RA_MAP_HUNT_OPERA_TYPE_HUNT:
	{
		this->OnRaMapHuntXunbao(param1);
	}
	break;

	case Protocol::RA_MAP_HUNT_OPERA_TYPE_FETCH_RETURN_REWARD:
	{
		this->OnRaMapHuntFetchReturnReward(param1);
	}
	break;
	}
}

void RoleActivity::SendRAMapHuntInfo(int extern_reward_route_id)
{
	Protocol::SCRAMapHuntAllInfo cmd;
	cmd.route_info.route_index = m_activity_info.ra_map_hunt_cur_route_info.route_index;
	cmd.route_info.route_active_flag = m_activity_info.ra_map_hunt_cur_route_info.route_active_flag;
	memcpy(cmd.route_info.city_list, m_activity_info.ra_map_hunt_cur_route_info.city_list, sizeof(cmd.route_info.city_list));
	cmd.route_info.city_fetch_flag = m_activity_info.ra_map_hunt_cur_route_info.city_fetch_flag;

	cmd.flush_times = m_activity_info.ra_map_hunt_play_times;
	cmd.next_flush_timestamp = m_activity_info.ra_map_hunt_next_flush_timestamp;
	cmd.return_reward_fetch_flag = m_activity_info.ra_map_hunt_return_reward_fetch_flag;
	cmd.cur_has_used_free_count = m_activity_info.ra_map_hunt_has_used_free_xunbao_count;
	cmd.can_extern_reward = extern_reward_route_id;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}

bool RoleActivity::OnRaMapHuntFlush(bool is_free, bool &is_get, const int city_id)
{
	int need_consume_gold = 0;
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (is_free)
	{
		if (now < m_activity_info.ra_map_hunt_next_flush_timestamp)
		{
			return false;
		}
	}
	else
	{
		need_consume_gold = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntFlushNeedGold();
		if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_consume_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
	}

	RandActivityMapHunt *map_hunt_act = (RandActivityMapHunt *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MAP_HUNT);
	if (nullptr == map_hunt_act)
	{
		return false;
	}

	const int server_chou_times = map_hunt_act->GetServerTotalFlushTimes();

	RandActivityMapHuntCityConfig::CityCfg *temp_cfg_list[MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE] = { NULL };
	bool iRet = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntRandCityCfg(MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE, temp_cfg_list, server_chou_times);
	if (!iRet)
	{
		return false;
	}

	for (int i = 0; i < MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE; ++i)
	{
		if (NULL != temp_cfg_list[i])
		{
			m_activity_info.ra_map_hunt_cur_route_info.city_list[i] = temp_cfg_list[i]->city_id;

			if (!is_get && city_id >= 0 && (temp_cfg_list[i]->city_id == city_id))		// || temp_cfg_list[i]->is_broadcast 刷到目标城市才停止
			{
				is_get = true;
			}

			if (temp_cfg_list[i]->is_broadcast)
			{
				m_role->NoticeNum(noticenum::NT_MAP_HUNT_GET_RARE_CITY);

				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_map_hunt_get_rare_city_content,
					m_role->GetUID(), m_role->GetName(), m_role->GetCamp());
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
				}
			}
		}
	}

	if (is_free)
	{
		m_activity_info.ra_map_hunt_next_flush_timestamp = (now + LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntFlushInterval() * SECOND_PER_MIN);
	}
	else
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_consume_gold, "RoleActivity::OnRaMapHuntFlush"))
		{
			return false;
		}
		++m_activity_info.ra_map_hunt_play_times;

		// 增加全服刷新次数
		map_hunt_act->AddFlushTimes(1);

		//ROLE_LOG_QUICK6(LOG_TYPE_RANDACTIVITY_ROLE_CONSUME_GOLD, m_role, RAND_ACTIVITY_TYPE_MAP_HUNT, m_activity_info.ra_role_map_hunt_consume_gold, NULL, NULL);
	}

	m_activity_info.ra_map_hunt_cur_route_info.city_fetch_flag = 0;

	this->SendRAMapHuntInfo();

	if (city_id < 0)
	{
		gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaMapHuntFlush user[%d %s], consume_gold[%d], reward_count[%d]",
			m_role->GetUID(), m_role->GetName(), need_consume_gold, MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE);
	}

	return true;
}

bool RoleActivity::OnRaMapHuntQuicklyFlush(const int city_id, bool &is_get)
{
	if (is_get)
	{
		return false;
	}

	bool iRet = this->OnRaMapHuntFlush(false, is_get, city_id);
	if (!iRet)
	{
		return false;
	}

	int need_consume_gold = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntFlushNeedGold();
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return false;
	}

	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaMapHuntQuicklyFlush user[%d %s], consume_gold[%d], reward_count[%d]",
		m_role->GetUID(), m_role->GetName(), need_consume_gold, MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE);

	//ROLE_LOG_QUICK6(LOG_TYPE_RANDACTIVITY_ROLE_CONSUME_GOLD, m_role, RAND_ACTIVITY_TYPE_MAP_HUNT, m_activity_info.ra_role_map_hunt_consume_gold, NULL, NULL);

	return true;
}

void RoleActivity::OnRaMapHuntXunbao(const int city_id)
{
	int need_gold = 0;
	bool is_free = false;

	if (LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntFreeXunbaoCount() - m_activity_info.ra_map_hunt_has_used_free_xunbao_count > 0)
	{
		is_free = true;
	}

	if (!is_free)
	{
		need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntXunbaoGold();
		if (need_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	RAMapHuntRouteInfo &route_info = m_activity_info.ra_map_hunt_cur_route_info;

	short cur_not_active_idx = 0;
	for (; cur_not_active_idx < MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE; ++cur_not_active_idx)
	{
		if ((route_info.route_active_flag & (1 << cur_not_active_idx)) <= 0)
		{
			break;
		}
	}

	short cur_city_list_idx = 0;
	for (; cur_city_list_idx < MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE; ++cur_city_list_idx)
	{
		if (route_info.city_list[cur_city_list_idx] == city_id)
		{
			break;
		}
	}

	if ((m_activity_info.ra_map_hunt_cur_route_info.city_fetch_flag & (1 << cur_city_list_idx)) > 0)
	{
		return;
	}

	//一个基础奖励和一个路线终极奖励
	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(2))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const ItemConfigData *base_reward = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntBaseReward(city_id);
	if (NULL == base_reward)
	{
		return;
	}

	if (!is_free)
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "OnRaMapHuntXunbao"))
		{
			return;
		}
	}
	else
	{
		++m_activity_info.ra_map_hunt_has_used_free_xunbao_count;
	}

	bool is_first = true;
	if (route_info.route_index != 0 && route_info.route_active_flag != 0)
	{
		is_first = false;
	}

	const RandActivityMapHuntRouteConfig::RouteCfg *route_cfg = NULL;
	if (!is_first)
	{
		route_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntRouteCfg(route_info.route_index);
		if (NULL == route_cfg)
		{
			return;
		}
	}

	// 第一次寻宝或者不在路线下一个要激活的城市
	if (is_first || (NULL != route_cfg && route_cfg->city_list[cur_not_active_idx] != city_id))
	{
		const int idx = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntRouteIndex(city_id);
		if (idx > 0)
		{
			route_info.route_index = idx;
			route_info.route_active_flag = 1;
			route_info.city_fetch_flag |= (1 << cur_city_list_idx);
		}
	}
	else
	{
		route_info.route_active_flag |= (1 << cur_not_active_idx);
		route_info.city_fetch_flag |= (1 << cur_city_list_idx);
	}

	m_role->GetKnapsack()->Put(*base_reward, PUT_REASON_MAP_HUNT_BASE_REWARD);

	gamelog::g_log_roleactivity.buff_printf("OnRaMapHuntXunbao user[%d %s]", m_role->GetUID(), m_role->GetName());
	gamelog::g_log_roleactivity.buff_printf(" base_reward[%s]", ItemConfigDataLog(base_reward, NULL));

	bool is_all_active = true;
	for (int i = 0; i < MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE; ++i)
	{
		if ((route_info.route_active_flag & (1 << i)) <= 0)
		{
			is_all_active = false;
		}
	}

	if (is_all_active && NULL != route_cfg)
	{
		m_role->GetKnapsack()->Put(route_cfg->reward_item, PUT_REASON_MAP_HUNT_EXTERN_REWARD);
		this->SendRAMapHuntInfo(route_cfg->route_index);

		gamelog::g_log_roleactivity.buff_printf(" extern_reward[%s]", ItemConfigDataLog(&route_cfg->reward_item, NULL));

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_MAP_HUNT, m_role->GetUID(), m_role->GetName(), route_cfg->reward_item.item_id, route_cfg->reward_item.num);

	}
	else
	{
		this->SendRAMapHuntInfo();
	}

	gamelog::g_log_roleactivity.commit_buff(LL_INFO);

	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaMapHuntXunbao user[%d %s], need_gold[%d]",
		m_role->GetUID(), m_role->GetName(), need_gold);
}

void RoleActivity::OnRaMapHuntFetchReturnReward(int index)
{
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if ((m_activity_info.ra_map_hunt_return_reward_fetch_flag & (1 << index)) > 0)
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	const RandActivityMapHuntServerRewardConfig::RewardCfg *temp_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMapHuntServerRewardCfg(index);
	if (NULL == temp_cfg)
	{
		return;
	}

	if (m_activity_info.ra_map_hunt_play_times < temp_cfg->need_flush_count)
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_XUNBAO_LIMIT_TIME);
		return;
	}

	m_activity_info.ra_map_hunt_return_reward_fetch_flag |= (1 << index);

	m_role->GetKnapsack()->Put(temp_cfg->reward_item, PUT_REASON_MAP_HUNT_RETURN_REWARD);
	this->SendRAMapHuntInfo();

	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRaMapHuntFetchServerReward user[%d %s], fetch_flag[%d], item[%s]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_map_hunt_return_reward_fetch_flag, ItemConfigDataLog(&temp_cfg->reward_item, NULL));
}

void RoleActivity::OnRaLightTowerExploreOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE);

	switch (opera_type)
	{
	case Protocol::RA_LIGHT_TOWER_EXPLORE_OPERA_TYPE_INFO:
	{
		this->SendLightTowerExploreInfo();
	}
	break;

	case Protocol::RA_LIGHT_TOWER_EXPLORE_OPERA_TYPE_DRAW:
	{
		this->OnRALightTowerExploreDraw(param1);
	}
	break;

	case Protocol::RA_LIGHT_TOWER_EXPLORE_OPERA_TYPE_FETCH_EXTERN_REWARD:
	{
		this->OnRALightTowerExploreFetchExternReward(param1);
	}
	break;

	case Protocol::RA_LIGHT_TOWER_EXPLORE_OPERA_TYPE_FETCH_SERVER_REWARD:
	{
		this->OnRALightTowerExploreFetchReturnReward(param1);
	}
	break;
	}
}

void RoleActivity::OnRALightTowerExploreDraw(int times)
{
	int need_gold = 0;
	if (1 == times)
	{
		need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreDrawOneGold();
	}
	else if (10 == times)
	{
		need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreDrawTenGold();
	}

	if (need_gold <= 0)
	{
		return;
	}

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, times))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_SPACE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int cur_layer = m_activity_info.ra_light_tower_cur_layer;
	int cur_index = m_activity_info.ra_light_tower_cur_index;
	int loop_times = 0;

	int reward_count = 0;
	ChestItemInfo reward_list[MAX_LIGHT_TOWER_EXPLORE_REWARD_COUNT];
	for (int i = 0; i < MAX_LIGHT_TOWER_EXPLORE_REWARD_COUNT; ++i)
	{
		reward_list[i].Reset();
	}

	const RandActivityLightTowerExploreCfg::LayerConfig *reward_cfg = NULL;

	Protocol::SCRALightTowerExploreDrawInfo cmd;
	cmd.reward_count = 0;

	gamelog::g_log_roleactivity.buff_printf("OnRALightTowerExploreDraw: user [%d][%s], item_list[", m_role->GetUID(), m_role->GetName());

	for (; reward_count < times && reward_count < MAX_LIGHT_TOWER_EXPLORE_REWARD_COUNT && loop_times < 1024;)
	{
		++loop_times;

		reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreReward(cur_layer);
		if (NULL == reward_cfg)
		{
			continue;
		}

		if (LIGHT_TOWER_EXPLORE_REWAED_TYPE_GOTO_LAYER == reward_cfg->reward_type)			//抽到跳转，给目标层的第一个奖励,否则直接给奖励
		{
			cur_layer = reward_cfg->goto_layer;
			reward_cfg = NULL;
			reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreReward(cur_layer, true);
			if (NULL == reward_cfg)
			{
				continue;
			}
		}

		reward_list[reward_count].item_id = reward_cfg->reward_item.item_id;
		reward_list[reward_count].num = reward_cfg->reward_item.num;
		reward_list[reward_count].is_bind = reward_cfg->reward_item.is_bind;
		++reward_count;

		cmd.reward_list[cmd.reward_count].layer = cur_layer;
		cmd.reward_list[cmd.reward_count].index = reward_cfg->index;
		++cmd.reward_count;

		if (reward_cfg->is_broadcast)
		{
			int notice_len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_light_tower_explore_reward_content,
				m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), reward_cfg->reward_item.item_id);

			if (notice_len > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, notice_len, SYS_MSG_CENTER_ROLL);
			}
		}

		cur_index = reward_cfg->index;
		m_activity_info.ra_light_tower_info[cur_layer] |= (1 << cur_index);

		gamelog::g_log_roleactivity.buff_printf("(%s)", ItemConfigDataLog(&reward_cfg->reward_item, NULL));
	}

	RandActivityLightTowerExplore *activity = (RandActivityLightTowerExplore *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE);
	if (NULL == activity)
	{
		gamelog::g_log_roleactivity.clear_buff();
		return;
	}
	m_activity_info.ra_light_tower_draw_times += times;

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "OnRaLightTowerExploreDraw"))
	{
		gamelog::g_log_roleactivity.clear_buff();
		return;
	}

	m_activity_info.ra_light_tower_cur_layer = cur_layer;
	m_activity_info.ra_light_tower_cur_index = cur_index;

	// 给予
	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, reward_count, reward_list, "Randactivity LightTowerExplore");

	if (sizeof(cmd) > 0)
	{
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
	}

	this->SendLightTowerExploreInfo();

	RandActivityLightTowerExplore *light_tower_expore_act = (RandActivityLightTowerExplore *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE);
	if (NULL != light_tower_expore_act)
	{
		//if (0 == m_activity_info.ra_tower_expore_join_flag)
		//{
		//	m_activity_info.ra_tower_expore_join_flag = 1;
		//	light_tower_expore_act->GetActivityParam()->join_uer_count++;
		//}

		if (0 == times)
		{
			light_tower_expore_act->GetActivityParam()->chou_one_time_count++;
		}
		else if (10 == times)
		{
			light_tower_expore_act->GetActivityParam()->chou_ten_time_count++;
		}

		if (need_gold > 0)
		{
			light_tower_expore_act->GetActivityParam()->cost_total_gold += need_gold;
		}
	}

	int log_join_user_cout = light_tower_expore_act->GetActivityParam()->join_uer_count;
	int log_total_gold = light_tower_expore_act->GetActivityParam()->cost_total_gold;
	int log_one_time_count = light_tower_expore_act->GetActivityParam()->chou_one_time_count;
	int log_ten_time_count = light_tower_expore_act->GetActivityParam()->chou_ten_time_count;
	int log_fifty_time_count = 0;

	char log_quick_str[LOG_BASE_LENGTH] = { 0 };
	SNPRINTF(log_quick_str, LOG_BASE_LENGTH, "join_user:%d, one_chou:%d, ten_chou:%d, fifty_chou:%d", log_join_user_cout, log_one_time_count, log_ten_time_count, log_fifty_time_count);

	LOG_QUICK8(gamelog::g_log_quick, LOG_TYPE_RANDACTIVITY_TOTAL_DATA, UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetPlatName(), RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE, log_total_gold, log_quick_str, NULL);

	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::OnRALightTowerExploreFetchExternReward(int layer)
{
	if (!this->CheckCanFetchLightTowerExploreExternReward(layer))
	{
		m_role->NoticeNum(errornum::EN_REWARD_NOT_SATISFY);
		return;
	}

	if ((m_activity_info.ra_light_tower_layer_extern_reward_fetch_flag & (1 << layer)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (NULL == knapsack || knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_HAS_NO_SPACING);
	}

	const RandActivityLightTowerExploreExternCfg *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreExternReward(layer);
	if (NULL == reward_cfg)
	{
		return;
	}

	m_activity_info.ra_light_tower_layer_extern_reward_fetch_flag |= 1 << layer;

	knapsack->Put(reward_cfg->reward_item, PUT_REASON_LIGHT_TOWER_EXPLORE_EXTERN_REWARD);

	this->SendLightTowerExploreInfo();
}

void RoleActivity::OnRALightTowerExploreFetchReturnReward(int index)
{
	if ((m_activity_info.ra_light_tower_return_reward_fetch_flag & (1 << index)) > 0)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_HAS_NO_SPACING);
		return;
	}

	const RandActivityLightTowerExploreReturnCfg *server_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreReturnReward(index);
	if (NULL == server_cfg)
	{
		return;
	}

	RandActivityLightTowerExplore *activity = (RandActivityLightTowerExplore*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE);
	if (NULL == activity)
	{
		return;
	}

	if (m_activity_info.ra_light_tower_draw_times < server_cfg->need_count)
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_XUNBAO_LIMIT_TIME);
		return;
	}

	m_activity_info.ra_light_tower_return_reward_fetch_flag |= (1 << index);

	m_role->GetKnapsack()->Put(server_cfg->reward_item, PUT_REASON_LIGHT_TOWER_EXPLORE_SERVER_REWARD);

	this->SendLightTowerExploreInfo();
}

bool RoleActivity::CheckCanFetchLightTowerExploreExternReward(int layer)
{
	const RandActivityLightTowerExploreCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLightTowerExploreLayerCfg(layer);
	if (NULL == cfg)
	{
		return false;
	}

	for (int i = 0; i < RA_LIGHT_TOWER_EXPLORE_MAX_PER_LAYER_REWAED_COUNT; ++i)
	{
		if (LIGHT_TOWER_EXPLORE_REWAED_TYPE_ITEM == cfg->reward_list[i].reward_type)
		{
			if ((m_activity_info.ra_light_tower_info[layer] & (1 << i)) <= 0)
			{
				return false;
			}
		}
	}

	return true;
}

void RoleActivity::SendLightTowerExploreInfo()
{
	RandActivityLightTowerExplore *activity = (RandActivityLightTowerExplore *)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_LIGHT_TOWER_EXPLORE);
	if (NULL == activity)
	{
		return;
	}

	Protocol::SCRALightTowerExploreInfo cmd;
	UNSTD_STATIC_CHECK(sizeof(cmd.light_tower_info) == sizeof(m_activity_info.ra_light_tower_info));
	memcpy(cmd.light_tower_info, m_activity_info.ra_light_tower_info, sizeof(cmd.light_tower_info));

	cmd.extern_reward_fetch_flag = m_activity_info.ra_light_tower_layer_extern_reward_fetch_flag;
	cmd.server_reward_fetcht_flag = m_activity_info.ra_light_tower_return_reward_fetch_flag;
	cmd.cur_index = m_activity_info.ra_light_tower_cur_index;
	cmd.cur_layer = m_activity_info.ra_light_tower_cur_layer;
	cmd.draw_times = m_activity_info.ra_light_tower_draw_times;
	int length = sizeof(cmd);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, length);
}

// ------------------------------
// 新累计充值
// ------------------------------
void RoleActivity::OnRANewTotalChargeOperaReq(int opera_type, int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE);

	switch (opera_type)
	{
	case Protocol::RA_NEW_TOTAL_CHARGE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRANewTotalChargeInfo();
	}
	break;

	case Protocol::RA_NEW_TOTAL_CHARGE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRANewTotalChargeFetchReward(seq);
	}
	break;
	}
}

void RoleActivity::OnRANewTotalChargeCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE);

	m_activity_info.ra_new_total_charge_value += (int)chongzhi;

	this->SendRANewTotalChargeInfo();
}

void RoleActivity::RACheckNewTotalChargeGiveReward()
{
	int last_activity_got_max_seq = LOGIC_CONFIG->GetRandActivityCfg().GetNewTotalChargeSeqWithCharge(m_activity_info.ra_new_total_charge_value);
	if (last_activity_got_max_seq < 0)
	{
		return;
	}

	for (int seq = 0; seq <= last_activity_got_max_seq; ++seq)
	{
		if (0 != (m_activity_info.ra_new_total_charge_reward_has_fetch_flag & (1 << seq)))
		{
			continue;
		}

		const RandActivityNewTotalChargeRewardConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetNewTotalChargeRewardWithSeq(seq);
		if (NULL == cfg_item)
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
				if (NULL != reward_item_base)
				{
					contentparam.item_list[reward_item_count].item_id = cfg_item->item_list[i].item_id;
					contentparam.item_list[reward_item_count].num = cfg_item->item_list[i].num;
					contentparam.item_list[reward_item_count].is_bind = (cfg_item->item_list[i].is_bind) ? 1 : 0;
					contentparam.item_list[reward_item_count].invalid_time = reward_item_base->CalInvalidTime();
					++reward_item_count;
				}
			}

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge_bu_reward_content,
				RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE);
			if (length > 0)
			{
				m_activity_info.ra_new_total_charge_reward_has_fetch_flag |= (1 << seq);
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		{
			// 日志
			std::string get_item_log;
			ItemConfigDataListLog(get_item_log, cfg_item->item_count, cfg_item->item_list);

			gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckNewTotalChargeGiveReward user[%d, %s], level[%d], reward_seq[%d], reward_flag[%d], item_list[%s]",
				m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), seq, m_activity_info.ra_new_total_charge_reward_has_fetch_flag, get_item_log.c_str());

			ROLE_LOG_QUICK6(LOG_TYPE_RAND_ACTIVITY_TOTAL_CHONGZHI, m_role, seq, m_activity_info.ra_new_total_charge_reward_has_fetch_flag, NULL, NULL);
		}
	}
}

void RoleActivity::SendRANewTotalChargeInfo()
{
	Protocol::SCRANewTotalChargeInfo tcgi;
	tcgi.reward_has_fetch_flag = m_activity_info.ra_new_total_charge_reward_has_fetch_flag;
	tcgi.total_charge_value = m_activity_info.ra_new_total_charge_value;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tcgi, sizeof(tcgi));
}

void RoleActivity::OnRANewTotalChargeFetchReward(int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE))
	{
		return;
	}

	if (seq < 0 || seq >= static_cast<int>(sizeof(m_activity_info.ra_new_total_charge_reward_has_fetch_flag) * 8))
	{
		return;
	}

	if (0 != (m_activity_info.ra_new_total_charge_reward_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_ALREADY_FETCH_REWARD);
		return;
	}

	const RandActivityNewTotalChargeRewardConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetNewTotalChargeRewardWithSeq(seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_new_total_charge_value < cfg_item->need_chongzhi)
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_TOTAL_CHONGZHI_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(cfg_item->item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_new_total_charge_reward_has_fetch_flag |= (1 << seq);
	this->SendRANewTotalChargeInfo();

	m_role->GetKnapsack()->PutList(cfg_item->item_count, cfg_item->item_list, PUT_REASON_RA_TOTAL_CHARGE);

	if (cfg_item->item_count > 0)
	{
		// 累计充值传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_total_charge_reward_chuanwen_content,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), cfg_item->need_chongzhi);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
		}
	}

	{
		// 日志
		std::string get_item_log;
		ItemConfigDataListLog(get_item_log, cfg_item->item_count, cfg_item->item_list);

		gamelog::g_log_roleactivity.printf(LL_INFO, "OnRANewTotalChargeFetchReward user[%d, %s], level[%d], reward_seq[%d], reward_flag[%d], item_list[%s]",
			m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), seq, m_activity_info.ra_new_total_charge_reward_has_fetch_flag, get_item_log.c_str());

		ROLE_LOG_QUICK6(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE, m_role, seq, m_activity_info.ra_new_total_charge_reward_has_fetch_flag, NULL, NULL);
	}
}

void RoleActivity::OnRAMagicShopOperaReq(int opera_type, int param_1, int param_2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MAGIC_SHOP))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MAGIC_SHOP);

	switch (opera_type)
	{
	case Protocol::RA_MAGIC_SHOP_OPERA_TYPE_ALL_INFO:
	{
		this->SendRAMagicShopAllInfo();
	}
	break;

	case Protocol::RA_MAGIC_SHOP_OPERA_TYPE_BUY_OR_FETCH:
	{
		this->OnRAMagicShopBuyOrFetchOpera(param_1, param_2);
	}
	break;

	default:
		break;
	}
}

void RoleActivity::OnRAMagicShopBuyOrFetchOpera(int type, int index)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MAGIC_SHOP))
	{
		return;
	}

	if (type < 0 || type >= RandActivityMagicShopConfig::RA_MAGIC_SHOP_BUY_TYPE_MAX) return;

	if (index < 0 || index >= RA_MAGIC_SHOP_ITEM_MAX_INDEX) return;

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityMagicShopConfig *magic_shop_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMagicShopCfg(type, index);
	if (NULL == magic_shop_cfg)
	{
		return;
	}

	switch (type)
	{
	case RandActivityMagicShopConfig::RA_MAGIC_SHOP_BUY_TYPE_FETCH:
	{
		if (0 != (m_activity_info.ra_magic_shop_fetch_reward_flag & (1 << index)))
		{
			m_role->NoticeNum(errornum::EN_CHARGE_REPAYMENT_HAS_FETCHED);
			return;
		}

		if (m_activity_info.ra_magic_shop_chongzhi_value < (unsigned int)magic_shop_cfg->need_gold)
		{
			m_role->NoticeNum(errornum::EN_CHONGZHI_TOTAL_RECHARGE_LIMIT);
			return;
		}

		m_activity_info.ra_magic_shop_fetch_reward_flag |= (1 << index);

		m_role->GetKnapsack()->Put(magic_shop_cfg->reward_item, PUT_REASON_MAGIC_SHOP_FETCH);

		{
			// 日志
			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAMagicShopBuyOrFetchOpera::user[%d, %s], type[%d], index[%d], reward_flag[%d], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), type, index, m_activity_info.ra_magic_shop_fetch_reward_flag,
				ItemConfigDataLog(&magic_shop_cfg->reward_item, NULL));

			ROLE_LOG_QUICK6(RAND_ACTIVITY_TYPE_MAGIC_SHOP, m_role, index, m_activity_info.ra_magic_shop_fetch_reward_flag, NULL, NULL);
		}
	}
	break;

	case RandActivityMagicShopConfig::RA_MAGIC_SHOP_BUY_TYPE_BUY:
	{
		if (0 != (m_activity_info.ra_magic_shop_buy_flag & (1 << index)))
		{
			m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_ALREADY_BUY);
			return;
		}

		// 检查元宝
		if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(magic_shop_cfg->need_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		// 消耗元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(magic_shop_cfg->need_gold, "RoleActivity::OnRAMagicShopBuyOrFetchOpera"))
		{
			return;
		}

		m_activity_info.ra_magic_shop_buy_flag |= (1 << index);

		m_role->GetKnapsack()->Put(magic_shop_cfg->reward_item, PUT_REASON_MAGIC_SHOP_BUY);

		{
			// 日志
			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAMagicShopBuyOrFetchOpera::user[%d, %s], type[%d], index[%d], reward_flag[%d], gold[%d], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), type, index, m_activity_info.ra_magic_shop_buy_flag,
				magic_shop_cfg->need_gold, ItemConfigDataLog(&magic_shop_cfg->reward_item, NULL));

			ROLE_LOG_QUICK6(RAND_ACTIVITY_TYPE_MAGIC_SHOP, m_role, index, m_activity_info.ra_magic_shop_buy_flag, NULL, NULL);
		}
	}
	break;

	default:
		break;
	}

	this->SendRAMagicShopAllInfo();
}

void RoleActivity::SendRAMagicShopAllInfo()
{
	static Protocol::SCRAMagicShopAllInfo msai;

	msai.magic_shop_fetch_reward_flag = m_activity_info.ra_magic_shop_fetch_reward_flag;
	msai.magic_shop_buy_flag = m_activity_info.ra_magic_shop_buy_flag;
	msai.magic_shop_chongzhi_value = m_activity_info.ra_magic_shop_chongzhi_value;
	msai.activity_day = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_MAGIC_SHOP), EngineAdapter::Instance().Time()) + 1;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&msai, sizeof(msai));
}

void RoleActivity::OnRAMagicShopCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MAGIC_SHOP))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MAGIC_SHOP);

	m_activity_info.ra_magic_shop_chongzhi_value += (int)chongzhi;

	this->SendRAMagicShopAllInfo();
}

void RoleActivity::RACheckMagicShopGiveReward()
{
	for (int i = 0; i < RA_MAGIC_SHOP_ITEM_MAX_INDEX; ++i)
	{
		if (0 != (m_activity_info.ra_magic_shop_fetch_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityMagicShopConfig *magic_shop_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetMagicShopCfgByIndex(i);
		if (NULL == magic_shop_cfg)
		{
			return;
		}

		if (m_activity_info.ra_magic_shop_chongzhi_value < (unsigned int)magic_shop_cfg->need_gold)
		{
			continue;
		}

		{
			// 发邮件
			static MailContentParam contentparam; contentparam.Reset();

			contentparam.item_list[0].item_id = magic_shop_cfg->reward_item.item_id;
			contentparam.item_list[0].num = magic_shop_cfg->reward_item.num;
			contentparam.item_list[0].is_bind = (magic_shop_cfg->reward_item.is_bind) ? 1 : 0;

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_magic_shop_reward_content);
			if (length > 0)
			{
				m_activity_info.ra_magic_shop_fetch_reward_flag |= (1 << i);
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

		{
			// 日志
			gamelog::g_log_rand_activity.printf(LL_INFO, "RACheckMagicShopGiveReward::user[%d, %s], type[%d], index[%d], reward_flag[%d], reward_item[%s]",
				m_role->GetUID(), m_role->GetName(), RandActivityMagicShopConfig::RA_MAGIC_SHOP_BUY_TYPE_FETCH, i, m_activity_info.ra_magic_shop_fetch_reward_flag,
				ItemConfigDataLog(&magic_shop_cfg->reward_item, NULL));

			ROLE_LOG_QUICK6(RAND_ACTIVITY_TYPE_MAGIC_SHOP, m_role, i, m_activity_info.ra_magic_shop_buy_flag, NULL, NULL);
		}
	}
}

void RoleActivity::SendLimitTimeRebateInfo()
{
	Protocol::SCRALimitTimeRebateInfo msg;

	msg.chongzhi_days = m_activity_info.ra_limit_time_rebate_total_chongzhi_days;
	msg.cur_day_chongzhi = m_activity_info.ra_limit_time_rebate_cur_day_chongzhi;
	msg.reward_flag = m_activity_info.ra_limit_time_rebate_reward_flag;
	memcpy(msg.chongzhi_day_list, m_activity_info.ra_limit_time_rebate_chongzhi_list, sizeof(msg.chongzhi_day_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&msg, sizeof(msg));
}

void RoleActivity::OnRALimitTimeRebateOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LIMIT_TIME_REBATE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LIMIT_TIME_REBATE);

	switch (opera_type)
	{
	case Protocol::RA_LIMIT_TIME_REBATE_OPERA_TYPE_INFO:
	{
		this->SendLimitTimeRebateInfo();
	}
	break;

	case Protocol::RA_LIMIT_TIME_REBATE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRaLimitTimeRebateFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRaLimitTimeRebateFetchReward(int seq)
{
	if (seq < 0 || seq >= RA_LIMIT_TIME_REBATE_MAX_CFG_COUNT)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (0 != (m_activity_info.ra_limit_time_rebate_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_REWARD_HAS_FETCH);
		return;
	}

	const LimitTimeRebateItem *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeRebateItemCfg(seq);
	if (NULL == cfg)
	{
		return;
	}

	int satisfied_day = 0;
	for (int i = 0; i < m_activity_info.ra_limit_time_rebate_total_chongzhi_days && i < RA_LIMIT_TIME_REBATE_MAX_DAY; i++)
	{
		if (m_activity_info.ra_limit_time_rebate_chongzhi_list[i] >= cfg->chongzhi_cout)
		{
			satisfied_day++;
		}
	}

	if (satisfied_day < cfg->need_day)
	{
		m_role->NoticeNum(errornum::EN_RA_LIMIT_TIME_REBATE_CHONGZHI_DAY_LIMIT);
		return;
	}

	knapsack->Put(cfg->reward_item, PUT_RA_LIMIT_TIME_REBATE_REWARD);

	m_activity_info.ra_limit_time_rebate_reward_flag |= (1 << seq);
	this->SendLimitTimeRebateInfo();
}

void RoleActivity::OnRaLimitTimeRebateAddchongzhi(int chongzhi_count)
{
	if (chongzhi_count <= 0) return;

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LIMIT_TIME_REBATE))
	{
		return;
	}

	if (0 == m_activity_info.ra_limit_time_rebate_cur_day_is_chongzhi)
	{
		m_activity_info.ra_limit_time_rebate_cur_day_is_chongzhi = 1;
		m_activity_info.ra_limit_time_rebate_total_chongzhi_days++;
	}

	m_activity_info.ra_limit_time_rebate_cur_day_chongzhi += chongzhi_count;

	if (m_activity_info.ra_limit_time_rebate_total_chongzhi_days > 0 && m_activity_info.ra_limit_time_rebate_total_chongzhi_days <= RA_LIMIT_TIME_REBATE_MAX_DAY)
	{
		m_activity_info.ra_limit_time_rebate_chongzhi_list[m_activity_info.ra_limit_time_rebate_total_chongzhi_days - 1] += chongzhi_count;
	}

	this->SendLimitTimeRebateInfo();
}

void RoleActivity::OnRATimeLimitGiftOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIME_LIMIT_GIFT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TIME_LIMIT_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_TIMELIMIT_GIFT_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATimeLimitGiftInfo();
	}
	break;

	case Protocol::RA_TIMELIMIT_GIFT_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRATimeLimitGiftFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRATimeLimitGiftCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIME_LIMIT_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TIME_LIMIT_GIFT);

	const int vip_level = m_activity_info.ra_time_limit_gift_join_vip_level;
	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_time_limit_gift_begin_timestamp) + 1;

	const RandActivityLimitTimeGiftCfg::SubItemCfg *ltg_sub_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeGiftRewardCfg(opengame_day, vip_level);
	if (nullptr == ltg_sub_cfg)
	{
		return;
	}

	if (chongzhi >= ltg_sub_cfg->need_chongzhi_num)
	{
		this->m_activity_info.ra_time_limit_gift_reward_can_fetch_flag |= (1 << ltg_sub_cfg->seq);				// 可以领取
		this->SendRATimeLimitGiftInfo();
	}
}

void RoleActivity::SendRATimeLimitGiftInfo()
{
	static Protocol::SCRATimeLimitGiftInfo tlgi;

	tlgi.reward_can_fetch_flag = m_activity_info.ra_time_limit_gift_reward_can_fetch_flag;
	tlgi.reward_fetch_flag = m_activity_info.ra_time_limit_gift_reward_has_fetch_flag;
	tlgi.join_vip_level = m_activity_info.ra_time_limit_gift_join_vip_level;
	tlgi.open_flag = m_activity_info.ra_time_limit_gift_open_flag;
	tlgi.begin_timestamp = m_activity_info.ra_time_limit_gift_begin_timestamp;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tlgi, sizeof(tlgi));
}

void RoleActivity::OnRATimeLimitGiftFetchReward(int seq)
{
	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_time_limit_gift_begin_timestamp) + 1;

	const RandActivityLimitTimeGiftCfg::SubItemCfg *tlg_sub_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeGiftRewardCfgBySeq(opengame_day, seq);
	if (NULL == tlg_sub_cfg)
	{
		return;
	}

	if (0 == (m_activity_info.ra_time_limit_gift_reward_can_fetch_flag & (1 << tlg_sub_cfg->seq)))
	{
		m_role->NoticeNum(errornum::EN_TIME_LIMIT_GIFT_REWARD_HAS_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_time_limit_gift_reward_has_fetch_flag & (1 << tlg_sub_cfg->seq)))
	{
		m_role->NoticeNum(errornum::EN_TIME_LIMIT_GIFT_REWARD_HAS_FETCH);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(tlg_sub_cfg->item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 消耗
	m_activity_info.ra_time_limit_gift_reward_has_fetch_flag |= (1 << tlg_sub_cfg->seq);
	m_activity_info.ra_time_limit_gift_open_flag = 0;
	m_activity_info.ra_time_limit_gift_reward_can_fetch_flag &= ~(1 << tlg_sub_cfg->seq);

	// 发奖励
	m_role->GetKnapsack()->PutListOrMail(tlg_sub_cfg->reward_item_list, PUT_REASON_TIME_LIMIT_GIFT);
	this->SendRATimeLimitGiftInfo();

	// 传闻
	int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_time_limit_gift_reward_content,
		m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), tlg_sub_cfg->need_chongzhi_num, tlg_sub_cfg->need_chongzhi_num, tlg_sub_cfg->gift_value);
	if (length > 0)
	{
		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
	}
}

void RoleActivity::RACheckTimeLimitGiftReward()
{
	const int vip_level = m_activity_info.ra_time_limit_gift_join_vip_level;
	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_time_limit_gift_begin_timestamp) + 1;

	const RandActivityLimitTimeGiftCfg::SubItemCfg *tlg_sub_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeGiftRewardCfg(opengame_day, vip_level);
	if (nullptr != tlg_sub_cfg)
	{
		if (0 != (m_activity_info.ra_time_limit_gift_reward_can_fetch_flag & (1 << tlg_sub_cfg->seq))
			&& 0 == (m_activity_info.ra_time_limit_gift_reward_has_fetch_flag & (1 << tlg_sub_cfg->seq)))
		{
			m_activity_info.ra_time_limit_gift_reward_has_fetch_flag |= (1 << tlg_sub_cfg->seq);
			m_activity_info.ra_time_limit_gift_reward_can_fetch_flag &= ~(1 << tlg_sub_cfg->seq);

			MailContentParam contentparam; contentparam.Reset();
			for (int item_count = 0; item_count < tlg_sub_cfg->item_count && item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
			{
				contentparam.AddItem(tlg_sub_cfg->reward_item_list[item_count]);
			}

			int length_1 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_time_limit_gift_reward_mail);

			if (length_1 > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}
	}

	m_activity_info.ra_time_limit_gift_join_vip_level = m_role->GetVip()->GetVipLevel();
	m_activity_info.ra_time_limit_gift_open_flag = 0;
	m_activity_info.ra_time_limit_gift_reward_can_fetch_flag = 0;
	m_activity_info.ra_time_limit_gift_reward_has_fetch_flag = 0;

	this->SendRATimeLimitGiftInfo();
}

void RoleActivity::OnRAHaloUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAHaloUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAHaloUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAHaloUpgradeInfo()
{
	Protocol::SCRAHaloUpgradeInfo hui;

	hui.grade = m_role->GetHalo()->GetHaloParam()->grade;
	hui.can_fetch_reward_flag = m_activity_info.ra_halo_upgrade_can_reward_flag;
	hui.fetch_reward_flag = m_activity_info.ra_halo_upgrade_fetch_reward_flag;
	hui.rare_fetch_reward_flag = m_activity_info.ra_halo_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&hui, sizeof(hui));
}

void RoleActivity::OnRAHaloUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_halo_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_halo_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ)
	{
		return;
	}

	if (0 == (m_activity_info.ra_halo_upgrade_can_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_halo_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_halo_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetHaloUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetHalo()->GetHaloParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_halo_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_HALO_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_halo_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_halo_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_HALO_UPGRADE_REWARD);
		}
	}

	this->SendRAHaloUpgradeInfo();
}

void RoleActivity::CheckRAHaloUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_HALO_UPGRADE_NEW);

	//const int old_can_fetch_flag = m_activity_info.ra_halo_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_halo_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetHaloUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetHalo()->GetHaloParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_halo_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_halo_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_halo_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAHaloUpgradeInfo();
}

void RoleActivity::OnRAFootprintUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAFootprintUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAFootPrintUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAFootprintUpgradeInfo()
{
	Protocol::SCRAFootPrintUpgradeInfo fui;

	fui.grade = m_role->GetFootPrint()->GetFootprintParam()->grade;
	fui.can_fetch_reward_flag = m_activity_info.ra_footprint_upgrade_can_reward_flag;
	fui.fetch_reward_flag = m_activity_info.ra_footprint_upgrade_fetch_reward_flag;
	fui.rare_fetch_reward_flag = m_activity_info.ra_footprint_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&fui, sizeof(fui));
}

void RoleActivity::OnRAFootPrintUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_footprint_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_footprint_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ)
	{
		return;
	}

	if (0 == (m_activity_info.ra_footprint_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_footprint_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_footprint_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetFootPrintUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetFootPrint()->GetFootprintParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_footprint_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_FOOTPRINT_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_footprint_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_footprint_upgrade_rare_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_FOOTPRINT_UPGRADE_REWARD);
		}
	}

	this->SendRAFootprintUpgradeInfo();
}

void RoleActivity::CheckRAFootPrintUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_FOOTPRINT_UPGRADE_NEW);

	 //const int old_can_fetch_flag = m_activity_info.ra_footprint_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_footprint_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetFootPrintUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetFootPrint()->GetFootprintParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_footprint_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_footprint_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_footprint_upgrade_fetch_reward_flag = 0;	
	//}

	this->SendRAFootprintUpgradeInfo();
}

void RoleActivity::OnRAFightMountUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAFightMountUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAFightmountUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAFightMountUpgradeInfo()
{
	Protocol::SCRAFightMountUpgradeInfo fui;

	fui.grade = m_role->GetFightMountManager()->GetFightMountParam()->grade;
	fui.can_fetch_reward_flag = m_activity_info.ra_fightmount_upgrade_can_reward_flag;
	fui.fetch_reward_flag = m_activity_info.ra_fightmount_upgrade_fetch_reward_flag;
	fui.rare_fetch_reward_flag = m_activity_info.ra_fightmount_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&fui, sizeof(fui));
}

void RoleActivity::OnRAFightmountUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_fightmount_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_fightmount_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_fightmount_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_fightmount_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_fightmount_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetFightMountUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetFightMountManager()->GetFightMountParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_fightmount_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_FIGHTMOUNT_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_fightmount_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_fightmount_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_FIGHTMOUNT_UPGRADE_REWARD);
		}
	}

	this->SendRAFightMountUpgradeInfo();
}

void RoleActivity::CheckRAFightMountUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_FIGHTMOUNT_UPGRADE_NEW);

	//const int old_can_fetch_flag = m_activity_info.ra_fightmount_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_fightmount_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetFightMountUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetFightMountManager()->GetFightMountParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_fightmount_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_fightmount_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_fightmount_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAFightMountUpgradeInfo();
}

void RoleActivity::OnRAShengongUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAShengongUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAShengongUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAShengongUpgradeInfo()
{
	Protocol::SCRAShengongUpgradeInfo sgui;

	sgui.grade = m_role->GetShengong()->GetShengongParam()->grade;
	sgui.can_fetch_reward_flag = m_activity_info.ra_shengong_upgrade_can_reward_flag;
	sgui.fetch_reward_flag = m_activity_info.ra_shengong_upgrade_fetch_reward_flag;
	sgui.rare_fetch_reward_flag = m_activity_info.ra_shengong_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&sgui, sizeof(sgui));
}

void RoleActivity::OnRAShengongUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shengong_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shengong_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_shengong_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_shengong_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_shengong_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShengongUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetShengong()->GetShengongParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_shengong_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_SHENGONG_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_shengong_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_shengong_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_SHENGONG_UPGRADE_REWARD);
		}
	}

	this->SendRAShengongUpgradeInfo();
}

void RoleActivity::CheckRAShengongUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHENGONG_UPGRADE_NEW);

	//const int old_can_fetch_flag = m_activity_info.ra_shengong_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_shengong_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShengongUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetShengong()->GetShengongParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_shengong_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_shengong_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_shengong_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAShengongUpgradeInfo();
}

void RoleActivity::OnRAShenyiUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAShenyiUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAShenyiUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAShenyiUpgradeInfo()
{
	Protocol::SCRAShenyiUpgradeInfo sui;

	sui.grade = m_role->GetShenyi()->GetShenyiParam()->grade;
	sui.can_fetch_reward_flag = m_activity_info.ra_shenyi_upgrade_can_reward_flag;
	sui.fetch_reward_flag = m_activity_info.ra_shenyi_upgrade_fetch_reward_flag;
	sui.rare_fetch_reward_flag = m_activity_info.ra_shenyi_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&sui, sizeof(sui));
}

void RoleActivity::OnRAShenyiUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shenyi_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_shenyi_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_shenyi_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_shenyi_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_shenyi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShenyiUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetShenyi()->GetShenyiParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_shenyi_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_SHENYI_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_shenyi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_shenyi_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_SHENYI_UPGRADE_REWARD);
		}
	}

	this->SendRAShenyiUpgradeInfo();
}

void RoleActivity::CheckRAShenyiUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHENYI_UPGRADE_NEW);

	//const int old_can_fetch_flag = m_activity_info.ra_shenyi_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_shenyi_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetShenyiUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetShenyi()->GetShenyiParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_shenyi_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_shenyi_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_shenyi_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAShenyiUpgradeInfo();
}

void RoleActivity::OnRACirculationChongzhiSecondOperaReq(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI_2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI_2);

	switch (opera_type)
	{
	case Protocol::CIRCULATION_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendCirculationChongzhiSecondInfo();
	}
	break;

	case Protocol::CIRCULATION_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnCirculationChongzhiSecondFetchReward();
	}
	break;
	}
}

void RoleActivity::OnRACirculationChongzhiSecondAddchongzhi(int chongzhi_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI_2);

	m_activity_info.ra_circulation_chongzhi_2_total_chongzhi_gold += chongzhi_gold;
	m_activity_info.ra_circulation_chongzhi_2_cur_chongzhi_gold += chongzhi_gold;

	this->SendCirculationChongzhiSecondInfo();
}

void RoleActivity::SendCirculationChongzhiSecondInfo()
{
	if (nullptr == m_role)
	{
		return;
	}

	static Protocol::SCCirculationChongzhiInfo cci;

	cci.total_chongzhi = m_activity_info.ra_circulation_chongzhi_2_total_chongzhi_gold;
	cci.cur_chongzhi = m_activity_info.ra_circulation_chongzhi_2_cur_chongzhi_gold;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cci, sizeof(cci));
}

void RoleActivity::OnCirculationChongzhiSecondFetchReward()
{
	if (nullptr == m_role)
	{
		return;
	}

	int need_chongzhi = LOGIC_CONFIG->GetRandActivityCfg().GetCirculationChongzhiSecondNeedChongzhi();
	if (need_chongzhi <= 0)
	{
		return;
	}

	int can_fetch_times = m_activity_info.ra_circulation_chongzhi_2_cur_chongzhi_gold / need_chongzhi;
	if (can_fetch_times <= 0)
	{
		return;
	}

	const ItemConfigData *item = LOGIC_CONFIG->GetRandActivityCfg().GetCirculationChongzhiSecondRewardItem(m_role->GetLevel());
	if (nullptr == item || item->num <= 0)
	{
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(item->item_id);
	if (nullptr == item_base)
	{
		return;
	}

	if (item->num * can_fetch_times > item_base->GetPileLimit())
	{
		//修正can_fetch_times
		can_fetch_times = item_base->GetPileLimit() / item->num;
	}

	// 消耗
	m_activity_info.ra_circulation_chongzhi_2_cur_chongzhi_gold -= need_chongzhi * can_fetch_times;

	// 给与
	ItemConfigData put_item(*item);
	put_item.num = item->num * can_fetch_times;

	m_role->GetKnapsack()->PutOrMail(put_item, PUT_REASON_CIRCULATION_CHONGZHI);

	this->SendCirculationChongzhiSecondInfo();
}

void RoleActivity::RACheckCirculationChongzhiSecondReward()
{
	int need_chongzhi = LOGIC_CONFIG->GetRandActivityCfg().GetCirculationChongzhiSecondNeedChongzhi();
	if (need_chongzhi <= 0)
	{
		return;
	}

	int can_fetch_times = m_activity_info.ra_circulation_chongzhi_2_cur_chongzhi_gold / need_chongzhi;
	if (can_fetch_times <= 0)
	{
		return;
	}

	const ItemConfigData *item = LOGIC_CONFIG->GetRandActivityCfg().GetCirculationChongzhiSecondRewardItem(m_role->GetLevel());
	if (nullptr == item || item->num <= 0)
	{
		return;
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(item->item_id);
	if (nullptr == item_base || item_base->GetPileLimit() <= 0)
	{
		return;
	}

	// 消耗
	m_activity_info.ra_circulation_chongzhi_2_cur_chongzhi_gold -= need_chongzhi * can_fetch_times;

	// 给予
	static MailContentParam contentparam; contentparam.Reset();

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_circulation_chongzhi_not_ra_reward_content);
	if (length > 0)
	{
		int pile_limit = item_base->GetPileLimit();
		int real_item_count = item->num * can_fetch_times;
		int mail_count = real_item_count / (MAX_ATTACHMENT_ITEM_NUM * pile_limit) + 1;

		if (mail_count > 0)
		{
			for (int i = 0; i < mail_count; ++i)
			{
				bool is_send_finish = false;
				for (int item_count = 0; item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
				{
					ItemConfigData put_item(*item);
					if (real_item_count > pile_limit)
					{
						put_item.num = pile_limit;
						real_item_count -= pile_limit;

						contentparam.AddItem(put_item);
					}
					else
					{
						put_item.num = real_item_count;

						contentparam.AddItem(put_item);

						is_send_finish = true;
						break;
					}
				}

				MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, contentparam);

				contentparam.item_count = 0;
				memset(contentparam.item_list, 0, sizeof(contentparam.item_list));

				if (is_send_finish)
				{
					break;
				}
			}

			this->SendCirculationChongzhiSecondInfo();
		}
	}
}

void RoleActivity::OnRADailyLove2Chongzhi(const int chongzhi_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAILY_LOVE_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DAILY_LOVE_2);

	if (0 != m_activity_info.ra_daily_love_daily_2_has_charge)
	{
		return;
	}

	const RandActivityDailyLoveConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetDailyLove2RewardPrecent();
	if (nullptr == reward_cfg)
	{
		return;
	}

	m_activity_info.ra_daily_love_daily_2_has_charge = 1;

	static MailContentParam contentparam; contentparam.Reset();

	contentparam.gold = chongzhi_num * reward_cfg->reward_gold_per / 100;

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_daily_love_2_reward_content,
		RAND_ACTIVITY_TYPE_DAILY_LOVE_2, chongzhi_num, contentparam.gold);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRADailyLove2Chongzhi::user[%d, %s],charge_value[%d] charge_reward_gold[%d]",
			m_role->GetUID(), m_role->GetName(), chongzhi_num, contentparam.gold);
	}
}

// ------------------------------
// 疯狂摇钱树
// ------------------------------
void RoleActivity::OnRAShakeMoneyOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHAKE_MONEY))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHAKE_MONEY);

	switch (opera_type)
	{
	case Protocol::RA_SHAKEMONEY_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAShakeMoneyInfo();
	}
	break;

	case Protocol::RA_SHAKEMONEY_OPERA_TYPE_FETCH_GOLD:
	{
		this->OnRAShakeMoneyFetchGold();
	}
	break;
	}
}

void RoleActivity::OnRAShakeMoneyCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHAKE_MONEY))
	{
		return;
	}
	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHAKE_MONEY);

	m_activity_info.ra_shakemoney_history_chongzhi_num += chongzhi;
	this->SendRAShakeMoneyInfo();
}

// 疯狂摇钱树领取元宝
void RoleActivity::OnRAShakeMoneyFetchGold()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHAKE_MONEY))
	{
		return;
	}
	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_SHAKE_MONEY);

	const int timestamp = RandActivityManager::Instance().GetRanadActivityOpenTime(RAND_ACTIVITY_TYPE_SHAKE_MONEY);
	if (timestamp <= 0)
	{
		return;
	}

	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), timestamp) + 1;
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
		gamelog::g_log_rand_activity.printf(LL_INFO, "server_shakemoney_chongzhi_limit");
		return;
	}

	m_activity_info.ra_shakemoney_fetched_num += can_fetch_num;

	m_role->GetKnapsack()->GetMoney()->AddGold(can_fetch_num, "OnRAShakeMoneyAddGold");

	this->SendRAShakeMoneyInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAShakeMoneyAddGold::user[%d, %s], chongzhi_gold[%d]",
		m_role->GetUID(), m_role->GetName(), can_fetch_num);
}

void RoleActivity::SendRAShakeMoneyInfo()
{
	static Protocol::SCRAShakeMoneyInfo info;

	info.total_chongzhi_gold = m_activity_info.ra_shakemoney_history_chongzhi_num;
	info.chongzhi_gold = m_activity_info.ra_shakemoney_fetched_num;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&info, sizeof(info));
}

void RoleActivity::OnRADoubleChongzhiOpera(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI);

	switch (opera_type)
	{
	case Protocol::RA_DOUBLE_CHONGZHI_OPERA_TYPE_INFO:
	{
		this->SendRADoubleChongzhiInfo();
	}
	break;
	}
}

void RoleActivity::OnRADoubleChongzhiChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI);

	const ChongzhiReward *reward_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetExtraRewardByNum(chongzhi);
	if (nullptr == reward_cfg)
	{
		return;
	}

	if (CHONGZHI_EXTRA_REWARD_TYPE_GOLD_BIND != reward_cfg->reward_type)
	{
		return;
	}

	if (0 != (1 << reward_cfg->seq & m_activity_info.ra_reset_double_chongzhi_reward_flag))
	{
		return;
	}

	if (reward_cfg->openserver_extra_gold > 0)
	{
		// 现在这个是获得绑定了
		static MailContentParam contentparam; contentparam.Reset();
		contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = reward_cfg->openserver_extra_gold;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_double_chongzhi_reward_content,
			RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI);

		if (length > 0)
		{
			m_activity_info.ra_reset_double_chongzhi_reward_flag |= (1 << reward_cfg->seq);

			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			this->SendRADoubleChongzhiInfo();

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRADoubleChongzhiChongzhi::user[%d, %s], chongzhi_gold %d, reward_bind_gold %d",
				m_role->GetUID(), m_role->GetName(), chongzhi, reward_cfg->extra_gold);
		}
	}
}

void RoleActivity::SendRADoubleChongzhiInfo()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI);

	static Protocol::SCRAResetDoubleChongzhi pro;
	pro.chongzhi_reward_flag = m_activity_info.ra_reset_double_chongzhi_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
}

void RoleActivity::OnRARmbBugChestShopReq()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RMB_BUT_CHEST_SHOP))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_RMB_BUT_CHEST_SHOP);

	this->SendRARmbBugChestShopInfo();
}

bool RoleActivity::OnRARmbBugChestShopChongzhi(const int chongzhi_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RMB_BUT_CHEST_SHOP))
	{
		return false;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_RMB_BUT_CHEST_SHOP);

	auto *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRmbBuyChestShopCfg(chongzhi_num);
	if (nullptr == cfg)
	{
		return false;
	}

	if (cfg->index < 0 || cfg->index >= RA_RMB_BUY_CHEST_SHOP_MAX_BUY_COUNT)
	{
		return false;
	}

	auto &count = m_activity_info.ra_rmb_buy_chest_shop_buy_count_list[cfg->index];
	if (count >= cfg->count_limit)
	{
		return false;
	}

	m_role->GetKnapsack()->PutOrMail(cfg->reward_item, PUT_REASON_RA_RMB_BUY_CHEST_SHOP);
	++count;

	this->SendRARmbBugChestShopInfo();
	return true;
}

void RoleActivity::SendRARmbBugChestShopInfo()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RMB_BUT_CHEST_SHOP))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_RMB_BUT_CHEST_SHOP);

	static Protocol::SCRARmbBugChestShopInfo rbci;
	memcpy(rbci.buy_count_list, m_activity_info.ra_rmb_buy_chest_shop_buy_count_list, sizeof(rbci.buy_count_list));

	SEND_TO_ROLE(m_role, rbci);
}

// ------------------------------
// 腰饰进阶
// ------------------------------
void RoleActivity::OnRAYaoShiUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_YAOSHI_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_YAOSHI_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_YAOSHI_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAYaoShiUpgradeInfo();
	}
	break;

	case Protocol::RA_YAOSHI_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAYaoShiUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAYaoShiUpgradeInfo()
{
	Protocol::SCRAYaoShiUpgradeInfo mugi;

	mugi.yaoshi_grade = m_role->GetYaoShiManager()->GetYaoShiParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_yaoshi_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_yaoshi_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRAYaoShiUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_yaoshi_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_yaoshi_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_yaoshi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityYaoShiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetYaoShiUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetYaoShiManager()->GetYaoShiParam()->grade < cfg_item->need_yaoshi_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_YAOSHI_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_yaoshi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_yaoshi_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_YAOSHI_UPGRADE_REWARD);
		}
	}

	this->SendRAYaoShiUpgradeInfo();
}

void RoleActivity::CheckRAYaoShiUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_YAOSHI_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_YAOSHI_UPGRADE);

	YaoShiManager *yaoshi_mng = m_role->GetYaoShiManager();
	if (NULL == yaoshi_mng)
	{
		return;
	}

	YaoShiParam *yaoshi_param = yaoshi_mng->GetYaoShiParam();
	if (NULL == yaoshi_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_yaoshi_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_yaoshi_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityYaoShiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetYaoShiUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (yaoshi_param->grade < cfg_item->need_yaoshi_grade)
		{
			break;
		}

		m_activity_info.ra_yaoshi_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记
	//if (old_can_fetch_reward_flag != m_activity_info.ra_yaoshi_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_yaoshi_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAYaoShiUpgradeInfo();
}


// ------------------------------
// 头饰进阶
// ------------------------------
void RoleActivity::OnRATouShiUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOUSHI_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOUSHI_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_TOUSHI_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATouShiUpgradeInfo();
	}
	break;

	case Protocol::RA_TOUSHI_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRATouShiUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRATouShiUpgradeInfo()
{
	Protocol::SCRATouShiUpgradeInfo mugi;

	mugi.toushi_grade = m_role->GetTouShiManager()->GetTouShiParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_toushi_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_toushi_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_toushi_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRATouShiUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_toushi_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_toushi_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_toushi_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_toushi_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_toushi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityTouShiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTouShiUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetTouShiManager()->GetTouShiParam()->grade < cfg_item->need_toushi_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_toushi_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_TOUSHI_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_toushi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_toushi_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_TOUSHI_UPGRADE_REWARD);
		}
	}

	this->SendRATouShiUpgradeInfo();
}

void RoleActivity::CheckRATouShiUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOUSHI_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOUSHI_UPGRADE);

	TouShiManager *toushi_mng = m_role->GetTouShiManager();
	if (NULL == toushi_mng)
	{
		return;
	}

	TouShiParam *toushi_param = toushi_mng->GetTouShiParam();
	if (NULL == toushi_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_toushi_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_toushi_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityTouShiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetTouShiUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (toushi_param->grade < cfg_item->need_toushi_grade)
		{
			break;
		}

		m_activity_info.ra_toushi_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记
	//if (old_can_fetch_reward_flag != m_activity_info.ra_toushi_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_toushi_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRATouShiUpgradeInfo();
}


// ------------------------------
// 麒麟臂进阶
// ------------------------------
void RoleActivity::OnRAQiLinBiUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_QILINBI_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_QILINBI_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_QILINBI_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAQiLinBiUpgradeInfo();
	}
	break;

	case Protocol::RA_QILINBI_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAQiLinBiUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAQiLinBiUpgradeInfo()
{
	Protocol::SCRAQiLinBiUpgradeInfo mugi;

	mugi.qilinbi_grade = m_role->GetQiLinBiManager()->GetQiLinBiParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_qilinbi_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_qilinbi_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRAQiLinBiUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_qilinbi_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_qilinbi_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_qilinbi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityQiLinBiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetQiLinBiUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetQiLinBiManager()->GetQiLinBiParam()->grade < cfg_item->need_qilinbi_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_QILINBI_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_qilinbi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_qilinbi_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_QILINBI_UPGRADE_REWARD);
		}
	}

	this->SendRAQiLinBiUpgradeInfo();
}

void RoleActivity::CheckRAQiLinBiUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_QILINBI_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_QILINBI_UPGRADE);

	QiLinBiManager *qilinbi_mng = m_role->GetQiLinBiManager();
	if (NULL == qilinbi_mng)
	{
		return;
	}

	QiLinBiParam *qilinbi_param = qilinbi_mng->GetQiLinBiParam();
	if (NULL == qilinbi_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_qilinbi_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_qilinbi_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityQiLinBiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetQiLinBiUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (qilinbi_param->grade < cfg_item->need_qilinbi_grade)
		{
			break;
		}

		m_activity_info.ra_qilinbi_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记
	//if (old_can_fetch_reward_flag != m_activity_info.ra_qilinbi_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_qilinbi_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAQiLinBiUpgradeInfo();
}

void RoleActivity::OnRAConsumeGoldRewardOpera(int opera_type)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD);

	switch (opera_type)
	{
	case Protocol::RA_CONSUME_GOLD_REWARD_OPERATE_TYPE_INFO:
	{
		this->SendRAConsumeGoldRewardInfo();
	}
	break;

	case Protocol::RA_CONSUME_GOLD_REWARD_OPERATE_TYPE_FETCH:
	{
		this->OnConsumeGoldRewardFetchReward();
	}
	break;

	default:
		break;
	}
}

void RoleActivity::OnRAConsumeGoldRewardConsumeGold(long long consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD);

	m_activity_info.ra_consume_gold_reward_consume_gold += static_cast<int>(consume_gold);

	if (0 == m_activity_info.ra_consume_gold_reward_activity_day)
	{
		const RandActivityConsumeRewardStageCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeRewardCfg(m_activity_info.ra_consume_gold_reward_today_vip_level);
		if (nullptr != cfg)
		{
			// 达到目标了，记录下来这个天数
			if (m_activity_info.ra_consume_gold_reward_consume_gold >= cfg->consume_gold)
			{
				time_t begin_time = ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD);
				time_t begin_zero_time = GetZeroTime(begin_time);

				m_activity_info.ra_consume_gold_reward_activity_day = GetDayIndex(begin_zero_time, EngineAdapter::Instance().Time()) + 1;
			}
		}
	}

	this->SendRAConsumeGoldRewardInfo();
}

void RoleActivity::SendRAConsumeGoldRewardInfo()
{
	if (nullptr == m_role)
	{
		return;
	}

	time_t begin_time = ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD);
	time_t begin_zero_time = GetZeroTime(begin_time);
	int activity_day = GetDayIndex(begin_zero_time, EngineAdapter::Instance().Time());

	static Protocol::SCRAConsumeGoldRewardInfo pro;
	pro.consume_gold = m_activity_info.ra_consume_gold_reward_consume_gold;
	pro.vip_level = m_activity_info.ra_consume_gold_reward_today_vip_level;
	pro.fetch_reward_flag = m_activity_info.ra_consume_gold_reward_fetch_flag;
	pro.activity_day = static_cast<short>(activity_day);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
}

void RoleActivity::OnConsumeGoldRewardFetchReward()
{
	const RandActivityConsumeRewardStageCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeRewardCfg(m_activity_info.ra_consume_gold_reward_today_vip_level);
	if (nullptr == cfg)
	{
		return;
	}

	if (m_activity_info.ra_consume_gold_reward_consume_gold < cfg->consume_gold)
	{
		return;
	}

	if (0 != m_activity_info.ra_consume_gold_reward_fetch_flag)
	{
		return;
	}

	m_activity_info.ra_consume_gold_reward_fetch_flag = 1;
	m_role->GetKnapsack()->PutListOrMail(cfg->reward_item_list, PUT_REASON_RA_CONSUME_GOLD_REWARD);

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "OnConsumeGoldRewardFetchReward user[%d %s], vip_level[%d], consume_gold[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_consume_gold_reward_today_vip_level, m_activity_info.ra_consume_gold_reward_consume_gold);
}

void RoleActivity::RACheckConsumeGoldRewardAutoFetch()
{
	const RandActivityConsumeRewardStageCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeRewardCfg(
		m_activity_info.ra_consume_gold_reward_today_vip_level, m_activity_info.ra_consume_gold_reward_activity_day);
	if (nullptr == cfg)
	{
		return;
	}

	if (m_activity_info.ra_consume_gold_reward_consume_gold < cfg->consume_gold)
	{
		return;
	}

	if (0 != m_activity_info.ra_consume_gold_reward_fetch_flag)
	{
		return;
	}

	m_activity_info.ra_consume_gold_reward_fetch_flag = 1;

	// 给予
	static MailContentParam contentparam; contentparam.Reset();
	for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
	{
		contentparam.AddItem(cfg->reward_item_list[i]);
	}

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward, RAND_ACTIVITY_TYPE_CONSUME_GOLD_REWARD);
	if (length > 0)
	{
		MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, contentparam);
	}

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "OnConsumeGoldRewardFetchReward user[%d %s], vip_level[%d], consume_gold[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_consume_gold_reward_today_vip_level, m_activity_info.ra_consume_gold_reward_consume_gold);
}

void RoleActivity::OnRAChongzhiCrazyRebate(long long gold_num)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_CRAZY_REBATE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_CRAZY_REBATE);

	int charge_num = static_cast<int>(gold_num);

	m_activity_info.ra_chongzhi_crazy_rebate_day_chongzhi_total_count += charge_num;

	int total_chongzhi = m_activity_info.ra_chongzhi_crazy_rebate_day_chongzhi_total_count;
	int cur_rebate_chongzhi = m_activity_info.ra_chongzhi_crazy_rebate_had_rebete_count;
	int rebate_gold = LOGIC_CONFIG->GetRandActivityCfg().GetChongzhiCrazyRebateRewardGold(total_chongzhi, cur_rebate_chongzhi);

	if (rebate_gold > 0)
	{
		static MailContentParam contentparam; contentparam.Reset();
		contentparam.gold = rebate_gold;

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_chongzhi_crazy_rebate, charge_num, contentparam.gold);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAChongzhiCrazyRebate::user[%d, %s], charge_reward_gold[%d]",
				m_role->GetUID(), m_role->GetName(), contentparam.gold);
		}

		m_activity_info.ra_chongzhi_crazy_rebate_had_rebete_count = m_activity_info.ra_chongzhi_crazy_rebate_day_chongzhi_total_count;
	}

	this->SendRaCrazyRebateChongzhiInfo();
}

void RoleActivity::SendRaCrazyRebateChongzhiInfo()
{
	Protocol::SCRaCrazyRebateChongInfo info;

	info.chongzhi_count = m_activity_info.ra_chongzhi_crazy_rebate_day_chongzhi_total_count;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&info, sizeof(info));
}

void RoleActivity::SendRABuyOneGetOneFreeInfo()
{
	Protocol::SCBuyOneGetOneFreeInfo msg;

	msg.buy_flag = m_activity_info.ra_buy_one_get_one_free_buy_flag;
	msg.free_reward_flag = m_activity_info.ra_buy_one_get_one_free_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&msg, sizeof(msg));
}

void RoleActivity::OnRABuyOneGetOneFreeOperaReq(int opera_type, int prama1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BUY_ONE_GET_ONE_FREE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_BUY_ONE_GET_ONE_FREE);

	switch (opera_type)
	{
	case Protocol::RA_BUY_ONE_GET_ONE_FREE_OPERA_TYPE_INFO:
	{
		this->SendRABuyOneGetOneFreeInfo();
	}
	break;

	case Protocol::RA_BUY_ONE_GET_ONE_FREE_OPERA_TYPE_BUY:
	{
		this->RABuyOneGetOneFreeBuy(prama1);
	}
	break;

	case Protocol::RA_BUY_ONE_GET_ONE_FREE_OPERA_TYPE_FETCH_REWARD:
	{
		this->RABuyOneGetOneFreeFetchReward(prama1);
	}
	break;

	default:
		break;
	}
}

void RoleActivity::RABuyOneGetOneFreeBuy(int item_index)
{
	if (item_index < 0 || item_index >= RAND_ACTIVITY_BUY_ONE_GET_ONE_FREE_ITEM_MAX_COUNT)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (0 != (m_activity_info.ra_buy_one_get_one_free_buy_flag & (LL_ONE_BIT << item_index)))
	{
		m_role->NoticeNum(errornum::EN_RA_BUY_ONE_GET_ONE_FREE_HAS_BUY);
		return;
	}

	int opengame_day = LOGIC_CONFIG->GetRandActivityCfg().GetIntervalOpenGameDay(RAND_ACTIVITY_TYPE_BUY_ONE_GET_ONE_FREE);
	const BuyOneGetOneFreeItemCfg* cfg = LOGIC_CONFIG->GetRandActivityCfg().GetBuyOneGetOneFreeCfg(opengame_day, item_index);
	if (NULL == cfg)
	{
		return;
	}

	if (!knapsack->GetMoney()->UseGold(cfg->price_gold, __FUNCTION__))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	knapsack->Put(cfg->buy_item, PUT_RA_BUY_ONE_GET_ONE_FREE_REWARD);

	m_activity_info.ra_buy_one_get_one_free_buy_flag |= (LL_ONE_BIT << item_index);
	this->SendRABuyOneGetOneFreeInfo();
}

void RoleActivity::RABuyOneGetOneFreeFetchReward(int item_index)
{
	if (item_index < 0 || item_index >= RAND_ACTIVITY_BUY_ONE_GET_ONE_FREE_ITEM_MAX_COUNT)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (0 == (m_activity_info.ra_buy_one_get_one_free_buy_flag & (LL_ONE_BIT << item_index)))
	{
		m_role->NoticeNum(errornum::EN_RA_BUY_ONE_GET_ONE_FREE_CAN_NOT_FETCH);
		return;
	}

	if (0 != (m_activity_info.ra_buy_one_get_one_free_fetch_reward_flag & (LL_ONE_BIT << item_index)))
	{
		m_role->NoticeNum(errornum::EN_REWARD_HAS_FETCH);
		return;
	}

	int opengame_day = LOGIC_CONFIG->GetRandActivityCfg().GetIntervalOpenGameDay(RAND_ACTIVITY_TYPE_BUY_ONE_GET_ONE_FREE);
	const BuyOneGetOneFreeItemCfg* cfg = LOGIC_CONFIG->GetRandActivityCfg().GetBuyOneGetOneFreeCfg(opengame_day, item_index);
	if (NULL == cfg)
	{
		return;
	}

	knapsack->Put(cfg->free_reward_item, PUT_RA_BUY_ONE_GET_ONE_FREE_REWARD);

	m_activity_info.ra_buy_one_get_one_free_fetch_reward_flag |= (LL_ONE_BIT << item_index);
	this->SendRABuyOneGetOneFreeInfo();
}

void RoleActivity::OnRAConsumeForGiftOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_FOR_GIFT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_FOR_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_CONSUME_FOR_GIFT_OPERA_TYPE_ALL_INFO:
	{
		this->SendRAConsumeForGiftAllInfo();
	}
	break;

	case Protocol::RA_CONSUME_FOR_GIFT_OPERA_TYPE_EXCHANGE_ITEM:
	{
		this->OnRAConsumeForGiftExchangeItem(param1);
	}
	break;
	}
}

void RoleActivity::SendRAConsumeForGiftAllInfo()
{
	static Protocol::SCRAConsumeForGiftAllInfo cfgai;

	cfgai.total_consume_gold = m_activity_info.ra_consume_for_gift_total_consume_gold;
	cfgai.cur_points = m_activity_info.ra_consume_for_gift_cur_points;
	cfgai.item_count = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeForGiftItemCount();
	memcpy(cfgai.item_exchange_times, m_activity_info.ra_consume_for_gift_item_exchange_times, sizeof(cfgai.item_exchange_times));

	int send_len = sizeof(cfgai) - (RA_CONSUME_FOR_GIFT_MAX_ITEM_COUNT - cfgai.item_count) * sizeof(cfgai.item_exchange_times[0]);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cfgai, send_len);
}

void RoleActivity::OnRAConsumeForGiftExchangeItem(int index)
{
	// 检查
	if (index < 0 || index >= RA_CONSUME_FOR_GIFT_MAX_ITEM_COUNT)
	{
		return;
	}

	const RandActivityConsumeForGiftItemConfig *item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeForGiftItemCfg(index);
	if (NULL == item_cfg)
	{
		return;
	}

	int need_points = item_cfg->need_points;
	unsigned char &cur_exchange_times = m_activity_info.ra_consume_for_gift_item_exchange_times[index];
	if (cur_exchange_times >= item_cfg->double_points_need_ex_times)
	{
		need_points *= 2;
	}

	if (m_activity_info.ra_consume_for_gift_cur_points < need_points)
	{
		m_role->NoticeNum(errornum::EN_RA_CONSUME_FOR_GIFT_POINTS_NOT_ENOUGH);
		return;
	}

	// 消耗
	m_activity_info.ra_consume_for_gift_cur_points -= need_points;

	if (cur_exchange_times < UCHAR_MAX)
	{
		++cur_exchange_times;
	}

	// 邮件发放
	if (!m_role->GetKnapsack()->HaveSpace())							// 背包满时邮件发放：这是你在消费有礼兑换的奖励，请注意查收。
	{
		static MailContentParam contentparam; contentparam.Reset();

		const ItemBase *reward_item_base = ITEMPOOL->GetItem(item_cfg->exchange_item.item_id);
		if (NULL != reward_item_base)
		{
			contentparam.item_list[0].item_id = item_cfg->exchange_item.item_id;
			contentparam.item_list[0].num = item_cfg->exchange_item.num;
			contentparam.item_list[0].is_bind = item_cfg->exchange_item.is_bind ? 1 : 0;
			contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_check_reward_common_mail_content, RAND_ACTIVITY_TYPE_CONSUME_FOR_GIFT);
		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}
	else
	{
		// 给予
		m_role->GetKnapsack()->Put(item_cfg->exchange_item, PUT_REASON_RA_CONSUME_FOR_GIFT_EXCHANGE_ITEM);
	}

	// 发送
	this->SendRAConsumeForGiftAllInfo();

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRAConsumeForGiftExchangeItem user[%d %s], index[%d], item[%s], cur_points[%d], cur_exchange_times[%d]",
		m_role->GetUID(), m_role->GetName(), index, ItemConfigDataLog(&item_cfg->exchange_item, NULL), m_activity_info.ra_consume_for_gift_cur_points, cur_exchange_times);
}

void RoleActivity::OnRAConsumeForGiftConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_FOR_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CONSUME_FOR_GIFT);

	int add_points_per_gold = LOGIC_CONFIG->GetRandActivityCfg().GetConsumeForGiftPointsPerGold();
	if (add_points_per_gold <= 0)
	{
		return;
	}

	m_activity_info.ra_consume_for_gift_total_consume_gold += consume_gold;
	m_activity_info.ra_consume_for_gift_cur_points += consume_gold * add_points_per_gold;

	this->SendRAConsumeForGiftAllInfo();
}

void RoleActivity::OnRAItemCollectionSecondOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ITEM_COLLECTION_2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ITEM_COLLECTION_2);

	switch (opera_type)
	{
	case Protocol::RA_ITEM_COLLECTION_SECOND_OPERA_TYPE_QUERY_INFO:
	{
		this->SendCollectSecondExchangeInfo();
	}
	break;

	case Protocol::RA_ITEM_COLLECTION_SECOND_OPERA_TYPE_EXCHANGE:
	{
		this->OnRAItemCollectionSecondExchange(param1);
	}
	break;

	default:
		break;
	}
}

void RoleActivity::OnRAItemCollectionSecondExchange(int seq)
{
	if (m_role->GetSublock()->CheckHasLock())
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityItemCollectionSecondRewardCfg::ConfigItem *reward_config = LOGIC_CONFIG->GetRandActivityCfg().GetItemCollectionSecondRewardCfg(seq);
	if (NULL == reward_config) return;

	if (seq < 0 || seq >= RAND_ACTIVITY_ITEM_COLLECTION_SECOND_REWARD_MAX_COUNT)
	{
		return;
	}

	if (m_activity_info.collection_exchange_2_times[seq] >= reward_config->exchange_times_limit)
	{
		m_role->NoticeNum(errornum::NT_CONVERTSHOP_CONVERT_COUNT_LIMIT);
		return;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	short stuff_count = 0;
	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

	for (int i = 0; i < reward_config->stuff_count && i < RandActivityItemCollectionSecondRewardCfg::MAX_COLLECTION_STUFF_COUNT; i++)
	{
		if (reward_config->stuff_id_list[i].item_id > 0)
		{
			stuff_list[stuff_count].item_id = reward_config->stuff_id_list[i].item_id;
			stuff_list[stuff_count].num = reward_config->stuff_id_list[i].num;
			stuff_list[stuff_count].buyable = false;
			++stuff_count;
		}
	}

	if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
	{
		return;
	}

	if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "RoleActivity::OnRAItemCollectionSecondExchange"))
	{
		return;
	}

	int grid_index = -1;
	if (!m_role->GetKnapsack()->Put(reward_config->reward_item, PUT_REASON_ITEM_COLLECTION_SECOND_REWARD, &grid_index))
	{
		return;
	}

	m_activity_info.collection_exchange_2_times[seq]++;
	this->SendCollectSecondExchangeInfo();

	m_role->NoticeNum(noticenum::NT_CONVERTSHOP_CONVERT_SUCC);

	// 日志
	gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::OnRAItemCollectionSecondExchange user[%d, %s], seq[%d], reward[%s]",
		m_role->GetUID(), m_role->GetName(), seq, ItemConfigDataLog(&reward_config->reward_item, NULL));
}

void RoleActivity::SendCollectSecondExchangeInfo()
{
	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ITEM_COLLECTION_2);

	Protocol::SCCollectSecondExchangeInfo cmd;

	for (int i = 0; i < RAND_ACTIVITY_ITEM_COLLECTION_SECOND_REWARD_MAX_COUNT; i++)
	{
		cmd.collection_exchange_times[i] = m_activity_info.collection_exchange_2_times[i];
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

// ------------------------------
// 面具进阶
// ------------------------------
void RoleActivity::OnRAMaskUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MASK_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MASK_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_MASK_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMaskUpgradeInfo();
	}
	break;

	case Protocol::RA_MASK_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAMaskUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAMaskUpgradeInfo()
{
	Protocol::SCRAMaskUpgradeInfo mugi;

	mugi.mask_grade = m_role->GetMaskManager()->GetMaskParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_mask_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_mask_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_mask_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRAMaskUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mask_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_mask_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_mask_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_mask_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_mask_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityMaskUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMaskUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetMaskManager()->GetMaskParam()->grade < cfg_item->need_mask_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_mask_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_MASK_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_mask_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_mask_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_MASK_UPGRADE_REWARD);
		}
	}

	this->SendRAMaskUpgradeInfo();
}

void RoleActivity::CheckRAMaskUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MASK_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MASK_UPGRADE);

	MaskManager *mask_mng = m_role->GetMaskManager();
	if (NULL == mask_mng)
	{
		return;
	}

	MaskParam *mask_param = mask_mng->GetMaskParam();
	if (NULL == mask_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_mask_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_mask_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityMaskUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetMaskUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (mask_param->grade < cfg_item->need_mask_grade)
		{
			break;
		}

		m_activity_info.ra_mask_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记
	//if (old_can_fetch_reward_flag != m_activity_info.ra_mask_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_mask_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAMaskUpgradeInfo();
}

// ------------------------------
// 仙宝进阶
// ------------------------------
void RoleActivity::OnRAXianBaoUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_XIANBAO_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_XIANBAO_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_XIANBAO_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAXianBaoUpgradeInfo();
	}
	break;

	case Protocol::RA_XIANBAO_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAXianBaoUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRAXianBaoUpgradeInfo()
{
	Protocol::SCRAXianBaoUpgradeInfo mugi;

	mugi.xianbao_grade = m_role->GetXianBaoManager()->GetXianBaoParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_xianbao_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_xianbao_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_xianbao_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRAXianBaoUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_xianbao_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_xianbao_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_xianbao_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_xianbao_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_xianbao_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityXianBaoUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetXianBaoUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetXianBaoManager()->GetXianBaoParam()->grade < cfg_item->need_xianbao_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_xianbao_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_XIANBAO_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_xianbao_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_xianbao_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_XIANBAO_UPGRADE_REWARD);
		}
	}

	this->SendRAXianBaoUpgradeInfo();
}

void RoleActivity::CheckRAXianBaoUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_XIANBAO_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_XIANBAO_UPGRADE);

	XianBaoManager *xianbao_mng = m_role->GetXianBaoManager();
	if (NULL == xianbao_mng)
	{
		return;
	}

	XianBaoParam *xianbao_param = xianbao_mng->GetXianBaoParam();
	if (NULL == xianbao_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_xianbao_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_xianbao_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityXianBaoUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetXianBaoUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (xianbao_param->grade < cfg_item->need_xianbao_grade)
		{
			break;
		}

		m_activity_info.ra_xianbao_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记
	//if (old_can_fetch_reward_flag != m_activity_info.ra_xianbao_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_xianbao_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRAXianBaoUpgradeInfo();
}

// ------------------------------
// 灵珠进阶
// ------------------------------
void RoleActivity::OnRALingZhuUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGZHU_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGZHU_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_LINGZHU_UPGRADE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRALingZhuUpgradeInfo();
	}
	break;

	case Protocol::RA_LINGZHU_UPGRADE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRALingZhuUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRALingZhuUpgradeInfo()
{
	Protocol::SCRALingZhuUpgradeInfo mugi;

	mugi.lingzhu_grade = m_role->GetLingZhuManager()->GetLingZhuParam()->grade;
	mugi.can_fetch_reward_flag = m_activity_info.ra_lingzhu_upgrade_can_reward_flag;
	mugi.fetch_reward_flag = m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag;
	mugi.rare_fetch_reward_flag = m_activity_info.ra_lingzhu_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mugi, sizeof(mugi));
}

void RoleActivity::OnRALingZhuUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_lingzhu_upgrade_can_reward_flag) * CHAR_BIT);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT <= (int)sizeof(m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag) * CHAR_BIT);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_lingzhu_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_lingzhu_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityLingZhuUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingZhuUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetLingZhuManager()->GetLingZhuParam()->grade < cfg_item->need_lingzhu_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag |= (1 << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_LINGZHU_UPGRADE_REWARD);

	if (0 == (m_activity_info.ra_lingzhu_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_lingzhu_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *rare_reward_item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != rare_reward_item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_LINGZHU_UPGRADE_REWARD);
		}
	}

	this->SendRALingZhuUpgradeInfo();
}

void RoleActivity::CheckRALingZhuUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGZHU_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGZHU_UPGRADE);

	LingZhuManager *lingzhu_mng = m_role->GetLingZhuManager();
	if (NULL == lingzhu_mng)
	{
		return;
	}

	LingZhuParam *lingzhu_param = lingzhu_mng->GetLingZhuParam();
	if (NULL == lingzhu_param)
	{
		return;
	}

	//const short old_can_fetch_reward_flag = m_activity_info.ra_lingzhu_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT; ++i)
	{
		if (0 != (m_activity_info.ra_lingzhu_upgrade_can_reward_flag & (1 << i)))
		{
			continue;
		}

		const RandActivityLingZhuUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingZhuUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (lingzhu_param->grade < cfg_item->need_lingzhu_grade)
		{
			break;
		}

		m_activity_info.ra_lingzhu_upgrade_can_reward_flag |= (1 << cfg_item->seq);
	}

	// 可领取标记改变，重置已领取标记
	//if (old_can_fetch_reward_flag != m_activity_info.ra_lingzhu_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_lingzhu_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRALingZhuUpgradeInfo();
}

void RoleActivity::OnRATimeLimitLuxuryGiftBagOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LIMIT_LUXURY_GIFT_BAG_GIFT))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LIMIT_LUXURY_GIFT_BAG_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_TIMELIMIT_LUXURY_GIFT_BAG_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRATimeLimitLuxuryGiftBagInfo();
	}
	break;

	case Protocol::RA_TIMELIMIT_LUXURY_GIFT_BAG_OPERA_TYPE_BUY:
	{
		this->OnRATimeLimitLuxuryGiftBagBuy(param);
	}
	break;
	}
}

void RoleActivity::OnRATimeLimitLuxuryGiftBagBuy(int seq)
{
	int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_time_limit_luxury_gift_bag_begin_timestamp) + 1;

	const RandActivityLimitTimeLuxuryGiftBagCfg::SubItemCfg *tlg_sub_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeLuxuryGiftBagRewardCfgBySeq(opengame_day, seq);
	if (NULL == tlg_sub_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(tlg_sub_cfg->item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	Money* money = m_role->GetKnapsack()->GetMoney();

	if (!money->GoldMoreThan(tlg_sub_cfg->need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	// 消耗
	if (!money->UseGold(tlg_sub_cfg->need_gold, __FUNCTION__))
	{
		return;
	}

	m_activity_info.ra_time_limit_luxury_gift_bag_is_already_buy = 1;
	m_activity_info.ra_time_limit_luxury_gift_open_flag = 0;
	// 发奖励
	m_role->GetKnapsack()->PutList(MAX_ATTACHMENT_ITEM_NUM, tlg_sub_cfg->reward_item_list, PUT_REASON_TIME_LIMIT_LIUXURY_GIFT_BAG);
	this->SendRATimeLimitLuxuryGiftBagInfo();

	// 传闻
	int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_time_limit_luxury_gifts_content,
		m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), tlg_sub_cfg->need_gold, tlg_sub_cfg->gift_value);
	if (length > 0)
	{
		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
	}

}

void RoleActivity::SendRATimeLimitLuxuryGiftBagInfo()
{
	static Protocol::SCRATimeLimitLuxuryGiftBagInfo tlgi;

	tlgi.is_already_buy = m_activity_info.ra_time_limit_luxury_gift_bag_is_already_buy;
	tlgi.join_vip_level = m_activity_info.ra_time_limit_luxury_gift_bag_join_vip_level;
	tlgi.begin_timestamp = m_activity_info.ra_time_limit_luxury_gift_bag_begin_timestamp;
	tlgi.time_limit_luxury_gift_open_flag = m_activity_info.ra_time_limit_luxury_gift_open_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tlgi, sizeof(tlgi));
}

void RoleActivity::OnRaMiJingXunBao3OperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MIJINGXUNBAO3))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MIJINGXUNBAO3);

	switch (opera_type)
	{
	case Protocol::RA_MIJINGXUNBAO3_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAMiJingXunBao3Info();
	}
	break;

	case Protocol::RA_MIJINGXUNBAO3_OPERA_TYPE_TAO:
	{
		this->OnRAMiJingXunBao3Tao(param);
	}
	break;

	case Protocol::RA_MIJINGXUNBAO3_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAMiJingXunBao3FetchPersonalReward(param);
	}
	break;

	}
}

void RoleActivity::SendRAMiJingXunBao3Info()
{
	Protocol::SCRAMiJingXunBaoInfo3 scramjxbi;
	scramjxbi.ra_mijingxunbao3_next_free_tao_timestamp = m_activity_info.ra_mijingxunbao3_next_free_tao_timestamp;
	scramjxbi.reward_flag = m_activity_info.ra_mijingxunbao3_personal_reward_flag;
	scramjxbi.chou_times = m_activity_info.ra_mijingxunbao3_role_chou_times;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbi, sizeof(scramjxbi));
}

void RoleActivity::OnRAMiJingXunBao3FetchPersonalReward(int seq)
{
	const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityMiJingXunBao3PersonalRewardCfg(seq, m_activity_info.ra_mijingxunbao3_role_chou_times);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_mijingxunbao3_personal_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_mijingxunbao3_personal_reward_flag |= 1 << seq;

	m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_MIJINGXUNBAO_REWARD);

	this->SendRAMiJingXunBao3Info();

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAMiJingXunBao3FetchPersonalReward user[%d, %s] reward_flag[%d] reward_item_id[%d] reward_item_num[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_mijingxunbao3_personal_reward_flag, reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
}

void RoleActivity::OnRAMiJingXunBao3Tao(int type)
{
	if (type < RA_MIJINGXUNBAO3_CHOU_TYPE_1 || type >= RA_MIJINGXUNBAO3_CHOU_TYPE_MAX)
	{
		return;
	}

	int consume_gold = 0;
	bool is_free_tao = false;
	int tao_times = 0;

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	RandActivityConfig &randactivity_cfg = LOGIC_CONFIG->GetRandActivityCfg();

	unsigned int cooldown_interval = randactivity_cfg.GetMiJingXunBao3Interval() * SECOND_PER_MIN;							// 淘宝冷却时间

	consume_gold = randactivity_cfg.GetMiJingXunBao3TaoGold(type);
	if (consume_gold <= 0)
	{
		return;
	}

	bool has_item = false;
	ItemID item_id = 0;

	if (RA_MIJINGXUNBAO3_CHOU_TYPE_1 == type)                    // 获得淘宝花费的元宝
	{
		tao_times = 1;

		if (nowtime >= m_activity_info.ra_mijingxunbao3_next_free_tao_timestamp && m_activity_info.ra_mijingxunbao3_daily_free_times >= 1)
		{
			--m_activity_info.ra_mijingxunbao3_daily_free_times;
			is_free_tao = true;
			consume_gold = 0;
		}
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_10 == type)
	{
		tao_times = 10;
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		tao_times = 30;

		item_id = LOGIC_CONFIG->GetRandActivityCfg().GetMiJingXunBao3TaoItem();
		if (m_role->GetKnapsack()->HasItem(item_id))
		{
			has_item = true;
			consume_gold = 0;
		}
	}
	else
	{
		return;
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int reward_count = tao_times;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, reward_count))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	if (reward_count > Protocol::SC_MiJingXunBaoTao3_MAX_TIMES)
	{
		return;
	}

	static RandActivityMiJingXunBaoConfig reward_item_list[Protocol::SC_MiJingXunBaoTao3_MAX_TIMES];

	bool ret = randactivity_cfg.GetMiJingXunBao3RandomResult(m_activity_info.ra_mijingxunbao3_add_weight_list, randactivity_cfg.GetMiJingXunBao3AutoWeightAddCount(), is_free_tao, reward_item_list, reward_count);
	if (!ret)
	{
		return;
	}

	// 物品
	if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		if (has_item)
		{
			if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, "RoleActivity::OnRAMiJingXunBao3Tao"))
			{
				return;
			}
		}
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRAMiJingXunBao3Tao"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//刷新下次免费淘宝时间
	if (is_free_tao)
	{
		m_activity_info.ra_mijingxunbao3_next_free_tao_timestamp = nowtime + cooldown_interval;
		//m_activity_info.ra_mijingxunbao3_role_chou_times += tao_times;
		//this->SendRAMiJingXunBao3Info();

		// 免费单抽绑定
		reward_item_list[0].reward_item.is_bind = true;

		if (m_activity_info.ra_mijingxunbao3_daily_free_times == 0)
		{
			m_activity_info.ra_mijingxunbao3_next_free_tao_timestamp = 0;
		}
	}

	m_activity_info.ra_mijingxunbao3_role_chou_times += tao_times;

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAMiJingXunBao3Tao user[%d, %s] is_free_tao[%d] consume_gold[%d] type[%d]",
		m_role->GetUID(), m_role->GetName(), (int)is_free_tao, consume_gold, type);

	static Protocol::SCRAMiJingXunBaoTaoResultInfo3 scramjxbtri;
	scramjxbtri.count = reward_count;

	ChestItemInfo item_list[Protocol::SC_MiJingXunBaoTao3_MAX_TIMES];
	int list_num = 0;

	//给予
	for (int i = 0; i < reward_count && i < Protocol::SC_MiJingXunBaoTao3_MAX_TIMES; ++i)
	{
		item_list[i].Reset();

		item_list[i].item_id = reward_item_list[i].reward_item.item_id;
		item_list[i].num = reward_item_list[i].reward_item.num;
		item_list[i].is_bind = reward_item_list[i].reward_item.is_bind;

		++list_num;
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, list_num, item_list, "OnRAMiJingXunBao3Tao");

	for (int index = 0; index < reward_count && index < Protocol::SC_MiJingXunBaoTao3_MAX_TIMES; ++index)
	{
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&reward_item_list[index].reward_item, NULL));

		scramjxbtri.mijingxunbao3_tao_seq[index] = reward_item_list[index].seq;
		if (reward_item_list[index].is_rare)
		{
			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_mijingxunbao3_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_MIJINGXUNBAO3, (int)reward_item_list[index].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_MIJINGXUNBAO3, m_role->GetUID(), m_role->GetName(), reward_item_list[index].reward_item.item_id, reward_item_list[index].reward_item.num);
	}

	//发送淘宝获得的物品信息
	{
		int send_len = sizeof(scramjxbtri) - sizeof(scramjxbtri.mijingxunbao3_tao_seq[0]) * (Protocol::SC_MiJingXunBaoTao3_MAX_TIMES - scramjxbtri.count);
		if (send_len > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbtri, send_len);
		}
	}

	this->SendRAMiJingXunBao3Info();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}



void RoleActivity::OnRaHuanLeZaDanOperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HUANLE_ZADAN))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_HUANLE_ZADAN);

	switch (opera_type)
	{
	case Protocol::RA_HUANLEZADAN_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAHuanLeZaDanInfo();
	}
	break;

	case Protocol::RA_HUANLEZADAN_OPERA_TYPE_TAO:
	{
		this->OnRAHuanLeZaDanTao(param);
	}
	break;

	case Protocol::RA_HUANLEZADAN_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAHuanLeZaDanFetchPersonalReward(param);
	}
	break;

	}
}

void RoleActivity::OnRAHuanLeZaDanTao(int type)
{
	if (type < RA_MIJINGXUNBAO3_CHOU_TYPE_1 || type >= RA_MIJINGXUNBAO3_CHOU_TYPE_MAX)
	{
		return;
	}

	int consume_gold = 0;
	bool is_free_tao = false;
	int tao_times = 0;

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	RandActivityConfig &randactivity_cfg = LOGIC_CONFIG->GetRandActivityCfg();

	unsigned int cooldown_interval = randactivity_cfg.GetHuanLeZaDanInterval() * SECOND_PER_MIN;							// 淘宝冷却时间

	consume_gold = randactivity_cfg.GetHuanLeZaDanTaoGold(type);
	if (consume_gold <= 0)
	{
		return;
	}

	bool has_item = false;
	ItemID item_id = 0;

	if (RA_MIJINGXUNBAO3_CHOU_TYPE_1 == type)                    //获得淘宝花费的金币
	{
		tao_times = 1;

		if (nowtime >= m_activity_info.ra_huanlezadan_next_free_tao_timestamp && m_activity_info.ra_huanlezadan_daily_free_times >= 1)
		{
			--m_activity_info.ra_huanlezadan_daily_free_times;
			is_free_tao = true;
			consume_gold = 0;
		}
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_10 == type)
	{
		tao_times = 10;
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		tao_times = 30;

		item_id = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeZaDanTaoItem();
		if (m_role->GetKnapsack()->HasItem(item_id))
		{
			has_item = true;
			consume_gold = 0;
		}
	}
	else
	{
		return;
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int reward_count = tao_times;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, reward_count))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	if (reward_count > Protocol::SC_HUANLEZADAN_MAX_TIMES)
	{
		return;
	}

	static RandActivityMiJingXunBaoConfig reward_item_list[Protocol::SC_HUANLEZADAN_MAX_TIMES];

	bool ret = randactivity_cfg.GetHuanLeZaDanRandomResult(m_activity_info.ra_huanlezadan_add_weight_list, randactivity_cfg.GetHuanLeZaDanAutoWeightAddCount(), is_free_tao, reward_item_list, reward_count);
	if (!ret)
	{
		return;
	}

	// 物品
	if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		if (has_item)
		{
			if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, "RoleActivity::OnRAHuanLeZaDanTao"))
			{
				return;
			}
		}
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRAHuanLeZaDanTao"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//刷新下次免费淘宝时间
	if (is_free_tao)
	{
		m_activity_info.ra_huanlezadan_next_free_tao_timestamp = nowtime + cooldown_interval;
		//m_activity_info.ra_huanlezadan_role_chou_times += tao_times;
		//this->SendRAHuanLeZaDanInfo();

		// 免费单抽绑定
		reward_item_list[0].reward_item.is_bind = true;

		if (m_activity_info.ra_huanlezadan_daily_free_times == 0)
		{
			m_activity_info.ra_huanlezadan_next_free_tao_timestamp = 0;
		}
	}

	m_activity_info.ra_huanlezadan_role_chou_times += tao_times;

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAHuanLeZaDanTao user[%d, %s] is_free_tao[%d] consume_gold[%d] type[%d]",
		m_role->GetUID(), m_role->GetName(), (int)is_free_tao, consume_gold, type);

	static Protocol::SCRAHuanLeZaDanTaoResultInfo scramjxbtri;
	scramjxbtri.count = reward_count;

	ChestItemInfo item_list[Protocol::SC_HUANLEZADAN_MAX_TIMES];
	int list_num = 0;

	//给予
	for (int i = 0; i < reward_count && i < Protocol::SC_HUANLEZADAN_MAX_TIMES; ++i)
	{
		item_list[i].Reset();

		item_list[i].item_id = reward_item_list[i].reward_item.item_id;
		item_list[i].num = reward_item_list[i].reward_item.num;
		item_list[i].is_bind = reward_item_list[i].reward_item.is_bind;

		++list_num;
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, list_num, item_list, "OnRAHuanLeZaDanTao");

	for (int index = 0; index < reward_count && index < Protocol::SC_HUANLEZADAN_MAX_TIMES; ++index)
	{
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&reward_item_list[index].reward_item, NULL));

		scramjxbtri.huanlezadan_tao_seq[index] = reward_item_list[index].seq;
		if (reward_item_list[index].is_rare)
		{
			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_huanlezadan_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_HUANLE_ZADAN, (int)reward_item_list[index].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_HUANLE_ZADAN, m_role->GetUID(), m_role->GetName(), reward_item_list[index].reward_item.item_id, reward_item_list[index].reward_item.num);
	}

	//发送淘宝获得的物品信息
	{
		int send_len = sizeof(scramjxbtri) - sizeof(scramjxbtri.huanlezadan_tao_seq[0]) * (Protocol::SC_HUANLEZADAN_MAX_TIMES - scramjxbtri.count);
		if (send_len > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbtri, send_len);
		}
	}

	this->SendRAHuanLeZaDanInfo();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::OnRAHuanLeZaDanFetchPersonalReward(int seq)
{
	const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityHuanLeZaDanPersonalRewardCfg(seq, m_activity_info.ra_huanlezadan_role_chou_times);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_huanlezadan_personal_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_huanlezadan_personal_reward_flag |= 1 << seq;

	m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_MIJINGXUNBAO_REWARD);

	this->SendRAHuanLeZaDanInfo();

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAHuanLeZaDanFetchPersonalReward user[%d, %s] reward_flag[%d] reward_item_id[%d] reward_item_num[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_huanlezadan_personal_reward_flag, reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
}

void RoleActivity::SendRAHuanLeZaDanInfo()
{
	Protocol::SCRAHuanLeZaDanInfo scramjxbi;
	scramjxbi.ra_huanlezadan_next_free_tao_timestamp = m_activity_info.ra_huanlezadan_next_free_tao_timestamp;
	scramjxbi.reward_flag = m_activity_info.ra_huanlezadan_personal_reward_flag;
	scramjxbi.chou_times = m_activity_info.ra_huanlezadan_role_chou_times;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbi, sizeof(scramjxbi));
}

void RoleActivity::OnRaHuanLeYaoJiangOperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG);

	switch (opera_type)
	{
	case Protocol::RA_HUANLEYAOJIANG_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAHuanLeYaoJiangInfo();
	}
	break;

	case Protocol::RA_HUANLEYAOJIANG_OPERA_TYPE_TAO:
	{
		this->OnRAHuanLeYaoJiangTao(param);
	}
	break;

	case Protocol::RA_HUANLEYAOJIANG_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAHuanLeYaoJiangFetchPersonalReward(param);
	}
	break;

	}
}

void RoleActivity::OnRAHuanLeYaoJiangTao(int type)
{
	if (type < RA_MIJINGXUNBAO3_CHOU_TYPE_1 || type >= RA_MIJINGXUNBAO3_CHOU_TYPE_MAX)
	{
		return;
	}

	int consume_gold = 0;
	bool is_free_tao = false;
	int tao_times = 0;

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	RandActivityConfig &randactivity_cfg = LOGIC_CONFIG->GetRandActivityCfg();

	unsigned int cooldown_interval = randactivity_cfg.GetHuanLeYaoJiangInterval() * SECOND_PER_MIN;							// 免费淘宝冷却时间

	consume_gold = randactivity_cfg.GetHuanLeYaoJiangTaoGold(type);
	if (consume_gold <= 0)
	{
		return;
	}

	bool has_item = false;
	ItemID item_id = 0;

	if (RA_MIJINGXUNBAO3_CHOU_TYPE_1 == type)                    //获得淘宝花费的金币
	{
		tao_times = 1;

		if (nowtime >= m_activity_info.ra_huanleyaojiang_next_free_tao_timestamp && m_activity_info.ra_huanleyaojiang_daily_free_times >= 1)
		{
			--m_activity_info.ra_huanleyaojiang_daily_free_times;
			is_free_tao = true;
			consume_gold = 0;
		}
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_10 == type)
	{
		tao_times = 10;
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		tao_times = 30;

		item_id = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeYaoJiangTaoItem();
		if (m_role->GetKnapsack()->HasItem(item_id))
		{
			has_item = true;
			consume_gold = 0;
		}
	}
	else
	{
		return;
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int reward_count = tao_times;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, reward_count))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	if (reward_count > Protocol::SC_HUANLE_YAOJIANG_MAX_TIMES)
	{
		return;
	}

	static RandActivityMiJingXunBaoConfig reward_item_list[Protocol::SC_HUANLE_YAOJIANG_MAX_TIMES];

	bool ret = randactivity_cfg.GetHuanLeYaoJiangRandomResult(m_activity_info.ra_huanleyaojiang_add_weight_list, randactivity_cfg.GetHuanLeYaoJiangAutoWeightAddCount(), is_free_tao, reward_item_list, reward_count);
	if (!ret)
	{
		return;
	}

	// 物品
	if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		if (has_item)
		{
			if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, "RoleActivity::OnRAhuanleyaojiangTao"))
			{
				return;
			}
		}
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRAhuanleyaojiangTao"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//刷新下次免费淘宝时间
	if (is_free_tao)
	{
		m_activity_info.ra_huanleyaojiang_next_free_tao_timestamp = nowtime + cooldown_interval;
		//m_activity_info.ra_huanleyaojiang_role_chou_times += tao_times;
		//this->SendRAHuanLeYaoJiangInfo();

		// 免费单抽绑定
		reward_item_list[0].reward_item.is_bind = true;

		if (m_activity_info.ra_huanleyaojiang_daily_free_times == 0)
		{
			m_activity_info.ra_huanleyaojiang_next_free_tao_timestamp = 0;
		}
	}

	m_activity_info.ra_huanleyaojiang_role_chou_times += tao_times;

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAHuanLeYaoJiangTao user[%d, %s] is_free_tao[%d] consume_gold[%d] type[%d]",
		m_role->GetUID(), m_role->GetName(), (int)is_free_tao, consume_gold, type);

	static Protocol::SCRAHuanLeYaoJiangTaoResultInfo scramjxbtri;
	scramjxbtri.count = reward_count;

	ChestItemInfo item_list[Protocol::SC_HUANLE_YAOJIANG_MAX_TIMES];
	int list_num = 0;

	//给予
	for (int i = 0; i < reward_count && i < Protocol::SC_HUANLE_YAOJIANG_MAX_TIMES; ++i)
	{
		item_list[i].Reset();

		item_list[i].item_id = reward_item_list[i].reward_item.item_id;
		item_list[i].num = reward_item_list[i].reward_item.num;
		item_list[i].is_bind = reward_item_list[i].reward_item.is_bind;

		++list_num;
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, list_num, item_list, "OnRAhuanleyaojiangTao");

	for (int index = 0; index < reward_count && index < Protocol::SC_HUANLE_YAOJIANG_MAX_TIMES; ++index)
	{
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&reward_item_list[index].reward_item, NULL));

		scramjxbtri.huanleyaojiang_tao_seq[index] = reward_item_list[index].seq;
		if (reward_item_list[index].is_rare)
		{
			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_huanleyaojiang_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG, (int)reward_item_list[index].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG, m_role->GetUID(), m_role->GetName(), reward_item_list[index].reward_item.item_id, reward_item_list[index].reward_item.num);
	}

	//发送淘宝获得的物品信息
	{
		int send_len = sizeof(scramjxbtri) - sizeof(scramjxbtri.huanleyaojiang_tao_seq[0]) * (Protocol::SC_HUANLE_YAOJIANG_MAX_TIMES - scramjxbtri.count);
		if (send_len > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbtri, send_len);
		}
	}

	this->SendRAHuanLeYaoJiangInfo();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::OnRAHuanLeYaoJiangFetchPersonalReward(int seq)
{
	const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityHuanLeYaoJiangPersonalRewardCfg(seq, m_activity_info.ra_huanleyaojiang_role_chou_times);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_huanleyaojiang_personal_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_huanleyaojiang_personal_reward_flag |= 1 << seq;

	m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_MIJINGXUNBAO_REWARD);

	this->SendRAHuanLeYaoJiangInfo();

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAHuanLeYaoJiangFetchPersonalReward user[%d, %s] reward_flag[%d] reward_item_id[%d] reward_item_num[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_huanleyaojiang_personal_reward_flag, reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
}

void RoleActivity::SendRAHuanLeYaoJiangInfo()
{
	Protocol::SCRAHuanLeYaoJiangInfo scramjxbi;
	scramjxbi.ra_huanleyaojiang_next_free_tao_timestamp = m_activity_info.ra_huanleyaojiang_next_free_tao_timestamp;
	scramjxbi.chou_times = m_activity_info.ra_huanleyaojiang_role_chou_times;
	scramjxbi.reward_flag = m_activity_info.ra_huanleyaojiang_personal_reward_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbi, sizeof(scramjxbi));
}

void RoleActivity::OnRAExpenseNiceGiftOperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT);

	switch (opera_type)
	{
	case Protocol::RA_EXPENSE_NICE_GIFT_OPERA_TYPE_QUERY_INFO:
		{
			this->SendRAExpenseNiceGiftInfo();
		}
		break;
	case Protocol::RA_EXPENSE_NICE_GIFT_OPERA_TYPE_YAO:
		{
			this->OnRAExpenseNiceGiftYaoJiang();
		}
		break;
	case Protocol::RA_EXPENSE_NICE_GIFT_OPERA_TYPE_FETCH_TOTAL_REWARD:
		{
			this->OnRAExpenseNiceGiftFetchGrandTotalReward(param);
		}
		break;
	case Protocol::RA_EXPENSE_NICE_GIFT_OPERA_TYPE_FETCH_REWARD:
		{
			this->OnRAExpenseNiceGiftFetchReward();
		}
		break;
	}

}

void RoleActivity::SendRAExpenseNiceGiftInfo()
{
	Protocol::SCRAExpenseNiceGiftInfo scraengi;

	scraengi.grand_total_consume_gold_num = m_activity_info.ra_expense_nice_gift_consume_gold_num;
	scraengi.yao_jiang_num = m_activity_info.ra_expense_nice_gift_yaojiang_num;
	scraengi.reward_has_fetch_flag = m_activity_info.ra_expense_nice_gift_grand_total_has_fetch_flag;
	scraengi.reward_can_fetch_flag = m_activity_info.ra_expense_nice_gift_grand_total_can_fetch_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scraengi, sizeof(scraengi));
}

void RoleActivity::OnRAExpenseNiceGiftYaoJiang()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT))
	{
		return;
	}

	ItemConfigData expense_nice_gift_reward;				

	if (m_activity_info.ra_expense_nice_gift_yaojiang_num > 0 && m_activity_info.ra_expense_nice_gift_consume_gold_num > 0)
	{

		int num_type = 0;
		int ret = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftReward(expense_nice_gift_reward, m_activity_info.ra_expense_nice_gift_reward_seq, num_type);
		if (!ret)
		{
			return;
		}

		ret = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftRewardNum(expense_nice_gift_reward.num, num_type);
		if (!ret)
		{
			return;
		}

		--m_activity_info.ra_expense_nice_gift_yaojiang_num;

		Protocol::SCRAExpenseNiceGiftResultInfo scraengri;
		scraengri.reward_item_id = expense_nice_gift_reward.item_id;
		scraengri.reward_item_num = expense_nice_gift_reward.num;

		m_activity_info.ra_expense_nice_gift_reward_num = expense_nice_gift_reward.num;

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scraengri, sizeof(scraengri));
	}
	else if (m_activity_info.ra_expense_nice_gift_can_choujiang_times >= LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftMaxChoujiangTimes())
	{
		m_role->NoticeNum(errornum::EN_EXPENSE_NICE_GIFT_DAILY_LIMIT);
	}
	else
	{
		m_role->NoticeNum(errornum::EN_EXPENSE_NICE_GIFT_NOT_TIMES);
	}

	this->SendRAExpenseNiceGiftInfo();
}

void RoleActivity::OnRAExpenseNiceGiftFetchReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT))
	{
		return;
	}

	ItemConfigData expense_nice_gift_reward;				

	int ret = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftRewardIdBySeq(expense_nice_gift_reward, m_activity_info.ra_expense_nice_gift_reward_seq);
	if (!ret)
	{
		return;
	}

	expense_nice_gift_reward.num = m_activity_info.ra_expense_nice_gift_reward_num;

	const ItemBase *itembase = ItemPool::Instance()->GetItem(expense_nice_gift_reward.item_id);
	if (nullptr == itembase)
	{
		return;
	}

	int pile_limit = itembase->GetPileLimit();

	int need_grid = expense_nice_gift_reward.num / pile_limit;

	if ((expense_nice_gift_reward.num % pile_limit) != 0)
	{
		++need_grid;
	}

	if (m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_grid))
	{
		m_role->GetKnapsack()->Put(expense_nice_gift_reward, PUT_REASON_EXPENSE_NICE_GIFT_REWARD);
	}
	else
	{
		static MailContentParam contentparam; contentparam.Reset();

		contentparam.item_list[0].item_id = expense_nice_gift_reward.item_id;
		contentparam.item_list[0].num = expense_nice_gift_reward.num;
		contentparam.item_list[0].is_bind = (expense_nice_gift_reward.is_bind) ? 1 : 0;
		contentparam.item_list[0].invalid_time = itembase->CalInvalidTime();

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_expense_nice_gift_mail_content);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}


	 m_activity_info.ra_expense_nice_gift_reward_seq = 0;
	 m_activity_info.ra_expense_nice_gift_reward_num = 0 ;

	//m_role->GetKnapsack()->PutOrMail(reward_item, PUT_REASON_EXPENSE_NICE_GIFT_REWARD);

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAExpenseNiceGiftYaoJiang user[%d, %s] reward_item_id[%d] reward_iten_num[%d] consume_gold_num[%d]",
		m_role->GetUID(), m_role->GetName(), (int)expense_nice_gift_reward.item_id, expense_nice_gift_reward.num, (int)m_activity_info.ra_expense_nice_gift_consume_gold_num);
}

void RoleActivity::OnRAExpenseNiceGiftFetchGrandTotalReward(int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT))
	{
		return;
	}

	if (0 == (m_activity_info.ra_expense_nice_gift_grand_total_can_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_expense_nice_gift_grand_total_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	ItemConfigData *reward_item_list = nullptr;

	int ret = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftGrandTotalReward(&reward_item_list, m_activity_info.ra_expense_nice_gift_consume_gold_num, seq);
	if (!ret || nullptr == reward_item_list)
	{
		return;
	}

	m_activity_info.ra_expense_nice_gift_grand_total_has_fetch_flag |= 1 << seq;

	if (m_role->GetKnapsack()->CheckEmptyGridNoLessThan(MAX_ATTACHMENT_ITEM_NUM))
	{
		m_role->GetKnapsack()->PutList(MAX_ATTACHMENT_ITEM_NUM, reward_item_list, PUT_REASON_EXPENSE_NICE_GIFT_REWARD);
	}
	else
	{
		static MailContentParam contentparam; contentparam.Reset();

		for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
		{
			const ItemBase *itembase = ITEMPOOL->GetItem(reward_item_list[i].item_id);
			if (nullptr == itembase)
			{
				return;
			}

			contentparam.item_list[i].item_id = reward_item_list[i].item_id;
			contentparam.item_list[i].num = reward_item_list[i].num;
			contentparam.item_list[i].is_bind = (reward_item_list[i].is_bind) ? 1 : 0;
			contentparam.item_list[i].invalid_time = itembase->CalInvalidTime();
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_expense_nice_gift_mail_content);

		if (length > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
		
	}

	this->SendRAExpenseNiceGiftInfo();
}

void RoleActivity::OnRAExpenseNiceGiftConsumeGold(int consume_gold)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXPENSE_NICE_GIFT);

	int need_gold = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftConsumeGoldNum();

	m_activity_info.ra_expense_nice_gift_daily_consume_gold_num += consume_gold;
	m_activity_info.ra_expense_nice_gift_consume_gold_num += consume_gold;
	
	int seq = -1;
	bool ret = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftTotalConsumeGold(m_activity_info.ra_expense_nice_gift_daily_consume_gold_num, seq);
	if (ret)
	{
		for (int i = 0; i <= seq; ++i)
		{
			m_activity_info.ra_expense_nice_gift_grand_total_can_fetch_flag |= (1 << i);
		}
	}

	int expense_nice_gift_max_choujiang_times = LOGIC_CONFIG->GetRandActivityCfg().GetExpenseNiceGiftMaxChoujiangTimes();

	if (m_activity_info.ra_expense_nice_gift_can_choujiang_times < expense_nice_gift_max_choujiang_times)
	{
		consume_gold += m_activity_info.ra_expense_nice_gift_residue_consume_gold_num;

		if (consume_gold >= need_gold)
		{
			m_activity_info.ra_expense_nice_gift_yaojiang_num += consume_gold / need_gold;
			m_activity_info.ra_expense_nice_gift_can_choujiang_times += consume_gold / need_gold;

			if (m_activity_info.ra_expense_nice_gift_yaojiang_num > expense_nice_gift_max_choujiang_times || m_activity_info.ra_expense_nice_gift_can_choujiang_times > expense_nice_gift_max_choujiang_times)
			{
				m_activity_info.ra_expense_nice_gift_yaojiang_num = expense_nice_gift_max_choujiang_times;
				m_activity_info.ra_expense_nice_gift_can_choujiang_times = expense_nice_gift_max_choujiang_times;
			}

			m_activity_info.ra_expense_nice_gift_residue_consume_gold_num = consume_gold % need_gold;
		}
		else if (consume_gold > 0 && consume_gold < need_gold)
		{
			m_activity_info.ra_expense_nice_gift_residue_consume_gold_num = consume_gold;
		}
	}

	this->SendRAExpenseNiceGiftInfo();
}

// 版本累计充值
void RoleActivity::OnRAVersionTotalChargeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_VERSIONS_GRAND_TOTAL_CHARGE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_VERSIONS_GRAND_TOTAL_CHARGE);

	switch (opera_type)
	{
	case Protocol::RA_VERSION_TOTAL_CHARGE_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAVersionTotalChargeInfo();
	}
	break;

	case Protocol::RA_VERSION_TOTAL_CHARGE_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRAVersionTotalChargeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::OnRAVersionTotalChargeCheckChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_VERSIONS_GRAND_TOTAL_CHARGE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_VERSIONS_GRAND_TOTAL_CHARGE);

	m_activity_info.ra_version_total_charge_value += (int)chongzhi;

	this->SendRAVersionTotalChargeInfo();
}

void RoleActivity::SendRAVersionTotalChargeInfo()
{
	Protocol::SCRAVersionTotalChargeInfo tcgi;
	tcgi.reward_has_fetch_flag = m_activity_info.ra_version_total_charge_reward_has_fetch_flag;
	tcgi.total_charge_value = m_activity_info.ra_version_total_charge_value;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tcgi, sizeof(tcgi));
}

void RoleActivity::OnRAVersionTotalChargeFetchReward(int seq)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_VERSIONS_GRAND_TOTAL_CHARGE))
	{
		return;
	}

	if (seq < 0 || seq >= static_cast<int>(sizeof(m_activity_info.ra_version_total_charge_reward_has_fetch_flag) * 8))
	{
		return;
	}

	if (0 != (m_activity_info.ra_version_total_charge_reward_has_fetch_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_ALREADY_FETCH_REWARD);
		return;
	}

	const RandActivityTotalChargeRewardConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetVersionTotalChargeRewardWithSeq(seq);
	if (nullptr == cfg_item)
	{
		return;
	}

	if (m_activity_info.ra_version_total_charge_value < cfg_item->need_chongzhi)
	{
		m_role->NoticeNum(errornum::EN_OPEN_GAME_ACTIVITY_TOTAL_CHONGZHI_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(cfg_item->item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_version_total_charge_reward_has_fetch_flag |= (1 << seq);
	this->SendRAVersionTotalChargeInfo();

	m_role->GetKnapsack()->PutList(cfg_item->item_count, cfg_item->item_list, PUT_REASON_VERSION_GRAND_TOTAL_CHARGE);

	if (cfg_item->item_count > 0)
	{
		// 累计充值传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_version_total_charge_reward_chuanwen_content,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), cfg_item->need_chongzhi);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
		}
	}

	{
		// 日志
		std::string get_item_log;
		ItemConfigDataListLog(get_item_log, cfg_item->item_count, cfg_item->item_list);

		gamelog::g_log_roleactivity.printf(LL_INFO, "OnRAVersionTotalChargeFetchReward user[%d, %s], level[%d], reward_seq[%d], reward_flag[%d], item_list[%s]",
			m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), seq, m_activity_info.ra_version_total_charge_reward_has_fetch_flag, get_item_log.c_str());

		//ROLE_LOG_QUICK6(RAND_ACTIVITY_TYPE_NEW_TOTAL_CHARGE, m_role, seq, m_activity_info.ra_new_total_charge_reward_has_fetch_flag, NULL, NULL);
	}
}

// 版本连续充值
void RoleActivity::OnRAVersionContinueGhargeOperaReq(int opera_type, int param1)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE);

	switch (opera_type)
	{
	case Protocol::RA_VERSION_CONTINUE_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRAVersionContinueChargeActivityInfo();
	}
	break;

	case Protocol::RA_VERSION_CONTINUE_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	{
		this->OnRAVersionContinueChargeFetchReward(param1);
	}
	break;
	}
}

void RoleActivity::OnRAVersionContinueChargeAddChongzhi(int chongzhi)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE);

	m_activity_info.ra_version_continue_chongzhi_today_chongzhi += (unsigned int)chongzhi;

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE), EngineAdapter::Instance().Time()) + 1;
	if (m_activity_info.ra_version_continue_chongzhi_days >= day_index || 1 == m_activity_info.ra_version_is_lei_chongzhi)
	{
		this->SendRAVersionContinueChargeActivityInfo();
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetVersionContinueChargeRewardInfoWithdayindex(m_activity_info.ra_version_continue_chongzhi_days + 1, true, false);
	if (nullptr == continue_chongzhi_info_cfg)
	{
		return;
	}

	if (m_activity_info.ra_version_continue_chongzhi_today_chongzhi >= continue_chongzhi_info_cfg->need_chongzhi)
	{
		m_activity_info.ra_version_continue_chongzhi_days++;
		m_activity_info.ra_version_is_lei_chongzhi = 1;

		// 激活每日充值达标奖励
		m_activity_info.ra_version_continue_chongzhi_can_fetch_reward_flag |= (1 << m_activity_info.ra_version_continue_chongzhi_days);
	}

	this->SendRAVersionContinueChargeActivityInfo();
}

void RoleActivity::SendRAVersionContinueChargeActivityInfo()
{
	static Protocol::SCRAVersionContinueChongzhiInfo cczi;
	cczi.today_chongzhi = m_activity_info.ra_version_continue_chongzhi_today_chongzhi;
	cczi.can_fetch_reward_flag = m_activity_info.ra_version_continue_chongzhi_can_fetch_reward_flag;
	cczi.has_fetch_reward_falg = m_activity_info.ra_version_continue_chongzhi_has_fetch_reward_flag;
	cczi.continue_chongzhi_days = m_activity_info.ra_version_continue_chongzhi_days;
	cczi.reserve1 = 0;
	cczi.reserve2 = 0;

	unsigned int send_len = sizeof(cczi);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cczi, send_len);
}

void RoleActivity::OnRAVersionContinueChargeFetchReward(int day_index)
{
	if (day_index <= 0 || day_index > static_cast<int>(m_activity_info.ra_version_continue_chongzhi_days))
	{
		return;
	}

	if (0 == (m_activity_info.ra_version_continue_chongzhi_can_fetch_reward_flag & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_NOT_ACTIVE);
		return;
	}

	if (0 != (m_activity_info.ra_version_continue_chongzhi_has_fetch_reward_flag & (1 << day_index)))
	{
		m_role->NoticeNum(errornum::EN_CONTINUE_CHONGZHI_REWARD_HAS_FETCH);
		return;
	}

	const RandActivityContinueChongzhiRewardConfig * continue_chongzhi_info_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetVersionContinueChargeRewardInfoWithdayindex(day_index, false, false);
	if (nullptr == continue_chongzhi_info_cfg)
	{
		return;
	}

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(continue_chongzhi_info_cfg->reward_item.item_id);
	if (nullptr == reward_item_base || reward_item_base->GetPileLimit() <= 0)
	{
		return;
	}

	if (reward_item_base->GetPileLimit() <= 0) return;

	int need_empty_slot_num = 1;
	need_empty_slot_num = continue_chongzhi_info_cfg->reward_item.num / reward_item_base->GetPileLimit();
	if (continue_chongzhi_info_cfg->reward_item.num % reward_item_base->GetPileLimit() > 0)
	{
		++need_empty_slot_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_slot_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->Put(continue_chongzhi_info_cfg->reward_item, PUT_REASON_VERSION_GRAND_TOTAL_CHARGE))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_version_continue_chongzhi_has_fetch_reward_flag |= (1 << day_index);

	this->SendRAVersionContinueChargeActivityInfo();

	gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAVersionContinueChargeFetchReward::user[%d, %s], index[%d], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(), day_index, ItemConfigDataLog(&continue_chongzhi_info_cfg->reward_item, nullptr));

}

// 累计充值5
void RoleActivity::RACheckTotalCharge5RewardCheck()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_FIVE))
	{
		return;
	}

	int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_FIVE), EngineAdapter::Instance().Time());
	int count = LOGIC_CONFIG->GetRandActivityCfg().GetTotalCharge5CfgCount(day_index);

	for (int i = 0; i < count; ++i)
	{
		const RandActivityTotalCharge5Cfg::ConfigItem *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalCharge5Cfg(day_index, i);
		if (NULL == cfg)
		{
			continue;
		}

		if (m_activity_info.ra_total_charge_5_cur_total_charge < cfg->need_chongzhi_num)
		{
			continue;
		}

		if (0 != (m_activity_info.ra_total_charge_5_cur_has_fetch_flag & (1 << cfg->seq)))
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

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_total_charge5_reward_content, cfg->need_chongzhi_num);
		if (length > 0)
		{
			// 消耗
			m_activity_info.ra_total_charge_5_cur_has_fetch_flag |= (1 << cfg->seq);

			// 给予
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_rand_activity.printf(LL_INFO, "RoleActivity::RACheckTotalCharge5RewardCheck user[%d, %s] chongzhi_num[%d], reward_flag[%d], reward_item_1[%s] reward_item_2[%s] reward_item_3[%s]",
				m_role->GetUID(), m_role->GetName(), cfg->need_chongzhi_num, m_activity_info.ra_total_charge_5_cur_has_fetch_flag, ItemConfigDataLog(&cfg->reward_item[0], NULL),
				ItemConfigDataLog(&cfg->reward_item[1], NULL), ItemConfigDataLog(&cfg->reward_item[2], NULL));
		}
	}
}

void RoleActivity::OnRATotalCharge5CheckChongzhi(int chongzhi)
{
	if (chongzhi <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_FIVE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_FIVE);

	m_activity_info.ra_total_charge_5_cur_total_charge += chongzhi;

	this->RACheckTotalCharge5RewardCheck();

	this->OnSendTotalCharge5Info();
}

void RoleActivity::OnSendTotalCharge5Info()
{
	static Protocol::SCRATotalChargeFiveInfo tci;
	tci.cur_total_charge = m_activity_info.ra_total_charge_5_cur_total_charge;
	tci.cur_total_charge_has_fetch_flag = m_activity_info.ra_total_charge_5_cur_has_fetch_flag;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tci, sizeof(tci));
}

// 欢乐摇奖
void RoleActivity::OnRaHuanLeYaoJiang2OperReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG2))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG2);

	switch (opera_type)
	{
	case Protocol::RA_HUANLEYAOJIANG_OPERA_2_TYPE_QUERY_INFO:
	{
		this->SendRAHuanLeYaoJiang2Info();
	}
	break;

	case Protocol::RA_HUANLEYAOJIANG_OPERA_2_TYPE_TAO:
	{
		this->OnRAHuanLeYaoJiang2Tao(param);
	}
	break;

	case Protocol::RA_HUANLEYAOJIANG_OPERA_2_TYPE_FETCH_REWARD:
	{
		this->OnRAHuanLeYaoJiang2FetchPersonalReward(param);
	}
	break;

	}
}

void RoleActivity::OnRAHuanLeYaoJiang2Tao(int type)
{
	if (type < RA_MIJINGXUNBAO3_CHOU_TYPE_1 || type >= RA_MIJINGXUNBAO3_CHOU_TYPE_MAX)
	{
		return;
	}

	int consume_gold = 0;
	bool is_free_tao = false;
	int tao_times = 0;

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	RandActivityConfig &randactivity_cfg = LOGIC_CONFIG->GetRandActivityCfg();

	unsigned int cooldown_interval = randactivity_cfg.GetHuanLeYaoJiang2Interval() * SECOND_PER_MIN;							// 免费淘宝冷却时间

	consume_gold = randactivity_cfg.GetHuanLeYaoJiang2TaoGold(type);
	if (consume_gold <= 0)
	{
		return;
	}

	bool has_item = false;
	ItemID item_id = 0;

	if (RA_MIJINGXUNBAO3_CHOU_TYPE_1 == type)                    //获得淘宝花费的金币
	{
		tao_times = 1;

		if (nowtime >= m_activity_info.ra_huanleyaojiang_2_next_free_tao_timestamp && m_activity_info.ra_huanleyaojiang_2_daily_free_times >= 1)
		{
			--m_activity_info.ra_huanleyaojiang_2_daily_free_times;
			is_free_tao = true;
			consume_gold = 0;
		}
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_10 == type)
	{
		tao_times = 10;
	}
	else if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		tao_times = 30;

		item_id = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeYaoJiang2TaoItem();
		if (m_role->GetKnapsack()->HasItem(item_id))
		{
			has_item = true;
			consume_gold = 0;
		}
	}
	else
	{
		return;
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int reward_count = tao_times;

	if (!m_role->GetRoleChestShop()->CheckHaveSpace(CHEST_SHOP_TYPE_EQUIP, reward_count))
	{
		m_role->NoticeNum(errornum::EN_CHESTSHOP_NOT_ENOUGH_TEMP_SPACE);
		return;
	}

	if (reward_count > Protocol::SC_HUANLE_YAOJIANG_2_MAX_TIMES)
	{
		return;
	}

	static RandActivityMiJingXunBaoConfig reward_item_list[Protocol::SC_HUANLE_YAOJIANG_2_MAX_TIMES];

	bool ret = randactivity_cfg.GetHuanLeYaoJiang2RandomResult(m_activity_info.ra_huanleyaojiang_2_add_weight_list, randactivity_cfg.GetHuanLeYaoJiang2AutoWeightAddCount(), is_free_tao, reward_item_list, reward_count);
	if (!ret)
	{
		return;
	}

	// 物品
	if (RA_MIJINGXUNBAO3_CHOU_TYPE_30 == type)
	{
		if (has_item)
		{
			if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, "RoleActivity::OnRAhuanleyaojiang2Tao"))
			{
				return;
			}
		}
	}

	if (consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RoleActivity::OnRAhuanleyaojiang2Tao"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//刷新下次免费淘宝时间
	if (is_free_tao)
	{
		m_activity_info.ra_huanleyaojiang_2_next_free_tao_timestamp = nowtime + cooldown_interval;
		//m_activity_info.ra_huanleyaojiang_role_chou_times += tao_times;
		//this->SendRAHuanLeYaoJiangInfo();

		// 免费单抽绑定
		reward_item_list[0].reward_item.is_bind = true;

		if (m_activity_info.ra_huanleyaojiang_2_daily_free_times == 0)
		{
			m_activity_info.ra_huanleyaojiang_2_next_free_tao_timestamp = 0;
		}
	}

	m_activity_info.ra_huanleyaojiang_2_role_chou_times += tao_times;

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAHuanLeYaoJiang2Tao user[%d, %s] is_free_tao[%d] consume_gold[%d] type[%d]",
		m_role->GetUID(), m_role->GetName(), (int)is_free_tao, consume_gold, type);

	static Protocol::SCRAHuanLeYaoJiangTwoTaoResultInfo scramjxbtri;
	scramjxbtri.count = reward_count;

	ChestItemInfo item_list[Protocol::SC_HUANLE_YAOJIANG_2_MAX_TIMES];
	int list_num = 0;

	//给予
	for (int i = 0; i < reward_count && i < Protocol::SC_HUANLE_YAOJIANG_2_MAX_TIMES; ++i)
	{
		item_list[i].Reset();

		item_list[i].item_id = reward_item_list[i].reward_item.item_id;
		item_list[i].num = reward_item_list[i].reward_item.num;
		item_list[i].is_bind = reward_item_list[i].reward_item.is_bind;

		++list_num;
	}

	m_role->GetRoleChestShop()->OnBuyItemList(CHEST_SHOP_TYPE_EQUIP, list_num, item_list, "OnRAhuanleyaojiangTao2");

	for (int index = 0; index < reward_count && index < Protocol::SC_HUANLE_YAOJIANG_2_MAX_TIMES; ++index)
	{
		gamelog::g_log_roleactivity.buff_printf("(%s), ", ItemConfigDataLog(&reward_item_list[index].reward_item, NULL));

		scramjxbtri.huanleyaojiang_tao_seq[index] = reward_item_list[index].seq;
		if (reward_item_list[index].is_rare)
		{
			// 刷到珍稀物品传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_huanleyaojiang_2_zhenxi_reward_content,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG2, (int)reward_item_list[index].reward_item.item_id);

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		LuckyLogManager::Instance().AddLog(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG2, m_role->GetUID(), m_role->GetName(), reward_item_list[index].reward_item.item_id, reward_item_list[index].reward_item.num);
	}

	//发送淘宝获得的物品信息
	{ 
		int send_len = sizeof(scramjxbtri) - sizeof(scramjxbtri.huanleyaojiang_tao_seq[0]) * (Protocol::SC_HUANLE_YAOJIANG_2_MAX_TIMES - scramjxbtri.count);
		if (send_len > 0)
		{
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbtri, send_len);
		}
	}

	this->SendRAHuanLeYaoJiang2Info();

	gamelog::g_log_roleactivity.buff_printf("]");
	gamelog::g_log_roleactivity.commit_buff(LL_INFO);
}

void RoleActivity::SendRAHuanLeYaoJiang2Info()
{
	Protocol::SCRAHuanLeYaoJiangTwoInfo scramjxbi;
	scramjxbi.ra_huanleyaojiang_next_free_tao_timestamp = m_activity_info.ra_huanleyaojiang_2_next_free_tao_timestamp;
	scramjxbi.reward_flag = m_activity_info.ra_huanleyaojiang_2_personal_reward_flag;
	scramjxbi.chou_times = m_activity_info.ra_huanleyaojiang_2_role_chou_times;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scramjxbi, sizeof(scramjxbi));
}

void RoleActivity::OnRAHuanLeYaoJiang2FetchPersonalReward(int seq)
{
	const RandActivityMiJingXunBaoRewardConfig *reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityHuanLeYaoJiang2PersonalRewardCfg(seq, m_activity_info.ra_huanleyaojiang_2_role_chou_times);
	if (NULL == reward_cfg)
	{
		return;
	}

	if (0 != (m_activity_info.ra_huanleyaojiang_2_personal_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.ra_huanleyaojiang_2_personal_reward_flag |= 1 << seq;

	m_role->GetKnapsack()->Put(reward_cfg->reward_item, PUT_REASON_HUANLE_YAOJIANG2);

	this->SendRAHuanLeYaoJiang2Info();

	gamelog::g_log_roleactivity.buff_printf("RoleActivity::OnRAHuanLeYaoJiang2FetchPersonalReward user[%d, %s] reward_flag[%d] reward_item_id[%d] reward_item_num[%d]",
		m_role->GetUID(), m_role->GetName(), m_activity_info.ra_huanleyaojiang_2_personal_reward_flag, reward_cfg->reward_item.item_id, reward_cfg->reward_item.num);
}

void RoleActivity::OnRALingChongUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGCHONG_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGCHONG_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRALingChongUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRALingChongUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRALingChongUpgradeInfo()
{
	Protocol::SCRALingChongUpgradeInfo lcui;

	lcui.grade = m_role->GetLingChongManager()->GetParam()->grade;
	lcui.can_fetch_reward_flag = m_activity_info.ra_lingchong_upgrade_can_reward_flag;
	lcui.fetch_reward_flag = m_activity_info.ra_lingchong_upgrade_fetch_reward_flag;
	lcui.rare_fetch_reward_flag = m_activity_info.ra_lingchong_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&lcui, sizeof(lcui));
}

void RoleActivity::OnRALingChongUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_lingchong_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_lingchong_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_activity_info.ra_lingchong_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_lingchong_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_lingchong_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityLingChongUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingChongUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetLingChongManager()->GetParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_lingchong_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_LINGCHONG_UPGRADE);

	if (0 == (m_activity_info.ra_lingchong_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_lingchong_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_LINGCHONG_UPGRADE);
		}
	}

	this->SendRALingChongUpgradeInfo();
}

void RoleActivity::CheckRALingChongUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGCHONG_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGCHONG_UPGRADE);

	//const int old_can_fetch_flag = m_activity_info.ra_lingchong_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_lingchong_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityLingChongUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingChongUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetLingChongManager()->GetParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_lingchong_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_lingchong_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_lingchong_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRALingChongUpgradeInfo();
}

void RoleActivity::OnRALingGongUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGGONG_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGGONG_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRALingGongUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRALingGongUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRALingGongUpgradeInfo()
{
	Protocol::SCRALingGongUpgradeInfo lgui;

	lgui.grade = m_role->GetLingGongManager()->GetLingGongParam()->grade;
	lgui.can_fetch_reward_flag = m_activity_info.ra_linggong_upgrade_can_reward_flag;
	lgui.fetch_reward_flag = m_activity_info.ra_linggong_upgrade_fetch_reward_flag;
	lgui.rare_fetch_reward_flag = m_activity_info.ra_linggong_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&lgui, sizeof(lgui));
}

void RoleActivity::OnRALingGongUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_linggong_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_linggong_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ)
	{
		return;
	}

	if (0 == (m_activity_info.ra_linggong_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_linggong_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_linggong_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityLingGongUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingGongUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetLingGongManager()->GetLingGongParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_linggong_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_LINGGONG_UPGRADE);

	if (0 == (m_activity_info.ra_linggong_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_linggong_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_LINGGONG_UPGRADE);
		}
	}

	this->SendRALingGongUpgradeInfo();
}

void RoleActivity::CheckRALingGongUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGGONG_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGGONG_UPGRADE);

	//const int old_can_fetch_flag = m_activity_info.ra_linggong_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_linggong_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityLingGongUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingGongUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetLingGongManager()->GetLingGongParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_linggong_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_linggong_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_linggong_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRALingGongUpgradeInfo();
}

void RoleActivity::OnRALingQiUpgradeOperaReq(int opera_type, int param)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGQI_UPGRADE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGQI_UPGRADE);

	switch (opera_type)
	{
	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_QUERY_INFO:
	{
		this->SendRALingQiUpgradeInfo();
	}
	break;

	case Protocol::RA_UPGRADE_NEW_OPERA_TYPE_FETCH_REWARD:
	{
		this->OnRALingQiUpgradeFetchReward(param);
	}
	break;
	}
}

void RoleActivity::SendRALingQiUpgradeInfo()
{
	Protocol::SCRALingQiUpgradeInfo lqui;

	lqui.grade = m_role->GetLingQiManager()->GetLingQiParam()->grade;
	lqui.can_fetch_reward_flag = m_activity_info.ra_lingqi_upgrade_can_reward_flag;
	lqui.fetch_reward_flag = m_activity_info.ra_lingqi_upgrade_fetch_reward_flag;
	lqui.rare_fetch_reward_flag = m_activity_info.ra_lingqi_upgrade_rare_fetch_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&lqui, sizeof(lqui));
}

void RoleActivity::OnRALingQiUpgradeFetchReward(int reward_seq)
{
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_lingqi_upgrade_can_reward_flag) * 8);
	UNSTD_STATIC_CHECK(RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ <= (int)sizeof(m_activity_info.ra_lingqi_upgrade_fetch_reward_flag) * 8);

	if (reward_seq < 0 || reward_seq >= RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ)
	{
		return;
	}

	if (0 == (m_activity_info.ra_lingqi_upgrade_can_reward_flag & (1 << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	if (0 != (m_activity_info.ra_lingqi_upgrade_fetch_reward_flag & (LL_ONE_BIT << reward_seq)))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_HAS_FETCH_REWARD);
		return;
	}

	int need_empty_grid_num = 1;
	if (0 == (m_activity_info.ra_lingqi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		++need_empty_grid_num;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_empty_grid_num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const RandActivityLingQiUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingQiUpgradeCfgBySeq(reward_seq);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_role->GetLingQiManager()->GetLingQiParam()->grade < cfg_item->need_grade)
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_CAN_NOT_FETCH_REWARD);
		return;
	}

	m_activity_info.ra_lingqi_upgrade_fetch_reward_flag |= (LL_ONE_BIT << reward_seq);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_RA_LINGQI_UPGRADE);

	if (0 == (m_activity_info.ra_lingqi_upgrade_rare_fetch_reward_flag & (1 << reward_seq)))
	{
		m_activity_info.ra_lingqi_upgrade_rare_fetch_reward_flag |= (1 << reward_seq);

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg_item->rare_reward_item.item_id);
		if (NULL != item_base)
		{
			m_role->GetKnapsack()->Put(cfg_item->rare_reward_item, PUT_REASON_RA_LINGQI_UPGRADE);
		}
	}

	this->SendRALingQiUpgradeInfo();
}

void RoleActivity::CheckRALingQiUpgradeReward()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LINGQI_UPGRADE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_LINGQI_UPGRADE);

	//const int old_can_fetch_flag = m_activity_info.ra_lingqi_upgrade_can_reward_flag;

	for (int i = 0; i < RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ; ++i)
	{
		if (0 != (m_activity_info.ra_lingqi_upgrade_can_reward_flag & (LL_ONE_BIT << i)))
		{
			continue;
		}

		const RandActivityLingGongUpgradeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetRandActivityCfg().GetLingGongUpgradeCfgBySeq(i);
		if (NULL == cfg_item)
		{
			break;
		}

		if (m_role->GetLingQiManager()->GetLingQiParam()->grade < cfg_item->need_grade)
		{
			break;
		}

		m_activity_info.ra_lingqi_upgrade_can_reward_flag |= (LL_ONE_BIT << cfg_item->seq);
	}

	//if (old_can_fetch_flag != m_activity_info.ra_lingqi_upgrade_can_reward_flag)
	//{
	//	m_activity_info.ra_lingqi_upgrade_fetch_reward_flag = 0;
	//}

	this->SendRALingQiUpgradeInfo();
}

void RoleActivity::OnRAOfflineSingleChargeCheckCharge0(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0);

	const RandActivityOfflineSingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetOfflineSingleChargeCfg0(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

	// 拿最高档奖励
	if (RandActivityOfflineSingleChargeCfg::REWARD_TYPE_MAX_GIFT == sc_cfg->reward_type)
	{
		m_activity_info.ra_offline_single_charge_max_value_0 = 
			static_cast<int>(gold_num) > m_activity_info.ra_offline_single_charge_max_value_0 ? static_cast<int>(gold_num) : m_activity_info.ra_offline_single_charge_max_value_0;

		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0);
		return;
	}

	if (sc_cfg->seq < 0 || sc_cfg->seq >= RAND_ACTIVITY_SINGLE_CHARGE_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (m_activity_info.ra_offline_single_charge_reward_times_list_0[sc_cfg->seq] >= sc_cfg->reward_limit)
	{
		//m_role->NoticeNum(errornum::EN_SINGLE_CHARGE_REWARD_LIMIT);
		return;
	}

	++m_activity_info.ra_offline_single_charge_reward_times_list_0[sc_cfg->seq];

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_single_charge_reward_content, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAOfflineSingleChargeCheckCharge0::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRAOfflineSingleChargeCheckCharge1(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1);

	const RandActivityOfflineSingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetOfflineSingleChargeCfg1(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

	// 拿最高档奖励
	if (RandActivityOfflineSingleChargeCfg::REWARD_TYPE_MAX_GIFT == sc_cfg->reward_type)
	{
		m_activity_info.ra_offline_single_charge_max_value_1 =
			static_cast<int>(gold_num) > m_activity_info.ra_offline_single_charge_max_value_1 ? static_cast<int>(gold_num) : m_activity_info.ra_offline_single_charge_max_value_1;

		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1);
		return;
	}

	if (sc_cfg->seq < 0 || sc_cfg->seq >= RAND_ACTIVITY_SINGLE_CHARGE_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (m_activity_info.ra_offline_single_charge_reward_times_list_1[sc_cfg->seq] >= sc_cfg->reward_limit)
	{
		//m_role->NoticeNum(errornum::EN_SINGLE_CHARGE_REWARD_LIMIT);
		return;
	}

	++m_activity_info.ra_offline_single_charge_reward_times_list_1[sc_cfg->seq];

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_single_charge_reward_content, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAOfflineSingleChargeCheckCharge1::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::OnRAOfflineSingleChargeCheckCharge2(long long gold_num)
{
	if (gold_num <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2);

	const RandActivityOfflineSingleChargeCfg::ConfigItem *sc_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetOfflineSingleChargeCfg2(gold_num);
	if (NULL == sc_cfg)
	{
		return;
	}

	// 拿最高档奖励
	if (RandActivityOfflineSingleChargeCfg::REWARD_TYPE_MAX_GIFT == sc_cfg->reward_type)
	{
		m_activity_info.ra_offline_single_charge_max_value_2 =
			static_cast<int>(gold_num) > m_activity_info.ra_offline_single_charge_max_value_2 ? static_cast<int>(gold_num) : m_activity_info.ra_offline_single_charge_max_value_2;

		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2);
		return;
	}

	if (sc_cfg->seq < 0 || sc_cfg->seq >= RAND_ACTIVITY_SINGLE_CHARGE_CONFIG_MAX_COUNT)
	{
		return;
	}

	if (m_activity_info.ra_offline_single_charge_reward_times_list_2[sc_cfg->seq] >= sc_cfg->reward_limit)
	{
		//m_role->NoticeNum(errornum::EN_SINGLE_CHARGE_REWARD_LIMIT);
		return;
	}

	++m_activity_info.ra_offline_single_charge_reward_times_list_2[sc_cfg->seq];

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

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_offline_single_charge_reward_content, gold_num);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2);

		gamelog::g_log_rand_activity.printf(LL_INFO, "OnRAOfflineSingleChargeCheckCharge2::user[%d, %s], reward_item[%s]",
			m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&sc_cfg->reward_item, NULL));
	}
}

void RoleActivity::SendRAOfflineSingleChargeInfo(int activity_type)
{
	static Protocol::SCRAOfflineSingleChargeInfo0 pro;
	pro.activity_type = activity_type;

	switch (activity_type)
	{
	case RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0:
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0);
			pro.charge_max_value = m_activity_info.ra_offline_single_charge_max_value_0;
			memcpy(pro.reward_times, m_activity_info.ra_offline_single_charge_reward_times_list_0, sizeof(pro.reward_times));
		}
		break;

	case RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1:
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1);
			pro.charge_max_value = m_activity_info.ra_offline_single_charge_max_value_1;
			memcpy(pro.reward_times, m_activity_info.ra_offline_single_charge_reward_times_list_1, sizeof(pro.reward_times));
		}
		break;

	case RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2:
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2);
			pro.charge_max_value = m_activity_info.ra_offline_single_charge_max_value_2;
			memcpy(pro.reward_times, m_activity_info.ra_offline_single_charge_reward_times_list_2, sizeof(pro.reward_times));
		}
		break;

	default:
		break;
	}

	SEND_TO_ROLE(m_role, pro);
}

// 线下累计充值0
void RoleActivity::RACheckOfflineTotalChargeRewardCheck0()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0))
	{
		return;
	}

	const RandActivityOfflineTotalChargeCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalOfflineChargeCfg0();
	if (nullptr != cfg)
	{
		for (int i = 0; i < cfg->chongzhi_list_count && i < RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT; ++i)
		{
			const RandActivityOfflineTotalChargeCfg::ConfigItem &cfg_item = cfg->chongzhi_list[i];
			if (cfg_item.reward_type != RandActivityOfflineTotalChargeCfg::REWARD_TYPE_ONCE_GIFT)
			{
				return;
			}

			if (0 != cfg_item.need_chongzhi_num && m_activity_info.ra_offline_total_charge_cur_total_charge_0 >= cfg_item.need_chongzhi_num)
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
					}
				}
			}
		}
	}
}

void RoleActivity::OnRAOfflineTotalChargeCheckChongzhi0(int chongzhi)
{
	if (chongzhi <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0);

	m_activity_info.ra_offline_total_charge_cur_total_charge_0 += chongzhi;

	this->RACheckOfflineTotalChargeRewardCheck0();
	this->OnSendOfflineTotalChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0);
}

void RoleActivity::OnSendOfflineTotalChargeInfo(int activity_type)
{
	static Protocol::SCRAOfflineTotalChargeInfo0 tci;
	switch (activity_type)
	{
	case RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0:
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0);
			tci.activity_type = RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0;
			tci.cur_total_charge = m_activity_info.ra_offline_total_charge_cur_total_charge_0;
			tci.cur_total_charge_has_fetch_flag = m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_0;
		}
		break;

	case RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1:
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1);
			tci.activity_type = RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1;
			tci.cur_total_charge = m_activity_info.ra_offline_total_charge_cur_total_charge_1;
			tci.cur_total_charge_has_fetch_flag = m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_1;
		}
		break;

	case RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2:
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2);
			tci.activity_type = RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2;
			tci.cur_total_charge = m_activity_info.ra_offline_total_charge_cur_total_charge_2;
			tci.cur_total_charge_has_fetch_flag = m_activity_info.ra_offline_total_charge_cur_has_fetch_flag_2;
		}
		break;

	default:
		break;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tci, sizeof(tci));
}

// 线下累计充值1
void RoleActivity::RACheckOfflineTotalChargeRewardCheck1()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1))
	{
		return;
	}

	const RandActivityOfflineTotalChargeCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalOfflineChargeCfg1();
	if (nullptr != cfg)
	{
		for (int i = 0; i < cfg->chongzhi_list_count && i < RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT; ++i)
		{
			const RandActivityOfflineTotalChargeCfg::ConfigItem &cfg_item = cfg->chongzhi_list[i];
			if (cfg_item.reward_type != RandActivityOfflineTotalChargeCfg::REWARD_TYPE_ONCE_GIFT)
			{
				return;
			}

			if (0 != cfg_item.need_chongzhi_num && m_activity_info.ra_offline_total_charge_cur_total_charge_1 >= cfg_item.need_chongzhi_num)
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
					}
				}
			}
		}
	}
}

void RoleActivity::OnRAOfflineTotalChargeCheckChongzhi1(int chongzhi)
{
	if (chongzhi <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1);

	m_activity_info.ra_offline_total_charge_cur_total_charge_1 += chongzhi;

	this->RACheckOfflineTotalChargeRewardCheck1();
	this->OnSendOfflineTotalChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1);
}

// 线下累计充值2
void RoleActivity::RACheckOfflineTotalChargeRewardCheck2()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2))
	{
		return;
	}

	const RandActivityOfflineTotalChargeCfg *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetTotalOfflineChargeCfg2();
	if (nullptr != cfg)
	{
		for (int i = 0; i < cfg->chongzhi_list_count && i < RandActivityOfflineTotalChargeCfg::MAX_CHONGZHI_CFG_COUNT; ++i)
		{
			const RandActivityOfflineTotalChargeCfg::ConfigItem &cfg_item = cfg->chongzhi_list[i];
			if (cfg_item.reward_type != RandActivityOfflineTotalChargeCfg::REWARD_TYPE_ONCE_GIFT)
			{
				return;
			}

			if (0 != cfg_item.need_chongzhi_num && m_activity_info.ra_offline_total_charge_cur_total_charge_2 >= cfg_item.need_chongzhi_num)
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
					}
				}
			}
		}
	}
}

void RoleActivity::OnRAOfflineTotalChargeCheckChongzhi2(int chongzhi)
{
	if (chongzhi <= 0)
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2);

	m_activity_info.ra_offline_total_charge_cur_total_charge_2 += chongzhi;

	this->RACheckOfflineTotalChargeRewardCheck2();
	this->OnSendOfflineTotalChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2);
}
