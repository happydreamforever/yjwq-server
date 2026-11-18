#ifndef __CHALLENGE_FIELD_CONFIG_HPP__
#define __CHALLENGE_FIELD_CONFIG_HPP__

#include <string>
#include "servercommon/serverdef.h"
#include "servercommon/challengefielddef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"
#include <vector>

class TiXmlElement;

struct ChallengeFieldOtherConfig
{
	ChallengeFieldOtherConfig() : scene_id(0), sponsor_pos(0, 0), opponent_pos(0, 0), free_join_times(0), buy_join_times_cost(0),
		win_add_jifen(0), lose_add_jifen(0), win_add_exp(0), lose_add_exp(0), win_add_guanghui(0), lose_add_guanghui(0),
		buy_buff_gold(0), buy_buff_times_max(0), buff_add_maxhp_per(0), buff_add_gongji_per(0), rank_reward_count(0),
		rank_reward_wing_id(0)
	{

	}

	int scene_id;
	Posi sponsor_pos;
	Posi opponent_pos;
	int free_join_times_before;
	int free_join_times;
	int buy_join_times_cost;
	int win_add_jifen;
	int lose_add_jifen;
	int win_add_exp;
	int lose_add_exp;
	int win_add_guanghui;
	int lose_add_guanghui;
	int buy_buff_gold;
	int buy_buff_times_max;
	int buff_add_maxhp_per;
	int buff_add_gongji_per;
	int rank_reward_count;
	int rank_reward_wing_id;
};

struct ChallengeFieldJifenRewardConfig
{
	const static int DETAIL_REWARD_CFG_MAX_COUNT = 32;

	struct DetailRewardConfig
	{
		DetailRewardConfig() : role_level(0), reward_guanghui(0) {}

		int role_level;
		int reward_guanghui;
		ItemConfigData reward_item;
	};

	struct ConfigItem
	{
		ConfigItem() : seq(0), need_jifen(0), detail_reward_cfg_count(0) 
		{
		}

		const DetailRewardConfig * GetDetailReward(int role_level) const;

		int seq;
		int need_jifen;

		int detail_reward_cfg_count;
		DetailRewardConfig detail_reward_cfglist[DETAIL_REWARD_CFG_MAX_COUNT];
	};

	ChallengeFieldJifenRewardConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CHALLENGE_FIELD_JIFEN_REWARD_MAX_COUNT];
};

struct ChallengeFieldRankRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 32;

	struct ConfigItem
	{
		ConfigItem() : min_rank_pos(0), max_rank_pos(0), reward_guanghui(0) {}

		int min_rank_pos;
		int max_rank_pos;
		int reward_guanghui;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	ChallengeFieldRankRewardConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct ChallengeFieldLuckRewardConfig
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), reward_guanghui(0) {}

		int seq;
		int reward_guanghui;
	};

	ChallengeFieldLuckRewardConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT];
};

struct ChallengeFieldRankRewardTime
{
	ChallengeFieldRankRewardTime() : hour(0), minute(0), percent(0) {}

	int hour;
	int minute;
	int percent;
};

struct ChallengeFieldHistoryRankRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 64;

	struct ConfigItem
	{
		ConfigItem() : best_rank_pos(0), reward_gold_bind(0) {}

		int best_rank_pos;
		int reward_gold_bind;
	};

	ChallengeFieldHistoryRankRewardConfig(): min_rank_pos(0), max_rank_pos(0), cfg_count(0) {}
	
	int min_rank_pos;
	int max_rank_pos;

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct ChallengeFieldRobotConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 1000;

	ChallengeFieldRobotConfig() : is_sex_common(false), robot_sex(0) {}

	GameName robot_name;
	bool is_sex_common;
	int robot_sex;
};

const static int CHALLENGE_FIELD_BEST_RANK_CFG_MAX_COUNT = 30;
struct ChallengeFieldBestRankPosCfg
{
	ChallengeFieldBestRankPosCfg() : rank_pos(0), maxhp(0), gongji(0), fangyu(0), reward_guanghui(0)
	{}

	int rank_pos;
	int maxhp;
	int gongji;
	int fangyu;
	int reward_guanghui;

	ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];
};

class ChallengeFieldConfig : public ConfigBase
{
public:
	ChallengeFieldConfig();
	~ChallengeFieldConfig();

	bool Init(std::string path, std::string *err);

	const ChallengeFieldOtherConfig & GetOtherCfg() { return m_other_cfg; }
	const ChallengeFieldJifenRewardConfig::ConfigItem * GetJifenCfg(int seq);
	const ChallengeFieldLuckRewardConfig::ConfigItem * GetLuckyRewardCfg(int seq);
	const ChallengeFieldRankRewardConfig::ConfigItem * GetRankRewardCfg(int seq);
	int GetRankRewardCfgCount() { return m_rank_reward_cfg.cfg_count; }

	unsigned int CalNextRankRewadTime(int *reward_percent);
	const ChallengeFieldRankRewardTime * GetFirstRankRewardTime();

	ChallengeFieldHistoryRankRewardConfig::ConfigItem * GetHistoryRankRewardCfg(int rank_pos);

	const std::vector<ChallengeFieldRobotConfig> & GetChallengeFieldRobotName();

	const ChallengeFieldBestRankPosCfg * GetBestRankPosCfgByLeveL(int level);

	int GetRankTopRewardWingID() { return m_other_cfg.rank_reward_wing_id; }

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitJifenRewardCfg(TiXmlElement *RootElement);
	int InitJifenRewardDetailCfg(TiXmlElement *RootElement);
	int InitLuckyRewardCfg(TiXmlElement *RootElement);
	int InitRankRewardCfg(TiXmlElement *RootElement);
	int InitRankRewardTimeCfg(TiXmlElement *RootElement);
	int InitHistoryRewardConfig(TiXmlElement *RootElement);
	int InitRobotConfig(TiXmlElement *RootElement);

	ChallengeFieldOtherConfig m_other_cfg;
	ChallengeFieldJifenRewardConfig m_jifen_reward_cfg;
	ChallengeFieldLuckRewardConfig m_lucky_reward_cfg;
	ChallengeFieldRankRewardConfig m_rank_reward_cfg;

	//////////////////////////////////////////////////////////////////////////////////////////////////
	const static int RANK_REWARD_TIME_MAX_COUNT = 32;

	int m_rank_reward_time_cfgcount;
	ChallengeFieldRankRewardTime m_rank_reward_time_cfglist[RANK_REWARD_TIME_MAX_COUNT];

	ChallengeFieldHistoryRankRewardConfig m_history_reward_cfg;

	std::vector<ChallengeFieldRobotConfig> m_robot_name_vector;

	int m_best_rank_pos_cfg_count;
	ChallengeFieldBestRankPosCfg m_best_rank_pos_cfg_list[CHALLENGE_FIELD_BEST_RANK_CFG_MAX_COUNT];

};

#endif // __CHALLENGE_FIELD_CONFIG_HPP__


