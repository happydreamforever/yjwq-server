#include "rolefbsuoyaota.h"
#include "servercommon/errornum.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "gameworld/other/fb/fbsuoyaotaconfig.h"
#include "config/logicconfigmanager.hpp"
#include "other/vip/vipconfig.hpp"
#include "monster/drop/dropconfig.hpp"
#include "monster/monsterpool.h"
#include "gameworld/gameworld/protocal/msgfb.h"
#include "item/knapsack.h"
#include "other/vip/vip.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "other/event/eventhandler.hpp"
#include "crossserver/config/sharedconfig.h"
#include "global/worldstatus/worldstatus.hpp"
#include "global/usercache/usercache.hpp"
#include "servercommon/string/gameworldstr.h"
#include "world.h"
#include "item/itempool.h"
#include "item/expense/norexitem.hpp"

RoleSuoyaotaFb::RoleSuoyaotaFb() : m_role(NULL)
{

}

RoleSuoyaotaFb::~RoleSuoyaotaFb()
{

}

void RoleSuoyaotaFb::Init(Role *role, const SuoyaotaFbParam &param)
{
	m_role = role;
	m_param = param;
}

void RoleSuoyaotaFb::GetInitParam(SuoyaotaFbParam *param)
{
	*param = m_param;
}

void RoleSuoyaotaFb::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	m_param.ResetData();
}


void RoleSuoyaotaFb::Update(time_t now_second, unsigned long interval)
{
	if (0 == m_param.next_recover_timestamp)
	{
		m_param.next_recover_timestamp = this->GetNextRecoverTimestamp(now_second);
		m_param.power = SUOYAOTA_FB_INIT_POWER_MAX;
	}

	if (now_second >= m_param.next_recover_timestamp)
	{
		this->AddPower(SUOYAOTA_FB_CFG().GetRecoverPower());
		m_param.next_recover_timestamp = this->GetNextRecoverTimestamp(now_second);
		this->SendPowerInfo();
	}
}

void RoleSuoyaotaFb::OnRoleLogin()
{
	time_t now_second = EngineAdapter::Instance().Time();
	if (0 == m_param.next_recover_timestamp)
	{
		m_param.next_recover_timestamp = this->GetNextRecoverTimestamp(now_second);
		m_param.power = SUOYAOTA_FB_INIT_POWER_MAX;
	}

	while(now_second >= m_param.next_recover_timestamp && m_param.power < SUOYAOTA_FB_INIT_POWER_MAX)
	{
		this->AddPower(SUOYAOTA_FB_CFG().GetRecoverPower());
		m_param.next_recover_timestamp = this->GetNextRecoverTimestamp(m_param.next_recover_timestamp);
	}

	m_param.next_recover_timestamp = this->GetNextRecoverTimestamp(now_second);

	this->SendFbInfo();
	this->SendPowerInfo();
}

void RoleSuoyaotaFb::OnSuoyaotaOperaReq(Protocol::CSSuoyaotaFbOperaReq *tfor)
{
	switch (tfor->opera_type)
	{
		case Protocol::SUOYAOTA_FB_OPERA_REQ_TYPE_ALL_INFO:
		{
			this->SendFbInfo();
			this->SendPowerInfo();
		}
		break;

		case Protocol::SUOYAOTA_FB_OPERA_REQ_TYPE_BUY_POWER:
		{
			this->OnBuyPower(tfor->param_1, tfor->param_2);
		}
		break;

		case Protocol::SUOYAOTA_FB_OPERA_REQ_TYPE_FETCH_STAR_REWARD:
		{
			this->OnFetchStarReward(tfor->param_1, tfor->param_2);
		}
		break;

		case Protocol::SUOYAOTA_FB_OPERA_REQ_TYPE_SAODANG:
		{
			this->OnSaodangFb(tfor->param_1, tfor->param_2, tfor->param_3);
		}
		break;

		case Protocol::SUOYAOTA_FB_OPERA_REQ_TYPE_TITLE_INFO:
		{
			this->OnSendTitleInfo();
		}
		break;
	}
}

bool RoleSuoyaotaFb::CanEnterFb(int fb_type, int chapter, int level)
{
	const SuoyaotaFbInfoConfig::Layer *layer_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetLayerCfg(fb_type, chapter, level);
	if (NULL == layer_cfg)
	{
		return false;
	}

	if (m_role->GetLevel() < layer_cfg->enter_level_limit)
	{
		m_role->NoticeNum(errornum::EN_FB_ROLE_LEVEL_LIMIT);
		return false;
	}

	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX
		|| chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return false;
	}

	//普通副本第一章第一关不检查
	if (chapter != 0 || level != 0)
	{
		const int need_fb_type = layer_cfg->need_pass_fb_type;
		const int need_fb_chapter = layer_cfg->need_pass_chapter;
		const int need_fb_level = layer_cfg->need_pass_level;

		if (need_fb_type >= 0 && need_fb_type < SUOYAOTA_FB_TYPE_NUM_MAX
			&& need_fb_chapter >= 0 && need_fb_chapter < SUOYAOTA_FB_CHAPER_NUM_MAX
			&& need_fb_level >= 0 && need_fb_level < SUOYAOTA_FB_LEVLE_NUM_MAX
			&& m_param.fb_list[need_fb_type].chapter_list[need_fb_chapter].level_list[need_fb_level].pass_star <= 0)
		{
			m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_UNLOCK_LAST_LEVEL_LIMIT);
			return false;
		}

	}

	//SuoyaotaFbParam::FbInfo &fb_info = m_param.fb_list[fb_type];
	//const SuoyaotaFbOtherConfig &other_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetOtherCfg();
	////通关过才扣除次数，检查次数前先检查是否通关
	//if (SUOYAOTA_FB_TYPE_NORMAL == fb_type)
	//{
	//	if (m_param.fb_list[fb_type].chapter_list[chapter].level_list[level].pass_star > 0)
	//	{
	//		if (fb_info.today_join_times >= fb_info.buy_join_times + other_cfg.normal_free_join_times)
	//		{
	//			m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_ENTER_TIMES_LIMIT);
	//			return false;
	//		}
	//	}
	//}
	//else
	//{
	//	if (m_param.fb_list[fb_type].chapter_list[chapter].level_list[level].pass_star > 0)
	//	{
	//		if (fb_info.today_join_times >= fb_info.buy_join_times + other_cfg.hard_free_join_times)
	//		{
	//			m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_ENTER_TIMES_LIMIT);
	//			return false;
	//		}
	//	}
	//}

	if (m_param.power < SUOYAOTA_FB_CFG().GetCostPower())
	{
		m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_POWER_NOT_ENOUGH);
		return false;
	}

	m_param.enter_fb_type = static_cast<char>(fb_type);
	m_param.enter_chapter = static_cast<char>(chapter);
	m_param.enter_level = static_cast<char>(level);

	return true;
}

void RoleSuoyaotaFb::OnEnterFb(int fb_type, int chapter, int level)
{
	if (fb_type < 0 || fb_type > SUOYAOTA_FB_TYPE_NUM_MAX || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return;
	}

	this->ReducePower(SUOYAOTA_FB_CFG().GetCostPower());

	this->SendSingleLayerInfo(fb_type, chapter, level);
}

void RoleSuoyaotaFb::OnFbFinish(int fb_type, int chapter, int level, int star)
{
	const SuoyaotaFbInfoConfig *fb_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetFbinfoCfg(fb_type);
	if (NULL == fb_cfg)
	{
		return;
	}

	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return;
	}

	SuoyaotaFbParam::FbInfo &fb_info = m_param.fb_list[fb_type];
	SuoyaotaFbParam::ChapterInfo &chapter_info = fb_info.chapter_list[chapter];

	if (chapter_info.level_list[level].pass_star < star)
	{
		//首次通关:更新已通关大章节关卡
		if (SUOYAOTA_FB_TYPE_NORMAL == fb_type && chapter_info.level_list[level].pass_star <= 0)
		{
			++fb_info.pass_level;
			if (fb_info.pass_level >= fb_cfg->chapter_cfg_list[chapter].max_level)
			{
				++fb_info.pass_chapter;
				if (fb_info.pass_chapter > fb_cfg->max_chapter)
				{
					fb_info.pass_chapter = fb_cfg->max_chapter;
					fb_info.pass_level = fb_cfg->chapter_cfg_list[chapter].max_level;
				}
				else
				{
					fb_info.pass_level = -1;
				}
			}

			const SuoyaotaFbInfoConfig::Layer *layer_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetLayerCfg(fb_type, chapter, level);
			if (layer_cfg != NULL)
			{
				m_role->GetKnapsack()->PutListOrMail(layer_cfg->reward_item_list, PUT_REASON_SUOYAOTA_FB_FIRST_PASS_REWARD);
			}
		}

		short delta_star = star - chapter_info.level_list[level].pass_star;
		chapter_info.total_star += delta_star;
		chapter_info.level_list[level].pass_star = star;
	}

	//通关：更新下一章节关卡(请求副本里进入下一层用)
	if (SUOYAOTA_FB_TYPE_NORMAL == fb_type && chapter_info.level_list[level].pass_star > 0)
	{
		++m_param.enter_level;
		if (m_param.enter_level > fb_cfg->chapter_cfg_list[chapter].max_level)
		{
			m_param.fb_list[fb_type].chapter_list[chapter].is_pass_chapter = 1;
			++m_param.enter_chapter;
			if (m_param.enter_chapter > fb_cfg->max_chapter)
			{
				m_param.enter_chapter = fb_cfg->max_chapter;
				m_param.enter_level = fb_cfg->chapter_cfg_list[chapter].max_level;
			}
			else
			{
				m_param.enter_level = 0;
			}
		}

		//EventHandler::Instance().OnPassFbSuoyaota(m_role);
	}

	//int open_day_index = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;
	//if (open_day_index <= SUOYAOTA_FB_CFG().GetRewardTitleDay())
	//{
	//	bool is_all_three_star_pass = true;
	//	for (int level_tmp = 0; level_tmp <= fb_cfg->chapter_cfg_list[chapter].max_level && level_tmp < SUOYAOTA_FB_LEVLE_NUM_MAX; ++level_tmp)
	//	{
	//		if (SUOYAOTA_HARD_FB_PASS_STAR != chapter_info.level_list[level_tmp].pass_star)
	//		{
	//			is_all_three_star_pass = false;
	//			break;
	//		}
	//	}

	//	if (is_all_three_star_pass)
	//	{
	//		if (0 == WorldStatus::Instance().GetFirst3StarPassSuoyaotaUid(chapter))
	//		{
	//			WorldStatus::Instance().SetFirst3StarPassSuoyaotaUid(chapter, m_role->GetUID());

	//			// 给称号
	//			unsigned short title_id = SUOYAOTA_FB_CFG().GetChapterTitleID(chapter);
	//			const TitleCfg *title_cfg = LOGIC_CONFIG->GetTitlePool().GetTitleCfg(title_id);
	//			if (nullptr != title_cfg)
	//			{
	//				m_role->GetTitleManager()->AddTitle(title_id, true, true, true, true);

	//				// 发传闻
	//				int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_famous_man_type_suoyaota,
	//					(int)UidToInt(m_role->GetUserId()), m_role->GetName(), (int)m_role->GetCamp(), title_id);
	//				if (len > 0)
	//				{
	//					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
	//				}
	//			}
	//		}
	//	}
	//}

	this->SendSingleLayerInfo(fb_type, chapter, level);
}

void RoleSuoyaotaFb::GetEnterFbParam(int &fb_type, int &chapter, int &level, int &star)
{
	fb_type = m_param.enter_fb_type;
	chapter = m_param.enter_chapter;
	level = m_param.enter_level;
	if (fb_type >= 0 && fb_type < TUTUI_FB_TYPE_NUM_MAX && chapter >= 0 && chapter < TUITU_FB_CHAPER_NUM_MAX
		&& level >= 0 && level < TUITU_FB_LEVLE_NUM_MAX)
	{
		star = m_param.fb_list[fb_type].chapter_list[chapter].level_list[level].pass_star;
	}
}

bool RoleSuoyaotaFb::GetNextLayerParam(int &fb_type, int &chapter, int &level)
{
	if (m_param.enter_fb_type < 0 || m_param.enter_fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX) return false;

	const SuoyaotaFbInfoConfig *fb_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetFbinfoCfg(m_param.enter_fb_type);
	if (NULL == fb_cfg)
	{
		return false;
	}

	const int enter_chapter = m_param.enter_chapter;
	if (enter_chapter == fb_cfg->max_chapter && enter_chapter < SUOYAOTA_FB_CHAPER_NUM_MAX
		&& m_param.enter_level > fb_cfg->chapter_cfg_list[enter_chapter].max_level)
	{
		m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_ALL_COMPLETE);
		return false;
	}

	fb_type = m_param.enter_fb_type;
	chapter = m_param.enter_chapter;
	level = m_param.enter_level;

	return true;
}

bool RoleSuoyaotaFb::IsPassFb(int fb_type, int chapter, int level)
{
	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX
		|| chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return false;
	}

	if (SUOYAOTA_FB_TYPE_NORMAL == fb_type && m_param.fb_list[fb_type].chapter_list[chapter].level_list[level].pass_star > 0)
	{
		return true;
	}

	return false;
}

void RoleSuoyaotaFb::OnBuyPower(int fb_type, int buy_times)
{
	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX)
	{
		return;
	}

	bool is_use_item = false;

	ItemID stuff_item_id = SUOYAOTA_FB_CFG().GetAddPowerItemID();
	int need_num = 1;

	{
		// 使用道具
		{
			// 计算消耗
			static ItemExtern::ItemConsumeList consume_list;
			consume_list.Reset();

			//优先材料
			ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
			stuff_list[0].item_id = stuff_item_id;
			stuff_list[0].num = need_num;
			stuff_list[0].buyable = false;

			// 检查物品
			if (ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, false))
			{
				// 消耗物品
				if (consume_list.count > 0 && m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
				{
					is_use_item = true;
				}
			}
		}
	}

	if (is_use_item)
	{
		const ItemBase *item_base = ITEMPOOL->GetItem(stuff_item_id);
		if (NULL != item_base && ItemBase::I_TYPE_EXPENSE == item_base->GetItemType())
		{
			const NorexItem *norex_item = static_cast<const NorexItem *>(item_base);
			this->AddPowerNotLimit(norex_item->GetParam1());
		}
	}
	else
	{
		// 使用元宝 VIP购买
		int vip_buy_times = 0;
		if (SUOYAOTA_FB_TYPE_NORMAL == fb_type)
		{
			vip_buy_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(m_role->GetVip()->GetVipLevel(), VAT_SUOYAOTA_POWER_BUY_TIMES);
		}

		if (m_param.buy_times >= vip_buy_times)
		{
			m_role->NoticeNum(errornum::EN_FB_NEQ_BUY_TIMES_UP);
			return;
		}

		int total_need_gold = 0;
		if (!SUOYAOTA_FB_CFG().GetPowerBuyCost(m_param.buy_times + 1, &total_need_gold))
		{
			return;
		}

		if (total_need_gold <= 0 || !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(total_need_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		if (!m_role->GetKnapsack()->GetMoney()->UseGold(total_need_gold, __FUNCTION__))
		{
			return;
		}

		m_role->GetRoleActivity()->AddTurntableScore(total_need_gold);

		++m_param.buy_times;

		this->AddPowerNotLimit(SUOYAOTA_FB_CFG().GetAddPower());

	}

}

void RoleSuoyaotaFb::OnFetchStarReward(int chapter, int seq)
{
	static Protocol::SCSuoyaotaFbFetchResultInfo  msg;

	msg.is_success = 1;
	msg.fb_type = SUOYAOTA_FB_TYPE_NORMAL;
	msg.chapter = static_cast<short>(chapter);
	msg.seq = static_cast<short>(seq);

	if (chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX || seq < 0 || seq >= SUOYAOTA_FB_CHAPTER_STAR_REWARD_NUM_MAX)
	{
		msg.is_success = 0;
	}

	SuoyaotaFbParam::FbInfo &fb_info = m_param.fb_list[SUOYAOTA_FB_TYPE_NORMAL];
	if ((fb_info.chapter_list[chapter].star_reward_flag & (1 << seq)) != 0)
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		msg.is_success = 0;
	}

	const SuoyaotaFbStarRewardConfig::ItemCfg *reward_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetStarRewardCfg(SUOYAOTA_FB_TYPE_NORMAL, chapter, seq);
	if (NULL == reward_cfg)
	{
		msg.is_success = 0;
	}
	else
	{
		if (fb_info.chapter_list[chapter].total_star < reward_cfg->need_star)
		{
			m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_CHAPTER_STAR_NUM_NOT_ENOUGH);
			msg.is_success = 0;
		}

		if (msg.is_success > 0)
		{
			fb_info.chapter_list[chapter].star_reward_flag |= 1 << seq;

			m_role->GetKnapsack()->PutListOrMail(reward_cfg->reward_list, PUT_REASON_SUOYAOTA_FB_STAR_REWARD);

			this->SendSingleLayerInfo(SUOYAOTA_FB_TYPE_NORMAL, chapter, m_param.enter_level);
		}
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&msg, sizeof(msg));
}

void RoleSuoyaotaFb::OnSaodangFb(int fb_type, int chapter, int level)
{
	const SuoyaotaFbInfoConfig::Layer *layer_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetLayerCfg(fb_type, chapter, level);
	if (NULL == layer_cfg)
	{
		return;
	}

	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return;
	}

	SuoyaotaFbParam::LayerInfo &layer_info = m_param.fb_list[fb_type].chapter_list[chapter].level_list[level];
	if (layer_info.pass_star < layer_cfg->saodang_star_num)
	{
		m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_CANT_SAODANG);
		return;
	}

	//const SuoyaotaFbOtherConfig &other_cfg = LOGIC_CONFIG->GetSuoyaotaFbConfig().GetOtherCfg();

	SuoyaotaFbParam::FbInfo &fb_info = m_param.fb_list[fb_type];
	//if (SUOYAOTA_FB_TYPE_NORMAL == fb_type)
	//{
	//	if (fb_info.today_join_times >= fb_info.buy_join_times + other_cfg.normal_free_join_times)
	//	{
	//		m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_CANT_SAODANG_ENTER_TIMES_LIMIT);
	//		return;
	//	}
	//}
	//else
	//{
	//	if (fb_info.today_join_times >= fb_info.buy_join_times + other_cfg.hard_free_join_times)
	//	{
	//		m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_CANT_SAODANG_ENTER_TIMES_LIMIT);
	//		return;
	//	}
	//}

	if (m_param.power < SUOYAOTA_FB_CFG().GetCostPower())
	{
		m_role->NoticeNum(errornum::EN_SUOYAOTA_FB_POWER_NOT_ENOUGH);
		return;
	}

	int index_count = 0;
	static ItemConfigData item_list[DropConfig::DROP_ITEM_PROB_MAX];

	for (int i = 0; i < layer_cfg->monster_count && i < SUOYAOTA_FB_GUANQIA_MONSTER_NUM_MAX; ++i)
	{
		const MonsterInitParam *monster_param = MonsterPool::Instance()->GetMonsterParam(layer_cfg->monster_list[i].monster_id);
		if (NULL == monster_param || monster_param->monster_type != MonsterInitParam::MONSTER_TYPE_BOSS)
		{
			continue;
		}

		MonsterPool::Instance()->GetMonsterDrop(layer_cfg->monster_list[i].monster_id, item_list, &index_count, NULL, NULL, NULL);
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(index_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	++fb_info.today_join_times;

	this->ReducePower(SUOYAOTA_FB_CFG().GetCostPower());

	m_role->GetKnapsack()->PutList(index_count, item_list, PUT_REASON_SUOYAOTA_FB_SAODANG);

	this->SendSingleLayerInfo(fb_type, chapter, level);
}

void RoleSuoyaotaFb::SendFbInfo()
{
	static Protocol::SCSuoyaotaFbInfo msg;

	UNSTD_STATIC_CHECK(sizeof(msg.fb_info_list) == sizeof(m_param.fb_list));
	memcpy(msg.fb_info_list, m_param.fb_list, sizeof(msg.fb_info_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&msg, sizeof(msg));
}

void RoleSuoyaotaFb::SendSingleLayerInfo(int fb_type, int chapter, int level)
{
	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return;
	}

	SuoyaotaFbParam::LayerInfo& layer_info = m_param.fb_list[fb_type].chapter_list[chapter].level_list[level];

	static Protocol::SCSuoyaotaFbSingleInfo msg;

	msg.fb_type = static_cast<short>(fb_type);
	msg.chapter = static_cast<char>(chapter);
	msg.level = static_cast<char>(level);
	msg.cur_chapter = m_param.enter_chapter;
	msg.cur_level = m_param.enter_level;
	msg.today_join_times = m_param.fb_list[fb_type].today_join_times;
	msg.buy_join_times = m_param.fb_list[fb_type].buy_join_times;
	msg.chapter_total_star = m_param.fb_list[fb_type].chapter_list[chapter].total_star;
	msg.chapter_star_reward_flag = m_param.fb_list[fb_type].chapter_list[chapter].star_reward_flag;
	UNSTD_STATIC_CHECK(sizeof(msg.layer_info) == sizeof(layer_info));
	memcpy(&msg.layer_info, &layer_info, sizeof(msg.layer_info));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&msg, sizeof(msg));

}

void RoleSuoyaotaFb::ReducePower(int reduce_power)
{
	if (m_param.power >= reduce_power)
	{
		m_param.power -= reduce_power;
	}
	else
	{
		m_param.power = 0;
	}

	this->SendPowerInfo();
}

// 购买不走这里 直接加
void RoleSuoyaotaFb::AddPower(int add_power)
{
	if (m_param.power < SUOYAOTA_FB_INIT_POWER_MAX)
	{
		int power_temp = m_param.power + add_power;
		m_param.power = (power_temp > SUOYAOTA_FB_INIT_POWER_MAX ? SUOYAOTA_FB_INIT_POWER_MAX : power_temp);
	}

	this->SendPowerInfo();
}


void RoleSuoyaotaFb::SendPowerInfo()
{
	static Protocol::SCSuoyaotaFbPowerInfo msg;
	msg.power = m_param.power;
	msg.buy_times = m_param.buy_times;

	SEND_TO_ROLE(m_role, msg);
}


void RoleSuoyaotaFb::OnSendTitleInfo()
{
	static Protocol::SCSuoyaotaFbTitleInfo msg;
	for (int chapter = 0; chapter < SUOYAOTA_FB_CHAPER_NUM_MAX; ++chapter)
	{
		int uid = WorldStatus::Instance().GetFirst3StarPassSuoyaotaUid(chapter);
		if (uid != 0)
		{
			UserCacheManager::Instance().GetUserName(uid, msg.role_name[chapter]);
		}
	}
	SEND_TO_ROLE(m_role, msg);
}

bool RoleSuoyaotaFb::AddPowerNotLimit(int add_power)
{
	m_param.power += add_power;
	this->SendPowerInfo();
	return true;
}

time_t RoleSuoyaotaFb::GetNextRecoverTimestamp(time_t timestamp)
{
	time_t zero_time = (GetZeroTime(timestamp));
	for (int idx = 0; idx < SUOYAOTA_FB_RECOVER_POWER_TIME_NUM; ++idx)
	{
		int hour = SUOYAOTA_FB_CFG().GetOtherCfg().recover_power_time[idx];
		time_t next_timestamp = zero_time + hour * SECOND_PER_HOUR;
		if (next_timestamp > timestamp)
		{
			return next_timestamp;
		}
	}

	time_t next_zero_time = zero_time + SECOND_PER_DAY;
	for (int idx = 0; idx < SUOYAOTA_FB_RECOVER_POWER_TIME_NUM; ++idx)
	{
		int hour = SUOYAOTA_FB_CFG().GetOtherCfg().recover_power_time[idx];
		time_t next_timestamp = next_zero_time + hour * SECOND_PER_HOUR;
		if (next_timestamp > timestamp)
		{
			return next_timestamp;
		}
	}

	return zero_time + SECOND_PER_DAY;
}