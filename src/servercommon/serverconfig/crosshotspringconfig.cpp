#include "crosshotspringconfig.hpp"
#include <servercommon/configcommon.h>

CrossHotSpringConfig::CrossHotSpringConfig(): m_enter_pos(0, 0),m_scene_id(0),m_refresh_rank_interval_s(0),m_cross_info_clear_time(0)
{

}

CrossHotSpringConfig::~CrossHotSpringConfig()
{

}

CrossHotSpringConfig & CrossHotSpringConfig::Instance()
{
	static CrossHotSpringConfig cvcc;
	return cvcc;
}

bool CrossHotSpringConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad CrossHotSpringConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *ActivityTimeCfgElement = RootElement->FirstChildElement("activity_time_cfg");
		if (NULL == ActivityTimeCfgElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg]";
			return false;
		}

		if (!GetSubNodeValue(ActivityTimeCfgElement, "is_open", m_activity_time_cfg.is_open))
		{
			*err = path + ": xml node error in [config->activity_time_cfg->is_open]";
			return false;
		}

		TiXmlElement *OpenDayListElement = ActivityTimeCfgElement->FirstChildElement("open_day_list");
		if (NULL == OpenDayListElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->open_day_list]";
			return false;
		}

		TiXmlElement *OpenDayElement = OpenDayListElement->FirstChildElement("open_day");
		if (NULL == OpenDayElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
			return false;
		}

		while (NULL != OpenDayElement)
		{
			int open_day = 0;
			if (!GetNodeValue(OpenDayElement, open_day) || open_day <= 0 || open_day > CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
				return false;
			}

			open_day = open_day % CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS;
			if (open_day < 0 || open_day >= CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
				return false;
			}

			m_activity_time_cfg.open_day_list[open_day] = true;

			OpenDayElement = OpenDayElement->NextSiblingElement();
		}

		TiXmlElement *OpenTimeListElement = ActivityTimeCfgElement->FirstChildElement("day_open_time_list");
		if (NULL == OpenTimeListElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->day_open_time_list]";
			return false;
		}

		TiXmlElement *OpenTimestampElement = OpenTimeListElement->FirstChildElement("open_timestamp");
		if (NULL == OpenTimestampElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_timestamp]";
			return false;
		}

		m_activity_time_cfg.open_day_secon_count = 0;

		while (NULL != OpenTimestampElement)
		{
			if (m_activity_time_cfg.open_day_secon_count < 0 || m_activity_time_cfg.open_day_secon_count >= MAX_ACTIVIYT_TIME_CFG_NUM)
			{
				*err = path + ": m_activity_time_cfg.open_day_secon_count more than MAX_ACTIVIYT_TIME_CFG_NUM";
				return false;
			}

			int hour = 0, minute = 0, second = 0;
			if (!GetSubNodeValue(OpenTimestampElement, "hour", hour) || hour < 0 || hour >= 24)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->time_interval->hour]";
				return false;
			}
			if (!GetSubNodeValue(OpenTimestampElement, "minute", minute) || minute < 0 || minute >= 60)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->time_interval->minute]";
				return false;
			}
			if (!GetSubNodeValue(OpenTimestampElement, "second", second) || second < 0 || second >= 60)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->time_interval->second]";
				return false;
			}

			m_activity_time_cfg.open_day_second[m_activity_time_cfg.open_day_secon_count] = hour * 3600 + minute * 60 + second;
			m_activity_time_cfg.open_day_secon_count++;

			OpenTimestampElement = OpenTimestampElement->NextSiblingElement();
		}

		if (m_activity_time_cfg.open_day_secon_count <= 0)
		{
			*err = path + ": m_activity_time_cfg.open_day_secon_count less than 1";
			return false;
		}

		TiXmlElement *IntervalElement = ActivityTimeCfgElement->FirstChildElement("time_interval");
		if (NULL == IntervalElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval]";
			return false;
		}
		
		int standby_dur_s = 0, open_dur_s = 0;
		if (!GetSubNodeValue(IntervalElement, "standby_dur_s", standby_dur_s) || standby_dur_s <= 0)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->standby_dur_s]";
			return false;
		}
		if (!GetSubNodeValue(IntervalElement, "open_dur_s", open_dur_s) || open_dur_s <= 0)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->open_dur_s]";
			return false;
		}

		m_activity_time_cfg.standby_dur_s = standby_dur_s;
		m_activity_time_cfg.open_dur_s = open_dur_s;
	}
	{
		TiXmlElement *OtherElement = RootElement->FirstChildElement("other");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "enter_pos_x", m_enter_pos.x) || m_enter_pos.x <= 0)
		{
			*err = path + ": xml node error in [config->other->pos_1_x]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "enter_pos_y", m_enter_pos.y) || m_enter_pos.y <= 0)
		{
			*err = path + ": xml node error in [config->other->pos_1_x]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "scene_id", m_scene_id) || m_scene_id <= 0)
		{
			*err = path + ": xml node error in [config->other->scene_id]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "refresh_rank_interval_s", m_refresh_rank_interval_s) || m_refresh_rank_interval_s <= 0)
		{
			*err = path + ": xml node error in [config->other->refresh_rank_interval_s]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "cross_info_clear_time", m_cross_info_clear_time) || m_cross_info_clear_time <= 0)
		{
			*err = path + ": xml node error in [config->other->cross_info_clear_time]";
			return false;
		}
	}

	return true;
}


