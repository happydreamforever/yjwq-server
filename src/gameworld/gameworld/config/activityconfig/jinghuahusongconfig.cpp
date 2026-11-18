#include "jinghuahusongconfig.hpp"
#include "gamecommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "world.h"
#include <string>

JingHuaHusongConfig::JingHuaHusongConfig()
{
}

JingHuaHusongConfig::~JingHuaHusongConfig()
{

}

bool JingHuaHusongConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load JingHuaHusongConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *other_element = RootElement->FirstChildElement("reward");
		if (NULL == other_element)
		{
			*err = configname + ": no [reward].";
			return false;
		}

		iRet = this->InitRewardCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int JingHuaHusongConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	std::set<int> gather_id_set;
	while (nullptr != dataElement)
	{
		JHHusongOtherCfg other_cfg;
		if (!GetSubNodeValue(dataElement, "open_time_s", other_cfg.open_time_s) || other_cfg.open_time_s < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "end_time_s", other_cfg.end_time_s) || other_cfg.end_time_s < 0 || other_cfg.end_time_s <= other_cfg.open_time_s)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "gather_id", other_cfg.gather_id) || other_cfg.gather_id <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gather_scene_id", other_cfg.gather_scene_id) || other_cfg.gather_scene_id <= 0)
		{
			return -4;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(other_cfg.gather_scene_id);

		if (!GetSubNodeValue(dataElement, "gather_pos_x", other_cfg.gather_pos.x) || other_cfg.gather_pos.x <= 0)
		{
			return -40;
		}

		if (!GetSubNodeValue(dataElement, "gather_pos_y", other_cfg.gather_pos.y) || other_cfg.gather_pos.y <= 0)
		{
			return -41;
		}

		if (!GetSubNodeValue(dataElement, "gather_time", other_cfg.gather_time) || other_cfg.gather_time <= 0)
		{
			return -42;
		}

		if (!GetSubNodeValue(dataElement, "gather_change_times", other_cfg.gather_change_times) || other_cfg.gather_change_times < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "gather_min_times", other_cfg.gather_min_times) || other_cfg.gather_min_times <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "gather_max_times", other_cfg.gather_max_times) || other_cfg.gather_max_times < other_cfg.gather_min_times)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "commit_npcid", other_cfg.commit_npcid) || other_cfg.commit_npcid <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "gather_day_count", other_cfg.gather_day_count) || other_cfg.gather_day_count <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "gather_get_jinghua", other_cfg.gather_get_jinghua) || other_cfg.gather_get_jinghua <= 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "lost_jinghua_per", other_cfg.lost_jinghua_per) || other_cfg.lost_jinghua_per <= 0 || other_cfg.lost_jinghua_per >= 100)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "husong_timeout", other_cfg.husong_timeout) || other_cfg.husong_timeout <= 0 || other_cfg.husong_timeout > 3600)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "buy_cost", other_cfg.buy_cost) || other_cfg.buy_cost <= 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval_s", other_cfg.refresh_interval_s) || other_cfg.refresh_interval_s <= 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "type", other_cfg.gather_type) || other_cfg.gather_type != static_cast<int>(m_other_cfg_vec.size()))
		{
			return -15;
		}

		m_other_cfg_vec.push_back(other_cfg);

		if (!gather_id_set.insert(other_cfg.gather_id).second)
		{
			return -16;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	if (static_cast<int>(m_other_cfg_vec.size()) != JINGHUA_HUSONG_TYPE_MAX)
	{
		return -17;
	}
	
	return 0;
}

int JingHuaHusongConfig::InitRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	m_reward_vec.resize(m_other_cfg_vec.size());

	int last_commit_times = 0;
	int last_gather_type = -1;
	while(NULL != dataElement)
	{
		int gather_type = -1;
		if (!GetSubNodeValue(dataElement, "type", gather_type) || gather_type < 0 || gather_type >= static_cast<int>(m_other_cfg_vec.size()))
		{
			return -1000;
		}

		JhhusongRewardVec &reward_vec = m_reward_vec[gather_type];
		if (last_gather_type != gather_type)
		{
			last_gather_type = gather_type;
			last_commit_times = 0;
		}

		JHHusongRewardCfg item_cfg;
		item_cfg.gather_type = gather_type;

		if (!GetSubNodeValue(dataElement, "commit_times", item_cfg.commit_times) || item_cfg.commit_times < last_commit_times)
		{
			return -1;
		}
		last_commit_times = item_cfg.commit_times;

		if (!GetSubNodeValue(dataElement, "reward_per", item_cfg.reward_per) || item_cfg.reward_per > 100 || item_cfg.reward_per <= 0)
		{
			return -2;
		}

		int item_count = ItemConfigData::ReadConfigList(dataElement, "total_reward_item", item_cfg.total_reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}
		item_cfg.total_reward_item_count = item_count;

		item_count = ItemConfigData::ReadConfigList(dataElement, "be_robbed_reward_item", item_cfg.be_robbed_reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -200 + item_count;
		}
		item_cfg.be_robbed_reward_item_count = item_count;

		reward_vec.push_back(item_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return  0;
}

const JHHusongOtherCfg * JingHuaHusongConfig::GetOtherCfg(int gather_type)
{
	if (gather_type < 0 || gather_type >= static_cast<int>(m_other_cfg_vec.size()))
	{
		return nullptr;
	}

	return &m_other_cfg_vec[gather_type];
}

const JHHusongOtherCfg * JingHuaHusongConfig::GetOtherCfgByGatherID(int gather_id)
{
	for (const auto &cfg : m_other_cfg_vec)
	{
		if (cfg.gather_id == gather_id)
		{
			return &cfg;
		}
	}

	return nullptr;
}

const JHHusongRewardCfg * JingHuaHusongConfig::GetJingHuaRewardCfg(int gather_type, int commit_times)
{
	if (gather_type < 0 || gather_type >= static_cast<int>(m_reward_vec.size()))
	{
		return nullptr;
	}

	if (commit_times < 0) return nullptr;

	JhhusongRewardVec &reward_vec = m_reward_vec[gather_type];

	for (JhhusongRewardVec::const_iterator iter = reward_vec.cbegin(); reward_vec.cend() != iter; ++ iter)
	{
		if (commit_times <= iter->commit_times)
		{
			return &(*iter);
		}
	}

	return nullptr;
}