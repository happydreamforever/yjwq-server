#include "circulationchongzhiconfig.hpp"
#include "servercommon/configcommon.h"

CirculationChongzhiConfig::CirculationChongzhiConfig()
{
	
}

CirculationChongzhiConfig::~CirculationChongzhiConfig()
{
	
}

bool CirculationChongzhiConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("other", InitOtherConfig);
	LOAD_CONFIG("reward_cfg", InitRewardConfig);

	return true;
}

const ItemConfigData * CirculationChongzhiConfig::GetRewardItem(int level)
{
	for (auto it = m_reward_cfg_vec.begin(); it != m_reward_cfg_vec.end(); ++it)
	{
		if (level <= it->level)
		{
			return &(it->reward_item);
		}
	}

	return nullptr;
}

int CirculationChongzhiConfig::InitOtherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "need_chongzhi", m_other_cfg.need_chongzhi) || m_other_cfg.need_chongzhi <= 0)
	{
		return -2;
	}

	return 0;
}

int CirculationChongzhiConfig::InitRewardConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -1;
	}

	int last_level = 0;
	while (nullptr != dataElement)
	{
		CirculationChongzhiRewardCfg reward_cfg;

		if (!GetSubNodeValue(dataElement, "level", reward_cfg.level) || reward_cfg.level <= 0 || reward_cfg.level <= last_level)
		{
			return -2;
		}

		last_level = reward_cfg.level;
		
		TiXmlElement *item_element = dataElement->FirstChildElement("reward_item");
		if (nullptr == item_element)
		{
			return -3;
		}

		if (!reward_cfg.reward_item.ReadConfig(item_element))
		{
			return -4;
		}

		m_reward_cfg_vec.push_back(reward_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}