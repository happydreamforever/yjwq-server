#ifndef __VIPCONFIG_HPP__
#define __VIPCONFIG_HPP__

#include "servercommon/struct/itemlistparam.h"
#include "gamedef.h"
#include "servercommon/vipdef.hpp"
#include "servercommon/configbase.h"
#include <map>
#include <string>

struct VipLevelReward
{
	const static int ITEM_CONFIG_MAX_COUNT = 16;
	UNSTD_STATIC_CHECK(ITEM_CONFIG_MAX_COUNT <= 32);

	struct ConfigItem
	{
		ConfigItem() : seq(0), need_level(0), week_reward_num(0), cost(0)
		{

		}

		int seq;
		int need_level;
		int week_reward_num;
		int cost;
		ItemConfigData reward_item;
	};

	VipLevelReward() : cfg_count(0)
	{

	}

	int cfg_count;
	ConfigItem cfg_list[ITEM_CONFIG_MAX_COUNT];
};

struct QiFuRewardConfig
{
	QiFuRewardConfig() : level(0), coin(0),yuanli(0), xianhun(0) {}

	int level;
	int coin;
	int yuanli;
	int xianhun;
};

static const int QIFU_COST_CFG_MAX_COUNT = 100;
struct QiFuCostConfig
{
	QiFuCostConfig() : min_buy_times(0), max_buy_times(0), buycoin_cost(0), buyyuanli_cost(0), buyxianhun_cost(0) 
	{

	}

	int min_buy_times;
	int max_buy_times;

	int buycoin_cost;
	int buyyuanli_cost;
	int buyxianhun_cost;
};

struct QiFuTimesRewardConfig
{
	static const int REWARD_CFG_ITEM_MAX_COUNT = 8;
	UNSTD_STATIC_CHECK(REWARD_CFG_ITEM_MAX_COUNT == 8);

	struct QiFuRewardItemCfg
	{
		QiFuRewardItemCfg() :  seq(0), need_count(0), reward_coin_factor(0), reward_yuanli_factor(0), reward_xianhun_factor(0)
		{

		} 

		int seq;
		int need_count;

		double reward_coin_factor;
		double reward_yuanli_factor;
		double reward_xianhun_factor;
	};

	QiFuTimesRewardConfig() : type(0), cfg_count(0) 
	{

	}

	int type;
	int cfg_count;
	QiFuRewardItemCfg cfg_list[REWARD_CFG_ITEM_MAX_COUNT];
};

struct VipBuffConfig
{
	VipBuffConfig() : level(0), maxhp(0), gongji(0), fangyu(0) {}

	int level;
	int maxhp;
	int gongji;
	int fangyu;
};

struct VipOtherConfig
{
	VipOtherConfig() : qifu_coin_free_times(0), qifu_yuanli_free_times(0), qifu_xianhun_free_times(0), week_reward_id(0), time_limit_vip_time(0) {}

	int qifu_coin_free_times;
	int qifu_yuanli_free_times;
	int qifu_xianhun_free_times;
	int week_reward_id;
	unsigned int time_limit_vip_time;
};

class VipConfig : public ConfigBase
{
public:
	
	VipConfig();
	~VipConfig();

	bool Init(const std::string &configname, std::string *err);

	int GetAuthParam(int vip_level, int auth_type);
	int GetVipExpMaxByLevel(int vip_level);

	const VipLevelReward::ConfigItem * GetLevelReward(int seq);

	const VipBuffConfig *GetVipBuffCfg(int vip_level) const;

	const VipOtherConfig & GetOtherCfg() { return m_other_cfg; }

private:
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitUplevelCfg(TiXmlElement *RootElement);
	int InitLevelReward(TiXmlElement *RootElement);

	int InitQiFuCostCfg(TiXmlElement *RootElement);
	int InitQiFuTimesRewardCfg(TiXmlElement *RootElement);
	int InitQiFuRewardCfg(TiXmlElement *RootElement);
	int InitVipBuffcfg(TiXmlElement *RootElement);
	int InitWeekRewardCfg(TiXmlElement *RootElement);
	int InitOtherCfg(TiXmlElement *RootElement);
	
	int m_auth_list[MAX_VIP_LEVEL + 1][VAT_MAX];
	int m_max_exp_list[MAX_VIP_LEVEL + 1];

	VipLevelReward m_level_reward;

	QiFuRewardConfig m_qifu_reward_cfg[MAX_ROLE_LEVEL + 1];
	QiFuTimesRewardConfig m_qifu_times_reward_cfg[QIFU_TYPE_MAX];

	int m_qifu_cost_cfg_count;
	QiFuCostConfig m_qifu_cost_cfglist[QIFU_COST_CFG_MAX_COUNT];

	VipBuffConfig m_vipbuff_cfg[MAX_VIP_LEVEL + 1];

	VipOtherConfig m_other_cfg;
};

#endif // __VIPCONFIG_HPP__


