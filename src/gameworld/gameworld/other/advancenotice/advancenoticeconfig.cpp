#include "advancenoticeconfig.hpp"

#include "servercommon/configcommon.h"

AdvanceNoticeConfig::AdvanceNoticeConfig()
{

}

AdvanceNoticeConfig::~AdvanceNoticeConfig()
{

}

bool AdvanceNoticeConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load AdvanceNoticeConfig fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + " xml root node error";
		return false;
	}

	{
		// 引导配置
		TiXmlElement *root_element = RootElement->FirstChildElement("notice_list");
		if (NULL == root_element)
		{
			*err = path + " xml not notice_list node ";
			return false;
		}

		iRet = this->InitAdvanceNoticeGuideCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitAdvanceNoticeGuideCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 天数预告
		TiXmlElement *root_element = RootElement->FirstChildElement("notice_day");
		if (NULL == root_element)
		{
			*err = path + " xml not notice_day node ";
			return false;
		}

		iRet = this->InitAdvanceDayCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitAdvanceDayCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

const AdvanceNoticeGuideCfg * AdvanceNoticeConfig::GetAdvanceNoticeCfg(int id)
{
	if (id <= 0)
	{
		return NULL;
	}

	std::map<int, AdvanceNoticeGuideCfg>::iterator iter = m_advance_notice_map.find(id);
	if (iter != m_advance_notice_map.end())
	{
		return &iter->second;
	}

	return NULL;
}

const AdvanceNoticeDayCfg * AdvanceNoticeConfig::GetAdvanceNoticeDayCfg(int id)
{
	if (id <= 0)
	{
		return NULL;
	}

	std::map<int, AdvanceNoticeDayCfg>::iterator iter = m_advance_notice_day_map.find(id);
	if (iter != m_advance_notice_day_map.end())
	{
		return &iter->second;
	}

	return NULL;
}

int AdvanceNoticeConfig::InitAdvanceNoticeGuideCfg(TiXmlElement *RootElement)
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

	int last_id = 0;
	while (NULL != data_element)
	{
		AdvanceNoticeGuideCfg cfg;
		if (!GetSubNodeValue(data_element, "id", cfg.id) || cfg.id <= 0 || m_advance_notice_map.find(cfg.id) != m_advance_notice_map.end() || cfg.id != last_id + 1)
		{
			return -1;
		}

		last_id = cfg.id;

		if (!GetSubNodeValue(data_element, "start_level", cfg.start_level) || cfg.start_level < 0 || cfg.start_level > MAX_ROLE_LEVEL)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "end_level", cfg.end_level) || cfg.end_level < 0 || cfg.end_level > MAX_ROLE_LEVEL || cfg.end_level < cfg.start_level)
		{
			return -3;
		}

		{
			TiXmlElement *element = data_element->FirstChildElement("reward_item_list");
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
					if (0 == cfg.reward_item[i].item_id)
					{
						break;
					}

					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		m_advance_notice_map[cfg.id] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int AdvanceNoticeConfig::InitAdvanceDayCfg(TiXmlElement *RootElement)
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

	int last_id = 0;
	while (NULL != data_element)
	{
		AdvanceNoticeDayCfg cfg;

		if (!GetSubNodeValue(data_element, "id", cfg.id) || cfg.id <= 0 || cfg.id != last_id + 1 
			|| m_advance_notice_day_map.find(cfg.id) != m_advance_notice_day_map.end())
		{
			return -1;
		}
		last_id = cfg.id;

		if (!GetSubNodeValue(data_element, "open_day", cfg.open_day) || cfg.open_day <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "level_limit", cfg.level_limit) || cfg.level_limit < 0 || cfg.level_limit > MAX_ROLE_LEVEL)
		{
			return -3;
		}

		{
			TiXmlElement *element = data_element->FirstChildElement("reward_item_list");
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
					if (0 == cfg.reward_item[i].item_id)
					{
						break;
					}

					return -151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		m_advance_notice_day_map[cfg.id] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}