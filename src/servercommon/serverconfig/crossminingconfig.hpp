#ifndef __CROSS_MINIG_CONFIG_HPP__
#define __CROSS_MINIG_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/serverdef.h"
#include <vector>

static const int CROSS_MINING_RANK_REWARD_CFG_MAX_NUM = 10;			//排行奖励配置数
static const int CROSS_MINING_AREA_REWARD_CFG_MAX_NUM = 20;			//挖矿区域配置数
static const int CROSS_MINING_COMBO_CFG_MAX_NUM = 16;				//连击奖励配置数
static const int CROSS_MINING_SCORE_REWARD_CFG_MAX_NUM = 20;		//积分奖励配置数
static const int CROSS_MINING_EXCHANGE_CFG_MAX_NUM = 10;			//兑换配置数
static const int CROSS_MINING_MONSTER__DROP__CFG_NUM = 10;			//掉落矿物的怪物数量

enum CROSS_MINING_AREA_TYPE
{
	CROSS_MINING_AREA_TYPE_BLACK = 0,									// 挖矿区域
	CROSS_MINING_AREA_TYPE_YELLOW,
	CROSS_MINING_AREA_TYPE_RED,

	CROSS_MINING_AREA_TYPE_MAX,
};

enum CROSS_MINING_EVENT_TYPE
{
	CROSS_MINING_EVENT_TYPE_INVALID = 0,
	CROSS_MINING_EVENT_TYPE_REWARD_MINE,			// 奖励矿石
	CROSS_MINING_EVENT_TYPE_REWARD_ITEM,			// 奖励物品
	CROSS_MINING_EVENT_TYPE_MONSTER,				// 遇到矿怪
	CROSS_MINING_EVENT_TYPE_BESTEAL,				// 被偷
	CROSS_MINING_EVENT_TYPE_ADD_CHANCE,				// 获得挖矿机会

	CROSS_MINING_EVENT_TYPE_MAX
};

enum CROSS_MINING_MINE_TYPE
{
	CROSS_MINING_MINE_TYPE_BRASS = 0,				// 黄铜
	CROSS_MINING_MINE_TYPE_SILVER,					// 银
	CROSS_MINING_MINE_TYPE_AMETHYST,				// 紫晶
	CROSS_MINING_MINE_TYPE_GOLD,					// 金
	CROSS_MINING_MINE_TYPE_PINK_GOLD,				// 赤金

	CROSS_MINING_MINE_TYPE_MAX
};

struct CrossMiningOtherCfg
{
	CrossMiningOtherCfg() : is_open(false), scene_id(0), gather_refresh_interval(0), gather_id(0), gather_num(0), gather_times(0), gather_disappear(0), auto_mining_need_gold(0),
		role_activity_interval_s(0), role_waiting_time_s(0), per_turn_interval_s(0), per_turn_wait_time_s(0), free_mining_times(0), rank_title_id(0), rank_title_item_id(0),
		gather_pos_offset_range(0) {}

	bool is_open;
	int scene_id;
	Posi realive_pos;
	int gather_refresh_interval;
	int gather_id;
	int gather_num;
	int gather_times;
	int gather_disappear;
	int auto_mining_need_gold;
	int role_activity_interval_s;
	int role_waiting_time_s;
	int per_turn_interval_s;
	int per_turn_wait_time_s;
	int free_mining_times;
	int rank_title_id;
	int rank_title_item_id;
	int gather_pos_offset_range;

	int skill_limit_times = 0;
	int skill_cd = 0;
	int skill_duration_time = 0;
	int skill_distance = 0;
	int buy_buff_cost = 0;
	int buy_buff_limit = 0;
	int buff_duration_time = 0;
};

struct CrossMiningActivityOpenTimeInfo
{
	CrossMiningActivityOpenTimeInfo() : activity_week_day(0), activity_ready_time(0), activity_start_time(0), activity_end_time(0), ready_dur_s(0), open_dur_s(0) {}

	int activity_week_day;													// 活动所在周几
	int activity_ready_time;												// 活动等待时间点
	int activity_start_time;												// 活动开始时间点
	int activity_end_time;													// 活动结束时间点

	int ready_dur_s;														// 活动等待时间
	int open_dur_s;															// 开启持续时间
};

struct CrossMiningGatherCfg
{
	CrossMiningGatherCfg()
	{}

	int gather_refresh_interval = 0;
	int gather_id = 0;
	int gather_num = 0;
	int gather_time = 0;
	int gather_disappear = 0;
	int gather_pos_offset_range = 0;
	int extra_reward_times = 0;
	int monster_id = 0;
	int box_num = 0;
	int box_pos_range = 0;
	int box_gather_id = 0;
	int box_gather_time = 0;

	ItemConfigData box_reward_item;

	std::vector<Posi> gather_pos_vec;
};

struct CrossMiningAreaCfg
{
	struct RewardConfig
	{
		RewardConfig() : seq(0), weight(0), evnet_type(0), param_1(0), param_2(0), param_3(0), can_extra_reward(false) {}

		int seq;
		int weight;
		int evnet_type;
		int param_1;
		int param_2;
		int param_3;
		bool can_extra_reward;
	};

	CrossMiningAreaCfg() : reward_score(0), total_weight(0), reward_cfg_count(0) {}

	int reward_score;
	int total_weight;
	int reward_cfg_count;
	RewardConfig reward_cfg_list[CROSS_MINING_AREA_REWARD_CFG_MAX_NUM];
};

struct CrossMiningComboCfg
{
	CrossMiningComboCfg() : seq(0), combo_times(0), reward_score(0) {}

	int seq;
	int combo_times;
	int reward_score;
};

struct CrossMiningMineCfg
{
	CrossMiningMineCfg() : mine_type(-1), reward_score(0), be_steal_weight(0) {}

	int mine_type;
	int reward_score;
	int be_steal_weight;
};

struct CrossMiningScoreRewardCfg
{
	CrossMiningScoreRewardCfg() : seq(0), need_score(0), exp(0) {}

	int seq;
	int need_score;
	long long exp;

	ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];
};

struct CrossMiningExchangeCfg
{
	CrossMiningExchangeCfg() : seq(0), reward_score(0)
	{
		memset(mine_type_num, 0, sizeof(mine_type_num));
	}

	int seq;
	int mine_type_num[CROSS_MINING_MINE_TYPE_MAX];
	int reward_score;
	ItemConfigData reward_item;
};

struct CrossMiningMonsterDropConfig
{
	CrossMiningMonsterDropConfig() : monster_id(0), mine_count(0) { }

	static const int MAX_DROP_MINE_COUNT = 3;
	struct MineItem
	{
		MineItem() : mine_type(-1), mine_num(0) {}

		short mine_type;
		short mine_num;
	};

	int monster_id;
	int mine_count;
	MineItem mine_list[MAX_DROP_MINE_COUNT];
};

class CrossMiningConfig
{
public:
	CrossMiningConfig();
	~CrossMiningConfig();

	static CrossMiningConfig & Instance();

	bool Init(const std::string &path, std::string *err);

	const CrossMiningOtherCfg & GetOtherCfg() { return m_other_cfg; }

	CrossMiningActivityOpenTimeInfo * GetActivityOpenTimeInfo(int index);// 获取活动的开启配置
	CrossMiningActivityOpenTimeInfo * GetActivityOpenTimeInfoByWeek(int week);
	int GetOpenActivityConfigList(CrossMiningActivityOpenTimeInfo cfg_list[CROSS_ACTIVITY_OPEN_TIME_CFG_MAX_COUNT]) const;
	CrossMiningGatherCfg * GetGatherCfg(int gather_id);

	bool GetBoxRandomPos(Scene *scene, Posi curr_pos, int offset, int *get_idx, Posi *get_pos);

	const CrossMiningGatherCfg *GetGatherCfgByMonsterID(int monster_id);
	const std::map<int, CrossMiningGatherCfg> & GetAllGatherCfg() { return m_gather_cfg_map; }
	const int GetAreaScore(int area_index);
	const CrossMiningAreaCfg::RewardConfig * GetMiningRewardCfg(int area_index);
	const CrossMiningAreaCfg::RewardConfig * GmGetMiningRewardCfg(int area_index, int event_type);
	const CrossMiningMineCfg * GetMineCfg(int mine_type);
	const int GetRandomStealMineType(int (&own_list)[CROSS_MINING_MINE_TYPE_MAX]);
	const CrossMiningComboCfg * GetMiningComboRewardCfg(int combo_times);
	const CrossMiningScoreRewardCfg * GetMiningScoreRewardCfg(int seq);
	const CrossMiningExchangeCfg * GetMiningExchangeCfg(int seq);
	const CrossMiningMonsterDropConfig * GetMonsterDropCfg(int monster_id) const;
	unsigned int GetBroadCastInterval(int index);
	int GetBroadCastTimes() { return static_cast<unsigned int>(m_broadcast_interval_vec.size()); }

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitActivityOpenTimeCfg(TiXmlElement *RootElement);
	int InitGatherCfg(TiXmlElement *RootElement);
	int InitGatherPosCfg(TiXmlElement *RootElement);
	int InitAreaRewardCfg(TiXmlElement *RootElement);
	int InitMiningRewardCfg(TiXmlElement *RootElement);
	int InitComboCfg(TiXmlElement *RootElement);
	int InitMineCfg(TiXmlElement *RootElement);
	int InitScoreRewardCfg(TiXmlElement *RootElement);
	int InitExchangeCfg(TiXmlElement *RootElement);
	int InitMonsterDropCfg(TiXmlElement *RootElement);
	int InitBroadcastCfg(TiXmlElement *RootElement);

	static bool DayTimeFormatInvalid(int day_time);

	CrossMiningOtherCfg m_other_cfg;

	int m_activity_open_time_cfg_list_count;													// 活动开启时间配置数量
	CrossMiningActivityOpenTimeInfo m_activity_open_time_cfg_list[CROSS_ACTIVITY_OPEN_TIME_CFG_MAX_COUNT];	// 活动开启时间

	std::map<int, CrossMiningGatherCfg> m_gather_cfg_map;					//采集物配置

	std::vector<Posi> m_gather_pos_vec;

	CrossMiningAreaCfg m_mining_area_cfg_list[CROSS_MINING_AREA_TYPE_MAX];						// 挖矿奖励

	int m_mining_combo_cfg_count;
	CrossMiningComboCfg m_mining_combo_cfg_list[CROSS_MINING_COMBO_CFG_MAX_NUM];				// 连击奖励

	CrossMiningMineCfg m_mine_cfg_list[CROSS_MINING_MINE_TYPE_MAX];								// 矿石配置

	int m_score_reward_cfg_count;
	CrossMiningScoreRewardCfg m_score_reward_cfg_list[CROSS_MINING_SCORE_REWARD_CFG_MAX_NUM];	// 挖矿积分奖励配置

	int m_exchange_cfg_count;
	CrossMiningExchangeCfg m_exchange_cfg_list[CROSS_MINING_EXCHANGE_CFG_MAX_NUM];				// 兑换奖励

	int m_monsterdrop_cfg_count;
	CrossMiningMonsterDropConfig m_monster_drop_cfg_list[CROSS_MINING_MONSTER__DROP__CFG_NUM];	// 怪物掉落

	std::vector<unsigned int> m_broadcast_interval_vec;
};

#endif // __CROSS_MINIG_CONFIG_HPP__

