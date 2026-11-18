#include "crossshuijingconfig.hpp"
#include "servercommon/configcommon.h"
#include "crossfishingconfig.hpp"
CrossShuiJingConfig::CrossShuiJingConfig() : m_activity_open_time_cfg_list_count(0), m_big_shuijing_id(0)
{
	
}

CrossShuiJingConfig::~CrossShuiJingConfig()
{

}

CrossShuiJingConfig & CrossShuiJingConfig::Instance()
{
	static CrossShuiJingConfig instance;
	return instance;
}

bool CrossShuiJingConfig::Init(const std::string &path, std::string *err)
{
	char err_info[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		sprintf(err_info,"Load CrossShuiJingConfig config [%s] Error.%s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(err_info,"Load CrossShuiJingConfig config [%s] Error.cannot find root node.", path.c_str());
		*err = err_info;
		return false;
	}
	
	int iRet = 0;

	{																					// ¶ÁÈ¡other
		TiXmlElement *otherElem = RootElement->FirstChildElement("other");
		if (NULL == otherElem)
		{
			sprintf(err_info,"%s:xml node error in node [config->other]", path.c_str());
			*err =  err_info;
			return false;
		}

		iRet = this->InitOther(otherElem);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOther fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		TiXmlElement *OpentimeListElem = RootElement->FirstChildElement("activity_open_time");
		if (NULL == OpentimeListElem)
		{
			sprintf(err_info,"%s:xml node error in node [config->activity_open_time]", path.c_str());
			*err =  err_info;
			return false;
		}

		iRet = this->InitActivityOpenTimeCfg(OpentimeListElem);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitActivityOpenTimeCfg fail %d ", path.c_str(), iRet);
			*err =  err_info;
			return false;
		}
	}

	{
		TiXmlElement *GatherListElem = RootElement->FirstChildElement("gather");
		if (NULL == GatherListElem)
		{
			sprintf(err_info,"%s:xml node error in node [config->gather]", path.c_str());
			*err =  err_info;
			return false;
		}

		iRet = this->InitGather(GatherListElem);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitGather fail %d ", path.c_str(), iRet);
			*err =  err_info;
			return false;
		}
	}

	{
		LOAD_CHILD_ELEMENT_CONFIG(RootElement, gather_drop, InitGatherReward);
	}
	
	return true;
}

CrossShuijingActivityOpenTimeInfo *CrossShuiJingConfig::GetActivityOpenTimeInfo(int index)
{
	if (index >= 0 && index < m_activity_open_time_cfg_list_count && index < CROSS_PASTURE_OPEN_TIME_MAX_COUNT)
	{
		return &m_activity_open_time_cfg_list[index];
	}

	return NULL;
}

int CrossShuiJingConfig::GetOpenActivityConfigList(CrossShuijingActivityOpenTimeInfo cfg_list[CROSS_PASTURE_OPEN_TIME_MAX_COUNT])
{
	memcpy(cfg_list, m_activity_open_time_cfg_list, sizeof(m_activity_open_time_cfg_list));
	return m_activity_open_time_cfg_list_count;
}

int CrossShuiJingConfig::InitOther(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	int is_open = 0;
	if (!GetSubNodeValue(dataElem, "is_open", is_open))
	{
		return -1;
	}
	m_other_cfg.is_open = (is_open != 0);

	if (!GetSubNodeValue(dataElem, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElem, "relive_time", m_other_cfg.relive_time) || m_other_cfg.relive_time <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElem, "gather_max_times", m_other_cfg.gather_max_times) || m_other_cfg.gather_max_times <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElem, "relive_pos_x", m_other_cfg.realive_pos.x) || m_other_cfg.realive_pos.x <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElem, "relive_pos_y", m_other_cfg.realive_pos.y) || m_other_cfg.realive_pos.y <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElem, "gather_buff_gold", m_other_cfg.gather_buff_gold) || m_other_cfg.gather_buff_gold <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElem, "gather_buff_time", m_other_cfg.gather_buff_time) || m_other_cfg.gather_buff_time <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElem, "remain_gather_times_max_count", m_other_cfg.remain_gather_times_count_max) || m_other_cfg.remain_gather_times_count_max <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElem, "lastday_gather_times_remain_per", m_other_cfg.lastday_gather_times_remain_per) || m_other_cfg.lastday_gather_times_remain_per < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElem, "before_refresh_notice_time", m_other_cfg.before_refresh_notice_time) || m_other_cfg.before_refresh_notice_time <= 0)
	{
		return -10;
	}

	return 0;
}

int CrossShuiJingConfig::InitActivityOpenTimeCfg(TiXmlElement *RootElement)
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
		if (m_activity_open_time_cfg_list_count >= CROSS_PASTURE_OPEN_TIME_MAX_COUNT)
		{
			return -1;
		}

		CrossShuijingActivityOpenTimeInfo &open_cfg = m_activity_open_time_cfg_list[m_activity_open_time_cfg_list_count];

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

int CrossShuiJingConfig::InitGather(TiXmlElement *RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	int max_gahter_type = -1;

	while (NULL != dataElem)
	{
		int gather_id = 0;
		if (!GetSubNodeValue(dataElem, "gather_id", gather_id) || gather_id <= 0)
		{
			return -1;
		}

		CrossShuiJingGatherCfg &cfg = m_gather_cfg_map[gather_id];
		if (0 != cfg.gather_id)
		{
			return -100;
		}

		cfg.gather_id = gather_id;

		if (!GetSubNodeValue(dataElem, "gather_type", cfg.gather_type))
		{
			return -2;
		}

		if (cfg.gather_type > max_gahter_type)
		{
			max_gahter_type = cfg.gather_type;
			m_big_shuijing_id = gather_id;
		}

		if (!GetSubNodeValue(dataElem, "bind_gold", cfg.bind_gold) || cfg.bind_gold < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElem, "mojing", cfg.mojing) || cfg.mojing < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElem, "cross_honor", cfg.cross_honor) || cfg.cross_honor < 0)
		{
			return -5;
		}

		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

int CrossShuiJingConfig::InitGatherReward(TiXmlElement* RootElement)
{
	TiXmlElement *dataElem = RootElement->FirstChildElement("data");
	if (NULL == dataElem)
	{
		return -10000;
	}

	int last_opengame_day = 0;
	int opengame_day = 0;
	int opengame_day_index = -1;

	while (NULL != dataElem)
	{
		if (!GetSubNodeValue(dataElem, "opengame_day", opengame_day) || opengame_day <= 0)
		{
			return -1;
		}

		if (opengame_day != last_opengame_day)
		{
			if (opengame_day <= last_opengame_day)
			{
				return -2;
			}
			else
			{
				last_opengame_day = opengame_day;
				++opengame_day_index;
			}
		}

		if (opengame_day_index < 0 || opengame_day_index >= CROSS_SHUIJING_OPENGAME_DAY_NUM)
		{
			return -100;
		}

		CrossShuijingGatherDropCfg &opengame_day_cfg = m_gather_drop_cfg_list[opengame_day_index];
		opengame_day_cfg.opengame_day = opengame_day;

		if (opengame_day_cfg.gather_count >= CROSS_SHUIJING_GATHER_COUNT_MAX)
		{
			return -200;
		}

		CrossShuijingGatherDropCfg::GatherCfg &gather_cfg = opengame_day_cfg.gather_cfg_list[opengame_day_cfg.gather_count];

		if (!GetSubNodeValue(dataElem, "gather_id", gather_cfg.gather_id))
		{
			return -3;
		}

		TiXmlElement *dropid_list_element = dataElem->FirstChildElement("dropid_list");
		if (nullptr == dropid_list_element)
		{
			return -4;
		}

		TiXmlElement *drop_id_element = dropid_list_element->FirstChildElement("dropid");
		if (nullptr == drop_id_element)
		{
			return -5;
		}

		while (nullptr != drop_id_element)
		{
			if (gather_cfg.drop_id_count >= CROSS_SHUIJING_GATHER_DROP_COUNT_MAX)
			{
				return -300;
			}

			if (!GetNodeValue(drop_id_element, gather_cfg.drop_id_list[gather_cfg.drop_id_count++]))
			{
				return -6;
			}

			drop_id_element = drop_id_element->NextSiblingElement();
		}

		if (!GetSubNodeValue(dataElem, "is_broadcast", gather_cfg.is_broadcast) || gather_cfg.is_broadcast < 0)
		{
			return -7;
		}


		++opengame_day_cfg.gather_count;
		dataElem = dataElem->NextSiblingElement();
	}

	return 0;
}

bool CrossShuiJingConfig::DayTimeFormatInvalid(int day_time)
{
	int hour = day_time / 100;
	int minute = day_time % 100;

	return (hour < 0 || hour >= 24 || minute < 0 || minute >= 60);
}

const CrossShuiJingGatherCfg *CrossShuiJingConfig::GetGatherCfgByGatherId(int gather_id)
{
	std::map<int, CrossShuiJingGatherCfg>::iterator it = m_gather_cfg_map.find(gather_id);
	if (it == m_gather_cfg_map.end())
	{
		return NULL;
	}

	return &(it->second);
}

const CrossShuijingGatherDropCfg::GatherCfg * CrossShuiJingConfig::GetGatherCfg(int opengame_day, int gather_id)
{
	int opengame_day_index = -1;
	for (int i = 0; i < CROSS_SHUIJING_OPENGAME_DAY_NUM; ++i)
	{
		if (opengame_day <= m_gather_drop_cfg_list[i].opengame_day)
		{
			opengame_day_index = i;
			break;
		}
	}

	if (opengame_day_index < 0 || opengame_day_index >= CROSS_SHUIJING_OPENGAME_DAY_NUM) return nullptr;

	for (int j = 0; j < m_gather_drop_cfg_list[opengame_day_index].gather_count && j < CROSS_SHUIJING_GATHER_COUNT_MAX; ++j)
	{
		if (m_gather_drop_cfg_list[opengame_day_index].gather_cfg_list[j].gather_id == gather_id)
		{
			return &m_gather_drop_cfg_list[opengame_day_index].gather_cfg_list[j];
		}
	}

	return nullptr;

}