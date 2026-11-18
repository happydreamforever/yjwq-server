#include "friendexpbottleconfig.hpp"
#include "servercommon/configcommon.h"

FriendExpBottleConfig::FriendExpBottleConfig()
{

}

FriendExpBottleConfig::~FriendExpBottleConfig()
{

}

bool FriendExpBottleConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"Load FriendExpBattleConfig config [%s] Error.%s", configname.c_str(),document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo,"Load FriendExpBattleConfig config [%s] Error.cannot find root node.", configname.c_str());
		*err = errinfo;
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		int ret = this->InitOtherConfig(root_element);
		if (ret)
		{
			sprintf(errinfo,"%s: InitOtherConfig failed %d", configname.c_str(), ret);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("exp_bottle_limit");
		if (NULL == root_element)
		{
			*err = configname + ": no [exp_bottle_limit].";
			return false;
		}

		int ret = this->InitExpBottleLimitConfig(root_element);
		if (ret)
		{
			sprintf(errinfo,"%s: InitExpBottleLimitConfig failed %d", configname.c_str(), ret);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int FriendExpBottleConfig::InitOtherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "active_level", m_other_cfg.active_level) || m_other_cfg.active_level <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "per_minute_exp", m_other_cfg.per_minute_exp) || m_other_cfg.per_minute_exp <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "friend_extra_add_exp", m_other_cfg.friend_extra_add_exp) || m_other_cfg.friend_extra_add_exp <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "broadcast_cd", m_other_cfg.broadcast_cd) || m_other_cfg.broadcast_cd <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "get_exp_interval", m_other_cfg.get_exp_interval) || m_other_cfg.get_exp_interval <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement, "auto_add_friend_num_time", m_other_cfg.auto_add_friend_num_time) || m_other_cfg.auto_add_friend_num_time <= 0)
	{
		return -7;
	}

	return 0;
}

int FriendExpBottleConfig::InitExpBottleLimitConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	while (NULL != dataElement)
	{
		ExpBottleLimitCfg exp_bottle_limit_cfg;

		if (!GetSubNodeValue(dataElement, "min_friend_max_count", exp_bottle_limit_cfg.min_friend_max_count) || exp_bottle_limit_cfg.min_friend_max_count < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "get_exp_times", exp_bottle_limit_cfg.get_exp_times) || exp_bottle_limit_cfg.get_exp_times < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "fetch_level_limit", exp_bottle_limit_cfg.fetch_level_limit) || exp_bottle_limit_cfg.fetch_level_limit < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "exp_limit", exp_bottle_limit_cfg.exp_limit) || exp_bottle_limit_cfg.exp_limit < 0)
		{
			return -5;
		}

		m_exp_bottle_limit_cfg_vec.push_back(exp_bottle_limit_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int FriendExpBottleConfig::GetExpBottleLimit(int friend_num)
{
	//for (std::vector<ExpBottleLimitCfg>::iterator iter = m_exp_bottle_limit_cfg_vec.begin();
	//	iter != m_exp_bottle_limit_cfg_vec.end(); iter++)
	//{
	//	if (friend_num >= iter->min_friend_max_count && friend_num <= iter->max_friend_max_count)
	//	{
	//		return iter->get_exp_times;
	//	}
	//}

	return 0;
}

ExpBottleLimitCfg * FriendExpBottleConfig::GetExpBottleLimitCfg(int get_exp_count)
{
	int size = static_cast<int>(m_exp_bottle_limit_cfg_vec.size());
	if (get_exp_count >= 0 && get_exp_count < size)
	{
		return &m_exp_bottle_limit_cfg_vec[get_exp_count];
	}

	return NULL;
}