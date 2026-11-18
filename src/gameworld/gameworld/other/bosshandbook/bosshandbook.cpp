#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "item/itemextern.hpp"
#include "servercommon/errornum.h"
#include "world.h"
#include "item/knapsack.h"
#include "other/capability/capability.hpp"
#include "item/itempool.h"
#include "bosshandbook.h"
#include "bosshandbookconfig.h"
#include "servercommon/noticenum.h"
#include "protocal/msgrole.h"

BossHandBook::BossHandBook() :m_role(nullptr)
{
}

BossHandBook::~BossHandBook()
{
}

void BossHandBook::InitParam(const BossHandBookParam &param)
{
	m_param = param;
}

void BossHandBook::GetInitParam(BossHandBookParam *param)
{
	*param = m_param;
}

void BossHandBook::SendBossHandBookAllInfo()
{
	static Protocol::SCBossHandBookAllInfo msg;

	for (int card_idx = 0; BOSS_HANDBOOK_CFG().IsValidCardIndex(card_idx); ++card_idx)
	{
		msg.handbook_level_list[card_idx] = m_param.handbook_level_list[card_idx];
	}

	SEND_TO_ROLE(m_role, msg);
}

void BossHandBook::SendBossHandBookCardInfo(int card_idx)
{
	if (BOSS_HANDBOOK_CFG().IsValidCardIndex(card_idx))
	{
		static Protocol::SCBossHandBookCardInfo msg;

		msg.card_idx = card_idx;
		msg.level = m_param.handbook_level_list[card_idx];

		SEND_TO_ROLE(m_role, msg);
	}
}

bool BossHandBook::LevelUp(int card_idx)
{
	if (!BOSS_HANDBOOK_CFG().IsValidCardIndex(card_idx))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return false;
	}

	// 章节开放限制
	if (!BOSS_HANDBOOK_CFG().IsValidLevel(m_param.handbook_level_list[card_idx] + 1))
	{
		m_role->NoticeNum(errornum::EN_LEVEL_LIMIT);
		return false;
	}

	// 角色等级限制
	if (!BOSS_HANDBOOK_CFG().IsCardOpen(m_role, card_idx))
	{
		m_role->NoticeNum(errornum::EN_BOSS_HADNBOOK_NOT_OPEN);
		return false;
	}

	
	{
		// 检查
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		int stuff_count = 0;
		for (int part_idx = 0; part_idx < BOSS_HANDBOOK_PART_PER_CARD && stuff_count < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++part_idx)
		{
			ItemID cost_item_id = 0;
			if (!BOSS_HANDBOOK_CFG().GetCardSlotNeedItem(card_idx, m_param.handbook_level_list[card_idx], part_idx, &cost_item_id) ||
				nullptr == ITEMPOOL->GetItem(cost_item_id))
			{
				m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
				return false;
			}

			int need_num = 0;
			if (!BOSS_HANDBOOK_CFG().GetCardSlotNeedNum(card_idx, m_param.handbook_level_list[card_idx], part_idx, &need_num) || need_num <= 0)
			{
				m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
				return false;
			}

			stuff_list[stuff_count].item_id = cost_item_id;
			stuff_list[stuff_count].num = need_num;
			++stuff_count;
		}

		static ItemExtern::ItemConsumeList consume_list;
		consume_list.Reset();

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, false))
		{
			m_role->NoticeNum(errornum::EN_BOSS_HADNBOOK_PART_NOT_ENOUGH);
			return false;
		}

		// 消耗
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
		{
			return false;
		}
	}

	int old_level = m_param.handbook_level_list[card_idx];
	++m_param.handbook_level_list[card_idx];

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BOSS_HANDBOOK);

	m_role->SendOperateResult(Protocol::SCOperateResult::OP_BOSS_HANDBOOK_UPLEVEL, 1);
	this->SendBossHandBookCardInfo(card_idx);

	gamelog::g_log_boss_handbook.printf(LL_INFO, "BossHandBook PutOnSlot role(%d,%s) role_level[%d] card(%d,%d,%d)",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), card_idx, old_level, m_param.handbook_level_list[card_idx]);

	return true;
}

void BossHandBook::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		for (int card_idx = 0; card_idx < BOSS_HANDBOOK_CARD_MAX_COUNT; ++card_idx)
		{
			// 卡牌等级属性
			const BossHandBookCardConfig *cfg = BOSS_HANDBOOK_CFG().GetCardCfg(card_idx, m_param.handbook_level_list[card_idx]);
			if (nullptr != cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg->jianren;
			}
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_BOSS_HANDBOOK, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

