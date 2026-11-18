#include "crossshenwubossconfig.hpp"
#include "servercommon/configcommon.h"
#include <set>

CrossShenwuBossConfig::CrossShenwuBossConfig()
{

}

CrossShenwuBossConfig::~CrossShenwuBossConfig()
{

}

CrossShenwuBossConfig & CrossShenwuBossConfig::Instance()
{
	static CrossShenwuBossConfig _instance;
	return _instance;
}

bool CrossShenwuBossConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad CrossShenwuBossConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// ÆäËûÅäÖÃ
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ²ãÅäÖÃ
		TiXmlElement *layer_element = RootElement->FirstChildElement("layer");
		if (NULL == layer_element)
		{
			*err = path + ": xml node error in [config->layer]";
			return false;
		}

		iRet = this->InitLayerCfg(layer_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitLayerCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ÏûºÄÅäÖÃ
		TiXmlElement *cost_element = RootElement->FirstChildElement("cost");
		if (NULL == cost_element)
		{
			*err = path + ": xml node error in [config->cost]";
			return false;
		}

		iRet = this->InitBuyCostCfg(cost_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitBuyCostCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ¹ÖÎïÅäÖÃ
		TiXmlElement *cost_element = RootElement->FirstChildElement("monster");
		if (NULL == cost_element)
		{
			*err = path + ": xml node error in [config->monster]";
			return false;
		}

		iRet = this->InitMonsterCfg(cost_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMonsterCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int CrossShenwuBossConfig::GetSceneIdList(int scene_id_list[CROSS_SHENWU_BOSS_MAX_LAYER])
{
	int count = 0;

	for (int i = 0; i < m_layer_cfg_count && i < CROSS_SHENWU_BOSS_MAX_LAYER; i++)
	{
		if (m_layer_cfg_list[i].scene_id > 0)
		{
			scene_id_list[count++] = m_layer_cfg_list[i].scene_id;
		}
	}

	return count;
}

const CrossShenwuBossLayerConfig * CrossShenwuBossConfig::GetLayerCfg(int scene_id)
{
	for (int i = 0; i < m_layer_cfg_count && i < CROSS_SHENWU_BOSS_MAX_LAYER; ++i)
	{
		if (m_layer_cfg_list[i].scene_id == scene_id)
		{
			return &m_layer_cfg_list[i];
		}
	}

	return nullptr;
}

const CrossShenwuBuyCostConfig * CrossShenwuBossConfig::GetBuyCostCfg(int weary_val)
{
	for (int i = 0; i < m_cost_cfg_count && i < CROSS_SHENWU_BOSS_COST_CFG_MAX_COUNT; ++i)
	{
		if (weary_val <= m_cost_cfg_list[i].weary_val)
		{
			return &m_cost_cfg_list[i];
		}
	}

	return nullptr;
}

const CrossShenwuMonsterConfig * CrossShenwuBossConfig::GetMonsterCfg(int monster_id)
{
	for (int i = 0; i < m_monster_cfg_count && i < CROSS_SHENWU_BOSS_MONTER_CFG_MAX_COUNT; ++i)
	{
		if (m_monster_cfg_list[i].monster_id == monster_id)
		{
			return &m_monster_cfg_list[i];
		}
	}

	return nullptr;
}

int CrossShenwuBossConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int is_open = 0;
	if (!GetSubNodeValue(dataElement, "is_open", is_open))
	{
		return -1;
	}
	m_other_cfg.is_open = (is_open != 0);

	if (!GetSubNodeValue(dataElement, "weary_val_limit", m_other_cfg.free_weary_val_limit) || m_other_cfg.free_weary_val_limit <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "open_time", m_other_cfg.open_time) || m_other_cfg.open_time <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "close_time", m_other_cfg.close_time) || m_other_cfg.close_time < m_other_cfg.open_time)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "delay_kickout_interval", m_other_cfg.delay_kickout_interval) || m_other_cfg.delay_kickout_interval < 0)
	{
		return -5;
	}

	return 0;
}

int CrossShenwuBossConfig::InitLayerCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_layer_cfg_count = 0;

	while (NULL != dataElement)
	{
		if (m_layer_cfg_count >= CROSS_SHENWU_BOSS_MAX_LAYER)
		{
			return -100;
		}

		CrossShenwuBossLayerConfig &layer_cfg = m_layer_cfg_list[m_layer_cfg_count];

		if (!GetSubNodeValue(dataElement, "scene_id", layer_cfg.scene_id) || layer_cfg.scene_id <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "enter_pos_x", layer_cfg.enter_pos.x) || layer_cfg.enter_pos.x <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "enter_pos_y", layer_cfg.enter_pos.y) || layer_cfg.enter_pos.y <= 0)
		{
			return -3;
		}

		++m_layer_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossShenwuBossConfig::InitBuyCostCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_cost_cfg_count = 0;
	int last_weary_val = -1;

	while (NULL != dataElement)
	{
		if (m_cost_cfg_count >= CROSS_SHENWU_BOSS_COST_CFG_MAX_COUNT)
		{
			return -100;
		}

		CrossShenwuBuyCostConfig &cost_cfg = m_cost_cfg_list[m_cost_cfg_count];

		if (!GetSubNodeValue(dataElement, "weary_val", cost_cfg.weary_val) || cost_cfg.weary_val < 0 || cost_cfg.weary_val < last_weary_val)
		{
			return -1;
		}

		last_weary_val = cost_cfg.weary_val;

		if (!GetSubNodeValue(dataElement, "cost", cost_cfg.cost_num) || cost_cfg.cost_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "is_bind", cost_cfg.is_bind_gold) || cost_cfg.is_bind_gold < 0)
		{
			return -3;
		}

		++m_cost_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossShenwuBossConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_monster_cfg_count = 0;

	while (NULL != dataElement)
	{
		if (m_monster_cfg_count >= CROSS_SHENWU_BOSS_MONTER_CFG_MAX_COUNT)
		{
			return -100;
		}

		CrossShenwuMonsterConfig &monster_cfg = m_monster_cfg_list[m_monster_cfg_count];

		if (!GetSubNodeValue(dataElement, "monster_id", monster_cfg.monster_id) || monster_cfg.monster_id <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", monster_cfg.scene_id) || monster_cfg.scene_id <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", monster_cfg.pos.x) || monster_cfg.pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", monster_cfg.pos.y) || monster_cfg.pos.y <= 0)
		{
			return -4;
		}

		++m_monster_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}
