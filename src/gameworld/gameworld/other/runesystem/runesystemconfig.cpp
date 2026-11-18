#include "runesystemconfig.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "obj/character/attribute.hpp"
#include "item/itempool.h"
#include "servercommon/runesystemdef.hpp"

RuneSystemCfg::RuneSystemCfg() : m_rune_awaken_count(0), m_rune_awaken_cost_count(0), m_zhuling_slot_cfg_total_weight(0), m_zhuling_slot_cfg_count(0), 
	m_rune_level_open_cfg_count(0)
{
}

RuneSystemCfg::~RuneSystemCfg()
{
}

bool RuneSystemCfg::Init(const std::string &configname, std::string *err)
{
	int iRet;
	char errinfo[1024] = { 0 };

	TiXmlDocument document;
	if ("" == configname || !document.LoadFile(configname))
	{
		SNPRINTF(errinfo, sizeof(errinfo), "%s load RuneSystemCfg fail !\n %s", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + "xml root node error";
		return false;
	}

	// 其他配置
	LOAD_CONFIG("other", InitOtherCfg);
	// 符文槽开启
	LOAD_CONFIG("rune_slot_open", InitSlotOpenCfg);
	// 祭炼符文槽开启
	LOAD_CONFIG("jilian_rune_slot_open", InitJiLianSlotOpenCfg);
	// 符文获取
	LOAD_CONFIG("rune_fetch", InitFetchCfg);
	// 符文属性
	LOAD_CONFIG("rune_attr", InitAttrCfg);
	// 实物id虚拟id对照
	LOAD_CONFIG("real_id_list", InitIdListCfg);
	// 符文合成
	LOAD_CONFIG("rune_compose", InitComposeCfg);
	// 宝箱开启
	LOAD_CONFIG("open_box", InitOpenBoxCfg);
	// 符文觉醒
	LOAD_CONFIG("awaken_type", InitAwakenCfg);
	// 符文觉醒限制
	LOAD_CONFIG("awaken_limit", InitAwakenLimitCfg);
	// 符文觉醒花费
	LOAD_CONFIG("awaken_cost", InitAwakenCostCfg);
	// 符文注灵
	LOAD_CONFIG("fuwen_zhuling", InitZhulingGradeCfg);
	// 符文注灵槽
	LOAD_CONFIG("fuwen_zhuling_slot", InitZhulingSlotCfg);
	// 符文等级开启
	LOAD_CONFIG("rune_level_open", InitRuneLevelOpenCfg);
	// 特殊符文属性
	LOAD_CONFIG("special_rune_attr", InitSpecialRuneAttrCfg);

	return true;
}

int RuneSystemCfg::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	if (!GetSubNodeValue(data_element, "free_cd", m_other_cfg.free_cd) || m_other_cfg.free_cd <= 0)
	{
		return -1001;
	}

	if (!GetSubNodeValue(data_element, "xunbao_consume_itemid", m_other_cfg.xunbao_consume_itemid) || NULL == ITEMPOOL->GetItem(m_other_cfg.xunbao_consume_itemid))
	{
		return -1002;
	}

	if (!GetSubNodeValue(data_element, "xunbao_one_consume_num", m_other_cfg.xunbao_one_consume_num) || m_other_cfg.xunbao_one_consume_num <= 0)
	{
		return -1003;
	}

	if (!GetSubNodeValue(data_element, "xunbao_ten_consume_num", m_other_cfg.xunbao_ten_consume_num) || m_other_cfg.xunbao_ten_consume_num <= 0)
	{
		return -1004;
	}


	if (!GetSubNodeValue(data_element, "rune_suipian_num_low", m_other_cfg.rune_suipian_num_low) || m_other_cfg.rune_suipian_num_low <= 0)
	{
		return -1005;
	}

	if (!GetSubNodeValue(data_element, "rune_suipian_num_high", m_other_cfg.rune_suipian_num_high) || m_other_cfg.rune_suipian_num_high <= 0 || m_other_cfg.rune_suipian_num_high <= m_other_cfg.rune_suipian_num_low)
	{
		return -1006;
	}

	if (!GetSubNodeValue(data_element, "rune_compose_need_layer", m_other_cfg.rune_compose_need_layer) || m_other_cfg.rune_compose_need_layer <= 0)
	{
		return -1007;
	}

	if (!GetSubNodeValue(data_element, "xunbao_one_magic_crystal", m_other_cfg.xunbao_one_magic_crystal) || m_other_cfg.xunbao_one_magic_crystal <= 0)
	{
		return -1008;
	}

	if (!GetSubNodeValue(data_element, "jinghua_box_min", m_other_cfg.jinghua_box_min) || m_other_cfg.jinghua_box_min <= 0)
	{
		return -1009;
	}

	if (!GetSubNodeValue(data_element, "jinghua_box_max", m_other_cfg.jinghua_box_max) || m_other_cfg.jinghua_box_max < m_other_cfg.jinghua_box_min)
	{
		return -1010;
	}

	if (!GetSubNodeValue(data_element, "rune_box_min", m_other_cfg.rune_box_min) || m_other_cfg.rune_box_min <= 0)
	{
		return -1011;
	}

	if (!GetSubNodeValue(data_element, "rune_box_max", m_other_cfg.rune_box_max) || m_other_cfg.rune_box_max < m_other_cfg.rune_box_min)
	{
		return -1012;
	}

	if (!GetSubNodeValue(data_element, "jinghua_box_magic_crystal", m_other_cfg.jinghua_box_magic_crystal) || m_other_cfg.jinghua_box_magic_crystal < 0)
	{
		return -1013;
	}

	if (!GetSubNodeValue(data_element, "fuwen_box_magic_crystal", m_other_cfg.fuwen_box_magic_crystal) || m_other_cfg.fuwen_box_magic_crystal < 0)
	{
		return -1014;
	}

	if (!GetSubNodeValue(data_element, "first_xubao_rune_id", m_other_cfg.first_xubao_rune_id) || m_other_cfg.first_xubao_rune_id < 0 || (m_other_cfg.first_xubao_rune_id != 0 && NULL == ITEMPOOL->GetItem(m_other_cfg.first_xubao_rune_id)))
	{
		return -1015;
	}

	if (!GetSubNodeValue(data_element, "awaken_baodi", m_other_cfg.awaken_baodi) || m_other_cfg.awaken_baodi <= 0)
	{
		return -1016;
	}

	if (!GetSubNodeValue(data_element, "zhuling_slot_max_value", m_other_cfg.zhuling_slot_max_value) || m_other_cfg.zhuling_slot_max_value <= 0)
	{
		return -1017;
	}

	if (!GetSubNodeValue(data_element, "zhuling_cost", m_other_cfg.zhuling_cost) || m_other_cfg.zhuling_cost <= 0)
	{
		return -1018;
	}

	if (!GetSubNodeValue(data_element, "jilian_consume_itemid", m_other_cfg.jilian_consume_itemid) || NULL == ITEMPOOL->GetItem(m_other_cfg.jilian_consume_itemid))
	{
		return -1019;
	}

	if (!GetSubNodeValue(data_element, "jilian_one_consume_num", m_other_cfg.jilian_one_consume_num) || m_other_cfg.jilian_one_consume_num <= 0)
	{
		return -1020;
	}

	if (!GetSubNodeValue(data_element, "best_rune_open_level", m_other_cfg.best_rune_open_level) || m_other_cfg.best_rune_open_level <= 0)
	{
		return -1020;
	}

	if (!GetSubNodeValue(data_element, "continue_time", m_other_cfg.best_rune_open_continue_time) || m_other_cfg.best_rune_open_continue_time <= 0)
	{
		return -1021;
	}


	if (!GetSubNodeValue(data_element, "need_red_rune_num", m_other_cfg.need_red_rune_num) || m_other_cfg.need_red_rune_num <= 0)
	{
		return -1022;
	}

	if (!GetSubNodeValue(data_element, "best_rune_item", m_other_cfg.best_rune_item) || m_other_cfg.best_rune_item <= 0)
	{
		return -1023;
	}

	if (!GetSubNodeValue(data_element, "buy_best_rune_cost", m_other_cfg.buy_best_rune_cost) || m_other_cfg.buy_best_rune_cost <= 0)
	{
		return -1024;
	}

	if (!GetSubNodeValue(data_element, "small_target_need_rune_quality_kind", m_other_cfg.small_target_need_rune_quality_kind) || m_other_cfg.small_target_need_rune_quality_kind < 0)
	{
		return -1025;
	}

	if (!GetSubNodeValue(data_element, "small_target_need_rune_num", m_other_cfg.small_target_need_rune_num) || m_other_cfg.small_target_need_rune_num <= 0)
	{
		return -1026;
	}

	if (!GetSubNodeValue(data_element, "small_target_reward_item", m_other_cfg.small_target_reward_item) || m_other_cfg.small_target_reward_item <= 0)
	{
		return -1027;
	}

	if (!GetSubNodeValue(data_element, "small_target_buy_reward_item_cost", m_other_cfg.small_target_buy_reward_item_cost) || m_other_cfg.small_target_buy_reward_item_cost <= 0)
	{
		return -1028;
	}

	return 0;
}

int RuneSystemCfg::InitSlotOpenCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int next_slot = 0;

	while (NULL != data_element)
	{
		RuneSystemSlotOpenCfg cfg;

		if (!GetSubNodeValue(data_element, "open_rune_slot", cfg.open_rune_slot) || cfg.open_rune_slot < 0 || cfg.open_rune_slot >= RUNE_SYSTEM_SLOT_MAX_NUM || cfg.open_rune_slot != next_slot)
		{
			return -1;
		}

		++ next_slot;

		if (!GetSubNodeValue(data_element, "need_pass_layer", cfg.need_pass_layer) || cfg.need_pass_layer < 0)
		{
			return -2;
		}

		m_slot_open_cfg_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	if ((int)m_slot_open_cfg_vec.size() > RUNE_SYSTEM_SLOT_MAX_NUM)
	{
		return -100;
	}

	return 0;
}


int RuneSystemCfg::InitJiLianSlotOpenCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int next_slot = 0;

	while (NULL != data_element)
	{
		RuneSystemJiLianSlotOpenCfg cfg;

		if (!GetSubNodeValue(data_element, "open_rune_slot", cfg.open_rune_slot) || cfg.open_rune_slot < 0 || cfg.open_rune_slot >= RUNE_SYSTEM_SLOT_MAX_NUM || cfg.open_rune_slot != next_slot)
		{
			return -1;
		}

		++next_slot;

		if (!GetSubNodeValue(data_element, "open_level", cfg.open_level) || cfg.open_level < 0)
		{
			return -2;
		}

		m_jilian_slot_open_cfg_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	if ((int)m_jilian_slot_open_cfg_vec.size() > RUNE_SYSTEM_JILIAN_SLOT_MAX_NUM)
	{
		return -100;
	}

	return 0;
}

int RuneSystemCfg::InitFetchCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (NULL != data_element)
	{
		RuneSystemRuneFetchCfg cfg;

		if (!GetSubNodeValue(data_element, "rune_id", cfg.rune_id) || NULL == ITEMPOOL->GetItem(cfg.rune_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "reward_num", cfg.reward_num) || cfg.reward_num <= 0)
		{
			return -100;
		}

		if (!GetSubNodeValue(data_element, "seq", cfg.seq) || cfg.seq < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "in_layer_open", cfg.in_layer_open) || cfg.in_layer_open < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "one_weight", cfg.one_weight) || cfg.one_weight < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "ten_weight", cfg.ten_weight) || cfg.ten_weight < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "is_red_rune", cfg.is_red_rune) || cfg.is_red_rune < 0 || cfg.is_red_rune > 1)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "red_rune_weight", cfg.red_rune_weight) || cfg.red_rune_weight < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "convert_consume_rune_suipian", cfg.convert_consume_rune_suipian) || cfg.convert_consume_rune_suipian < 0)
		{
			return -8;
		}

		RuneSystemRuneFetchCfgMapIt it = m_rune_fetch_cfg_map.find(cfg.rune_id);
		if (it != m_rune_fetch_cfg_map.end())
		{
			return -100;
		}

		m_rune_fetch_cfg_map[cfg.rune_id] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitAttrCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (NULL != data_element)
	{
		RuneSystemAttrCfg cfg;

		if (!GetSubNodeValue(data_element, "quality", cfg.quality) || cfg.quality < RUNE_QUALITY_KIND_WHITE || cfg.quality >= RUNE_QUALITY_KIND_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "types", cfg.types) || cfg.types < RUNE_TYPE_GONGJI || cfg.types >= RUNE_TYPE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "level", cfg.level) || cfg.level <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "uplevel_need_jinghua", cfg.uplevel_need_jinghua) || cfg.uplevel_need_jinghua < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "attr_type_0", cfg.attr_type_0) || cfg.attr_type_0 < RUNE_ATTR_TYPE_INVALID || cfg.attr_type_0 >= RUNE_ATTR_TYPE_COUNT)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "add_attributes_0", cfg.add_attributes_0) || cfg.add_attributes_0 < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "attr_type_1", cfg.attr_type_1) || cfg.attr_type_1 < RUNE_ATTR_TYPE_INVALID || cfg.attr_type_1 >= RUNE_ATTR_TYPE_COUNT)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "add_attributes_1", cfg.add_attributes_1) || cfg.add_attributes_1 < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "dispose_fetch_jinghua", cfg.dispose_fetch_jinghua) || cfg.dispose_fetch_jinghua < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "other_capability", cfg.other_capability) || cfg.other_capability < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "is_broadcast", cfg.broadcast))
		{
			return -11;
		}

		long long key = ConvertParamToLongLong(cfg.quality, cfg.types, cfg.level);
		RuneSystemAttrCfgMapIt it = m_attr_cfg_map.find(key);
		if (it != m_attr_cfg_map.end())
		{
			return -100;
		}

		m_attr_cfg_map[key] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitIdListCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (NULL != data_element)
	{
		RuneSystemRealIdCfg cfg;

		if (!GetSubNodeValue(data_element, "rune_id", cfg.rune_id) || NULL == ITEMPOOL->GetItem(cfg.rune_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "quality", cfg.quality) || cfg.quality < RUNE_QUALITY_KIND_WHITE || cfg.quality >= RUNE_QUALITY_KIND_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "type", cfg.type) || cfg.type < RUNE_TYPE_GONGJI || cfg.type >= RUNE_TYPE_MAX)
		{
			return -3;
		}

		int is_notice = 0;
		if (!GetSubNodeValue(data_element, "is_notice", is_notice) || is_notice < 0)
		{
			return -4;
		}

		if(is_notice > 0)
		{
			cfg.is_notice = true;
		}

		RuneSystemRealIdCfgMapIt it = m_real_id_cfg_map.find(cfg.rune_id);
		if (it != m_real_id_cfg_map.end())
		{
			return -100;
		}

		m_real_id_cfg_map[cfg.rune_id] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int RuneSystemCfg::InitComposeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (NULL != data_element)
	{
		RuneSystemComposeCfg cfg;

		if (!GetSubNodeValue(data_element, "rune1_id", cfg.rune1_id) || NULL == ITEMPOOL->GetItem(cfg.rune1_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "rune2_id", cfg.rune2_id) || NULL == ITEMPOOL->GetItem(cfg.rune2_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "magic_crystal_num", cfg.magic_crystal_num) || cfg.magic_crystal_num <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "get_rune_id", cfg.get_rune_id) || NULL == ITEMPOOL->GetItem(cfg.get_rune_id))
		{
			return -4;
		}

		long long key = ConvertParamToLongLong(cfg.rune1_id, cfg.rune2_id);

		RuneSystemComposeCfgMapIt it = m_compose_cfg_map.find(key);
		if (it != m_compose_cfg_map.end())
		{
			return -100;
		}

		m_compose_cfg_map[key] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitOpenBoxCfg(TiXmlElement * RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		RuneSystemOpenBoxCfg cfg;

		if (!GetSubNodeValue(data_element, "rune_id", cfg.rune_id) || NULL == ITEMPOOL->GetItem(cfg.rune_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "in_layer_open", cfg.in_layer_open) || cfg.in_layer_open < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "weight_rune_box", cfg.weight_rune_box) || cfg.weight_rune_box < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "weight_jinghua_box", cfg.weight_jinghua_box) || cfg.weight_jinghua_box < 0)
		{
			return -4;
		}

		RuneSystemOpenBoxCfgMapIt it = m_open_box_cfg_map.find(cfg.rune_id);
		if (it != m_open_box_cfg_map.end())
		{
			return -100;
		}

		m_open_box_cfg_map[cfg.rune_id] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitAwakenCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		RuneSystemAwakenCfg cfg;

		if (!GetSubNodeValue(data_element, "awaken_seq", cfg.awaken_seq) || m_rune_awaken_map.find(cfg.awaken_seq) != m_rune_awaken_map.end())
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "awaken_type", cfg.awaken_type) || cfg.awaken_type <= RUEN_AWAKEN_REWARD_TYPE_INVALID || cfg.awaken_type >= RUEN_AWAKEN_REWARD_TYPE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_value", cfg.add_value) || cfg.add_value <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "common_pro", cfg.common_pro) || cfg.common_pro < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "diamond_pro", cfg.diamond_pro) || cfg.diamond_pro < 0)
		{
			return -5;
		}

		m_rune_awaken_map[cfg.awaken_seq] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitAwakenLimitCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_rune_awaken_count = 0;
	int last_level = -1;
	while (NULL != data_element)
	{
		if (m_rune_awaken_count < 0 || m_rune_awaken_count >= RUNESYSTEM_AWAKEN_LIMIT_MAX_COUNT)
		{
			return -1;
		}

		RuneSystemAwakenLimitCfg &limit_cfg = m_rune_awaken_limit_list[m_rune_awaken_count];

		if (!GetSubNodeValue(data_element, "min_level", limit_cfg.min_level) || limit_cfg.min_level < 0 || limit_cfg.min_level != last_level + 1)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "max_level", limit_cfg.max_level) || limit_cfg.max_level < 0 || limit_cfg.max_level < limit_cfg.min_level)
		{
			return -3;
		}
		last_level = limit_cfg.max_level;

		if (!GetSubNodeValue(data_element, "gongji_limit", limit_cfg.gongji_limit) || limit_cfg.gongji_limit < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "fangyu_limit", limit_cfg.fangyu_limit) || limit_cfg.fangyu_limit < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "maxhp_limit", limit_cfg.maxhp_limit) || limit_cfg.maxhp_limit < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "addper_limit", limit_cfg.addper_limit) || limit_cfg.addper_limit < 0)
		{
			return -7;
		}
		
		m_rune_awaken_count++;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitAwakenCostCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_rune_awaken_cost_count = 0;
	int last_times = -1;
	while (NULL != data_element)
	{
		if (m_rune_awaken_cost_count < 0 || m_rune_awaken_cost_count >= RUNESYSTEM_AWAKEN_COST_MAX_COUNT)
		{
			return -1;
		}

		RuneAwakenCost &cost_cfg = m_rune_awaken_cost_list[m_rune_awaken_cost_count];

		if (!GetSubNodeValue(data_element, "min_times", cost_cfg.min_times) || cost_cfg.min_times < 0 || cost_cfg.min_times != last_times + 1)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "max_times", cost_cfg.max_times) || cost_cfg.max_times < 0 || cost_cfg.max_times < cost_cfg.min_times)
		{
			return -3;
		}
		last_times = cost_cfg.max_times;

		if (!GetSubNodeValue(data_element, "gold_cost", cost_cfg.gold_cost) || cost_cfg.gold_cost <= 0)
		{
			return -4;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("common_awaken_item");
		if (NULL == item_element)
		{
			return -5;
		}

		if (!cost_cfg.common_awaken_item.ReadConfig(item_element))
		{
			return -6;
		}

		m_rune_awaken_cost_count++;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitZhulingGradeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		RuneZhulingGradeConfig cfg;

		if (!GetSubNodeValue(data_element, "index", cfg.fuwen_index) || cfg.fuwen_index < 0)
		{
			return -10001;
		}

		int grade = 0;
		if (!GetSubNodeValue(data_element, "grade", grade) || grade < 0)
		{
			return -10002;
		}
		cfg.grade = grade;

		if (!GetSubNodeValue(data_element, "need_bless", cfg.up_grade_need_bless) || cfg.up_grade_need_bless <= 0)
		{
			return -10003;
		}

		if (GetSubNodeValue(data_element, "maxhp", cfg.maxhp) && cfg.maxhp < 0)
		{
			return -101;
		}
		if (GetSubNodeValue(data_element, "gongji", cfg.gongji) && cfg.gongji < 0)
		{
			return -102;
		}
		if (GetSubNodeValue(data_element, "fangyu", cfg.fangyu) && cfg.fangyu < 0)
		{
			return -103;
		}
		if (GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) && cfg.mingzhong < 0)
		{
			return -104;
		}
		if (GetSubNodeValue(data_element, "shanbi", cfg.shanbi) && cfg.shanbi < 0)
		{
			return -105;
		}
		if (GetSubNodeValue(data_element, "baoji", cfg.baoji) && cfg.baoji < 0)
		{
			return -107;
		}
		if (GetSubNodeValue(data_element, "jianren", cfg.jianren) && cfg.jianren < 0)
		{
			return -108;
		}

		if (GetSubNodeValue(data_element, "special_add", cfg.special_add) && cfg.special_add < 0)
		{
			return -109;
		}

		if (GetSubNodeValue(data_element, "is_broadcast", cfg.is_broadcast) && cfg.is_broadcast < 0)
		{
			return -110;
		}

		m_zhuling_grade_cfg_list.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitZhulingSlotCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_zhuling_slot_cfg_total_weight = 0;
	m_zhuling_slot_cfg_count = 0;

	while (NULL != data_element)
	{
		if (m_zhuling_slot_cfg_count >= RUNESYSTEM_ZHULING_MAX_SLOT_CFG)
		{
			return -10001;
		}

		int index = 0;
		if (!GetSubNodeValue(data_element, "index", index) || index != m_zhuling_slot_cfg_count)
		{
			return -10002;
		}

		RuneZhulingSlotConfig &cfg = m_zhuling_slot_cfg_list[index];
		if (!GetSubNodeValue(data_element, "weight", cfg.weight) || cfg.weight <= 0)
		{
			return -10003;
		}
		m_zhuling_slot_cfg_total_weight += cfg.weight;

		if (!GetSubNodeValue(data_element, "param1", cfg.param1) || cfg.param1 == 0)
		{
			return -10004;
		}

		if (!GetSubNodeValue(data_element, "type", cfg.type) || cfg.type < 0)
		{
			return -10005;
		}

		++m_zhuling_slot_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	if (m_zhuling_slot_cfg_total_weight <= 0 || m_zhuling_slot_cfg_count <= 0)
	{
		return -99999;
	}

	return 0;
}

int RuneSystemCfg::InitRuneLevelOpenCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_rune_level = 0;

	while (NULL != data_element)
	{
		if (m_rune_level_open_cfg_count >= RUNE_SYSTEM_RUNE_MAX_LEVEL)
		{
			return -10001;
		}

		RuneLevelOpenCfg &rune_level_open_cfg = rune_level_open_cfg_list[m_rune_level_open_cfg_count];

		if (!GetSubNodeValue(data_element, "rune_level", rune_level_open_cfg.rune_level) || rune_level_open_cfg.rune_level <= last_rune_level)
		{
			return -1;
		}
		last_rune_level = rune_level_open_cfg.rune_level;

		if (!GetSubNodeValue(data_element, "need_rune_tower_layer", rune_level_open_cfg.need_rune_tower_layer) || rune_level_open_cfg.need_rune_tower_layer < 0)
		{
			return -2;
		}

		++m_rune_level_open_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int RuneSystemCfg::InitSpecialRuneAttrCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}


	while (NULL != data_element)
	{
		SpecialRuneAttrConfig cfg;

		if (!GetSubNodeValue(data_element, "special_rune_id", cfg.special_rune_id) || cfg.special_rune_id <= 0)
		{
			return -10001;
		}

		if (!GetSubNodeValue(data_element, "add_attributes_0", cfg.add_attributes_0) || cfg.add_attributes_0 < 0)
		{
			return -10002;
		}

		if (!GetSubNodeValue(data_element, "add_attributes_1", cfg.add_attributes_1) || cfg.add_attributes_1 < 0)
		{
			return -10003;
		}

		if (!GetSubNodeValue(data_element, "add_attributes_2", cfg.add_attributes_2) || cfg.add_attributes_2 < 0)
		{
			return -10004;
		}	

		if (!GetSubNodeValue(data_element, "attr_percent", cfg.attr_percent) || cfg.attr_percent <= 0)
		{
			return -10005;
		}
	
		m_special_rune_attr_cfg_list.push_back(cfg);
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}
const RuneSystemSlotOpenCfg * RuneSystemCfg::GetSlotOpenCfg(int pass_layer)
{
	if (pass_layer < 0)
	{
		return NULL;
	}

	for (int i = (int)m_slot_open_cfg_vec.size() - 1; i >= 0; --i)
	{
		if (pass_layer >= m_slot_open_cfg_vec[i].need_pass_layer)
		{
			return &m_slot_open_cfg_vec[i];
		}
	}

	return NULL;
}

const RuneSystemJiLianSlotOpenCfg * RuneSystemCfg::GetJiLianSlotOpenCfg(int seq)
{
	if (seq < 0 || seq >= (int)m_jilian_slot_open_cfg_vec.size())
	{
		return NULL;
	}

	return &m_jilian_slot_open_cfg_vec[seq];
}


const RuneSystemRuneFetchCfg * RuneSystemCfg::GetRuneFetchCfg(ItemID rune_id)
{
	RuneSystemRuneFetchCfgMapIt it = m_rune_fetch_cfg_map.find(rune_id);
	if (it != m_rune_fetch_cfg_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const RuneSystemAttrCfg * RuneSystemCfg::GetAttrCfg(int quality, int type, int level)
{
	if (quality  < RUNE_QUALITY_KIND_WHITE || quality >= RUNE_QUALITY_KIND_MAX ||
		type < RUNE_TYPE_GONGJI || type >= RUNE_TYPE_MAX || level <= 0)
	{
		return NULL;
	}

	long long key = ConvertParamToLongLong(quality, type, level);
	RuneSystemAttrCfgMapIt it = m_attr_cfg_map.find(key);
	if (it != m_attr_cfg_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const RuneSystemRealIdCfg * RuneSystemCfg::GetRealIdCfg(ItemID rune_id)
{
	RuneSystemRealIdCfgMapIt it = m_real_id_cfg_map.find(rune_id);
	if (it != m_real_id_cfg_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const RuneSystemComposeCfg * RuneSystemCfg::GetComposeCfg(ItemID rune1_id, ItemID rune2_id)
{
	long long key = ConvertParamToLongLong(rune1_id, rune2_id);
	RuneSystemComposeCfgMapIt it = m_compose_cfg_map.find(key);
	if (it != m_compose_cfg_map.end())
	{
		return &it->second;
	}

	return NULL;
}

void RuneSystemCfg::GetOpenRuneId(int pass_layer, std::set<ItemID> &rune_id_set)
{
	for (RuneSystemRuneFetchCfgMapIt it = m_rune_fetch_cfg_map.begin(); it != m_rune_fetch_cfg_map.end(); ++it)
	{
		if (it->second.in_layer_open <= pass_layer)
		{
			rune_id_set.insert(it->first);
		}
	}
}

ItemID RuneSystemCfg::GetOpenBoxGetItemId(int box_type, int level_limit)
{
	if (box_type <= RUNE_BOX_TYPE_INVALID || box_type >= RUNE_BOX_TYPE_MAX)
	{
		return 0;
	}

	if (int(m_open_box_cfg_map.size()) <= 0)
	{
		return 0;
	}

	switch (box_type)
	{
	case RUNE_BOX_TYPE_JINGHUA:
	{
		int total_weight = 0;
		for (RuneSystemOpenBoxCfgMapIt it = m_open_box_cfg_map.begin(); it != m_open_box_cfg_map.end(); ++it)
		{
			if (it->second.in_layer_open <= level_limit)
			{
				total_weight += it->second.weight_jinghua_box;
			}
		}

		if (total_weight <= 0)
		{
			return 0;
		}

		int rand_num = rand() % total_weight;

		for (RuneSystemOpenBoxCfgMapIt it = m_open_box_cfg_map.begin(); it != m_open_box_cfg_map.end(); ++it)
		{
			if (it->second.in_layer_open <= level_limit)
			{
				if (rand_num < it->second.weight_jinghua_box)
				{
					return it->first;
				}
				else
				{
					rand_num -= it->second.weight_jinghua_box;
				}
			}
		}
	}
	break;

	case RUNE_BOX_TYPE_RUNE_AND_JINGHUA:
	{
		int total_weight = 0;
		for (RuneSystemOpenBoxCfgMapIt it = m_open_box_cfg_map.begin(); it != m_open_box_cfg_map.end(); ++it)
		{
			if (it->second.in_layer_open <= level_limit)
			{
				total_weight += it->second.weight_rune_box;
			}
		}

		if (total_weight <= 0)
		{
			return 0;
		}

		int rand_num = rand() % total_weight;

		for (RuneSystemOpenBoxCfgMapIt it = m_open_box_cfg_map.begin(); it != m_open_box_cfg_map.end(); ++it)
		{
			if (it->second.in_layer_open <= level_limit)
			{
				if (rand_num < it->second.weight_rune_box)
				{
					return it->first;
				}
				else
				{
					rand_num -= it->second.weight_rune_box;
				}
			}
		}
	}
	break;

	default:
		break;
	}

	return 0;
}

long long RuneSystemCfg::GetLevelConsumeTotalJinghua(int quality, int type, int level)
{
	long long jinghua = 0;
	for (int i = 1; i <= level; ++i)
	{
		long long key = ConvertParamToLongLong(quality, type, i);
		RuneSystemAttrCfgMapIt it = m_attr_cfg_map.find(key);
		if (it != m_attr_cfg_map.end())
		{
			jinghua += it->second.uplevel_need_jinghua;
		}
	}

	return jinghua;
}

int RuneSystemCfg::GetRuneIdByQualityAndTypeCfg(int quality, int type)
{
	ItemID rune_id = 0;
	for (RuneSystemRealIdCfgMapIt it = m_real_id_cfg_map.begin(); it != m_real_id_cfg_map.end(); ++it)
	{
		if (quality == it->second.quality && type == it->second.type)
		{
			rune_id = it->first;
		}
	}

	return rune_id;
}

RuneSystemAwakenLimitCfg * RuneSystemCfg::GetAwakenLimitByLevel(int level)
{
	if (level < 0) return NULL;

	for(int i = 0; i < m_rune_awaken_count && i < RUNESYSTEM_AWAKEN_LIMIT_MAX_COUNT; i++)
	{
		RuneSystemAwakenLimitCfg &limit_cfg = m_rune_awaken_limit_list[i];

		if (limit_cfg.min_level <= level && level <= limit_cfg.max_level)
		{
			return &limit_cfg;
		}
	}

	return NULL;
}

RuneAwakenCost * RuneSystemCfg::GetAwakenCostByTimes(int times)
{
	if (times < 0) return NULL;

	for (int i = 0; i < m_rune_awaken_cost_count && i < RUNESYSTEM_AWAKEN_COST_MAX_COUNT; i++)
	{
		RuneAwakenCost &cost_cfg = m_rune_awaken_cost_list[i];

		if (cost_cfg.min_times <= times && times <= cost_cfg.max_times)
		{
			return &cost_cfg;
		}
	}

	return NULL;
}

const RuneZhulingGradeConfig * RuneSystemCfg::GetZhulingGradeCfg(int fuwen_index, int grade) const
{
	if (grade < 0 || fuwen_index < 0 || fuwen_index >= RUNE_SYSTEM_SLOT_MAX_NUM) return NULL;

	for (int i = 0; i < (int)m_zhuling_grade_cfg_list.size(); ++ i)
	{
		if (m_zhuling_grade_cfg_list[i].fuwen_index == fuwen_index && m_zhuling_grade_cfg_list[i].grade == grade)
		{
			return &m_zhuling_grade_cfg_list[i];
		}
	}

	return NULL;
}

const RuneZhulingSlotConfig * RuneSystemCfg::GetZhulingSlotCfg(int index) const
{
	if (index < 0 || index >= m_zhuling_slot_cfg_count)
	{
		return NULL;
	}

	return  &m_zhuling_slot_cfg_list[index];
}

const RuneLevelOpenCfg * RuneSystemCfg::GetRuneLevelOpenCfg(int rune_level) const
{
	for (int i = 0; i < m_rune_level_open_cfg_count && i < RUNE_SYSTEM_RUNE_MAX_LEVEL; ++i)
	{
		if (rune_level < rune_level_open_cfg_list[i].rune_level)
		{
			return &rune_level_open_cfg_list[i];
		}
	}

	return nullptr;
}
const SpecialRuneAttrConfig * RuneSystemCfg::GetSpecialRuneAttrCfg(int special_rune_id) const
{
	if (special_rune_id < 0)
	{
		return nullptr;
	}
	for(const SpecialRuneAttrConfig &cfg  : m_special_rune_attr_cfg_list)
	{	
		if (cfg.special_rune_id == special_rune_id)
		{
			return &cfg;
		}
	}

	return nullptr;
}