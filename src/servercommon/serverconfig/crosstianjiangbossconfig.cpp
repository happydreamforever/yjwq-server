#include "crosstianjiangbossconfig.hpp"
#include "servercommon/configcommon.h"
#include <set>

CrossTianjiangBossConfig::CrossTianjiangBossConfig() : m_layer_cfg_count(0), m_enter_cost_cfg_count(0), m_monster_cfg_count(0)
{

}

CrossTianjiangBossConfig::~CrossTianjiangBossConfig()
{

}

CrossTianjiangBossConfig & CrossTianjiangBossConfig::Instance()
{
	static CrossTianjiangBossConfig _instance;
	return _instance;
}

bool CrossTianjiangBossConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad CrossTianjiangBossConfig Error,\n" + document.ErrorDesc();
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
		TiXmlElement *OtherElement = RootElement->FirstChildElement("other");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		iRet = this->InitOtherCfg(OtherElement);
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

		iRet = this->InitEnterCostCfg(cost_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitEnterCostCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ¹ÖÎïÅäÖÃ
		TiXmlElement *monster_element = RootElement->FirstChildElement("monster");
		if (NULL == monster_element)
		{
			*err = path + ": xml node error in [config->monster]";
			return false;
		}

		iRet = this->InitMonsterCfg(monster_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMonsterCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int CrossTianjiangBossConfig::GetSceneIdList(int scene_id_list[CROSS_TIANJIANG_BOSS_MAX_LAYER])
{
	int count = 0;

	for (int i = 0; i < m_layer_cfg_count && i < CROSS_TIANJIANG_BOSS_MAX_LAYER; i++)
	{
		if (m_layer_cfg_list[i].scene_id > 0)
		{
			scene_id_list[count++] = m_layer_cfg_list[i].scene_id;
		}
	}

	return count;
}

const CrossTianjiangBossLayerConfig * CrossTianjiangBossConfig::GetLayerCfg(int scene_id)
{
	for (int i = 0; i < m_layer_cfg_count && i < CROSS_TIANJIANG_BOSS_MAX_LAYER; ++i)
	{
		if (m_layer_cfg_list[i].scene_id == scene_id)
		{
			return &m_layer_cfg_list[i];
		}
	}

	return nullptr;
}

const CrossTianjiangBossEnterCostConfig * CrossTianjiangBossConfig::GetCostCfg(int enter_times)
{
	for (int i = 0; i < m_enter_cost_cfg_count && i < CROSS_TIANJIANG_BOSS_COST_CFG_MAX_COUNT; ++i)
	{
		if (enter_times <= m_enter_cost_cfg_list[i].enter_times)
		{
			return &m_enter_cost_cfg_list[i];
		}
	}

	return nullptr;
}

const CrossTianjiangMonsterConfig * CrossTianjiangBossConfig::GetMonsterCfg(int monster_id)
{
	for (int i = 0; i < m_monster_cfg_count && i < CROSS_TIANJIANG_BOSS_MONSTER_CFG_MAX_COUNT; ++i)
	{
		if (m_monster_cfg_list[i].monster_id == monster_id)
		{
			return &m_monster_cfg_list[i];
		}
	}

	return nullptr;
}

int CrossTianjiangBossConfig::InitOtherCfg(TiXmlElement *RootElement)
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

	if (!GetSubNodeValue(dataElement, "free_enter_count", m_other_cfg.free_enter_count) || m_other_cfg.free_enter_count <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "delay_kickout_times", m_other_cfg.delay_kickout_times) || m_other_cfg.delay_kickout_times <= 0)
	{
		return -3;
	}

	return 0;
}

int CrossTianjiangBossConfig::InitLayerCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_layer_cfg_count = 0;

	while (NULL != dataElement)
	{
		if (m_layer_cfg_count >= CROSS_TIANJIANG_BOSS_MAX_LAYER)
		{
			return -100;
		}

		CrossTianjiangBossLayerConfig &layer_cfg = m_layer_cfg_list[m_layer_cfg_count];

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

		if (!GetSubNodeValue(dataElement, "angry_val_limit", layer_cfg.angry_val_limit) || layer_cfg.angry_val_limit < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "add_angry_val_per_min", layer_cfg.add_angry_val_per_min) || layer_cfg.add_angry_val_per_min < 0)
		{
			return -5;
		}

		++m_layer_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossTianjiangBossConfig::InitEnterCostCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_enter_cost_cfg_count = 0;
	int last_enter_count = -1;

	while (NULL != dataElement)
	{
		if (m_enter_cost_cfg_count >= CROSS_TIANJIANG_BOSS_COST_CFG_MAX_COUNT)
		{
			return -100;
		}

		CrossTianjiangBossEnterCostConfig &cost_cfg = m_enter_cost_cfg_list[m_enter_cost_cfg_count];

		if (!GetSubNodeValue(dataElement, "enter_times", cost_cfg.enter_times) || cost_cfg.enter_times < 0 || cost_cfg.enter_times < last_enter_count)
		{
			return -1;
		}

		last_enter_count = cost_cfg.enter_times;

		if (!GetSubNodeValue(dataElement, "cost", cost_cfg.cost_num) || cost_cfg.cost_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "is_bind", cost_cfg.is_bind_gold) || cost_cfg.is_bind_gold < 0)
		{
			return -3;
		}

		++m_enter_cost_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}


int CrossTianjiangBossConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_monster_cfg_count = 0;

	while (NULL != dataElement)
	{
		if (m_monster_cfg_count >= CROSS_TIANJIANG_BOSS_MONSTER_CFG_MAX_COUNT)
		{
			return -100;
		}

		CrossTianjiangMonsterConfig &monster_cfg = m_monster_cfg_list[m_monster_cfg_count];

		if (!GetSubNodeValue(dataElement, "monster_id", monster_cfg.monster_id) || monster_cfg.monster_id <= 0 )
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

		if (!GetSubNodeValue(dataElement, "angry_val", monster_cfg.add_angry_val) || monster_cfg.add_angry_val <= 0)
		{
			return -5;
		}

		++m_monster_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

