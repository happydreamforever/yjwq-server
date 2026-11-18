#include "rolefbequip.hpp"
#include "protocal/msgfb.h"
#include "obj/character/role.h"
#include "fbequipconfig.hpp"
#include "scene/scene.h"
#include "gameworld/config/logicconfigmanager.hpp"
#include "servercommon/noticenum.h"
#include "servercommon/errornum.h"
#include "gameworld/item/knapsack.h"

RoleFBEquip::RoleFBEquip() : m_role(NULL), m_max_free_roll_times(0), m_free_rolled_times(0), m_gold_rolled_times(0), 
m_roll_chapter(0), m_roll_level(0), m_get_type_0_count(0)
{
	memset(m_hit_list, 0, sizeof(m_hit_list));
}

RoleFBEquip::~RoleFBEquip()
{

}

void RoleFBEquip::Init(Role *role, const NewEquipFBParam &newequipfb_param, const EquipFBInfo &team_param)
{
	m_role = role;

	m_neq_param = newequipfb_param;
	m_team_param = team_param;
}

void RoleFBEquip::GetInitParam(NewEquipFBParam *newequipfb_param, EquipFBInfo *team_param)
{
	*newequipfb_param = m_neq_param;
	*team_param = m_team_param;
}

void RoleFBEquip::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
// 	if (old_dayid != now_dayid)
// 	{
// 		m_team_param.Reset();
// 
// 		m_neq_param.today_vip_buy_times = 0;
// 		m_neq_param.today_item_buy_times = 0;
// 		m_neq_param.today_fight_all_times = 0;
// 
// 		for (int chapter = 0; chapter < NEQFB_MAX_CHAPTER; ++ chapter)
// 		{
// 			for (int level = 0; level < NEQFB_MAX_LEVEL_PER_CHAPTER; ++ level)
// 			{
// 				m_neq_param.chapter_list[chapter].level_list[level].join_times = 0;
// 			}
// 		}
// 
// 		this->SendNeqFBInfo();
// 	}
}

void RoleFBEquip::OnFBFinish(bool is_passed, bool can_jump, bool is_all_over)
{
	static Protocol::SCEquipFBResult efr;

	efr.is_all_over = (is_all_over ? 1 : 0);
	efr.is_passed = is_passed ? 1 : 0;
	efr.can_jump = can_jump ? 1 : 0;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&efr, sizeof(efr));
}

void RoleFBEquip::OnPersonalFBEnter(int scene_id)
{
	
}

void RoleFBEquip::SendFBInfo(bool is_personal)
{
	Protocol::SCEquipFBInfo efi;
	efi.is_personal = is_personal ? 1 : 0;

	if (is_personal)
	{

	}
	else
	{
		efi.flag = m_team_param.flag;
		efi.max_layer_today_entered = m_team_param.max_layer_today_entered;

		UNSTD_STATIC_CHECK(sizeof(efi.mysterylayer_list) == sizeof(m_team_param.mysterylayer_list));
		memcpy(efi.mysterylayer_list, m_team_param.mysterylayer_list, sizeof(efi.mysterylayer_list));
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&efi, sizeof(efi));
}

void RoleFBEquip::OnPersonalBuyMysteryItem(int shop_item_seq)
{
	
}

void RoleFBEquip::OnTeamFBMemberEnter(int scene_id)
{
 	const FBEquipLayerCfg *layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(scene_id);
 	if (NULL == layer_cfg) return;
 
 	// 组队的话 队友进入的最高层也算自己进过了
 	if (layer_cfg->layer > m_team_param.max_layer_today_entered)
 	{
 		m_team_param.max_layer_today_entered = static_cast<char>(layer_cfg->layer);
 	}
}

void RoleFBEquip::OnTeamBuyMysteryItem(int shop_item_seq)
{
 	if (shop_item_seq < 0 || shop_item_seq >= FB_EQUIP_MAX_GOODS_SEQ) return;
 
 	const FBEquipMysteryShopItem *item_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamMysteryShopCfg(shop_item_seq);
 	if (NULL == item_cfg)
 	{
 		m_role->NoticeNum(errornum::EN_NONEXIST_TO_BUY);
 		return;
 	}
 
 	{
 		// 是否通关神秘层
 		/*if (m_team_param.max_layer_today_entered < (char)item_cfg->mystery_layer)
 		{
 			m_role->NoticeNum(errornum::EN_FB_NOT_PASSED);
 			return;
 		}*/
 
 		// 背包容量
 		if (!m_role->GetKnapsack()->HaveSpace())
 		{
 			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
 			return;
 		}
 
 		// 元宝
 		if (!m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(item_cfg->gold_price))
 		{
 			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
 			return;
 		}
 
 		// 限购
 		if (m_team_param.mysterylayer_list[shop_item_seq] >= item_cfg->buy_limit)
 		{
 			m_role->NoticeNum(errornum::EN_SHOP_HAS_BOUGHT_LIMIT_ITEM);
 			return;
 		}
 	}
 
 	{
 		// 扣钱
 		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(item_cfg->gold_price, "FBEquipMysteryLayerBuy")) return;
 
 		// 计次
 		++ m_team_param.mysterylayer_list[shop_item_seq];
 
 	}
 
 	this->SendFBInfo(false);
 
 	m_role->NoticeNum(noticenum::NT_SHOP_BUY_SUCC);
}

void RoleFBEquip::OnPersonalPass(int real_layer)
{

}

void RoleFBEquip::OnTeamPass(int real_layer)
{
	if (real_layer > m_team_param.max_passed_real_layer)
	{
		m_team_param.max_passed_real_layer = real_layer;
	}
}

//////////////////////////////////////////////////////////////////////////
int RoleFBEquip::GetNeqChapterTotalStar(int chapter)
{
	return 0;
// 	if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER) return 0;
// 
// 	int total_star = 0;
// 	for (int i = 0; i < NEQFB_MAX_LEVEL_PER_CHAPTER; i++)
// 	{
// 		if (m_neq_param.chapter_list[chapter].level_list[i].max_star > 0)
// 		{
// 			total_star += m_neq_param.chapter_list[chapter].level_list[i].max_star;
// 		}
// 	}
// 
// 	return total_star;
}

void RoleFBEquip::SendNeqFBInfo()
{
// 	Protocol::SCNeqFBInfo scinfo;
// 	scinfo.reserve_sh = m_neq_param.today_vip_buy_times + m_neq_param.today_item_buy_times;
// 	scinfo.today_fight_all_times = m_neq_param.today_fight_all_times;
// 	scinfo.today_vip_buy_times = m_neq_param.today_vip_buy_times;
// 	scinfo.today_item_buy_times = m_neq_param.today_item_buy_times;
// 
// 	UNSTD_STATIC_CHECK(sizeof(scinfo.chapter_list) / sizeof(scinfo.chapter_list[0]) == sizeof(m_neq_param.chapter_list) / sizeof(m_neq_param.chapter_list[0]));
// 
// 	for (int i = 0; i < NEQFB_MAX_CHAPTER; ++i)
// 	{
// 		scinfo.chapter_list[i].reward_flag = m_neq_param.chapter_list[i].reward_flag;
// 
// 		for (int j = 0; j < NEQFB_MAX_LEVEL_PER_CHAPTER; ++j)
// 		{
// 			scinfo.chapter_list[i].level_list[j].max_star = m_neq_param.chapter_list[i].level_list[j].max_star;
// 			scinfo.chapter_list[i].level_list[j].join_times = m_neq_param.chapter_list[i].level_list[j].join_times;
// 		}
// 	}
// 
// 	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scinfo, sizeof(scinfo));
}

int RoleFBEquip::GetNeqFBPassMaxLevel()
{
	return 0;
// 	int pass_max_level = 0;
// 
// 	for (int i = 0; i < NEQFB_MAX_CHAPTER; i ++)
// 	{
// 		NewEquipFBChapter &chapter = m_neq_param.chapter_list[i];
// 
// 		for (int j = 0; j < NEQFB_MAX_LEVEL_PER_CHAPTER; j ++)
// 		{
// 			if (chapter.level_list[j].max_star <= 0)
// 			{
// 				break;
// 			}
// 
// 			++ pass_max_level;
// 		}
// 	}
// 
// 	return pass_max_level;
}

void RoleFBEquip::GMAddScore(int score)
{

}

void RoleFBEquip::OnLeaveScene()
{
// 	this->CheckRollState();
}

void RoleFBEquip::OnNeqFBEnterReq(int chapter, int level)
{
// 	if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || level < 0 || level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
// 	{
// 		return;
// 	}
// 
// 	const NeqFBLevelCfg *lvl_cfg = LOGIC_CONFIG->GetNeqFBConfig().GetLevelCfg(chapter, level);
// 	if (NULL == lvl_cfg)
// 	{
// 		return;
// 	}
// 
// 	// 是否通关前关
// 	if (chapter > 0 || level > 0)
// 	{
// 		int pre_chapter = -1, pre_level = -1;
// 		
// 		if (level > 0)
// 		{
// 			pre_level = level - 1;
// 			pre_chapter = chapter;
// 		}
// 		else 
// 		{
// 			pre_level = NEQFB_MAX_LEVEL_PER_CHAPTER - 1;
// 			pre_chapter = chapter - 1;
// 		}
// 
// 		if (pre_chapter >= 0 && pre_level >= 0)
// 		{
// 			if (m_neq_param.chapter_list[pre_chapter].level_list[pre_level].max_star <= 0)
// 			{
// 				m_role->NoticeNum(errornum::EN_NEQ_PRELEVEL_NOT_PASS);
// 				return;
// 			}
// 		}
// 	}
// 
// 	// 角色等级
// 	if (m_role->GetLevel() < lvl_cfg->role_level)
// 	{
// 		m_role->NoticeNum(errornum::EN_ROLE_LEVEL_NOT_ENOUGH);
// 		return;
// 	}
// 
// 	if (!m_role->GetRoleStatusManager()->CanEnterFB())
// 	{
// 		return;
// 	}
// 
// 	// 检查次数
// 	if (m_neq_param.today_fight_all_times >= LOGIC_CONFIG->GetNeqFBConfig().GetDayTotalCount() + m_neq_param.today_vip_buy_times + m_neq_param.today_item_buy_times)
// 	{
// 		m_role->NoticeNum(errornum::EN_NEQ_TIMES_LIMIT);
// 		return;
// 	}
// 
// 	Posi enter_pos;
// 	enter_pos.x = lvl_cfg->pos_x;
// 	enter_pos.y = lvl_cfg->pos_y;
// 
// 	World::GetInstWorld()->GetSceneManager()->GoTo(m_role, lvl_cfg->scene_id, UidToInt(m_role->GetUserId()), enter_pos); 
}

void RoleFBEquip::OnPassNeqFB(bool passed, int chapter, int level, int seconds)
{
// 	Protocol::SCNeqPass scnp;
// 
// 	if (!passed)				// 闯关失败
// 	{
// 		scnp.pass_result = 0;
// 		scnp.pass_sec = 0;
// 		scnp.pass_star = 0;
// 		scnp.reward_score = 0;
// 	}
// 	else						// 闯关成功
// 	{
// 		if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || level < 0 || level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
// 		{
// 			return;
// 		}
// 
// 		const NeqFBLevelCfg *lvl_cfg = LOGIC_CONFIG->GetNeqFBConfig().GetLevelCfg(chapter, level);
// 		if (NULL == lvl_cfg)
// 		{
// 			return;
// 		}
// 
// 		char got_star = 1;
// 
// 		if (seconds <= lvl_cfg->sec_3_star)
// 		{
// 			got_star = 3;
// 		}
// 		else if (seconds <= lvl_cfg->sec_2_star)
// 		{
// 			got_star = 2;
// 		}
// 		
// 		// 更新数据
// 		NewEquipFBLevel &target_level = m_neq_param.chapter_list[chapter].level_list[level];
// 
// 		if (0 == target_level.max_star && NEQFB_MAX_LEVEL_PER_CHAPTER - 1 == level)
// 		{
// 			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_new_equip_fb_pass,
// 				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), chapter + 1);
// 
// 			if (length > 0)
// 			{
// 				// World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER);
// 			}
// 		}
// 
// 		if (got_star > target_level.max_star)
// 		{
// 			target_level.max_star = got_star;
// 		}
// 
// 		++ m_neq_param.today_fight_all_times;
// 		++ target_level.join_times;
// 
// 		this->SendNeqFBInfo();
// 
// 		EventHandler::Instance().OnPassEquipFb(m_role, chapter, level);
// 
// 		scnp.pass_result = 1;
// 		scnp.pass_sec = seconds;
// 		scnp.pass_star = got_star;
// 
// 		this->StartRoll(got_star, chapter, level);
// 
// 		{
// 			//  日志
// 			gamelog::g_log_equip_fb.printf(LL_INFO, "OnPass user[%s %d] role_level[%d], chapter[%d], level[%d], use_time[%d]",
// 				m_role->GetName(), m_role->GetUID(), m_role->GetLevel(), chapter, level, seconds);
// 		}
// 	}
// 
// 	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scnp, sizeof(scnp));
}

void RoleFBEquip::OnNeqTakeStarReward(int chapter, int reward_seq)
{
// 	if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || reward_seq < 0)
// 	{
// 		return;
// 	}
// 
// 	const NeqFBStarRewardList *reward_list = LOGIC_CONFIG->GetNeqFBConfig().GetStarRewardList(chapter, reward_seq);
// 	if (NULL == reward_list)
// 	{
// 		return;
// 	}
// 
// 	if (0 != (m_neq_param.chapter_list[chapter].reward_flag & (1 << reward_seq)))
// 	{
// 		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
// 		return;
// 	}
// 
// 	int total_star = 0;
// 	for (int i = 0; i < NEQFB_MAX_LEVEL_PER_CHAPTER; ++i)
// 	{
// 		total_star += m_neq_param.chapter_list[chapter].level_list[i].max_star;
// 	}
// 
// 	if (total_star < reward_list->need_star)
// 	{
// 		m_role->NoticeNum(errornum::EN_REWARD_NOT_SATISFY);
// 		return;
// 	}
// 
// 	int need_space = reward_list->reward_count;
// 
// 	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_space))
// 	{
// 		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
// 		return;
// 	}
// 
// 	if (reward_list->reward_count > 0)
// 	{
// 		m_role->GetKnapsack()->PutList(reward_list->reward_count, reward_list->item_list, PUT_REASON_NEQ_STAR_REWARD);
// 	}
// 
// 	m_neq_param.chapter_list[chapter].reward_flag |= (1 << reward_seq);
// 
// 	this->SendNeqFBInfo();
// 
// 	m_role->NoticeNum(noticenum::NT_EXPDITION_GET_REWARD_SUCC);
}

void RoleFBEquip::OnNeqVipBuyTimes()
{
// 	int vip_level = m_role->GetVip()->GetVipLevel();
// 	int buyable_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_NEQ_FB_BUY_TIMES);
// 	
// 	if (m_neq_param.today_vip_buy_times >= buyable_times)
// 	{
// 		m_role->NoticeNum(errornum::EN_FB_NEQ_BUY_TIMES_UP);
// 		return;
// 	}
// 
// 	int need_gold = LOGIC_CONFIG->GetNeqFBConfig().GetBuyTimesGold();
// 	if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(need_gold, "NeqBuyTimes"))
// 	{
// 		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
// 		return;
// 	}
// 
// 	m_neq_param.today_vip_buy_times += 1;
// 
// 	this->SendNeqFBInfo();
}

bool RoleFBEquip::OnNeqItemBuyTimes(int times)
{
	return false;
// 	if (times <= 0 || times > 1000 || m_neq_param.today_item_buy_times >= 10000) return false;
// 
// 	m_neq_param.today_item_buy_times += times;
// 
// 	this->SendNeqFBInfo();
// 
// 	return true;
}

void RoleFBEquip::OnNeqAutoReq(int chapter, int level)
{
// 	if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || level < 0 || level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
// 	{
// 		return;
// 	}
// 
// 	const NeqFBLevelCfg *lvl_cfg = LOGIC_CONFIG->GetNeqFBConfig().GetLevelCfg(chapter, level);
// 	if (NULL == lvl_cfg)
// 	{
// 		return;
// 	}
// 
// 	// 角色等级
// 	if (m_role->GetLevel() < lvl_cfg->role_level)
// 	{
// 		m_role->NoticeNum(errornum::EN_ROLE_LEVEL_NOT_ENOUGH);
// 		return;
// 	}
// 
// 	int min_knap_space = LOGIC_CONFIG->GetNeqFBConfig().GetAutoMinKnapGridCount();
// 	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(min_knap_space))
// 	{
// 		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
// 		return;
// 	}
// 
// 	if (m_role->GetKnapsack()->IsLock())
// 	{
// 		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
// 		return;
// 	}
// 
// 	NewEquipFBLevel &target_level = m_neq_param.chapter_list[chapter].level_list[level];
// 
// 	// 通关了
// 	if (target_level.max_star <= 0)
// 	{
// 		m_role->NoticeNum(errornum::EN_FB_NEQ_NOT_MAX_STAR);
// 		return;
// 	}
// 
// 	// 今日总次数
// 	if (m_neq_param.today_fight_all_times >= LOGIC_CONFIG->GetNeqFBConfig().GetDayTotalCount() + m_neq_param.today_vip_buy_times + m_neq_param.today_item_buy_times)
// 	{
// 		m_role->NoticeNum(errornum::EN_NEQ_TIMES_LIMIT);
// 		return;
// 	}
// 
// 	// 本层次数
// 	if (target_level.join_times >= lvl_cfg->limit_times)
// 	{
// 		m_role->NoticeNum(errornum::EN_NEQ_LEVEL_TIMES_LIMIT);
// 		return;
// 	}
// 
// 	// 检查消耗
// 	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();
// 	bool is_free = false;
// 	int free_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(m_role->GetVip()->GetVipLevel(), VAT_NEQ_FB_FREE_AUTO_TIMES);
// 
// 	if (free_times > 0 && m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_NEQ_FREE_AUTO_FB, free_times))
// 	{
// 		is_free = true;
// 	}
// 	else
// 	{
// 		ItemExtern::ItemConsumeConfig stuff;
// 		stuff.item_id = LOGIC_CONFIG->GetNeqFBConfig().GetAutoItemId();
// 		stuff.num = LOGIC_CONFIG->GetNeqFBConfig().GetAutoItemCount();
// 		stuff.buyable = true;
// 
// 		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, &stuff, &consume_list))
// 		{
// 			return;
// 		}
// 
// 		if (consume_list.need_gold_num > 0)
// 		{
// 			if (!m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(consume_list.need_gold_num))
// 			{
// 				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
// 				return;
// 			}
// 		}
// 	}
// 
// 	// 掉落
// 	int index_count = 0;
// 	int reward_coin = 0;
// 	int reward_yuanli = 0;
// 	int reward_exp = 0;
// 	ItemConfigData reward_item_list[NEQFB_MAX_DROP_COUNT];
// 
// 	if (lvl_cfg->boss_id > 0 && lvl_cfg->boss_x > 0 && lvl_cfg->boss_y > 0)
// 	{
// 		MONSTERPOOL->GetMonsterDrop(lvl_cfg->boss_id, reward_item_list, &index_count, &reward_exp, &reward_coin, &reward_yuanli);
// 	}
// 
// 	if (lvl_cfg->monster_id > 0)
// 	{
// 		for (int i = 0; i < NeqFBLevelCfg::MAX_MONSTER_TO_FLUSH; ++ i)
// 		{
// 			if (lvl_cfg->monster_pos_list[i].x > 0 && lvl_cfg->monster_pos_list[i].y > 0)
// 			{
// 				MONSTERPOOL->GetMonsterDrop(lvl_cfg->monster_id, reward_item_list, &index_count, &reward_exp, &reward_coin, &reward_yuanli);
// 			}
// 		}
// 	}
// 
// 	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(index_count))
// 	{
// 		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
// 		return;
// 	}
// 
// 	if (!is_free)
// 	{
// 		if (m_role->GetSublock()->CheckHasLock())
// 		{
// 			return;
// 		}
// 
// 		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "NeqAuto"))
// 		{
// 			return;
// 		}
// 
// 		long long consume_gold = 0, consume_gold_bind = 0;
// 		if (consume_list.need_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_gold_num, "NeqAuto", true, &consume_gold, &consume_gold_bind))
// 		{
// 			return;
// 		}
// 
// 		EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
// 	}
// 	else
// 	{
// 		m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_NEQ_FREE_AUTO_FB);
// 	}
// 
// 	m_neq_param.today_fight_all_times += 1;
// 	m_neq_param.chapter_list[chapter].level_list[level].join_times += 1;
// 
// 	if (index_count > 0 && !m_role->GetKnapsack()->PutList(index_count, reward_item_list, PUT_REASON_NEQ_AUTO))
// 	{
// 		return;
// 	}
// 
// 	this->SendNeqFBInfo();
// 
// 	if (reward_coin > 0)
// 	{
// 		m_role->GetKnapsack()->GetMoney()->AddCoinBind(reward_coin, "PassAutoFBNewEquip");
// 	}
// 
// 	if (reward_exp > 0)
// 	{
// 		m_role->AddExp(reward_exp, "PassAutoFBNewEquip");
// 	}
// 
// 	if (reward_yuanli > 0)
// 	{
// 		m_role->AddYuanli(reward_yuanli, "PassAutoFBNewEquip");
// 	}
// 
// 	{
// 		this->StartRoll(m_neq_param.chapter_list[chapter].level_list[level].max_star, chapter, level);
// 
// 		Protocol::SCNeqPass scnp;
// 		scnp.pass_result = 1;
// 		scnp.pass_sec = 0;
// 		scnp.pass_star = m_neq_param.chapter_list[chapter].level_list[level].max_star;
// 		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&scnp, sizeof(scnp));
// 	}
// 
// 	m_role->NoticeNum(noticenum::NT_NEQ_AUTO_SUCC);
// 
// 	EventHandler::Instance().OnPassEquipFb(m_role, chapter, level);
// 
// 	m_role->GetTaskManager()->OnEnterSceneType(Scene::SCENE_TYPE_PERSONAL_EQUIPFB);
}

bool RoleFBEquip::CanEnterNeq(int chapter, int level)
{
	return false;
// 	if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || level < 0 || level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
// 	{
// 		return false;
// 	}
// 
// 	const NeqFBLevelCfg *lvl_cfg = LOGIC_CONFIG->GetNeqFBConfig().GetLevelCfg(chapter, level);
// 	if (NULL == lvl_cfg)
// 	{
// 		return false;
// 	}
// 
// 	// 是否通关前关
// 	if (chapter > 0 || level > 0)
// 	{
// 		int pre_chapter = -1, pre_level = -1;
// 
// 		if (level > 0)
// 		{
// 			pre_level = level - 1;
// 			pre_chapter = chapter;
// 		}
// 		else 
// 		{
// 			pre_level = NEQFB_MAX_LEVEL_PER_CHAPTER - 1;
// 			pre_chapter = chapter - 1;
// 		}
// 
// 		if (pre_chapter >= 0 && pre_level >= 0)
// 		{
// 			if (m_neq_param.chapter_list[pre_chapter].level_list[pre_level].max_star <= 0)
// 			{
// 				m_role->NoticeNum(errornum::EN_NEQ_PRELEVEL_NOT_PASS);
// 				return false;
// 			}
// 		}
// 	}
// 
// 	// 角色等级
// 	if (m_role->GetLevel() < lvl_cfg->role_level)
// 	{
// 		m_role->NoticeNum(errornum::EN_ROLE_LEVEL_NOT_ENOUGH);
// 		return false;
// 	}
// 
// 	if (!m_role->GetRoleStatusManager()->CanEnterFB())
// 	{
// 		return false;
// 	}
// 
// 	// 检查次数
// 	if (m_neq_param.today_fight_all_times >= LOGIC_CONFIG->GetNeqFBConfig().GetDayTotalCount() + m_neq_param.today_vip_buy_times + m_neq_param.today_item_buy_times)
// 	{
// 		m_role->NoticeNum(errornum::EN_NEQ_TIMES_LIMIT);
// 		return false;
// 	}
// 	
// 	if (m_neq_param.chapter_list[chapter].level_list[level].join_times >= lvl_cfg->limit_times)
// 	{
// 		m_role->NoticeNum(errornum::EN_NEQ_LEVEL_TIMES_LIMIT);
// 		return false;
// 	}
// 
// 	return true;
}

void RoleFBEquip::StartRoll(int star, int chapter, int level)
{
// 	if (star <= 0 || chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || level < 0 || level > NEQFB_MAX_LEVEL_PER_CHAPTER)
// 	{
// 		return;
// 	}
// 	const NeqFBLevelCfg *lvl_cfg = LOGIC_CONFIG->GetNeqFBConfig().GetLevelCfg(chapter, level);
// 	if (NULL == lvl_cfg)
// 	{
// 		return;
// 	}
// 
// 	this->CheckRollState();
// 
// 	m_max_free_roll_times = LOGIC_CONFIG->GetNeqFBConfig().GetRollTimes(star);
// 	m_free_rolled_times = 0;
// 	m_gold_rolled_times = 0;
// 	m_get_type_0_count = 0;
// 	m_roll_chapter = chapter;
// 	m_roll_level = level;
// 
// 	memset(m_roll_list, 0, sizeof(m_roll_list));
// 	memset(m_hit_list, 0, sizeof(m_hit_list));
// 
// 
// 	bool ret = LOGIC_CONFIG->GetNeqFBConfig().GetRollPool(m_roll_list, lvl_cfg->chapter, lvl_cfg->level);
// 	if (!ret)
// 	{
// 		gamelog::g_log_serious_error.printf(LL_INFO, "RoleFBEquip::StartRoll role %d get pool fail", m_role->GetUID());
// 		return;
// 	}
// 
// 	for (int i = 0; i < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ i)
// 	{
// 		m_roll_list[i].item_seq = i;
// 	}
// 
// 	Protocol::SCNeqRollPool scnrp;
// 	for (int i = 0; i < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ i)
// 	{
// 		scnrp.roll_item_list[i].item_id = m_roll_list[i].item_cfg.item_id;
// 		scnrp.roll_item_list[i].is_bind = (m_roll_list[i].item_cfg.is_bind == true ? 1 : 0);
// 		scnrp.roll_item_list[i].num = m_roll_list[i].item_cfg.num;
// 	}
// 	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scnrp, sizeof(scnrp));
// 
// 	gamelog::g_log_equip_fb.printf(LL_INFO, "StartRoll user[%s %d] RollItemList[%s]",
// 		m_role->GetName(), m_role->GetUID(), this->RollItemListQuickLog(m_roll_list));
// 
// 	this->SendNeqRollInfo(Protocol::SCNeqRollInfo::RIREASON_START, -1);
}

char * RoleFBEquip::RollItemQuickLog(const NeqRollItemToRole &roll_item)
{
	const static int ROLL_ITEM_QUICK_LOG_MAX_LEN = 256;
	static char quick_log_buff[ROLL_ITEM_QUICK_LOG_MAX_LEN] = {0};

	memset(quick_log_buff, 0, sizeof(quick_log_buff));

	SNPRINTF(quick_log_buff, sizeof(quick_log_buff), "RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d] ", 
		(int)roll_item.item_seq, (int)roll_item.i_type, (int)roll_item.item_cfg.item_id, (int)roll_item.item_cfg.num, (roll_item.item_cfg.is_bind ? 1 : 0));

	return quick_log_buff;
}

char * RoleFBEquip::RollItemListQuickLog(NeqRollItemToRole roll_list[NEQFB_ROLLPOOL_TOTAL_COUNT])
{
	const static int ROLL_ITEM_QUICK_LOG_MAX_LEN = 256;
	static char quick_log_buff[ROLL_ITEM_QUICK_LOG_MAX_LEN * NEQFB_ROLLPOOL_TOTAL_COUNT] = {0};

	memset(quick_log_buff, 0, sizeof(quick_log_buff));

	UNSTD_STATIC_CHECK(8 == NEQFB_ROLLPOOL_TOTAL_COUNT);

	SNPRINTF(quick_log_buff, sizeof(quick_log_buff), 
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d], "
		"RollItem[%d],[i_type=%d][item_id:%d, num:%d, is_bind:%d] ", 
		(int)roll_list[0].item_seq, (int)roll_list[0].i_type, (int)roll_list[0].item_cfg.item_id, (int)roll_list[0].item_cfg.num, (roll_list[0].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[1].item_seq, (int)roll_list[1].i_type, (int)roll_list[1].item_cfg.item_id, (int)roll_list[1].item_cfg.num, (roll_list[1].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[2].item_seq, (int)roll_list[2].i_type, (int)roll_list[2].item_cfg.item_id, (int)roll_list[2].item_cfg.num, (roll_list[2].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[3].item_seq, (int)roll_list[3].i_type, (int)roll_list[3].item_cfg.item_id, (int)roll_list[3].item_cfg.num, (roll_list[3].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[4].item_seq, (int)roll_list[4].i_type, (int)roll_list[4].item_cfg.item_id, (int)roll_list[4].item_cfg.num, (roll_list[4].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[5].item_seq, (int)roll_list[5].i_type, (int)roll_list[5].item_cfg.item_id, (int)roll_list[5].item_cfg.num, (roll_list[5].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[6].item_seq, (int)roll_list[6].i_type, (int)roll_list[6].item_cfg.item_id, (int)roll_list[6].item_cfg.num, (roll_list[6].item_cfg.is_bind ? 1 : 0),
		(int)roll_list[7].item_seq, (int)roll_list[7].i_type, (int)roll_list[7].item_cfg.item_id, (int)roll_list[7].item_cfg.num, (roll_list[7].item_cfg.is_bind ? 1 : 0));

	return quick_log_buff;
}

int RoleFBEquip::RandRollItemHelper(int already_roll_times, bool hit_list[NEQFB_ROLLPOOL_TOTAL_COUNT]) 
{
	if (already_roll_times >= 0 && already_roll_times < NEQFB_MAX_ROLL_TIMES)
	{
		int total_weight = 0;
		int weight_list[NEQFB_ROLLPOOL_TOTAL_COUNT]; memset(weight_list, 0, sizeof(weight_list));

		for (int i = 0; i < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ i)
		{
			if (hit_list[i])																		// 被抽过的不要
			{
				continue;
			}

			NeqRollItemToRole &roll_item = m_roll_list[i];
			if (0 != roll_item.i_type && already_roll_times < NEQFB_CAN_ROLL_ITYPE_1_LIMIT_COUNT)	// 还没抽够2次，只能得到0类物品
			{
				continue;
			}

			weight_list[i] = roll_item.weight;
			total_weight += roll_item.weight;
		}

		if (total_weight > 0)
		{
			int rand_value = rand() % total_weight;

			for (int i = 0; i < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ i)
			{
				if (weight_list[i] > rand_value)
				{
					return i;
				}
				
				rand_value -= weight_list[i];
			}
		}
	}

	return -1;
}

void RoleFBEquip::OnNeqRollReq()
{
// 	if (m_max_free_roll_times <= 0) // 如果小于等于0，则角色其实没有执行过StartRoll
// 	{
// 		return;
// 	}
// 
// 	if (m_free_rolled_times + m_gold_rolled_times >= NEQFB_MAX_ROLL_TIMES)
// 	{
// 		return;
// 	}
// 
// 	int rand_roll_index = this->RandRollItemHelper(m_free_rolled_times + m_gold_rolled_times, m_hit_list);
// 	if (rand_roll_index < 0 || rand_roll_index >= NEQFB_ROLLPOOL_TOTAL_COUNT)
// 	{
// 		return;
// 	}
// 
// 	NeqRollItemToRole &result_item = m_roll_list[rand_roll_index];
// 
// 	int need_gold = 0;
// 
// 	if (m_free_rolled_times >= m_max_free_roll_times)
// 	{
// 		if (m_gold_rolled_times >= NEQFB_MAX_GOLD_ROLL_TIMES)
// 		{
// 			return;
// 		}
// 		need_gold = LOGIC_CONFIG->GetNeqFBConfig().GetGoldRollCost(m_gold_rolled_times + 1);
// 		if (need_gold <= 0) return;
// 	}
// 
// 	if (need_gold > 0)
// 	{
// 		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(need_gold, "NeqRoll"))
// 		{
// 			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
// 			return;
// 		}
// 
// 		++ m_gold_rolled_times;
// 	}
// 	else
// 	{
// 		++ m_free_rolled_times;
// 	}
// 
// 	m_hit_list[rand_roll_index] = true;
// 
// 	/*if (2 == result_item.i_type)
// 	{
// 		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_equipfb_roll_reward_notice,
// 			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), (int)result_item.item_cfg.item_id);
// 
// 		if (length > 0)
// 		{
// 			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER);
// 		}
// 	}*/
// 
// 	m_role->GetKnapsack()->PutOrMail(result_item.item_cfg, PUT_REASON_NEQ_ROLL);
// 
// 	this->SendNeqRollInfo(Protocol::SCNeqRollInfo::RIREASON_ROLL, result_item.item_seq);
// 
// 	gamelog::g_log_equip_fb.printf(LL_INFO, "OnNeqRollReq user[%s %d] GetRollItem[%s]",
// 		m_role->GetName(), m_role->GetUID(), this->RollItemQuickLog(result_item));

}

void RoleFBEquip::SendNeqRollInfo(short reason, short hit_seq)
{
// 	Protocol::SCNeqRollInfo scinfo;
// 	scinfo.reason = reason;
// 	scinfo.max_free_roll_times = m_max_free_roll_times;
// 	scinfo.free_roll_times = m_free_rolled_times;
// 	scinfo.gold_roll_times = m_gold_rolled_times;
// 	scinfo.hit_seq = static_cast<char>(hit_seq);
// 
// 	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scinfo, sizeof(scinfo));
}

void RoleFBEquip::OnNeqEnter(int chapter, int level)
{

}

void RoleFBEquip::CheckRollState()
{
// 	int times_left = m_max_free_roll_times - m_free_rolled_times;
// 	if(times_left > 0)
// 	{
// 		int reward_item_count= 0 ;
// 		NeqRollItemToRole reward_item_list[NEQFB_ROLLPOOL_TOTAL_COUNT];
// 
// 		for (int i = 0; i < times_left && reward_item_count < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ i)
// 		{
// 			int rand_roll_index = this->RandRollItemHelper(m_max_free_roll_times + m_gold_rolled_times, m_hit_list);
// 			if (rand_roll_index < 0 || rand_roll_index > NEQFB_ROLLPOOL_TOTAL_COUNT)
// 			{
// 				break;
// 			}
// 
// 			++ m_free_rolled_times;
// 			m_hit_list[rand_roll_index] = true;
// 			reward_item_list[reward_item_count] = m_roll_list[rand_roll_index];
// 			++ reward_item_count;
// 		}
// 
// 		// 发送邮件
// 		static MailContentParam contentparam; contentparam.Reset();
// 
// 		for(int i = 0; i < reward_item_count && i < MAX_ATTACHMENT_ITEM_NUM; ++ i)
// 		{
// 			const ItemBase *item_base = ITEMPOOL->GetItem(reward_item_list[i].item_cfg.item_id);
// 			if (NULL == item_base) continue;
// 			if (MAX_ATTACHMENT_ITEM_NUM <= i) break;
// 
// 			contentparam.item_list[i].item_id = reward_item_list[i].item_cfg.item_id;
// 			contentparam.item_list[i].num = reward_item_list[i].item_cfg.num;
// 			contentparam.item_list[i].is_bind = reward_item_list[i].item_cfg.is_bind ? 1 : 0;
// 			contentparam.item_list[i].invalid_time = item_base->CalInvalidTime();
// 
// 			gamelog::g_log_equip_fb.printf(LL_INFO, "CheckRollState user[%s %d] GetRollItem[%s]",
// 				m_role->GetName(), m_role->GetUID(), this->RollItemQuickLog(reward_item_list[i]));
// 		}
// 
// 		int length_1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_equipfb_compensation_roll_subject);
// 		int length_2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_equipfb_compensation_roll_context, m_roll_chapter + 1, m_roll_level + 1);
// 
// 		if (length_1 > 0 && length_2 > 0)
// 		{
// 			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
// 		}
// 	}
// 
// 	m_max_free_roll_times = 0; // 这样做标记着这轮翻牌已经结束了，玩家再也不能再继续这轮翻牌
// 	m_free_rolled_times = 0;
// 
// 	if (times_left > 0)
// 	{
// 		this->SendNeqRollInfo(Protocol::SCNeqRollInfo::RIREASON_END, -1);
// 	}
}

int RoleFBEquip::GetNeqMaxStar(int chapter, int level)
{
	return 0;
// 	if (chapter < 0 || chapter >= NEQFB_MAX_CHAPTER || level < 0 || level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
// 	{
// 		return 0;
// 	}
// 
// 	return m_neq_param.chapter_list[chapter].level_list[level].max_star;
}

int RoleFBEquip::GetNeqChapterMaxStar(int chapter)
{
	return 0;
// 	int chapter_total_star = 0;
// 
// 	if (chapter >= 0 && chapter < NEQFB_MAX_CHAPTER)
// 	{
// 		for (int level = 0; level < NEQFB_MAX_LEVEL_PER_CHAPTER; ++ level)
// 		{
// 			chapter_total_star += m_neq_param.chapter_list[chapter].level_list[level].max_star;
// 		}
// 	}
// 
// 	return chapter_total_star;
}


