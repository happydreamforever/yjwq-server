#ifndef __CROSS_1V1_COMMON_CONFIG_HPP__
#define __CROSS_1V1_COMMON_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/activitydef.hpp"
#include "servercommon/struct/itemlistparam.h"

struct Cross1V1ActivityTimeInterval
{
	Cross1V1ActivityTimeInterval() : open_day_second(0), dur_s(0) {}

	int open_day_second;		// 活动开放时间 距0点的秒数
	int dur_s;					// 持续时间 秒数
};

struct Cross1V1ActivityTimeCfg
{
	Cross1V1ActivityTimeCfg() : is_open(false), open_day_second(0), standby_dur_s(0), open_dur_s(0) 
	{
		memset(open_day_list, 0, sizeof(open_day_list));
	}

	bool is_open;
	bool open_day_list[CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS];
	int open_day_second;			// 活动开放时间 距0点的秒数
	int standby_dur_s;				// 准备阶段持续时间 秒数
	int open_dur_s;					// 活动开启持续时间 秒数
};

struct Cross1V1EndDurWinReward
{
	Cross1V1EndDurWinReward() : min_win(0), max_win(0), honor(0) {}

	int min_win;
	int max_win;
	int honor;
};

struct Cross1V1DayDurWinReward
{
	Cross1V1DayDurWinReward() : min_win(0), max_win(0), honor(0) {}

	int min_win;
	int max_win;
	int honor;
};

struct Cross1V1WeekScoreReward
{
	Cross1V1WeekScoreReward() : min_score(0), max_score(0), honor(0), weekly_dec_score(0){}

	int min_score;
	int max_score;
	int honor;
	int weekly_dec_score;
	ItemConfigData reward_item;
};

struct Cross1V1MaxScoreReward
{
	Cross1V1MaxScoreReward() : min_score(0), max_score(0), reward_item_count(0) {}

	int min_score;
	int max_score;
	int reward_item_count;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct Cross1V1DurLoseBuff
{
	Cross1V1DurLoseBuff() : dur_lose_count(0), add_max_hp_per(0), add_gongji_per(0) {}

	int dur_lose_count;
	int add_max_hp_per;
	int add_gongji_per;
};

struct Cross1V1XiazhuConfig
{
	const static int XIAZHU_CONFIG_MAX_COUNT = 8;	// 跨服1v1下注配置最大数量

	struct ConfigItem
	{
		ConfigItem() : seq(0), min_gold(0), max_gold(0), dur_win(0), honor_reward_times(0), bind_gold_reward_times(0) {}

		int seq;
		int min_gold;
		int max_gold;
		int dur_win;
		int honor_reward_times;
		int bind_gold_reward_times;
	};

	int cfg_count;
	ConfigItem cfg_list[XIAZHU_CONFIG_MAX_COUNT];
};

struct Cross1V1RankRewardCfg
{
	Cross1V1RankRewardCfg() : max_rank_pos(0), reward_honor(0), is_reward_shizhuang(0), is_reward_weapon(0) {}

	int max_rank_pos;
	int reward_honor;
	int is_reward_shizhuang;
	int is_reward_weapon;
};

class Cross1V1CommonConfig
{
public:
	Cross1V1CommonConfig();
	~Cross1V1CommonConfig();

	static Cross1V1CommonConfig & Instance();

	bool Init(const std::string &path, std::string *err);

	Cross1V1ActivityTimeCfg * GetActivityTimeCfg() { return &m_activity_time_cfg; }
	int GetActivityStandbyTime() { return m_activity_time_cfg.standby_dur_s; }
	int GetActivityOpenTime() { return m_activity_time_cfg.open_dur_s; }

	int GetFightWaitTime() const { return m_fight_wait_s; }
	void GetWinReward(int day_win, int *win_score, int *win_honor) const;
	void GetLoseReward(int *fail_score, int *fail_honor) const;
	void GetMatchFailReward(int *score, int *honor) const;
	ItemConfigData GetFirstNWinItem() { return m_first_n_win_item; }
	int GetInitScore() const { return m_init_score; }
	Posi GetPos1() const { return m_pos_1; }
	Posi GetPos2() const { return m_pos_2; }
	int GetSceneID() const { return m_scene_id; }
	int GetFirstNWin() const { return m_first_n_win; }

	int GetJoinHonor() { return m_join_honor; }
	unsigned int GetCrossInfoClearTime() { return m_cross_info_clear_time; }
	bool GetTopShizhuang(int *top_shizhuang_type, int *top_shizhuang_index) const;

	bool GetEndDurWinReward(int dur_win, Cross1V1EndDurWinReward *reward_cfg);
	bool GetDayDurWinReward(int dur_win, Cross1V1DayDurWinReward *reward_cfg);
	bool GetWeekScoreReward(int score, Cross1V1WeekScoreReward *reward_cfg);
	const Cross1V1MaxScoreReward * GetMaxScoreReward(int seq);
	bool GetDurLoseBuff(int dur_lose_count, int *add_max_hp_per, int *add_gongji_per);
	bool GetXiaZhuConfig(int seq, Cross1V1XiazhuConfig::ConfigItem *cfg_item);
	int GetXiaZhuRewardHonorTimes(int seq);
	int GetPerDurWinScore() { return m_per_dur_win_score; }

	bool GetRankShizhuangReward(int *shizhuang_index, int *weapon_index);
	const int GetContinuousAddMatchScore() { return m_continuous_win_add_match_score; }
	const Cross1V1RankRewardCfg * GetRankRewardCfg(const int rank_pos) const;

private:
	int InitEndDurWinRewardCfg(TiXmlElement *RootElement);
	int InitDayDurWinRewardCfg(TiXmlElement *RootElement);
	int InitWeekScoreCfg(TiXmlElement *RootElement);
	int InitMaxScoreCfg(TiXmlElement *RootElement);
	int InitDurLoseBuffCfg(TiXmlElement *RootElement);
	int InitXiaZhuCfg(TiXmlElement *RootElement);
	int InitRankRewardCfg(TiXmlElement *RootElement);

	Cross1V1ActivityTimeCfg m_activity_time_cfg;

	int m_first_n_win;
	int m_first_n_win_score;
	int m_first_n_win_honor;
	ItemConfigData m_first_n_win_item;

	int m_fight_wait_s;
	int m_win_score;
	int m_win_honor;
	int m_fail_score;
	int m_fail_honor;
	int m_init_score;
	int m_match_fail_score;
	int m_match_fail_honor;
	int m_per_dur_win_score;

	Posi m_pos_1;
	Posi m_pos_2;
	int m_scene_id;

	int m_join_honor;

	unsigned int m_cross_info_clear_time;

	int m_top_shizhuang_type;
	int m_top_shizhuang_index;

	static const int END_DUR_WIN_REWARD_CFG_MAX_COUNT = 8;
	static const int DAY_DUR_WIN_REWARD_CFG_MAX_COUNT = 8;
	static const int WEEK_SCORE_REWARD_CFG_MAX_COUNT = 40;
	static const int MAX_SCORE_REWARD_CFG_MAX_COUNT = 40;
	static const int DUR_LOSE_BUFF_MAX_COUNT = 8;
	static const int RANK_REWARD_CFG_COUNT = 10;

	int m_end_durwin_reward_cfg_count;
	Cross1V1EndDurWinReward m_end_durwin_reward_cfglist[END_DUR_WIN_REWARD_CFG_MAX_COUNT];

	int m_day_durwin_reward_cfg_count;
	Cross1V1DayDurWinReward m_day_durwin_reward_cfglist[DAY_DUR_WIN_REWARD_CFG_MAX_COUNT];

	int m_week_score_reward_cfg_count;
	Cross1V1WeekScoreReward m_week_score_reward_cfglist[WEEK_SCORE_REWARD_CFG_MAX_COUNT];

	int m_max_score_reward_cfg_count;
	Cross1V1MaxScoreReward m_max_score_reward_cfglist[MAX_SCORE_REWARD_CFG_MAX_COUNT];

	int m_dur_lose_buff_count;
	Cross1V1DurLoseBuff m_dur_lose_buff_list[DUR_LOSE_BUFF_MAX_COUNT];

	Cross1V1XiazhuConfig m_xiazhu_cfg;

	int m_rank_shizhuang_index;						// 排行奖励时装下标	
	int m_rank_weapon_index;						// 排行奖励武器下标

	int m_continuous_win_add_match_score;			//连胜增加匹配分

	int m_rank_reward_cfg_count;
	Cross1V1RankRewardCfg m_rank_reward_cfg_list[RANK_REWARD_CFG_COUNT];		// 排行奖励
};

#endif // __CROSS_1V1_COMMON_CONFIG_HPP__

