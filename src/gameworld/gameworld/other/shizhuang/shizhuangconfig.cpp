#include "shizhuangconfig.h"
#include "item/itempool.h"

ShizhuangConfig::ShizhuangConfig()
{

}

ShizhuangConfig::~ShizhuangConfig()
{

}

bool ShizhuangConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load ShizhuangConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		TiXmlElement *root_element = RootElement->FirstChildElement("cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not cfg node ";
			return false;
		}

		iRet = this->InitItemCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitItemCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("upgrade");
		if (NULL == root_element)
		{
			*err = path + " xml not upgrade node ";
			return false;
		}

		iRet = this->InitUpgradeCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitUpgradeCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

ShizhuangItemConfig * ShizhuangConfig::GetItemCfg(int part, int index)
{
	if (part >= 0 && part < SHIZHUANG_TYPE_MAX && index > 0 && index <= SHIZHUANG_MAX_INDEX)
	{
		if (m_item_cfglist[part][index].IsValid())
		{
			return &m_item_cfglist[part][index];
		}
	}

	return NULL;
}

const ShizhaungUpgradeConfig * ShizhuangConfig::GetUpgradeCfg(int part_type, int index, int grade)
{
	UpGradeVec::const_iterator iter = m_upgrade_cfg_vec.begin();
	while(iter != m_upgrade_cfg_vec.end())
	{
		if (iter->part_type == part_type && iter->index == index && iter->grade == grade)
		{
			return &(*iter);
		}

		++ iter;
	}

	return NULL;
}

int ShizhuangConfig::InitItemCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int part_type = 0;
		if (!GetSubNodeValue(dataElement, "part_type", part_type) || part_type < 0 || part_type >= SHIZHUANG_TYPE_MAX)
		{
			return -1;
		}

		int index = 0;
		if (!GetSubNodeValue(dataElement, "index", index) || index <= 0 || index > SHIZHUANG_MAX_INDEX)
		{
			return -2;
		}

		ShizhuangItemConfig &item_cfg = m_item_cfglist[part_type][index];
		if (item_cfg.IsValid())
		{
			return -3;
		}

		item_cfg.part_type = part_type;
		item_cfg.index = index;

		if (!GetSubNodeValue(dataElement, "maxhp", item_cfg.maxhp) || item_cfg.maxhp < 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "gongji", item_cfg.gongji) || item_cfg.gongji < 0) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", item_cfg.fangyu) || item_cfg.fangyu < 0) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "valid_secs", item_cfg.valid_timestamp) || item_cfg.valid_timestamp < 0)
		{
			return -8;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}


int ShizhuangConfig::InitUpgradeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_part_type = 0;
	int last_index = 0;
	int last_grade = 0;

	while (NULL != dataElement)
	{
		static ShizhaungUpgradeConfig temp_cfg;
		temp_cfg.Reset();

		if (!GetSubNodeValue(dataElement, "part_type", temp_cfg.part_type) || temp_cfg.part_type < SHIZHUANG_TYPE_WUQI || temp_cfg.part_type >= SHIZHUANG_TYPE_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "index", temp_cfg.index) || temp_cfg.index <= 0 || temp_cfg.index > SHIZHUANG_MAX_INDEX)
		{
			return -2;
		}

		if (last_part_type != temp_cfg.part_type || last_index != temp_cfg.index)
		{
			last_grade = 0;
		}

		if (!GetSubNodeValue(dataElement, "level", temp_cfg.grade) || temp_cfg.grade < 0 || temp_cfg.grade != last_grade + 1)
		{
			return -3;
		}
		last_grade = temp_cfg.grade;
		last_index = temp_cfg.index;
		last_part_type = temp_cfg.part_type;

		if (!GetSubNodeValue(dataElement, "need_stuff", temp_cfg.stuff_id) || NULL == ITEMPOOL->GetItem(temp_cfg.stuff_id))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "stuff_count", temp_cfg.stuff_num) || temp_cfg.stuff_num <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", temp_cfg.max_hp) || temp_cfg.max_hp < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "gongji", temp_cfg.gongji) || temp_cfg.gongji < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", temp_cfg.fangyu) || temp_cfg.fangyu < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", temp_cfg.mingzhong) || temp_cfg.mingzhong < 0)
		{
			return -9;
		}

		m_upgrade_cfg_vec.push_back(temp_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

