#include "mitamaconfig.hpp"
#include "servercommon/configcommon.h"

MitamaConfig::MitamaConfig() : m_max_mitama_count(0), m_max_task_count(0), m_max_exchange_item_count(0)
{
}

MitamaConfig::~MitamaConfig()
{
}

bool MitamaConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load MitamaConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 其他配置信息
		/*TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}*/
	}

	{
		// 等级配置信息
		TiXmlElement *root_element = RootElement->FirstChildElement("level");
		if (NULL == root_element)
		{
			*err = configname + ": no [level].";
			return false;
		}

		iRet = this->InitLevelCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 任务配置-信息
		TiXmlElement *root_element = RootElement->FirstChildElement("task_info");
		if (NULL == root_element)
		{
			*err = configname + ": no [task_info].";
			return false;
		}

		iRet = this->InitTaskInfoCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTaskInfoCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 任务配置-奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("task_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [task_reward].";
			return false;
		}

		iRet = this->InitTaskRewardCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTaskRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 兑换配置
		TiXmlElement *root_element = RootElement->FirstChildElement("exchange");
		if (NULL == root_element)
		{
			*err = configname + ": no [exchange].";
			return false;
		}

		iRet = this->InitExchangeItemCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitExchangeItemCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int MitamaConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	return 0;
}

int MitamaConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;	
	}

	int last_seq = 0;

	while (NULL != data_element)
	{
	    int seq = 0;
	    if (!GetSubNodeValue(data_element, "seq", seq) || (seq != last_seq && seq != last_seq + 1))
	    {
	        return -1;
	    }

	    if (seq >= MITAMA_MAX_MITAMA_COUNT)
	    {
	        return -1000;
	    }

	    m_level_cfg_list[seq].seq = seq;
	    last_seq = seq;

	    if (m_level_cfg_list[seq].max_level >= MITAMA_MAX_LEVEL)
	    {
	        return -2000;
	    }
	   
	    int level = 0;
	    if (!GetSubNodeValue(data_element, "level", level) || level != m_level_cfg_list[seq].max_level + 1)
	    {
	        return -2;
	    }
	    
		MitamaLevelConfig::LevelConfig &level_cfg = m_level_cfg_list[seq].level_cfg_list[level];
	    level_cfg.level = level;
	    m_level_cfg_list[seq].max_level = level;
	    
		{
			TiXmlElement *item_list_element = data_element->FirstChildElement("consume_item_list");
			if (NULL == item_list_element)
			{
				return -100;
			}
			level_cfg.consume_item_count = 0;

			TiXmlElement *item_element = item_list_element->FirstChildElement("consume_item");
			if (NULL == item_element)
			{
				return -101;
			}

			while (NULL != item_element)
			{
				if (level_cfg.consume_item_count >= MitamaLevelConfig::MAX_CONSUME_ITEM_COUNT)
				{
					return -102;
				}

				if (!level_cfg.consume_item_list[level_cfg.consume_item_count].ReadConfig(item_element))
				{
					return -103;
				}

				++ level_cfg.consume_item_count;
				item_element = item_element->NextSiblingElement();
			}
		}

		if (!GetSubNodeValue(data_element, "maxhp", level_cfg.maxhp) || level_cfg.maxhp < 0)
		{
			return -101;
		}

		if (!GetSubNodeValue(data_element, "gongji", level_cfg.gongji) || level_cfg.gongji < 0)
		{
			return -102;
		}

		if (!GetSubNodeValue(data_element, "fangyu", level_cfg.fangyu) || level_cfg.fangyu < 0)
		{
			return -103;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", level_cfg.mingzhong) || level_cfg.mingzhong < 0)
		{
			return -104;
		}

		if (!GetSubNodeValue(data_element, "shanbi", level_cfg.shanbi) || level_cfg.shanbi < 0)
		{
			return -105;
		}

	    data_element = data_element->NextSiblingElement();
	}

	m_max_mitama_count = last_seq + 1;

	for (int seq = 0; seq < m_max_mitama_count && seq < MITAMA_MAX_MITAMA_COUNT; ++ seq)
	{
		if (MITAMA_MAX_LEVEL != m_level_cfg_list[seq].max_level)
		{
			return -3000;
		}
	}
	
	return 0;
}

int MitamaConfig::InitTaskInfoCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_max_task_count = 0;

	while (NULL != data_element)
	{
		if (m_max_task_count >= MITAMA_MAX_TASK_COUNT)
		{
			return -1000;
		}

		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_max_task_count)
		{
			return -1;
		}

		MitamaTaskInfoConfig &task_info_cfg = m_task_info_cfg_list[seq];
		task_info_cfg.seq = seq;

		if (!GetSubNodeValue(data_element, "level", task_info_cfg.level) || task_info_cfg.level <= 0 || task_info_cfg.level > MITAMA_MAX_LEVEL)
		{
			return -2;
		}
		
		if (!GetSubNodeValue(data_element, "need_time", task_info_cfg.need_time) || task_info_cfg.need_time <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "reward_item_count", task_info_cfg.reward_item_count) || task_info_cfg.reward_item_count <= 0)
		{
			return -4;
		}

		++ m_max_task_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int MitamaConfig::InitTaskRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;	
	}

	int last_seq = 0;

	while (NULL != data_element)
	{
	    int seq = 0;
	    if (!GetSubNodeValue(data_element, "seq", seq) || (seq != last_seq && seq != last_seq + 1))
	    {
	        return -1;
	    }

	    if (seq >= MITAMA_MAX_TASK_COUNT)
	    {
	        return -1000;
	    }

	    m_task_reward_cfg_list[seq].seq = seq;
	    last_seq = seq;

		if (m_task_reward_cfg_list[seq].reward_count >= MitamaTaskRewardConfig::MAX_REWARD_ITEM_COUNT)
	    {
	        return -2000;
	    }

	    int index = 0;
	    if (!GetSubNodeValue(data_element, "index", index) || index != m_task_reward_cfg_list[seq].reward_count)
	    {
	        return -2;
	    }
	    
		MitamaTaskRewardConfig::RewardInfo &reward_cfg = m_task_reward_cfg_list[seq].reward_info_list[index];
	    reward_cfg.index = index;
	    
		{
			TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
			if (NULL == item_element)
			{
				return -100;
			}
			if (!reward_cfg.reward_item.ReadConfig(item_element))
			{
				return -101;
			}
		}

		if (!GetSubNodeValue(data_element, "weight", reward_cfg.weight) || reward_cfg.weight <= 0)
		{
			return -3;
		}
	    
	    ++ m_task_reward_cfg_list[seq].reward_count;
	    data_element = data_element->NextSiblingElement();
	}
	
	if (m_max_task_count != last_seq + 1)
	{
		return -3000;
	}
	
	return 0;
}

int MitamaConfig::InitExchangeItemCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_max_exchange_item_count = 0;

	while (NULL != data_element)
	{
		if (m_max_exchange_item_count >= MITAMA_MAX_EXCHANGE_ITEM_COUNT)
		{
			return -1000;
		}

		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_max_exchange_item_count)
		{
			return -1;
		}

		MitamaExchangeItemCfg &item_cfg = m_exchange_item_cfg_list[seq];
		item_cfg.seq = seq;
		
		{
			TiXmlElement *item_element = data_element->FirstChildElement("exchange_item");
			if (NULL == item_element)
			{
				return -100;
			}
			if (!item_cfg.exchange_item.ReadConfig(item_element))
			{
				return -101;
			}
		}

		if (!GetSubNodeValue(data_element, "need_score", item_cfg.need_score) || item_cfg.need_score <= 0)
		{
			return -2;
		}

		++ m_max_exchange_item_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const MitamaLevelConfig::LevelConfig * MitamaConfig::GetLevelCfg(int seq, int level)
{
	if (seq < 0 || seq >= m_max_mitama_count || seq >= MITAMA_MAX_MITAMA_COUNT)
	{
		return NULL;
	}

	if (level < 0 || level > m_level_cfg_list[seq].max_level || level > MITAMA_MAX_LEVEL)
	{
		return NULL;
	}

	return &m_level_cfg_list[seq].level_cfg_list[level];
}

const MitamaTaskInfoConfig * MitamaConfig::GetTaskInfoCfg(int seq)
{
	if (seq < 0 || seq >= m_max_task_count || seq >= MITAMA_MAX_TASK_COUNT)
	{
		return NULL;
	}

	return &m_task_info_cfg_list[seq];
}

const MitamaTaskRewardConfig::RewardInfo * MitamaConfig::GetRandomTaskRewardCfg(int seq)
{
	if (seq < 0 || seq >= m_max_task_count || seq >= MITAMA_MAX_TASK_COUNT)
	{
		return NULL;
	}

	const MitamaTaskRewardConfig &reward_cfg = m_task_reward_cfg_list[seq];

	// 总权重
	int total_weight = 0;
	for (int index = 0; index < reward_cfg.reward_count && index < MitamaTaskRewardConfig::MAX_REWARD_ITEM_COUNT; ++ index)
	{
		total_weight += reward_cfg.reward_info_list[index].weight;
	}

	if (total_weight <= 0)
	{
		return NULL;
	}

	// 计算
	int rand_val = rand() % total_weight;
	for (int index = 0; index < reward_cfg.reward_count && index < MitamaTaskRewardConfig::MAX_REWARD_ITEM_COUNT; ++ index)
	{
		if (rand_val < reward_cfg.reward_info_list[index].weight)
		{
			return &reward_cfg.reward_info_list[index];
		}

		rand_val -= reward_cfg.reward_info_list[index].weight;
	}

	return NULL;
}

const MitamaExchangeItemCfg * MitamaConfig::GetExchangeItemCfg(int seq)
{
	if (seq < 0 || seq >= m_max_exchange_item_count || seq >= MITAMA_MAX_EXCHANGE_ITEM_COUNT)
	{
		return NULL;
	}

	return &m_exchange_item_cfg_list[seq];
}
