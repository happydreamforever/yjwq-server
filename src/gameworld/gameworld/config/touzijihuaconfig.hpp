#ifndef __TOUZIJIHUA_CONFIG_HPP__
#define __TOUZIJIHUA_CONFIG_HPP__

#include "servercommon/servercommon.h"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"

enum TOUZI_JIHUA_PLAN_TYPE
{
	TOUZI_JIHUA_PLAN_TYPE_0 = 0,
	TOUZI_JIHUA_PLAN_TYPE_1,
	TOUZI_JIHUA_PLAN_TYPE_2,

	TOUZI_JIHUA_PLAN_MAX_TYPE,
};

UNSTD_STATIC_CHECK(3 == TOUZI_JIHUA_PLAN_MAX_TYPE);

struct TouzijihuaRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 16;

	struct ConfigItem
	{
		ConfigItem() : plan_type(0), seq(0), need_level(0), reward_gold(0), reward_gold_bind(0) {}

		int plan_type;
		int seq;
		int need_level;
		int reward_gold;
		int reward_gold_bind;
	};

	TouzijihuaRewardConfig() : plan_type(0), cfg_count(0)
	{
	}

	int plan_type;

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

const static int MAX_NEW_TOUZIJIHUA_DAY = 30;
const static int MAX_NEW_TOUZIJIHUA_REWARD_COUNT = 6;
struct NewTouzijihuaRewardConfig
{
	NewTouzijihuaRewardConfig() : day_index(0), reward_item_count(0), vip_reward_item_count(0), reward_gold_bind(0) {}

	int day_index;
	int reward_item_count;
	ItemConfigData reward_item_list[MAX_NEW_TOUZIJIHUA_REWARD_COUNT];
	int vip_reward_item_count;
	ItemConfigData vip_reward_item_list[MAX_NEW_TOUZIJIHUA_REWARD_COUNT];
	int reward_gold_bind;
};

struct FoundationConfig
{
	FoundationConfig() : seq(0), chongzhi_gold(0), active_level_min(0), active_level_max(0)
	{}

	struct FoundationRewardCfg
	{
		FoundationRewardCfg() : reward_level(0), reward_gold(0)
		{}

		int reward_level;
		int reward_gold;
	};

	int seq;
	int chongzhi_gold;
	int active_level_min;
	int active_level_max;

	std::vector<FoundationRewardCfg> reward_cfg_vec;
};

class TouzijihuaConfig : public ConfigBase
{
public:

	TouzijihuaConfig();
	~TouzijihuaConfig();

	bool Init(const std::string &path, std::string *err);

	const TouzijihuaRewardConfig::ConfigItem * GetRewardCfg(int type, int seq);
	int GetPlanPrice(int plan_type);

	int GetNewPlanPrice();
	int GetNewPlanFirstReward();
	const NewTouzijihuaRewardConfig * GetNewRewardCfg(int day_index);

	const FoundationConfig * GetFoundationCfg(int chongzhi_num);
	int GetFoundationRewardGold(int reward_index, int reward_times, int role_level);
	int GetFoundationRewardLimitMaxLevel(int reward_index);
	int GetFoundationCfgCount() { return static_cast<int>(m_foundation_cfg_vec.size()); }

	static constexpr int MAX_FOUNDATION_TYPE = 12;

private:
	int InitRewardCfg(TiXmlElement *RootElement);
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitNewRewardCfg(TiXmlElement *RootElement);
	int InitFoundationCfg(TiXmlElement *RootElement);

	TouzijihuaRewardConfig m_reward_cfglist[TOUZI_JIHUA_PLAN_MAX_TYPE];
	int m_plan_price[TOUZI_JIHUA_PLAN_MAX_TYPE];

	int m_new_plan_price;
	int m_new_plan_first_reward;
	NewTouzijihuaRewardConfig m_new_reward_cfg_list[MAX_NEW_TOUZIJIHUA_DAY];

	std::vector<FoundationConfig> m_foundation_cfg_vec;
};

#endif // __TOUZIJIHUA_CONFIG_HPP__

