#include "huangchenghuizhanconfig.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "item/itempool.h"
#include <algorithm>

HuangchenghuizhanConfig::HuangchenghuizhanConfig()
{
}

HuangchenghuizhanConfig::~HuangchenghuizhanConfig()
{

}

bool HuangchenghuizhanConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load HuangchenghuizhanConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("refresh");
		if (NULL == element)
		{
			*err = configname + ": no [refresh].";
			return false;
		}

		iRet = this->InitRefreshCfg(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitRefreshCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("pos");
		if (NULL == element)
		{
			*err = configname + ": no [pos].";
			return false;
		}

		iRet = this->InitPosCfg(element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("monster_exp");
		if (NULL == element)
		{
			*err = configname + ": no [monster_exp].";
			return false;
		}

		iRet = this->InitExpCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitExpCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("need_log_drop");
		if (NULL == element)
		{
			*err = configname + ": no [need_log_drop].";
			return false;
		}

		iRet = this->InitLogItemCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitLogItemCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int HuangchenghuizhanConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

 	if (!GetSubNodeValue(dataElement, "scene_id", m_other_cfg.sceneid))
 	{
 		return -1;
 	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.sceneid);

	if (!GetSubNodeValue(dataElement, "time", m_other_cfg.time) || m_other_cfg.time <= 0)
	{
		return -2;
	}

	for (int i = 0; i < HchzOtherCfg::ENTER_POS_COUNT; ++i)
	{
		char pos_string[10] = { 0 };
		SNPRINTF(pos_string, sizeof(pos_string), "pos%d_x", i);

		if (!GetSubNodeValue(dataElement, pos_string, m_other_cfg.enter_pos_list[i].x) || m_other_cfg.enter_pos_list[i].x < 0)
		{
			return -100 - i;
		}

		SNPRINTF(pos_string, sizeof(pos_string), "pos%d_y", i);
		if (!GetSubNodeValue(dataElement, pos_string, m_other_cfg.enter_pos_list[i].y) || m_other_cfg.enter_pos_list[i].y < 0)
		{
			return -100 - i;
		}

		if (!GetSubNodeValue(dataElement, "leave_scene_id", m_other_cfg.leave_scene_id) || m_other_cfg.leave_scene_id < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "leave_pos_x", m_other_cfg.leave_pos.x) || m_other_cfg.leave_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "leave_pos_y", m_other_cfg.leave_pos.y) || m_other_cfg.leave_pos.y < 0)
		{
			return -5;
		}
	}

	return 0;
}

int HuangchenghuizhanConfig::InitRefreshCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while(dataElement)
	{
		HchzRefreshCfg item_cfg;

		if (!GetSubNodeValue(dataElement, "monsterid", item_cfg.monsterid) || !MONSTERPOOL->IsMonsterExist(item_cfg.monsterid))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "num", item_cfg.num) || item_cfg.num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "drop_equipment", item_cfg.drop_equipment) || (item_cfg.drop_equipment != 0 && item_cfg.drop_equipment != 1))
		{
			return -3;
		}
		
		m_refresh_vec.push_back(item_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int HuangchenghuizhanConfig::InitPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while(dataElement)
	{
		int monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monsterid", monster_id) || !MONSTERPOOL->IsMonsterExist(monster_id))
		{
			return -1;
		}

		HchzPosVec &m_pos_vec = m_pos_map[monster_id];
		Posi pos(0, 0);
		if (!GetSubNodeValue(dataElement, "posx", pos.x) ||  pos.x <= 0)
		{
			return -2;
		}
		if (!GetSubNodeValue(dataElement, "posy", pos.y) ||  pos.y <= 0)
		{
			return -3;
		}
		m_pos_vec.push_back(pos);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int HuangchenghuizhanConfig::InitExpCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (dataElement)
	{
		int monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || !MONSTERPOOL->IsMonsterExist(monster_id))
		{
			return -1;
		}

		long long exp = 0;
		if (!GetSubNodeValue(dataElement, "exp", exp) || exp <= 0)
		{
			return -2;
		}

		if (!m_monster_exp_map.insert(std::make_pair(monster_id, exp)).second)
		{
			return -3;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int HuangchenghuizhanConfig::InitLogItemCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -1000;
	}

	while (nullptr != dataElement)
	{
		ItemID item_id;
		if (!GetSubNodeValue(dataElement, "need_log_drop_item_id", item_id) || nullptr == ITEMPOOL->GetItem(item_id))
		{
			return -1;
		}

		if (!m_need_drop_item_id_set.insert(item_id).second)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

//void HuangchenghuizhanConfig::GetRandomRefresPos(Posi *posi)
//{
//	const int pos_size = static_cast<int>(m_pos_vec.size());
//	if (NULL == posi || pos_size <= 0)
//	{
//		return;
//	}
//
//	int rand_index = rand() % pos_size;
//	HchzPosVec::const_iterator iter = m_pos_vec.begin() + rand_index;
//	posi->x = iter->x;
//	posi->y = iter->y;
//}

bool HuangchenghuizhanConfig::IsHuangchenghuizhanMonsterId(int monsterid)
{
	for (HchzRefreshVec::const_iterator iter = m_refresh_vec.begin(); m_refresh_vec.end() != iter; ++ iter)
	{
		if (monsterid == iter->monsterid)
		{
			return true;
		}
	}

	return false;
}

long long HuangchenghuizhanConfig::GetMonsterExp(int monster_id)
{
	auto it = m_monster_exp_map.find(monster_id);
	if (it == m_monster_exp_map.end())
	{
		return 0;
	}

	return it->second;
}

int HuangchenghuizhanConfig::GetEnterInfo(Posi *posi)
{
	if (nullptr == posi)
	{
		return 0;
	}

	UNSTD_STATIC_CHECK(HchzOtherCfg::ENTER_POS_COUNT > 0);
	int rand_pos_index = rand() % HchzOtherCfg::ENTER_POS_COUNT;
	*posi = m_other_cfg.enter_pos_list[rand_pos_index];

	return m_other_cfg.sceneid;
}

bool HuangchenghuizhanConfig::NeedLogItem(ItemID item_id)
{
	return m_need_drop_item_id_set.find(item_id) != m_need_drop_item_id_set.end();
}

const HchzRefreshCfg * HuangchenghuizhanConfig::GetMonsterRefreshCfg(int monster_id)
{
	for (const auto &cfg : m_refresh_vec)
	{
		if (cfg.monsterid == monster_id)
		{
			return &cfg;
		}
	}

	return nullptr;
}

const std::vector<Posi> * HuangchenghuizhanConfig::GetPosCfg(int monster_id)
{
	if(m_pos_map.end() == m_pos_map.find(monster_id))
	{
		return nullptr;
	}
	
	auto iter = m_pos_map.find(monster_id);
	std::random_shuffle(iter->second.begin(), iter->second.end());
	return &iter->second;
}
