#include "magicalpreciouscfg.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include <string>

MagicalPreciousCfg::MagicalPreciousCfg():m_max_chapter_count(0)
{
	memset(m_chapter_task_count, 0, sizeof(m_chapter_task_count));
}

MagicalPreciousCfg::~MagicalPreciousCfg()
{
}

bool MagicalPreciousCfg::Init(const std::string &configname, std::string *err)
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
		TiXmlElement *lvl_element = RootElement->FirstChildElement("other");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *lvl_element = RootElement->FirstChildElement("chapter_cfg");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [chapter_cfg].";
			return false;
		}

		iRet = this->InitChapterTaskCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitChapterTaskCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *lvl_element = RootElement->FirstChildElement("finish_chapter_reward_cfg");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [finish_chapter_reward_cfg].";
			return false;
		}

		iRet = this->InitFinishChapterRewardCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitFinishChapterRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const int MagicalPreciousCfg::GetChapterMaxRewardIndex(int chapter)
{
	if (chapter < 0 || chapter >= m_max_chapter_count || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER)
	{
		return 0;
	}

	return m_chapter_task_count[chapter];
}

const MagicalPreciousChapterCfg * MagicalPreciousCfg::GetChapterTaskCfg(short chapter, short reward_index)
{
	if (chapter < 0 || chapter >= m_max_chapter_count || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER)
	{
		return NULL;
	}

	if (reward_index < 0 || reward_index >= m_chapter_task_count[chapter] || reward_index >= MAGICAL_PRECIOUS_MAX_REWARD_INDEX)
	{
		return NULL;
	}

	if (m_chapter_cfg[chapter][reward_index].condition_type <= CONDITION_TYPE_INVALID || m_chapter_cfg[chapter][reward_index].condition_type >= MAX_CONDITION_TYPE)
	{
		return NULL;
	}

	return &m_chapter_cfg[chapter][reward_index];
}

const MagicalPreciousFinishChapterRewardCfg * MagicalPreciousCfg::GetFinishChapterRewardCfg(short chapter)
{
	if (chapter < 0 || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER)
	{
		return NULL;
	}

	if (m_chapter_finish_cfg[chapter].chapter_id != chapter)
	{
		return NULL;
	}

	return &m_chapter_finish_cfg[chapter];
}

std::vector<const MagicalPreciousChapterCfg *> MagicalPreciousCfg::GetChapterCfgByCondition(int condition_type)
{
	std::vector<const MagicalPreciousChapterCfg *> cfg_vec;
	for (int i = 0; i < MAGICAL_PRECIOUS_MAX_CHAPTER && i < m_max_chapter_count; ++i)
	{
		for (int j = 0; j < MAGICAL_PRECIOUS_MAX_REWARD_INDEX && j < m_chapter_task_count[i]; ++j)
		{
			const MagicalPreciousChapterCfg *cfg = nullptr;
			if (condition_type == m_chapter_cfg[i][j].condition_type)
			{
				cfg = &m_chapter_cfg[i][j];
				cfg_vec.push_back(cfg);
			}
		}
	}

	return cfg_vec;
}

int MagicalPreciousCfg::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "open_level", m_other_cfg.open_level) || m_other_cfg.open_level < 0 || m_other_cfg.open_level > MAX_ROLE_LEVEL)
	{
		return -1;
	}

	return 0;
}

int MagicalPreciousCfg::InitChapterTaskCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_chapter = -1;
	while (NULL != dataElement)
	{
		int chapter = -1;
		if (!GetSubNodeValue(dataElement, "chapter_id", chapter) || chapter < 0 || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER)
		{
			return -1;
		}
		
		int reward_index = -1;
		if (!GetSubNodeValue(dataElement, "reward_index", reward_index) || reward_index < 0 || reward_index >= MAGICAL_PRECIOUS_MAX_REWARD_INDEX)
		{
			return -2;
		}

		MagicalPreciousChapterCfg &cfg = m_chapter_cfg[chapter][reward_index];

		cfg.chapter_id = chapter;
		cfg.reward_index = reward_index;

		if (last_chapter != chapter)
		{
			m_max_chapter_count++;
		}
		last_chapter = chapter;

		if (!GetSubNodeValue(dataElement, "condition_type", cfg.condition_type) || cfg.condition_type <= CONDITION_TYPE_INVALID || cfg.condition_type >= MAX_CONDITION_TYPE)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "shenwang_reward", cfg.shenwang_reward) || cfg.shenwang_reward < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "bind_gold_reward", cfg.bind_gold_reward) || cfg.bind_gold_reward < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "param_a", cfg.param_a) || cfg.param_a < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "param_b", cfg.param_b) || cfg.param_b < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "param_c", cfg.param_c) || cfg.param_c < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "mojing_reward", cfg.mojing_reward) || cfg.mojing_reward < 0)
		{
			return -9;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("reward_item_list");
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
					if (cfg.reward_item[i].item_id == 0)
					{
						break;
					}

					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		++m_chapter_task_count[chapter];

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int MagicalPreciousCfg::InitFinishChapterRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int chapter = -1;
		if (!GetSubNodeValue(dataElement, "chapter_id", chapter) || chapter < 0 || chapter >= MAGICAL_PRECIOUS_MAX_CHAPTER)
		{
			return -1;
		}

		MagicalPreciousFinishChapterRewardCfg &cfg = m_chapter_finish_cfg[chapter];
		cfg.chapter_id = chapter;

		if (!GetSubNodeValue(dataElement, "valid_time", cfg.valid_time) || cfg.valid_time < 0)
		{
			return -2;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("reward_item_list");
			if (NULL == element)
			{
				return -100;
			}

			cfg.reward_item_count = 0;
			TiXmlElement *item_element = element->FirstChildElement("reward_item");
			while (NULL != item_element)
			{
				if (cfg.reward_item_count >= MagicalPreciousFinishChapterRewardCfg::MAX_REWARD_ITEM_NUM)
				{
					return -101 - cfg.reward_item_count;
				}

				if (!cfg.reward_item[cfg.reward_item_count].ReadConfig(item_element))
				{
					if (0 == cfg.reward_item[cfg.reward_item_count].item_id)
					{
						break;
					}

					return - 151 - cfg.reward_item_count;
				}

				cfg.reward_item_count++;
				item_element = item_element->NextSiblingElement();
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}
