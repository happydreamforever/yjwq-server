#ifndef __FB_SUOYAOTA_CONFIG_H__
#define __FB_SUOYAOTA_CONFIG_H__

#include "servercommon/fbdef.hpp"
#include "servercommon/maildef.hpp"
#include "servercommon/configbase.h"

class TiXmlElement;

#define SUOYAOTA_FB_CFG() LOGIC_CONFIG->GetSuoyaotaFbConfig()

static const int SUOYAOTA_FB_GUANQIA_MONSTER_NUM_MAX = 20;							// 锁妖塔副本关卡怪物最大数
static const int SUOYAOTA_FB_RECOVER_POWER_TIME_NUM = 2;							// 回复时间点

struct SuoyaotaFbOtherConfig
{
	SuoyaotaFbOtherConfig() : normal_free_join_times(0), hard_free_join_times(0), normal_buy_times_need_gold(0), hard_buy_times_need_gold(0), saodang_quan_itemid(0),
		inchurt_per(0), mianshang_per(0), cost_power(0), init_power(0), reward_title_day(0), add_power(0), recover_power_interval(0), recover_power(0)
	{
		memset(recover_power_time, 0, sizeof(recover_power_time));
	}

	int normal_free_join_times;
	int hard_free_join_times;
	int normal_buy_times_need_gold;
	int hard_buy_times_need_gold;
	ItemID saodang_quan_itemid;
	ItemID add_power_itemid;
	int inchurt_per;
	int mianshang_per;

	int cost_power;
	int init_power;
	int reward_title_day;
	int add_power;
	int recover_power_interval;

	int recover_power;
	int recover_power_time[SUOYAOTA_FB_RECOVER_POWER_TIME_NUM];
};

struct SuoyaotaFbInfoConfig
{
	struct MonsterInfo
	{
		MonsterInfo() : monster_id(0) {}

		int monster_id;
		Posi pos;
	};

	struct Layer
	{
		Layer() : enter_level_limit(0), need_pass_fb_type(0), need_pass_chapter(0), need_pass_level(0), saodang_star_num(0), time_limit_1_star(0), time_limit_2_star(0),
			time_limit_3_star(0), capability(0), scene_id(0), monster_count(0), item_count(0){}

		int enter_level_limit;
		int need_pass_fb_type;
		int need_pass_chapter;
		int need_pass_level;
		int saodang_star_num;
		int time_limit_1_star;
		int time_limit_2_star;
		int time_limit_3_star;
		int capability;
		int scene_id;
		Posi enter_pos;
		int monster_count;
		MonsterInfo monster_list[SUOYAOTA_FB_GUANQIA_MONSTER_NUM_MAX];

		int item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	struct Chapter
	{
		Chapter() : max_level(-1) {}

		int max_level;
		Layer  layer_cfg_list[SUOYAOTA_FB_LEVLE_NUM_MAX];
	};

	SuoyaotaFbInfoConfig() : max_chapter(-1) {}

	int max_chapter;
	Chapter chapter_cfg_list[SUOYAOTA_FB_CHAPER_NUM_MAX];
};

struct SuoyaotaFbStarRewardConfig
{
	struct ItemCfg
	{
		ItemCfg() : seq(0), need_star(0), item_count(0) {}

		int seq;
		int need_star;
		int item_count;
		ItemConfigData reward_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	SuoyaotaFbStarRewardConfig() : chapter(0), item_cfg_count(0) {}

	int chapter;
	int item_cfg_count;
	ItemCfg item_cfg_list[SUOYAOTA_FB_CHAPTER_STAR_REWARD_NUM_MAX];
};

struct PowerBuyInfo
{
	int buy_times_min = 0;
	int buy_times_max = 0;
	int cost_gold = 0;
};

class SuoyaotaFbConfig : public ConfigBase
{
public:
	SuoyaotaFbConfig();
	~SuoyaotaFbConfig();

	bool Init(const std::string &path, std::string *err);

	const SuoyaotaFbOtherConfig & GetOtherCfg() { return m_other_cfg; }
	const SuoyaotaFbInfoConfig * GetFbinfoCfg(int fb_type);
	const SuoyaotaFbInfoConfig::Layer * GetLayerCfg(int fb_type, int chapter, int level);
	const SuoyaotaFbStarRewardConfig::ItemCfg * GetStarRewardCfg(int fb_type, int chapter, int seq);

	int GetCostPower() { return m_other_cfg.cost_power; }
	int GetInitPower() { return m_other_cfg.init_power; }
	int GetAddPower() { return m_other_cfg.add_power; }
	int GetRewardTitleDay() { return m_other_cfg.reward_title_day; }
	int GetRecoverPowerInterval() { return m_other_cfg.recover_power_interval; }
	int GetRecoverPower() { return m_other_cfg.recover_power; }

	bool GetPowerBuyCost(int buy_times, int *cost_gold);

	ItemID GetAddPowerItemID() { return m_other_cfg.add_power_itemid; }

	unsigned short GetChapterTitleID(int chapter) { return m_title_cfg[chapter]; }

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitFbInfoCfg(TiXmlElement *RootElement);
	int InitStarRewardCfg(TiXmlElement *RootElement);
	int InitPowerbuyCfg(TiXmlElement *RootElement);
	int InitTitleCfg(TiXmlElement *RootElement);

	SuoyaotaFbOtherConfig m_other_cfg;
	SuoyaotaFbInfoConfig m_fb_info_cfg_list[SUOYAOTA_FB_TYPE_NUM_MAX];
	SuoyaotaFbStarRewardConfig m_star_reward_cfg_list[SUOYAOTA_FB_TYPE_NUM_MAX][SUOYAOTA_FB_CHAPER_NUM_MAX];
	std::vector<PowerBuyInfo> m_power_buy_cost_vec;
	unsigned short  m_title_cfg[SUOYAOTA_FB_CHAPER_NUM_MAX];
};

#endif