#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "mojieconfig.hpp"
#include "item/itempool.h"
#include "skill/skilldef.hpp"
#include "skill/skillpool.hpp"

MojieConfig::MojieConfig()
{
	memset(m_mojie_max_level, 0 , sizeof(m_mojie_max_level));
}

MojieConfig::~MojieConfig()
{

}

bool MojieConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load MojieCfg fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + " xml root node error";
		return false;
	}

// 	{
// 		// 其他
// 		TiXmlElement *element = RootElement->FirstChildElement("other");
// 		if (NULL == element)
// 		{
// 			*err = path + " xml not other node ";
// 			return false;
// 		}
// 
// 		iRet = this->InitOtherCfg(element);
// 		if (0 != iRet)
// 		{
// 			sprintf(err_info, "%s InitOtherCfg fail %d ", path.c_str(), iRet);
// 			*err = err_info;
// 			return false;
// 		}
// 	}

	{
		// 等级属性
		TiXmlElement *element = RootElement->FirstChildElement("level");
		if (NULL == element)
		{
			*err = path + " xml not level node ";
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

	return true;
}

int MojieConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	return 0;
}


int MojieConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int mojie_type = -1;
		if (!GetSubNodeValue(dataElement, "mojie_type", mojie_type) || mojie_type <= INVALID_MOJIE_TYPE || mojie_type >= MOJIE_TYPE_MAX)
		{
			return -1;
		}

		int mojie_level = -1;
		
		if (!GetSubNodeValue(dataElement, "mojie_level", mojie_level) || mojie_level < 0 || mojie_level > MojieParam::MOJIE_MAX_LEVEL)
		{
			return -2;
		}

		if (0 < mojie_level)
		{
			MojieUplevelCfg &last_level_cfg = m_mojie_level_cfg[mojie_type][mojie_level - 1];

			if ((mojie_level - 1) != last_level_cfg.mojie_level)
			{
				return -3;
			}
		}

		MojieUplevelCfg &cfg = m_mojie_level_cfg[mojie_type][mojie_level];
		cfg.mojie_type = mojie_type;
		cfg.mojie_level = mojie_level;
		
		if (!GetSubNodeValue(dataElement, "has_skill", cfg.has_skill) || cfg.has_skill < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "skill_id", cfg.skill_id) || cfg.skill_id < 0 || cfg.skill_id >= SkillPool::MAX_SKILL_ID)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "skill_level", cfg.skill_level) || cfg.skill_level < 0 || cfg.skill_level > MAX_SKILL_LEVEL) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "use_global_cold_time", cfg.use_global_cold_time) || cfg.use_global_cold_time < 0) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "up_level_stuff_id", cfg.up_level_stuff_id) || cfg.up_level_stuff_id <= 0 || NULL == ITEMPOOL->GetItem(cfg.up_level_stuff_id)) 
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "up_level_stuff_num", cfg.up_level_stuff_num) || cfg.up_level_stuff_num <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "up_level_limit", cfg.up_level_limit) || cfg.up_level_limit <= 0) 
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) 
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) 
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) 
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) 
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) 
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) 
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) 
		{
			return -17;
		}

		if (!GetSubNodeValue(dataElement, "is_broadcast", cfg.is_broadcast) || cfg.is_broadcast < 0) 
		{
			return -18;
		}

		if (0 < cfg.mojie_level)
		{
			++m_mojie_max_level[cfg.mojie_type];
		}
		
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const MojieUplevelCfg * MojieConfig::GetMojieLevelCfg(int mojie_type, int mojie_level) const
{
	if (mojie_type <= INVALID_MOJIE_TYPE || mojie_type >= MOJIE_TYPE_MAX)
	{
		return NULL;
	}

	if (mojie_level < 0 || mojie_level > MojieParam::MOJIE_MAX_LEVEL || mojie_level > m_mojie_max_level[mojie_type])
	{
		return NULL;
	}

	return &m_mojie_level_cfg[mojie_type][mojie_level];
}
