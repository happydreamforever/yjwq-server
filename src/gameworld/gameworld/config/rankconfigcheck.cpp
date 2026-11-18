#include "rankconfigcheck.hpp"
#include "servercommon/configcommon.h"

RankConfigCheck::RankConfigCheck()
{
	
}

RankConfigCheck::~RankConfigCheck()
{

}

bool RankConfigCheck::Init(const std::string &configname, std::string *err)
{
	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		*err = configname + ": Load RankConfig Error " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *root_element = document.RootElement();
	if (NULL == root_element)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *honour_rank_reward_element = root_element->FirstChildElement("honour_rank_reward");
		if (NULL == honour_rank_reward_element)
		{
			*err = configname + ": xml node error in [honour_rank_reward].";
			return false;
		}

		TiXmlElement *data_element = honour_rank_reward_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = configname + ": xml node error in [honour_rank_reward->data] empty.";
			return false;
		}

		m_honour_rank_reward_count = 0;

		while (NULL != data_element)
		{
			if (m_honour_rank_reward_count >= MAX_HONOUR_RANK_REWARD_COUNT)
			{
				*err = configname + ": xml node error in [honour_rank_reward->data] too math.";
				return false;
			}

			int rank_pos = 0;
			if (!GetSubNodeValue(data_element, "rank_pos", rank_pos) || rank_pos != m_honour_rank_reward_count + 1)
			{
				*err = configname + ": xml node error in [honour_rank_reward->data->rank_pos].";
				return false;
			}

			ItemConfigData &item = m_honour_rank_reward_list[m_honour_rank_reward_count];

			TiXmlElement *reward_item_element = data_element->FirstChildElement("reward_item");
			if (NULL == reward_item_element || !item.ReadConfig(reward_item_element))
			{
				*err = configname + ": xml node error in [honour_rank_reward->data->reward_item].";
				return false;
			}

			++m_honour_rank_reward_count;

			data_element = data_element->NextSiblingElement();
		}
	}

	return true;
}

