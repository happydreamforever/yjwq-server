#include "activedegreeconfig.hpp"
#include "globalconfig/globalconfig.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"

ActiveDegreeConfig::ActiveDegreeConfig():m_max_online_time(0)
{

}

ActiveDegreeConfig::~ActiveDegreeConfig()
{

}

bool ActiveDegreeConfig::Init(const std::string &configname, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		*err = configname + " Load fail: " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + ": xml node error in root";
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("degree");
		if (NULL == root_element)
		{
			*err = configname + ": xml node error in root->degree";
			return false;
		}

		iRet = this->InitActiveConfig(root_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s:InitActiveConfig fail %d\n", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("reward");
		if (NULL == root_element)
		{
			*err = configname + ": xml node error in root->reward";
			return false;
		}

		iRet = this->InitRewardConfig(root_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s:InitRewardConfig fail %d\n", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("ratio");
		if (NULL == root_element)
		{
			*err = configname + ": xml node error in root->ratio";
			return false;
		}

		iRet = this->InitExpLevelConfig(root_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s:InitExpLevelConfig fail %d\n", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 按天配置的活跃度阈值奖励
	LOAD_CONFIG("reward_on_day", InitRewardOnDayConfig)

	return true;
}

int ActiveDegreeConfig::InitActiveConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	while (NULL != data_element)
	{
		int type = -1;
		if (!GetSubNodeValue(data_element, "type", type) || type >= ACTIVEDEGREE_TYPE_NUM)
		{
			return -1;
		}

		ActiveDegreeInfo &cfg_item = m_active_degree_list[type];
		cfg_item.type = type;

		if (!GetSubNodeValue(data_element, "max_times", cfg_item.max_times) || cfg_item.max_times <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_degree", cfg_item.add_degree) || cfg_item.add_degree < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "add_exp", cfg_item.add_exp) || cfg_item.add_exp < 0)
		{
			return -4;
		}

		if (ACTIVEDEGREE_TYPE_ONLIME_TIME == type)
		{
			m_max_online_time = cfg_item.max_times;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ActiveDegreeConfig::InitRewardConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}
	
	while (NULL != data_element)
	{
		int reward_index = 0;
		if (!GetSubNodeValue(data_element, "reward_index", reward_index) || reward_index < 0)
		{
			return -1;
		}

		ActiveDegreeReward *item_cfg = &m_reward_list[reward_index];
		item_cfg->reward_index = reward_index;

		if (!GetSubNodeValue(data_element, "degree_limit", item_cfg->degree_limit) || item_cfg->degree_limit <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "is_notice", item_cfg->is_notice) || item_cfg->is_notice < 0)
		{
			return -3;
		}

		TiXmlElement *Itemelement = data_element->FirstChildElement("item");
		if (!item_cfg->item.ReadConfig(Itemelement))
		{
			return -4;
		}

		if (reward_index >= ACTIVEDEGREE_REWARD_ITEM_MAX_NUM)
		{
			return -200;
		}

		data_element = data_element->NextSiblingElement();
	}
	
	return 0;
}

// 初始化等级经验系数数据
int ActiveDegreeConfig::InitExpLevelConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	int level_index = 0;
	int last_max_level = 0;
	
	while (NULL != data_element)
	{
		if (level_index >= ACTIVEDEGREE_REWARD_LEVEL_MAX_NUM)
		{
			return -1;
		}

		ActiveDegreeExpLevelRatio *item_cfg = &m_explevel_ratio_list[level_index];

		if (!GetSubNodeValue(data_element, "min_level", item_cfg->min_level) || item_cfg->min_level <= 0 || item_cfg->min_level <= last_max_level)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "max_level", item_cfg->max_level) || item_cfg->max_level <= 0)
		{
			return -3;
		}

		last_max_level = item_cfg->max_level;

		if (!GetSubNodeValue(data_element, "exp_ratio", item_cfg->exp_ratio) || item_cfg->exp_ratio <= 0)
		{
			return -4;
		}

		if (item_cfg->min_level > item_cfg->max_level)
		{
			return -5;
		}

		data_element = data_element->NextSiblingElement();
		++level_index;
	}

	return 0;
}

int ActiveDegreeConfig::InitRewardOnDayConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	while (NULL != data_element)
	{
		int day_idx = 0;
		if (!GetSubNodeValue(data_element, "day", day_idx) || day_idx <= 0 || day_idx > ACTIVEDEGREE_REWARD_MAX_DAY)
		{
			return -1;
		}

		int reward_index = 0;
		if (!GetSubNodeValue(data_element, "reward_index", reward_index) || reward_index < 0 || reward_index >= ACTIVEDEGREE_REWARD_ITEM_MAX_NUM)
		{
			return -2;
		}

		ActiveDegreeReward *item_cfg = &m_reward_on_day_list[day_idx][reward_index];
		item_cfg->reward_index = reward_index;

		if (!GetSubNodeValue(data_element, "degree_limit", item_cfg->degree_limit) || item_cfg->degree_limit <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "is_notice", item_cfg->is_notice) || item_cfg->is_notice < 0)
		{
			return -4;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("item");
		if (!item_cfg->item.ReadConfig(item_element))
		{
			return -5;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const ActiveDegreeInfo *ActiveDegreeConfig::GetActiveDegreeInfo(int type)
{
	if (type < 0 || type >= ACTIVEDEGREE_TYPE_NUM || m_active_degree_list[type].type != type)
	{
		return NULL;
	}

	return &m_active_degree_list[type];
}

const ActiveDegreeReward *ActiveDegreeConfig::GetActiveDegreeReward(int index)
{
	if (index < 0 || index >= ACTIVEDEGREE_REWARD_ITEM_MAX_NUM)
	{
		return NULL;
	}

	return &m_reward_list[index];
}

// 获取等级经验系数
const ActiveDegreeExpLevelRatio *ActiveDegreeConfig::getActiveDegreeExpLevelRatio(int level)
{
	if (level < 0 || level > MAX_ROLE_LEVEL) return NULL;
	for (int index = 0; index < ACTIVEDEGREE_REWARD_LEVEL_MAX_NUM; index++)
	{
		if (level >= m_explevel_ratio_list[index].min_level && level <= m_explevel_ratio_list[index].max_level)
		{
			return &m_explevel_ratio_list[index];
		}
	}
	return NULL;
}

const ActiveDegreeReward *ActiveDegreeConfig::GetActiveDegreeRewardOnDay(int open_day, int reward_index)
{
	if (reward_index < 0 || reward_index >= ACTIVEDEGREE_REWARD_ITEM_MAX_NUM || open_day <= 0)
	{
		return nullptr;
	}

	if (open_day >= ACTIVEDEGREE_REWARD_MAX_DAY)
	{
		open_day = ACTIVEDEGREE_REWARD_MAX_DAY;
	}

	return &m_reward_on_day_list[open_day][reward_index];
}
