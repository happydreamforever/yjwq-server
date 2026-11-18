#include "dropextendconfig.hpp"
#include "item/itempool.h"
#include "monster/drop/droppool.hpp"

DropExtendConfig::DropExtendConfig(): m_collect_drop_cut_count(0), m_collect_drop_2_cut_count(0)
{

}

DropExtendConfig::~DropExtendConfig()
{

}

bool DropExtendConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load DropExtendConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		TiXmlElement *root_element = RootElement->FirstChildElement("extra_drop_list");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->InitExtraDropConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitExtraDropConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("collect_extra_drop_list");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->InitCollectExtraDropConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitCollectExtraDropConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->InitOtherConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOtherConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("collect_extra_drop_cut");
		if (NULL == root_element)
		{
			*err = path + " xml not collect_extra_drop_cut node ";
			return false;
		}

		iRet = this->InitCollectCutConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitCollectCutConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("collect_extra_drop_list_2");
		if (NULL == root_element)
		{
			*err = path + " xml not collect_extra_drop_list_2 node ";
			return false;
		}

		iRet = this->InitCollectExtraDropSecondConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitCollectExtraDropSecondConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("collect_extra_drop_cut_2");
		if (NULL == root_element)
		{
			*err = path + " xml not collect_extra_drop_cut_2 node ";
			return false;
		}

		iRet = this->InitCollectCutSecondConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitCollectCutSecondConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int DropExtendConfig::InitExtraDropConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_max_level = 0;

	while (NULL != dataElement)
	{
 		ExtraDropItemCfg item_cfg;

 		if (!GetSubNodeValue(dataElement, "monster_min_level", item_cfg.monster_min_level) || item_cfg.monster_min_level < 0 || (last_max_level != 0 && item_cfg.monster_min_level <= last_max_level))
 		{
 			return -1;
 		}
 		
 		if (!GetSubNodeValue(dataElement, "monster_max_level", item_cfg.monster_max_level) || item_cfg.monster_max_level < item_cfg.monster_min_level)
 		{
 			return -2;
 		}
		last_max_level = item_cfg.monster_max_level;
 
		char str[256] = {0};
		
		item_cfg.drop_count = 0;
		bool has_empty_dropid = false;

		for (int i = 0; i < EXTRA_DROP_MAX_NUM; ++ i)
		{
			memset(str, 0, sizeof(str));
			sprintf(str, "dropid%d", i + 1);
			
			int drop_id = 0;
			if (!GetSubNodeValue(dataElement, str, drop_id) || drop_id < 0 || 
				(drop_id > 0 && NULL == DROPPOOL->GetDropConfig(drop_id)) ||
				(drop_id > 0 && has_empty_dropid))
			{
				return -12;
			}

			if (0 == drop_id)
			{
				has_empty_dropid = true;
			}

			else if (drop_id > 0)
			{
				item_cfg.dropid_list[item_cfg.drop_count] = drop_id;
				++ item_cfg.drop_count;
			}

		}

 		m_extra_drop_vec.push_back(item_cfg);
 
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int DropExtendConfig::InitCollectExtraDropConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_max_level = 0;

	while (NULL != dataElement)
	{
		ExtraDropItemCfg item_cfg;

		if (!GetSubNodeValue(dataElement, "monster_min_level", item_cfg.monster_min_level) || item_cfg.monster_min_level < 0 || (last_max_level != 0 && item_cfg.monster_min_level <= last_max_level))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "monster_max_level", item_cfg.monster_max_level) || item_cfg.monster_max_level < item_cfg.monster_min_level)
		{
			return -2;
		}
		last_max_level = item_cfg.monster_max_level;

		char str[256] = {0};

		item_cfg.drop_count = 0;
		bool has_empty_dropid = false;

		for (int i = 0; i < EXTRA_DROP_MAX_NUM; ++ i)
		{
			memset(str, 0, sizeof(str));
			sprintf(str, "dropid%d", i + 1);

			int drop_id = 0;
			if (!GetSubNodeValue(dataElement, str, drop_id) || drop_id < 0 || 
				(drop_id > 0 && NULL == DROPPOOL->GetDropConfig(drop_id)) ||
				(drop_id > 0 && has_empty_dropid))
			{
				return -12;
			}

			if (0 == drop_id)
			{
				has_empty_dropid = true;
			}

			else if (drop_id > 0)
			{
				item_cfg.dropid_list[item_cfg.drop_count] = drop_id;
				++ item_cfg.drop_count;
			}

		}

		m_collect_extra_drop_vec.push_back(item_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int DropExtendConfig::InitOtherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	if (!GetSubNodeValue(dataElement, "extradrop_time_gap", m_other_cfg.extradrop_time_gap) || m_other_cfg.extradrop_time_gap <= 0)
	{
		return -1;
	}

	return 0;
}

int DropExtendConfig::InitCollectCutConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	m_collect_drop_cut_count = 0;
	int last_drop_num = 0;
	int last_drop_per = 0;

	while (NULL != dataElement)
	{
		if (m_collect_drop_cut_count < 0 || m_collect_drop_cut_count >= EXTRA_DROP_COLLECT_CUT_MAX_NUM)
		{
			return -1;
		}

		DropExtendCollectCutDownCfg &cfg = m_collect_drop_cut_list[m_collect_drop_cut_count];

		if (!GetSubNodeValue(dataElement, "drop_num", cfg.drop_num) || cfg.drop_num <= 0 || (last_drop_num != 0 && cfg.drop_num >= last_drop_num))
		{
			return -2;
		}

		last_drop_num = cfg.drop_num;

		if (!GetSubNodeValue(dataElement, "drop_per", cfg.drop_per) || cfg.drop_per < 0 || (last_drop_per != 0 && cfg.drop_per <= last_drop_per))
		{
			return -3;
		}

		last_drop_per = cfg.drop_per;

		m_collect_drop_cut_count++;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int DropExtendConfig::InitCollectExtraDropSecondConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_max_level = 0;

	while (NULL != dataElement)
	{
		ExtraDropItemCfg item_cfg;

		if (!GetSubNodeValue(dataElement, "monster_min_level", item_cfg.monster_min_level) || item_cfg.monster_min_level < 0 || (last_max_level != 0 && item_cfg.monster_min_level <= last_max_level))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "monster_max_level", item_cfg.monster_max_level) || item_cfg.monster_max_level < item_cfg.monster_min_level)
		{
			return -2;
		}
		last_max_level = item_cfg.monster_max_level;

		char str[256] = { 0 };

		item_cfg.drop_count = 0;
		bool has_empty_dropid = false;

		for (int i = 0; i < EXTRA_DROP_MAX_NUM; ++i)
		{
			memset(str, 0, sizeof(str));
			sprintf(str, "dropid%d", i + 1);

			int drop_id = 0;
			if (!GetSubNodeValue(dataElement, str, drop_id) || drop_id < 0 ||
				(drop_id > 0 && NULL == DROPPOOL->GetDropConfig(drop_id)) ||
				(drop_id > 0 && has_empty_dropid))
			{
				return -12;
			}

			if (0 == drop_id)
			{
				has_empty_dropid = true;
			}

			else if (drop_id > 0)
			{
				item_cfg.dropid_list[item_cfg.drop_count] = drop_id;
				++item_cfg.drop_count;
			}

		}

		m_collect_extra_drop_2_vec.push_back(item_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int DropExtendConfig::InitCollectCutSecondConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	m_collect_drop_2_cut_count = 0;
	int last_drop_num = 0;
	int last_drop_per = 0;

	while (NULL != dataElement)
	{
		if (m_collect_drop_2_cut_count < 0 || m_collect_drop_2_cut_count >= EXTRA_DROP_COLLECT_CUT_MAX_NUM)
		{
			return -1;
		}

		DropExtendCollectSecondCutDownCfg &cfg = m_collect_drop_2_cut_list[m_collect_drop_2_cut_count];

		if (!GetSubNodeValue(dataElement, "drop_num", cfg.drop_num) || cfg.drop_num <= 0 || (last_drop_num != 0 && cfg.drop_num >= last_drop_num))
		{
			return -2;
		}

		last_drop_num = cfg.drop_num;

		if (!GetSubNodeValue(dataElement, "drop_per", cfg.drop_per) || cfg.drop_per < 0 || (last_drop_per != 0 && cfg.drop_per <= last_drop_per))
		{
			return -3;
		}

		last_drop_per = cfg.drop_per;

		m_collect_drop_2_cut_count++;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int DropExtendConfig::GetRandomExtraDropId(int monster_level)
{
	for(ExtraDropVec::const_iterator iter = m_extra_drop_vec.begin(); m_extra_drop_vec.end() != iter; ++ iter)
	{
		if (monster_level >= iter->monster_min_level && monster_level <= iter->monster_max_level && iter->drop_count)
		{
			int index = rand() % iter->drop_count;
			if (index >= 0 && index < EXTRA_DROP_MAX_NUM)
			{
				return iter->dropid_list[index];
			}
		}
	}

	return 0;
}

int DropExtendConfig::GetRandomCollectExtraDropId(int monster_level)
{
	for(CollectExtraDropVec::const_iterator iter = m_collect_extra_drop_vec.begin(); m_collect_extra_drop_vec.end() != iter; ++ iter)
	{
		if (monster_level >= iter->monster_min_level && monster_level <= iter->monster_max_level && iter->drop_count)
		{
			int index = rand() % iter->drop_count;
			if (index >= 0 && index < EXTRA_DROP_MAX_NUM)
			{
				return iter->dropid_list[index];
			}
		}
	}

	return 0;
}

int DropExtendConfig::GetRandomCollectCutPer(int drop_num)
{
	for (int i = 0; i < m_collect_drop_cut_count && i < EXTRA_DROP_COLLECT_CUT_MAX_NUM; ++i)
	{
		DropExtendCollectCutDownCfg&cfg = m_collect_drop_cut_list[i];
		if (drop_num >= cfg.drop_num)
		{
			return cfg.drop_per;
		}
	}

	return 10000;
}

int DropExtendConfig::GetRandomCollectSecondExtraDropId(int monster_level)
{
	for (CollectExtraDropVec::const_iterator iter = m_collect_extra_drop_2_vec.begin(); m_collect_extra_drop_2_vec.end() != iter; ++iter)
	{
		if (monster_level >= iter->monster_min_level && monster_level <= iter->monster_max_level && iter->drop_count)
		{
			int index = rand() % iter->drop_count;
			if (index >= 0 && index < EXTRA_DROP_MAX_NUM)
			{
				return iter->dropid_list[index];
			}
		}
	}

	return 0;
}

int DropExtendConfig::GetRandomCollectSecondCutPer(int drop_num)
{
	for (int i = 0; i < m_collect_drop_2_cut_count && i < EXTRA_DROP_COLLECT_SECOND_CUT_MAX_NUM; ++i)
	{
		DropExtendCollectSecondCutDownCfg &cfg = m_collect_drop_2_cut_list[i];
		if (drop_num >= cfg.drop_num)
		{
			return cfg.drop_per;
		}
	}

	return 10000;
}
