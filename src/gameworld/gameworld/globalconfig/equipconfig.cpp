#include <memory.h>
#include <stdlib.h>
#include "equipconfig.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "obj/character/attribute.hpp"
#include "gameworld/checkresourcecenter.hpp"
#include "gameworld/skill/skillpool.hpp"
#include "item/itemgriddata.h"
#include "equipment/equipment.h"
#include "monster/monsterpool.h"
#include <string>
#include <set>

EquipConfig::EquipConfig() : m_strength_totallvl_cfg_count(0), m_stone_totallvl_cfg_count(0), m_xianpin_cfg_total_num(0), m_color_equipment_compose_cfg_count(0)
{
	memset(m_gongji_xianpin_total_weight, 0 , sizeof(m_gongji_xianpin_total_weight));
	memset(m_fangyu_xianpin_taotal_weight, 0, sizeof(m_fangyu_xianpin_taotal_weight));
	memset(m_xianpin_order_add_cfg_list, 0, sizeof(m_xianpin_order_add_cfg_list));
}

EquipConfig::~EquipConfig()
{
}

bool EquipConfig::Init(const std::string& configname, std::string* err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load Equipment Global Config Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();

	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		// 其他配置
		TiXmlElement *strength_base_element = RootElement->FirstChildElement("other");
		if (NULL == strength_base_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = InitOtherCfg(strength_base_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 强化基本配置
		TiXmlElement *strength_base_element = RootElement->FirstChildElement("strength_base");
		if (NULL == strength_base_element)
		{
			*err = configname + ": no [strength_base].";
			return false;
		}

		iRet = InitStrengthBaseCfg(strength_base_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitStrengthBaseCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 强化最小等级加成配置
		TiXmlElement *strength_minlevel_element = RootElement->FirstChildElement("strength_minlevel_reward");
		if (NULL == strength_minlevel_element)
		{
			*err = configname + ": no [strength_minlevel_reward].";
			return false;
		}

		iRet = InitStrengthTotallvlCfg(strength_minlevel_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitStrengthMinlvlCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 升星配置
	{
		// 强化最小等级加成配置
		TiXmlElement *up_star_element = RootElement->FirstChildElement("up_star");
		if (NULL == up_star_element)
		{
			*err = configname + ": no [up_star].";
			return false;
		}
	
		iRet = InitUpStarCfg(up_star_element);
		if(iRet)
		{
			sprintf(errinfo,"%s: InitUpStarCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 全身升星配置
		TiXmlElement *all_up_star_element = RootElement->FirstChildElement("total_upstar");
		if (NULL == all_up_star_element)
		{
			*err = configname + ": no [total_upstar].";
			return false;
		}

		iRet = InitUpStarTotalCfg(all_up_star_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitUpStarTotalCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

// 	{
// 		// 提升品质配置
// 		TiXmlElement *up_quality_element = RootElement->FirstChildElement("up_quality");
// 		if (NULL == up_quality_element)
// 		{
// 			*err = configname + ": no [up_quality].";
// 			return false;
// 		}
// 
// 		iRet = InitUpQualityCfg(up_quality_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitUpQualityCfg failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	{
		// 神铸配置
		TiXmlElement *shen_op_element = RootElement->FirstChildElement("shen_op");
		if (NULL == shen_op_element)
		{
			*err = configname + ": no [shen_op].";
			return false;
		}

		iRet = InitShenOpCfg(shen_op_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitShenopCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 全身神铸配置
		TiXmlElement *all_shen_op_element = RootElement->FirstChildElement("all_shen_op");
		if (NULL == all_shen_op_element)
		{
			*err = configname + ": no [all_shen_op].";
			return false;
		}

		iRet = InitShenOpTotalCfg(all_shen_op_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitShenOpTotalCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}
	
// 	{
// 		// 升级配置
// 		TiXmlElement *uplevel_element = RootElement->FirstChildElement("uplevel");
// 		if (NULL == uplevel_element)
// 		{
// 			*err = configname + ": no [uplevel].";
// 			return false;
// 		}
// 
// 		iRet = InitUpLevelCfg(uplevel_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitUpLevelCfg failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	//传承配置
// 	{
// 		TiXmlElement *inherit_element = RootElement->FirstChildElement("inherit");
// 		if (NULL == inherit_element)
// 		{
// 			*err = configname + ": no [inherit].";
// 			return false;
// 		}
// 
// 		iRet = InitInheritCfg(inherit_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitInherit failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	{
		// 宝石
		TiXmlElement *stone_element = RootElement->FirstChildElement("stone");
		if (NULL == stone_element)
		{
			*err = configname + ": no [stone].";
			return false;
		}

		iRet = InitStoneBaseCfg(stone_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitStoneBaseCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *elem = RootElement->FirstChildElement("stone_open_limit");
		if (NULL == elem)
		{
			*err = configname + ": no [stone_open_limit].";
			return false;
		}

		iRet = InitStoneGridOpenLimit(elem);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitStoneOpenLimit failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 宝石额外
		TiXmlElement *stone_ex_element = RootElement->FirstChildElement("stone_ex_add");
		if (NULL == stone_ex_element)
		{
			*err = configname + ": no [stone_ex_add].";
			return false;
		}

		iRet = InitStoneExAddCfg(stone_ex_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitStoneExAddCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

// 	{
// 		// 装备附灵
// 		TiXmlElement *equip_fuling_element = RootElement->FirstChildElement("equip_fuling");
// 		if (NULL == equip_fuling_element)
// 		{
// 			*err = configname + ": no [equip_fuling].";
// 			return false;
// 		}
// 
// 		iRet = InitFulingCfg(equip_fuling_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitFulingCfg failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

// 	{
// 		// 装备附魔
// 		TiXmlElement *equip_fumo_element = RootElement->FirstChildElement("equip_fumo");
// 		if (NULL == equip_fumo_element)
// 		{
// 			*err = configname + ": no [equip_fumo].";
// 			return false;
// 		}
// 
// 		iRet = InitFumoCfg(equip_fumo_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitFumoCfg failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

// 	{
// 		// 跨服装备
// 		TiXmlElement *cross_equip_element = RootElement->FirstChildElement("cross_equip");
// 		if (NULL == cross_equip_element)
// 		{
// 			*err = configname + ": no [cross_equip].";
// 			return false;
// 		}
// 
// 		iRet = InitCrossEquip(cross_equip_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitCrossEquip failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	{
		// 仙品属性数量
		TiXmlElement *xianpin_element = RootElement->FirstChildElement("xianpin_count");
		if (NULL == xianpin_element)
		{
			*err = configname + ": no [xianpin_count].";
			return false;
		}

		iRet = InitXianPinCountCfg(xianpin_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitXianPinCountCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 仙品属性, 仙品属性列表初始化必须在固定仙品前，顺序不能乱
		TiXmlElement *xianpin_element = RootElement->FirstChildElement("xianpin");
		if (NULL == xianpin_element)
		{
			*err = configname + ": no [xianpin].";
			return false;
		}

		iRet = InitXianPinCfg(xianpin_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitXianPin failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 固定仙品配置
		TiXmlElement *xianpin_element = RootElement->FirstChildElement("xianpin_fix");
		if (NULL == xianpin_element)
		{
			*err = configname + ": no [xianpin_fix].";
			return false;
		}

		iRet = InitXianPinFixCfg(xianpin_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitXianPinFixCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 仙品阶数属性加成
		TiXmlElement *xianpin_element = RootElement->FirstChildElement("xianpin_order_add");
		if (NULL == xianpin_element)
		{
			*err = configname + ": no [xianpin_order_add].";
			return false;
		}

		iRet = InitXianPinOrderAddCfg(xianpin_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitXianPinOrderAdd failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}


	{
		// 掉落仙品配置
		TiXmlElement *xianpin_element = RootElement->FirstChildElement("xianpin_drop");
		if (NULL == xianpin_element)
		{
			*err = configname + ": no [xianpin_drop].";
			return false;
		}

		iRet = InitXianPinDropCfg(xianpin_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitXianPinDropCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 装备合成配置
		TiXmlElement *element = RootElement->FirstChildElement("equiment_compound_cfg");
		if (NULL == element)
		{
			*err = configname + ": no [equiment_compound_cfg].";
			return false;
		}

		iRet = InitEquipmentCompoundCfg(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEquipmentCompound failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 永恒装备
		TiXmlElement *element = RootElement->FirstChildElement("eternity_equip");
		if (NULL == element)
		{
			*err = configname + ": no [eternity_equip].";
			return false;
		}

		iRet = InitEternityCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitEternityCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 永恒套装
		TiXmlElement *element = RootElement->FirstChildElement("eternity_suit");
		if (NULL == element)
		{
			*err = configname + ": no [eternity_suit].";
			return false;
		}

		iRet = InitEternitySuitCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitEternitySuitCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 彩装合成
		//TiXmlElement *element = RootElement->FirstChildElement("color_equipment_compose");
		//if (NULL == element)
		//{
		//	*err = configname + ": no [color_equipment_compose].";
		//	return false;
		//}

		//iRet = InitColorEquipmentComposeCfg(element);
		//if (iRet)
		//{
		//	sprintf(errinfo, "%s: InitColorEquipmentComposeCfg failed %d", configname.c_str(), iRet);
		//	*err = errinfo;
		//	return false;
		//}
	}

// 	{
// 		// 装备技能
// 		TiXmlElement *equip_skill_element = RootElement->FirstChildElement("equip_skill");
// 		if (NULL == equip_skill_element)
// 		{
// 			*err = configname + ": no [equip_skill].";
// 			return false;
// 		}
// 
// 		iRet = InitEquipSkillCfg(equip_skill_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitEquipSkillCfg failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

// 	{
// 		// 装备成长
// 		TiXmlElement *equip_grow_up_element = RootElement->FirstChildElement("equip_grow_up");
// 		if (NULL == equip_grow_up_element)
// 		{
// 			*err = configname + ": no [equip_grow_up].";
// 			return false;
// 		}
// 
// 		iRet = InitEquipGrowUpConfig(equip_grow_up_element);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitEquipGrowUpConfig failed %d", configname.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	{
		// 装备炼魂
		TiXmlElement *element = RootElement->FirstChildElement("equipment_lianhun");
		if (NULL == element)
		{
			*err = configname + ": no [equipment_lianhun].";
			return false;
		}

		iRet = InitEquipmentLianhunCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitEquipmentLianhunCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 炼魂套装套装
		TiXmlElement *element = RootElement->FirstChildElement("equipment_lianhun_suit");
		if (NULL == element)
		{
			*err = configname + ": no [equipment_lianhun_suit].";
			return false;
		}

		iRet = InitEquipmentLianhunSuitCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitEquipmentLianhunSuitCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 红装合成
		TiXmlElement *element = RootElement->FirstChildElement("red_color_equip_compose");
		if (NULL == element)
		{
			*err = configname + ": no [red_color_equip_compose].";
			return false;
		}

		iRet = InitRedColorEquipComposeCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRedColorEquipComposeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

long long EquipConfig::ConvertParamToLongLong(short param1, short param2, short param3, short param4) const
{
	ParamToLongLong ll;

	ll.m_param1 = param1;
	ll.m_param2 = param2;
	ll.m_param3 = param3;
	ll.m_param4 = param4;

	return ll.val;
}

int EquipConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "xianpin_attr_level_param", m_other_cfg.xianpin_attr_level_param))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "xianpin_attr_level_param_fenzhuang", m_other_cfg.xianpin_attr_level_color_gold))
		{
			return -3;
		}
	}

	return 0;
}

// 强化相关
int EquipConfig::InitStrengthBaseCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int equip_index = 0;
		if (!GetSubNodeValue(dataElement, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX)
		{
			return -1001;
		}

		int strength_level = 0;
		if (!GetSubNodeValue(dataElement, "strength_level", strength_level) || strength_level <= 0 || strength_level > MAX_STRENGTH_LEVEL)
		{
			return -1002;
		}
		
		StrengthBaseConfig *cfg = &m_strength_base_cfg_list[equip_index][strength_level];
		
		if (0 != cfg->equip_index || 0 != cfg->strength_level) return -100;

		cfg->equip_index = equip_index;
		cfg->strength_level = strength_level;

		if (!GetSubNodeValue(dataElement, "need_order", cfg->need_order) || cfg->need_order < 0)// 改成用阶数来限制强化
		{
			return -208;
		}

		if (!GetSubNodeValue(dataElement, "stone_hole_num", cfg->stone_hole_num) || cfg->stone_hole_num < 0)
		{
			return -28;
		}

		if (!GetSubNodeValue(dataElement, "equip_level", cfg->equip_level) || cfg->equip_level <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "coin", cfg->coin) || cfg->coin < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "stuff_id", cfg->stuff_id) || (NULL == ITEMPOOL->GetItem(cfg->stuff_id)))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "stuff_count", cfg->stuff_count) || cfg->stuff_count <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "base_succ_rate", cfg->base_succ_rate) || cfg->base_succ_rate <= 0 || cfg->base_succ_rate > 100)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "is_downlevel_on_fail", cfg->is_downlevel_on_fail) || (cfg->is_downlevel_on_fail != 0 && cfg->is_downlevel_on_fail != 1) || (cfg->is_downlevel_on_fail == 1 && cfg->strength_level == 1))
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "lucky_stuff_id", cfg->protect_stuff_id) || (cfg->is_downlevel_on_fail == 1 && (0 == cfg->protect_stuff_id || NULL == ITEMPOOL->GetItem(cfg->protect_stuff_id))))
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "lucky_stuff_count", cfg->protect_stuff_count) || (cfg->is_downlevel_on_fail == 1 && 0 != cfg->protect_stuff_id && cfg->protect_stuff_count <= 0))
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "max_hp", cfg->add_maxhp) || cfg->add_maxhp < 0)
		{
			return -21;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg->add_gongji) || cfg->add_gongji < 0)
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg->add_fangyu) || cfg->add_fangyu < 0)
		{
			return -23;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg->add_mingzhong) || cfg->add_mingzhong < 0)
		{
			return -24;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg->add_shanbi) || cfg->add_shanbi < 0)
		{
			return -25;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg->add_baoji) || cfg->add_baoji < 0)
		{
			return -26;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg->add_jianren) || cfg->add_jianren < 0)
		{
			return -27;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitStrengthTotallvlCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	m_strength_totallvl_cfg_count = 0;

	int last_strength_total_lvl = 0;

	while (NULL != dataElement)
	{
		if (m_strength_totallvl_cfg_count >= TOTAL_STRENGTH_LEVEL_CFG_MAX_COUNT)
		{
			return -10000;
		}

		StrengthTotalLvlAddConfig *cfg = &m_strength_totallvl_cfg_list[m_strength_totallvl_cfg_count];

		if (!GetSubNodeValue(dataElement, "seq", cfg->seq) || cfg->seq < 0 || cfg->seq >= TOTAL_STRENGTH_LEVEL_CFG_MAX_COUNT)
		{
			return -100;
		}

		if (!GetSubNodeValue(dataElement, "total_strength_level", cfg->total_strength_level) || cfg->total_strength_level <= last_strength_total_lvl)
		{
			return -1;
		}
		last_strength_total_lvl = cfg->total_strength_level;
	
		if (!GetSubNodeValue(dataElement, "maxhp", cfg->add_maxhp) || cfg->add_maxhp < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg->add_gongji) || cfg->add_gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg->add_fangyu) || cfg->add_fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg->add_mingzhong) || cfg->add_mingzhong < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg->add_shanbi) || cfg->add_shanbi < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg->add_baoji) || cfg->add_baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg->add_jianren) || cfg->add_jianren < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg->is_broadcast) || cfg->is_broadcast < 0 || cfg->is_broadcast >1)
		{
			return -10;
		}

		++ m_strength_totallvl_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitUpStarCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int equip_index = 0;
		if (!GetSubNodeValue(dataElement, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX)
		{
			return -1;
		}

		int star_level = 0;
		if (!GetSubNodeValue(dataElement, "star_level", star_level) || star_level < 0 || star_level > MAX_STAR_LEVEL)
		{
			return -2;
		}

		UpStarConfig &cfg = m_up_star_list[equip_index][star_level];
		cfg.equip_index = equip_index;
		cfg.star_level = star_level;

		if (!GetSubNodeValue(dataElement, "equip_level", cfg.equip_level) || cfg.equip_level < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "need_shengwang", cfg.need_mojing) || cfg.need_mojing < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.add_maxhp) || cfg.add_maxhp < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.add_gongji) || cfg.add_gongji < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.add_fangyu) || cfg.add_fangyu < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast) || cfg.is_broadcast < 0 || cfg.is_broadcast > 1)
		{
			return -8;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitUpStarTotalCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	m_up_star_total_cfg_count = 0;
	int last_up_star_total_level = 0;

	while (NULL != dataElement)
	{
		if (m_up_star_total_cfg_count >= TOTAL_STAR_CFG_MAX_COUNT)
		{
			return -10000;
		}

		UpStarTotalConfig *cfg = &m_up_star_total_cfg_list[m_up_star_total_cfg_count];


		if (!GetSubNodeValue(dataElement, "seq", cfg->seq) || cfg->seq < 0 || cfg->seq >= TOTAL_STAR_CFG_MAX_COUNT)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "total_star", cfg->total_star) || cfg->total_star <= last_up_star_total_level)
		{
			return -2;
		}
		last_up_star_total_level = cfg->total_star;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg->add_maxhp) || cfg->add_maxhp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg->add_gongji) || cfg->add_gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg->add_fangyu) || cfg->add_fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg->is_broadcast) || cfg->is_broadcast < 0 || cfg->is_broadcast >1)
		{
			return -6;
		}

		++ m_up_star_total_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

// 提升品质相关
// int EquipConfig::InitUpQualityCfg(TiXmlElement *RootElement)
// {
// 	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
// 	while (NULL != dataElement)
// 	{
// 		int equip_index = 0;
// 		if (!GetSubNodeValue(dataElement, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::EQUIPMENT_TYPE_COUNT)
// 		{
// 			return -1;
// 		}
// 
// 		int quality = 0;
// 		if (!GetSubNodeValue(dataElement, "quality", quality) || quality < ItemBase::I_QUALITY_MIN || quality >= ItemBase::I_QUALITY_MAX)
// 		{
// 			return -2;
// 		}
// 
// 		UpQualityConfig &cfg = m_up_quality_list[equip_index][quality];
// 		if (0 != cfg.equip_index || 0 != cfg.quality)
// 		{
// 			return -100;
// 		}
// 
// 		cfg.equip_index = equip_index;
// 		cfg.quality = quality;
// 
// 		if (!GetSubNodeValue(dataElement, "equip_level", cfg.equip_level) || cfg.equip_level < 0)
// 		{
// 			return -3;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "coin", cfg.coin) || cfg.coin < 0)
// 		{
// 			return -4;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "stuff_id", cfg.stuff_id) || (NULL == ITEMPOOL->GetItem(cfg.stuff_id)))
// 		{
// 			return -5;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "stuff_count", cfg.stuff_count) || cfg.stuff_count <= 0)
// 		{
// 			return -6;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "attr_percent", cfg.attr_percent) || cfg.attr_percent < 0)
// 		{
// 			return -7;
// 		}
// 
// 		dataElement = dataElement->NextSiblingElement();
// 	}
// 
// 	return 0;
// }

// 神铸相关
int EquipConfig::InitShenOpCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int equip_index = 0;
		if (!GetSubNodeValue(dataElement, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX)
		{
			return -1;
		}

		int shen_level = 0;
		if (!GetSubNodeValue(dataElement, "shen_level", shen_level) || shen_level < 0 || shen_level > MAX_EQUIPMENT_SHEN_LEVEL)
		{
			return -2;
		}

		ShenOPConfig &cfg = m_shen_op_list[equip_index][shen_level];
		cfg.equip_index = equip_index;
		cfg.shen_level = shen_level;

		if (!GetSubNodeValue(dataElement, "equip_level", cfg.equip_level) || cfg.equip_level < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "coin", cfg.coin) || cfg.coin < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "stuff_id", cfg.stuff_id) || (NULL == ITEMPOOL->GetItem(cfg.stuff_id)))
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "stuff_count", cfg.stuff_count) || cfg.stuff_count <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "attr_percent", cfg.attr_percent) || cfg.attr_percent < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.add_maxhp) || cfg.add_maxhp < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.add_gongji) || cfg.add_gongji < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.add_fangyu) || cfg.add_fangyu < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.add_mingzhong) || cfg.add_mingzhong < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.add_shanbi) || cfg.add_shanbi < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.add_baoji) || cfg.add_baoji < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.add_jianren) || cfg.add_jianren < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast) || cfg.is_broadcast < 0)
		{
			return -16;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitShenOpTotalCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	m_shen_op_total_cfg_count = 0;
	int last_shen_op_total_level = 0;

	while (NULL != dataElement)
	{
		if (m_shen_op_total_cfg_count >= TOTAL_SHEN_OP_CFG_MAX_COUNT)
		{
			return -10000;
		}

		ShenOPTotalConfig *cfg = &m_shen_op_total_cfg_list[m_shen_op_total_cfg_count];

		if (!GetSubNodeValue(dataElement, "shen_level", cfg->shen_level) || cfg->shen_level <= last_shen_op_total_level)
		{
			return -1;
		}
		last_shen_op_total_level = cfg->shen_level;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg->add_maxhp) || cfg->add_maxhp < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg->add_gongji) || cfg->add_gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg->add_fangyu) || cfg->add_fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg->add_mingzhong) || cfg->add_mingzhong < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg->add_shanbi) || cfg->add_shanbi < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg->add_baoji) || cfg->add_baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg->add_jianren) || cfg->add_jianren < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg->is_broadcast) || cfg->is_broadcast < 0 || cfg->is_broadcast >1)
		{
			return -10;
		}

		++ m_shen_op_total_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

// 升级相关
int EquipConfig::InitUpLevelCfg( TiXmlElement *RootElement )
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int old_equip_id = 0;
		int new_equip_id = 0;

		const ItemBase *old_item_base = NULL;
		const ItemBase *new_item_base = NULL;

		if (!GetSubNodeValue(dataElement, "old_equip_id", old_equip_id))
		{
			return -1;
		}

		old_item_base = ITEMPOOL->GetItem(old_equip_id);
		if (NULL == old_item_base || ItemBase::I_TYPE_EQUIPMENT != old_item_base->GetItemType())
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "new_equip_id", new_equip_id) || (NULL == ITEMPOOL->GetItem(new_equip_id)))
		{
			return -2;
		}

		new_item_base = ITEMPOOL->GetItem(new_equip_id);
		if (NULL == new_item_base || ItemBase::I_TYPE_EQUIPMENT != new_item_base->GetItemType())
		{
			return -21;
		}

		if (new_item_base->GetColor() != old_item_base->GetColor())
		{
			return -22;
		}

		if (new_item_base->GetLimitLevel() <= old_item_base->GetLimitLevel())
		{
			return -23;
		}

		UpLevelConfig cfg;
		cfg.m_old_equip_id = old_equip_id;
		cfg.m_new_equip_id = new_equip_id;

		if (!GetSubNodeValue(dataElement, "nv_wa_shi", cfg.m_nv_wa_shi) || cfg.m_nv_wa_shi <= 0)
		{
			return -4;
		}

		std::map<ItemID, UpLevelConfig>::const_iterator iter = m_uplevel_map.find(old_equip_id);

		if (m_uplevel_map.end() != iter) return -100;

		m_uplevel_map[old_equip_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitInheritCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if(NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "coin", m_inherit_cfg.coin) || m_inherit_cfg.coin <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "gold", m_inherit_cfg.gold) || m_inherit_cfg.gold <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "xygold", m_inherit_cfg.xy_gold) || m_inherit_cfg.xy_gold <= 0)
		{
			return -3;
		}
	}
	return 0;
}

int EquipConfig::InitStoneGridOpenLimit(TiXmlElement *RootElement)
{	
	TiXmlElement *element = RootElement->FirstChildElement("data");
	if (NULL == element)
	{
		return -10000;
	}

	int last_index = -1;
	while (NULL != element)
	{
		int index = -1;
		if (!GetSubNodeValue(element, "stone_index", index) || index < 0 || index != last_index + 1)
		{
			return -1;
		}
		StoneGridOpenLimit stone_limit;
		stone_limit.stone_index = index;
		last_index = index;

		if (!GetSubNodeValue(element, "limit", stone_limit.limit) || stone_limit.limit < 0 || stone_limit.limit >= STONE_LIMIT_TYPE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(element, "param1", stone_limit.param1) || stone_limit.param1 < 0)
		{
			return -3;
		}

		m_stone_grid_open_limit_vct.push_back(stone_limit);
		element = element->NextSiblingElement();
	}

	return 0;
}

// 宝石相关
int EquipConfig::InitStoneBaseCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		StoneCfg cfg;
		int last_level_need_num = -1;
		if (!GetSubNodeValue(dataElement, "item_id", cfg.item_id) || (cfg.item_id <= 0 || NULL == ITEMPOOL->GetItem(cfg.item_id)))
		{
			return -1;
		}

		// 加成的属性1
		std::string temp_attr_type_str;
		if (!GetSubNodeValue(dataElement, "attr_type1", temp_attr_type_str))
		{
			return -2;
		}

		if (!CharIntAttrs::GetAttrTypeFromAttrString(temp_attr_type_str, &cfg.attr_type1) || !CharIntAttrs::IsRoleBaseAttr(cfg.attr_type1))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "attr_val1", cfg.att_value1) || cfg.att_value1 <= 0)
		{
			return -4;
		}

		// 加成的属性2
		if (!GetSubNodeValue(dataElement, "attr_type2", temp_attr_type_str))
		{
			return -5;
		}

		if ("0" != temp_attr_type_str)
		{
			if (!CharIntAttrs::GetAttrTypeFromAttrString(temp_attr_type_str, &cfg.attr_type2) || !CharIntAttrs::IsRoleBaseAttr(cfg.attr_type2))
			{
				return -6;
			}

			if (!GetSubNodeValue(dataElement, "attr_val2", cfg.att_value2) || cfg.att_value2 <= 0)
			{
				return -7;
			}
		}

		// 加成的属性3
		if (!GetSubNodeValue(dataElement, "attr_type3", temp_attr_type_str))
		{
			return -8;
		}

		if ("0" != temp_attr_type_str)
		{
			if (!CharIntAttrs::GetAttrTypeFromAttrString(temp_attr_type_str, &cfg.attr_type3) || !CharIntAttrs::IsRoleBaseAttr(cfg.attr_type3))
			{
				return -9;
			}

			if (!GetSubNodeValue(dataElement, "attr_val3", cfg.att_value3) || cfg.att_value3 <= 0)
			{
				return -10;
			}
		}

		if (!GetSubNodeValue(dataElement, "level", cfg.level) || cfg.level <= 0 || cfg.level > MAX_STONE_LEVEL)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "stone_type", cfg.stone_type) || cfg.stone_type < 0 || cfg.stone_type >= MAX_STONE_COUNT + MAX_SPECIAL_STONE_COUNT)
		{
			return -12;
		}
		
		if (!GetSubNodeValue(dataElement, "level_need_num", cfg.level_need_num) || cfg.level_need_num < 0 || (last_level_need_num != -1 && last_level_need_num != cfg.level_need_num))
		{
			return -13;
		}

		last_level_need_num = cfg.level_need_num;

		std::map<int, StoneCfg>::const_iterator iter = m_stone_map.find(cfg.item_id);
		if (m_stone_map.end() != iter) 
		{
			return -1000;
		}

		m_stone_map[cfg.item_id] = cfg;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitStoneExAddCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	m_stone_totallvl_cfg_count = 0;

	int last_seq = -1;
	int last_total_level = -1;

	while (NULL != dataElement)
	{
		if (m_stone_totallvl_cfg_count > TOTAL_STONE_LEVEL_CFG_MAX_COUNT)
		{
			return -1;	
		}

		StoneExAdd cfg;
		if (!GetSubNodeValue(dataElement, "seq", cfg.seq) || cfg.seq < 0 ||cfg.seq <= last_seq)
		{
			return -2;
		}
		last_seq = cfg.seq;

		if (!GetSubNodeValue(dataElement, "total_level", cfg.total_level) || cfg.total_level < 0 || cfg.total_level <= last_total_level) 
		{
			return -3;
		}
		last_total_level = cfg.total_level;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) 
		{	
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) 
		{	
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) 
		{	
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) 
		{	
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) 
		{	
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) 
		{	
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) 
		{	
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast) || cfg.is_broadcast < 0 || cfg.is_broadcast > 1)
		{
			return -11;
		}

		m_stone_ex_add_list[m_stone_totallvl_cfg_count] = cfg;

		++ m_stone_totallvl_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitCrossEquip(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	while (NULL != dataElement)
	{
		EquipCrossEquipConfig cfg;

		if (!GetSubNodeValue(dataElement, "item_id", cfg.item_id))
		{
			return -1;
		}

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg.item_id);
		if (NULL == item_base)
		{
			return -2;
		}

		if (1 != item_base->GetPileLimit())
		{
			return -3;
		}

		if (!item_base->HasInvalidTime())
		{
			return -4;
		}

		if (m_cross_equip_map.end() != m_cross_equip_map.find(cfg.item_id))
		{
			return -5;
		}

		int tmp_val = 0;

		if (!GetSubNodeValue(dataElement, "maxhp", tmp_val) || tmp_val < 0) return -20;
		cfg.maxhp = tmp_val;

		if (!GetSubNodeValue(dataElement, "gongji", tmp_val) || tmp_val < 0) return -40;
		cfg.gongji = tmp_val;

		if (!GetSubNodeValue(dataElement, "fangyu", tmp_val) || tmp_val < 0) return -50;
		cfg.fangyu = tmp_val;

		if (!GetSubNodeValue(dataElement, "mingzhong", tmp_val) || tmp_val < 0) return -60;
		cfg.mingzhong = tmp_val;

		if (!GetSubNodeValue(dataElement, "shanbi", tmp_val) || tmp_val < 0) return -70;
		cfg.shanbi = tmp_val;

		if (!GetSubNodeValue(dataElement, "fujiashanghai", tmp_val) || tmp_val < 0) return -80;
		cfg.fujiashanghai = tmp_val;

		if (!GetSubNodeValue(dataElement, "dikangshanghai", tmp_val) || tmp_val < 0) return -90;
		cfg.dikangshanghai = tmp_val;

		m_cross_equip_map[cfg.item_id] = cfg;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitFulingCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	
	int fuling_level = 1;
	while (NULL != dataElement)
	{
		if (fuling_level > MAX_FULIN_MAX_LEVEL)
		{
			return -1;
		}

		EquipFulingConfig *cfg = &m_fuling_list[fuling_level];

		if (!GetSubNodeValue(dataElement, "fuling_level", cfg->fuling_level) || cfg->fuling_level != fuling_level) 
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "equip_level_limit", cfg->equip_level_limit) || cfg->equip_level_limit < 0) 
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "equip_color_limit", cfg->equip_color_limit) || cfg->equip_color_limit < Equipment::I_COLOR_PURPLE) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "wuqi_stuff_id", cfg->wuqi_stuff_id) || NULL == ITEMPOOL->GetItem(cfg->wuqi_stuff_id)) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "wuqi_stuff_count", cfg->wuqi_stuff_count) || cfg->wuqi_stuff_count <= 0) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shipin_stuff_id", cfg->shipin_stuff_id) || NULL == ITEMPOOL->GetItem(cfg->shipin_stuff_id)) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "shipin_stuff_count", cfg->shipin_stuff_count) || cfg->shipin_stuff_count <= 0) 
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "hujia_stuff_id", cfg->hujia_stuff_id) || NULL == ITEMPOOL->GetItem(cfg->hujia_stuff_id)) 
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "hujia_stuff_count", cfg->hujia_stuff_count) || cfg->hujia_stuff_count <= 0) 
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "fangju_stuff_id", cfg->fangju_stuff_id) || NULL == ITEMPOOL->GetItem(cfg->fangju_stuff_id)) 
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "fangju_stuff_count", cfg->fangju_stuff_count) || cfg->fangju_stuff_count <= 0) 
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "coin", cfg->coin) || cfg->coin <= 0) 
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "gongji_per", cfg->gongji_per) || cfg->gongji_per <= 0) 
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg->gongji) || cfg->gongji <= 0) 
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "fangyu_per", cfg->fangyu_per) || cfg->fangyu_per <= 0) 
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg->fangyu) || cfg->fangyu <= 0) 
		{
			return -17;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg->is_broadcast) || cfg->is_broadcast < 0) 
		{
			return -17;
		}
		
		++ fuling_level;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitFumoCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	while (NULL != dataElement)
	{
		int id = 0;
		if (!GetSubNodeValue(dataElement, "id", id) || id <= 0) 
		{
			return -1;
		}

		EquipFumoConfig &cfg = m_fumo_map[id];
		cfg.id = id;

		if (!GetSubNodeValue(dataElement, "equip_sub_type", cfg.equip_sub_type) || cfg.equip_sub_type < Equipment::E_TYPE_MIN || cfg.equip_sub_type >= Equipment::E_TYPE_MAX) 
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "time", cfg.time) || cfg.time <= 0) 
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "max_hp", cfg.max_hp) || cfg.max_hp < 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) 
		{
			return -8;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitXianPinCountCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int equip_color = 0;
		int xianpin_num = 0;
		int hight_quality_num = 0;
		if (!GetSubNodeValue(dataElement, "equip_color", equip_color) || equip_color <= ItemBase::I_COLOR_INVALID || equip_color >= ItemBase::I_COLOR_MAX) 
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "xianpin_num", xianpin_num) || xianpin_num < 0 || 
			xianpin_num > ItemNamespace::MAX_XIANPIN_NUM) 
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "hight_quality_num", hight_quality_num) || hight_quality_num < 0 || 
			hight_quality_num > ItemNamespace::MAX_XIANPIN_NUM || xianpin_num < hight_quality_num) 
		{
			return -3;
		}

		m_xianpin_count_cfg[equip_color].xianpin_count = xianpin_num;
		m_xianpin_count_cfg[equip_color].hight_quality_count = hight_quality_num;

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int EquipConfig::InitXianPinCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}
	
	while (NULL != dataElement)
	{
		if ( MAX_XIANPING_CFG_NUM <= m_xianpin_cfg_total_num)
		{
			return -1;
		}
		
		int xianpin_type = 0;
		if (!GetSubNodeValue(dataElement, "xianpin_type", xianpin_type) || xianpin_type <= 0 || xianpin_type >= MAX_XIANPING_CFG_NUM || xianpin_type != m_xianpin_cfg_total_num + 1) 
		{
			return -2;
		}

		EquipXianPinConfig *xianpin_cfg = &m_xianpin_cfg_list[xianpin_type];
		xianpin_cfg->xianpin_type = xianpin_type;

		if (!GetSubNodeValue(dataElement, "big_type", xianpin_cfg->big_type) || BIG_TYPE_GONGJI > xianpin_cfg->big_type || BIG_TYPE_ALL < xianpin_cfg->big_type) 
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "add_value", xianpin_cfg->add_value) || xianpin_cfg->add_value <= 0) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "weight", xianpin_cfg->weight) || xianpin_cfg->weight <= 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "shuxing_type", xianpin_cfg->shuxing_type) || xianpin_cfg->shuxing_type <= Equipment::E_XIANPIN_INVALID || xianpin_cfg->shuxing_type >= Equipment::E_XIANPIN_MAX) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "equip_color", xianpin_cfg->equip_color) || xianpin_cfg->equip_color <= ItemBase::I_COLOR_INVALID || xianpin_cfg->equip_color >= ItemBase::I_COLOR_MAX) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "color", xianpin_cfg->hight_quality_color) || (xianpin_cfg->hight_quality_color != QUALITY_COLOR_TYPE_GOOD && xianpin_cfg->hight_quality_color != QUALITY_COLOR_TYPE_NORMAL)) 
		{
			return -8;
		}

		if (xianpin_cfg->big_type == BIG_TYPE_GONGJI) 
		{
			m_gongji_xianpin_total_weight[xianpin_cfg->equip_color] += xianpin_cfg->weight;
		}
		else if (xianpin_cfg->big_type == BIG_TYPE_FANGYU) 
		{
			m_fangyu_xianpin_taotal_weight[xianpin_cfg->equip_color] += xianpin_cfg->weight;
		}
		// 攻击、防御类型的装备都可以有这种仙品属性
		else if (xianpin_cfg->big_type == BIG_TYPE_ALL)
		{
			m_gongji_xianpin_total_weight[xianpin_cfg->equip_color] += xianpin_cfg->weight;
			m_fangyu_xianpin_taotal_weight[xianpin_cfg->equip_color] += xianpin_cfg->weight;
		}
			
		++m_xianpin_cfg_total_num;
		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int EquipConfig::InitXianPinOrderAddCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{

		int xianpin_type = 0;
		if (!GetSubNodeValue(dataElement, "xianpin_type", xianpin_type) || xianpin_type <= 0 || xianpin_type >= MAX_XIANPING_CFG_NUM)
		{
			return -1;
		}

		int order = 0;
		if (!GetSubNodeValue(dataElement, "order", order) || order <= 0 || order >= ItemPool::MAX_EQUIPMENT_ORDER)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "add_per", m_xianpin_order_add_cfg_list[xianpin_type][order]) ||
			m_xianpin_order_add_cfg_list[xianpin_type][order] <= 0)
		{
			return -3;
		}

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

const StrengthBaseConfig * EquipConfig::GetStrengthBaseCfg(int equip_index, short strength_level) const
{
	if (equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX) return NULL;

	if (strength_level < 0 || strength_level > MAX_STRENGTH_LEVEL) return NULL;

	if (strength_level != m_strength_base_cfg_list[equip_index][strength_level].strength_level) return NULL;	// 检查当前的需要强化的等级与强化配置表里面对应的等级是否相等

	return &m_strength_base_cfg_list[equip_index][strength_level];
}

const int EquipConfig::GetStrengthMaxValue(int equip_type, short order) const
{
	if (equip_type < 0 || equip_type >= Equipment::E_INDEX_MAX) return -1;

	for(int max_strength_level = MAX_STRENGTH_LEVEL; max_strength_level > 0; max_strength_level--)
	{
		int need_order = m_strength_base_cfg_list[equip_type][max_strength_level].need_order;
		if (0 == need_order || order < need_order)
		{
			continue;
		}
		else
		{
			return max_strength_level;	
		}
	}

	return -1;
}

const StrengthTotalLvlAddConfig * EquipConfig::GetStrengthTotallvlAddCfg(short total_strength_level) const
{
	for (int i = m_strength_totallvl_cfg_count - 1; i >= 0; -- i)
	{
		if (total_strength_level >= m_strength_totallvl_cfg_list[i].total_strength_level)
		{
			return &m_strength_totallvl_cfg_list[i];
		}
	}

	return NULL;
}

const UpStarConfig * EquipConfig::GetUpStarCfg(int equip_index, int star_level) const
{
	if (equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX) return NULL;

	if (star_level < 0 || star_level > MAX_STAR_LEVEL) return NULL;

	if (star_level != m_up_star_list[equip_index][star_level].star_level) return NULL;

	return &m_up_star_list[equip_index][star_level];
}

// const UpQualityConfig * EquipConfig::GetUpQualityCfg(int equip_type, int quality) const
// {
// 	if (equip_type < Equipment::E_TYPE_MIN || equip_type >= Equipment::E_TYPE_MAX) return NULL;
// 
// 	if (quality < ItemBase::I_QUALITY_MIN || quality >= ItemBase::I_QUALITY_MAX) return NULL;
// 
// 	if (quality != m_up_quality_list[equip_type - Equipment::E_TYPE_MIN][quality].quality) return NULL;
// 
// 	return &m_up_quality_list[equip_type - Equipment::E_TYPE_MIN][quality];
// }

const ShenOPConfig * EquipConfig::GetShenOPCfg(int equip_index, int shen_level) const
{
	if (equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX) return NULL;

	if (shen_level < 0 || shen_level > MAX_EQUIPMENT_SHEN_LEVEL) return NULL;

	if (shen_level != m_shen_op_list[equip_index][shen_level].shen_level) return NULL;

	return &m_shen_op_list[equip_index][shen_level];
}

const ShenOPTotalConfig * EquipConfig::GetShenOPTotalCfg(int shen_level, bool is_system_msg) const
{
	for (int i = m_shen_op_total_cfg_count - 1; i >= 0; -- i)
	{
		if (is_system_msg)
		{
			if (shen_level == m_shen_op_total_cfg_list[i].shen_level)
			{
				return &m_shen_op_total_cfg_list[i];
			}
		}
		else
		{
			if (shen_level >= m_shen_op_total_cfg_list[i].shen_level)
			{
				return &m_shen_op_total_cfg_list[i];
			}
		}
	}

	return NULL;
}

const UpStarTotalConfig * EquipConfig::GetUpStarTotalCfg(int star_level, bool is_system_msg) const
{
	for (int i = m_up_star_total_cfg_count - 1; i >= 0; -- i)
	{
		if (is_system_msg)
		{
			if (star_level == m_up_star_total_cfg_list[i].total_star)
			{
				return &m_up_star_total_cfg_list[i];
			}
		}
		else
		{
			if (star_level >= m_up_star_total_cfg_list[i].total_star)
			{
				return &m_up_star_total_cfg_list[i];
			}
		}
	}

	return NULL;
}

const UpLevelConfig * EquipConfig::GetUpLevelCfg(ItemID old_equip_id) const
{
	std::map<ItemID, UpLevelConfig>::const_iterator iter = m_uplevel_map.find(old_equip_id);

	if (m_uplevel_map.end() == iter) return NULL;

	return &iter->second;
}

const StoneCfg * EquipConfig::GetStoneCfg(int item_id) const
{
	std::map<int, StoneCfg>::const_iterator iter = m_stone_map.find(item_id);

	if (m_stone_map.end() == iter) 
	{
		return NULL;
	}

	return &iter->second;
}

const StoneExAdd * EquipConfig::GetStoneExAdd(int stone_level) const
{
	for (int i = m_stone_totallvl_cfg_count - 1; i >= 0; --i)
	{
		if (stone_level >= m_stone_ex_add_list[i].total_level)
		{
			return &m_stone_ex_add_list[i];
		}
	}

	return NULL;
}

const StoneGridOpenLimit * EquipConfig::GetStoneOpenLimit(int index) const
{
	if (index < 0 || index >= MAX_STONE_COUNT + MAX_SPECIAL_STONE_COUNT)
	{
		return NULL;
	}

	for (int i = 0; i < static_cast<int>(m_stone_grid_open_limit_vct.size()); i ++)
	{
		if (m_stone_grid_open_limit_vct[i].stone_index == index)
		{
			return &m_stone_grid_open_limit_vct[i];
		}
	}

	return NULL;
}

const EquipFulingConfig *EquipConfig::GetFulingCfg(int fuling_level) const
{
	if (fuling_level <= 0 || fuling_level > MAX_FULIN_MAX_LEVEL)
	{
		return NULL;
	}

	return &m_fuling_list[fuling_level];
}

const EquipCrossEquipConfig * EquipConfig::GetCrossEquipCfg(ItemID item_id) const
{
	CrossEquipMapIt it = m_cross_equip_map.find(item_id);
	if (m_cross_equip_map.end() != it)
	{
		return &it->second;
	}

	return NULL;
}

const EquipXianPinCountConfig * EquipConfig::GetXianPinCountCfg(int color) const
{
	if (color <= ItemBase::I_COLOR_INVALID || color >= ItemBase::I_COLOR_MAX) return NULL;

	return &m_xianpin_count_cfg[color];
}

const EquipXianPinConfig * EquipConfig::GetXianPinEquipCfg(int xianpin_type) const
{
	if (xianpin_type <= 0 || xianpin_type > m_xianpin_cfg_total_num ||  xianpin_type >= MAX_XIANPING_CFG_NUM)
	{
		return NULL;
	}

	return &m_xianpin_cfg_list[xianpin_type];
}

const EquipFumoConfig * EquipConfig::GetFumoEquipCfg(int id) const
{
	std::map<int, EquipFumoConfig>::const_iterator iter = m_fumo_map.find(id);
	if (m_fumo_map.end() == iter)
	{
		return NULL;
	}

	return &iter->second;
}

const bool EquipConfig::GetRandomXianpin(ItemGridData *item_grid_data, int getway, int getway_param1, int getway_param2) const
{
	if (NULL == item_grid_data)
	{
		return false;
	}

	const Equipment* equip_item = (const Equipment *)ITEMPOOL->GetItem(item_grid_data->item_id);
	if (NULL == equip_item || ItemBase::I_TYPE_EQUIPMENT != equip_item->GetItemType())
	{
		return false;
	}

	short equip_type = equip_item->GetEquipType();
	if (equip_type < Equipment::E_TYPE_MIN || equip_type >= Equipment::E_TYPE_MAX)
	{
		return false;
	}

	if (getway > Equipment::EQUIPMENT_FIX_GETWAY_MIN && getway < Equipment::EQUIPMENT_FIX_GETWAY_MAX)
	{
		if (this->GetFixedXianPinType(item_grid_data, getway, getway_param1))
		{
			return true;
		}

		if (getway == Equipment::EQUIPMENT_FIX_GETWAY_MONSTER_DROP && this->GetDropXianPinType(item_grid_data, getway_param1))
		{
			return true;
		}
	}

	const int big_type = (Equipment::IsWuqiType(equip_item->GetEquipType()) || Equipment::IsShipinType(equip_item->GetEquipType()) || Equipment::IsHuShouType(equip_item->GetEquipType())) ? 0: 1;
	int total_weight = big_type == 0? m_gongji_xianpin_total_weight[equip_item->GetColor()] : m_fangyu_xianpin_taotal_weight[equip_item->GetColor()];
	if (total_weight <= 0) 
	{
		return false;
	}

	int rand_value = 0;
	short xianpin_num = 0;
	short hight_quality_num = 0;
	EquipmentParam *equip_param = (EquipmentParam *)item_grid_data->param;
	memset(equip_param->xianpin_type_list, 0, sizeof(equip_param->xianpin_type_list));
	
	// 仙品条数
	const EquipXianPinCountConfig * xianpin_count_cfg = this->GetXianPinCountCfg(equip_item->GetColor());
	if (NULL == xianpin_count_cfg) return false;

	xianpin_num = xianpin_count_cfg->xianpin_count;
	hight_quality_num = xianpin_count_cfg->hight_quality_count;
	
	// 装备合成，固定精品数量
	if (Equipment::EQUIPMENT_FIX_GETWAY_COMPOUND == getway)
	{
		hight_quality_num = getway_param1;
	}
	
	if (xianpin_num <= 0)
	{
		return false;
	}
	
	// 随机仙品
	{
		std::set<int> randomed; // 记录已随机到的，保证不重复
		short created_num = 0;
		short creat_hight_quality_num = 0;
		for(int rand_count = 0; total_weight > 0 && created_num < xianpin_num && created_num >= 0 && created_num < ItemNamespace::MAX_XIANPIN_NUM && rand_count < 2000; rand_count++)
		{
			rand_value = rand() % total_weight;

			for (int i = 1; i <= m_xianpin_cfg_total_num && i < MAX_XIANPING_CFG_NUM; ++i) 
			{
				const EquipXianPinConfig &xianpin_cfg = m_xianpin_cfg_list[i];

				if (xianpin_cfg.equip_color != equip_item->GetColor())
					continue;

				// 不能存在两条相同仙品属性
				if (randomed.find(xianpin_cfg.xianpin_type) != randomed.end())
					continue;

				// 有些仙品属性只能存在于攻击或者防御类型的装备中，而 BIG_TYPE_ALL 这种类型的仙品可以存在于任何类型的装备中
				if(big_type != xianpin_cfg.big_type && BIG_TYPE_ALL != xianpin_cfg.big_type)
					continue;

				if (rand_value <= xianpin_cfg.weight)
				{
					// 装备合成，固定精品数量
					if (Equipment::EQUIPMENT_FIX_GETWAY_COMPOUND == getway)
					{
						if (creat_hight_quality_num < hight_quality_num && xianpin_cfg.hight_quality_color == QUALITY_COLOR_TYPE_NORMAL)
						{
							break;
						}
					}

					if (creat_hight_quality_num >= hight_quality_num && xianpin_cfg.hight_quality_color == QUALITY_COLOR_TYPE_GOOD)
						break;
					
					if (xianpin_cfg.hight_quality_color == QUALITY_COLOR_TYPE_GOOD)
					{
						++creat_hight_quality_num;
					}

					equip_param->xianpin_type_list[created_num] = xianpin_cfg.xianpin_type;
					++created_num;
					randomed.insert(xianpin_cfg.xianpin_type);
					break;
				}

				rand_value -= xianpin_cfg.weight;
			}
		}

		randomed.clear();
	}
	
	return true;
}

const bool EquipConfig::GetLucky(ItemGridData *item_grid_data) const
{
	if (NULL == item_grid_data)
	{
		return false;
	}

	const Equipment* equip_item = (const Equipment *)ITEMPOOL->GetItem(item_grid_data->item_id);
	if (NULL == equip_item || ItemBase::I_TYPE_EQUIPMENT != equip_item->GetItemType())
	{
		return false;
	}

	short equip_type = equip_item->GetEquipType();
	if (equip_type < Equipment::E_TYPE_MIN || equip_type >= Equipment::E_TYPE_MAX)
	{
		return false;
	}

	EquipmentParam *equip_param = (EquipmentParam *)item_grid_data->param;
	equip_param->has_lucky = 1;

	return true;
}

int EquipConfig::InitEquipSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	while (NULL != dataElement)
	{
		ItemID item_id;
		if (!GetSubNodeValue(dataElement, "item_id", item_id) || NULL == ITEMPOOL->GetItem(item_id)) 
		{
			return -1;
		}

		if (m_equip_skill_map.find(item_id) != m_equip_skill_map.end())
		{
			return -100;
		}

		EquipSkillConfig &cfg = m_equip_skill_map[item_id];
		cfg.item_id = item_id;

		if (!GetSubNodeValue(dataElement, "skill_id", cfg.skill_id) || NULL == SKILLPOOL->GetSkill(cfg.skill_id)) 
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "skill_level", cfg.skill_level) || cfg.skill_level < 1) 
		{
			return -3;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return	0;
}

const EquipSkillConfig * EquipConfig::GetSkillCfg(ItemID item_id) const
{
	std::map<ItemID, EquipSkillConfig>::const_iterator iter;
	for (iter = m_equip_skill_map.begin(); iter != m_equip_skill_map.end(); ++ iter)
	{
		if (iter->second.item_id == item_id)
		{
			return &iter->second;
		}
	}

	return NULL;
}

int EquipConfig::InitEquipGrowUpConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int equip_index = 0;
		if (!GetSubNodeValue(dataElement, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::EQUIPMENT_TYPE_COUNT)
		{
			return -1;
		}

		EquipGrowUpConfig &cfg = m_equip_grow_up_list[equip_index];
		if (0 != cfg.equip_index)
		{
			return -100;
		}

		cfg.equip_index = equip_index;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.add_maxhp) || cfg.add_maxhp < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.add_gongji) || cfg.add_gongji < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.add_fangyu) || cfg.add_fangyu < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.add_mingzhong) || cfg.add_mingzhong < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.add_shanbi) || cfg.add_shanbi < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.add_baoji) || cfg.add_baoji < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.add_jianren) || cfg.add_jianren < 0)
		{
			return -15;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const EquipGrowUpConfig * EquipConfig::GetEquipGrowUpConfig(int equip_index) const
{
	if (equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX) return NULL;

	return &m_equip_grow_up_list[equip_index];
}

int EquipConfig::InitXianPinFixCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	while (NULL != dataElement)
	{

		EquipXianPinFixConfig cfg;

		if (!GetSubNodeValue(dataElement, "get_way", cfg.get_way) || cfg.get_way <= Equipment::EQUIPMENT_FIX_GETWAY_MIN || cfg.get_way >= Equipment::EQUIPMENT_FIX_GETWAY_MAX) 
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "equip_id", cfg.equip_id) || NULL == ITEMPOOL->GetItem(cfg.equip_id)) 
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "param_1", cfg.param_1) || (Equipment::EQUIPMENT_FIX_GETWAY_DEFAULT_GIFT == cfg.get_way && NULL == ITEMPOOL->GetItem(cfg.param_1)) ||
			(Equipment::EQUIPMENT_FIX_GETWAY_MONSTER_DROP == cfg.get_way && !MONSTERPOOL->IsMonsterExist(cfg.param_1))) 
		{
			return -3;
		}

		short xianpin_type_count = 0;
		short temp_xianpin_type = 0;

		if (!GetSubNodeValue(dataElement, "xianpin_type_1", temp_xianpin_type) || temp_xianpin_type < 0 || temp_xianpin_type > m_xianpin_cfg_total_num)
		{
			return -4;
		}
		if (temp_xianpin_type > Equipment::E_XIANPIN_INVALID)
		{
			cfg.xianpin_type_list[xianpin_type_count] = temp_xianpin_type;
			xianpin_type_count ++;
		}

		if (!GetSubNodeValue(dataElement, "xianpin_type_2", temp_xianpin_type) || temp_xianpin_type < 0 || temp_xianpin_type > m_xianpin_cfg_total_num)
		{
			return -5;
		}
		if (temp_xianpin_type > Equipment::E_XIANPIN_INVALID)
		{
			cfg.xianpin_type_list[xianpin_type_count] = temp_xianpin_type;
			xianpin_type_count ++;
		}

		if (!GetSubNodeValue(dataElement, "xianpin_type_3", temp_xianpin_type) || temp_xianpin_type < 0 || temp_xianpin_type > m_xianpin_cfg_total_num)
		{
			return -6;
		}
		if (temp_xianpin_type > Equipment::E_XIANPIN_INVALID)
		{
			cfg.xianpin_type_list[xianpin_type_count] = temp_xianpin_type;
			xianpin_type_count ++;
		}

		const Equipment* equip_item = (const Equipment *)ITEMPOOL->GetItem(cfg.equip_id);
		if (NULL == equip_item || ItemBase::I_TYPE_EQUIPMENT != equip_item->GetItemType())
		{
			return 10;
		}

		long long key = ConvertParamToLongLong(cfg.get_way, cfg.equip_id, cfg.param_1);

 		EquipXianPinFixConfigMapIt it = m_xianpin_fix_cfg_map.find(key);
 		if (m_xianpin_fix_cfg_map.end() != it)
 		{
 			return -100;
 		}

		m_xianpin_fix_cfg_map[key] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int EquipConfig::InitXianPinDropCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	m_xianpin_drop_cfg_map.clear();

	while (NULL != dataElement)
	{
		int equip_id = 0;
		if (!GetSubNodeValue(dataElement, "equip_id", equip_id) || equip_id < 0 || NULL == ITEMPOOL->GetItem(equip_id))
		{
			return -1;
		}

		EquipXianPinDropConfig cfg;
		cfg.equip_id = equip_id;

		if (m_xianpin_drop_cfg_map.find(cfg.equip_id) != m_xianpin_drop_cfg_map.end())
		{
			return -2;
		}

		const Equipment* equip_item = (const Equipment *)ITEMPOOL->GetItem(cfg.equip_id);
		if (NULL == equip_item || ItemBase::I_TYPE_EQUIPMENT != equip_item->GetItemType())
		{
			return 10;
		}

		for (int boss_type = MonsterInitParam::BOSS_TYPE_NORMAL; boss_type < MonsterInitParam::BOSS_TYPE_NORMAL; ++boss_type)
		{
			char tem_str[32];
			int total_rate = 0;
			for (int i = 0; i < EquipXianPinDropConfig::DROP_XIANPIN_MAX_COUNT; i++)
			{
				sprintf(tem_str, "boss_type_%d_drop_rate_%d", boss_type, i + 1);
				if (!GetSubNodeValue(dataElement, tem_str, cfg.drop_rate_list[boss_type][i]) || cfg.drop_rate_list[boss_type][i] < 0)
				{
					return -20;
				}

				sprintf(tem_str, "boss_type_%d_xianpin_type_%d", boss_type, i + 1);
				if (!GetSubNodeValue(dataElement, tem_str, cfg.drop_xianpin_type_list[boss_type][i]))
				{
					return -21;
				}

				total_rate += cfg.drop_rate_list[boss_type][i];
			}

			if (total_rate > 10000)
			{
				return -22;
			}
		}

		m_xianpin_drop_cfg_map[cfg.equip_id] = cfg;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const bool EquipConfig::GetFixedXianPinType(ItemGridData *item_grid_data, int get_way, int param_1) const
{
	if (NULL == item_grid_data)
	{
		return false;
	}

	long long key = ConvertParamToLongLong(get_way, item_grid_data->item_id, param_1);

	EquipXianPinFixConfigMapIt it = m_xianpin_fix_cfg_map.find(key);
	if (m_xianpin_fix_cfg_map.end() == it)
	{
		return false;
	}

	const EquipXianPinFixConfig *xianpin_fix_cfg = &it->second;

	EquipmentParam *equip_param = (EquipmentParam *)item_grid_data->param;
	for (int i = 0; i < ItemNamespace::MAX_XIANPIN_NUM; ++i)
	{
		equip_param->xianpin_type_list[i] = static_cast<char>(xianpin_fix_cfg->xianpin_type_list[i]);
	}

	return true;
}

const EquipXianPinDropConfig * EquipConfig::GetXianPinDropCfg(int equip_id) const
{
	EquipXianPinDropConfigMapIt iter = m_xianpin_drop_cfg_map.find(equip_id);
	if (iter == m_xianpin_drop_cfg_map.end()) return NULL;

	return &iter->second;
}

const bool EquipConfig::GetDropXianPinType(ItemGridData *item_grid_data, int monster_id) const
{
	if (NULL == item_grid_data)
	{
		return false;
	}

	EquipXianPinDropConfigMapIt iter = m_xianpin_drop_cfg_map.find(item_grid_data->item_id);
	if (iter == m_xianpin_drop_cfg_map.end()) return false;

	const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(monster_id);

	// 稀有boss的概率仙品属性与一般的不同
	if (nullptr != monster_param)
	{
		// 策划要求改成固定万分比概率
		//for (int i = 0; i < EquipXianPinDropConfig::DROP_XIANPIN_MAX_COUNT; ++i)
		//{
		//	total_weight += iter->second.rare_boss_drop_rate_list[i];
		//}

		int boss_type = monster_param->boss_type;

		if (boss_type <= MonsterInitParam::BOSS_TYPE_INVALID || boss_type >= MonsterInitParam::BOSS_TYPE_MAX)
		{
			return false;
		}

		int total_weight = 10000;

		int rand_value = rand() % total_weight;
		int xianping_count = 0;
		for (int i = 0; i < EquipXianPinDropConfig::DROP_XIANPIN_MAX_COUNT; i++)
		{
			if (rand_value >= iter->second.drop_rate_list[boss_type][i])
			{
				rand_value -= iter->second.drop_rate_list[boss_type][i];
			}
			else
			{
				xianping_count = i + 1;
				break;
			}
		}

		if (xianping_count <= 0 || xianping_count > EquipXianPinDropConfig::DROP_XIANPIN_MAX_COUNT)
		{
			return false;
		}

		int give_xianpin_seq = 0;
		EquipmentParam *equip_param = (EquipmentParam *)item_grid_data->param;
		if (NULL == equip_param) return false;

		for (int i = 0; give_xianpin_seq < xianping_count && give_xianpin_seq < EquipXianPinDropConfig::DROP_XIANPIN_MAX_COUNT && i < ItemNamespace::MAX_XIANPIN_NUM; ++i)
		{
			const EquipXianPinConfig *xianpin_cfg = this->GetXianPinEquipCfg(iter->second.drop_xianpin_type_list[boss_type][give_xianpin_seq]);
			if (NULL != xianpin_cfg)
			{
				equip_param->xianpin_type_list[i] = static_cast<unsigned short>(iter->second.drop_xianpin_type_list[boss_type][give_xianpin_seq]);
			}
			++give_xianpin_seq;
		}
	}

	return true;
}

int EquipConfig::GetXianPinOrderAddPer(int xianpin_type, int order) const
{
	if (xianpin_type <= 0 || xianpin_type >= MAX_XIANPING_CFG_NUM || 
		order <= 0 || order >= ItemPool::MAX_EQUIPMENT_ORDER)
	{
		return 0;
	}

	return m_xianpin_order_add_cfg_list[xianpin_type][order];
}

int EquipConfig::InitEquipmentCompoundCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		ItemID item_id = 0;
		short xianpin_count = 0;
		if (!GetSubNodeValue(dataElement, "item_id", item_id) || item_id < 0 || NULL == ITEMPOOL->GetItem(item_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "xianpin_count", xianpin_count) || xianpin_count < 0 || xianpin_count >= ItemNamespace::MAX_XIANPIN_NUM)
		{
			return -2;
		}

		int item_index = 0;
		item_index |= (xianpin_count << 16);
		item_index |= item_id;

		if (m_equipment_compound_cfg.end() != m_equipment_compound_cfg.find(item_index))
		{
			return -3;
		}

		EquipmentCompoundCfg compound_cfg;
		compound_cfg.item_id = item_id;
		compound_cfg.xianpin_count = xianpin_count;

		if (!GetSubNodeValue(dataElement, "gain_item", compound_cfg.gain_item) || compound_cfg.gain_item < 0 ||
			(0 != compound_cfg.gain_item && NULL == ITEMPOOL->GetItem(compound_cfg.gain_item)))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "compound_xianpin", compound_cfg.compound_xianpin) || compound_cfg.compound_xianpin < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "is_notice", compound_cfg.is_notice) || compound_cfg.is_notice < 0)
		{
			return -6;
		}

		TiXmlElement *Itemelement = dataElement->FirstChildElement("stuff_item");
		if (!compound_cfg.stuff_item.ReadConfig(Itemelement))
		{
			return -200;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("discard_return_list");
			if (NULL == element)
			{
				return -200;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("discard_return");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -201 - i;
				}

				if (!compound_cfg.discard_return[i].ReadConfig(item_element) && 0 != compound_cfg.discard_return[i].item_id)
				{
					return -251 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		m_equipment_compound_cfg[item_index] = compound_cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const EquipmentCompoundCfg * EquipConfig::GetEquipCompoundConfig(ItemID item_id, short xianpin_count) const
{
	if (item_id <= 0 || NULL == ITEMPOOL->GetItem(item_id) || xianpin_count < 0 || xianpin_count >= ItemNamespace::MAX_XIANPIN_NUM)
	{
		return NULL;
	}

	int seq = 0;
	seq |= (xianpin_count << 16);
	seq |= item_id;

	std::map<int, EquipmentCompoundCfg>::const_iterator iter = m_equipment_compound_cfg.find(seq);
	if (iter != m_equipment_compound_cfg.end() && iter->second.item_id == item_id && iter->second.xianpin_count == xianpin_count)
	{
		return &iter->second;
	}

	return NULL;
}

int EquipConfig::InitEternityCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int equip_index = 0;
		if (!GetSubNodeValue(dataElement, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX)
		{
			return -1;
		}

		int eternity_level = 0;
		if (!GetSubNodeValue(dataElement, "eternity_level", eternity_level) || eternity_level < 0 || eternity_level > EquipConfig::MAX_ETERNITY_LEVEL)
		{
			return -2;
		}

		EquipEternityCfg &cfg = m_eternity_cfg_list[equip_index][eternity_level];
		cfg.equip_index = equip_index;
		cfg.eternity_level = eternity_level;

		if (!GetSubNodeValue(dataElement, "show_level", cfg.show_level) || cfg.show_level < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "stuff_id", cfg.stuff_id) || NULL == ITEMPOOL->GetItem(cfg.stuff_id))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "stuff_count", cfg.stuff_count) || cfg.stuff_count <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast))
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "stuff_2_id", cfg.stuff_2_id))
		{
			if (cfg.stuff_2_id > 0 && NULL == ITEMPOOL->GetItem(cfg.stuff_2_id))
			{
				return -14;
			}
		}

		if (!GetSubNodeValue(dataElement, "stuff_2_num", cfg.stuff_2_num) || cfg.stuff_2_num < 0)
		{
			return -15;
		}

		if (cfg.stuff_2_id > 0 && cfg.stuff_2_num <= 0)
		{
			return -16;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const EquipEternityCfg * EquipConfig::GetEquipEternityCfg(int equip_index, int eternity_level) const
{
	if (equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX
		|| eternity_level < 0 || eternity_level > MAX_ETERNITY_LEVEL
		|| equip_index != m_eternity_cfg_list[equip_index][eternity_level].equip_index
		|| eternity_level != m_eternity_cfg_list[equip_index][eternity_level].eternity_level)
	{
		return NULL;
	}

	return &m_eternity_cfg_list[equip_index][eternity_level];
}

int EquipConfig::InitEternitySuitCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int suit_level = 0;
		if (!GetSubNodeValue(dataElement, "suit_level", suit_level) || suit_level < 0 || suit_level > MAX_ETERNITY_LEVEL)
		{
			return -1;
		}

		EquipEternitySuitCfg &cfg = m_eternity_suit_cfg_list[suit_level];
		cfg.suit_level = suit_level;

		if (!GetSubNodeValue(dataElement, "show_level", cfg.show_level) || cfg.show_level < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "per_attr", cfg.per_attr) || cfg.per_attr < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast))
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "hxyj", cfg.hxyj) || cfg.hxyj < 0)
		{
			return -12;
		}
		
		if (!GetSubNodeValue(dataElement, "hxyj_hurt_per", cfg.hxyj_hurt_per) || cfg.hxyj_hurt_per < 0)
		{
			return -13;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const EquipEternitySuitCfg * EquipConfig::GetEquipEternitySuitCfg(int eternity_suit_level) const
{
	if (eternity_suit_level < 0 || eternity_suit_level > MAX_ETERNITY_LEVEL
		|| eternity_suit_level != m_eternity_suit_cfg_list[eternity_suit_level].suit_level)
	{
		return NULL;
	}
	return &m_eternity_suit_cfg_list[eternity_suit_level];
}

const ColorEquipmentComposeCfg * EquipConfig::GetColorEquipmentComposeCfg(int compose_equipment_id) const
{
	for (int i = 0; i < m_color_equipment_compose_cfg_count && i < COLOR_EQUIPMENET_COMPOSE_CFG_NUM_MAX; ++i)
	{
		if (m_color_equipment_compose_cfg_list[i].compose_equipmenet_id == compose_equipment_id)
		{
			return &m_color_equipment_compose_cfg_list[i];
		}	
	}

	return NULL;
}

const EquipmentLianhunCfg * EquipConfig::GetEquipmentLianhunCfg(int equip_index, int lianhun_level) const
{
	if (equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX
		|| lianhun_level < 0 || lianhun_level > MAX_LIANHUN_LEVEL
		|| equip_index != m_lianhun_cfg_list[equip_index][lianhun_level].equip_index
		|| lianhun_level != m_lianhun_cfg_list[equip_index][lianhun_level].lianhun_level)
	{
		return NULL;
	}

	return &m_lianhun_cfg_list[equip_index][lianhun_level];
}

const EquipmentLianhunSuitCfg * EquipConfig::GetEquipmentLianhunSuitCfg(int lianhun_suit_level) const
{
	if (lianhun_suit_level < 0 || lianhun_suit_level > MAX_ETERNITY_LEVEL
		|| lianhun_suit_level != m_lianhun_suit_cfg_list[lianhun_suit_level].suit_level)
	{
		return NULL;
	}

	return &m_lianhun_suit_cfg_list[lianhun_suit_level];
}

const RedColorEquipComposeCfg * EquipConfig::GetRedColorEquipmentComposeCfg(int prof, int order) const
{
	if (prof < PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT || order < 0 || order >= ItemPool::MAX_EQUIPMENT_ORDER)
	{
		return nullptr;
	}
	
	if (m_red_color_equip_compose_cfg_list[prof][order].prof != prof || m_red_color_equip_compose_cfg_list[prof][order].order != order)
	{
		return nullptr;
	}

	return &m_red_color_equip_compose_cfg_list[prof][order];
}

int EquipConfig::InitColorEquipmentComposeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_color_equipment_compose_cfg_count = 0;

	while (NULL != data_element)
	{
		if (m_color_equipment_compose_cfg_count >= COLOR_EQUIPMENET_COMPOSE_CFG_NUM_MAX)
		{
			return -100;
		}

		ColorEquipmentComposeCfg &cfg = m_color_equipment_compose_cfg_list[m_color_equipment_compose_cfg_count];

		if (!GetSubNodeValue(data_element, "compose_equipment_id", cfg.compose_equipmenet_id) || cfg.compose_equipmenet_id <= 0)
		{
			return -1;
		}

		const ItemBase *item_base = ITEMPOOL->GetItem(cfg.compose_equipmenet_id);
		if (NULL == item_base || ItemBase::I_TYPE_EQUIPMENT != item_base->GetItemType() || item_base->GetColor() <= ItemBase::I_QUALITY_RED)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "need_coin", cfg.need_coin) || cfg.need_coin < 0)
		{
			return -3;
		}

		cfg.stuff_count = 0;
		char temp_str[32] = { 0 };

		for (; cfg.stuff_count < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM;)
		{
			sprintf(temp_str, "stuff_id_%d", cfg.stuff_count);
			if (GetSubNodeValue(data_element, temp_str, cfg.stuff_id_list[cfg.stuff_count])) 
			{
				if (cfg.stuff_id_list[cfg.stuff_count] > 0 && NULL == ITEMPOOL->GetItem(cfg.stuff_id_list[cfg.stuff_count]))
				{
					return -5;
				}
				else if (0 == cfg.stuff_id_list[cfg.stuff_count])
				{
					break;
				}
			}
			else
			{
				break;
			}

			sprintf(temp_str, "stuff_num_%d", cfg.stuff_count);
			if (!GetSubNodeValue(data_element, temp_str, cfg.stuff_num_list[cfg.stuff_count]) || cfg.stuff_num_list[cfg.stuff_count] <= 0)
			{
				return -6;
			}

			++cfg.stuff_count;
		}

		if (cfg.stuff_count <= 0)
		{
			return -7;
		}

		++m_color_equipment_compose_cfg_count;
		data_element = data_element->NextSiblingElement();
	}
	
	return 0;
}

int EquipConfig::InitEquipmentLianhunCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	while (nullptr != data_element)
	{
		
		int equip_index = 0;
		if (!GetSubNodeValue(data_element, "equip_index", equip_index) || equip_index < 0 || equip_index >= Equipment::E_INDEX_MAX)
		{
			return -1;
		}

		int lianhun_level = 0;
		if (!GetSubNodeValue(data_element, "lianhun_level", lianhun_level) || lianhun_level < 0 || lianhun_level > EquipConfig::MAX_LIANHUN_LEVEL)
		{
			return -2;
		}

		EquipmentLianhunCfg &cfg = m_lianhun_cfg_list[equip_index][lianhun_level];

		cfg.equip_index = equip_index;
		cfg.lianhun_level = lianhun_level;

		if (!GetSubNodeValue(data_element, "need_equipment_order", cfg.need_equipment_order) || cfg.need_equipment_order < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "stuff_id", cfg.stuff_id) || NULL == ITEMPOOL->GetItem(cfg.stuff_id))
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "stuff_count", cfg.stuff_count) || cfg.stuff_count <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "is_broadcast", cfg.is_broadcast))
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "stuff_2_id", cfg.stuff_2_id))
		{
			if (cfg.stuff_2_id > 0 && NULL == ITEMPOOL->GetItem(cfg.stuff_2_id))
			{
				return -14;
			}
		}

		if (!GetSubNodeValue(data_element, "stuff_2_num", cfg.stuff_2_num) || cfg.stuff_2_num < 0)
		{
			return -15;
		}

		if (cfg.stuff_2_id > 0 && cfg.stuff_2_num <= 0)
		{
			return -16;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitEquipmentLianhunSuitCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		int suit_level = 0;
		if (!GetSubNodeValue(data_element, "suit_level", suit_level) || suit_level < 0 || suit_level > MAX_ETERNITY_LEVEL)
		{
			return -1;
		}

		EquipmentLianhunSuitCfg &suit_cfg = m_lianhun_suit_cfg_list[suit_level];
		suit_cfg.suit_level = suit_level;

		if (!GetSubNodeValue(data_element, "maxhp", suit_cfg.maxhp) || suit_cfg.maxhp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gongji", suit_cfg.gongji) || suit_cfg.gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "fangyu", suit_cfg.fangyu) || suit_cfg.fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", suit_cfg.mingzhong) || suit_cfg.mingzhong < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "shanbi", suit_cfg.shanbi) || suit_cfg.shanbi < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "baoji", suit_cfg.baoji) || suit_cfg.baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "jianren", suit_cfg.jianren) || suit_cfg.jianren < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "per_attr", suit_cfg.per_attr) || suit_cfg.per_attr < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "is_broadcast", suit_cfg.is_broadcast))
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "hxyj", suit_cfg.hxyj) || suit_cfg.hxyj < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "hxyj_hurt_per", suit_cfg.hxyj_hurt_per) || suit_cfg.hxyj_hurt_per < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "skill_trigger_rate", suit_cfg.skill_trigger_rate) || suit_cfg.skill_trigger_rate < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "skill_cd", suit_cfg.skill_cd) || suit_cfg.skill_cd < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(data_element, "effect_type", suit_cfg.effect_type) || suit_cfg.effect_type < 0)
		{
			return -16;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int EquipConfig::InitRedColorEquipComposeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	int prof = 0;
	int order = 0;

	while (nullptr != data_element)
	{
		if (!GetSubNodeValue(data_element, "prof", prof) || prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "order", order) || order <= 0 || order >= ItemPool::MAX_EQUIPMENT_ORDER)
		{
			return -2;
		}

		RedColorEquipComposeCfg &compose_cfg = m_red_color_equip_compose_cfg_list[prof][order];
		compose_cfg.prof = prof;
		compose_cfg.order = order;

		char equipment_temp_str[64] = { 0 };

		for (int i = 0; i < Equipment::E_INDEX_MAX; ++i)
		{
			sprintf(equipment_temp_str, "equip_index_%d", i);

			if (GetSubNodeValue(data_element, equipment_temp_str, compose_cfg.equipment_list[i]))
			{
				if (compose_cfg.equipment_list[i] > 0)
				{
					const ItemBase *item_base = ITEMPOOL->GetItem(compose_cfg.equipment_list[i]);
					if (nullptr == item_base || ItemBase::I_TYPE_EQUIPMENT != item_base->GetItemType())
					{
						return -4;
					}
				}
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}