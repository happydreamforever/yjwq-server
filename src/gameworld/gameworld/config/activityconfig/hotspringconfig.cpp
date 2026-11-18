#include "hotspringconfig.hpp"
#include "gamecommon.h"
#include "servercommon/configcommon.h"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include <algorithm>

HotspringConfig::HotspringConfig()
{

}

HotspringConfig::~HotspringConfig()
{

}

bool HotspringConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load HotspringConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 其他配置信息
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
		TiXmlElement *exp_element = RootElement->FirstChildElement("exp_reward_list");
		if (NULL == exp_element)
		{
			*err = configname + ": no [exp_reward_list].";
			return false;
		}

		iRet = this->InitExpCfg(exp_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitExpCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *present_element = RootElement->FirstChildElement("present_list");
		if (NULL == present_element)
		{
			*err = configname + ": no [present_list].";
			return false;
		}

		iRet = this->InitPresentCfg(present_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPresentCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *present_element = RootElement->FirstChildElement("skill_list");
		if (NULL == present_element)
		{
			*err = configname + ": no [skill_list].";
			return false;
		}

		iRet = this->InitSkillCfg(present_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSkillCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("gather_cfg");
		if (NULL == element)
		{
			*err = configname + ": no [gather_cfg].";
			return false;
		}

		iRet = this->InitGatherCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitGatherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("gather_pos");
		if (NULL == element)
		{
			*err = configname + ": no [gather_pos].";
			return false;
		}

		iRet = this->InitGatherPosCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitGatherPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int HotspringConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "open_level", m_other_cfg.open_level) || m_other_cfg.open_level < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "sceneid", m_other_cfg.sceneid) || m_other_cfg.sceneid <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "enter_pos_x", m_other_cfg.enter_pos.x) || m_other_cfg.enter_pos.x < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "enter_pos_y", m_other_cfg.enter_pos.y) || m_other_cfg.enter_pos.y < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "exp_interval_s", m_other_cfg.exp_interval_s) || m_other_cfg.exp_interval_s <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "popularity_rank_interval_s", m_other_cfg.popularity_rank_interval_s) || m_other_cfg.popularity_rank_interval_s <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "free_give_present_times", m_other_cfg.free_give_present_times) || m_other_cfg.free_give_present_times < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(data_element, "free_present_id", m_other_cfg.free_present_id) ||m_other_cfg.free_present_id <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "interaction_add", m_other_cfg.interaction_add) ||m_other_cfg.interaction_add <= 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(data_element, "reward_item_interval", m_other_cfg.reward_item_interval) ||m_other_cfg.reward_item_interval <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(data_element, "refresh_gather_interval", m_other_cfg.refresh_gather_interval) || m_other_cfg.refresh_gather_interval <= 0)
	{
		return -11;
	}

	int refresh_gather_start_time_min = 0;
	if (!GetSubNodeValue(data_element, "refresh_gather_start_time_min", refresh_gather_start_time_min) || refresh_gather_start_time_min <= 0)
	{
		return -12;
	}
	m_other_cfg.refresh_gather_start_time_s = refresh_gather_start_time_min * SECOND_PER_MIN;

	if (!GetSubNodeValue(data_element, "max_gather_times", m_other_cfg.max_gather_times) || m_other_cfg.max_gather_times <= 0)
	{
		return -13;
	}

	{
		TiXmlElement *element = data_element->FirstChildElement("interval_reward_item_list");
		if (NULL == element)
		{
			return -100;
		}

		int i = 0;
		TiXmlElement *item_element = element->FirstChildElement("interval_reward_item");
		while (NULL != item_element)
		{
			if (i >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -101 - i;
			}

			if (!m_other_cfg.interval_reward_item[i].ReadConfig(item_element))
			{
				if (m_other_cfg.interval_reward_item[i].item_id == 0) break;

				return - 151 - i;
			}

			m_other_cfg.item_count++;
			i++;
			item_element = item_element->NextSiblingElement();
		}
	}

	return 0;
}

int HotspringConfig::InitExpCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_min_level = 0;
	while(NULL != data_element)
	{
		int min_level = 0;
		if (!GetSubNodeValue(data_element, "min_limit_level",min_level) || min_level <= 0 || min_level <= last_min_level)
		{
			return -1;
		}
		
		HotspringExpRewardCfg &exp_cfg = m_exp_reward_cfg[min_level];
		exp_cfg.min_limit_level = min_level;
		last_min_level = min_level;
		
		if (!GetSubNodeValue(data_element, "max_limit_level",exp_cfg.max_limit_level) || exp_cfg.max_limit_level <= 0 || exp_cfg.min_limit_level > exp_cfg.max_limit_level)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "exp",exp_cfg.exp) || exp_cfg.exp < 0)
		{
			return -3;
		}
		
		data_element = data_element->NextSiblingElement();
	}
	return 0;
}

int HotspringConfig::InitPresentCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while(NULL != data_element)
	{
		int presen_id = 0;
		if (!GetSubNodeValue(data_element, "present_id",presen_id) || presen_id <= 0 || m_present_cfg.find(presen_id) != m_present_cfg.end())
		{
			return -1;
		}

		HotspringPresentCfg &present_cfg = m_present_cfg[presen_id];
		present_cfg.present_id = presen_id;

		if (!GetSubNodeValue(data_element, "present_price",present_cfg.present_price) || present_cfg.present_price <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_popularity",present_cfg.add_popularity) || present_cfg.add_popularity <= 0)
		{
			return -3;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int HotspringConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while(NULL != data_element)
	{
		int skill_type = 0;
		if (!GetSubNodeValue(data_element, "skill_type", skill_type) || skill_type <= HOTSPRING_SKILL_INVALID || skill_type >= HOTSPRING_SKILL_MAX)
		{
			return -1;
		}

		HotspringSkillCfg &skill_cfg = m_skill_cfg[skill_type];
		skill_cfg.skill_type = skill_type;

		if (!GetSubNodeValue(data_element, "cold_down_time", skill_cfg.cold_down_time) || skill_cfg.cold_down_time < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "buff_effect_time", skill_cfg.buff_effect_time) || skill_cfg.buff_effect_time < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "use_times_limit", skill_cfg.use_times_limit) || skill_cfg.use_times_limit < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "use_player_exp", skill_cfg.use_player_exp) || skill_cfg.use_player_exp < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "be_use_player_exp", skill_cfg.be_use_player_exp) || skill_cfg.be_use_player_exp < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "skill_distance", skill_cfg.skill_distance) || skill_cfg.skill_distance <= 0)
		{
			return -7;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int HotspringConfig::InitGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		int gather_id = 0;
		if (!GetSubNodeValue(data_element, "gather_id", gather_id) || gather_id <= 0)
		{
			return -1;
		}

		if (m_gather_cfg_map.find(gather_id) != m_gather_cfg_map.end())
		{
			return -2;
		}

		HotspringGahterCfg &gather_cfg = m_gather_cfg_map[gather_id];
		gather_cfg.gather_id = gather_id;

		if (!GetSubNodeValue(data_element, "gather_time_ms", gather_cfg.gather_time_ms) || gather_cfg.gather_time_ms <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gather_disappear_time", gather_cfg.gather_disappear_time) || gather_cfg.gather_disappear_time < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "gather_count", gather_cfg.gather_count) || gather_cfg.gather_count < 0)
		{
			return -5;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
		if (NULL == item_element)
		{
			return -6;
		}

		if (!gather_cfg.reward_item.ReadConfigNoCheck(item_element))
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "gather_exp", gather_cfg.gather_exp) || gather_cfg.gather_exp < 0)
		{
			return -8;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int HotspringConfig::InitGatherPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		Posi pos;
		if (!GetSubNodeValue(data_element, "gather_pos_x", pos.x) || pos.x <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "gather_pos_y", pos.y) || pos.y <= 0)
		{
			return -2;
		}

		m_gather_pos_vec.push_back(pos);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const HotspringExpRewardCfg * HotspringConfig::GetExpCfg(int level)
{
	std::map<int,HotspringExpRewardCfg>::iterator iter = m_exp_reward_cfg.begin();
	for (;iter != m_exp_reward_cfg.end();iter++)
	{
		if (iter->second.min_limit_level <= level && level <= iter->second.max_limit_level)
		{
			return &iter->second;
		}
	}

	return NULL;
}

const HotspringPresentCfg * HotspringConfig::GetPresentCfg(int index)
{
	if (index <= 0) return NULL;

	std::map<int,HotspringPresentCfg>::iterator iter = m_present_cfg.find(index);
	if (iter != m_present_cfg.end())
	{
		return &iter->second;
	}

	return	NULL;
}

const HotspringPresentCfg * HotspringConfig::GetFreePresentCfg()
{
	std::map<int,HotspringPresentCfg>::iterator iter = m_present_cfg.begin();
	if (iter != m_present_cfg.end())
	{
		return &iter->second;
	}

	return NULL;
}

const HotspringSkillCfg * HotspringConfig::GetSkillCfgBySkillType(int skill_type)
{
	if (skill_type <= HOTSPRING_SKILL_INVALID || skill_type >= HOTSPRING_SKILL_MAX)
	{
		return NULL;
	}

	std::map<int,HotspringSkillCfg>::iterator iter = m_skill_cfg.find(skill_type);
	if (iter != m_skill_cfg.end())
	{
		return &iter->second;
	}

	return NULL;
}

const HotspringGahterCfg * HotspringConfig::GetGatherRewardCfg(int gather_id)
{
	auto it = m_gather_cfg_map.find(gather_id);
	if (it != m_gather_cfg_map.end())
	{
		return &(it->second);
	}

	return nullptr;
}

const std::vector<Posi> & HotspringConfig::GetRandGatherPosVec()
{
	std::random_shuffle(m_gather_pos_vec.begin(), m_gather_pos_vec.end());
	return m_gather_pos_vec;
}

