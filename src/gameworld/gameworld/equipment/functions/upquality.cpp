#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "servercommon/struct/itemlistparam.h"
#include "equipment/equipmentfunction.h"
#include "equipment/equipment.h"
#include "item/itempool.h"
#include "item/itemfunction.h"
#include "item/itemextern.hpp"
#include "obj/character/role.h"
#include "other/event/eventhandler.hpp"
#include "gamelog.h"
#include "globalconfig/globalconfig.h"
#include "globalconfig/equipconfig.h"
#include "protocal/msgother.h"
#include "engineadapter.h"
#include "world.h"
#include "servercommon/string/gameworldstr.h"

// 装备升品质
bool EquipFunction::EquipUpQuality(Role *role, bool is_puton, bool select_bind_first, short equip_index)
{
// 	if (NULL == role)
// 	{
// 		return false;
// 	}
// 
// 	if (role->GetSublock()->CheckHasLock()) return false;
// 
// 	Knapsack *knapsack = role->GetKnapsack();
// 	EquipmentManager *equip_mgr = role->GetEquipmentManager();
// 
// 	if (knapsack->IsLock())
// 	{
// 		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
// 		return false;
// 	}
// 
// 	ItemGridData equip_data;
// 	const Equipment *equip = NULL;
// 
// 	is_puton = true;
// 	EQUIP_FUNCTION_GET_EQUIP(is_puton, equip_index, equip_data, equip);
// 
// 	EquipmentParam *equip_param = (EquipmentParam *)equip_data.param;
// 
// 	const UpQualityConfig *up_quality_cfg = GLOBALCONFIG->GetEquipConfig().GetUpQualityCfg(equip->GetEquipType(), equip_param->order + 1);
// 	if (NULL == up_quality_cfg)
// 	{
// 		role->NoticeNum(errornum::EN_EQUIP_FUNC_CANNOT_UPQUALITY);
// 		return false;
// 	}
// 
// 	if (!EquipFunction::CanUpQuality(equip->GetEquipType()))
// 	{
// 		role->NoticeNum(errornum::EN_EQUIP_FUNC_CANNOT_UPQUALITY);
// 		return false;
// 	}
// 
// 	if (equip->GetLimitLevel() < up_quality_cfg->equip_level)
// 	{
// 		role->NoticeNum(errornum::EN_EQUIP_FUNC_CANNOT_UPQUALITY);
// 		return false;
// 	}
// 
// 	char old_quality = equip_param->order;
// 
// 	static ItemExtern::ItemConsumeList consume_list; 
// 	consume_list.Reset();
// 	Int64 bindcoin_cost = 0;
// 
// 	{
// 		// 获取可消耗的背包材料列表
// 
// 		bool nobind_first = true;
// 		if (select_bind_first)					// 手动选择了绑定优先
// 		{
// 			nobind_first = false;
// 		}
// 	
// 		short stuff_count = 0;
// 		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
// 		stuff_list[stuff_count].item_id = up_quality_cfg->stuff_id;
// 		stuff_list[stuff_count].num = up_quality_cfg->stuff_count;
// 		stuff_list[stuff_count].buyable = false;
// 		++ stuff_count;
// 
// 		if (!ItemExtern::GetConsumeListByOrder(role, nobind_first, stuff_count, stuff_list, &consume_list, true))
// 		{
// 			role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
// 			return false;
// 		}
// 	}
// 
// 	{
// 		// 检查金币
// 		Money *money = knapsack->GetMoney();
// 		if (up_quality_cfg->coin > 0 && !money->CoinBindMoreThan(up_quality_cfg->coin))
// 		{
// 			role->NoticeNum(errornum::EN_COIN_NOT_ENOUGH);
// 			return false;
// 		}
// 	}
// 
// 	{
// 		// 消耗物品
// 		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "UpQuality")) return false;
// 
// 		// 铜钱
// 		Money *money = knapsack->GetMoney();		
// 		if (up_quality_cfg->coin > 0 && !money->UseCoinBind(up_quality_cfg->coin, "UpQuality")) return false;
// 
// 		bindcoin_cost = up_quality_cfg->coin;
// 	}
// 
// 	equip_param->order += 1;
// 
// 	if (is_puton)
// 	{
// 		// 设置绑定
// 		if (consume_list.bind_item_num > 0)
// 		{
// 			equip_mgr->GridSetBind(equip_index, false);
// 		}
// 
// 		equip_mgr->SetEquipGridDirty(equip_index);
// 
// 		equip_mgr->RefreshPutOnInfo(equip_index, EquipmentManager::APPR_QUALITY);
// 
// 		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);	
// 	}
// 	else
// 	{
// 		// 设置绑定
// 		if (consume_list.bind_item_num > 0)
// 		{
// 			knapsack->GridSetBind(equip_index, false);
// 		}
// 		knapsack->SetItemDirty(equip_index);
// 	}
// 
// 	role->NoticeNum(noticenum::NT_EQUIP_UPQUALITY_SUCC);
// 
// 	gamelog::g_log_equipment.printf(LL_INFO,"[EquipFunction::EquipUpQuality Succ][user[%s %d] role_level[%d], [equip_name:%s equip_id:%d "
// 		"quality:%d new_quality:%d]",
// 		role->GetName(), UidToInt(role->GetUserId()), role->GetLevel(), equip->GetItemName(), (int)equip->GetItemId(), 
// 		(int)old_quality, (int)equip_param->order);
// 
// 	EventHandler::Instance().OnEquipUpQuality(role, is_puton, equip_param->order);
// 
// 	StonesOnPart stone_info;
// 	{
// 		if (is_puton)
// 		{
// 			stone_info = role->GetStoneManager()->GetStonePartByEquipIndex(equip_index);
// 		}
// 		else
// 		{
// 			stone_info = role->GetStoneManager()->GetStonePartByEquipType(equip->GetEquipType());
// 		}
// 	}

// 	const char *equip_param_string = EquipParamDataClientString(UidToInt(role->GetUserId()), equip->GetItemId(), true, equip_data.invalid_time, equip_param);
// 	if (NULL != equip_param_string)
// 	{
// 		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_equip_upquality,
// 			UidToInt(role->GetUserId()), role->GetName(), (int)role->GetCamp(), (int)equip_param->quality, (int)equip->GetItemId(), equip_param_string);
// 		if (length > 0)
// 		{
// 			if (equip_param->quality >= ItemBase::I_QUALITY_ORANGE)
// 			{
// 				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_AND_ROLL);
// 			}
// 			else if (equip_param->quality >= ItemBase::I_QUALITY_PURPLE)
// 			{
// 				// World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER);
// 			}
// 		}
// 	}

	return true;
}
