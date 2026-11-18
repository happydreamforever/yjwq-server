#include "funopenfbconfig.hpp"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "task/taskpool.h"

FunOpenFBConfig::FunOpenFBConfig()
{
}

FunOpenFBConfig::~FunOpenFBConfig()
{
}

bool FunOpenFBConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load FunOpenFBConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 副本其他配置
		TiXmlElement *level_element = RootElement->FirstChildElement("other_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [other_cfg].";
			return false;
		}

		iRet = this->InitOtherCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 副本场景配置
		TiXmlElement *level_element = RootElement->FirstChildElement("fb_scene_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [fb_scene_cfg].";
			return false;
		}

		iRet = this->InitSceneCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSceneCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 副本怪物配置
		TiXmlElement *level_element = RootElement->FirstChildElement("fb_monster_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [fb_monster_cfg].";
			return false;
		}

		iRet = this->InitMonsterCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 采集物配置
		TiXmlElement *level_element = RootElement->FirstChildElement("fb_gather_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [fb_gather_cfg].";
			return false;
		}

		iRet = this->InitGatherCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitGatherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const FunOpenSceneCfg * FunOpenFBConfig::GetFunOpenSceneCfg(int fb_type)
{
	if (fb_type <= INVALID_FB_TYPE || fb_type >= FUN_OPEN_FB_MAX)
	{
		return NULL;
	}

	std::map<int, FunOpenSceneCfg>::const_iterator iter = m_scene_cfg_map.find(fb_type);
	if (iter != m_scene_cfg_map.end())
	{
		return &iter->second;
	}

	return NULL;
}

const FunOpenGatherCfg * FunOpenFBConfig::GetFunOpenGatherCfg(int fb_type, int gather_id)
{
	if (fb_type <= INVALID_FB_TYPE || fb_type >= FUN_OPEN_FB_MAX)
	{
		return NULL;
	}
	
	std::map<int, FunOpenGatherCfg>::const_iterator iter = m_gather_cfg_map.begin();
	for(;iter != m_gather_cfg_map.end(); iter++)
	{
		if (iter->second.fb_type == fb_type && iter->second.gather_id == gather_id)
		{
			return &iter->second;
		}
	}

	return NULL;
}

int FunOpenFBConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "shuijing_monster_id", m_other_cg.shuijing_monster_id) || m_other_cg.shuijing_monster_id < 0 || !MONSTERPOOL->IsMonsterExist(m_other_cg.shuijing_monster_id))
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "shuijing_monster_num", m_other_cg.shuijing_monster_num) || m_other_cg.shuijing_monster_num < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "shuijing_monster_interval", m_other_cg.shuijing_monster_interval) || m_other_cg.shuijing_monster_interval < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "shuijing_monster_born_pos_x", m_other_cg.shuijing_monster_born_pos.x) || m_other_cg.shuijing_monster_born_pos.x <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "shuijing_monster_born_pos_y", m_other_cg.shuijing_monster_born_pos.y) || m_other_cg.shuijing_monster_born_pos.y <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "shuijing_monster_born_pos_rand", m_other_cg.shuijing_monster_born_pos_rand) || m_other_cg.shuijing_monster_born_pos_rand < 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "mount_gather_id", m_other_cg.mount_gather_id) || m_other_cg.mount_gather_id < 0)
	{
		return -6;
	}

	return 0;
}

int FunOpenFBConfig::InitSceneCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		FunOpenSceneCfg cfg;

		if (!GetSubNodeValue(dataElement, "fb_type", cfg.fb_type) || cfg.fb_type <= INVALID_FB_TYPE || cfg.fb_type >= FUN_OPEN_FB_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "task_id", cfg.task_id) || cfg.task_id <= 0 || NULL == TASKPOOL->GetCfgByTaskID(cfg.task_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -5;
		}

		m_scene_cfg_map[cfg.fb_type] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int FunOpenFBConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		FunOpenMonsterCfg cfg;

		if (!GetSubNodeValue(dataElement, "index", cfg.monster_index) || cfg.monster_index <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "fb_type", cfg.fb_type) || cfg.fb_type <= INVALID_FB_TYPE || cfg.fb_type >= FUN_OPEN_FB_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "step", cfg.step) || cfg.step <= INVALID_STEP || cfg.step >= CREATE_MONSTER_STEP_MAX)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "monster_id", cfg.monster_id) || cfg.monster_id <= 0 || !MONSTERPOOL->IsMonsterExist(cfg.monster_id))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "bron_pos_x", cfg.bron_pos.x) || cfg.bron_pos.x <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "bron_pos_y", cfg.bron_pos.y) || cfg.bron_pos.y <= 0)
		{
			return -6;
		}

		m_monster_cfg_map[cfg.monster_index] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int FunOpenFBConfig::InitGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while(NULL != dataElement)
	{
		FunOpenGatherCfg cfg;

		if (!GetSubNodeValue(dataElement, "index", cfg.gather_index) || cfg.gather_index <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "fb_type", cfg.fb_type) || cfg.fb_type <= INVALID_FB_TYPE || cfg.fb_type >= FUN_OPEN_FB_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "step", cfg.step) || cfg.step <= INVALID_STEP || cfg.step >= CREATE_MONSTER_STEP_MAX)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gather_id", cfg.gather_id) || cfg.gather_id <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "bron_pos_x", cfg.bron_pos.x) || cfg.bron_pos.x <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "bron_pos_y", cfg.bron_pos.y) || cfg.bron_pos.y <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "gather_time", cfg.gather_time) || cfg.gather_time <= 0)
		{
			return -7;
		}

		m_gather_cfg_map[cfg.gather_index] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

