#include "sevendayloginconfig.hpp"
#include "servercommon/configcommon.h"

SevenDayLoginConfig::SevenDayLoginConfig() : m_max_reward_day(0)
{
	memset(m_reward_item_list, 0, sizeof(m_reward_item_list));
}

SevenDayLoginConfig::~SevenDayLoginConfig()
{

}

bool SevenDayLoginConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + ": Load SevenDayLoginConfig Error,\n " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *root_element = document.RootElement();
	if (NULL == root_element)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *reward_element = root_element->FirstChildElement("reward");
		if (NULL == reward_element)
		{
			*err = path + ": xml node error in [config->reward].";
			return false;
		}

		TiXmlElement *data_element = reward_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml node error in [config->reward->data] empty.";
			return false;
		}

		m_max_reward_day = 0;

		while (NULL != data_element)
		{
			int day = 0;
			if (!GetSubNodeValue(data_element, "login_daycount", day) || day <= 0 || day > SEVEN_DAY_LOGIN_MAX_REWARD_DAY || day != m_max_reward_day + 1)
			{
				*err = path + ": xml node error in [config->reward->data->login_daycount].";
				return false;
			}

			m_max_reward_day = day;

			TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
			if (NULL == item_element)
			{
				*err = path + ": xml node error in [config->reward->data->reward_item]";
				return false;
			}
			if (!m_reward_item_list[m_max_reward_day].ReadConfig(item_element))
			{
				*err = path + ": xml node error in [config->reward->data->reward_item]";
				return false;
			}

			data_element = data_element->NextSiblingElement();
		}
	}

	return true;
}

const ItemConfigData * SevenDayLoginConfig::getRewardItem(int day)
{
	if (day <= 0 || day > m_max_reward_day || day > SEVEN_DAY_LOGIN_MAX_REWARD_DAY) return NULL;

	return &m_reward_item_list[day];
}


