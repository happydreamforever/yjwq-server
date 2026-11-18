#include "equipment/equipmentfunction.h"
#include "gameworld/obj/character/role.h"
#include "gameworld/item/knapsack.h"
#include "gameworld/item/itemgriddata.h"
#include "gameworld/item/itemextern.hpp"
#include "servercommon/errornum.h"
#include "gameworld/other/sublock/sublock.hpp"
#include "gameworld/equipment/equipmentmanager.h"
#include "gameworld/equipment/equipment.h"
#include "gameworld/globalconfig/globalconfig.h"
#include "gameworld/globalconfig/equipconfig.h"
#include "gameworld/other/event/eventhandler.hpp"
#include "gameworld/protocal/msgrole.h"
#include "servercommon/string/gameworldstr.h"
#include "gameworld/world.h"

bool EquipFunction::OnEquipUpLevelLianhun(Role *role, int equip_index, bool is_auto_buy)
{
	if (NULL == role) return false;

	if (role->GetSublock()->CheckHasLock()) return false;

	Knapsack *knapsack = role->GetKnapsack();
	if (knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	EquipmentManager *equip_mgr = role->GetEquipmentManager();
	if (equip_mgr == NULL) return false;

	//ItemGridData equip_data;
	//const Equipment *equipment = NULL;

	//EQUIP_FUNCTION_GET_EQUIP(true, equip_index, equip_data, equipment);

	//if (NULL == equipment) 
	//{
	//	return false; 
	//}

	int old_lianhun_level = equip_mgr->GetEquipGirdLianhunLevel(equip_index);

	const EquipmentLianhunCfg *lianhun_cfg = GLOBALCONFIG->GetEquipConfig().GetEquipmentLianhunCfg(equip_index, old_lianhun_level);
	const EquipmentLianhunCfg *next_lianhun_cfg = GLOBALCONFIG->GetEquipConfig().GetEquipmentLianhunCfg(equip_index, old_lianhun_level + 1);

	if (NULL == lianhun_cfg || NULL == next_lianhun_cfg)
	{
		role->NoticeNum(errornum::EN_EQUIP_FUNC_ETERNITY_LEVEL_MAX);
		return false;
	}

	//if (next_lianhun_cfg->need_equipment_order > equipment->GetOrder())
	//{
	//	role->NoticeNum(errornum::EN_EQUIP_FUNC_ETERNITY_EQUIP_LEVEL_LIMIT);
	//	return false;
	//}

	//if (!EquipFunction::CanUplevelLianhun(equipment->GetEquipType()))
	//{
	//	return false;
	//}

	g_consume_list.Reset();

	{
		int stuff_count = 0;
		// 材料1
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = lianhun_cfg->stuff_id;
		stuff_list[stuff_count].num = lianhun_cfg->stuff_count;
		stuff_list[stuff_count].buyable = is_auto_buy ? true : false;
		++stuff_count;

		// 材料2
		if (lianhun_cfg->stuff_2_id > 0 && lianhun_cfg->stuff_2_num > 0 && stuff_count < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM)
		{
			stuff_list[stuff_count].item_id = lianhun_cfg->stuff_2_id;
			stuff_list[stuff_count].num = lianhun_cfg->stuff_2_num;
			stuff_list[stuff_count].buyable = is_auto_buy;
			++stuff_count;
		}

		if (!ItemExtern::GetConsumeListByOrder(role, false, stuff_count, stuff_list, &g_consume_list, true))
		{
			return false;
		}

		// 元宝
		if (g_consume_list.need_gold_num > 0 && !knapsack->GetMoney()->AllGoldMoreThan(g_consume_list.need_gold_num))
		{
			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
	}

	{
		// 物品
		if (g_consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(g_consume_list.count, g_consume_list.index_list, g_consume_list.num_list, __FUNCTION__))
		{
			return false;
		}

		// 元宝
		if (g_consume_list.need_gold_num > 0)
		{
			if (!knapsack->GetMoney()->UseAllGold(g_consume_list.need_gold_num, __FUNCTION__)) return false;

			EventHandler::Instance().OnShopBuyItem(role, g_consume_list.buy_count, g_consume_list.buy_list, g_consume_list.need_gold_num, 0);
		}
	}

	const short old_min_lianhun_level = equip_mgr->GetMinLianhunLevel();

	equip_mgr->AddEquipGridLianhunLevel(equip_index, 1);
	equip_mgr->RefreshPutOnInfo(equip_index, EquipmentManager::APPR_LIANHUN);

	const short new_min_lianhun_level = equip_mgr->GetMinLianhunLevel();

	if (new_min_lianhun_level > old_min_lianhun_level)
	{
		equip_mgr->UseLianhunSuitLevel(new_min_lianhun_level);
		role->RefreshApperance(true);

		const EquipmentLianhunSuitCfg *suit_cfg = GLOBALCONFIG->GetEquipConfig().GetEquipmentLianhunSuitCfg(new_min_lianhun_level);
		if (NULL != suit_cfg && suit_cfg->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_lianhun_suit_uplevel, UidToInt(role->GetUserId()),
				role->GetName(), (int)role->GetCamp(), (int)new_min_lianhun_level);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);

	equip_mgr->SendEquipmentGridInfoToRole();
	role->SendOperateResult(Protocol::SCOperateResult::OP_EQUIPMENT_LIANHUN_UPLEVEL, 1);

	if (next_lianhun_cfg->is_broadcast)
	{
		//EquipmentParam equip_param = *(EquipmentParam *)equip_data.param;
		//const char *equip_param_string = EquipFunction::EquipParamDataClientString(UidToInt(role->GetUserId()), equip_data.item_id, true, 0, &equip_param);
		//if (NULL != equip_param_string)
		//{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_lianhun_uplevel, UidToInt(role->GetUserId()),
				role->GetName(), (int)role->GetCamp(), equip_index, old_lianhun_level, equip_index, (int)equip_mgr->GetEquipGirdLianhunLevel(equip_index));
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		//}
	}

	return true;
}
