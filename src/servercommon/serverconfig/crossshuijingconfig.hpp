#ifndef __CROSSSHUIJING_CONFIG_HPP__
#define __CROSSSHUIJING_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/serverdef.h"
#include <vector>

static const int CROSS_SHUIJING_OPENGAME_DAY_NUM = 32;						// 跨服水晶开服天数最大分段
static const int CROSS_SHUIJING_GATHER_COUNT_MAX = 10;						// 跨服水晶采集物数量最大数
static const int CROSS_SHUIJING_GATHER_DROP_COUNT_MAX = 10;					// 跨服水晶采集物掉落最大数 

struct CrossShuiJingOtherCfg
{
	CrossShuiJingOtherCfg() : is_open(false), scene_id(0), relive_time(0), gather_max_times(0), remain_gather_times_count_max(0), lastday_gather_times_remain_per(0),
		gather_buff_gold(0), gather_buff_time(0), before_refresh_notice_time(0) { }

	bool is_open;
	int scene_id;
	int relive_time;
	int gather_max_times;
	int remain_gather_times_count_max;			// 昨日保留采集次数最大值
	int lastday_gather_times_remain_per;		// 昨日采集次数保留百分比
	Posi realive_pos;
	int gather_buff_gold;
	int gather_buff_time;
	int before_refresh_notice_time;				// 刷新前x秒通知
};

struct CrossShuijingActivityOpenTimeInfo
{
	CrossShuijingActivityOpenTimeInfo() : activity_week_day(0), activity_ready_time(0), activity_start_time(0), activity_end_time(0), ready_dur_s(0), open_dur_s(0) {}

	int activity_week_day;													// 活动所在周几
	int activity_ready_time;												// 活动等待时间点
	int activity_start_time;												// 活动开始时间点
	int activity_end_time;													// 活动结束时间点

	int ready_dur_s;														// 活动等待时间
	int open_dur_s;															// 开启持续时间
};

struct CrossShuiJingGatherCfg
{
	CrossShuiJingGatherCfg() : gather_type(0), gather_id(0), bind_gold(0), mojing(0), cross_honor(0) {}

	int gather_type;
	int gather_id;
	int bind_gold;
	int mojing;
	int cross_honor;
};

struct CrossShuijingGatherDropCfg
{
	struct GatherCfg
	{
		GatherCfg() : gather_id(0), is_broadcast(0), drop_id_count(0)
		{
			memset(drop_id_list, 0, sizeof(drop_id_list));
		}

		int gather_id;
		int is_broadcast;
		int drop_id_count;
		int drop_id_list[CROSS_SHUIJING_GATHER_DROP_COUNT_MAX];
	};

	CrossShuijingGatherDropCfg() : opengame_day(0), gather_count(0)
	{
		
	}

	int opengame_day;
	int gather_count;

	GatherCfg gather_cfg_list[CROSS_SHUIJING_GATHER_COUNT_MAX];
};

class CrossShuiJingConfig
{
public:
	CrossShuiJingConfig();
	~CrossShuiJingConfig();

	static CrossShuiJingConfig & Instance();
	bool Init(const std::string &path, std::string *err);

	const CrossShuiJingOtherCfg &GetOtherCfg() { return m_other_cfg; }

	CrossShuijingActivityOpenTimeInfo *GetActivityOpenTimeInfo(int index);// 获取活动的开启配置
	int GetOpenActivityConfigList(CrossShuijingActivityOpenTimeInfo cfg_list[CROSS_ACTIVITY_OPEN_TIME_CFG_MAX_COUNT]);

	const CrossShuiJingGatherCfg *GetGatherCfgByGatherId(int gather_id);

	int IsBigShuiJing(const int gather_id) { return m_big_shuijing_id == gather_id; }

	const CrossShuijingGatherDropCfg::GatherCfg * GetGatherCfg(int opengame_day, int gather_id);

private:
	int InitOther(TiXmlElement *RootElement);
	int InitActivityOpenTimeCfg(TiXmlElement *RootElement);
	int InitGather(TiXmlElement *RootElement);
	int InitGatherReward(TiXmlElement* RootElement);

	bool DayTimeFormatInvalid(int day_time);

	CrossShuiJingOtherCfg m_other_cfg;

	int m_activity_open_time_cfg_list_count;								// 活动开启时间配置数量
	CrossShuijingActivityOpenTimeInfo m_activity_open_time_cfg_list[CROSS_ACTIVITY_OPEN_TIME_CFG_MAX_COUNT];	// 活动开启时间

	std::map<int, CrossShuiJingGatherCfg> m_gather_cfg_map;

	CrossShuijingGatherDropCfg m_gather_drop_cfg_list[CROSS_SHUIJING_OPENGAME_DAY_NUM];				// 跨服水晶采集掉落

	int m_big_shuijing_id;
};

#endif
