#include "equipment/equipmentfunction.h"
#include "equipment/equipment.h"
#include "obj/character/role.h"
#include "item/knapsack.h"
#include "item/itempool.h"

const char * EquipFunction::EquipParamDataClientString(int role_id, ItemID equip_id, bool is_bind, UInt32 invalid_time, const EquipmentParam *equip_param)
{
	static char equip_param_string[1024] = {0};
	memset(equip_param_string, 0, sizeof(equip_param_string));

	if (NULL == equip_param)
	{
		SNPRINTF(equip_param_string, sizeof(equip_param_string), "");
	}
	else
	{
		UNSTD_STATIC_CHECK(ItemNamespace::MAX_XIANPIN_NUM >= 6);

		SNPRINTF(equip_param_string, sizeof(equip_param_string), 
			"%d:%d:%d:%d:"
			"%d:%d:%d:"
			"%d:%d:%d:%d:%d:%d",
			(int)equip_id, (int)equip_param->strengthen_level, (int)equip_param->quality, (int)equip_param->shen_level,
			(int)equip_param->fuling_level, (int)equip_param->has_lucky, (int)equip_param->star_level,
			(int)equip_param->xianpin_type_list[0], (int)equip_param->xianpin_type_list[1], (int)equip_param->xianpin_type_list[2], (int)equip_param->xianpin_type_list[3], (int)equip_param->xianpin_type_list[4], (int)equip_param->xianpin_type_list[5]);
	}

	return equip_param_string;
}

bool EquipFunction::CanStrength(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanUpQuality(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanUpStar(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanUpLevel(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanInherit(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanShenOP(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanFuling(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanCompound(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanUpEternity(int equiptype)
{
	return equiptype != Equipment::E_INDEX_GOUYU_LEFT && equiptype != Equipment::E_TYPE_GOUYU_RIGHT;
}

bool EquipFunction::CanRefine(int equiptype)
{
	return true;
}

bool EquipFunction::CanUplevelLianhun(int equip_type)
{
	return equip_type != Equipment::E_INDEX_GOUYU_LEFT && equip_type != Equipment::E_TYPE_GOUYU_RIGHT;
}