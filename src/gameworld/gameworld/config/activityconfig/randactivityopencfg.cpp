#include "randactivityopencfg.hpp"
#include "config/sharedconfig/sharedconfig.h"

RandActivityOpenCfg::RandActivityOpenCfg() : m_begin_day_idx(0), m_end_day_idx(0), m_rand_activity_cfg_switch_timestamp(0), m_allow_set_time_dayidx(0)
{

}

RandActivityOpenCfg::~RandActivityOpenCfg()
{

}

bool RandActivityOpenCfg::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load RandActivityOpenCfg fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// 杂项配置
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
		// 开启配置
		TiXmlElement *root_element = RootElement->FirstChildElement("open_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not open_cfg node ";
			return false;
		}

		iRet = this->InitOpenCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOpenCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 活动版本开启配置 -- 优先级高于基于开服天数开启
		TiXmlElement *root_element = RootElement->FirstChildElement("version_open_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not version_open_cfg node ";
			return false;
		}

		iRet = this->InitVersionOpenCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitVersionOpenCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int RandActivityOpenCfg::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
// 		if (!GetSubNodeValue(dataElement, "begin_day_idx", m_begin_day_idx) ||m_begin_day_idx < 0)
// 		{
// 			return -1;
// 		}
// 
// 		if (!GetSubNodeValue(dataElement, "end_day_idx", m_end_day_idx) || m_end_day_idx <= m_begin_day_idx)
// 		{
// 			return -2;
// 		}
// 
 		if (!GetSubNodeValue(dataElement, "allow_set_time_dayidx", m_allow_set_time_dayidx) || m_allow_set_time_dayidx < 0)
 		{
 			return -3;
 		}
// 
// 		time_t zero_timestamp = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime();
// 
// 		m_rand_activity_cfg_switch_timestamp = zero_timestamp + SECOND_PER_DAY * m_end_day_idx;
	}

	return 0;
}

int RandActivityOpenCfg::InitOpenCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int activity_type = 0;
		if (!GetSubNodeValue(dataElement, "activity_type", activity_type) || activity_type < RAND_ACTIVITY_TYPE_BEGIN || activity_type >= RAND_ACTIVITY_TYPE_END)
		{
			return -1;
		}

		RandActivityOpenDetail &cfg_item = m_open_detail_list[activity_type - RAND_ACTIVITY_TYPE_BEGIN];
		
		if (cfg_item.IsValid())
		{
			return -2;
		}

		cfg_item.activity_type = activity_type;

		if (!GetSubNodeValue(dataElement, "begin_day_idx", cfg_item.begin_day_idx))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "end_day_idx", cfg_item.end_day_idx))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "open_type", cfg_item.open_type) || cfg_item.open_type != RAND_ACTIVITY_OPEN_TYPE_NORMAL)
		{
			return -5;
		}

		//特殊处理，开服投资活动一直持续，但客户端需求在表上填0~7
		if (RAND_ACTIVITY_TYPE_OPEN_SERVER_INVEST == activity_type)
		{
			cfg_item.end_day_idx += 9990;
		}

		time_t zero_timestamp = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime();

		cfg_item.begin_timestamp = static_cast<unsigned int>(zero_timestamp + SECOND_PER_DAY * cfg_item.begin_day_idx);
		cfg_item.end_timestamp = static_cast<unsigned int>(zero_timestamp + SECOND_PER_DAY * cfg_item.end_day_idx);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int RandActivityOpenCfg::InitVersionOpenCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return 0; //允许空配置
	}

	while (NULL != dataElement)
	{
		int activity_type = 0;

		if (!GetSubNodeValue(dataElement, "activity_type", activity_type) || activity_type < RAND_ACTIVITY_TYPE_BEGIN || activity_type >= RAND_ACTIVITY_TYPE_END)
		{
			return -1;
		}

		RandActivityOpenDetail &cfg_item = m_open_detail_list[activity_type - RAND_ACTIVITY_TYPE_BEGIN];

		//版本活动中不能有开服活动
		if (cfg_item.IsValid())
		{
			return -2;
		}

		cfg_item.activity_type = activity_type;

		if (!GetSubNodeValue(dataElement, "open_type", cfg_item.open_type) || cfg_item.open_type != RAND_ACTIVITY_OPEN_TYPE_VERSION)
		{
			return -3;
		}

		{		
			TiXmlElement *BeginTimeElement = dataElement->FirstChildElement("begin_date");
			if (!BeginTimeElement)
			{
				return -4;
			}

			time_t begin_time = 0;
			if (!ConvertTimeStringToUnixTime(BeginTimeElement->FirstChild()->ValueStr().c_str(), &begin_time))
			{
				return -5;
			}
			cfg_item.begin_timestamp = static_cast<unsigned int>(begin_time);

			TiXmlElement *EndTimeElement = dataElement->FirstChildElement("end_date");
			if (!EndTimeElement)
			{
				return -6;
			}

			time_t end_time = 0;
			if (!ConvertTimeStringToUnixTime(EndTimeElement->FirstChild()->ValueStr().c_str(), &end_time))
			{
				return -7;
			}
			cfg_item.end_timestamp = static_cast<unsigned int>(end_time);

		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

time_t RandActivityOpenCfg::GetRandActivitySwitchTimeStamp()
{
	return m_rand_activity_cfg_switch_timestamp;
}

const RandActivityOpenDetail * RandActivityOpenCfg::GetOpenCfg(int activity_type)
{
	if (activity_type >= RAND_ACTIVITY_TYPE_BEGIN && activity_type < RAND_ACTIVITY_TYPE_END)
	{
		int index = activity_type - RAND_ACTIVITY_TYPE_BEGIN;
		if (m_open_detail_list[index].IsValid())
		{
			return &m_open_detail_list[index];
		}
	}

	return NULL;
}

