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
#include "world.h"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/servercommon.h"
#include <stdlib.h>

// 装备升级
bool EquipFunction::EquipUpLevel(Role *role, short equip_index1, short equip_index2, short equip_index3)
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
// 	if (!knapsack->HaveSpace())
// 	{
// 		role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
// 		return false;
// 	}
// 
// 	ItemGridData equip_data1;
// 	const Equipment *equip1 = NULL;
// 	ItemGridData equip_data2;
// 	const Equipment *equip2 = NULL;
// 	ItemGridData equip_data3;
// 	const Equipment *equip3 = NULL;
// 
// 	EQUIP_FUNCTION_GET_EQUIP(false, equip_index1, equip_data1, equip1);
// 	EQUIP_FUNCTION_GET_EQUIP(false, equip_index2, equip_data2, equip2);
// 	EQUIP_FUNCTION_GET_EQUIP(false, equip_index3, equip_data3, equip3);
// 
// 	EquipmentParam *equip_param1 = (EquipmentParam *)equip_data1.param;
// 	EquipmentParam *equip_param2 = (EquipmentParam *)equip_data2.param;
// 	EquipmentParam *equip_param3 = (EquipmentParam *)equip_data3.param;
// 
// 	if (equip1->GetEquipType() == Equipment::E_TYPE_GOUYU || equip2->GetEquipType() == Equipment::E_TYPE_GOUYU ||
// 		equip3->GetEquipType() == Equipment::E_TYPE_GOUYU)
// 	{
// 		role->NoticeNum(errornum::EN_EQUIP_GOUYU_NOT_SUPPORT);
// 		return false;
// 	}
// 
// 	if (equip_data1.item_id != equip_data2.item_id || equip_data1.item_id != equip_data3.item_id)
// 	{
// 		role->NoticeNum(errornum::EN_ITEM_FUNC_ITEM_UPLEVEL_NOT_ENOUGH);
// 		return false;
// 	}
// 
// 	const UpLevelConfig * uplevel_config = GLOBALCONFIG->GetEquipConfig().GetUpLevelCfg(equip_data1.item_id);
// 	if (NULL == uplevel_config)
// 	{
// 		role->NoticeNum(errornum::EN_EQUIP_FUNC_CANNOT_UPLEVEL);
// 		return false;
// 	}
// 
// 	//检查女娲石
// 	{
// 		if (role->GetNvWaShi() < uplevel_config->m_nv_wa_shi)
// 		{
// 			role->NoticeNum(errornum::EN_NV_WA_SHI_NOT_ENOUGH);
// 			return false;
// 		}
// 	}
// 
// 	ItemID item_id1 = equip_data1.item_id;
// 	ItemID item_id2 = equip_data2.item_id;
// 	ItemID item_id3 = equip_data3.item_id;
// 
// 	//计算最终获得物品的各个属性值
// 	bool is_bind_new_equip = equip_data1.is_bind || equip_data2.is_bind || equip_data3.is_bind;
// 	int max_invalid_time = std::max(std::max(equip_data1.invalid_time, equip_data2.invalid_time), equip_data3.invalid_time);
// 
// 	char max_strengthen_level = std::max(std::max(equip_param1->strengthen_level, equip_param2->strengthen_level), equip_param3->strengthen_level);
// 	char max_star_level = std::max(std::max(equip_param1->star_level, equip_param2->star_level), equip_param3->star_level);
// 	char max_fuling_level = std::max(std::max(equip_param1->fuling_level, equip_param2->fuling_level), equip_param3->fuling_level);
// 	char max_shen_level = std::max(std::max(equip_param1->shen_level, equip_param2->shen_level), equip_param3->shen_level);
// 	char max_has_lucky = std::max(std::max(equip_param1->has_lucky, equip_param2->has_lucky), equip_param3->has_lucky);
// 	
// 	static int xianpin_type_list[ItemNamespace::MAX_XIANPIN_NUM] = {0};
// 	UNSTD_STATIC_CHECK(sizeof(xianpin_type_list) == sizeof(equip_param1->xianpin_type_list));
// 	memcpy(xianpin_type_list, equip_param1->xianpin_type_list, sizeof(xianpin_type_list));
// 
// 	// 消耗
// 	{
// 		short index_list[3] = {equip_index1, equip_index2, equip_index3};
// 		short num_list[3] = {1, 1, 1};
// 		if (!knapsack->ConsumeItemByIndexList(3, index_list, num_list, "UplevelCost", true)) return false;
// 		
// 		int cost_nv_wa_shi = (int)abs(uplevel_config->m_nv_wa_shi) * -1;
// 		if (uplevel_config->m_nv_wa_shi > 0 && !role->AddNvWaShi(cost_nv_wa_shi, "UplevelCost")) return false;
// 	}
// 
// 	//成功
// 	{
// 		EquipmentParam *equip_param = new EquipmentParam();
// 		equip_param->strengthen_level = max_strengthen_level;
// 		equip_param->star_level = max_star_level;
// 		equip_param->fuling_level = max_fuling_level;
// 		equip_param->shen_level = max_shen_level;
// 		equip_param->has_lucky = max_has_lucky;
// 
// 		UNSTD_STATIC_CHECK(sizeof(xianpin_type_list) == sizeof(equip_param->xianpin_type_list));
// 		memcpy(equip_param->xianpin_type_list, xianpin_type_list, sizeof(equip_param->xianpin_type_list));
// 
// 		ItemDataWrapper item_wrapper(uplevel_config->m_new_equip_id, 1, is_bind_new_equip, 
// 			equip_param, max_invalid_time, 0);
// 		if (!knapsack->Put(item_wrapper, PUT_REASON_NO_NOTICE)) return false;
// 
// 		role->NoticeNum(noticenum::NT_EQUIP_UPLEVEL_SUCC);
// 	}
// 
// 	gamelog::g_log_equipment.printf(LL_INFO, "[EquipFunction::EquipUpLevel Succ][user[%s %d] role_level[%d], [equip_id1:%d equip_id2:%d equip_id3:%d"
// 		"new_equip_id:%d cost_nvwashi:%d]",
// 		role->GetName(), UidToInt(role->GetUserId()), role->GetLevel(), (int)item_id1, (int)item_id2, (int)item_id3, 
// 		item_id1, (int)uplevel_config->m_nv_wa_shi);
// 
// 	EventHandler::Instance().OnEquipUpLevel(role);

	return true;
}


