#ifndef __CROSS_BOSS_CONFIG_HPP__
#define __CROSS_BOSS_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/serverdef.h"

#include <vector>

struct CrossBossOtherCfg
{
	CrossBossOtherCfg() : is_open(false), gather_id(0), gather_time_s(0), gather_default_flush_num(0), 
		gather_add_flush_num(0), gather_max_flush_num(0), gather_min_flush_num(0), gather_score(0), gather_day_max_num(0),
		kill_boss_score(0), buy_relive_times_need_gold(0), relive_time(0) {}

	bool is_open;															// 是否开放本功能-总开关

	int gather_id;															// 采集物ID
	int gather_time_s;														// 采集时间
	int gather_default_flush_num;											// 初始刷新数量	
	int gather_add_flush_num;												// 刷新次数浮动值
	int gather_max_flush_num;												// 一次最大刷出数量
	int gather_min_flush_num;												// 一次最小刷出数量
	int gather_score;														// 采集单个增加积分
	int gather_day_max_num;													// 每日最大采集次数

	Posi player_relive_position;											// 玩家出生点

	int kill_boss_score;													// 击杀boss额外奖励积分
	int buy_relive_times_need_gold;											// 购买一次复活次数消耗元宝数
	int relive_time;														// 复活时间
//	int base_boss_val;														// 基础BOSS值
};

struct CrossBossMonsterReflushCfg
{
	CrossBossMonsterReflushCfg() : monster_type(0), monster_id(0){}

	int monster_type;
	Posi posi;
	unsigned short monster_id;
};

struct CrossBossKillMonsterRewardCfg
{
	CrossBossKillMonsterRewardCfg() : monster_type(0), reward_range_count(0) {}

	struct RewardCfg
	{
		RewardCfg() : star_range(0), end_range(0), reward_honor(0){}

		int star_range;
		int end_range;

		int reward_honor;
	};

	int monster_type;

	int reward_range_count; 
	RewardCfg reward_range_list[CROSS_BOSS_KILL_MONSTER_REWARD_COUNT]; 

};

struct CrossBossFlushCfg
{
	CrossBossFlushCfg() : boss_id(0), flush_interval(0), flush_pos(0, 0), drop_id(0) {}

	int boss_id;
	int flush_interval;
	Posi flush_pos;
	int drop_id;
};

struct CrossBossValCfg 
{
	CrossBossValCfg() : buy_counts(0), need_gold(0), add_boss_val(0) {}

	int buy_counts;
	int need_gold;
	int add_boss_val;
};

// 跨服BOSS
struct CrossBossSceneCfg
{
	CrossBossSceneCfg()
		: min_lv(0), max_lv(0), scene_level(0), need_item_id(0), need_item_num(0), scene_id(0), enter_pos(0, 0), cross_boss_count(0)
	{
	}

	int min_lv;
	int max_lv;
	int scene_level;

	int need_item_id;
	int need_item_num;
	int scene_id;
	Posi enter_pos;
	int cross_boss_count;
	CrossBossFlushCfg flush_list[MAX_CROSS_BOSS_PER_SCENE];
};

class CrossBossConfig
{
public:
	CrossBossConfig();
	~CrossBossConfig();

	static CrossBossConfig & Instance();
	bool Init(const std::string &path, std::string *err);

	const CrossBossOtherCfg & GetOtherCfg() { return m_other_cfg; }
	const std::vector<Posi> & GetGatherPointList() { return m_gather_point_list; }
	int GetScoreWithRank(int rank);
	const std::vector<CrossBossMonsterReflushCfg> & GetRefreshmonsterList() { return m_monster_refresh_list; }
	int GetKillMonsterTypeById(unsigned short monster_id);
	int GetKillMonsterRewardHonor(int monster_type, int kill_num);

	const CrossBossSceneCfg *GetCrossBossSceneCfg(int scene_level, int zhuansheng_level);
	const CrossBossSceneCfg *GetCrossBossSceneCfg(int scene_level);
	int GetSceneIdList(int scene_id_list[CROSS_BOSS_SCENE_MAX]);

	const CrossBossFlushCfg * GetCrossBossFlushCfg(int scene_id, int index);
	int GetCrossBossCount(int scene_id);

	enum MONSTER_TYPE
	{
		MONSTER_NORMAL = 0,			// 普通小怪
		MONSTER_ELITE = 1,			// 精英小怪

		MONSTER_MAX
	};

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitGatherPointCfg(TiXmlElement *RootElement);
	int InitHurtScoreCfg(TiXmlElement *RootElement);
	int InitMonsterRefreshCfg(TiXmlElement *RootElement);
	int InitKillMonsterRewardCfg(TiXmlElement *RootElement);
	int InitCrossBossCfg(TiXmlElement *RootElement);
//	int InitCrossBossValCfg(TiXmlElement *RootElement);

	CrossBossOtherCfg m_other_cfg;

	std::vector<Posi> m_gather_point_list;
	std::vector<int> m_hurt_score_list;

	std::vector<CrossBossMonsterReflushCfg> m_monster_refresh_list;
	CrossBossKillMonsterRewardCfg m_kill_monster_reward_list[MONSTER_MAX];

	int m_cross_boss_scene_count;
	CrossBossSceneCfg m_cross_boss_scenecfg_list[CROSS_BOSS_SCENE_MAX];
	
};

#endif // __CROSS_1V1_COMMON_CONFIG_HPP__

