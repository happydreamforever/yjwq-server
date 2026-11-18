#include "crosstuanzhanconfig.hpp"
#include "servercommon/configcommon.h"

CrossTuanzhanConfig::CrossTuanzhanConfig()
	: m_activity_open_time_cfg_list_count(0), m_player_relive_pos_list_count(0)
{

}

CrossTuanzhanConfig::~CrossTuanzhanConfig()
{

}

CrossTuanzhanConfig & CrossTuanzhanConfig::Instance()
{
	static CrossTuanzhanConfig _instance;
	return _instance;
}

bool CrossTuanzhanConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load CrossTuanzhanConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// 其他配置
		TiXmlElement *OtherElement = RootElement->FirstChildElement("other");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		iRet = this->InitOtherCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 活动开启时间配置
		TiXmlElement *OpenTimeElement = RootElement->FirstChildElement("activity_open_time");
		if (NULL == OpenTimeElement)
		{
			*err = path + ": xml node error in [config->activity_open_time]";
			return false;
		}

		iRet = this->InitActivityOpenTimeCfg(OpenTimeElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitActivityOpenTimeCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 柱子配置
		TiXmlElement *PillaElement = RootElement->FirstChildElement("pilla_info");
		if (NULL == PillaElement)
		{
			*err = path + ": xml node error in [config->pilla_info]";
			return false;
		}

		iRet = this->InitPillaCfg(PillaElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPillaCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 复活点配置
		TiXmlElement *ReliveElement = RootElement->FirstChildElement("create_pos");
		if (NULL == ReliveElement)
		{
			*err = path + ": xml node error in [config->create_pos]";
			return false;
		}

		iRet = this->InitReliveCfg(ReliveElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitReliveCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int CrossTuanzhanConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int is_open = 0;
	if (!GetSubNodeValue(dataElement, "is_open", is_open))
	{
		return -1;
	}
	m_other_cfg.is_open = (is_open != 0);
	
	if (!GetSubNodeValue(dataElement, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "scene_standby_dur_s", m_other_cfg.scene_standby_dur_s) || m_other_cfg.scene_standby_dur_s < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "kill_score", m_other_cfg.kill_score) || m_other_cfg.kill_score < 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "assist_score", m_other_cfg.assist_score) || m_other_cfg.assist_score < 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "scene_add_score_time", m_other_cfg.scene_add_score_time) || m_other_cfg.scene_add_score_time <= 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "static_score", m_other_cfg.static_score) || m_other_cfg.static_score < 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "pillar_time", m_other_cfg.pillar_time) || m_other_cfg.pillar_time <= 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "pillar_player_score", m_other_cfg.pillar_player_score) || m_other_cfg.pillar_player_score < 0)
	{
		return -25;
	}

	if (!GetSubNodeValue(dataElement, "pillar_teammate_score", m_other_cfg.pillar_teammate_score) || m_other_cfg.pillar_teammate_score < 0)
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "weak_buff_need_been_kill", m_other_cfg.weak_buff_need_been_kill) || m_other_cfg.weak_buff_need_been_kill < 0)
	{
		return -30;
	}

	if (!GetSubNodeValue(dataElement, "weak_buff_hp_percent", m_other_cfg.weak_buff_hp_percent) || m_other_cfg.weak_buff_hp_percent < 0)
	{
		return -31;
	}

	if (!GetSubNodeValue(dataElement, "winner_cross_honor", m_other_cfg.winner_cross_honor) || m_other_cfg.winner_cross_honor < 0)
	{
		return -40;
	}

	if (!GetSubNodeValue(dataElement, "winner_rank_num", m_other_cfg.winner_rank_num) || m_other_cfg.winner_rank_num < 0)
	{
		return -41;
	}


	TiXmlElement *reward_item_list_element = dataElement->FirstChildElement("reward_item_list");
	if (NULL == reward_item_list_element)
	{
		return -42;
	}

	TiXmlElement *reward_item_element = reward_item_list_element->FirstChildElement("reward_item");
	if (NULL == reward_item_element)
	{
		return -43;
	}

	m_other_cfg.winner_rank_reward_item_list_count = 0;
	while (NULL != reward_item_element)
	{
		if (m_other_cfg.winner_rank_reward_item_list_count >= CROSS_TUANZHAN_WINNER_REWARD_ITEM_MAX_COUNT)
		{
			return -44;
		}

		if (!m_other_cfg.winner_rank_reward_item_list[m_other_cfg.winner_rank_reward_item_list_count].ReadConfigNoCheck(reward_item_element))
		{
			return -45;
		}

		++ m_other_cfg.winner_rank_reward_item_list_count;
		reward_item_element = reward_item_element->NextSiblingElement();
	}

	if (!GetSubNodeValue(dataElement, "join_honor_factor_percent", m_other_cfg.join_honor_factor_percent) || m_other_cfg.join_honor_factor_percent < 0 || m_other_cfg.join_honor_factor_percent > 100)
	{
		return -46;
	}

	if (!GetSubNodeValue(dataElement, "join_honor_max", m_other_cfg.join_honor_max) || m_other_cfg.join_honor_max < 0)
	{
		return -47;
	}

	if (!GetSubNodeValue(dataElement, "join_honor_min", m_other_cfg.join_honor_min) || m_other_cfg.join_honor_min < 0 || m_other_cfg.join_honor_min > m_other_cfg.join_honor_max)
	{
		return -48;
	}

	return 0;
}

int CrossTuanzhanConfig::InitActivityOpenTimeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int pre_activity_week_day = 0;
	int pre_activity_end_time = 0;

	while (NULL != dataElement)
	{
		if (m_activity_open_time_cfg_list_count >= CROSS_TUANZHAN_OPEN_TIME_MAX_COUNT)
		{
			return -1;
		}

		ActivityOpenTimeInfo &open_cfg = m_activity_open_time_cfg_list[m_activity_open_time_cfg_list_count];

		if (!GetSubNodeValue(dataElement, "activity_week_day", open_cfg.activity_week_day) || open_cfg.activity_week_day < SUNDAY || open_cfg.activity_week_day > SATURDAY)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "activity_ready_time", open_cfg.activity_ready_time) || open_cfg.activity_ready_time < 0 || this->DayTimeFormatInvalid(open_cfg.activity_ready_time))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "activity_start_time", open_cfg.activity_start_time) || open_cfg.activity_start_time < 0 || this->DayTimeFormatInvalid(open_cfg.activity_start_time))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "activity_end_time", open_cfg.activity_end_time) || open_cfg.activity_end_time < 0 || this->DayTimeFormatInvalid(open_cfg.activity_end_time))
		{
			return -5;
		}

		if (open_cfg.activity_week_day < pre_activity_week_day)
		{
			return -6;
		}
		else if (open_cfg.activity_week_day == pre_activity_week_day)
		{
			if (open_cfg.activity_ready_time <= pre_activity_end_time)
			{
				return -7;
			}
		}

		pre_activity_end_time = open_cfg.activity_end_time;
		pre_activity_week_day = open_cfg.activity_week_day;

		int ready_time_sec = int(open_cfg.activity_ready_time / 100) * 3600 + (open_cfg.activity_ready_time % 100) * 60;
		int start_time_sec = int(open_cfg.activity_start_time / 100) * 3600 + (open_cfg.activity_start_time % 100) * 60;
		int end_time_sec = int(open_cfg.activity_end_time / 100) * 3600 + (open_cfg.activity_end_time % 100) * 60;

		open_cfg.ready_dur_s = start_time_sec - ready_time_sec;
		open_cfg.open_dur_s = end_time_sec - start_time_sec;

		if (open_cfg.ready_dur_s < 0 || open_cfg.open_dur_s <= 0)
		{
			return -9;
		}
		
		++ m_activity_open_time_cfg_list_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossTuanzhanConfig::InitPillaCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		if (m_pilla_cfg.pilla_count >= CROSS_TUANZHAN_PILLA_MAX_COUNT)
		{
			return -1;
		}

		CrossTuanzhanPillaCfg::CrossTuanzhanPillaConfigItem &pilla_cfg = m_pilla_cfg.pilla_list[m_pilla_cfg.pilla_count];
		if (!GetSubNodeValue(dataElement, "pilla_id", pilla_cfg.pilla_id) || pilla_cfg.pilla_id <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "x_pos", pilla_cfg.pilla_pos.x) || pilla_cfg.pilla_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "y_pos", pilla_cfg.pilla_pos.y) || pilla_cfg.pilla_pos.y <= 0)
		{
			return -4;
		}

		++ m_pilla_cfg.pilla_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossTuanzhanConfig::InitReliveCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		if (m_player_relive_pos_list_count >= CROSS_TUANZHAN_RELIVE_POS_MAX_COUNT)
		{
			return -1;
		}

		Posi &player_pos = m_player_relive_pos_list[m_player_relive_pos_list_count];

		if (!GetSubNodeValue(dataElement, "x_pos", player_pos.x) || player_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "y_pos", player_pos.y) || player_pos.y <= 0)
		{
			return -4;
		}

		++ m_player_relive_pos_list_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_player_relive_pos_list_count <= 0)
	{
		return -5;
	}

	return 0;
}

bool CrossTuanzhanConfig::DayTimeFormatInvalid(int day_time)
{
	int hour = day_time / 100;
	int minute = day_time % 100;

	return (hour < 0 || hour >= 24 || minute < 0 || minute >= 60);
}

ActivityOpenTimeInfo *CrossTuanzhanConfig::GetActivityOpenTimeInfo(int index)
{
	if (index >= 0 && index < m_activity_open_time_cfg_list_count && index < CROSS_TUANZHAN_OPEN_TIME_MAX_COUNT)
	{
		return &m_activity_open_time_cfg_list[index];
	}

	return NULL;
}

Posi CrossTuanzhanConfig::GetRandomRelivePos()
{
	if (m_player_relive_pos_list_count <= 0)
	{
		return Posi(0, 0);
	}

	int rand_index = rand() % m_player_relive_pos_list_count;
	return m_player_relive_pos_list[rand_index];
}

int CrossTuanzhanConfig::GetOpenActivityConfig(ActivityOpenTimeInfo cfg_list[CROSS_TUANZHAN_OPEN_TIME_MAX_COUNT])
{
	memcpy(cfg_list, m_activity_open_time_cfg_list, sizeof(m_activity_open_time_cfg_list));
	return m_activity_open_time_cfg_list_count;
}