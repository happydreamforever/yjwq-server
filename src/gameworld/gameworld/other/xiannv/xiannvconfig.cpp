#include "xiannvconfig.hpp"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "gameworld/checkresourcecenter.hpp"
#include "skill/skillpool.hpp"

XiannvConfig::XiannvConfig(): m_shengwu_max_id(0), m_shengwu_chou_comsume_count(0), m_chou_ling_consume_cfg_count(0)
{
}

XiannvConfig::~XiannvConfig()
{

}

bool XiannvConfig::Init(std::string configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	// ∆‰À˚≈‰÷√
	LOAD_CONFIG("other", InitOtherCfg);

	// œ…≈Æª˘¥°≈‰÷√
	LOAD_CONFIG("xiannv", InitBaseCfg);
	// …˝º∂≈‰÷√
	LOAD_CONFIG("level_attr", InitLevelCfg);
	// ◊ ÷ ≈‰÷√
	LOAD_CONFIG("zizhi_attr", InitZiZhiCfg);
	// ª√ªØ≈‰÷√
	LOAD_CONFIG("huanhua", InitHuanHuaCfg);
	// ª√ªØ…˝º∂≈‰÷√
	LOAD_CONFIG("huanhua_level_attr", InitHuanHuaLevelCfg);

	// ººƒ‹≈‰÷√
	LOAD_CONFIG("skill_cfg", InitSkillCfg);
	//  •ŒÔ≈‰÷√
	LOAD_CONFIG("shengwu_cfg", InitShengwuInfoCfg);
	//  •ŒÔœ˚∫ƒ≈‰÷√
	LOAD_CONFIG("shengwu_chou_comsume", InitShengwuChouConsumeCfg);
	// æ≠—È≈‰÷√
	LOAD_CONFIG("exp_cfg", InitExpCfg);
	// π≤√˘≈‰÷√
	LOAD_CONFIG("gongming_cfg", InitGongmingCfg);
	// “¿¿µ≈‰÷√
	LOAD_CONFIG("grid_depend_cfg", InitGridDependCfg);
	// √Ÿ¡È≈‰÷√
	LOAD_CONFIG("chou_ling_cfg", InitChouLingCfg);
	// √Ÿ¡Èœ˚∫ƒ≈‰÷√
	LOAD_CONFIG("chou_ling_consume", InitChouLingConsumeCfg);

	return true;
}

const XiannvBaseCfg::ConfigItem * XiannvConfig::GetBaseCfg(int xiannv_id) const
{
	if (xiannv_id < 0 || xiannv_id >= MAX_XIANNV_COUNT)
	{
		return NULL;
	}

	return &m_base_cfg.cfg_list[xiannv_id];
}

const XiannvLevelCfg::ConfigItem * XiannvConfig::GetLevelCfg(int xiannv_id, int level) const
{
	if (xiannv_id < 0 || xiannv_id >= MAX_XIANNV_COUNT || level <= 0 || level > MAX_XIANNV_LEVEL)
	{
		return NULL;
	}

	return &m_level_cfg.cfg_list[xiannv_id][level];
}

const XiannvHuanHuaLevelCfg::ConfigItem * XiannvConfig::GetHuanHuaLevelCfg(int huanhua_id, int level) const
{
	if (huanhua_id < 0 || huanhua_id >= MAX_XIANNV_HUANHUA_COUNT || level <= 0 || level > MAX_XIANNV_HUANHUA_LEVEL)
	{
		return NULL;
	}

	if (m_huanhua_level_cfg.cfg_list[huanhua_id][level].level > 0)
	{
		return &m_huanhua_level_cfg.cfg_list[huanhua_id][level];
	}

	return NULL;
}

const NvshenShengwuSkillCfg::SkillItem * XiannvConfig::GetShengwuSkillCfg(int skill_id, int skill_level) const
{
	if (skill_id <= 0 || skill_id >= XIANNV_SHENGWU_SKILL_TYPE_COUNT)
	{
		return NULL;
	}

	const NvshenShengwuSkillCfg &skill_cfg = m_skill_cfg_list[skill_id];
	if (skill_level <= 0 || skill_level > skill_cfg.max_level || skill_level > NvshenShengwuSkillCfg::MAX_SKILL_LEVEL)
	{
		return NULL;
	}

	return &skill_cfg.level_cfg_list[skill_level];
}

const NvshenShengwuExpChouCfg * XiannvConfig::GetShengwuExpChouCfg(int chou_type) const
{
	if (chou_type < NvshenShengwuExpChouCfg::CHOU_TYPE_NORMAL || chou_type >= NvshenShengwuExpChouCfg::CHOU_TYPE_COUNT)
	{
		return NULL;
	}

	return &m_chou_exp_cfg_list[chou_type];
}

const NvshenShengwuInfoCfg::ShengwuItem * XiannvConfig::GetShengwuCfg(int shengwu_id, int shengwu_level) const
{
	if (shengwu_id < 0 || shengwu_id > XIANNV_SHENGWU_MAX_ID || shengwu_id > m_shengwu_max_id)
	{
		return NULL;
	}

	const NvshenShengwuInfoCfg &shengwu_cfg = m_shengwu_info_cfg_list[shengwu_id];
	if (shengwu_level < 0 || shengwu_level > shengwu_cfg.max_level)
	{
		return NULL;
	}

	return &shengwu_cfg.level_cfg_list[shengwu_level];
}

const NvshenShengwuChouConsumeCfg* XiannvConfig::GetShengwuChouConsumeCfg(int level) const
{
	if (level < 0 || level > NvshenShengwuInfoCfg::MAX_LEVEL) return NULL;

	for (int i = 0; i < m_shengwu_chou_comsume_count && i < XIANNV_SHENGWU_CHOU_COMSUEM_MAX_COUNT; i++)
	{
		const NvshenShengwuChouConsumeCfg &cfg = m_shengwu_chou_comsuem_list[i];
		if (cfg.min_level <= level && cfg.max_level >= level)
		{
			return &cfg;
		}
	}

	return NULL;
}

const NvshenShengwuGongmingCfg::ItemCfg * XiannvConfig::GetGongmingGridCfg(int grid_id, int level) const
{
	if (grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
	{
		return NULL;
	}

	const NvshenShengwuGongmingCfg &grid_cfg = m_grid_cfg_list[grid_id];
	if (level < 0 || level > NvshenShengwuGongmingCfg::MAX_LEVEL || level > grid_cfg.max_level)
	{
		return NULL;
	}

	return &grid_cfg.level_cfg_list[level];
}

const std::set<int> * XiannvConfig::GetGridDependCfg(int grid) const
{
	std::map<int, std::set<int> >::const_iterator it = m_grid_depend_list_map.find(grid);
	if (m_grid_depend_list_map.end() == it)
	{
		return NULL;
	}

	return &it->second;
}

const NvshenShengwuChouLingCfg * XiannvConfig::GetChouLingCfg(int cur_ling_count) const
{
	if (cur_ling_count < 0 || cur_ling_count > NvshenShengwuChouLingCfg::MAX_LING_CFG_COUNT)
	{
		return NULL;
	}

	return &m_chou_ling_cfg_list[cur_ling_count];
}

const int XiannvConfig::GetChouLingConsumeGold(int chou_ling_times) const
{
	for (int i = m_chou_ling_consume_cfg_count - 1; i >= 0; --i)
	{
		if (chou_ling_times >= m_chou_ling_consume_cfg_list[i].chou_ling_times)
		{
			return m_chou_ling_consume_cfg_list[i].consume_gold;
		}
	}

	return INT_MAX;
}

const XiannvZiZhiCfg::ConfigItem * XiannvConfig::GetZiZhiCfg(int xiannv_id, int level) const
{
	if (xiannv_id < 0 || xiannv_id >= MAX_XIANNV_COUNT || level <= 0 || level > MAX_XIANNV_ZIZHI)
	{
		return NULL;
	}

	return &m_zizhi_cfg.cfg_list[xiannv_id][level];
}

const XiannvHuanHuaCfg::ConfigItem * XiannvConfig::GetHuanHuaCfg(int huanhua_id) const
{
	if (huanhua_id < 0 || huanhua_id > m_huanhua_cfg.huanhua_count || huanhua_id >= MAX_XIANNV_HUANHUA_COUNT)
	{
		return NULL;
	}

	return &m_huanhua_cfg.cfg_list[huanhua_id];
}

int XiannvConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	if (!GetSubNodeValue(dataElement, "main_percent", m_other_cfg.main_percent) || m_other_cfg.main_percent < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "aid_percent", m_other_cfg.aid_percent) || m_other_cfg.aid_percent < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "idle_percent", m_other_cfg.idle_percent) || m_other_cfg.idle_percent < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "rename_consume_gold", m_other_cfg.rename_consume_gold) || m_other_cfg.rename_consume_gold < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "chou_ling_free_times", m_other_cfg.chou_ling_free_times) || m_other_cfg.chou_ling_free_times < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "double_ling_gold", m_other_cfg.double_ling_gold) || m_other_cfg.double_ling_gold <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "fetch_ling_time", m_other_cfg.fetch_ling_time) || m_other_cfg.fetch_ling_time < 0)
	{
		return -9;
	}
	if (!GetSubNodeValue(dataElement, "special_xiannv_free_open_time_limit", m_other_cfg.special_xiannv_free_open_time_limit) || m_other_cfg.special_xiannv_free_open_time_limit < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "activate_xiannv_id", m_other_cfg.activate_xiannv_id) || m_other_cfg.activate_xiannv_id < 0)
	{
		return -11;
	}

	TiXmlElement *item_element = dataElement->FirstChildElement("activate_card");
	if (NULL == item_element)
	{
		return -12;
	}

	if (!m_other_cfg.special_xiannv_activate_card.ReadConfig(item_element))
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "activate_card_cost", m_other_cfg.special_xiannv_activate_card_cost) || m_other_cfg.special_xiannv_activate_card_cost <= 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "special_xiannv_id", m_other_cfg.special_xiannv_id) || m_other_cfg.special_xiannv_id < 0)
	{
		return -15;
	}
	
	if (!GetSubNodeValue(dataElement, "attr_percent", m_other_cfg.special_xiannv_attr_percent) || m_other_cfg.special_xiannv_attr_percent < 0)
	{
		return -16;
	}
	
	if (!GetSubNodeValue(dataElement, "small_target_need_activate_xiannv_id", m_other_cfg.small_target_need_activate_xiannv_id) || m_other_cfg.small_target_need_activate_xiannv_id < 0)
	{
		return -17;
	}

	TiXmlElement *small_target_item_element = dataElement->FirstChildElement("small_target_reward_item");
	if (NULL == small_target_item_element)
	{
		return -18;
	}

	if (!m_other_cfg.small_target_reward_item.ReadConfig(small_target_item_element))
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "small_target_buy_reward_item_cost", m_other_cfg.small_target_buy_reward_item_cost) || m_other_cfg.small_target_buy_reward_item_cost <= 0)
	{
		return -20;
	}

	//if (!GetSubNodeValue(dataElement, "huanhua_num", m_other_cfg.huanhua_num) || m_other_cfg.huanhua_num <= 0)
	//{
	//	return -20;
	//}

	//if (!GetSubNodeValue(dataElement, "special_cap_add", m_other_cfg.special_cap_add) || m_other_cfg.special_cap_add < 0)
	//{
	//	return -20;
	//}
	return 0; 
}

int XiannvConfig::InitBaseCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_id = -1;

	while (NULL != dataElement)
	{
		int id = 0;
		if (!GetSubNodeValue(dataElement, "id", id) || id != last_id + 1 || id >= MAX_XIANNV_COUNT)
		{
			return -1;
		}
		last_id = id;

		XiannvBaseCfg::ConfigItem &cfg = m_base_cfg.cfg_list[id];

		std::string xiannv_name;
		if (!GetSubNodeValue(dataElement, "name", xiannv_name))
		{
			return -11;
		}
		if (xiannv_name.length() >= sizeof(cfg.xiannv_name))
		{
			return -12;
		}
		memcpy(cfg.xiannv_name, xiannv_name.c_str(), (int)xiannv_name.length());
		cfg.xiannv_name[xiannv_name.length()] = 0;

		if (!GetSubNodeValue(dataElement, "active_item", cfg.active_item_id) || NULL == ITEMPOOL->GetItem(cfg.active_item_id)) 
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "skill_id", cfg.skill_id) || cfg.skill_id < 0 || cfg.skill_id >= SkillPool::MAX_SKILL_ID)
		{
			return -14;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_xiannv_id = 0;
	int last_level = 0;
	while (NULL != dataElement)
	{
		int id = 0;
		if (!GetSubNodeValue(dataElement, "xiannv_id", id) || id < 0 || id >= MAX_XIANNV_COUNT)
		{
			return -1;
		}

		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level <= 0 || level > MAX_XIANNV_LEVEL)
		{
			return -2;
		}

		XiannvLevelCfg::ConfigItem &cfg = m_level_cfg.cfg_list[id][level];
		if (0 != cfg.level)
		{
			return -100;
		}

		if (last_xiannv_id != id && last_level != MAX_XIANNV_LEVEL)
		{
			return -1000;
		}

		last_xiannv_id = id;
		last_level = level;

		cfg.id = id;
		cfg.level = level;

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

		if (!GetSubNodeValue(dataElement, "xiannv_gongji", cfg.xiannv_gongji) || cfg.xiannv_gongji < 0) 
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	if (last_level != MAX_XIANNV_LEVEL)
	{
		return -1001;
	}

	return 0;
}


int XiannvConfig::InitZiZhiCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int id = 0;
		if (!GetSubNodeValue(dataElement, "xiannv_id", id) || id < 0 || id >= MAX_XIANNV_COUNT)
		{
			return -1;
		}

		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level <= 0 || level > MAX_XIANNV_LEVEL)
		{
			return -2;
		}

		XiannvZiZhiCfg::ConfigItem &cfg = m_zizhi_cfg.cfg_list[id][level];
		if (0 != cfg.level)
		{
			return -100;
		}

		cfg.id = id;
		cfg.level = level;

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_id", cfg.uplevel_stuff_id) || NULL == ITEMPOOL->GetItem(cfg.uplevel_stuff_id))
		{
			return -101;
		}

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_num", cfg.uplevel_stuff_num) || cfg.uplevel_stuff_num <= 0)
		{
			return -102;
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

		if (!GetSubNodeValue(dataElement, "xiannv_gongji", cfg.xiannv_gongji) || cfg.xiannv_gongji < 0)
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitHuanHuaCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	m_huanhua_cfg.huanhua_count = 0;

	while (NULL != dataElement)
	{
		int id = 0;
		if (!GetSubNodeValue(dataElement, "id", id) || id < 0 || id >= MAX_XIANNV_HUANHUA_COUNT)
		{
			return -1;
		}

		if (id != m_huanhua_cfg.huanhua_count)
		{
			return -2;
		}

		XiannvHuanHuaCfg::ConfigItem &cfg = m_huanhua_cfg.cfg_list[id];
		cfg.id = id;

		if (!GetSubNodeValue(dataElement, "xiannv_gongji", cfg.xiannv_gongji) || cfg.xiannv_gongji < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "active_item", cfg.active_item_id) || NULL == ITEMPOOL->GetItem(cfg.active_item_id))
		{
			return -11;
		}

		m_huanhua_cfg.huanhua_count++;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitHuanHuaLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int id = 0;
		if (!GetSubNodeValue(dataElement, "huanhua_id", id) || id < 0 || id >= MAX_XIANNV_HUANHUA_COUNT)
		{
			return -1;
		}

		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level <= 0 || level > MAX_XIANNV_HUANHUA_LEVEL)
		{
			return -2;
		}

		XiannvHuanHuaLevelCfg::ConfigItem &cfg = m_huanhua_level_cfg.cfg_list[id][level];
		if (0 != cfg.level)
		{
			return -100;
		}

		cfg.id = id;
		cfg.level = level;

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_id", cfg.uplevel_stuff_id) || NULL == ITEMPOOL->GetItem(cfg.uplevel_stuff_id)) 
		{
			return -101;
		}

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_num", cfg.uplevel_stuff_num) || cfg.uplevel_stuff_num <= 0) 
		{
			return -102;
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

		if (!GetSubNodeValue(dataElement, "xiannv_gongji", cfg.xiannv_gongji) || cfg.xiannv_gongji < 0) 
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int pre_skill_id = 0;
	while (NULL != data_element)
	{
		int skill_id = 0;
		if (!GetSubNodeValue(data_element, "skill_id", skill_id) || skill_id <= 0 || skill_id >= XIANNV_SHENGWU_SKILL_TYPE_COUNT)
		{
			return -1;
		}

		if (skill_id != pre_skill_id && skill_id != pre_skill_id + 1)
		{
			return -2;
		}
		pre_skill_id = skill_id;

		NvshenShengwuSkillCfg &skill_cfg = m_skill_cfg_list[skill_id];
		skill_cfg.skill_id = skill_id;

		if (skill_cfg.max_level >= NvshenShengwuSkillCfg::MAX_SKILL_LEVEL)
		{
			return -100;
		}

		int level = 0;
		if (!GetSubNodeValue(data_element, "level", level) || level != skill_cfg.max_level + 1)
		{
			return -3;
		}
		skill_cfg.max_level = level;

		NvshenShengwuSkillCfg::SkillItem &item_cfg = skill_cfg.level_cfg_list[level];
		item_cfg.level = level;

		if (!GetSubNodeValue(data_element, "trigger_rate", item_cfg.trigger_rate) || item_cfg.trigger_rate < 0 || item_cfg.trigger_rate > 10000)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "param_1", item_cfg.param_1) || item_cfg.param_1 < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "param_2", item_cfg.param_2) || item_cfg.param_2 < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "cool_down_ms", item_cfg.cool_down_ms) || item_cfg.cool_down_ms < 0)
		{
			return -7;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitShengwuInfoCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int pre_shengwu_id = 0;
	while (NULL != data_element)
	{
		int shengwu_id = 0;
		if (!GetSubNodeValue(data_element, "shengwu_id", shengwu_id) || shengwu_id < 0 || shengwu_id > XIANNV_SHENGWU_MAX_ID)
		{
			return -1;
		}

		if (shengwu_id != pre_shengwu_id && shengwu_id != pre_shengwu_id + 1)
		{
			return -2;
		}
		pre_shengwu_id = shengwu_id;
		m_shengwu_max_id = shengwu_id;

		NvshenShengwuInfoCfg &shengwu_info_cfg = m_shengwu_info_cfg_list[shengwu_id];
		shengwu_info_cfg.shengwu_id = shengwu_id;

		if (shengwu_info_cfg.max_level >= NvshenShengwuInfoCfg::MAX_LEVEL)
		{
			return -3;
		}

		int level = 0;
		if (!GetSubNodeValue(data_element, "level", level) || level != shengwu_info_cfg.max_level + 1)
		{
			return -4;
		}
		shengwu_info_cfg.max_level = level;

		NvshenShengwuInfoCfg::ShengwuItem &item_cfg = shengwu_info_cfg.level_cfg_list[level];
		item_cfg.level = level;

		if (!GetSubNodeValue(data_element, "upgrade_need_exp", item_cfg.upgrade_need_exp) || item_cfg.upgrade_need_exp <= 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "maxhp", item_cfg.maxhp) || item_cfg.maxhp < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "gongji", item_cfg.gongji) || item_cfg.gongji < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "fangyu", item_cfg.fangyu) || item_cfg.fangyu < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", item_cfg.mingzhong) || item_cfg.mingzhong < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "shanbi", item_cfg.shanbi) || item_cfg.shanbi < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(data_element, "baoji", item_cfg.baoji) || item_cfg.baoji < 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(data_element, "jianren", item_cfg.jianren) || item_cfg.jianren < 0)
		{
			return -17;
		}

		if (!GetSubNodeValue(data_element, "fujia", item_cfg.fujia) || item_cfg.fujia < 0)
		{
			return -18;
		}

		if (!GetSubNodeValue(data_element, "mianshang", item_cfg.mianshang) || item_cfg.mianshang < 0)
		{
			return -19;
		}

		if (!GetSubNodeValue(data_element, "skill_id", item_cfg.skill_id) || item_cfg.skill_id < 0)
		{
			return -20;
		}

		if (!GetSubNodeValue(data_element, "skill_level", item_cfg.skill_level) || item_cfg.skill_level < 0)
		{
			return -21;
		}

		if (!GetSubNodeValue(data_element, "is_broadcast", item_cfg.broadcast_type) || item_cfg.broadcast_type < NvshenShengwuInfoCfg::BROADCAST_TYPE_NONE || item_cfg.broadcast_type >= NvshenShengwuInfoCfg::BROADCAST_TYPE_COUNT)
		{
			return -22;
		}

		data_element = data_element->NextSiblingElement();
	}

	if (pre_shengwu_id != XIANNV_SHENGWU_MAX_ID)
	{
		return -2000;
	}

	return 0;
}

int XiannvConfig::InitShengwuChouConsumeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_shengwu_chou_comsume_count = 0;
	int last_level = -1;

	while (NULL != data_element)
	{
		if (m_shengwu_chou_comsume_count < 0 || m_shengwu_chou_comsume_count >= XIANNV_SHENGWU_CHOU_COMSUEM_MAX_COUNT)
		{
			return -1;
		}

		NvshenShengwuChouConsumeCfg &cfg = m_shengwu_chou_comsuem_list[m_shengwu_chou_comsume_count];

		if (!GetSubNodeValue(data_element, "min_level", cfg.min_level) || cfg.min_level < 0 || cfg.min_level <= last_level)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "max_level", cfg.max_level) || cfg.max_level < 0 || cfg.max_level < cfg.min_level)
		{
			return -3;
		}
		last_level = cfg.max_level;

		if (!GetSubNodeValue(data_element, "chou_exp_stuff", cfg.chou_exp_stuff) || cfg.chou_exp_stuff <= 0 || NULL == ITEMPOOL->GetItem(cfg.chou_exp_stuff))
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "chou_exp_gold", cfg.chou_exp_gold) || cfg.chou_exp_gold < 0)
		{
			return -5;
		}

		++m_shengwu_chou_comsume_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitExpCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (NULL != data_element)
	{
		int chou_type = 0;
		if (!GetSubNodeValue(data_element, "chou_type", chou_type) || chou_type < 0 || chou_type >= NvshenShengwuExpChouCfg::CHOU_TYPE_COUNT)
		{
			return -1;
		}
		NvshenShengwuExpChouCfg &chou_cfg = m_chou_exp_cfg_list[chou_type];
		chou_cfg.chou_type = chou_type;

		if (!GetSubNodeValue(data_element, "rate1_exp", chou_cfg.rate1_exp) || chou_cfg.rate1_exp < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "rate2_exp", chou_cfg.rate2_exp) || chou_cfg.rate2_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "rate3_exp", chou_cfg.rate3_exp) || chou_cfg.rate3_exp < 0)
		{
			return -4;
		}

		//rate_shengwu_list
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitGongmingCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int pre_grid_id = -1;
	while (NULL != data_element)
	{
		int grid_id = 0;
		if (!GetSubNodeValue(data_element, "grid_id", grid_id) || grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
		{
			return -1;
		}

		if (grid_id != pre_grid_id && grid_id != pre_grid_id + 1)
		{
			return -2;
		}

		pre_grid_id = grid_id;

		NvshenShengwuGongmingCfg &grid_cfg = m_grid_cfg_list[grid_id];
		grid_cfg.grid_id = grid_id;

		if (grid_cfg.max_level >= NvshenShengwuGongmingCfg::MAX_LEVEL)
		{
			return -3;
		}

		int level = 0;
		if (!GetSubNodeValue(data_element, "level", level) || level != grid_cfg.max_level + 1)
		{
			return -4;
		}
		grid_cfg.max_level = level;
		NvshenShengwuGongmingCfg::ItemCfg &item_cfg = grid_cfg.level_cfg_list[level];
		item_cfg.level = level;

		if (!GetSubNodeValue(data_element, "upgrade_need_ling", item_cfg.upgrade_need_ling) || item_cfg.upgrade_need_ling < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "maxhp", item_cfg.maxhp) || item_cfg.maxhp < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "gongji", item_cfg.gongji) || item_cfg.gongji < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "fangyu", item_cfg.fangyu) || item_cfg.fangyu < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", item_cfg.mingzhong) || item_cfg.mingzhong < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "shanbi", item_cfg.shanbi) || item_cfg.shanbi < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(data_element, "baoji", item_cfg.baoji) || item_cfg.baoji < 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(data_element, "jianren", item_cfg.jianren) || item_cfg.jianren < 0)
		{
			return -17;
		}

		if (!GetSubNodeValue(data_element, "fujia", item_cfg.fujia) || item_cfg.fujia < 0)
		{
			return -18;
		}

		if (!GetSubNodeValue(data_element, "mianshang", item_cfg.mianshang) || item_cfg.mianshang < 0)
		{
			return -19;
		}

		if (!GetSubNodeValue(data_element, "skill_id", item_cfg.skill_id) || item_cfg.skill_id < 0)
		{
			return -20;
		}

		if (!GetSubNodeValue(data_element, "trigger_rate", item_cfg.trigger_rate) || item_cfg.trigger_rate < 0 || item_cfg.trigger_rate > 10000)
		{
			return -21;
		}

		if (!GetSubNodeValue(data_element, "param_1", item_cfg.param_1) || item_cfg.param_1 < 0)
		{
			return -22;
		}

		if (!GetSubNodeValue(data_element, "param_2", item_cfg.param_2) || item_cfg.param_2 < 0)
		{
			return -23;
		}

		if (!GetSubNodeValue(data_element, "cool_down_ms", item_cfg.cool_down_ms) || item_cfg.cool_down_ms < 0)
		{
			return -24;
		}
		
		if (!GetSubNodeValue(data_element, "capbility", item_cfg.capbility) || item_cfg.capbility < 0)
		{
			return -25;
		}
		
		if (!GetSubNodeValue(data_element, "attr_percent", item_cfg.attr_percent) || item_cfg.attr_percent < 0)
		{
			return -26;
		}

		int is_broadcast = 0;
		if (!GetSubNodeValue(data_element, "is_broadcast", is_broadcast) || is_broadcast < 0)
		{
			return -27;
		}
		item_cfg.is_broadcast = (is_broadcast > 0);

		data_element = data_element->NextSiblingElement();
	}

	if (pre_grid_id != XIANNV_SHENGWU_GONGMING_MAX_GRID_ID) // —œ∏ÒºÏ≤‚∏Ò◊”≈‰÷√∏ˆ ˝
	{
		return -2000;
	}

	return 0;
}

int XiannvConfig::InitGridDependCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (NULL != data_element)
	{
		int grid_id = 0;
		if (!GetSubNodeValue(data_element, "grid_id", grid_id) || grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
		{
			return -1;
		}

		std::set<int> &depend_list = m_grid_depend_list_map[grid_id];

		if (!GetSubNodeValue(data_element, "grid_id1", grid_id) || grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
		{
			return -2;
		}
		depend_list.insert(grid_id);

		if (GetSubNodeValue(data_element, "grid_id2", grid_id))
		{
			if (grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
			{
				return -3;
			}

			depend_list.insert(grid_id);
		}

		if (GetSubNodeValue(data_element, "grid_id3", grid_id))
		{
			if (grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
			{
				return -4;
			}

			depend_list.insert(grid_id);
		}

		if (GetSubNodeValue(data_element, "grid_id4", grid_id))
		{
			if (grid_id < 0 || grid_id > XIANNV_SHENGWU_GONGMING_MAX_GRID_ID)
			{
				return -5;
			}

			depend_list.insert(grid_id);
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitChouLingCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int cur_ling_count = 0;
	while (NULL != data_element)
	{
		if (cur_ling_count >= NvshenShengwuChouLingCfg::MAX_LING_CFG_COUNT)
		{
			return -1;
		}

		int ling_count = 0;
		if (!GetSubNodeValue(data_element, "ling_count", ling_count) || ling_count != cur_ling_count)
		{
			return -2;
		}

		NvshenShengwuChouLingCfg &ling_cfg = m_chou_ling_cfg_list[ling_count];
		ling_cfg.ling_count = ling_count;

		if (!GetSubNodeValue(data_element, "ling_value", ling_cfg.ling_value) || ling_cfg.ling_value <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gold_rate", ling_cfg.gold_rate) || ling_cfg.gold_rate <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "free_rate", ling_cfg.free_rate) || ling_cfg.free_rate <= 0)
		{
			return -6;
		}
		
		++cur_ling_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int XiannvConfig::InitChouLingConsumeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_chou_ling_consume_cfg_count = 0;
	int pre_chou_times = -1;

	while (NULL != data_element)
	{
		if (m_chou_ling_consume_cfg_count >= NvshenShengwuChouLingConsumeCfg::MAX_CFG_COUNT)
		{
			return -1;
		}

		NvshenShengwuChouLingConsumeCfg &consume_cfg = m_chou_ling_consume_cfg_list[m_chou_ling_consume_cfg_count];
		if (!GetSubNodeValue(data_element, "chou_ling_times", consume_cfg.chou_ling_times) || consume_cfg.chou_ling_times <= pre_chou_times)
		{
			return -2;
		}
		pre_chou_times = consume_cfg.chou_ling_times;

		if (!GetSubNodeValue(data_element, "consume_gold", consume_cfg.consume_gold) || consume_cfg.consume_gold <= 0)
		{
			return -3;
		}

		++m_chou_ling_consume_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}