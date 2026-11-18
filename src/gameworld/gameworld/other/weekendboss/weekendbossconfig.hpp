#ifndef __WEEKEND_BOSS_CONFIG_HPP__
#define __WEEKEND_BOSS_CONFIG_HPP__

#include <vector>
#include <map>
#include "servercommon/servercommon.h"
#include "servercommon/configbase.h"
#include "servercommon/configcommon.h"

#define WEEKEND_BOSS_CFG() LOGIC_CONFIG->GetWeekendBossConfig()

static const int WEEK_DAYS_PER_DAY = 7;
static const int WEEKEND_INDEX_BEGIN = 0;
static const int WEEKEND_INDEX_END = 6;

static const int WEEKEND_BOSS_MAX_BOSS_TYPE = 2;

static const int WEEKEND_BOSS_MAX_BOSS_NUM = 4;
static const int WEEKEND_BOSS_EQUIP_BOSS_NUM = 4;
static const int WEEKEND_BOSS_SCORE_BOSS_NUM = 1;

static const int WEEKEND_BOSS_SCORE_FACT_NUM = 3;
static const int WEEKEND_BOSS_SCORE_FACT_LIST_NUM = 5;

enum BOSS_TYPE
{
	WEEKEND_BOSS_SCORE_BOSS,		// 全服boss 获得积分
	WEEKEND_BOSS_EQUIP_BOSS,		// 野外boss 掉落装备
};

struct WeekendBossBaseConfig
{
	short boss_type = 0;
	short refresh_weekday = 0;
	short world_level_min = 0;
	short world_level_max = 0;

	int boss_id[WEEKEND_BOSS_MAX_BOSS_NUM] = { 0 };
};

struct WeekendBossRefreshConfig
{
	int scene_id = 0;
	std::vector<Posi> pos_vector;
};

struct WeekendBossScoreConfig
{
	int total_score = 0;   // 总积分
	int score_min = 0;
};

struct WeekendBossScoreFactConfig
{
	int fact[3] = { 0 };	// 积分系数
};

struct WeekendOtherConfig
{
	int equip_boss_refresh_start_time = 0;
	int equip_boss_refresh_end_time = 0;
};

struct WeekendBossRankRewardConfig
{
	int world_level = 0;
	int rank_min = 0;
	int rank_max = 0;
	int reward_score = 0;

	ItemConfigData reward_list[MAX_ATTACHMENT_ITEM_NUM];							// 奖励物品
};

class WeekendBossConfig : public ConfigBase
{
	using SceneID = int;
	using BossType = int;

public:
	WeekendBossConfig();
	~WeekendBossConfig();

	bool Init(const std::string &configname, std::string *err);

	int GetTotalScore() { return m_score_cfg.total_score; }
	int GetScoreMin() { return m_score_cfg.score_min; }
	int GetEquipBossRefreshBeginTime() { return m_other_cfg.equip_boss_refresh_start_time; }
	int GetEquipBossRefreshEndTime() { return m_other_cfg.equip_boss_refresh_end_time; }
	WeekendBossRankRewardConfig * GetRankRewardByRankPos(int world_level, int rank_pos);
	int GetMaxRankPos() { return m_max_rank_pos; }

	int RandomSceneID(int boss_type);
	WeekendBossRefreshConfig * GetBossRefreshCfg(int boss_type, int scene_id);
	WeekendBossBaseConfig * GetBossBaseConfig(int boss_type, int weekday, int world_level);
	const std::vector<WeekendBossScoreFactConfig> & GetBossScoreFact() { return m_score_fact_vec; }

private:
	int InitOtherCfg(TiXmlElement *root_element);
	int InitWeekendBossCfg(TiXmlElement *root_element);
	int InitRefreshCfg(TiXmlElement *root_element);
	int InitScoreCfg(TiXmlElement *root_element);
	int InitScoreFactCfg(TiXmlElement *root_element);
	int InitScoreBossRankReward(TiXmlElement *root_element);

	bool IsValidBossType(short boss_type);
	bool IsValidWeekDay(short week_day);
	bool IsValidWorldLevel(short world_level);

private:

	WeekendOtherConfig									m_other_cfg;
	WeekendBossScoreConfig								m_score_cfg;
	std::vector<WeekendBossBaseConfig>					m_worldboss_cfg;
	std::map<BossType, std::map<SceneID, WeekendBossRefreshConfig>>	m_refresh_cfg_map;
	std::map<BossType, std::vector<SceneID>>			m_refresh_scene_list;
	std::vector<WeekendBossScoreFactConfig>				m_score_fact_vec;
	std::vector<WeekendBossRankRewardConfig>			m_rank_reward_cfg_vec;

	int	m_max_rank_pos;	

};

//-------------------------------------------------------------------------------------------

#endif // __WEEKEND_BOSS_CONFIG_HPP__