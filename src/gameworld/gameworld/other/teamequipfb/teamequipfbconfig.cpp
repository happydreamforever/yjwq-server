#include "teamequipfbconfig.hpp"
#include "servercommon/configcommon.h"
#include "monster/drop/droppool.hpp"
#include "checkresourcecenter.hpp"

TeamEquipFBConfig::TeamEquipFBConfig()
{
	memset(m_boss_hp_add_per, 0, sizeof(m_boss_hp_add_per));
}

TeamEquipFBConfig::~TeamEquipFBConfig()
{
}

bool TeamEquipFBConfig::Init(const std::string &path, std::string *err)
{
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + " Load fail: " + document.ErrorDesc();
		return false;
	}
	int iRet = 0;

	TiXmlElement *root_element = document.RootElement();
	if (NULL == root_element)
	{
		*err = path + ": xml node error in root";
		return false;
	}

	{
		TiXmlElement *element = root_element->FirstChildElement("other");
		if (NULL == element)
		{
			*err = path + ": xml no other node";
			return false;
		}

		iRet = this->InitOtherCfg(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = root_element->FirstChildElement("fb_config");
		if (NULL == element)
		{
			*err = path + ": xml no fb_config node";
			return false;
		}

		iRet = this->InitFbCfg(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitFbCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = root_element->FirstChildElement("buy_times_cost");
		if (NULL == element)
		{
			*err = path + ": xml no buy_times_cost node";
			return false;
		}

		iRet = this->InitBuyTimesCostCfg(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBuyTimesCostCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = root_element->FirstChildElement("boss_hp_add");
		if (NULL == element)
		{
			*err = path + ": xml no boss_hp_add node";
			return false;
		}

		iRet = this->InitBossHpAddPer(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBossHpAddPer failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int TeamEquipFBConfig::InitOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "max_count", m_other_cfg.max_count) || m_other_cfg.max_count <= 0)
	{
		return -1;
	}

	return 0;
}

int TeamEquipFBConfig::InitFbCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int layer = 0;
	m_fb_layer_count = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "layer", layer) || layer != m_fb_layer_count || layer >= MAX_TEAM_EQUIP_FB_LAYER)
		{
			return -1;
		}

		TeamEquipFBLayerCfg &cfg = m_fb_layer_list[layer];
		cfg.layer = layer;

		if (!GetSubNodeValue(data_element, "level_limit", cfg.level_limit) || cfg.level_limit <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(data_element, "enter_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "enter_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "day_exp", cfg.day_exp) || cfg.day_exp < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "day_shengwang", cfg.day_shengwang) || cfg.day_shengwang < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "mojing", cfg.mojing) || cfg.mojing < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "assist_mojing", cfg.assist_mojing) || cfg.assist_mojing < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "boss_id", cfg.boss_id) || cfg.boss_id < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "born_x", cfg.born_pos.x) || cfg.born_pos.x <= 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "born_y", cfg.born_pos.y) || cfg.born_pos.y <= 0)
		{
			return -12;
		}

		{
			int item_count = ItemConfigData::ReadConfigListNoCheck(data_element, std::string("first_item"), cfg.first_item_list, MAX_ATTACHMENT_ITEM_NUM);
			if (item_count < 0)
			{
				return -100 + item_count;
			}

			cfg.first_item_count = item_count;
		}

		{
			int item_count = ItemConfigData::ReadConfigListNoCheck(data_element, std::string("pass_item"), cfg.pass_item_list, MAX_ATTACHMENT_ITEM_NUM);
			if (item_count < 0)
			{
				return -200 + item_count;
			}

			cfg.pass_item_count = item_count;
		}

		{
			std::string name_list[TEAM_EQUIP_FB_ROLE_MAX] = {"drop_id_list", "drop_id_list2", "drop_id_list3", "drop_id_list4"};
			for (int i = 0; i < TEAM_EQUIP_FB_ROLE_MAX; i++)
			{
				cfg.drop_id_vec[i].clear();

				TiXmlElement *dropid_list_element = data_element->FirstChildElement(name_list[i].c_str());
				if (NULL == dropid_list_element)
				{
					return -300 - i;
				}

				TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
				while (NULL != dropid_element)
				{
					UInt16 dropid = 0;
					if (!GetNodeValue(dropid_element, dropid)) return false;

					if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
					{
						cfg.drop_id_vec[i].push_back(dropid);
					}

					dropid_element = dropid_element->NextSiblingElement();
				}
			}
		}

		m_fb_layer_count++;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int TeamEquipFBConfig::InitBuyTimesCostCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int max_times = -1;
	int max_cost = 0;
	m_buy_times_cost_count = 0;

	while (NULL != data_element)
	{
		if (m_buy_times_cost_count < 0 || m_buy_times_cost_count >= MAX_BUY_TIME_CFG_COUNT)
		{
			return -1;
		}

		TeamEquipBuyTimesCostCfg &cfg = m_buy_times_cost_cfg[m_buy_times_cost_count];
		if (!GetSubNodeValue(data_element, "buytimes", cfg.buytimes) || cfg.buytimes < 0 || cfg.buytimes <= max_times)
		{
			return -2;
		}

		max_times = cfg.buytimes;

		if (!GetSubNodeValue(data_element, "gold_cost", cfg.gold_cost) || cfg.gold_cost <= 0 || cfg.gold_cost <= max_cost)
		{
			return -3;
		}

		max_cost = cfg.gold_cost;
		
		m_buy_times_cost_count++;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int TeamEquipFBConfig::InitBossHpAddPer(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	memset(m_boss_hp_add_per, 0, sizeof(m_boss_hp_add_per));

	while (NULL != data_element)
	{
		int enter_num = 0;
		if (!GetSubNodeValue(data_element, "enter_num", enter_num) || enter_num <= 0 || enter_num > MAX_TEAM_MEMBER_NUM)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "hp_add_per", m_boss_hp_add_per[enter_num]) || m_boss_hp_add_per[enter_num] < 0)
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const TeamEquipFBOtherCfg & TeamEquipFBConfig::GetOtherCfg()
{
	return m_other_cfg;
}

int TeamEquipFBConfig::GetFBLayerBySceneID(int scene_id)
{
	for (int i = 0; i < m_fb_layer_count && i < MAX_TEAM_EQUIP_FB_LAYER; i++)
	{
		if (m_fb_layer_list[i].scene_id == scene_id)
		{
			return m_fb_layer_list[i].layer;
		}
	}

	return -1;
}

const TeamEquipFBLayerCfg * TeamEquipFBConfig::GetTeamEquipFBLayerCfg(int layer)
{
	if (layer < 0 || layer >= m_fb_layer_count || layer >= MAX_TEAM_EQUIP_FB_LAYER)
	{
		return NULL;
	}

	return &m_fb_layer_list[layer];
}

const int TeamEquipFBConfig::GetTeamEquipFbBuyTimesCost(int times)
{
	for (int i = m_buy_times_cost_count - 1; i >= 0; i--)
	{
		if (m_buy_times_cost_count >= 0 && m_buy_times_cost_count <MAX_BUY_TIME_CFG_COUNT)
		{
			if (m_buy_times_cost_cfg[i].buytimes <= times)
			{
				return m_buy_times_cost_cfg[i].gold_cost;
			}
		}
	}

	return 0;
}

int TeamEquipFBConfig::GetBossHpAddPer(int enter_num)
{
	if (enter_num <= 0 || enter_num > MAX_TEAM_MEMBER_NUM) return 0;

	return m_boss_hp_add_per[enter_num];
}
