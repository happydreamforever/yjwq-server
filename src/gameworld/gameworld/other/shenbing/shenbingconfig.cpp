#include "shenbingconfig.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"

ShenBingConfig::ShenBingConfig()
{

}

ShenBingConfig::~ShenBingConfig()
{

}

bool ShenBingConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load ShenbingConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// 等级属性
		TiXmlElement *element = RootElement->FirstChildElement("level_attr");
		if (NULL == element)
		{
			*err = path + " xml not level_attr node ";
			return false;
		}

		iRet = this->InitLevelCfg(element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitLevelCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 技能
		TiXmlElement *element = RootElement->FirstChildElement("skill");
		if (NULL == element)
		{
			*err = path + " xml not skill node ";
			return false;
		}

		iRet = this->InitSkillCfg(element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitSkillCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 升级物品
		TiXmlElement *element = RootElement->FirstChildElement("up_level_stuff");
		if (NULL == element)
		{
			*err = path + " xml not up_level_stuff node ";
			return false;
		}

		iRet = this->InitUpLevelStuffCfg(element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitUpLevelStuffCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}


int ShenBingConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level < 0 || level > ShenBingConfig::MAX_SHENBING_LEVEL)
		{
			return -1;
		}

		ShenBingLevelCfg &cfg = m_level_cfg_list[level];
		if (0 != cfg.level)
		{
			return -2;
		}

		cfg.level = level;

		if (!GetSubNodeValue(dataElement, "uplevel_exp", cfg.uplevel_exp) || cfg.uplevel_exp < 0) return -111;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(dataElement, "per_jingzhun", cfg.per_jingzhun) || cfg.per_jingzhun < 0) return -108;

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast)) return -109;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShenBingConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int skill_idx = 0;
		if (!GetSubNodeValue(dataElement, "skill_idx", skill_idx) || skill_idx < 0 || skill_idx >= MAX_SHENBING_SKILL_COUNT)
		{
			return -1;
		}

		int skill_level = 0;
		if (!GetSubNodeValue(dataElement, "skill_level", skill_level) || skill_level <= 0 || skill_level > MAX_SHENBING_SKILL_LEVEL)
		{
			return -2;
		}

		ShenBingSkillCfg &cfg = m_skill_cfg_list[skill_idx][skill_level];
		if (0 != cfg.skill_level)
		{
			return -3;
		}

		cfg.skill_idx = skill_idx;
		cfg.skill_level = skill_level;

		if (!GetSubNodeValue(dataElement, "shenbing_level", cfg.shenbing_level) || cfg.shenbing_level < 0) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "param_a", cfg.param_a) || cfg.param_a < 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "param_b", cfg.param_b) || cfg.param_b < 0) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "param_c", cfg.param_c) || cfg.param_c < 0) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "param_d", cfg.param_d) || cfg.param_d < 0) 
		{
			return -7;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShenBingConfig::InitUpLevelStuffCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_up_level_item_index = -1;
	while (NULL != dataElement)
	{
		int up_level_item_index = 0;
		if (!GetSubNodeValue(dataElement, "up_level_item_index", up_level_item_index) || up_level_item_index < 0 || up_level_item_index > ShenBingConfig::MAX_UP_LEVEL_ITEM_COUNT || up_level_item_index <= last_up_level_item_index)
		{
			return -1;
		}

		ShenBingUpLevelStuffCfg &cfg = m_uplevel_item_list[up_level_item_index];
		cfg.up_level_item_index = up_level_item_index;
		last_up_level_item_index = up_level_item_index;

		if (!GetSubNodeValue(dataElement, "up_level_item_id", cfg.up_level_item_id) || cfg.up_level_item_id < 0 || NULL == ITEMPOOL->GetItem(cfg.up_level_item_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "level_exp", cfg.level_exp) || cfg.level_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "baoji_per", cfg.baoji_per) || cfg.baoji_per < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "baoji_mul", cfg.baoji_mul) || cfg.baoji_mul <= 0)
		{
			return -5;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const ShenBingLevelCfg * ShenBingConfig::GetShenBingLevelCfg(int level)
{
	if (level < 0 || level > MAX_SHENBING_LEVEL || m_level_cfg_list[level].level != level)
	{
		return NULL;
	}

	return &m_level_cfg_list[level];
}

const ShenBingSkillCfg * ShenBingConfig::GetShenBingSkillCfg(int skill_idx, int skill_level)
{
	if (skill_idx < 0 || skill_idx >= MAX_SHENBING_SKILL_COUNT || skill_level <= 0 || skill_level > MAX_SHENBING_SKILL_LEVEL)
	{
		return NULL;
	}

	if (m_skill_cfg_list[skill_idx][skill_level].skill_level <= 0)
	{
		return NULL;
	}

	return &m_skill_cfg_list[skill_idx][skill_level];
}

const ShenBingUpLevelStuffCfg * ShenBingConfig::GetUpLevelStuffCfg(int stuff_index)
{
	if (stuff_index < 0 || stuff_index >= ShenBingConfig::MAX_UP_LEVEL_ITEM_COUNT)
		return NULL;

	return &m_uplevel_item_list[stuff_index];
}