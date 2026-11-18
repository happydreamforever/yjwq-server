#include "tuhaojinconfig.hpp"
#include "obj/character/role.h"
#include "item/itemextern.hpp"
#include "world.h"
#include <servercommon/configcommon.h>

TuHaoJinConfig::TuHaoJinConfig() : max_tuhaojin_level(0)
{

}

TuHaoJinConfig::~TuHaoJinConfig()
{

}

bool TuHaoJinConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load TuHaoJinConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *root_element = RootElement->FirstChildElement("level_cfg");
		if (NULL == root_element)
		{
			*err = configname + ": no [level_cfg].";
			return false;
		}

		iRet = this->InitLevelConfig(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const TuhaojinLevelConfig * TuHaoJinConfig::GetTuhaojinLevelCfg(short level)
{
	if (level < 0 || level > max_tuhaojin_level || level > TUHAOJIN_MAX_LEVEL)
	{
		return NULL;
	}

	if (m_tuhaojin_level_cfg[level].tuhaojin_level != level)
	{
		return NULL;
	}

	return  &m_tuhaojin_level_cfg[level];
}

int TuHaoJinConfig::InitLevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_tuhaojin_color = 0;
	while (NULL != data_element)
	{
		if (max_tuhaojin_level >= TUHAOJIN_MAX_LEVEL)
		{
			return -1000;
		}

		short tuhaojin_level = 0;
		if (!GetSubNodeValue(data_element, "tuhaojin_level", tuhaojin_level) || tuhaojin_level < 0 || tuhaojin_level > TUHAOJIN_MAX_LEVEL)
		{
			return -1;
		}

		max_tuhaojin_level = tuhaojin_level;
		TuhaojinLevelConfig &cfg = m_tuhaojin_level_cfg[tuhaojin_level];
		cfg.tuhaojin_level = tuhaojin_level;

		if (!GetSubNodeValue(data_element, "tuhaojin_color_id", cfg.tuhaojin_color_id) || cfg.tuhaojin_color_id < 0 || cfg.tuhaojin_color_id < last_tuhaojin_color)
		{
			return -2;
		}
		last_tuhaojin_color = cfg.tuhaojin_color_id;

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "jianren", cfg.baoji) || cfg.jianren < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "is_notice", cfg.is_notice) || cfg.is_notice < 0)
		{
			return -10;
		}

		TiXmlElement *Itemelement = data_element->FirstChildElement("common_item");
		if (!cfg.common_item.ReadConfig(Itemelement) && cfg.common_item.item_id != 0)
		{
			return -100;
		}
		
		Itemelement = data_element->FirstChildElement("prof_one_item");
		if (!cfg.prof_one_item.ReadConfig(Itemelement) && cfg.prof_one_item.item_id != 0)
		{
			return -101;
		}
		
		Itemelement = data_element->FirstChildElement("prof_two_item");
		if (!cfg.prof_two_item.ReadConfig(Itemelement) && cfg.prof_two_item.item_id != 0)
		{
			return -102;
		}

		Itemelement = data_element->FirstChildElement("prof_three_item");
		if (!cfg.prof_three_item.ReadConfig(Itemelement) && cfg.prof_three_item.item_id != 0)
		{
			return -103;
		}

		Itemelement = data_element->FirstChildElement("prof_four_item");
		if (!cfg.prof_four_item.ReadConfig(Itemelement) && cfg.prof_four_item.item_id != 0)
		{
			return -104;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


