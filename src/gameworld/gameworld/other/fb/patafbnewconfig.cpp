#include "patafbnewconfig.hpp"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "item/itempool.h"

PataFbNewConfig::PataFbNewConfig()
{
}

PataFbNewConfig::~PataFbNewConfig()
{
}

bool PataFbNewConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load PataFbNewConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// ¹Ø¿¨ÅäÖÃ
		TiXmlElement *level_element = RootElement->FirstChildElement("levelcfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [levelcfg].";
			return false;
		}

		iRet = this->InitLevelCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// otherÅäÖÃ
		TiXmlElement *level_element = RootElement->FirstChildElement("other");
		if (NULL == level_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	LOAD_CONFIG("pata_shenqi", InitPataShenqiCfg)

	return true;
}

int PataFbNewConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	if (!GetSubNodeValue(data_element, "dec_hurt_buff_percent", m_other_cfg.dec_hurt_buff_percent) || m_other_cfg.dec_hurt_buff_percent < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "add_role_hurt_buff_percent", m_other_cfg.add_role_hurt_buff_percent) || m_other_cfg.add_role_hurt_buff_percent < 0)
	{
		return -1;
	}

	return 0;
}

int PataFbNewConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	int m_max_level = 0;
	m_level_cfg_map.clear();

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_boss_id = 0;
	while (NULL != dataElement)
	{
		int pass_level = 0;
		if (!GetSubNodeValue(dataElement, "level", pass_level) || pass_level != m_max_level + 1)
		{
			return -1;
		}
		m_max_level = pass_level;

		PataNewLevelConfig &cfg = m_level_cfg_map[pass_level];
		cfg.level = pass_level;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -2;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);


		if (!GetSubNodeValue(dataElement, "boss_id", cfg.boss_id) || cfg.boss_id <= 0 || !MONSTERPOOL->IsMonsterExist(cfg.boss_id) || last_boss_id == cfg.boss_id)
		{
			return -3;
		}
		last_boss_id = cfg.boss_id;

		if (!GetSubNodeValue(dataElement, "boss_x", cfg.boss_pos.x) || cfg.boss_pos.x <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "boss_y", cfg.boss_pos.y) || cfg.boss_pos.y <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", cfg.birth_pos.x) || cfg.birth_pos.x <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", cfg.birth_pos.y) || cfg.birth_pos.y <= 0)
		{
			return -8;
		}

		int is_broadcast = 0;
		if (!GetSubNodeValue(dataElement, "is_broadcast", is_broadcast) || is_broadcast < 0)
		{
			return -9;
		}
		cfg.is_broadcast = (0 != is_broadcast);

		{
			TiXmlElement *element = dataElement->FirstChildElement("first_reward_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("first_reward");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -101 - i;
				}

				if (!cfg.first_reward_list[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		if (!GetSubNodeValue(dataElement, "first_reward_exp", cfg.first_reward_exp) || cfg.first_reward_exp < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "reward_exp", cfg.reward_exp) || cfg.reward_exp < 0)
		{
			return -10;
		}

		{
			if (!GetSubNodeValue(dataElement, "has_normal_reward", cfg.has_normal_reward))
			{
				return -11;
			}

			if (cfg.has_normal_reward)
			{
				TiXmlElement *element = dataElement->FirstChildElement("normal_reward_list");
				if (NULL == element)
				{
					return -200;
				}

				int i = 0;
				TiXmlElement *item_element = element->FirstChildElement("normal_reward");
				while (NULL != item_element)
				{
					if (i >= MAX_ATTACHMENT_ITEM_NUM)
					{
						return -201 - i;
					}

					if (!cfg.normal_reward_list[i].ReadConfig(item_element))
					{
						return - 251 - i;
					}

					i++;
					item_element = item_element->NextSiblingElement();
				}
			}
		}

		if (!GetSubNodeValue(dataElement, "capability", cfg.capability) || cfg.capability <= 0)
		{
			return -12;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int PataFbNewConfig::InitPataShenqiCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_shenqi_level = -1;
	int last_need_pata_level = -1;
	while (NULL != dataElement)
	{
		int shenqi_level = 0;
		if (!GetSubNodeValue(dataElement, "shenqi_level", shenqi_level) || last_shenqi_level + 1 != shenqi_level)
		{
			return -1;
		}
		last_shenqi_level = shenqi_level;

		PataNewShenqiConfig &cfg = m_shenqi_cfg_map[shenqi_level];
		cfg.shenqi_level = shenqi_level;

		if (!GetSubNodeValue(dataElement, "need_pata_level", cfg.need_pata_level) || cfg.need_pata_level <= last_need_pata_level)
		{
			return -2;
		}
		last_need_pata_level = cfg.need_pata_level;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;
		
		if (!GetSubNodeValue(dataElement, "add_exp_per", cfg.add_exp_per) || cfg.add_exp_per < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "add_exp_per_min", cfg.add_exp_per_min) || cfg.add_exp_per_min <= 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "exp_max", cfg.exp_max) || cfg.exp_max <= 0)
		{
			return -14;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const PataNewLevelConfig * PataFbNewConfig::GetLevelCfgByMonsterID(UInt16 monster_id)
{
	std::map<int, PataNewLevelConfig>::const_iterator iter;
	for (iter = m_level_cfg_map.begin(); m_level_cfg_map.end() != iter; ++ iter)
	{
		if (monster_id == iter->second.boss_id)
		{
			return &iter->second;
		}
	}
	return NULL;
}

const PataNewLevelConfig * PataFbNewConfig::GetLevelCfgByLevel(int pass_level)
{
	std::map<int, PataNewLevelConfig>::const_iterator it = m_level_cfg_map.find(pass_level);
	if (it == m_level_cfg_map.end())
	{
		return NULL;
	}

	return &it->second;
}

const PataNewShenqiConfig * PataFbNewConfig::GetShenqiCfgByLevel(int shenqi_level)
{
	auto it = m_shenqi_cfg_map.find(shenqi_level);
	if (m_shenqi_cfg_map.end() != it)
	{
		return &(it->second);
	}

	return nullptr;
}

