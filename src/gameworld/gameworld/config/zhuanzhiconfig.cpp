#include "zhuanzhiconfig.hpp"
#include "item/itempool.h"
#include <set>
#include "item/itembase.h"

ZhuanzhiConfig::ZhuanzhiConfig() : m_change_item_cfgcount(0), m_zhuanzhi_stuff_id(0)
{

}

ZhuanzhiConfig::~ZhuanzhiConfig()
{

}

bool ZhuanzhiConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load ZhuanzhiConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// ÔÓÏîÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOtherCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("item_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not item_cfg node ";
			return false;
		}

		iRet = this->InitItemChangeCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitItemChangeCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int ZhuanzhiConfig::InitItemChangeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	std::set<ItemID> repeat_checker;

	while (NULL != dataElement)
	{
		if (m_change_item_cfgcount >= CHANGE_ITEM_CFG_MAX_COUNT)
		{
			return -1;
		}

		ItemID item_id = 0; const ItemBase *item_base = NULL;
		if (!GetSubNodeValue(dataElement, "prof_1", item_id))
		{
			return -2;
		}
		m_change_item_cfglist[m_change_item_cfgcount].item_list[PROF_TYPE_PROF_1] = item_id;

		item_base = ITEMPOOL->GetItem(item_id);
		if (NULL == item_base || PROF_TYPE_PROF_1 != item_base->GetLimitProf())
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "prof_2", item_id))
		{
			return -4;
		}
		m_change_item_cfglist[m_change_item_cfgcount].item_list[PROF_TYPE_PROF_2] = item_id;

		item_base = ITEMPOOL->GetItem(item_id);
		if (NULL == item_base || PROF_TYPE_PROF_2 != item_base->GetLimitProf())
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "prof_3", item_id))
		{
			return -6;
		}
		m_change_item_cfglist[m_change_item_cfgcount].item_list[PROF_TYPE_PROF_3] = item_id;

		item_base = ITEMPOOL->GetItem(item_id);
		if (NULL == item_base || PROF_TYPE_PROF_3 != item_base->GetLimitProf())
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "prof_4", item_id))
		{
			return -8;
		}
		m_change_item_cfglist[m_change_item_cfgcount].item_list[PROF_TYPE_PROF_4] = item_id;

		item_base = ITEMPOOL->GetItem(item_id);
		if (NULL == item_base || PROF_TYPE_PROF_4 != item_base->GetLimitProf())
		{
			return -9;
		}

		for (int i = PROF_TYPE_INVALID + 1; i < PROF_TYPE_PROF_NO_LIMIT; ++ i)
		{
			int prof_itemid = m_change_item_cfglist[m_change_item_cfgcount].item_list[i];
			m_itemid_cfgindex_map[prof_itemid] = m_change_item_cfgcount;

			if (repeat_checker.end() != repeat_checker.find(prof_itemid))
			{
				return -10;
			}
			repeat_checker.insert(prof_itemid);
		}

		++ m_change_item_cfgcount;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}


int ZhuanzhiConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "zhuanzhi_stuff_id", m_zhuanzhi_stuff_id) || NULL == ITEMPOOL->GetItem(m_zhuanzhi_stuff_id))
		{
			return -1;
		}
	}

	return 0;
}

bool ZhuanzhiConfig::GetChangeItemID(ItemID old_itemid, int to_prof, ItemID *new_itemid)
{
	if (NULL == new_itemid || to_prof <= PROF_TYPE_INVALID || to_prof >= PROF_TYPE_MAX)
	{
		return false;
	}

	std::map<ItemID, int>::iterator it = m_itemid_cfgindex_map.find(old_itemid);
	if (m_itemid_cfgindex_map.end() == it)
	{
		return false;
	}

	int cfg_idx = it->second;
	if (cfg_idx < 0 || cfg_idx >= m_change_item_cfgcount)
	{
		return false;
	}

	*new_itemid = m_change_item_cfglist[cfg_idx].item_list[to_prof];
	return true;
}

