#include "dailytaskfbcofig.hpp"
#include "monster/monsterpool.h"

DailyTaskFBConfig::DailyTaskFBConfig()
{
}

DailyTaskFBConfig::~DailyTaskFBConfig()
{
}

bool DailyTaskFBConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load DailyTaskFBConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 支线副本配置
		TiXmlElement *level_element = RootElement->FirstChildElement("fb_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [fb_cfg].";
			return false;
		}

		iRet = this->InitDailyTaskFbCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyTaskFbCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 支线副本怪物配置
		TiXmlElement *level_element = RootElement->FirstChildElement("monster_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [monster_cfg].";
			return false;
		}

		iRet = this->InitDailyTaskFBMonsterCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyTaskFBMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int DailyTaskFBConfig::InitDailyTaskFbCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}
	
	int last_max_level = 0;
	int last_scene_id = 0;

	while(NULL != dataElement)
	{
		int scene_id = 0;
		if (!GetSubNodeValue(dataElement, "scene_id", scene_id) || scene_id <= 0)
		{
			return -1;
		}

		if (last_scene_id != scene_id)
		{
			last_max_level = 0;
		}

		DailyFBCfg cfg;
		cfg.scene_id = scene_id;

		if (!GetSubNodeValue(dataElement, "enter_pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "enter_pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "branch_fb_type", cfg.branch_fb_type) || cfg.branch_fb_type <= DAILY_TASK_FB_TYPE_INVALID || cfg.branch_fb_type >= DAILY_TASK_FB_TYPE_MAX)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "monster_1", cfg.monster_1) || cfg.monster_1 < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "monster_2", cfg.monster_2) || cfg.monster_2 < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "monster_3", cfg.monster_3) || cfg.monster_3 < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "boss_monster", cfg.boss_monster) || cfg.boss_monster < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "param_1", cfg.param_1) || cfg.param_1 < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "param_2", cfg.param_2) || cfg.param_2 < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "param_3", cfg.param_3) || cfg.param_3 < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "finish_param", cfg.finish_param) || cfg.finish_param <= 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "min_level", cfg.min_level) || cfg.min_level <= 0 || cfg.min_level > MAX_ROLE_LEVEL || cfg.min_level <= last_max_level)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "max_level", cfg.max_level) || cfg.max_level <= 0 || cfg.max_level > MAX_ROLE_LEVEL || cfg.max_level < cfg.min_level)
		{
			return -15;
		}

		last_max_level = cfg.max_level;

		DailyTaskFbKey fb_key;
		fb_key.scene_id = cfg.scene_id;
		fb_key.min_level = cfg.min_level;
		fb_key.max_level = cfg.max_level;

		if (m_daily_task_fb_cfg_map.find(fb_key) != m_daily_task_fb_cfg_map.end())
		{
			return -16;
		}

		m_daily_task_fb_cfg_map[fb_key] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int DailyTaskFBConfig::InitDailyTaskFBMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		int scene_id = 0;
		if (!GetSubNodeValue(dataElement, "scene_id", scene_id) || scene_id <= 0)
		{
			return -1;
		}

		std::map<int, DailyTaskFBMonsterCfg> &scene_monster_map = m_monster_cfg_map[scene_id];

		int index = 0;
		if (!GetSubNodeValue(dataElement, "index", index) || index <= 0)
		{
			return -2;
		}

		if (scene_monster_map.find(index) != scene_monster_map.end())
		{
			return -3;
		}

		DailyTaskFBMonsterCfg &monster_cfg = scene_monster_map[index];

		if (!GetSubNodeValue(dataElement, "min_level", monster_cfg.min_level) || monster_cfg.min_level <= 0 || monster_cfg.min_level > MAX_ROLE_LEVEL)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "max_level", monster_cfg.max_level) || monster_cfg.max_level <= 0 || monster_cfg.max_level > MAX_ROLE_LEVEL ||
			monster_cfg.max_level < monster_cfg.min_level)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "monster_id", monster_cfg.monster_id) || !MONSTERPOOL->IsMonsterExist(monster_cfg.monster_id))
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", monster_cfg.create_pos.x) || monster_cfg.create_pos.x <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", monster_cfg.create_pos.y) || monster_cfg.create_pos.y <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "add_mianshang", monster_cfg.add_mianshang) || monster_cfg.add_mianshang < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "mianshang_only_boss", monster_cfg.mianshang_only_boss) || monster_cfg.mianshang_only_boss < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "mianshang_per", monster_cfg.mianshang_per) || monster_cfg.mianshang_per < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "add_recover", monster_cfg.add_recover) || monster_cfg.add_recover < 0 || 
			(monster_cfg.add_recover == monster_cfg.add_mianshang && monster_cfg.add_recover != 0))
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "recover_only_boss", monster_cfg.recover_only_boss) || monster_cfg.recover_only_boss < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "recover_by_attack", monster_cfg.recover_by_attack) || monster_cfg.recover_by_attack < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "recover_per", monster_cfg.recover_per) || monster_cfg.recover_per < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "recover_interval", monster_cfg.recover_interval) || monster_cfg.recover_interval < 0)
		{
			return -15;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

DailyFBCfg * DailyTaskFBConfig::GetDailyTaskFBConfig(int scene_id, int level)
{
	std::map<DailyTaskFbKey, DailyFBCfg>::iterator iter = m_daily_task_fb_cfg_map.begin();
	for(; iter != m_daily_task_fb_cfg_map.end(); iter++)
	{
		if (scene_id == iter->second.scene_id)
		{
			if (level >= iter->second.min_level && level <= iter->second.max_level)
			{
				return &iter->second;
			}
		}
	}

	return NULL;
}

