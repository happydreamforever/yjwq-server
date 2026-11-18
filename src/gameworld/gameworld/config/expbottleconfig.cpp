#include "expbottleconfig.hpp"

#include "gamecommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include <string>

#include "item/itempool.h"

ExpBottleConfig::ExpBottleConfig()
{

}

ExpBottleConfig::~ExpBottleConfig()
{

}

bool ExpBottleConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load ExpBottle Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *ll_element = RootElement->FirstChildElement("bottle_lv_list");
		if (NULL == ll_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitLvCfg(ll_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLvCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *ll_element = RootElement->FirstChildElement("bottle_item_list");
		if (NULL == ll_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitItemCfg(ll_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitItemCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const ExpBottleLvCfg * ExpBottleConfig::GetExpBottleLvCfg(int role_lv)
{
	for (int i = 0; i < EXP_BOTTLE_LV_CFG_MAX; i++)
	{
		if (role_lv >= m_bottle_lv_list[i].min_lv && role_lv <= m_bottle_lv_list[i].max_lv)
		{
			return &m_bottle_lv_list[i];
		}
	}

	return NULL;
}

const ExpBottleItemCfg * ExpBottleConfig::GetExpBottleItemCfg(int seq)
{
	for (int i = 0; i < m_bottle_item_count && i < EXP_BOTTLE_ITEM_CFG_MAX; i++)
	{
		if (seq == m_bottle_item_list[i].seq)
		{
			return &m_bottle_item_list[i];
		}
	}

	return NULL;
}

int ExpBottleConfig::InitLvCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int lv_idx = 0;
		if (!GetSubNodeValue(dataElement, "lv_idx", lv_idx) || lv_idx < 0 || lv_idx >= EXP_BOTTLE_LV_CFG_MAX)
		{
			return -16;
		}

		ExpBottleLvCfg *logic_cfg = &m_bottle_lv_list[lv_idx];
		if (0 != logic_cfg->min_lv)
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "min_lv", logic_cfg->min_lv) || logic_cfg->min_lv <= 0)
		{
			return -171;
		}
		if (!GetSubNodeValue(dataElement, "max_lv", logic_cfg->max_lv) || logic_cfg->max_lv <= 0)
		{
			return -181;
		}
		if (!GetSubNodeValue(dataElement, "use_maxcount", logic_cfg->use_maxcount) || logic_cfg->use_maxcount <= 0)
		{
			return -191;
		}
		if (!GetSubNodeValue(dataElement, "transform_maxcount", logic_cfg->transform_maxcount) || logic_cfg->transform_maxcount <= 0)
		{
			return -192;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ExpBottleConfig::InitItemCfg(TiXmlElement *RootElement)
{
	m_bottle_item_count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (m_bottle_item_count >= EXP_BOTTLE_ITEM_CFG_MAX)
		{
			return -888;
		}

		ExpBottleItemCfg *logic_cfg = &m_bottle_item_list[m_bottle_item_count];
		if (0 != logic_cfg->seq)
		{
			return -151;
		}

		if (!GetSubNodeValue(dataElement, "seq", logic_cfg->seq) || logic_cfg->seq <= 0)
		{
			return -161;
		}
		if (!GetSubNodeValue(dataElement, "need_lv", logic_cfg->need_lv) || logic_cfg->need_lv <= 0)
		{
			return -171;
		}
		if (!GetSubNodeValue(dataElement, "cost_exp", logic_cfg->cost_exp) || logic_cfg->cost_exp <= 0)
		{
			return -181;
		}
		if (!GetSubNodeValue(dataElement, "bottle_itemid", logic_cfg->bottle_itemid) || logic_cfg->bottle_itemid <= 0)
		{
			return -191;
		}
		if (NULL == ITEMPOOL->GetItem(logic_cfg->bottle_itemid))
		{
			return -192;
		}

		++ m_bottle_item_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}


