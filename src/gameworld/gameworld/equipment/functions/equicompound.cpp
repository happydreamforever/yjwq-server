#include "servercommon/errornum.h"
#include "equipment/equipmentfunction.h"
#include "item/itempool.h"
#include "obj/character/role.h"
#include "gamelog.h"
#include "globalconfig/globalconfig.h"
#include "other/event/eventhandler.hpp"
#include "world.h"
#include "servercommon/string/gameworldstr.h"
#include "equipment/equipmentmanager.h"
#include "other/sublock/sublock.hpp"
#include "servercommon/noticenum.h"

// 装备合成
bool EquipFunction::EquipCompound(Role *role, int equip_index)
{
	if (NULL == role || equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX)
	{
		return false;
	}

	if (role->GetSublock()->CheckHasLock() || role->GetKnapsack()->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}
	
	ItemGridData equip_data;
	if (!role->GetEquipmentManager()->GetEquipmentGridData(equip_index, &equip_data) || equip_data.item_id <= 0)
	{
		return false;
	}

	const ItemBase *equip_base = ITEMPOOL->GetItem(equip_data.item_id);
	if (NULL == equip_base || equip_base->GetItemType() != ItemBase::I_TYPE_EQUIPMENT)
	{
		return false;
	}

	EquipmentParam *equip_param = static_cast<EquipmentParam*>(equip_data.param);
	if (NULL == equip_param) return false;

	short xianpin_count = 0;
	for (int i = 0; i < ItemNamespace::MAX_XIANPIN_NUM; i++)
	{
		const EquipXianPinConfig *xianpin_cfg = GLOBALCONFIG->GetEquipConfig().GetXianPinEquipCfg(equip_param->xianpin_type_list[i]);
		if (NULL == xianpin_cfg)
		{
			equip_param->xianpin_type_list[i] = 0;
			continue;
		}

		xianpin_count++;
	}

	const EquipmentCompoundCfg *compound_cfg = GLOBALCONFIG->GetEquipConfig().GetEquipCompoundConfig(equip_data.item_id, xianpin_count);
	if (NULL == compound_cfg || compound_cfg->gain_item <= 0)
	{
		role->NoticeNum(errornum::EN_EQUI_COMPOUND_STUFF_ERROR);
		return false;
	}

	const ItemBase *compound_equip_base = ITEMPOOL->GetItem(compound_cfg->gain_item);
	if (NULL == compound_equip_base || compound_equip_base->GetItemType() != ItemBase::I_TYPE_EQUIPMENT)
	{
		return false;
	}

	if (role->GetLevel() < compound_equip_base->GetLimitLevel())
	{
		role->NoticeNum(errornum::EN_EQUI_COMPOUND_LEVEL_LIMIT);
		return false;
	}

	if (!role->IsProfSuitable((char)compound_equip_base->GetLimitProf()))
	{
		return false;
	}

	const Equipment *equipment = (const Equipment *)(equip_base);
	const Equipment *compound_equipment = (const Equipment *)(compound_equip_base);
	if (equipment->GetEquipType() != compound_equipment->GetEquipType())
	{
		return false;
	}

	if (!Equipment::IsMatchIndex(compound_equipment->GetEquipType(), equip_index))
	{
		return false;
	}

	if (!EquipFunction::CanCompound(equipment->GetEquipType()) || !EquipFunction::CanCompound(compound_equipment->GetEquipType()))
	{
		role->NoticeNum(errornum::EN_EQUI_COMPOUND_STUFF_ERROR);
		return false;
	}


	// 检查消耗
	g_consume_list.Reset();
	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	stuff_list[0].item_id = compound_cfg->stuff_item.item_id;
	stuff_list[0].num = compound_cfg->stuff_item.num;
	stuff_list[0].buyable = false;

	if (!ItemExtern::GetConsumeListByOrder(role, false, 1, stuff_list, &g_consume_list, true))
	{
		return false;
	}

	// 消耗
	if (g_consume_list.count <= 0 || !role->GetKnapsack()->ConsumeItemByIndexList(g_consume_list.count, g_consume_list.index_list, g_consume_list.num_list, "EquipCompound"))
	{
		return false;
	}

	char old_param_string[1024];
	const char *old_equip_param_string = EquipFunction::EquipParamDataClientString(role->GetUID(), compound_cfg->item_id, true, 0, equip_param);
	if (NULL != old_equip_param_string)
	{
		memcpy(old_param_string, old_equip_param_string, sizeof(old_param_string));
	}

	// 给与仙品属性
	const EquipXianPinConfig *add_xianpin_cfg = GLOBALCONFIG->GetEquipConfig().GetXianPinEquipCfg(compound_cfg->compound_xianpin);
	if (NULL != add_xianpin_cfg)
	{
		for (int i = 0;  i < ItemNamespace::MAX_XIANPIN_NUM; i++)
		{
			if (equip_param->xianpin_type_list[i] <= 0)
			{
				equip_param->xianpin_type_list[i] = add_xianpin_cfg->xianpin_type;
				break;
			}
		}
	}

	// 修改装备属性
	equip_data.item_id = compound_cfg->gain_item;
	equip_data.is_bind = true;
	role->GetEquipmentManager()->SetItemGridData(equip_index, equip_data);
	role->GetEquipmentManager()->NotifyStrengLevel(role);

	if (0 != compound_cfg->is_notice)
	{
		const char *new_equip_param_string = EquipFunction::EquipParamDataClientString(role->GetUID(), compound_cfg->gain_item, true, 0, equip_param);
		if (NULL != new_equip_param_string)
		{
			if (Equipment::I_COLOR_ORANGE == equip_base->GetColor())
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_equip_compound_1, role->GetUID(),
					role->GetName(), (int)role->GetCamp(), compound_cfg->item_id, old_param_string, compound_cfg->gain_item, new_equip_param_string);
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
			else
			{
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_equip_compound_2, role->GetUID(),
					role->GetName(), (int)role->GetCamp(), compound_cfg->item_id, old_param_string, compound_cfg->xianpin_count + 1, compound_cfg->gain_item, new_equip_param_string);
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	role->GetEquipmentManager()->RefreshPutOnInfo(static_cast<short>(equip_index), EquipmentManager::APPR_QUALITY);

	gamelog::g_log_equipment.printf(LL_INFO, "[EquipFunction::EquipCompound Succ][user[%s %d], old_equip_id[%d], new_equip_id[%d], add_xianpin_type:%d, stuff_id:%d stuff_count:%d",
		role->GetName(), role->GetUID(), equip_data.item_id, compound_cfg->gain_item, compound_cfg->compound_xianpin, compound_cfg->stuff_item.item_id, compound_cfg->stuff_item.num);

	return true;
}

/////////////////////////////////////////
// 合成必要条件：红色 同阶数 
// 无星----->合成一星
// 一星----->下一阶
////////////////////////////////////////
bool EquipFunction::RedColorEquipCompose(Role *role, short stuff_index_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM], short stuff_index_count, int target_equipment_index)
{
	if (nullptr == role || nullptr == stuff_index_list || stuff_index_count >= ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM)
	{
		return false;
	}

	Knapsack *knapsack = role->GetKnapsack();
	if (nullptr == knapsack || knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	int stuff_equipment_num = 0;
	const Equipment* equipment_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	int xianpin_num_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM] = { 0 };
	short consume_num_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM] = { 0 };

	static ItemGridData item_grid; item_grid.Reset();
	static ItemDataWrapper item_wrapper; item_wrapper.Reset();

	for (int i = 0; i < stuff_index_count && i < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++i)
	{
		if (!knapsack->GetItemGridData(stuff_index_list[i], &item_grid))
		{
			role->NoticeNum(errornum::EN_KNAPSACK_LOAD_ERROR);
			return false;
		}

		const ItemBase *item_base = ITEMPOOL->GetItem(item_grid.item_id);
		if (nullptr == item_base || ItemBase::I_TYPE_EQUIPMENT != item_base->GetItemType() || ItemBase::I_COLOR_RED != item_base->GetColor())
		{
			return false;
		}

		if (!item_grid.WrapTo(&item_wrapper))
		{
			return false;
		}

		for (int j = 0; j < ItemNamespace::MAX_XIANPIN_NUM; ++j)
		{
			if (item_wrapper.param_data.xianpin_type_list[j] > 0)
			{
				++xianpin_num_list[i];
			}
		}

		const Equipment *equipment = static_cast<const Equipment *>(item_base);	
		equipment_list[i] = equipment;
		++stuff_equipment_num;
	}

	if (stuff_equipment_num < 1)
	{
		return false;
	}

	// 只能零仙品和1仙品的同阶数红装进行合成
	if (xianpin_num_list[0] != 0 && xianpin_num_list[0] != 1)
	{
		return false;
	}

	consume_num_list[0] = 1;
	for (int i = 1; i < stuff_equipment_num && i < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++i)
	{
		if (equipment_list[i]->GetOrder() != equipment_list[0]->GetOrder())
		{
			role->NoticeNum(errornum::EN_EQUIP_RED_EQUIP_COMPOSE_ORDER_LIMIT);
			return false;
		}

		if (xianpin_num_list[i] != xianpin_num_list[0])
		{
			return false;
		}

		consume_num_list[i] = 1;
	}

	int gain_equipment_order = equipment_list[0]->GetOrder();
	if (xianpin_num_list[0] > 0)
	{
		++gain_equipment_order;
	}

	const RedColorEquipComposeCfg *compose_cfg = GLOBALCONFIG->GetEquipConfig().GetRedColorEquipmentComposeCfg(role->GetProf(), gain_equipment_order);
	if (nullptr == compose_cfg)
	{
		return false;
	}

	if (target_equipment_index < 0 || target_equipment_index >= Equipment::E_INDEX_MAX)
	{
		return false;
	}

	const ItemBase *gain_item_base = ITEMPOOL->GetItem(compose_cfg->equipment_list[target_equipment_index]);
	if (nullptr == gain_item_base || ItemBase::I_TYPE_EQUIPMENT != gain_item_base->GetItemType())
	{
		return false;
	}

	if (!knapsack->ConsumeItemByIndexList(stuff_index_count, stuff_index_list, consume_num_list, __FUNCTION__))
	{
		return false;
	}

	static ItemDataWrapper gain_item_wrapper; gain_item_wrapper.Reset();

	gain_item_wrapper.item_id = gain_item_base->GetItemId();
	gain_item_wrapper.num = 1;
	gain_item_wrapper.is_bind = 1;

	// 先消耗再放入肯定背包空间足够的
	int out_index = -1;
	knapsack->Put(gain_item_wrapper, PUT_REASON_RED_COLOR_EQUIPMENT_COMPOSE, &out_index);

	ItemGridData gain_grid;
	if (xianpin_num_list[0] <= 0&& knapsack->GetItemGridData(out_index, &gain_grid))
	{
		const int ONE_STAR_XIANPIN_TYPE = 58;			// 一星仙品属性类型

		EquipmentParam *equipment_param = (EquipmentParam *)gain_grid.param;
		equipment_param->xianpin_type_list[0] = ONE_STAR_XIANPIN_TYPE;
		
		knapsack->SetItemDirty(out_index);
	}

	role->NoticeNum(noticenum::NT_EQUIP_COMPOSE_SUCC);

	return true;
}

bool EquipFunction::OnColorEquipmentCompose(Role *role, int compose_equipment_id, short *stuff_knapsack_index_list, short stuff_count)
{
	if (NULL == role)
	{
		return false;
	}

	if (role->GetSublock()->CheckHasLock()) return false;

	Knapsack *knapsack = role->GetKnapsack();

	if (knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	if (!knapsack->HaveSpace())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return false;
	}

	const ColorEquipmentComposeCfg *compose_cfg = GLOBALCONFIG->GetEquipConfig().GetColorEquipmentComposeCfg(compose_equipment_id);
	if (NULL == compose_cfg)
	{
		role->NoticeNum(errornum::EN_EQUIP_FUNC_CANNOT_UPLEVEL);
		return false;
	}

	const ItemBase *compose_item_base = ITEMPOOL->GetItem(compose_cfg->compose_equipmenet_id);
	if (NULL == compose_item_base)
	{
		return false;
	}

	//检查
	if (compose_cfg->need_coin > 0 && !role->GetKnapsack()->GetMoney()->AllCoinMoreThan(compose_cfg->need_coin))
	{
		role->NoticeNum(errornum::EN_COIN_NOT_ENOUGH);
		return false;
	}

	if (stuff_count != compose_cfg->stuff_count)
	{
		return false;
	}

	// 由于消耗材料一样，如果客户端发同一个背包下标过来，检测会通过但消耗不会通过
	for (int i = 0; i < stuff_count && i < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++i)
	{
		for (int j = i + 1; j < stuff_count && j < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++j)
		{
			if (stuff_knapsack_index_list[i] == stuff_knapsack_index_list[j])
			{
				return false;
			}
		}
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	static ItemGridData item_grid_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	for (int i = 0; i < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++i)
	{
		item_grid_list[i].Reset();
	}

	for (int i = 0; i < stuff_count && i < compose_cfg->stuff_count && i < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM; ++i)
	{
		if (!knapsack->GetItemGridData(stuff_knapsack_index_list[i], &item_grid_list[i]))
		{
			return false;
		}
		
		const ItemBase *item_base = ITEMPOOL->GetItem(item_grid_list[i].item_id);
		if (NULL == item_base || ItemBase::I_TYPE_EQUIPMENT != item_base->GetItemType())
		{
			return false;
		}

		if (item_grid_list[i].item_id != compose_cfg->stuff_id_list[i] || item_grid_list[i].num < compose_cfg->stuff_num_list[i])
		{
			role->NoticeNum(errornum::EN_ITEM_FUNC_ITEM_COMPOSE_NOT_ENOUGH);
			return false;
		}

		consume_list.index_list[consume_list.count] = stuff_knapsack_index_list[i];
		consume_list.num_list[consume_list.count] = compose_cfg->stuff_num_list[i];
		++consume_list.count;
	}

	// 消耗
	if (!knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
	{
		return false;
	}

	if (compose_cfg->need_coin > 0 && !knapsack->GetMoney()->UseAllCoin(compose_cfg->need_coin, __FUNCTION__))
	{
		return false;
	}

	ItemConfigData give_item(compose_cfg->compose_equipmenet_id, false, 1);
	knapsack->Put(give_item, PUT_REASON_COLOR_EQUIPMENT_COMPOSE);

	role->NoticeNum(noticenum::NT_EQUIP_COMPOSE_SUCC);

	return true;
}