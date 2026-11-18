#include "closedbetaconfig.hpp"
#include "servercommon/configcommon.h"
#include <set>
#include "servercommon/vipdef.hpp"

ClosedBetaConfig::ClosedBetaConfig() 
{

}

ClosedBetaConfig::~ClosedBetaConfig()
{

}

bool ClosedBetaConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad ClosedBetaConfig Error, " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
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
		// µÇÂ¼½±ÀøÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("login_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not login_reward node ";
			return false;
		}

		iRet = this->InitLoginRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitLoginRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// Éý¼¶½±ÀøÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("uplevel_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not uplevel_reward node ";
			return false;
		}

		iRet = this->InitUplevelRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitUplevelRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// VIPÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("vip_level_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not vip_level_cfg node ";
			return false;
		}

		iRet = this->InitViplevelCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitViplevelCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// ²ÎÓë»î¶¯½±ÀøÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("join_activity_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not join_activity_reward node ";
			return false;
		}

		iRet = this->InitJoinActivityRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitJoinActivityRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// ÔÚÏßÊ±³¤½±Àø
		TiXmlElement *root_element = RootElement->FirstChildElement("online_time_s_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not online_time_s_reward node ";
			return false;
		}

		iRet = this->InitOnlineTimeRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOnLineTimeRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

const CloseBetaLoginRewardCfg::ConfigItem * ClosedBetaConfig::GetLoginRewardCfg(int login_day)
{
	if (login_day <= 0)
	{
		return NULL;
	}

	if (login_day >= m_login_reward_cfg.max_login_day)
	{
		return &m_login_reward_cfg.cfg_list[m_login_reward_cfg.max_login_day];
	}
	else
	{
		return &m_login_reward_cfg.cfg_list[login_day];
	}
}

const CloseBetaUplevelRewardCfg::ConfigItem * ClosedBetaConfig::GetUplevelRewardCfg(int seq)
{
	if (seq < 0 || seq >= m_uplevel_reward_cfg.cfg_count)
	{
		return NULL;
	}

	return &m_uplevel_reward_cfg.cfg_list[seq];
}

const CloseBetaVipLevelCfg::ConfigItem * ClosedBetaConfig::GetVipLevelCfg(int role_level)
{
	for (int i = m_vip_level_cfg.cfg_count - 1; i >= 0; -- i)
	{
		if (role_level >= m_vip_level_cfg.cfg_list[i].role_level)
		{
			return &m_vip_level_cfg.cfg_list[i];
		}
	}

	return NULL;
}

const CloseBetaJoinActivityRewardCfg::ConfigItem * ClosedBetaConfig::GetJoinActivityCfgBySeq(int seq)
{
	if (seq < 0 || seq >= m_join_activity_reward_cfg.cfg_count)
	{
		return NULL;
	}

	return &m_join_activity_reward_cfg.cfg_list[seq];
}

const CloseBetaJoinActivityRewardCfg::ConfigItem * ClosedBetaConfig::GetJoinActivityCfgByType(int activity_type)
{
	for (int i = 0; i < m_join_activity_reward_cfg.cfg_count; ++ i)
	{
		if (activity_type == m_join_activity_reward_cfg.cfg_list[i].activity_type)
		{
			return &m_join_activity_reward_cfg.cfg_list[i];
		}
	}

	return NULL;
}

const CloseBetaOnlineTimeRewardCfg::ConfigItem * ClosedBetaConfig::GetOnlineTimeCfgBySeq(int seq)
{
	if (seq >= 0 && seq < m_online_time_reward_cfg.cfg_count && seq < CloseBetaOnlineTimeRewardCfg::ONLINE_REWARD_MAX_COUNT)
	{
		return &m_online_time_reward_cfg.cfg_list[seq];
	}

	return NULL;
}

int ClosedBetaConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	TiXmlElement *guildItemElement = dataElement->FirstChildElement("guild_item");
	if (NULL == guildItemElement)
	{
		return -1;
	}

	if (!m_other_cfg.guild_reward_item.ReadConfig(guildItemElement))
	{
		return -2;
	}

	TiXmlElement *marryItemElement = dataElement->FirstChildElement("marry_item");
	if (NULL == marryItemElement)
	{
		return -3;
	}

	if (!m_other_cfg.marry_reward_item.ReadConfig(marryItemElement))
	{
		return -4;
	}

	return 0;
}

int ClosedBetaConfig::InitLoginRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	m_login_reward_cfg.max_login_day = 0;

	while (NULL != dataElement)
	{
		int login_day = 0;
		if (!GetSubNodeValue(dataElement, "logn_day", login_day) || login_day >= CloseBetaLoginRewardCfg::CONFIG_ITEM_MAX_COUNT || 
			login_day != m_login_reward_cfg.max_login_day + 1)
		{
			return -1;
		}
		m_login_reward_cfg.max_login_day = login_day;

		CloseBetaLoginRewardCfg::ConfigItem &cfg_item = m_login_reward_cfg.cfg_list[login_day];
		cfg_item.login_day = login_day;

		if (!GetSubNodeValue(dataElement, "reward_gold", cfg_item.reward_gold) || cfg_item.reward_gold <= 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ClosedBetaConfig::InitUplevelRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_level = 0;

	while (NULL != dataElement)
	{
		if (m_uplevel_reward_cfg.cfg_count >= CloseBetaUplevelRewardCfg::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		CloseBetaUplevelRewardCfg::ConfigItem &cfg_item = m_uplevel_reward_cfg.cfg_list[m_uplevel_reward_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "need_level", cfg_item.need_level) || cfg_item.need_level <= last_level)
		{
			return -2;
		}
		last_level = cfg_item.need_level;

		if (!GetSubNodeValue(dataElement, "reward_gold", cfg_item.reward_gold) || cfg_item.reward_gold <= 0)
		{
			return -3;
		}

		++ m_uplevel_reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ClosedBetaConfig::InitViplevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_role_level = 0;
	int last_vip_level = 0;

	while (NULL != dataElement)
	{
		if (m_vip_level_cfg.cfg_count >= CloseBetaVipLevelCfg::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		CloseBetaVipLevelCfg::ConfigItem &cfg_item = m_vip_level_cfg.cfg_list[m_vip_level_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "role_level", cfg_item.role_level) || cfg_item.role_level <= last_role_level)
		{
			return -2;
		}
		last_role_level = cfg_item.role_level;

		if (!GetSubNodeValue(dataElement, "vip_level", cfg_item.vip_level) || cfg_item.vip_level > MAX_VIP_LEVEL || cfg_item.vip_level != last_vip_level + 1)
		{
			return -3;
		}
		last_vip_level = cfg_item.vip_level;

		++ m_vip_level_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ClosedBetaConfig::InitJoinActivityRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	std::set<int> repeat_checker;

	while (NULL != dataElement)
	{
		if (m_join_activity_reward_cfg.cfg_count >= CloseBetaJoinActivityRewardCfg::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		CloseBetaJoinActivityRewardCfg::ConfigItem &cfg_item = m_join_activity_reward_cfg.cfg_list[m_join_activity_reward_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "seq", cfg_item.seq) || cfg_item.seq != m_join_activity_reward_cfg.cfg_count)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "activity_type", cfg_item.activity_type) || cfg_item.activity_type <= ACTIVITY_TYPE_INVALID || cfg_item.activity_type >= ACTIVITY_TYPE_MAX)
		{
			return -3;
		}

		if (repeat_checker.end() != repeat_checker.find(cfg_item.activity_type))
		{
			return -4;
		}
		repeat_checker.insert(cfg_item.activity_type);

		if (!GetSubNodeValue(dataElement, "reward_gold", cfg_item.reward_gold) || cfg_item.reward_gold <= 0)
		{
			return -5;
		}

		++ m_join_activity_reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ClosedBetaConfig::InitOnlineTimeRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	m_online_time_reward_cfg.cfg_count = 0;

	int last_reward_online_time_s = 0;

	while (NULL != dataElement)
	{
		if (m_online_time_reward_cfg.cfg_count >= CloseBetaOnlineTimeRewardCfg::ONLINE_REWARD_MAX_COUNT)
		{
			return -1;
		}

		CloseBetaOnlineTimeRewardCfg::ConfigItem &cfg_item = m_online_time_reward_cfg.cfg_list[m_online_time_reward_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "seq", cfg_item.seq) || cfg_item.seq != m_online_time_reward_cfg.cfg_count)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "need_online_time_s", cfg_item.need_online_time_s) || cfg_item.need_online_time_s <= 0)
		{
			return -3;
		}
		
		if (cfg_item.need_online_time_s <= last_reward_online_time_s)
		{
			return -4;
		}
		last_reward_online_time_s = cfg_item.need_online_time_s;

		if (!GetSubNodeValue(dataElement, "reward_gold", cfg_item.reward_gold) || cfg_item.reward_gold <= 0)
		{
			return -5;
		}

		++ m_online_time_reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

