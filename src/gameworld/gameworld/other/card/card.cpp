#include "other/card/card.h"
#include "other/card/cardconfig.h"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "item/itemextern.hpp"
#include "servercommon/errornum.h"
#include "world.h"
#include "item/knapsack.h"
#include "other/capability/capability.hpp"
#include "item/itempool.h"
#include "other/magicalprecious/magicalpreciouscfg.hpp"
#include "other/magicalprecious/magicalprecious.hpp"

Card::Card() : m_role(nullptr)
{
}

Card::~Card()
{
}

void Card::InitParam(const CardParam &param)
{
	m_param = param;
}

void Card::GetInitParam(CardParam *param)
{
	*param = m_param;
}

void Card::SendCardAllInfo()
{
	static Protocol::SCCardAllInfo cai;

	cai.card_level = m_param.card_level;
	cai.card_exp = m_param.card_exp;
	for (int card_idx = 0; card_idx < CARD_MAX_COUNT; ++card_idx)
	{
		for (int slot_idx = 0; slot_idx < SLOT_PER_CARD; ++slot_idx)
		{
			cai.slot_item_list[card_idx][slot_idx] = m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx].item_id;
		}
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cai, sizeof(cai));
}

void Card::SendLevelUpInfo()
{
	static Protocol::SCCardLevelUp clu;

	clu.card_level = m_param.card_level;
	clu.card_exp = m_param.card_exp;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&clu, sizeof(clu));
}

void Card::SendCardSlotUpdate(int card_idx, int slot_idx, ItemID item_id)
{
	static Protocol::SCCardSlotUpdate cspou;

	cspou.card_idx = card_idx;
	cspou.slot_idx = slot_idx;
	cspou.item_id = item_id;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cspou, sizeof(cspou));
}

bool Card::AddCardExp(int add_exp)
{
	if (add_exp <= 0)
	{
		return false;
	}

	m_param.card_exp += add_exp;
	int need_exp = 0, next_level_need_exp = 0;
	bool is_level_up = false;
	// 当前等级升级需要经验
	if (!LOGIC_CONFIG->GetCardConfig().GetLevelUpNeedExp(m_param.card_level, &need_exp))
	{
		return false;
	}

	while (need_exp > 0 && m_param.card_exp > 0 && m_param.card_exp >= need_exp && m_param.card_level < CARD_MAX_LEVEL)
	{
		// 是否存在下一个等级
		if (!LOGIC_CONFIG->GetCardConfig().GetLevelUpNeedExp(m_param.card_level + 1, &next_level_need_exp))
		{
			m_param.card_exp = 0;
			break;
		}

		m_param.card_exp -= need_exp;
		++m_param.card_level;
		is_level_up = true;
		need_exp = next_level_need_exp;
	}

	if (is_level_up)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_CARD);
	}

	this->SendLevelUpInfo();

	return true;
}

bool Card::PutOnSlot(int card_idx, int slot_idx, short grid_index)
{
	if (grid_index < 0 || grid_index >= ItemNamespace::MAX_KNAPSACK_GRID_NUM || card_idx < 0 || card_idx > CARD_MAX_COUNT
		|| slot_idx < 0 || slot_idx > SLOT_PER_CARD)
	{
		return false;
	}

	// 等级限制
	if (!LOGIC_CONFIG->GetCardConfig().CheckCanUse(m_role->GetLevel()))
	{
		m_role->NoticeNum(errornum::EN_CARD_USE_LEVEL_LIMIT);
		return false;
	}

	ItemGridData grid_data;
	if (!m_role->GetKnapsack()->GetItemGridData(grid_index, &grid_data) || nullptr == ITEMPOOL->GetItem(grid_data.item_id))
	{
		m_role->NoticeNum(errornum::EN_FUNC_ITEM_LOAD);
		return false;
	}

	// 当前开放的最大卡牌idx
	int max_card_idx = 0;
	if (!LOGIC_CONFIG->GetCardConfig().GetMaxCardIdxByLevel(m_param.card_level, &max_card_idx))
	{
		return false;
	}
	if (card_idx > max_card_idx)
	{
		m_role->NoticeNum(errornum::EN_CARD_PUT_ON_IDX_NOT_OPEN);
		return false;
	}

	// 检查当前职业
	int color = CARD_COLOR_INVALID + 1;
	if (!LOGIC_CONFIG->GetCardConfig().IsActiveSlotItem(card_idx, slot_idx, &color, m_role->GetProf(), grid_data.item_id))
	{
		m_role->NoticeNum(errornum::EN_CARD_PUT_ON_ITEM_ERROR);
		return false;
	}

	SlotItem &slot_item = m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx];

	// 脱下卡牌
	if (nullptr != ITEMPOOL ->GetItem(slot_item.item_id))
	{
		if (!this->TakeOffSlot(card_idx, slot_idx))
		{
			return false;
		}
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();
	{
		// 扣除道具
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = grid_data.item_id;
		stuff_list[0].num = 1;
		stuff_list[0].buyable = false;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, false))
		{
			return false;
		}

		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
		{
			m_role->NoticeNum(errornum::EN_CARD_PUT_ON_ITEM_NOT_FOUND);
			return false;
		}
	}

	slot_item.item_id = grid_data.item_id;
	slot_item.is_bind = grid_data.is_bind;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_CARD);
	this->SendCardSlotUpdate(card_idx, slot_idx, grid_data.item_id);

	m_role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_COLLECT_CARD);

	gamelog::g_log_card.printf(LL_INFO, "Card PutOnSlot role(%d,%s) role_level[%d] card(%d,%d,%d)",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), card_idx, slot_idx, grid_data.item_id);

	return true;
}

bool Card::TakeOffSlot(int card_idx, int slot_idx)
{
	if (card_idx < 0 || card_idx > CARD_MAX_COUNT || slot_idx < 0 || slot_idx > SLOT_PER_CARD)
	{
		return false;
	}

	SlotItem &slot_item = m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx];
	if (nullptr == ITEMPOOL->GetItem(slot_item.item_id))
	{
		return false;
	}

	// 放背包
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return false;
	}

	ItemDataWrapper item_wrapper(slot_item.item_id, 1, slot_item.is_bind);
	if (!m_role->GetKnapsack()->Put(item_wrapper, PUT_REASON_NO_NOTICE))
	{
		return false;
	}
	
	slot_item.Reset();
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_CARD);
	this->SendCardSlotUpdate(card_idx, slot_idx, 0);

	m_role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_COLLECT_CARD);

	gamelog::g_log_card.printf(LL_INFO, "Card TakeOffSlot role(%d,%s) role_level[%d] card(%d,%d,%d)",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), card_idx, slot_idx, slot_item.item_id);

	return true;
}

int Card::GetSatisfyMagicalPreciousCount(int req_color)
{
	int suit_count = 0;
	for (int card_idx = 0; card_idx < CARD_MAX_COUNT; ++card_idx)
	{
		bool is_complete = true;
		for (int slot_idx = 0; slot_idx < SLOT_PER_CARD; ++slot_idx)
		{
			if (0 == m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx].item_id)
			{
				is_complete = false;
				break;
			}

			int color = CARD_COLOR_INVALID + 1;
			if (!LOGIC_CONFIG->GetCardConfig().IsActiveSlotItem(card_idx, slot_idx, &color, m_role->GetProf(),
				m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx].item_id))
			{
				is_complete = false;
				break;
			}

			if (color < req_color)
			{
				is_complete = false;
				break;
			}
		}

		if (is_complete)
		{
			++suit_count;
		}
	}

	return suit_count;
}

void Card::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		{
			// 卡牌属性
			for (int card_idx = 0; card_idx < CARD_MAX_COUNT; ++card_idx)
			{
				for (int slot_idx = 0; slot_idx < SLOT_PER_CARD; ++slot_idx)
				{
					if (0 == m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx].item_id)
					{
						continue;
					}
					int color = CARD_COLOR_INVALID + 1;
					if (!LOGIC_CONFIG->GetCardConfig().IsActiveSlotItem(card_idx, slot_idx, &color, m_role->GetProf(), 
						m_param.slot_item_list[card_idx * SLOT_PER_CARD + slot_idx].item_id))
					{
						continue;
					}
					const CardBaseConfig *card_base_cfg = LOGIC_CONFIG->GetCardConfig().GetOneCardBaseConfig(card_idx, slot_idx, color);
					if (nullptr != card_base_cfg)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += card_base_cfg->maxhp;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += card_base_cfg->gongji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += card_base_cfg->fangyu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += card_base_cfg->mingzhong;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += card_base_cfg->shanbi;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += card_base_cfg->baoji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += card_base_cfg->jianren;
					}
				}
			}
		}

		{
			// 卡牌等级属性
			const CardLevelConfig *card_level_cfg = LOGIC_CONFIG->GetCardConfig().GetCardLevelConfigByLevel(m_param.card_level);
			if (nullptr != card_level_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += card_level_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += card_level_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += card_level_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += card_level_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += card_level_cfg->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += card_level_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += card_level_cfg->jianren;
			}
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_CARD, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

