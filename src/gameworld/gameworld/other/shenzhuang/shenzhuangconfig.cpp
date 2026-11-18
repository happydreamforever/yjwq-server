#include "item/itempool.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "servercommon/servercommon.h"
#include "shenzhuangconfig.hpp"
#include "skill/skillpool.hpp"

ShenZhuangConfig::ShenZhuangConfig() : m_max_level(0), m_reward_level_max(0)
{

}

ShenZhuangConfig::~ShenZhuangConfig()
{

}

bool ShenZhuangConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load ShenZhuangConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();

	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	LOAD_CONFIG("other", InitOtherCfg);
	LOAD_CONFIG("uplevel", InitUplevelConfig);
	LOAD_CONFIG("down_scene", InitDownSceneConfig);
	LOAD_CONFIG("reward_percent", InitRewardPercentConfig);

	return true;
}

int ShenZhuangConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElem, "drop_level_max_times", m_other_cfg.drop_level_max_times) || m_other_cfg.drop_level_max_times < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElem, "gain_max_times", m_other_cfg.gain_max_times) || m_other_cfg.gain_max_times < 0)
	{
		return -2;
	}

	return 0;
}

int ShenZhuangConfig::InitUplevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	int last_part_index = -1;
	int last_level = 0;
	
	while (NULL != dataElem)
	{
		int part_index = 0;
		if (!GetSubNodeValue(dataElem, "index", part_index) || part_index >= SHENZHUANG_MAX_PART)
		{
			return -1;
		}

		if (part_index != last_part_index)
		{
			if (1 != part_index - last_part_index)
			{
				return -200;
			}

			last_part_index = part_index;
			last_level = 0;
		}

		SZPartItemCfg &part_cfg = m_part_list[part_index];
		part_cfg.part_index = part_index;

		int level = 0;
		if (!GetSubNodeValue(dataElem, "level", level) || 1 != level - last_level || level > SHENZHUANG_MAX_LEVEL)
		{
			return -2;
		}
		last_level = level;

		if (level > m_max_level)
		{
			m_max_level = level;
		}
		
		SZUplevelItemCfg &item_cfg = part_cfg.uplevel_list[level];
		item_cfg.index = part_index;
		item_cfg.level = level;

		if (!GetSubNodeValue(dataElem, "stuff_id", item_cfg.stuff_id) || NULL == ITEMPOOL->GetItem(item_cfg.stuff_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElem, "stuff_num", item_cfg.stuff_num) || item_cfg.stuff_num <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElem, "gongji", item_cfg.gongji) || item_cfg.gongji < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElem, "fangyu", item_cfg.fangyu) || item_cfg.fangyu < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElem, "maxhp", item_cfg.maxhp) || item_cfg.maxhp < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElem, "mingzhong", item_cfg.mingzhong) || item_cfg.mingzhong < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElem, "shanbi", item_cfg.shanbi) || item_cfg.shanbi < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElem, "baoji", item_cfg.baoji) || item_cfg.baoji < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElem, "jianren", item_cfg.jianren) || item_cfg.jianren < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElem, "red_ratio_1", item_cfg.red_ratio_1) || item_cfg.red_ratio_1 < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElem, "red_ratio_2", item_cfg.red_ratio_2) || item_cfg.red_ratio_2 < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElem, "red_ratio_3", item_cfg.red_ratio_3) || item_cfg.red_ratio_3 < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElem, "pink_ratio", item_cfg.pink_ratio) || item_cfg.pink_ratio < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElem, "downlevel_rate", item_cfg.downlevel_rate) || item_cfg.downlevel_rate < 0)
		{
			return -20;
		}

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

int ShenZhuangConfig::InitDownSceneConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	while (NULL != dataElem)
	{
		int down_scene_id = 0;
		if (!GetSubNodeValue(dataElem, "down_scene_id", down_scene_id) || down_scene_id <= 0)
		{
			return -1;
		}

		m_scene_id_set.insert(down_scene_id);

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

int ShenZhuangConfig::InitRewardPercentConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	while (NULL != dataElem)
	{
		int exceed_level = 0;
		if (!GetSubNodeValue(dataElem, "exceed_level", exceed_level) || exceed_level != m_reward_level_max || exceed_level > REWARD_LEVEL_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElem, "reward_percent", m_reward_percent_list[exceed_level]))
		{
			return -2;
		}

		m_reward_level_max++;

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

const SZUplevelItemCfg *ShenZhuangConfig::GetUplevelItemCfg(int part_index, int level)
{
	if (part_index < 0 || part_index >= SHENZHUANG_MAX_PART || level <= 0 || level > SHENZHUANG_MAX_LEVEL)
	{
		return NULL;
	}

	return &m_part_list[part_index].uplevel_list[level];
}

bool ShenZhuangConfig::IsDownScene(int scene_id)
{
	return m_scene_id_set.end() != m_scene_id_set.find(scene_id);
}

int ShenZhuangConfig::GetRewardPercent(int exceed_level)
{
	if (exceed_level < 0)
	{
		exceed_level = 0;
	}

	if (exceed_level >= 0 && exceed_level <= m_reward_level_max && exceed_level <= REWARD_LEVEL_MAX)
	{
		return m_reward_percent_list[exceed_level];
	}

	return 0;
}