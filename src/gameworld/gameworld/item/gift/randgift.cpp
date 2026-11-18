#include "randgift.hpp"
#include "servercommon/errornum.h"
#include "item/itempool.h"
#include "item/knapsack.h"
#include "obj/character/role.h"
#include "world.h"
#include "servercommon/string/gameworldstr.h"
#include "item/itemextern.hpp"
#include "equipment/equipmentmanager.h"

RandGift::RandGift() : GiftItem(GIFT_TYPE_RAND), m_rand_num(0), m_sum_rate(0), m_boardcast_string_id(0), m_need_gold(0)
{
	memset(m_item_rate_list, 0, sizeof(m_item_rate_list));
	memset(m_boardcast_item_list, 0, sizeof(m_boardcast_item_list));
}

RandGift::~RandGift()
{

}

int RandGift::Use(Role *role, const ItemGridData &item_data, short &num, short equip_index) const
{
	int index_count = 0;
	static ItemConfigData item_cfg_list[ItemNamespace::MAX_KNAPSACK_GRID_NUM];

	if (m_need_gold > 0)
	{
		if (!role->GetKnapsack()->GetMoney()->GoldMoreThan(m_need_gold * num))
		{
			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return -100;
		}
	}

	for (int i = 0; i < num; ++i)
	{
		if (!this->GetRandGiftItemList(role, item_data.is_bind, ItemNamespace::MAX_KNAPSACK_GRID_NUM, item_cfg_list, &index_count))
		{
			role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return -1;
		}
	}

	if (!role->GetKnapsack()->CheckEmptyGridNoLessThan(index_count))
	{
		role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return -2;
	}

	static int out_index_list[ItemNamespace::MAX_KNAPSACK_GRID_NUM];
	memset(out_index_list, -1, sizeof(out_index_list));

	if (index_count > 0 && !role->GetKnapsack()->PutList(index_count, item_cfg_list, PUT_REASON_GIFT, out_index_list)) return -3;

	if (m_boardcast_string_id > 0 && m_boardcast_string_id < OPEN_RANDGIFT_BROADCAST_ID_MAX_NUM)
	{
		for (int k = 0; k < RAND_GIFT_BROADCAST_ITEM_NUM; ++k)
		{
			for (int i = 0; i < index_count; ++i)
			{
				if (item_cfg_list[i].item_id == m_boardcast_item_list[k])
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_open_randgift[m_boardcast_string_id],
						UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), (int)m_item_id, (int)m_boardcast_item_list[k]);
					if (length > 0)
					{
						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
					}

					break;
				}
			}
		}
	}

	//为装备类加固定属性
	{
		for (int i = 0; i < index_count && i < ItemNamespace::MAX_KNAPSACK_GRID_NUM; ++i)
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

	role->GetKnapsack()->GetMoney()->Add(m_gold * num, m_gold_bind * num, 0, m_coin_bind * num, "RandGift");

	if (m_need_gold > 0)
	{
		role->GetKnapsack()->GetMoney()->UseGold(m_need_gold * num, "OpenRandGift");
	}

	return 0;
}

bool RandGift::GetRandGiftItemList(Role *role, bool is_bind, int list_num, ItemConfigData *config_list, int *index_count) const
{
	if (NULL == config_list || m_item_num > GIFT_ITEM_MAX_NUM || m_rand_num > GIFT_ITEM_MAX_NUM) return false;

	static short temp_rate_list[GIFT_ITEM_MAX_NUM] = {0};
	memcpy(temp_rate_list, m_item_rate_list, sizeof(temp_rate_list));

	int sum_rate = m_sum_rate;

	if (m_is_check_prof)
	{
		for (int i = 0; i < m_item_num; ++i)
		{
			const ItemBase *item = ITEMPOOL->GetItem(m_gift_item_list[i].item_id);
			if (NULL == item) return false;

			if (!role->IsProfSuitable((char)item->GetLimitProf()))
			{
				sum_rate -= temp_rate_list[i];
				temp_rate_list[i] = 0;
			}
		}
	}

	for (int i = 0; i < m_rand_num; ++i)
	{
		if (sum_rate <= 0) return false;
		int rand_int = rand() % sum_rate;

		for (int k = 0; k < m_item_num; ++k)
		{
			if (rand_int < temp_rate_list[k])
			{
				if (!ItemExtern::PutInItemConfigList(list_num, config_list, index_count, 
					m_gift_item_list[k].item_id, m_gift_item_list[k].num, is_bind || m_gift_item_list[k].is_bind)) return false;

				sum_rate -= temp_rate_list[k];
				temp_rate_list[k] = 0;
				break;
			}

			rand_int -= temp_rate_list[k];
		}
	}

	return true;
}


