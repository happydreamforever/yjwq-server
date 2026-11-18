#include "vipfbconfig.hpp"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "servercommon/configcommon.h"

VipFbConfig::VipFbConfig()
{
}

VipFbConfig::~VipFbConfig()
{
}

bool VipFbConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load VipFbConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// ¹Ø¿¨ÅäÖÃ
		TiXmlElement *level_element = RootElement->FirstChildElement("levelcfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [levelcfg].";
			return false;
		}

		iRet = this->InitLevelCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int VipFbConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	int m_max_level = 0;
	m_level_cfg_map.clear();

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_boss_id = 0;
	while (NULL != dataElement)
	{
		int pass_level = 0;
		if (!GetSubNodeValue(dataElement, "level", pass_level) || pass_level != m_max_level + 1)
		{
			return -1;
		}
		m_max_level = pass_level;

		VipLevelConfig &cfg = m_level_cfg_map[pass_level];
		cfg.level = pass_level;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -2;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "pos_x", cfg.birth_pos.x) || cfg.birth_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", cfg.birth_pos.y) || cfg.birth_pos.y <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "boss_id", cfg.boss_id) || cfg.boss_id <= 0 || !MONSTERPOOL->IsMonsterExist(cfg.boss_id) || last_boss_id == cfg.boss_id)
		{
			return -5;
		}
		last_boss_id = cfg.boss_id;

		if (!GetSubNodeValue(dataElement, "boss_x", cfg.boss_pos.x) || cfg.boss_pos.x <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "boss_y", cfg.boss_pos.y) || cfg.boss_pos.y <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "free_times", cfg.free_times) || cfg.free_times <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "enter_level", cfg.enter_level) || cfg.enter_level < 0)
		{
			return -9;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("reward_item_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("reward_item");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -101 - i;
				}

				if (!cfg.reward_item[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const VipLevelConfig * VipFbConfig::GetLevelCfgByMonsterID(UInt16 monster_id)
{
	std::map<int, VipLevelConfig>::const_iterator iter;
	for (iter = m_level_cfg_map.begin(); m_level_cfg_map.end() != iter; ++ iter)
	{
		if (monster_id == iter->second.boss_id)
		{
			return &iter->second;
		}
	}
	return NULL;
}

const VipLevelConfig * VipFbConfig::GetLevelCfgByLevel(int pass_level)
{
	std::map<int, VipLevelConfig>::const_iterator it = m_level_cfg_map.find(pass_level);
	if (it == m_level_cfg_map.end())
	{
		return NULL;
	}

	return &it->second;
}

const VipLevelConfig * VipFbConfig::GetLevelCfgBySceneID(int scene_id)
{
	std::map<int, VipLevelConfig>::const_iterator iter;
	for (iter = m_level_cfg_map.begin(); m_level_cfg_map.end() != iter; ++ iter)
	{
		if (scene_id == iter->second.scene_id)
		{
			return &iter->second;
		}
	}
	return NULL;
}
