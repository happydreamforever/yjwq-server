#include "touzijihuaconfig.hpp"
#include "servercommon/configcommon.h"

TouzijihuaConfig::TouzijihuaConfig() : m_new_plan_price(0)
{
	memset(m_plan_price, 0, sizeof(m_plan_price));
}

TouzijihuaConfig::~TouzijihuaConfig()
{

}

bool TouzijihuaConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load TouzijihuaConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// 投资计划配置
		TiXmlElement *root_element = RootElement->FirstChildElement("plan");
		if (NULL == root_element)
		{
			*err = path + " xml not plan node ";
			return false;
		}

		iRet = this->InitRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 其他配置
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
		// 新投资计划配置
		TiXmlElement *root_element = RootElement->FirstChildElement("new_plan");
		if (NULL == root_element)
		{
			*err = path + " xml not new_plan node ";
			return false;
		}

		iRet = this->InitNewRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitNewRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 成长基金配置
		TiXmlElement *root_element = RootElement->FirstChildElement("foundation");
		if (NULL == root_element)
		{
			*err = path + " xml not foundation node ";
			return false;
		}

		iRet = this->InitFoundationCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitFoundationCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}


	return true;
}

const TouzijihuaRewardConfig::ConfigItem * TouzijihuaConfig::GetRewardCfg(int type, int seq)
{
	if (type >= 0 && type < TOUZI_JIHUA_PLAN_MAX_TYPE)
	{
		if (seq >= 0 && seq < TouzijihuaRewardConfig::CONFIG_ITEM_MAX_COUNT && seq < m_reward_cfglist[type].cfg_count)
		{
			return &m_reward_cfglist[type].cfg_list[seq];
		}
	}

	return NULL;
}

int TouzijihuaConfig::GetPlanPrice(int plan_type)
{
	if (plan_type >= TOUZI_JIHUA_PLAN_TYPE_0 && plan_type < TOUZI_JIHUA_PLAN_MAX_TYPE)
	{
		return m_plan_price[plan_type];
	}

	return 0;
}

int TouzijihuaConfig::GetNewPlanPrice()
{
	return m_new_plan_price;
}

int TouzijihuaConfig::GetNewPlanFirstReward()
{
	return m_new_plan_first_reward;
}

const NewTouzijihuaRewardConfig * TouzijihuaConfig::GetNewRewardCfg(int day_index)
{
	if (day_index < 0 || day_index >= MAX_NEW_TOUZIJIHUA_DAY)
	{
		return NULL;
	}

	return &m_new_reward_cfg_list[day_index];
}

const FoundationConfig * TouzijihuaConfig::GetFoundationCfg(int chongzhi_num)
{
	for (const auto &cfg : m_foundation_cfg_vec)
	{
		if (cfg.chongzhi_gold == chongzhi_num)
		{
			return &cfg;
		}
	}

	return nullptr;
}

int TouzijihuaConfig::GetFoundationRewardGold(int reward_index, int reward_times, int role_level)
{
	if (reward_index < 0 || reward_index >= static_cast<int>(m_foundation_cfg_vec.size()))
	{
		return 0;
	}

	const FoundationConfig &cfg = m_foundation_cfg_vec[reward_index];

	if (reward_times < 0 || reward_times >= static_cast<int>(cfg.reward_cfg_vec.size()))
	{
		return 0;
	}

	if (role_level < cfg.reward_cfg_vec[reward_times].reward_level)
	{
		return 0;
	}

	return cfg.reward_cfg_vec[reward_times].reward_gold;
}

int TouzijihuaConfig::GetFoundationRewardLimitMaxLevel(int reward_index)
{
	if (reward_index < 0 || reward_index >= static_cast<int>(m_foundation_cfg_vec.size()))
	{
		return 0;
	}

	return m_foundation_cfg_vec[reward_index].active_level_max;
}

int TouzijihuaConfig::InitRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_level_list[TOUZI_JIHUA_PLAN_MAX_TYPE]; memset(last_level_list, 0, sizeof(last_level_list));

	while (NULL != dataElement)
	{
		int type = 0;
		if (!GetSubNodeValue(dataElement, "type", type) || type < 0 || type >= TOUZI_JIHUA_PLAN_MAX_TYPE)
		{
			return -1;
		}

		TouzijihuaRewardConfig &reward_cfg = m_reward_cfglist[type];
		
		int seq = 0;
		if (!GetSubNodeValue(dataElement, "seq", seq) || seq != reward_cfg.cfg_count || seq >= TouzijihuaRewardConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -2;
		}

		TouzijihuaRewardConfig::ConfigItem &cfg_item = reward_cfg.cfg_list[seq];
		cfg_item.plan_type = type;
		cfg_item.seq = seq;

		if (!GetSubNodeValue(dataElement, "need_level", cfg_item.need_level) || cfg_item.need_level <= last_level_list[type]) 
		{
			return -3;
		}
		last_level_list[type] = cfg_item.need_level;

		if (!GetSubNodeValue(dataElement, "reward_gold", cfg_item.reward_gold) || cfg_item.reward_gold < 0) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "reward_gold_bind", cfg_item.reward_gold_bind) || cfg_item.reward_gold_bind < 0) 
		{
			return -5;
		}

		if ((0 == cfg_item.reward_gold && 0 == cfg_item.reward_gold_bind) ||
			(0 != cfg_item.reward_gold && 0 != cfg_item.reward_gold_bind))
		{
			return -6;
		}

		++ reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TouzijihuaConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	if (!GetSubNodeValue(dataElement, "plan_0_price", m_plan_price[TOUZI_JIHUA_PLAN_TYPE_0]) || m_plan_price[TOUZI_JIHUA_PLAN_TYPE_0] <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "plan_1_price", m_plan_price[TOUZI_JIHUA_PLAN_TYPE_1]) || m_plan_price[TOUZI_JIHUA_PLAN_TYPE_1] <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "plan_2_price", m_plan_price[TOUZI_JIHUA_PLAN_TYPE_2]) || m_plan_price[TOUZI_JIHUA_PLAN_TYPE_2] <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "new_plan_price", m_new_plan_price) || m_new_plan_price <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "new_plan_reward", m_new_plan_first_reward) || m_new_plan_first_reward <= 0)
	{
		return -5;
	}

	return 0;
}

int TouzijihuaConfig::InitNewRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -100000;
	}

	for (int i = 0; i < MAX_NEW_TOUZIJIHUA_DAY; i++)
	{
		NewTouzijihuaRewardConfig &cfg = m_new_reward_cfg_list[i];
		if (!GetSubNodeValue(data_element, "day_index", cfg.day_index) || cfg.day_index != i)
		{
			return -1;
		}

		{
			TiXmlElement *item_list_element = data_element->FirstChildElement("reward_item_list");
			if (NULL == item_list_element)
			{
				return -1001;
			}

			TiXmlElement *item_element = item_list_element->FirstChildElement("reward_item");
			if (NULL == item_element)
			{
				return -1002;
			}

			cfg.reward_item_count = 0;
			while (NULL != item_element)
			{
				if (cfg.reward_item_count >= MAX_NEW_TOUZIJIHUA_REWARD_COUNT)
				{
					return -1003;
				}

				if (!cfg.reward_item_list[cfg.reward_item_count].ReadConfig(item_element))
				{
					return -1004;
				}

				cfg.reward_item_count++;
				item_element = item_element->NextSiblingElement();
			}
		}

		{
			TiXmlElement *item_list_element = data_element->FirstChildElement("vip_reward_item_list");
			if (NULL == item_list_element)
			{
				return -2001;
			}

			TiXmlElement *item_element = item_list_element->FirstChildElement("vip_reward_item");
			if (NULL == item_element)
			{
				return -2002;
			}

			cfg.vip_reward_item_count = 0;
			while (NULL != item_element)
			{
				if (cfg.vip_reward_item_count >= MAX_NEW_TOUZIJIHUA_REWARD_COUNT)
				{
					return -2003;
				}

				if (!cfg.vip_reward_item_list[cfg.vip_reward_item_count].ReadConfig(item_element))
				{
					return -2004;
				}

				cfg.vip_reward_item_count++;
				item_element = item_element->NextSiblingElement();
			}
		}

		if (!GetSubNodeValue(data_element, "reward_gold_bind", cfg.reward_gold_bind) || cfg.reward_gold_bind <= 0)
		{
			return -3;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int TouzijihuaConfig::InitFoundationCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -100000;
	}

	while (NULL != data_element)
	{
		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0)
		{
			return -1;
		}

		int chongzhi_gold = 0;
		if (!GetSubNodeValue(data_element, "gold", chongzhi_gold) || chongzhi_gold <= 0)
		{
			return -2;
		}

		int active_level_min = 0;
		if (!GetSubNodeValue(data_element, "active_level_min", active_level_min) || active_level_min <= 0)
		{
			return -3;
		}

		int active_level_max = 0;
		if (!GetSubNodeValue(data_element, "active_level_max", active_level_max) || active_level_max < active_level_min)
		{
			return -4;
		}

		FoundationConfig *cfg = nullptr;
		for (auto iter = m_foundation_cfg_vec.begin(); iter != m_foundation_cfg_vec.end(); ++iter)
		{
			if (iter->chongzhi_gold == chongzhi_gold)
			{
				cfg = &(*iter);
				break;
			}
		}

		if (nullptr == cfg)
		{
			FoundationConfig new_cfg;
			new_cfg.seq = seq;
			new_cfg.chongzhi_gold = chongzhi_gold;
			new_cfg.active_level_min = active_level_min;
			new_cfg.active_level_max = active_level_max;
			m_foundation_cfg_vec.push_back(new_cfg);
			if (static_cast<int>(m_foundation_cfg_vec.size()) > MAX_FOUNDATION_TYPE)
			{
				return -101;
			}

			cfg = &(*m_foundation_cfg_vec.rbegin());
		}

		if (nullptr == cfg)
		{
			return -100;
		}

		FoundationConfig::FoundationRewardCfg reward_cfg;
		if (!GetSubNodeValue(data_element, "reward_level", reward_cfg.reward_level) || reward_cfg.reward_level <= 0)
		{
			return -5;
		}

		//auto it = cfg->reward_cfg_vec.rbegin();
		//if (it != cfg->reward_cfg_vec.rend() && it->reward_level >= reward_cfg.reward_level)
		//{
		//	return -6;
		//}

		if (!GetSubNodeValue(data_element, "reward_gold", reward_cfg.reward_gold) || reward_cfg.reward_gold < 0)
		{
			return -7;
		}

		cfg->reward_cfg_vec.push_back(reward_cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}