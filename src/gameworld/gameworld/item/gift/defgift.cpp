#include "defgift.hpp"
#include "servercommon/errornum.h"
#include "globalconfig/globalconfig.h"
#include "item/itempool.h"
#include "obj/character/role.h"
#include "world.h"
#include "servercommon/jinglingdef.hpp"
#include "equipment/equipmentmanager.h"
#include "item/itemextern.hpp"

DefGift::DefGift() : GiftItem(GIFT_TYPE_DEF), m_need_gold(0)
{

}

DefGift::~DefGift()
{

}

int DefGift::Use(Role *role, const ItemGridData &item_data, short &num, short equip_index) const
{
	if (m_item_num > GIFT_ITEM_MAX_NUM) return -1;

	if (m_need_gold > 0)
	{
		if (!role->GetKnapsack()->GetMoney()->GoldMoreThan(m_need_gold * num))
		{
			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return -100;
		}
	}

	int index_count = 0;
	static ItemConfigData item_cfg_list[ItemNamespace::MAX_KNAPSACK_GRID_NUM];

	for (int i = 0; i < m_item_num; ++i)
	{
		if (m_is_check_prof)
		{
			const ItemBase *item = ITEMPOOL->GetItem(m_gift_item_list[i].item_id);
			if (NULL == item || !role->IsProfSuitable((char)item->GetLimitProf())) continue;
		}

		for (int k = 0; k < num; ++k)
		{
			if (!ItemExtern::PutInItemConfigList(ItemNamespace::MAX_KNAPSACK_GRID_NUM, item_cfg_list, &index_count, 
				m_gift_item_list[i].item_id, m_gift_item_list[i].num, item_data.is_bind || m_gift_item_list[i].is_bind))
			{
				role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
				return -1;
			}
		}
	}

	if (!role->GetKnapsack()->CheckEmptyGridNoLessThan(index_count))
	{
		role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return -2;
	}

	if (index_count > 0)
	{
		int static out_index_list[ItemNamespace::MAX_KNAPSACK_GRID_NUM];
		memset(out_index_list, -1 , sizeof(out_index_list));

		if (!role->GetKnapsack()->PutList(index_count, item_cfg_list, PUT_REASON_GIFT, out_index_list)) return -3;

		//为装备类加固定属性
		{
			for (int i = 0; i < index_count && i < ItemNamespace::MAX_KNAPSACK_GRID_NUM; ++ i)
			{
				if (out_index_list[i] >= 0)
				{
					ItemGridData item_grid_data;
					if (role->GetKnapsack()->GetItemGridData(out_index_list[i], &item_grid_data) && 
						EquipmentManager::GetFixSpecialAttr(&item_grid_data, Equipment::EQUIPMENT_FIX_GETWAY_DEFAULT_GIFT, item_data.item_id))
					{
						role->GetKnapsack()->SetItemDirty(out_index_list[i]);
					}
				}
			}
		}
	}

	role->GetKnapsack()->GetMoney()->Add(m_gold * num, m_gold_bind * num, 0, m_coin_bind * num, "DefGift");

	if (m_need_gold > 0)
	{
		role->GetKnapsack()->GetMoney()->UseGold(m_need_gold * num, "OpenGift");
	}

	return 0;
}

ItemConfigData * DefGift::GetGiftItemItem(int index)
{
	if (index < 0 || index >= GIFT_ITEM_MAX_NUM) return NULL;

	return &m_gift_item_list[index];
}