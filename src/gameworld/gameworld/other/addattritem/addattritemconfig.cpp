#include "addattritemconfig.hpp"
#include "servercommon/addattritemdef.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "item/itempool.h"

AddAttrItemConfig::AddAttrItemConfig()
{

}

AddAttrItemConfig::~AddAttrItemConfig()
{

}

bool AddAttrItemConfig::Init(std::string configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("attr", InitAttrCfg);

	return true;
}

const AddAttrItemAttrCfg * AddAttrItemConfig::GetAttrCfgByItemId(ItemID item_id)
{
	for (const auto &cfg : m_add_attr_item_cfg_vec)
	{
		if (cfg.item_id == item_id)
		{
			return &cfg;
		}
	}

	return nullptr;
}

const AddAttrItemAttrCfg * AddAttrItemConfig::GetAttrCfgByIndex(int index)
{
	if (index < 0 || index >= static_cast<int>(m_add_attr_item_cfg_vec.size()))
	{
		return nullptr;
	}

	return &m_add_attr_item_cfg_vec[index];
}

int AddAttrItemConfig::InitAttrCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		AddAttrItemAttrCfg cfg;
		if (!GetSubNodeValue(dataElement, "index", cfg.index) || cfg.index < 0 || cfg.index >= ADD_ATTR_ITEM_MAX_TYPE_COUNT || 
			cfg.index != static_cast<int>(m_add_attr_item_cfg_vec.size()))
		{
			return -1;
		}

		auto iter = m_add_attr_item_cfg_vec.rbegin();
		if (iter != m_add_attr_item_cfg_vec.rend() && iter->index + 1 != cfg.index)
		{
			return -100;
		}

		if (!GetSubNodeValue(dataElement, "item_id", cfg.item_id) || nullptr == ITEMPOOL->GetItem(cfg.item_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) 
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) 
		{
			return -9;
		}

		m_add_attr_item_cfg_vec.push_back(cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}
