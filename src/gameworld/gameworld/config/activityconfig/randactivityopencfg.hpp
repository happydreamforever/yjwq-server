#ifndef __RAND_ACTIVITY_OPEN_CFG_HPP__
#define __RAND_ACTIVITY_OPEN_CFG_HPP__

#include "servercommon/activitydef.hpp"
#include "servercommon/configbase.h"

struct RandActivityOpenDetail
{
	RandActivityOpenDetail() : activity_type(0), begin_day_idx(0), end_day_idx(0), open_type(0), begin_timestamp(0), end_timestamp(0) {}

	bool IsValid() { return 0 != activity_type; }

	int activity_type;
	int begin_day_idx;
	int end_day_idx;
	int open_type;

	unsigned int begin_timestamp;
	unsigned int end_timestamp;
};

class RandActivityOpenCfg : public ConfigBase
{
public:
	RandActivityOpenCfg();
	~RandActivityOpenCfg();

	bool Init(const std::string &path, std::string *err);

	int GetAllowSetTimeDayIdx() { return m_allow_set_time_dayidx; }
	time_t GetRandActivitySwitchTimeStamp();
	const RandActivityOpenDetail * GetOpenCfg(int activity_type);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitOpenCfg(TiXmlElement *RootElement);
	int InitVersionOpenCfg(TiXmlElement *RootElement);

	int m_begin_day_idx;
	int m_end_day_idx; 
	RandActivityOpenDetail m_open_detail_list[RAND_ACTIVITY_TYPE_MAX];

	time_t m_rand_activity_cfg_switch_timestamp;

	int m_allow_set_time_dayidx;
};

#endif

