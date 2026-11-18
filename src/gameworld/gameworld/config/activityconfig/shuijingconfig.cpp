#include "shuijingconfig.hpp"
#include "servercommon/configcommon.h"

ShuiJingConfig::ShuiJingConfig(): m_task_exp_per_cfg_count(0)
{	
}

ShuiJingConfig::~ShuiJingConfig()
{
}

bool ShuiJingConfig::Init(const std::string &path, std::string *err)
{
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		sprintf(errinfo,"Load ShuiJingConfig config [%s] Error.%s", path.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo,"Load ShuiJingConfig config [%s] Error.cannot find root node.", path.c_str());
		*err = errinfo;
		return false;
	}

	int iRet = 0;

	{
		TiXmlElement *otherElem = RootElement->FirstChildElement("other");
		if (NULL == otherElem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->other]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitOther(otherElem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitOther fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *GatherListElem = RootElement->FirstChildElement("gather");
		if (NULL == GatherListElem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->gather]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitGather(GatherListElem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitGather fail %d ", path.c_str(), iRet);
			*err =  errinfo;
			return false;
		}
	}

	{
		TiXmlElement *GatherListElem = RootElement->FirstChildElement("task");
		if (NULL == GatherListElem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->task]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitTask(GatherListElem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitTask fail %d ", path.c_str(), iRet);
			*err =  errinfo;
			return false;
		}
	}

	{
		TiXmlElement *GatherListElem = RootElement->FirstChildElement("task_exp_xishu");
		if (NULL == GatherListElem)
		{
			sprintf(errinfo,"%s:xml node error in node [config->task_exp_xishu]", path.c_str());
			*err =  errinfo;
			return false;
		}

		iRet = this->InitTaskExpPer(GatherListElem);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitTaskExpPer fail %d ", path.c_str(), iRet);
			*err =  errinfo;
			return false;
		}
	}


	return true;
}

int ShuiJingConfig::InitOther(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElem, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElem, "gather_max_times", m_other_cfg.gather_max_times) || m_other_cfg.gather_max_times < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElem, "relive_time", m_other_cfg.relive_time) || m_other_cfg.relive_time < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElem, "free_relive_count", m_other_cfg.free_relive_count) || m_other_cfg.free_relive_count < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElem, "relive_pos_x", m_other_cfg.realive_pos.x) || m_other_cfg.realive_pos.x <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElem, "relive_pos_y", m_other_cfg.realive_pos.y) || m_other_cfg.realive_pos.y <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElem, "gather_buff_gold", m_other_cfg.gather_buff_gold) || m_other_cfg.gather_buff_gold <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElem, "gather_buff_time", m_other_cfg.gather_buff_time) || m_other_cfg.gather_buff_time <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElem, "reflush_notice_time", m_other_cfg.reflush_notice_time) || m_other_cfg.reflush_notice_time <= 0)
	{
		return -9;
	}

	return 0;
}

int ShuiJingConfig::InitGather(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	while (NULL != dataElem)
	{
		int gather_id = 0;
		if (!GetSubNodeValue(dataElem, "gather_id", gather_id) || gather_id <= 0 || m_gather_cfg_map.find(gather_id) != m_gather_cfg_map.end())
		{
			return -1;
		}

		ShuiJingGatherCfg &cfg = m_gather_cfg_map[gather_id];
		if (0 != cfg.gather_id)
		{
			return -100;
		}

		cfg.gather_id = gather_id;

		if (!GetSubNodeValue(dataElem, "gather_type", cfg.gather_type) || cfg.gather_type <= SHUIJING_TYPE_INVALID || cfg.gather_type >= SHUIJING_TYPE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElem, "gather_sub_type", cfg.gather_sub_type) || cfg.gather_sub_type <= SHUIJING_SUB_TYPE_INVALID || cfg.gather_sub_type >= SHUIJING_SUB_TYPE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElem, "bind_gold", cfg.bind_gold) || cfg.bind_gold < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElem, "mojing", cfg.mojing) || cfg.mojing < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElem, "shengwang", cfg.shengwang) || cfg.shengwang < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElem, "broadcast", cfg.is_broadcast))
		{
			return -6;
		}

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

int ShuiJingConfig::InitTask(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	while (NULL != dataElem)
	{
		int task_id = 0;
		if (!GetSubNodeValue(dataElem, "task_id", task_id) || task_id < 0 || task_id >= MAX_SHUIJING_TASK_COUNT)
		{
			return -1;
		}

		ShuiJingTaskCfg &cfg = m_task_cfg[task_id];
		cfg.task_id = task_id;

		if (!GetSubNodeValue(dataElem, "gather_count", cfg.need_gather_count) || cfg.need_gather_count < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElem, "reward_exp", cfg.reward_exp) || cfg.reward_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElem, "is_notice", cfg.is_notice) || cfg.is_notice < 0)
		{
			return -4;
		}

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

int ShuiJingConfig::InitTaskExpPer(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	int last_level = 0;
	m_task_exp_per_cfg_count = 0;

	while (NULL != dataElem)
	{
		if (m_task_exp_per_cfg_count < 0 || m_task_exp_per_cfg_count >= MAX_SHUIJING_TASK_EXP_PER_COUNT)
		{
			return -1;
		}

		ShuiJingTaskExpPerCfg &cfg = m_task_exp_per_cfg[m_task_exp_per_cfg_count];

		if (!GetSubNodeValue(dataElem, "min_level", cfg.min_level) || cfg.min_level < 0 || cfg.min_level > MAX_ROLE_LEVEL || cfg.min_level != last_level + 1)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElem, "max_level", cfg.max_level) || cfg.max_level < 0 || cfg.max_level < cfg.min_level || cfg.max_level > MAX_ROLE_LEVEL)
		{
			return -3;
		}
		last_level = cfg.max_level;

		if (!GetSubNodeValue(dataElem, "exp_per", cfg.exp_per) || cfg.exp_per < 0)
		{
			return -4;
		}

		m_task_exp_per_cfg_count++;

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

int ShuiJingConfig::GetShuiJingEnterInfo(Posi *enter_pos)
{
	if (NULL != enter_pos) *enter_pos = m_other_cfg.realive_pos;
	return m_other_cfg.scene_id;
}

const ShuiJingGatherCfg * ShuiJingConfig::GetGatherCfgByGatherId(int gather_id)
{
	std::map<int, ShuiJingGatherCfg>::iterator it = m_gather_cfg_map.find(gather_id);
	if (it == m_gather_cfg_map.end())
	{
		return NULL;
	}

	return &(it->second);
}

bool ShuiJingConfig::IsBestShuiJing(int gather_id)
{
	std::map<int, ShuiJingGatherCfg>::iterator it = m_gather_cfg_map.find(gather_id);
	if (it == m_gather_cfg_map.end())
	{
		return false;
	}

	return it->second.gather_type == SHUIJING_TYPE_BEST;
}

const ShuiJingTaskCfg * ShuiJingConfig::GetTaskCfgByTaskID(int task_id)
{
	if (task_id <0 || task_id >= MAX_SHUIJING_TASK_COUNT)
	{
		return NULL;
	}

	ShuiJingTaskCfg &task_cfg = m_task_cfg[task_id];
	if (task_cfg.task_id != task_id)
	{
		return NULL;
	}

	return &task_cfg;
}

int ShuiJingConfig::GetTaskExpPerByLevle(int level)
{
	for(int i = 0; i < m_task_exp_per_cfg_count && i < MAX_SHUIJING_TASK_EXP_PER_COUNT; i++)
	{
		ShuiJingTaskExpPerCfg &exp_per_cfg = m_task_exp_per_cfg[i];
		if (level >= exp_per_cfg.min_level && level <= exp_per_cfg.max_level)
		{
			return exp_per_cfg.exp_per;
		}
	}

	return 0;
}