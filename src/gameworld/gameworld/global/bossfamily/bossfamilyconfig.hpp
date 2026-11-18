#ifndef _BOSSFAMILY_HPP_
#define _BOSSFAMILY_HPP_

#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"
#include <map>
#include <unordered_map>
#include <set>
#include <vector>
#include "scene/scene.h"

static const int MAX_BOSS_LEVEL_SUPPRESSION_CFG_COUNT = 20;	// boss等级压制配置最大数
static const int MAX_DABAO_BUY_COST_COUNT = 10;				// 打宝boss购买消耗最大条数
static const int MAX_BOSS_FAMILY_GATHER_BUY_CFG_COUNT = 10;	// boss之家采集购买配置数
static const int MAX_BOSS_FAMILY_BOSS_RANK_CFG_COUNT = 10;	// boss之家排行配置个数

struct BossFamilyOtherCfg
{
	BossFamilyOtherCfg():refresh_interval(0), weary_upper_limit(0), kill_add_weary(0),dabao_free_times(0), max_value(0), kill_boss_value(0),
		 kill_monster_value(0), leave_scene_id(0), leave_pos(0,0), dabao_kick_delay_time(0), active_kick_delay_time(0), active_max_weary(0),
		buy_give_weary(0), weary_card_id(0), boss_family_daily_free_gather_times(0), boss_family_gather_gather_time(0),
		boss_family_gather_exist_time(0), boss_family_gather_drop_prob_ratio(0), boss_family_gather_max_times(0), miku_boss_join_reward_times_limit(0), miku_boss_join_reward_drop_prob_ratio(0),
		shield_continue_time(0), shield_effective_times(0), shield_fix_hurt(0), first_trigger_hudun_hp_per(0), second_trigger_hudun_hp_per(0)
	{}

	unsigned int refresh_interval;

	int weary_upper_limit;
	int kill_add_weary;

	int dabao_free_times;
	int max_value;
	int kill_boss_value;
	int kill_monster_value;
	int leave_scene_id;
	Posi leave_pos;
	unsigned int dabao_kick_delay_time;
	unsigned int active_kick_delay_time;
	int active_max_weary;

	int buy_give_weary;
	int weary_card_id;

	int boss_family_daily_free_gather_times;		// boss之家每天免费采集次数
	int boss_family_gather_gather_time;				// boss之家采集物采集时间
	int boss_family_gather_exist_time;				// boss之家采集物存在时长
	int boss_family_gather_drop_prob_ratio;			// boss之家采集物掉落物概率系数
	int boss_family_gather_max_times;				// boss之家采集物最大采集次数

	int miku_boss_join_reward_times_limit;			// 密窟boss参与奖励次数限制
	int miku_boss_join_reward_drop_prob_ratio;		// 密窟boss参与奖励掉落概率系数

	int shield_continue_time;						// 护盾持续时长
	int shield_effective_times;						// 护盾抵挡攻击次数
	int shield_fix_hurt;							// 护盾固伤
	int first_trigger_hudun_hp_per;					// 第一次触发护盾血量万分比
	int second_trigger_hudun_hp_per;				// 第二次触发护盾血量万分比
};

struct BossLevelSuppressionCfg
{
	BossLevelSuppressionCfg() : delta_level(0), hurt_inc_per(0) {}

	int delta_level;				// 等级差
	int hurt_inc_per;				// 增伤万分比
};

struct BossFamilyBossInfoCfg
{
	BossFamilyBossInfoCfg() :bossID(0), scene_id(0), born_pos(0, 0), refresh_interval(0), is_cross_boss(0), tombstone_gather_id(0)
	{
	}

	int bossID;
	int scene_id;
	Posi born_pos;

	int refresh_interval;
	int is_cross_boss;
	int tombstone_gather_id;
};

struct CrossBossFamilyGatherCfg
{
	CrossBossFamilyGatherCfg() : scene_id(0), gather_id(0), gather_time(0), pos(0, 0), refresh_interval(0) {}

	int scene_id;
	int gather_id;
	int gather_time;
	Posi pos;
	int refresh_interval;
	std::vector<UInt16> drop_id_vec;
};

struct BossFamilyMikuBossInfoCfg
{
	BossFamilyMikuBossInfoCfg() :bossID(0), scene_id(0), born_pos(0, 0), refresh_interval(0), is_cross_boss(0)
	{
	}

	int bossID;
	int scene_id;
	Posi born_pos;

	int refresh_interval;
	int is_cross_boss;
};

struct MikuMonsterInfoCfg
{
	MikuMonsterInfoCfg() : monster_id(0), scene_id(0), born_pos(0, 0),
		start_refresh_time(0), end_refresh_time(0), refresh_interval(0)
	{}

	int monster_id;
	int scene_id;
	Posi born_pos;
	int start_refresh_time;
	int end_refresh_time;
	int refresh_interval;
};

struct BossFamilyEnterConditionCfg
{
	BossFamilyEnterConditionCfg():scene_id(0), free_vip_level(0), enter_pos(0,0), need_item_id(0), need_item_num(0), cost_gold(0), min_lv(0), max_lv(0), min_vip_lv(0), max_vip_lv(0)
	{
	}
	
	int scene_id;
	short free_vip_level;
	Posi enter_pos;
	ItemID need_item_id;
	short need_item_num;
	int cost_gold;
	int min_lv;
	int max_lv;
	int min_vip_lv;
	int max_vip_lv;
};

struct DabaoBuyCostCfg
{
	DabaoBuyCostCfg() : times(0), cost_gold(0)
	{
	}

	int times;
	int cost_gold;
};

struct DabaoBossInfoCfg
{
	DabaoBossInfoCfg() : bossID(0), scene_id(0), born_pos(0, 0),
	start_refresh_time(0), end_refresh_time(0), refresh_interval(0)
	{}

	int bossID;
	int scene_id;
	Posi born_pos;
	int start_refresh_time;
	int end_refresh_time;
	int refresh_interval;
};

struct ActiveBossInfoCfg
{
	ActiveBossInfoCfg() : bossID(0), scene_id(0), born_pos(0, 0), add_weary(0), refresh_interval(0) {}

	int bossID;
	int scene_id;
	Posi born_pos;
	int add_weary;
	int refresh_interval;
};

struct BossSpecialRefreshCfg
{
	BossSpecialRefreshCfg() : boss_id(0), min_role_level(0), max_role_level(0), item_count(0) {}

	struct RefreshItem
	{
		RefreshItem() : role_num(0), flush_time_s(0) {}
		int role_num;
		int flush_time_s;
	};

	static const int ITEM_COUNT_MAX = 10;

	int boss_id;
	int min_role_level;
	int max_role_level;
	int item_count;
	RefreshItem item_list[ITEM_COUNT_MAX];
};

struct PreciousBossOtherCfg
{
	PreciousBossOtherCfg() : precious_boss_limit_level(0), precious_boss_scene_id(0), team_member_reward_precent(0), boss_type_count(0),
		monster_type_count(0), gather_refresh_interval(0), gather_id(0), gather_cost_time(0), gather_pos_start_seq(-1), gather_pos_end_seq(0),
		monster_pos_start_seq(-1), monster_pos_end_seq(0), boss_pos_start_seq(-1), boss_pos_end_seq(0), forbid_pk_pos(0, 0), forbid_pk_radius(0),
		gather_num(0), skip_task_consume(0), skip_task_limit_level(0)
	{}

	short precious_boss_limit_level;
	short precious_boss_scene_id;

	short team_member_reward_precent;

	short boss_type_count;
	short monster_type_count;

	short gather_refresh_interval;
	int gather_id;
	int gather_cost_time;
	short gather_pos_start_seq;
	short gather_pos_end_seq;

	short monster_pos_start_seq;
	short monster_pos_end_seq;

	short boss_pos_start_seq;
	short boss_pos_end_seq;

	Posi forbid_pk_pos;
	int forbid_pk_radius;

	int gather_num;

	int skip_task_consume;
	int skip_task_limit_level;
};

struct PreciousMonsterCfg
{
	PreciousMonsterCfg() : monster_type(-1), monster_id(0), seq(0), refresh_interval(0), refresh_max_count(0)
	{}

	enum PRECIOUS_MONSTER_TYPE
	{
		PRECIOUS_MONSTER_TYPE_BOSS = 0,
		PRECIOUS_MONSTER_TYPE_COMMON_MONSTER,
		PRECIOUS_MONSTER_TYPE_GREAT_MONSTER,

		PRECIOUS_MONSTER_TYPE_MAX_TYPE,
	};

	int monster_type;
	int monster_id;
	int seq;

	unsigned int refresh_interval;
	int refresh_max_count;
};

struct PreciousMonsterWorldLevelCfg
{
	PreciousMonsterWorldLevelCfg() : world_level(0)
	{}

	int world_level;
	std::vector<PreciousMonsterCfg> world_level_cfg_vec;
};

struct PreciousBossTaskCfg
{
	PreciousBossTaskCfg() : task_id(0), task_type(-1), task_param(0), task_condition(0)
	{}

	enum PRECIOUS_BOSS_TASK_TYPE
	{
		PRECIOUS_BOSS_TASK_TYPE_BOSS = 0,
		PRECIOUS_BOSS_TASK_TYPE_COMMON_MONSTER,
		PRECIOUS_BOSS_TASK_TYPE_GATHER,
		PRECIOUS_BOSS_TASK_TYPE_GREAT_MONSTER,

		PRECIOUS_BOSS_TASK_TYPE_MAX,
	};

	int task_id;
	int task_type;
	int task_param;
	int task_condition;
};

struct PreciousBossRewardCfg
{
	PreciousBossRewardCfg() : reward_type(-1), reward_param(0), reward_score(0)
	{}

	enum PRECIOUS_BOSS_REWARD_TYPE
	{
		PRECIOUS_BOSS_REWARD_TYPE_TASK = 0,
		PRECIOUS_BOSS_REWARD_TYPE_KILL_MONSTER,
		PRECIOUS_BOSS_REWARD_TYPE_GATHER,

		PRECIOUS_BOSS_REWARD_TYPE_MAX,
	};

	int reward_type;
	int reward_param;
	int reward_score;
};

struct PreciousBossRewardLevelCfg
{
	PreciousBossRewardLevelCfg() : level(0)
	{}

	int level;
	std::map<int, PreciousBossRewardCfg> reward_cfg_map;
};

struct PreciousBossRefreshPosCfg
{
	PreciousBossRefreshPosCfg() : pos_type(-1), pos(0,0)
	{}

	enum PRECIOUS_BOSS_POS_TYPE
	{
		PRECIOUS_BOSS_POS_TYPE_BOSS = 0,
		PRECIOUS_BOSS_POS_TYPE_COMMON_MONSTER,
		PRECIOUS_BOSS_POS_TYPE_GATHER,
		PRECIOUS_BOSS_POS_TYPE_GREAT_MONSTER,

		PRECIOUS_BOSS_POS_TYPE_MAX
	};

	int pos_type;
	Posi pos;
};

struct XianjieBossCfg
{
	static const int XIANJIE_BOSS_POS_LIST_LEN = 5;

	XianjieBossCfg():boss_id(0), scene_id(0), valid_pos_count(0), gold_box_gather_id(0), gold_box_num(0), wood_box_gather_id(0), wood_box_num(0), box_drop_rads(0)
	{};

	int boss_id;
	int scene_id;
	int valid_pos_count;
	std::vector<Posi> randompos_list;

	int gold_box_gather_id;
	int gold_box_num;
	ItemConfigData gold_box_reward;

	int wood_box_gather_id;
	int wood_box_num;
	ItemConfigData wood_box_reward;

	int box_drop_rads;
};

struct XianjieBossOtherCfg
{
	XianjieBossOtherCfg():start_refresh_time(0), end_refresh_time(0), refresh_interval(0), role_reward_limit(0), 
		gold_box_gather_time(0),wood_box_gather_time(0), total_box_num_limit(0), drop_box_num_one_role(0), gold_box_num_per(0)
	{};

	int start_refresh_time;
	int end_refresh_time;
	int refresh_interval;
	int role_reward_limit;
	int gold_box_gather_time;
	int wood_box_gather_time;
	ItemConfigData join_reward;
	
	int total_box_num_limit;			// 总宝箱限制数
	int drop_box_num_one_role;			// 一个玩家掉落箱子个数
	int gold_box_num_per;				// 黄金宝箱百分比
};

struct BossFamilyGatherBuyCfg
{
	BossFamilyGatherBuyCfg() : buy_times(0), need_gold(0) {}

	int buy_times;
	int need_gold;
};

struct BossFamilyBossHurtRankCfg
{
	BossFamilyBossHurtRankCfg() : monster_id(0), rank_cfg_count(0) {}

	struct RankItem
	{
		RankItem() : rank(0)
		{
			memset(item_count_list, 0, sizeof(item_count_list));
		}

		int rank;
		int item_count_list[PROF_TYPE_PROF_NO_LIMIT];
		ItemConfigData item_list[PROF_TYPE_PROF_NO_LIMIT][MAX_ATTACHMENT_ITEM_NUM];
	};

	int monster_id;
	int rank_cfg_count;
	RankItem rank_item_list[MAX_BOSS_FAMILY_BOSS_RANK_CFG_COUNT];
};

class TiXmlElement;

class BossFamilyConfig : public ConfigBase
{
public:
	BossFamilyConfig();
	~BossFamilyConfig();

	bool Init(const std::string &configname, std::string *err);

	const BossFamilyOtherCfg& GetBossFamilyOtherCfg(){return m_other_cfg;}

	const int GetBossLevelSuppressionHurtIncPer(const int delta_level);

	const std::map<int, BossFamilyBossInfoCfg> & GetBossFamilyBossMap(){return m_bossfamily_boss_map;}
	const std::map<int, BossFamilyMikuBossInfoCfg> & GetBossFamilyMikuBossMap(){return m_miku_boss_map;}
	const std::map<int, MikuMonsterInfoCfg> & GetMikuMonsterMap() { return m_miku_monster_map; }
	const std::map<int, DabaoBossInfoCfg> & GetDabaoBossMap(){return m_dabao_boss_map;}
	const std::map<int, ActiveBossInfoCfg> & GetActiveBossMap(){return m_active_boss_map;}
	const std::set<int> & GetFamilyBossSceneIDSet() {return m_family_boss_scene_id_set;}
	const std::set<int> & GetMikuBossSceneIDSet() {return m_miku_boss_scene_id_set;}
	const std::set<int> & GetDaobaoBossSceneIDSet() {return m_dabao_boss_scene_id_set;}
	const std::set<int> & GetActiveBossSceneIDSet() {return m_active_boss_scene_id_set;}
	const std::vector<PreciousMonsterCfg> & GetPreciousMonsterWorldLevelCfg();
	const std::map<int, PreciousBossRewardCfg> & GetPreciousBossRewardCfg(int level);

	const std::map<int, XianjieBossCfg> & GetXianjieBossCfg() { return m_xianjie_boss_cfg_map; }
	const XianjieBossOtherCfg & GetXianjieBossOtherCfg() { return m_xianjie_other_cfg; };
	XianjieBossCfg * GetXianjieBossCfgBySceneID(int scene_id);
	bool GetXianjieRandomPos(int boss_id, Posi *get_pos);
	bool GetXianjieGatharRandomPos(Scene *scene, Posi curr_pos, int *get_idx, Posi *get_pos);

	const BossFamilyBossInfoCfg * GetBossFamilyBossInfo(int boss_id);
	const BossFamilyMikuBossInfoCfg * GetMikuBossInfo(int boss_id);
	const BossFamilyEnterConditionCfg * GetEnterConditionInfo(Role *role, int scene_id);
	int GetDabaoBossBuyCountCost(int today_buy_count);
	const DabaoBossInfoCfg * GetDabaoBossInfo(int boss_id);
	const ActiveBossInfoCfg * GetActiveBossInfo(int boss_id);
	const MikuMonsterInfoCfg * GetMikuMonsterInfo(int monster_id);

	int GetMikuBuyTimesCost(int buy_times);
	const std::map<int, BossSpecialRefreshCfg> & GetBossSpecialRefreshCfg() { return m_boss_special_refresh_cfg_map; }

	const PreciousBossOtherCfg & GetPreciousBossOtherCfg() { return m_precious_boss_other_cfg; }
	std::map<int, std::vector<Posi> > & GetPreciousBossPosCfg() { return m_precious_boss_pos_cfg; }
	const PreciousBossTaskCfg * GetPreciousBossTaskCfg(int task_param);

	const std::unordered_map<int, CrossBossFamilyGatherCfg> & GetCrossBossFamilyGatherMap() { return m_cross_bossfamily_gather_cfg_map; }
	const CrossBossFamilyGatherCfg * GetCrossBossFamilyGatherCfg(int gather_id);

	const BossFamilyGatherBuyCfg * GetBossFamilyGatherBuyCfg(int buy_times);

	const BossFamilyBossHurtRankCfg::RankItem * GetBossHurtRankCfg(int monster_id, int rank);

private:

	int InitBossFamilyOtherCfg(TiXmlElement *RootElement);
	int InitBossLevelSuppressionCfg(TiXmlElement *RootElement);
	int InitBossFamilyBossCfg(TiXmlElement *RootElement);
	int InitBossFamilyMikuBossCfg(TiXmlElement *RootElement);
	int InitBossFamilyEnterCfg(TiXmlElement *RootElement);
	int InitDabaoBuyCostCfg(TiXmlElement *RootElement);
	int InitDabaoBossCfg(TiXmlElement *RootElement);
	int InitActiveBossCfg(TiXmlElement *RootElement);
	int InitMikuBuyWearyCfg(TiXmlElement *RootElement);
	int InitMikuMonsterCfg(TiXmlElement *RootElement);
	int InitBossSpecialRefreshCfg(TiXmlElement *RootElement);
	int InitXianjieBossCfg(TiXmlElement *RootElement);
	int InitXianjieBossOtherCfg(TiXmlElement *RootElement);
	int InitXianjieBossGatherCfg(TiXmlElement *RootElement);

	int InitPreciousBossOtherCfg(TiXmlElement *RootElement);
	int InitPreciousMonsterCfg(TiXmlElement *RootElement);
	int InitPreciousBossTaskCfg(TiXmlElement *RootElement);
	int InitPreciousBossRewardCfg(TiXmlElement *RootElement);
	int InitPreciousBossPosCfg(TiXmlElement *RootElement);
	int InitBossFamilyGatherBuyCfg(TiXmlElement *RootElement);

	//cross cfg
	int InitCrossBossfamilyGatherCfg(TiXmlElement *RootElement);

	int InitBossHurtRankCfg(TiXmlElement *RootElement);

	BossFamilyOtherCfg m_other_cfg;

	int m_level_suppression_cfg_count;
	BossLevelSuppressionCfg m_level_suppression_cfg_list[MAX_BOSS_LEVEL_SUPPRESSION_CFG_COUNT];

	std::map<int, BossFamilyBossInfoCfg> m_bossfamily_boss_map;		// boss之家
	std::map<int, BossFamilyMikuBossInfoCfg> m_miku_boss_map;		// 秘窟boss
	std::map<int, MikuMonsterInfoCfg> m_miku_monster_map;			// 秘窟小怪
	std::map<int, BossFamilyEnterConditionCfg> m_enter_conditon_map;
	std::map<int, DabaoBossInfoCfg> m_dabao_boss_map;				// 打宝boss
	std::map<int, ActiveBossInfoCfg> m_active_boss_map;				// 活跃boss
	std::set<int> m_family_boss_scene_id_set;						// boss之家场景id
	std::set<int> m_miku_boss_scene_id_set;							// 秘窟boss场景id
	std::set<int> m_dabao_boss_scene_id_set;						// 打宝boss场景id
	std::set<int> m_active_boss_scene_id_set;						// 活跃boss场景id

	int m_dabao_buy_cost_count;
	DabaoBuyCostCfg m_dabao_buy_cost_list[MAX_DABAO_BUY_COST_COUNT];

	std::map<int, int> m_miku_buy_weary_cost_map;
	std::map<int, BossSpecialRefreshCfg> m_boss_special_refresh_cfg_map;

	std::map<int, XianjieBossCfg> m_xianjie_boss_cfg_map;			// 魔戒boss坐标配置 + 采集
	XianjieBossOtherCfg m_xianjie_other_cfg;						// 魔戒boss

	PreciousBossOtherCfg m_precious_boss_other_cfg;
	std::vector<PreciousMonsterWorldLevelCfg> m_precious_monster_world_level_cfg_vec;
	std::map<int, PreciousBossTaskCfg> m_precious_boss_task_cfg_map;
	std::vector<PreciousBossRewardLevelCfg> m_precious_boss_reward_level_cfg_vec;

	std::map<int, std::vector<Posi> > m_precious_boss_pos_cfg;
	std::vector<Posi> m_precious_boss_refresh_pos_cfg_vec;
	std::vector<Posi> m_precious_monster_refresh_pos_cfg_vec;
	std::vector<Posi> m_precious_great_monster_refresh_pos_cfg_vec;
	std::vector<Posi> m_precious_gather_refresh_pos_cfg_vec;

	std::unordered_map<int, CrossBossFamilyGatherCfg> m_cross_bossfamily_gather_cfg_map;			// 跨服boss之家采集物配置

	int m_boss_family_gather_buy_cfg_count;
	BossFamilyGatherBuyCfg m_boss_family_gather_buy_cfg_list[MAX_BOSS_FAMILY_GATHER_BUY_CFG_COUNT]; // boss之家采集次数

	typedef std::map<int, BossFamilyBossHurtRankCfg> BossFamilyBossHurtRankCfgMap;
	typedef std::map<int, BossFamilyBossHurtRankCfg>::iterator BossFamilyBossHurtRankCfgMapIt;

	BossFamilyBossHurtRankCfgMap m_boss_hurt_rank_cfg_map;
};

#endif
