#include "phasefbconfig.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include <string>

PhaseFBConfig::PhaseFBConfig() 
{
}

PhaseFBConfig::~PhaseFBConfig()
{
}

bool PhaseFBConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load PhaseFBConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *lvl_element = RootElement->FirstChildElement("fb_list");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [fb_list].";
			return false;
		}

		iRet = this->InitLevelCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *lvl_element = RootElement->FirstChildElement("expfb_reset");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [expfb_reset].";
			return false;
		}

		iRet = this->InitPhaseResetCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPhaseResetCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const PhaseLevelCfg::ConfigItem * PhaseFBConfig::GetLevelCfg(int fb_index) const
{
	if (fb_index < 0 || fb_index >= FB_PHASE_MAX_COUNT)
	{
		return NULL;
	}

	if (m_level_cfg.item_list[fb_index].fb_index != fb_index)
	{
		return NULL;
	}

	return &m_level_cfg.item_list[fb_index];
}

const int PhaseFBConfig::GetPhaseResetGold(int fb_type, int reset_time)
{
	if (fb_type < 0 || fb_type > FB_PHASE_MAX_COUNT || reset_time < 0 || reset_time > MAX_PHASE_RESET_COUNT_CFG)
	{
		return 0;
	}

	for(int i = MAX_PHASE_RESET_COUNT_CFG - 1; i >= 0; i--)
	{
		if (m_phase_reset_cfg[fb_type][i].reset_time != 0 && m_phase_reset_cfg[fb_type][i].reset_time <= reset_time)
		{
			return m_phase_reset_cfg[fb_type][i].need_gold;
		}
	}

	return 0;
}

int PhaseFBConfig::GetLevelLimit(int fb_type)
{
	for (int i = 0; i < FB_PHASE_MAX_COUNT; i++)
	{
		if (m_level_cfg.item_list[i].fb_index != i)
		{
			return 0;
		}

		if (m_level_cfg.item_list[i].fb_type == fb_type)
		{
			return m_level_cfg.item_list[i].role_level;
		}
	}

	return 0;
}

int PhaseFBConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int fb_index = 0;
		if (!GetSubNodeValue(dataElement, "fb_index", fb_index) || fb_index < 0 || fb_index >= FB_PHASE_MAX_COUNT)
		{
			return -1;
		}

		PhaseLevelCfg::ConfigItem &cfg = m_level_cfg.item_list[fb_index];
		cfg.fb_index = fb_index;

		if (!GetSubNodeValue(dataElement, "fb_type", cfg.fb_type) || cfg.fb_type < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "fb_level", cfg.fb_level) || cfg.fb_level < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "role_level", cfg.role_level) || cfg.role_level < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -5;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "enter_pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "enter_pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "free_times", cfg.free_times) || cfg.free_times < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "reset_gold", cfg.reset_gold) || cfg.reset_gold < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "reward_exp", cfg.reward_exp) || cfg.reward_exp < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "auto_level", cfg.auto_level) || cfg.auto_level < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "open_task_id", cfg.open_task_id) || cfg.open_task_id < 0)
		{
			return -12;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("first_reward_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("first_reward");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -101 - i;
				}

				if (!cfg.first_reward_list[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("normal_reward_list");
			if (NULL == element)
			{
				return -200;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("normal_reward");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -201 - i;
				}

				if (!cfg.normal_reward_list[i].ReadConfig(item_element))
				{
					return - 251 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("reset_reward_list");
			if (NULL == element)
			{
				return -300;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("reset_reward");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -301 - i;
				}

				if (!cfg.reset_reward_list[i].ReadConfig(item_element))
				{
					return - 351 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		{
			cfg.monster_count = 0;

			char tag_name[32] = {0};
			for (int i = 1; i <= PhaseLevelCfg::MONSTER_COUNT_MAX; ++i)
			{
				SNPRINTF(tag_name, sizeof(tag_name), "monster_id%d", i);
				if (NULL == dataElement->FirstChildElement(tag_name))
				{
					break;
				}
				if (!GetSubNodeValue(dataElement, tag_name, cfg.monster_id_list[i - 1]) || cfg.monster_id_list[i - 1] <= 0)
				{
					return -500 - i;
				}

				SNPRINTF(tag_name, sizeof(tag_name), "monster_x%d", i);
				if (NULL == dataElement->FirstChildElement(tag_name))
				{
					break;
				}
				if (!GetSubNodeValue(dataElement, tag_name, cfg.monster_pos_list[i - 1].x) || cfg.monster_pos_list[i - 1].x <= 0)
				{
					return -600 - i;
				}

				SNPRINTF(tag_name, sizeof(tag_name), "monster_y%d", i);
				if (NULL == dataElement->FirstChildElement(tag_name))
				{
					break;
				}
				if (!GetSubNodeValue(dataElement, tag_name, cfg.monster_pos_list[i - 1].y) || cfg.monster_pos_list[i - 1].y <= 0)
				{
					return -700 - i;
				}

				cfg.monster_count++;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int PhaseFBConfig::InitPhaseResetCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -200000;
	}

	int total_count = 0;
	int last_fb_index = 0;
	while (NULL != data_element)
	{
		int fb_index = -1;
		if (!GetSubNodeValue(data_element, "fb_index", fb_index) || fb_index < 0 || fb_index >= FB_PHASE_MAX_COUNT)
		{
			return -1;
		}

		if (fb_index != last_fb_index)
		{
			total_count = 0;
		}
		last_fb_index = fb_index;

		if (total_count < 0 || total_count >= MAX_PHASE_RESET_COUNT_CFG)
		{
			return -2;
		}

		int reset_time = 0;
		if (!GetSubNodeValue(data_element, "reset_time", reset_time) || reset_time <= 0)
		{
			return -2;
		}

		PhaseFbResetCfg &cfg = m_phase_reset_cfg[fb_index][total_count];
		cfg.reset_time = reset_time;

		if (!GetSubNodeValue(data_element, "need_gold", cfg.need_gold) || cfg.need_gold <= 0)
		{
			return -3;
		}
		total_count++;

		data_element = data_element->NextSiblingElement();
	}
	return 0;
}
