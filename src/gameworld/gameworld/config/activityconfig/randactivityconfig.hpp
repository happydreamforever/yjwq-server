#ifndef __RANDACTIVITYCONFIG_HPP__
#define __RANDACTIVITYCONFIG_HPP__

#include "servercommon/activitydef.hpp"
#include "servercommon/maildef.hpp"
#include "servercommon/rankdef.hpp"
#include "servercommon/configbase.h"
#include <map>
#include <vector>

static const int MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM = 32;
static const int MAX_RAND_ACTIVITY_OPEN_DAY_NUM = 7;

static const int RAND_ACTIVITY_LUCKROOL_REWARD_CONFIG_MAX_COUNT = 8;						// 幸运摇奖奖励最大配置个数
static const int RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT = 16;					// 随机活动宝石升级奖励最大配置个数
static const int RAND_ACTIVITY_CHONGZHI_RANK_REWARD_CONFIG_MAX_COUNT = 100;					// 随机活动累计充值排行榜奖励最大配置个数
static const int RAND_ACTIVITY_CONSUME_GOLD_RANK_REWARD_CONFIG_MAX_COUNT = 100;				// 随机活动累计消费排行榜奖励最大配置个数
static const int RAND_ACTIVITY_EQUIP_STRENGTHEN_REWARD_CONFIG_MAX_COUNT = 12;				// 随机活动装备强化奖励最大配置个数
static const int RAND_ACTIVITY_EQUIP_STRENGTHEN_REWARD_ITEM_MAX_COUNT = 2;					// 随机活动装备强化奖励物品最大配置个数
static const int RAND_ACTIVITY_DAY_CHONGZHI_FANLI_REWARD_CONFIG_MAX_COUNT = 12;				// 每日充值奖励最大配置个数
static const int RAND_ACTIVITY_DAY_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT = 8;				// 每日消费奖励最大配置个数
static const int RAND_ACTIVITY_XIANNV_CHANMIAN_UPLEVEL_REWARD_CONFIG_MAX_COUNT = 16;		// 仙女缠绵升级奖励最大配置个数
static const int RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;					// 坐骑进阶奖励最大配置个数
static const int RAND_ACTIVITY_QIBING_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;					// 骑兵进阶奖励最大配置个数
static const int RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT = 10;			// 根骨全身等级奖励最大配置个数
static const int RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT = 20;					// 羽翼升级奖励最大配置个数
static const int RAND_ACTIVITY_CHESTSHOP_REWARD_CONFIG_MAX_COUNT = 16;						// 寻宝次数奖励最大配置个数
static const int RAND_ACTIVITY_VIP_QIFU_REWARD_CONFIG_MAX_COUNT = 16;						// 全民祈福奖励最大配置个数
static const int RAND_ACTIVITY_TOTAL_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT = 10;				// 累计消费奖励最大配置个数
static const int RAND_ACTIVITY_DAY_ACTIVE_DEGREE_REWARD_CONFIG_MAX_COUNT = 8;				// 活跃奖励奖励最大配置个数
static const int RAND_ACTIVITY_XIANMENG_BIPIN_REWARD_CONFIG_MAX_COUNT = 8;					// 仙盟比拼奖励最大配置个数
static const int RAND_ACTIVITY_DAY_ONLINE_GIFT_CONFIG_MAX_COUNT = 8;						// 每日在线奖励最大配置个数
static const int RAND_ACTIVITY_XIANMENG_JUEQI_REWARD_CONFIG_MAX_COUNT = 8;					// 仙盟崛起奖励最大配置个数
static const int RAND_ACTIVITY_SHOUYOU_YUXIANG_REWARD_CONFIG_MAX_COUNT = 8;					// 手有余香奖励最大配置个数
static const int RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT = 32;						// 登录送礼奖励最大配置个数
static const int RAND_ACTIVITY_BIPIN_ACTIVITY_MAX_COUNT = 16;								// 比拼活动最大数
static const int RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT = 32;						// 比拼全民奖励最大数
static const int RAND_ACTIVITY_CHARGE_REPAYMENT_CONFIG_MAX_COUNT = 10;						// 充值回馈配置最大数
static const int RAND_ACTIVITY_SINGLE_CHARGE_CONFIG_MAX_COUNT = 10;							// 单笔充值配置最大数
static const int RAND_ACTIVITY_CORNUCOPIA_CONFIG_MAX_COUNT = 10;							// 聚宝盆配置最大数
static const int RAND_ACTIVITY_CORNUCOPIA_MAX_LUN = 8;										// 聚宝盆最大轮数
static const int RAND_ACTIVITY_DANBI_CHONGZHI_DAY_CFG_MAX_COUNT = 16;						// 单笔充值日配置最大数
static const int RAND_ACTIVITY_DANBI_CHONGZHI_REWARD_CFG_MAX_COUNT_PER_DAY = 16;			// 单笔充值每日奖励配置最大数
static const int RAND_ACTIVITY_TOTAL_CHARGE_DAY_CFG_MAX_SEQ = 10;							// 累计充值（天数）活动最大奖励索引
static const int RAND_ACTIVITY_TOMORROW_REWARD_CFG_MAX_COUNT = 10;							// 次日福利奖励最大个数
static const int RAND_ACTIVITY_DAY_CHONGZHI_RANK_REWARD_MAX_DAY = 16;						// 每日充值排行最多奖励天数
static const int RAND_ACTIVITY_DAY_CONSUME_RANK_REWARD_MAX_DAY = 16;						// 每日消费排行最多奖励天数
static const int RAND_ACTIVITY_ZHENBAOGE_MAX_SEQ = 900;										// 珍宝阁刷新物品配置数量
static const int RAND_ACTIVITY_ZHENBAOGE_SERVER_MAX_SEQ = 50;								// 珍宝阁全服礼包配置数量
static const int RAND_ACTIVITY_ZHENBAOGE_AUTO_ADD_WEIGHT_CFG_COUNT = 5;						// 珍宝阁自增长权重配置数量
static const int RAND_ACTIVITY_ZHENBAOGE_MAX_RETURN_REWARD_COUNT = 50;						// 珍宝阁最大返利配置数
static const int RAND_ACTIVITY_MIJINGXUNBAO_AUTO_ADD_WEIGHT_CFG_COUNT = 5;			    	// 秘境寻宝自增长权重配置数量
static const int RAND_ACTIVITY_MIJINGXUNBAO_MAX_SEQ = 250;									// 秘境寻宝淘宝物品配置数量
static const int RAND_ACTIVITY_MIJINGXUNBAO_REWARD_MAX_COUNT = 10;							// 秘境寻宝返利每段最大配置数
static const int RAND_ACTIVITY_JISUCHONGZHAN_CFG_NUM = 10;									// 急速冲战配置数
static const int RAND_ACTIVITY_TOTAL_CHARGE_3_CFG_COUNT = 100;								// 累计充值3，最大时间段数
static const int RAND_ACTIVITY_ANY_MONSTER_DROP_CFG_COUNT = 10;								// 全场景怪物掉落活动，配置最大数
static const int RAND_ACTIVITY_TOTAL_CHARGE_4_CFG_COUNT = 10;								// 累计充值4，最大时间段数
static const int RAND_ACTIVITY_TIANMING_DIVINATION_REWARD_MAX_SEQ = 480;					// 天命卜卦奖励最大奖池下标
static const int RAND_ACTIVITY_TIANMING_DIVINATION_TOTAL_MAX_ADD_LOT_TIMES = 54;			// 天命卜卦最大加注次数
static const int RAND_ACTIVITY_TIANMING_DIVINATION_EVERY_LOT_MAX_ADD_TIMES = 9;				// 天命卜卦每个签筒最大加注次数
static const int RAND_ACTIVITY_TIANMING_DIVINATION_OPENGAME_DAY_INTERVAL = 24;				// 天命卜卦每个分段最大配置数
static const int RAND_ACTIVITY_OPEN_SERVER_REWARD_COUNT_MAX = 20;							// 开服活动最大奖励物品数量
static const int RAND_ACTIVITY_NEW_CORNUCOPIA_CFG_COUNT_MAX = 7;							// 新聚宝盆最大配置数量
static const int RAND_ACTIVITY_NEW_CORNUCOPIA_TOTAL_CFG_COUNT_MAX = 5;						// 新聚宝盆全服奖励最大配置数量
static const int RAND_ACTIVITY_EXP_REFINE_REWARD_MAX_COUNT = 20;							// 经验炼制配置最大个数
static const int RAND_ACTIVITY_TYPE_EXP_REFINE_DAY_COUNT = 7;								// 经验炼制持续天数
static const int RAND_ACTIVITY_OPEN_SERVER_INVEST_MAX_COUNT = 7;							// 开服投资配置最大个数
static const int RAND_ACTIVITY_SINGLE_CHONGZHI_MAX_CFG = 5;									// 单笔返固定元宝最大配置数
static const int RAND_ACTIVITY_XIANYUAN_TREAS_CFG_COUNT = 10;								// 聚划算配置数量
static const int RAND_ACTIVITY_ZHENBAOGE2_MAX_SEQ = 900;									// 珍宝阁2最大配置数
static const int RAND_ACTIVITY_ZHENBAOGE2_MAX_RETURN_REWARD_COUNT = 50;						// 珍宝阁2最大返利配置数
static const int RAND_ACTIVITY_LIMIT_TIME_GIFT_MAX_SEQ = 14;								// 限时礼包最大配置数

static const int RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ = 32;								// 进阶系统升级奖励配置数
static const int RAND_ACTIVITY_BUY_ONE_GET_ONE_FREE_ITEM_MAX_COUNT = 20;					// 买一送一最大物品个数
UNSTD_STATIC_CHECK(RAND_ACTIVITY_BUY_ONE_GET_ONE_FREE_ITEM_MAX_COUNT <= 63);

static const int RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;					// 腰饰进阶奖励最大配置个数
static const int RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;					// 头饰进阶奖励最大配置个数
static const int RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;				// 麒麟臂进阶奖励最大配置个数

static const int RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;					// 面具进阶奖励最大配置个数
static const int RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;				// 仙宝进阶奖励最大配置个数
static const int RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT = 10;				// 灵珠进阶奖励最大配置个数

static const int RAND_ACITIVTY_EXPENSE_NICE_GIFT_NUM_TYPE_CONFIG_MAX_COUNT = 10;			// 消费好礼奖励数量类型最大配置数
static const int RAND_ACTIVITY_TOTAL_CHARGE_5_CFG_COUNT = 10;								// 累计充值5，最大时间段数

static const int RAND_ACTIVITY_OFFLINE_TOTAL_CHARGE_CFG_COUNT_0 = 10;						// 线下累计充值0，最大时间段数

static const int RAND_ACTIVITY_EXPENSE_NICE_GIFT_LOTTERY_DRAW_CFG_MAX_COUNT = 32;			 // 消费好礼抽奖配置最大数
static const int RAND_ACTIVITY_EXPENSE_NICE_GIFT_NUM_TYPE_COUNT_MAX = 10;					 // 消费好礼数值类型配置数
static const int RAND_ACTIVITY_EXPENSE_NICE_GIFT_EXPENSE_REWARD_CFG_COUNT = 16;				 // 消费好礼消费奖励配置数

static const int RAND_ACTIVITY_LOGIN_ACTIVE_REWARD_ITEM_COUNT = 4;
static const int RAND_ACTIVITY_LOGIN_ACTIVE_CFG_COUNT_MAX = 8;								 // 登录活跃有礼最大配置数

struct RandActivityLuckyRollRewardCfg
{
	RandActivityLuckyRollRewardCfg() 
		: seq(0), reward_type(0), is_broadcast(false), weight(0), gold_percent(0) 
	{

	}

	int seq;
	int reward_type;
	bool is_broadcast;
	int weight;
	int gold_percent;													
	ItemConfigData reward_item;
};

struct RandActivityLuckyRollCfg
{
	RandActivityLuckyRollCfg() : cfg_count(0), opengame_day(0)
	{

	}

	struct RALuckyRollItem
	{
		RALuckyRollItem() : get_gold_min_gold_poll(0), replace_gold_reward_seq(0), extra_reward_need_times(0),
			unit_roll_consume_gold(0), unit_enter_gold_pool_num(0) 
		{
			
		}

		int get_gold_min_gold_poll;
		short replace_gold_reward_seq;
		short extra_reward_need_times;
		int unit_roll_consume_gold;
		int unit_enter_gold_pool_num;

		ItemConfigData extra_reward_item;
		RandActivityLuckyRollRewardCfg reward_cfg_list[RAND_ACTIVITY_LUCKROOL_REWARD_CONFIG_MAX_COUNT];
	};

	int cfg_count;
	int opengame_day;
	RALuckyRollItem cfg;
};

struct RandActivityEquipStrengthenCfg
{
	struct ConfigItem
	{
		ConfigItem() : level(0), item_count(0) {}

		int level;
		int item_count;
		ItemConfigData item_list[RAND_ACTIVITY_EQUIP_STRENGTHEN_REWARD_ITEM_MAX_COUNT];
	};

	RandActivityEquipStrengthenCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_EQUIP_STRENGTHEN_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityChongzhiRankCfg
{
	struct ConfigItem
	{
		ConfigItem() : rank(0), limit_chongzhi(0) {}

		int rank;
		int limit_chongzhi;
		ItemConfigData item;
	};

	RandActivityChongzhiRankCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_CHONGZHI_RANK_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityConsumeGoldRankCfg
{
	struct ConfigItem
	{
		ConfigItem() : rank(0), limit_comsume(0) {}

		int rank;
		int limit_comsume;
		ItemConfigData item;
	};

	RandActivityConsumeGoldRankCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_CONSUME_GOLD_RANK_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityServerPanicBuyCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), gold_price(0), server_limit_buy_count(0), personal_limit_buy_count(0) {}

		int seq;
		int gold_price;														
		int server_limit_buy_count;
		int personal_limit_buy_count;
		ItemConfigData reward_item;
	};

	RandActivityServerPanicBuyCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_SERVER_PANIC_BUY_ITEM_MAX_COUNT];
};

struct RandActivityPersonalPanicBuyCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), gold_price(0), limit_buy_count(0) {}

		int seq;
		int gold_price;
		int limit_buy_count;
		ItemConfigData reward_item;
	};

	RandActivityPersonalPanicBuyCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_PERSONAL_PANIC_BUY_ITEM_MAX_COUNT];
};

struct RandActivityDayChongZhiFanLiCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_gold(0), reward_gold(0), reward_bind_gold(0) {}

		int seq;															// 奖励索引
		int need_gold;														// 需要元宝
		int reward_gold;													// 奖励元宝
		int reward_bind_gold;												// 奖励绑定元宝
		ItemConfigData reward_item;											// 奖励物品
	};

	RandActivityDayChongZhiFanLiCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_DAY_CHONGZHI_FANLI_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityDayConsumeGoldCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_consume_gold(0) {}

		int seq;															// 奖励索引
		int need_consume_gold;												// 需要消费元宝	
		ItemConfigData reward_item;											// 奖励物品
	};

	RandActivityDayConsumeGoldCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_DAY_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityChestShopCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chestshop_times(0) {}

		int seq;
		int need_chestshop_times;
		ItemConfigData reward_item;
	};

	RandActivityChestShopCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_CHESTSHOP_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityStoneUplevelCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_total_stone_level(0) {}

		int seq;
		int need_total_stone_level;
		ItemConfigData reward_item;
	};

	RandActivityStoneUplevelCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_STONE_UPLEVEL_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityTotalConsumeGoldCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_consume_gold(0) {}

		int seq;															// 奖励索引
		int need_consume_gold;												// 需要累计消费元宝	
		ItemConfigData reward_item;											// 奖励物品
	};

	RandActivityTotalConsumeGoldCfg() : opengame_day(0), cfg_count(0) {}

	int opengame_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_TOTAL_CONSUME_GOLD_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityDayActiveDegreeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_active(0) {}

		int seq;															// 奖励索引
		int need_active;													// 需要活跃度	
		ItemConfigData reward_item;											// 奖励物品
	};

	RandActivityDayActiveDegreeCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_DAY_ACTIVE_DEGREE_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityXiannvChanmianUplevelCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chanmian_level(0) {}

		int seq;
		int need_chanmian_level;
		ItemConfigData reward_item;
	};

	RandActivityXiannvChanmianUplevelCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_XIANNV_CHANMIAN_UPLEVEL_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityMountUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_mount_grade(0) {}

		int seq;
		int need_mount_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityMountUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_MOUNT_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityQibingUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_qibing_grade(0) {}

		int seq;
		int need_qibing_grade;
		ItemConfigData reward_item;
	};

	RandActivityQibingUpgradeCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_QIBING_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityMentalityTotalLevelCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_mentality_total_level(0) {}

		int seq;
		int need_mentality_total_level;
		ItemConfigData reward_item;
	};

	RandActivityMentalityTotalLevelCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_MENTALITY_TOTAL_LEVEL_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityWingUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_wing_grade(0) {}

		int seq;
		int need_wing_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityWingUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_WING_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityKillBossCfg
{
	RandActivityKillBossCfg() : need_kill_boss_count(0) {}

	int need_kill_boss_count;
	ItemConfigData reward_item;
};

struct RandActivityDayOnlineGiftCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), send_reward_hour(0) {}

		int seq;
		int send_reward_hour;
	};

	RandActivityDayOnlineGiftCfg() : cfg_count(0), opengame_day(0) {}

	ItemConfigData reward_item;

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_DAY_ONLINE_GIFT_CONFIG_MAX_COUNT];
};

struct RandActivityQuanminQifuCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_qifu_times(0) {}

		int seq;
		int need_qifu_times;
		ItemConfigData reward_item;
	};

	RandActivityQuanminQifuCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_VIP_QIFU_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityXianmengBipinCfg
{
	struct ConfigItem
	{
		ConfigItem() : need_rank(0) {}

		int need_rank;
		ItemConfigData reward_item;
	};

	RandActivityXianmengBipinCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_XIANMENG_BIPIN_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityXianmengJueQiCfg
{
	struct ConfigItem
	{
		ConfigItem() : need_rank(0) {}

		int need_rank;
		ItemConfigData reward_item;
	};

	RandActivityXianmengJueQiCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_XIANMENG_JUEQI_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityLoginGiftCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_login_days(0) {}

		int seq;
		int need_login_days;
		ItemConfigData common_reward_item;
		ItemConfigData vip_reward_item;
	};

	RandActivityLoginGiftCfg() : need_accumulate_days(0), cfg_count(0), opengame_day(0) {}

	int need_accumulate_days;
	ItemConfigData accumulate_reward;

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityShouYouYuXiangCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_flower(0) {}

		int seq;															// 奖励索引
		int need_flower;													// 需要鲜花数	
		ItemConfigData reward_item;											// 奖励物品
	};

	RandActivityShouYouYuXiangCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_SHOUYOU_YUXIANG_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityRankBipinCfg
{
	RandActivityRankBipinCfg() : activity_type(0), give_reward_day(0), need_capability(0) {}

	int activity_type;
	int give_reward_day;
	int need_capability;
	ItemConfigData reward_item;
};

struct RandActivityAllBipinCfg
{
	struct ConfigItem
	{
		ConfigItem() : activity_type(0), seq(0), need_capability(0), reward_gold_bind(0) {}

		int activity_type;
		int seq;
		int need_capability;
		int reward_gold_bind;
		ItemConfigData reward_item;
	};

	RandActivityAllBipinCfg() : activity_type(0), cfg_count(0) {}

	int activity_type;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_ALL_BIPIN_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityChargeRepaymentCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), charge_value(0), bind_gold_repayment(0) {}

		int seq;														// 索引
		int charge_value;												// 单笔充值额度
		int bind_gold_repayment;										// 返利绑定元宝数
	};

	RandActivityChargeRepaymentCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_CHARGE_REPAYMENT_CONFIG_MAX_COUNT];
};

struct RandActivitySingleChargeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), charge_value(0) {}

		int seq;														// 索引
		int charge_value;												// 单笔充值额度
		ItemConfigData reward_item;										// 奖励物品
	};

	RandActivitySingleChargeCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_SINGLE_CHARGE_CONFIG_MAX_COUNT];
};

struct RandActivityCornucopiaCfg
{
	RandActivityCornucopiaCfg() : lun(0), need_total_charge(0), need_put_gold(0), min_reward_gold(0), max_reward_gold(0), is_broadcast(false) {}

	int lun;															// 第几轮
	int need_total_charge;												// 需要累计充值数
	int need_put_gold;													// 需要投入资金
	int min_reward_gold;												// 最低可拿钻石
	int max_reward_gold;												// 最高可拿钻石
	bool is_broadcast;													// 是否传闻
};

struct RandActivityDanbiChongzhiRewardCfg
{
	RandActivityDanbiChongzhiRewardCfg() : activity_day(0), reward_seq(0), need_chongzhi_num(0) {}

	int activity_day;
	int reward_seq;
	int need_chongzhi_num;
	ItemConfigData reward_item;
};

struct RandActivityDanbiChongzhiDayCfg
{
	RandActivityDanbiChongzhiDayCfg() : opengame_day(0), activity_day(0), reward_count(0) {}

	int opengame_day;
	int activity_day;
	int reward_count;
	RandActivityDanbiChongzhiRewardCfg reward_list[RAND_ACTIVITY_DANBI_CHONGZHI_REWARD_CFG_MAX_COUNT_PER_DAY];
};

struct RandActivityDanbiChongzhiDayDiffCfg
{
	RandActivityDanbiChongzhiDayDiffCfg() : opengame_day(0), reward_max_day(0) {}

	int opengame_day;
	int reward_max_day;
	RandActivityDanbiChongzhiDayCfg day_cfglist[RAND_ACTIVITY_DANBI_CHONGZHI_DAY_CFG_MAX_COUNT];
};

struct RandActivityTotalChargeDayCfg
{
	RandActivityTotalChargeDayCfg() : cfg_count(0), opengame_day(0) {}

	struct TotalChargeDayItem
	{
		static const int REWARD_ITEM_MAX_COUT = 3;

		TotalChargeDayItem() : need_recharge_day(0), seq(-1), reward_count(0) {}

		int need_recharge_day;
		int seq;
		int reward_count;
		ItemConfigData reward_item_list[REWARD_ITEM_MAX_COUT];
	};

	int cfg_count;
	int opengame_day;
	TotalChargeDayItem cfg_list[RAND_ACTIVITY_TOTAL_CHARGE_DAY_CFG_MAX_SEQ + 1];
};

struct RandActivityTomorrowRewardCfg
{
	RandActivityTomorrowRewardCfg() : index(0), weight(0), is_broadcast(false) {}

	int index;
	int weight;
	bool is_broadcast;
	ItemConfigData reward_item;
};

struct RandActivityDayChongzhiRankRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 32;

	struct ConfigItem
	{
		ConfigItem() : day(0), limit_rank(0), limit_gold(0), item_count(0) {}

		int day;
		int limit_rank;
		int limit_gold;
		int item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	RandActivityDayChongzhiRankRewardConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct RandActivityDayChongzhiRankRewardDiffConfig
{
	RandActivityDayChongzhiRankRewardDiffConfig() : opengame_day(0), reward_max_day(0) {}

	int opengame_day;
	int reward_max_day;
	RandActivityDayChongzhiRankRewardConfig rank_reward_cfglist[RAND_ACTIVITY_DAY_CHONGZHI_RANK_REWARD_MAX_DAY + 1];
};

struct RandActivityDayConsumeRankRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 32;

	struct ConfigItem
	{
		ConfigItem() : day(0), limit_rank(0), limit_gold(0), item_count(0), fanli_rate(0) {}

		int day;
		int limit_rank;
		int limit_gold;
		int item_count;
		int fanli_rate;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	RandActivityDayConsumeRankRewardConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct RandActivityDayConsumeRankRewardDiffConfig
{
	RandActivityDayConsumeRankRewardDiffConfig() : opengame_day(0), reward_max_day(0) {}

	int opengame_day;
	int reward_max_day;
	RandActivityDayConsumeRankRewardConfig rank_reward_cfglist[RAND_ACTIVITY_DAY_CONSUME_RANK_REWARD_MAX_DAY + 1];
};

struct RandActivityTotalChargeRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 32;
	UNSTD_STATIC_CHECK(CONFIG_ITEM_MAX_COUNT <= 32);

	const static int REWARD_ITEM_MAX_COUNT = 4;

	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chongzhi(0), item_count(0) {}

		int seq;
		int need_chongzhi;

		int item_count;
		ItemConfigData item_list[REWARD_ITEM_MAX_COUNT];
	};

	RandActivityTotalChargeRewardConfig() : opengame_day(0), cfg_count(0) {}

	int opengame_day;
	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct RandActivityTimeLimitExchangeConfig
{
	RandActivityTimeLimitExchangeConfig() : seq(0), need_score(0), double_count(0) {}

	int seq;
	int need_score;
	int double_count;

	ItemConfigData item;
};

struct RandActivityLevelLotteryOtherCfg
{
	RandActivityLevelLotteryOtherCfg() :free_times(0), free_interval(0)
	{}

	int free_times;
	int free_interval;
};

struct RandActivityLevelLotteryTotalTimesCfg
{
	RandActivityLevelLotteryTotalTimesCfg(): reward_index(0), total_times(0), vip_level_limit(0)
	{}

	int reward_index;
	int total_times;
	int vip_level_limit;
	ItemConfigData reward[MAX_ATTACHMENT_ITEM_NUM];
};

struct RandActivityAdditionLotteryConfig
{
	RandActivityAdditionLotteryConfig() : cfg_count(0), opengame_day(0) {}

	struct ConfigItem
	{
		ConfigItem() : reward_index(0), level(0), weight(0), to_level(0), is_broadcast(false), is_record_history(false){ }

		int reward_index;														// 奖励索引
		ItemConfigData reward_item;												// 奖励物品
		int level;																// 当前层数
		int weight;																// 抽到该奖励的权重
		int to_level;															// 获取当前奖励后跳到层数
		bool is_broadcast;														// 抽到奖励后是否传闻
		bool is_record_history;													// 抽到奖励后是记录到抽奖历史里		
	};

	int cfg_count;
	int opengame_day;
	std::map<int, int> baodi_map;												// 保底seq对应保底次数 map

	ConfigItem cfg_list[RA_LEVEL_LOTTERY_MAX_REWARD_ID_LIMIT + 1];
};

struct RandActivityNiuEggChouRewardConfig
{
	RandActivityNiuEggChouRewardConfig() : cfg_count(0), opengame_day(0) {}

	struct RANiuEggConfigItem 
	{
		RANiuEggConfigItem() : req(0), weight(0), is_broadcast(false) {}

		int req;
		ItemConfigData reward_item;
		int weight;
		bool is_broadcast;
	};
	
	int cfg_count;
	int opengame_day;

	std::map<int, int> baodi_map;
	RANiuEggConfigItem cfg_list[RA_NIU_EGG_CHOU_REWARD_CFG_COUNT_LIMIT];
};

struct RandActivityNiuEggServerRewardConfig
{
	RandActivityNiuEggServerRewardConfig() : cfg_count(0), opengame_day(0) {}
	
	struct RANiuEggConfigItem
	{
		RANiuEggConfigItem () : req(0), server_niu_times(0), vip_limit(0) {}

		int req;
		ItemConfigData reward_item;
		int server_niu_times;
		int vip_limit;
	};

	int cfg_count;
	int opengame_day;
	RANiuEggConfigItem cfg_list[RA_NIU_EGG_SERVER_REWARD_CFG_COUNT_LIMIT];
};

struct RandActivityZhenBaoGeFlushRewardCfg
{
	RandActivityZhenBaoGeFlushRewardCfg() : opengame_day(0) {}

	int opengame_day;
	ItemConfigData reward_item;
};

struct RandActivityZhenBaoGeAddWeightConfig
{
	RandActivityZhenBaoGeAddWeightConfig() : seq(0), add_weight(0) {}

	int seq;
	int add_weight;
};

struct RandActivityZhenBaoGeAddWeightDayCfg
{
	RandActivityZhenBaoGeAddWeightDayCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;

	RandActivityZhenBaoGeAddWeightConfig cfg_list[RAND_ACTIVITY_ZHENBAOGE_AUTO_ADD_WEIGHT_CFG_COUNT];
};

struct RandActivityZhenBaoGeConfig
{
	RandActivityZhenBaoGeConfig() : seq(0), is_rare(0), weight(0), auto_add_weight(0), buy_consume_gold(0) {}

	int seq;
	ItemConfigData reward_item;
	int is_rare;		
	int weight;
	int auto_add_weight;								// 自增权重
	int buy_consume_gold;
};

struct RandActivityZhenBaoGeDayCfg
{
	RandActivityZhenBaoGeDayCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	std::map<int, int> baodi_map;

	RandActivityZhenBaoGeConfig cfg_list[RAND_ACTIVITY_ZHENBAOGE2_MAX_SEQ + 1];
};

struct RandActivityZhenBaoGeServerConfig
{
	RandActivityZhenBaoGeServerConfig() : seq(0), can_fetch_times(0), vip_limit(0) {}

	int seq;
	ItemConfigData reward_item;
	int can_fetch_times;
	int vip_limit;
};

struct RandActivityZhenBaoGeServerDayCfg
{
	RandActivityZhenBaoGeServerDayCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;

	RandActivityZhenBaoGeServerConfig cfg_list[RAND_ACTIVITY_ZHENBAOGE2_MAX_RETURN_REWARD_COUNT + 1];
};

struct RandActivityChargeRewardGoldConfig
{
	RandActivityChargeRewardGoldConfig() : type(0), gold_low_limit(0), gold_high_limit(0), reward_precent(0)
	{
		
	}

	int type;
	int gold_low_limit;
	int gold_high_limit;
	int reward_precent;
};

struct RandActivityMiJingXunBaoConfig
{
	RandActivityMiJingXunBaoConfig() : seq(0), is_rare(false), weight(0), auto_add_weight(0) {}

	int seq;
	ItemConfigData reward_item;
	bool is_rare;
	int weight;
	int auto_add_weight;
};

struct RandActivityMiJingXunBaoCfgList
{
	RandActivityMiJingXunBaoCfgList() : opengame_day(0) {}

	int opengame_day;
	RandActivityMiJingXunBaoConfig cfg_list[RAND_ACTIVITY_MIJINGXUNBAO_MAX_SEQ + 1];			// 秘境寻宝物品列表

	std::map<int, int> baodi_map;																// 保底seq对应保底次数 map
};

struct RandActivityMiJingXunBaoAddWeightConfig
{
	RandActivityMiJingXunBaoAddWeightConfig() : seq(0), add_weight(0) {}

	int seq;
	int add_weight;
};

struct RandActivityMiJingXunBaoAddWeightCfgList
{
	RandActivityMiJingXunBaoAddWeightCfgList() : opengame_day(0) {}

	int opengame_day;
	RandActivityMiJingXunBaoAddWeightConfig add_weight_cfg_list[RAND_ACTIVITY_MIJINGXUNBAO_AUTO_ADD_WEIGHT_CFG_COUNT];
};

struct RandActivityMiJingXunBaoRewardConfig
{
	RandActivityMiJingXunBaoRewardConfig() : index(0), choujiang_times(0) {}

	int index;
	int choujiang_times;
	ItemConfigData reward_item;
};

struct RandActivityMiJingXunBaoRewardDayCfg 
{
	RandActivityMiJingXunBaoRewardDayCfg() : opengame_day(0), cfg_count(0)
	{}

	int opengame_day;
	int cfg_count;
	RandActivityMiJingXunBaoRewardConfig cfg_list[RAND_ACTIVITY_MIJINGXUNBAO_REWARD_MAX_COUNT];
};

struct RandActivityJiSuChongZhanConfig
{
	RandActivityJiSuChongZhanConfig() : seq(0), charge_value(0)
	{

	}

	int seq;
	int charge_value;
	ItemConfigData reward_item;
};

struct RandActivityJiSuChongZhanCfg
{
	RandActivityJiSuChongZhanCfg() : opengame_day(0)
	{

	}

	RandActivityJiSuChongZhanConfig cfg_list[RAND_ACTIVITY_JISUCHONGZHAN_CFG_NUM];
	int opengame_day;
};

struct RandActivityMoneyTreeServerRewardConfig
{
	RandActivityMoneyTreeServerRewardConfig() : seq(0), server_rock_times(0), vip_limit(0) {}

	int seq;
	ItemConfigData reward_item;
	int server_rock_times;
	int vip_limit;
};

struct RandActivityMoneyTreeServerRewardCfgList
{
	RandActivityMoneyTreeServerRewardCfgList() : opengame_day(0) {}

	int opengame_day;
	RandActivityMoneyTreeServerRewardConfig server_reward_cfg_list[RA_MONEY_TREE_SERVER_REWARD_CFG_COUNT];  // 摇钱树全服物品列表
};

struct RandActivityDailyLoveConfig
{
	RandActivityDailyLoveConfig() : opengame_day(0), reward_gold_per(0)
	{
		
	}

	int opengame_day;
	int reward_gold_per;
};

struct RandActivityMoneyTreeRewardConfig
{
	RandActivityMoneyTreeRewardConfig() : seq(0), weight(0), prize_pool_percent(0), is_broadcast(false) {}

	int seq;
	ItemConfigData reward_item;
	int weight;
	int prize_pool_percent;
	bool is_broadcast;
};

struct RandActivityMoneyTreeRewardCfgList
{
	RandActivityMoneyTreeRewardCfgList() : opengame_day(0) {}

	int opengame_day;
	std::map<int, int> baodi_map;
	RandActivityMoneyTreeRewardConfig reward_cfg_list[RA_MONEY_TREE_REWARD_CFG_COUNT];		// 摇钱树抽奖物品列表
};

// 陛下请翻牌-奖励配置
struct RandActivityKingDrawRewardConfig										// 奖励配置
{
	RandActivityKingDrawRewardConfig() : seq(0), weight(0), auto_add_weight(0), is_rare(false) {}

	short seq;																// 奖励索引
	short weight;															// 奖励权重
	short auto_add_weight;													// 自增权重
	bool is_rare;															// 是否珍稀
	ItemConfigData reward_item;												// 奖励物品
};

// 陛下请翻牌-自增权重配置
struct RandActivitySelfWeightConfig
{
	RandActivitySelfWeightConfig() : seq(0), auto_add_weight(0) {}

	short seq;																// 自增项对应的索引
	short auto_add_weight;													// 自增权重
};

struct RandActivityKingDrawLevelStageConfig
{
	static const int KING_DRAW_REWARD_COUNT_PER_STAGE = 60;						// 一阶段最多的奖励数（配置的）

	RandActivityKingDrawLevelStageConfig() : reward_count(0), kingdraw_self_weigth_count(0) {}

	int reward_count;
	RandActivityKingDrawRewardConfig reward_list[KING_DRAW_REWARD_COUNT_PER_STAGE];

	int kingdraw_self_weigth_count;									// 陛下请翻牌，权重自增项的配置数
	RandActivitySelfWeightConfig kingdraw_self_weight_cfg_list[RA_KING_DRAW_MAX_SELF_WEIGTH_COUNT];			// 陛下请翻牌，权重自增项的配置信息
};

struct RandActivityKingDrawLevelConfig
{
	RandActivityKingDrawLevelConfig() : opengame_day(0) {}

	int opengame_day;
	std::map<int, int> baodi_map;

	RandActivityKingDrawLevelStageConfig level_cfg;
};

struct RandActivityKingDrawReturnRewardStageCfg
{
	RandActivityKingDrawReturnRewardStageCfg() : draw_times(0) {}

	int draw_times;
	ItemConfigData reward_item;
};

struct RandActivityKingDrawReturnRewardCfg
{
	static const int KING_DRAW_RETURN_REWARD_COUNT_PER_STAGE = 10;				// 一阶段最多的奖励数（配置的）

	RandActivityKingDrawReturnRewardCfg() : opengame_day(0), cfg_count(0) {}

	int opengame_day;
	int cfg_count;

	RandActivityKingDrawReturnRewardStageCfg cfg_list[KING_DRAW_RETURN_REWARD_COUNT_PER_STAGE];
};

struct RandActivityTotalCharge3Cfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chongzhi_num(0) {}

		int seq;															// 充值档次，自动生成，不是读配置

		int need_chongzhi_num;
		ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];				// 邮件发放奖励
	};

	static const int MAX_CHONGZHI_CFG_COUNT = 5;				// 同一个分段最大奖励配置数

	RandActivityTotalCharge3Cfg() : start_day(0), end_day(0), chongzhi_list_count(0) {}
	
	int start_day;
	int end_day;

	int chongzhi_list_count;
	ConfigItem chongzhi_list[MAX_CHONGZHI_CFG_COUNT];
};

struct RandActivityTotalCharge3Config
{
	RandActivityTotalCharge3Config() : opengame_day(0), total_cfg_count(0) {}
	
	int opengame_day;
	int total_cfg_count;

	RandActivityTotalCharge3Cfg total_charge_3_cfglist[RAND_ACTIVITY_TOTAL_CHARGE_3_CFG_COUNT];
};

struct RandActivityAnyMonsterDropConfig
{
	RandActivityAnyMonsterDropConfig () : add_attr_item_id(0), add_attr_rate(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0) {}

	ItemID add_attr_item_id;												// 加属性的物品ID		
	int add_attr_rate;														// 使用物品增加的基础属性倍数（以下是基础属性）

	int maxhp;			
	int gongji;													
	int fangyu;														
	int mingzhong;												
	int shanbi;													
};

// 累计充值4
struct RandActivityTotalCharge4Cfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chongzhi_num(0) {}

		int seq;															// 充值档次，自动生成，不是读配置

		int need_chongzhi_num;
		ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];				// 邮件发放奖励
	};

	static const int MAX_CHONGZHI_CFG_COUNT = 5;				// 同一个分段最大奖励配置数

	RandActivityTotalCharge4Cfg() : start_day(0), end_day(0), chongzhi_list_count(0) {}

	int start_day;
	int end_day;

	int chongzhi_list_count;
	ConfigItem chongzhi_list[MAX_CHONGZHI_CFG_COUNT];
};

struct RandActivityTotalCharge4Config
{
	RandActivityTotalCharge4Config() : opengame_day(0), total_charge_4_cfglist_count(0) {}

	int opengame_day;
	int total_charge_4_cfglist_count;
	
	RandActivityTotalCharge4Cfg total_charge_4_cfglist[RAND_ACTIVITY_TOTAL_CHARGE_4_CFG_COUNT];
};

// 挖矿-矿石信息配置
struct RandActivityMineInfoStageConfig
{
	RandActivityMineInfoStageConfig() : seq(0), need_gold(0), exchange_need_num(0), show_weight(0), show_need_refresh_times(0),
		show_certain_refresh_beishu(0), opengame_day(0), is_broadcast(false) {}

	int seq;

	int need_gold;							// 挖矿所需元宝
	int exchange_need_num;					// 兑换所需矿石数
	ItemConfigData exchange_item;			// 兑换的奖励
	int show_weight;						// 刷出的权重
	int show_need_refresh_times;			// 至少所需刷矿次数
	int show_certain_refresh_beishu;		// 必出刷矿倍数
	int opengame_day;
	bool is_broadcast;
};

// 挖矿-矿石信息配置
struct RandActivityMineInfoConfig
{
	static const int RA_MINE_INFO_STAGE_LIST_MAX_LEN = 12;
	RandActivityMineInfoConfig() : opengame_day(0), stage_list_count(0) {}

	int opengame_day;
	int stage_list_count;
	std::map<int, int> baodi_map;

	RandActivityMineInfoStageConfig stage_list[RA_MINE_INFO_STAGE_LIST_MAX_LEN];
};


// 挖矿-全服礼包配置
struct RandActivityMineServerRewardStageConfig
{
	RandActivityMineServerRewardStageConfig() : seq(0), total_refresh_times(0), vip_limit(0) {}

	int seq;

	int total_refresh_times;				// 所需全服刷矿次数
	ItemConfigData reward_item;
	int vip_limit;
};

// 挖矿-全服礼包配置
struct RandActivityMineServerRewardConfig
{
	static const int RA_MINE_REWARD_STAGE_LIST_MAX_LEN = 10;

	RandActivityMineServerRewardConfig() : opengame_day(0), stage_list_count(0) {}

	int opengame_day;
	int stage_list_count;
	RandActivityMineServerRewardStageConfig stage_list[RA_MINE_REWARD_STAGE_LIST_MAX_LEN];
};

// 顶刮刮-奖励配置
struct RandActivityGuaGuaConfig
{
	RandActivityGuaGuaConfig() : opengame_day(0), seq(0), weight(0), is_special(0), baodi(0) {}

	bool operator<(const RandActivityGuaGuaConfig &rhs) const
	{
		return opengame_day < rhs.opengame_day;
	}

	int opengame_day;
	int seq;						// 奖励索引
	int weight;
	int is_special;					// 是否特别奖								
	ItemConfigData reward_item;		// 奖励物品列表

	int baodi;
};

// 顶刮刮 - 累计配置
struct RandActivityGuaGuaAccConfig
{
	RandActivityGuaGuaAccConfig() : opengame_day(0), index(0), acc_count(0) {}

	int opengame_day;															// 开服天数	
	int index;																	// 奖励索引
	int acc_count;																// 累加次数
	ItemConfigData reward_item;													// 奖励物品
};

// 天命卜卦-奖池配置
struct RandActivityTianMingDivinationRewardConfig
{
	RandActivityTianMingDivinationRewardConfig() : seq(0), weight(0), opengame_day(0), can_add_lot(false){}

	int seq;
	ItemConfigData reward_item;
	int weight;
	int opengame_day;
	bool can_add_lot;

};

struct RandActivityTianMingDivinationBaodiConfig
{
	RandActivityTianMingDivinationBaodiConfig() : opengame_day(0) {}

	int opengame_day;
	std::map<int, int> baodi_map;
};

// 天命卜卦-元宝消耗
struct RandActivityTianMingDivinationGoldConsumeConfig
{
	RandActivityTianMingDivinationGoldConsumeConfig() : lot_add_times(-1), add_consume_gold(-1), chou_consume_gold(0) {}

	int lot_add_times;
	int add_consume_gold;
	int chou_consume_gold;

};

// 翻翻转-物品信息
struct RandActivityFanFanItemInfo
{
	RandActivityFanFanItemInfo() : seq(0), weight(0), is_broadcast(false) {}

	int seq;
	ItemConfigData reward_item;
	int weight;
	bool is_broadcast;
};

struct RandActivityFanFanItemDayCfg
{
	RandActivityFanFanItemDayCfg() : opengame_day(0), cfg_count(0)
	{}

	int opengame_day;
	int cfg_count;

	RandActivityFanFanItemInfo cfg_list[RA_FANFAN_MAX_ITEM_COUNT];
};

// 翻翻转-字组信息
struct RandActivityFanFanWordInfo
{
	RandActivityFanFanWordInfo() : seq(0), weight(0), floor_refresh_times(0) {}

	int seq;
	int weight;
	int floor_refresh_times;			// 保底刷新次数
	ItemConfigData exchange_item;
};

struct RandActivityFanFanWordDayCfg
{
	RandActivityFanFanWordDayCfg() : opengame_day(0), cfg_count(0)
	{}

	int opengame_day;
	int cfg_count;
	std::map<int, int> baodi_map;

	RandActivityFanFanWordInfo cfg_list[RA_FANFAN_MAX_WORD_COUNT];
};

//翻翻转累抽奖励
struct RandActivityFanFanBaodiConfig
{
	RandActivityFanFanBaodiConfig() : index(-1), choujiang_times(0) {}

	int index;
	int choujiang_times;
	ItemConfigData reward_item;
};

struct RandActivityFanFanBaodiDayConfig
{
	RandActivityFanFanBaodiDayConfig() : opengame_day(0), cfg_count(0)
	{}

	int opengame_day;
	int cfg_count;

	RandActivityFanFanBaodiConfig cfg_list[RA_FANFAN_BAODI_REWARD_CFG_COUNT];
};

// 连续充值、连充特惠初、连充特惠高-奖励配置
struct RandActivityContinueChongzhiRewardConfig
{
	RandActivityContinueChongzhiRewardConfig() : seq(0), open_server_day(0), need_chongzhi(0), lei_chong_day(0){}

	int seq;
	int open_server_day;
	int need_chongzhi;
	int lei_chong_day;
	ItemConfigData reward_item;
};

// 连续消费-其他配置
struct RandActivityContinueConsumeOtherDayCfg
{
	RandActivityContinueConsumeOtherDayCfg() : opengame_day(0), cfg_count(0), continue_consume_fetch_extra_reward_need_days(0){}

	int opengame_day;
	int cfg_count;

	int continue_consume_fetch_extra_reward_need_days;
	ItemConfigData continue_consume_extra_reward;
};

// 连续消费-奖励配置
struct RandActivityContinueConsumeRewardConfig
{
	RandActivityContinueConsumeRewardConfig() : need_consume_gold(0) {}

	unsigned int need_consume_gold;
	ItemConfigData reward_item;
};

struct RandActivityContinueConsumeRewardDayCfg
{
	RandActivityContinueConsumeRewardDayCfg() : opengame_day(0), cfg_count(0) {}

	int opengame_day;
	int cfg_count;

	RandActivityContinueConsumeRewardConfig cfg_list[RA_CONTINUE_CONSUME_MAX_DAY_INDEX + 1];
};

// 军歌嘹亮--活跃度兑换配置
struct RandActivityArmyDayExchangeFlagConfig 
{
	RandActivityArmyDayExchangeFlagConfig() : seq(0), need_active_degree(0), reward_flag_num(0)
	{

	}

	int seq;
	int need_active_degree;
	int reward_flag_num;
};

//军歌嘹亮--旗帜兑换配置
struct RandActivityArmyDayExchangeItemConfig 
{
	RandActivityArmyDayExchangeItemConfig() : side_type(INVALID_ARMY_SIDE), need_flags(0)
	{

	}

	int side_type;
	int need_flags;
	ItemConfigData reward_item;
};

// 循环充值-奖励配置
struct RandActivityCirculationChongzhiStageRewardConfig
{
	RandActivityCirculationChongzhiStageRewardConfig() : seq(0), need_chongzhi_gold(0) {}

	int seq;
	unsigned int need_chongzhi_gold;
	ItemConfigData reward_item;
};

// 循环充值-奖励配置
struct RandActivityCirculationChongzhiRewardConfig
{
	RandActivityCirculationChongzhiRewardConfig() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;

	RandActivityCirculationChongzhiStageRewardConfig cfg_list[RA_CIRCULATION_CHONGZHI_MAX_REWARD_COUNT];
};

// 至尊幸运抽奖消耗
struct RandActivityExtremeLuckyDrawConsumeConfig
{
	RandActivityExtremeLuckyDrawConsumeConfig() : draw_times(0), consume_gold(0)
	{
	
	}

	int draw_times;
	int consume_gold;
};

// 至尊幸运抽奖—奖励配置
struct RandActivityExtremeLuckyDrawRewardConfig
{
	RandActivityExtremeLuckyDrawRewardConfig() : seq(0), min_flush_times(0), weight(0), is_rare(false)
	{
		
	}

	int seq;
	int min_flush_times;
	int weight;
	bool is_rare;
	ItemConfigData reward_item;
};

struct RandActivityExtremeLuckyRewardCfg
{
	RandActivityExtremeLuckyRewardCfg() : opengame_day(0)
	{
		
	}

	int opengame_day;
	std::map<int, int> baodi_map;
	RandActivityExtremeLuckyDrawRewardConfig reward_list[RA_EXTREME_LUCKY_DRAW_REWARD_CFG_COUNT];
};

struct RandActivityExtremeLuckyReturnRewardStageCfg
{
	RandActivityExtremeLuckyReturnRewardStageCfg() : draw_times(0)
	{}

	int draw_times;
	ItemConfigData reward_item;
};

struct RandActivityExtremeLuckyReturnRewardCfg
{
	RandActivityExtremeLuckyReturnRewardCfg() : opengame_day(0), cfg_count(0)
	{}

	int opengame_day;
	int cfg_count;

	RandActivityExtremeLuckyReturnRewardStageCfg stage_cfg_list[RA_EXTREME_LUCKY_RETURN_REWARD_ONCE_COUNT];
};

struct RandActivityNationalDayConfig
{
	RandActivityNationalDayConfig() : seq(0), consume_count(0)
	{
		
	}

	int seq;
	int consume_count;

	ItemConfigData consume_item_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	ItemConfigData reward_item;
};

// 步步高升配置
struct RandActivityPromotingPositionConfig
{
	RandActivityPromotingPositionConfig() : seq(0), reward_type(-1), reward_gold_rate(0), free_play_weight(0), gold_play_weight(0), extra_time_play_weight(0), item_play_weight(0),
		opengame_day(0), is_rare(false), is_broadcast(false) {}

	int seq;
	int reward_type;
	ItemConfigData reward_item;
	int reward_gold_rate;
	int free_play_weight;
	int gold_play_weight;
	int extra_time_play_weight;
	int item_play_weight;
	int opengame_day;
	bool is_rare;
	bool is_broadcast;
};

struct RandActivityPromotingPositionBaodiCfg
{
	int opengame_day;
	std::map<int, int> baodi_map;
};

struct RandActivityPromotingPositionRewardCfg
{
	RandActivityPromotingPositionRewardCfg() : play_times(0), vip_limit(0), opengame_day(0)
	{}

	int play_times;
	int vip_limit;
	int opengame_day;

	ItemConfigData reward_item;
};

// 黑市拍卖配置
struct RandActivityBlackMarketItemCfg
{
	struct ItemConfig
	{
		ItemConfig() : seq(0), init_gold(0), min_add_gold(0) {}

		int seq;
		ItemConfigData item;
		int init_gold;
		int min_add_gold;
	};

	RandActivityBlackMarketItemCfg() : day(0), max_item_count(0) {}

	int day;

	int max_item_count;
	ItemConfig item_cfg_list[RA_BLACK_MARKET_MAX_ITEM_COUNT];
};

struct RandActivityBlackMarketConfig
{
	RandActivityBlackMarketConfig () : opengame_day(0), black_market_max_day_count(0)
	{
		
	}

	int opengame_day;
	int black_market_max_day_count;

	RandActivityBlackMarketItemCfg  black_market_cfg_list[RA_BLACK_MARKET_MAX_DAY_COUNT];	
};

struct RandActivityTreasuresMallBuyConfig
{
	RandActivityTreasuresMallBuyConfig() : opengame_day(0), item_cfg_count(0)
	{

	}

	struct BuyItemConfig
	{
		
		BuyItemConfig() : index(0), cost_gold(0), get_score(0)
		{
			
		}

		int index;
		int cost_gold;
		int get_score;
		ItemConfigData reward_item;
	};
	
	int opengame_day;
	int item_cfg_count;

	BuyItemConfig item_list[RA_TREASURES_MALL_MAX_BUY_ITEM_COUNT];
};

struct RandActivityTreasuresMallExchangeConfig
{
	RandActivityTreasuresMallExchangeConfig() : opengame_day(0), exchange_cfg_count(0)
	{
		
	}

	struct ExchangeItemConfig
	{
		ExchangeItemConfig() : index(0), need_score(0)
		{
			
		}

		int index;
		int need_score;
		ItemConfigData reward_item;
	};

	int opengame_day;
	int exchange_cfg_count;

	ExchangeItemConfig exchange_item_cfg_list[RA_TREASURES_MALL_MAX_EXCHANGE_ITEM_COUNT];
};

struct RandActivityOpenServerRewardItemConfig
{
	RandActivityOpenServerRewardItemConfig() : seq(0), cond1(0), cond2(0), cond3(0),reward_item_count(0) {}
	int seq;
	int cond1;
	int cond2;
	int cond3;
	int reward_item_count;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct RandActivityOpenServerRewardConfig
{
	RandActivityOpenServerRewardConfig() : rand_activity_type(0) {}

	struct RewardDayConfig
	{
		RewardDayConfig() : opengame_day(0) {}

		int opengame_day;
		RandActivityOpenServerRewardItemConfig item_list[RAND_ACTIVITY_OPEN_SERVER_REWARD_COUNT_MAX];
	};

	int rand_activity_type;
	RewardDayConfig reward_day_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
};

struct RandActivityNewCornucopiaConfig
{
	RandActivityNewCornucopiaConfig() {}

	struct ConfigItem
	{
		ConfigItem() : task_value(0), add_percent(0) {}
		short task_value;
		short add_percent;
	};

	ConfigItem item_list[RA_NEW_CORNUCOPIA_TASK_TYPE_MAX];
};

struct RandActivityNewCornucopiaTotalConfig
{
	RandActivityNewCornucopiaTotalConfig() : seq(0), cornucopia_value(0) {}

	int seq;
	int cornucopia_value;
	ItemConfigData reward_item;
};

// 集字活动
struct RandActivityItemCollectionRewardCfg
{
	static const int MAX_COLLECTION_STUFF_COUNT = 4;

	struct ConfigItem
	{
		ConfigItem() : seq(0), stuff_count(0), exchange_times_limit(0) {}

		int seq;

		int stuff_count;
		ItemConfigData stuff_id_list[MAX_COLLECTION_STUFF_COUNT];

		ItemConfigData reward_item;

		int exchange_times_limit;
	};

	RandActivityItemCollectionRewardCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_ITEM_COLLECTION_REWARD_MAX_COUNT];
};

// 经验炼制
struct RandActivityExpRefineRewardCfg
{
	RandActivityExpRefineRewardCfg() : seq(0), consume_gold(0), reward_exp(0), vip_level_limit(0) {}

	int seq;
	int consume_gold;
	long long reward_exp;
	int vip_level_limit;
};

// 经验炼制分段配置
struct RandActivityExpRefineRewardStageCfg
{
	RandActivityExpRefineRewardStageCfg() : openserver_day(0) {}

	int openserver_day;

	RandActivityExpRefineRewardCfg exp_refine_cfg_list[RAND_ACTIVITY_TYPE_EXP_REFINE_DAY_COUNT][RAND_ACTIVITY_EXP_REFINE_REWARD_MAX_COUNT];
};

// 红包好礼
struct RandActivityRedEnvelopeGiftCfg
{
	RandActivityRedEnvelopeGiftCfg() : percent(0){}
	int percent;
};

// 我们结婚吧
struct RandActivityMarryMeCfg
{
	RandActivityMarryMeCfg()
	{}

	ItemConfigData reward_item;
};


// 金猪召唤
struct RandActivityGoldenPigOtherCfg
{
	RandActivityGoldenPigOtherCfg() : gold_consume(0), scene_id(0), per_hp_reward(0)
	{}

	enum GOLDEN_PIG_SUMMON_TYPE
	{
		GOLDEN_PIG_SUMMON_TYPE_JUNIOR = 0,
		GOLDEN_PIG_SUMMON_TYPE_MEDIUM,
		GOLDEN_PIG_SUMMON_TYPE_SENIOR,

		GOLDEN_PIG_SUMMON_TYPE_MAX_COUNT,
	};

	struct RandActivityGoldenPigSummonCfg
	{
		RandActivityGoldenPigSummonCfg() : summon_consume(0), summon_pos(0, 0)
		{}

		int summon_consume;
		Posi summon_pos;
	};

	int gold_consume;
	int scene_id;
	int per_hp_reward;

	RandActivityGoldenPigSummonCfg summon_cfg_list[GOLDEN_PIG_SUMMON_TYPE_MAX_COUNT];
};

//开服投资
struct RandActivityOpenServerInvestOtherCfg
{
	RandActivityOpenServerInvestOtherCfg() : consume(0), invest_limit_time(0), active_reward_limit(0)
	{}

	enum INVEST_TYPE
	{
		INVEST_TYPE_BOSS = 0,
		INVEST_TYPE_ACTIVE,
		INVEST_TPYE_BIPIN,

		MAX_INVEST_TYPE,
	};

	int consume;
	int invest_limit_time;
	int active_reward_limit;

	ItemConfigData reward_item;
};

struct RandActivityOpenServerInvestRewardCfg
{
	RandActivityOpenServerInvestRewardCfg() : param(0)
	{}

	int param;

	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct RandActivityGoldenPigRewardCfg
{
	RandActivityGoldenPigRewardCfg() : opengame_day(0), monster_id(0), joiner_reward_flag(0)
	{}

	enum GOLDEN_PIG_REWARD_TYPE
	{
		GOLDEN_PIG_REWARD_TYPE_SUMMON = 0,
		GOLDEN_PIG_REWARD_TYPE_JOINER,
		GOLDEN_PIG_REWARD_TYPE_KILLER,

		GOLDEN_PIG_REWARD_TYPE_MAX_COUNT,
	};

	int opengame_day;
	int	monster_id;
	int joiner_reward_flag;
		
	ItemConfigData reward_list[GOLDEN_PIG_REWARD_TYPE_MAX_COUNT];
};

// 单返豪礼
struct RandActivitySingleChongZhiRewardCfg
{
	struct ItemConfig
	{
		ItemConfig() : seq(0), need_gold(0), reward_gold(0) {}

		int seq;
		int need_gold;
		int reward_gold;
		ItemConfigData reward_item;
	};

	RandActivitySingleChongZhiRewardCfg() : seq(0)
	{
	}

	int seq;
	ItemConfig item_cfg_list[RAND_ACTIVITY_SINGLE_CHONGZHI_MAX_CFG];
};

// 聚划算
struct RandActivityXianyuanTreasConfig
{
	RandActivityXianyuanTreasConfig() : seq(0), max_reward_day(0), consume_gold(0) {}

	int seq;
	ItemConfigData reward_item;
	int max_reward_day;
	int consume_gold;
};

// 限时秒杀-抢购阶段配置
struct RandActivityRushBuyingPhaseConfig
{
	struct SaleItemConfig
	{
		SaleItemConfig() : index(0), sale_price(0), original_price(0), server_buy_times_limit(0), role_buy_times_limit(0) {}

		int index;
		ItemConfigData sale_item;
		int sale_price;
		int original_price;
		int server_buy_times_limit;
		int role_buy_times_limit;
	};

	RandActivityRushBuyingPhaseConfig() : seq(0), buying_begin_time(0), sale_items_count(0) {}

	int seq;
	int buying_begin_time;		// 抢购开始时间（小时）

	int sale_items_count;		// 此阶段可抢购物品数
	SaleItemConfig sale_item_cfg_list[RA_RUSH_BUYING_SALES_ITEMS_COUNT];
};

struct RandActivityRushBuyingPhaseDayConfig
{
	RandActivityRushBuyingPhaseDayConfig() : opengame_day(0), cfg_count(0) {}

	int opengame_day;
	int cfg_count;
	RandActivityRushBuyingPhaseConfig cfg_list[RA_RUSH_BUYING_PHASES_COUNT];
};

// 地图寻宝
struct RandActivityMapHuntCityConfig
{
	RandActivityMapHuntCityConfig() : opengame_day(0), city_count(0)
	{

	}

	struct CityCfg
	{
		CityCfg() : city_id(0), weight(0), is_broadcast(false) {}

		int city_id;
		int weight;
		ItemConfigData base_reward_item;
		bool is_broadcast;
	};


	int opengame_day;
	int city_count;
	std::map<int, int> baodi_map;

	CityCfg city_cfg_list[MAX_RA_MAP_HUNT_CITY_COUNT];
};

struct RandActivityMapHuntRouteConfig
{
	RandActivityMapHuntRouteConfig() : opengame_day(0), route_count(0)
	{

	}

	struct RouteCfg
	{
		RouteCfg() : route_index(0)
		{
			memset(city_list, 0, sizeof(city_list));
		}

		int route_index;
		int city_list[MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE];
		ItemConfigData reward_item;
	};

	int opengame_day;
	int route_count;

	RouteCfg route_cfg_list[MAX_RA_MAP_HUNT_ROUTE_COUNT];
};

struct RandActivityMapHuntServerRewardConfig
{
	RandActivityMapHuntServerRewardConfig() : opengame_day(0), server_reward_cout(0)
	{

	}

	struct RewardCfg
	{
		RewardCfg() : index(0), need_flush_count(0) {}

		int index;
		int need_flush_count;
		ItemConfigData reward_item;
	};

	int opengame_day;
	int server_reward_cout;

	RewardCfg server_reward_cfg_list[MAX_RA_MAP_HUNT_SERVER_REWARD_COUNT];
};

struct RandActivityLightTowerExploreCfg
{
	RandActivityLightTowerExploreCfg() : layer(0), layer_total_weight(0)
	{

	}

	struct LayerConfig
	{
		LayerConfig() : index(0), reward_type(LIGHT_TOWER_EXPLORE_REWAED_TYPE_INVALID), weight(0), goto_layer(0), is_broadcast(false)
		{

		}

		int index;
		int reward_type;
		int weight;
		ItemConfigData reward_item;
		int goto_layer;
		bool is_broadcast;
	};

	int layer;
	int layer_total_weight;

	LayerConfig reward_list[RA_LIGHT_TOWER_EXPLORE_MAX_PER_LAYER_REWAED_COUNT];
};

struct RandActivityLightTowerExploreConfig
{
	RandActivityLightTowerExploreConfig() : opengame_day(0)
	{

	}

	int opengame_day;

	RandActivityLightTowerExploreCfg layer_reward_list[RA_LIGHT_TOWER_EXPLORE_MAX_LAYER];
};

struct RandActivityLightTowerExploreExternCfg
{
	RandActivityLightTowerExploreExternCfg() : layer(0)
	{

	}

	int layer;
	ItemConfigData reward_item;
};

//灯塔寻宝
struct RandActivityLightTowerExploreExternConfig
{
	RandActivityLightTowerExploreExternConfig() : opengame_day(0)
	{

	}

	int opengame_day;

	RandActivityLightTowerExploreExternCfg layer_extern_reward_list[RA_LIGHT_TOWER_EXPLORE_MAX_LAYER];
};

struct RandActivityLightTowerExploreReturnCfg
{
	RandActivityLightTowerExploreReturnCfg() : index(0), need_count(0)
	{

	}

	int index;
	int need_count;
	ItemConfigData reward_item;
};

struct RandActivityLightTowerExploreServerConfig
{
	RandActivityLightTowerExploreServerConfig() : opengame_day(0)
	{

	}

	int opengame_day;

	RandActivityLightTowerExploreReturnCfg server_reward_list[RA_LIGHT_TOWER_EXPLORE_MAX_SERVER_REWARD_COUNT];
};

struct RandActivityNewTotalChargeRewardConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 32;
	UNSTD_STATIC_CHECK(CONFIG_ITEM_MAX_COUNT <= 32);

	const static int REWARD_ITEM_MAX_COUNT = 4;

	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chongzhi(0), item_count(0) {}

		int seq;
		int need_chongzhi;

		int item_count;
		ItemConfigData item_list[REWARD_ITEM_MAX_COUNT];
	};

	RandActivityNewTotalChargeRewardConfig() : opengame_day(0), cfg_count(0) {}

	int opengame_day;
	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

struct RandActivityMagicShopConfig
{
	enum RA_MAGIC_SHOP_BUY_TYPE
	{
		RA_MAGIC_SHOP_BUY_TYPE_FETCH,
		RA_MAGIC_SHOP_BUY_TYPE_BUY,

		RA_MAGIC_SHOP_BUY_TYPE_MAX,
	};

	RandActivityMagicShopConfig() : opengame_day(0), activity_day(0), type(0), index(0), need_gold(0) {}

	int opengame_day;
	int activity_day;
	int type;
	int index;
	int need_gold;
	ItemConfigData reward_item;
};

struct LimitTimeRebateItem
{
	LimitTimeRebateItem() : chongzhi_cout(0), need_day(0) {}

	int chongzhi_cout;
	int need_day;
	ItemConfigData reward_item;
};

struct RandActivityLimitTimeRebateCfg
{
	RandActivityLimitTimeRebateCfg() : opengame_day(0), cfg_count(0) { }

	int opengame_day;
	int cfg_count;
	LimitTimeRebateItem cfg_list[RA_LIMIT_TIME_REBATE_MAX_CFG_COUNT];
};

struct RandActivityLimitTimeGiftCfg
{
	struct SubItemCfg
	{
		SubItemCfg() : seq(0), limit_time(0), limit_vip_level(0), need_chongzhi_num(0), gift_value(0), item_count(0){}

		int seq;
		int limit_time;
		int limit_vip_level;
		int need_chongzhi_num;
		int gift_value;
		int item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	RandActivityLimitTimeGiftCfg() : opengame_day(0), sub_item_cfg_count(0) {}

	int opengame_day;
	int sub_item_cfg_count;
	SubItemCfg sub_item_cfg_list[RAND_ACTIVITY_LIMIT_TIME_GIFT_MAX_SEQ + 1];
};

struct RandActivityLimitTimeLuxuryGiftBagCfg
{
	struct SubItemCfg
	{
		SubItemCfg() : seq(0), limit_time(0), limit_vip_level(0), gift_value(0), item_count(0), need_gold(0) {}

		int seq;
		int limit_time;
		int limit_vip_level;
		int gift_value;
		int item_count;
		int need_gold;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	RandActivityLimitTimeLuxuryGiftBagCfg() : opengame_day(0), sub_item_cfg_count(0) {}

	int opengame_day;
	int sub_item_cfg_count;
	SubItemCfg sub_item_cfg_list[RAND_ACTIVITY_LIMIT_TIME_GIFT_MAX_SEQ + 1];
};

struct RandActivityUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_grade(0) {}

		int seq;
		int need_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ];
};

struct RandActivityCirculationChongzhiSecondRewardCfg
{
	RandActivityCirculationChongzhiSecondRewardCfg() : level(0)
	{}

	int level;

	ItemConfigData reward_item;
};

// 随机活动 - 疯狂摇钱树
struct RandActivityShakeMoneyConfig
{
	RandActivityShakeMoneyConfig() : seq(0), section_start(0), section_end(0),chongzhi_return(0), return_max(0)
	{
	}

	int seq;
	int section_start;			// 开启时间
	int section_end;			// 结束时间
	int chongzhi_return;		//充值返比
	int return_max;				//返比上限
};


// 腰饰进阶
struct RandActivityYaoShiUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_yaoshi_grade(0) {}

		int seq;
		int need_yaoshi_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityYaoShiUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_YAOSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

// 头饰进阶
struct RandActivityTouShiUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_toushi_grade(0) {}

		int seq;
		int need_toushi_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityTouShiUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_TOUSHI_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

// 麒麟臂
struct RandActivityQiLinBiUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_qilinbi_grade(0) {}

		int seq;
		int need_qilinbi_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityQiLinBiUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_QILINBI_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityConsumeRewardStageCfg
{
	RandActivityConsumeRewardStageCfg() : activity_day(0), limit_vip_level(0), consume_gold(0)
	{}

	bool operator<(const RandActivityConsumeRewardStageCfg &rhs) const
	{
		return activity_day < rhs.activity_day;
	}

	int activity_day;
	int limit_vip_level;
	int consume_gold;

	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct RandActivityConsumeRewardCfg
{
	RandActivityConsumeRewardCfg() : openserver_day(0)
	{}

	int openserver_day;
	std::vector<RandActivityConsumeRewardStageCfg> stage_cfg_vec;
};

struct RandActivityRmbBuyChestShopOpenDayCfg
{
	struct RmbRewardCfg
	{
		RmbRewardCfg() : index(0), count_limit(0), rmb_num(0)
		{
		}

		short index;
		short count_limit;
		int rmb_num;
		ItemConfigData reward_item;
	};

	RandActivityRmbBuyChestShopOpenDayCfg() : opengame_day(0)
	{
	}

	int opengame_day;
	std::vector<RmbRewardCfg> reward_list;
};

struct RandActivityChongzhiCrazyRebateConfig
{
	RandActivityChongzhiCrazyRebateConfig() : gold_low_limit(0), gold_high_limit(0), reward_precent(0)
	{

	}

	int gold_low_limit;
	int gold_high_limit;
	int reward_precent;
};

struct RandActivityChongzhiCrazyRebateStageConfig
{
	RandActivityChongzhiCrazyRebateStageConfig() : opengame_day(0)
	{}

	int opengame_day;
	std::vector<RandActivityChongzhiCrazyRebateConfig> cfg_vec;
};

struct BuyOneGetOneFreeItemCfg
{
	BuyOneGetOneFreeItemCfg() : price_gold(0) { }

	int price_gold;
	ItemConfigData buy_item;
	ItemConfigData free_reward_item;
};

struct RandActivityBuyOneGetOneFreeConfig
{
	RandActivityBuyOneGetOneFreeConfig() : opengame_day(0), item_count(0) { }

	int opengame_day;
	int item_count;
	BuyOneGetOneFreeItemCfg item_list[RAND_ACTIVITY_BUY_ONE_GET_ONE_FREE_ITEM_MAX_COUNT];
};

// 消费换大礼-兑换物品配置
struct RandActivityConsumeForGiftItemConfig
{
	RandActivityConsumeForGiftItemConfig() : opengame_day(0), point_per_gold(0), seq(0), need_points(0), double_points_need_ex_times(0) {}

	int opengame_day;
	int point_per_gold;
	int seq;
	ItemConfigData exchange_item;
	int need_points;
	int double_points_need_ex_times;
};

// 面具
struct RandActivityMaskUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_mask_grade(0) {}

		int seq;
		int need_mask_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityMaskUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_MASK_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

// 仙宝
struct RandActivityXianBaoUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_xianbao_grade(0) {}

		int seq;
		int need_xianbao_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityXianBaoUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_XIANBAO_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

// 灵珠
struct RandActivityLingZhuUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_lingzhu_grade(0) {}

		int seq;
		int need_lingzhu_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityLingZhuUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_LINGZHU_UPGRADE_REWARD_CONFIG_MAX_COUNT];
};

// 消费好礼
struct RandActivityExpenseNiceGiftCfg
{
	RandActivityExpenseNiceGiftCfg() : seq(0), ratio(0), num_type(0) { }

	int seq;
	int ratio;
	int num_type;
	ItemConfigData reward_item;
};

struct RandActivityExpenseNiceGiftNumCfg
{
	struct ExpenseNiceGiftNumCfg
	{
		ExpenseNiceGiftNumCfg() :decade(0), decade_per(0), units_digit(0), units_digit_per(0) { }

		int decade;
		int decade_per;
		int units_digit;
		int units_digit_per;
	};

	int num_type;
	ExpenseNiceGiftNumCfg expense_nice_gift_num_cfg[RAND_ACITIVTY_EXPENSE_NICE_GIFT_NUM_TYPE_CONFIG_MAX_COUNT];
};

struct RandActivityExpenseNiceGiftGrandTotal
{
	RandActivityExpenseNiceGiftGrandTotal() : seq(0), need_consume_gold(0) {}

	int seq;
	int need_consume_gold;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

// 累计充值5 
struct RandActivityTotalCharge5Cfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_chongzhi_num(0) {}

		int seq;															// 充值档次，自动生成，不是读配置

		int need_chongzhi_num;
		ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];				// 邮件发放奖励
	};

	static const int MAX_CHONGZHI_CFG_COUNT = 5;				// 同一个分段最大奖励配置数

	RandActivityTotalCharge5Cfg() : start_day(0), end_day(0), chongzhi_list_count(0) {}

	int start_day;
	int end_day;

	int chongzhi_list_count;
	ConfigItem chongzhi_list[MAX_CHONGZHI_CFG_COUNT];
};

struct RandActivityTotalCharge5Config
{
	RandActivityTotalCharge5Config() : opengame_day(0), total_charge_5_cfglist_count(0) {}

	int opengame_day;
	int total_charge_5_cfglist_count;

	RandActivityTotalCharge5Cfg total_charge_5_cfglist[RAND_ACTIVITY_TOTAL_CHARGE_5_CFG_COUNT];
};

// 集月饼活动
struct RandActivityItemCollectionSecondRewardCfg
{
	static const int MAX_COLLECTION_STUFF_COUNT = 4;

	struct ConfigItem
	{
		ConfigItem() : seq(0), stuff_count(0), exchange_times_limit(0) {}

		int seq;

		int stuff_count;
		ItemConfigData stuff_id_list[MAX_COLLECTION_STUFF_COUNT];

		ItemConfigData reward_item;

		int exchange_times_limit;
	};

	RandActivityItemCollectionSecondRewardCfg() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_ITEM_COLLECTION_SECOND_REWARD_MAX_COUNT];
};

// 灵宠进阶
struct RandActivityLingChongUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_grade(0) {}

		int seq;
		int need_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityLingChongUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ];
};

// 灵弓进阶
struct RandActivityLingGongUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_grade(0) {}

		int seq;
		int need_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityLingGongUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ];
};

// 灵骑进阶
struct RandActivityLingQiUpgradeCfg
{
	struct ConfigItem
	{
		ConfigItem() : seq(0), need_grade(0) {}

		int seq;
		int need_grade;
		ItemConfigData reward_item;
		ItemConfigData rare_reward_item;
	};

	RandActivityLingQiUpgradeCfg() : openserver_day(0), cfg_count(0) {}

	int openserver_day;
	int cfg_count;
	ConfigItem cfg_list[RAND_ACTIVITY_UPGRADE_REWARD_CFG_MAX_SEQ];
};

// 线下单笔充值
struct RandActivityOfflineSingleChargeCfg
{
	enum REWARD_TYPE
	{
		REWARD_TYPE_ONCE_GIFT,						// 充值一次就有一个奖励
		REWARD_TYPE_MAX_GIFT,						// 只拿最高充值档位的奖励
		REWARD_TYPE_MAX,
	};

	struct ConfigItem
	{
		ConfigItem() : reward_type(0), seq(0), charge_value(0), reward_limit(0) {}

		int reward_type;
		int seq;														// 索引
		int charge_value;												// 单笔充值额度
		int reward_limit;												// 奖励次数
		ItemConfigData reward_item;										// 奖励物品
	};

	RandActivityOfflineSingleChargeCfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_SINGLE_CHARGE_CONFIG_MAX_COUNT];
};

// 线下累计充值
struct RandActivityOfflineTotalChargeCfg
{
	enum REWARD_TYPE
	{
		REWARD_TYPE_ONCE_GIFT,						// 充值一次就有一个奖励
		REWARD_TYPE_MAX_GIFT,						// 只拿最高充值档位的奖励
		REWARD_TYPE_MAX,
	};

	struct ConfigItem
	{
		ConfigItem() : seq(0), reward_type(0), need_chongzhi_num(0) {}

		int seq;															// 充值档次，自动生成，不是读配置

		int reward_type;
		int need_chongzhi_num;
		ItemConfigData reward_item[MAX_ATTACHMENT_ITEM_NUM];				// 邮件发放奖励
	};

	static const int MAX_CHONGZHI_CFG_COUNT = 10;				// 同一个分段最大奖励配置数

	RandActivityOfflineTotalChargeCfg() : opengame_day(0), chongzhi_list_count(0) {}

	int opengame_day;
	int chongzhi_list_count;
	ConfigItem chongzhi_list[MAX_CHONGZHI_CFG_COUNT];
};

// 消费好礼2
struct RandActivityExpenseNiceGift2LotteryDrawCfg
{
	RandActivityExpenseNiceGift2LotteryDrawCfg() : opengame_day(0) { }

	struct RewardCfg
	{
		RewardCfg() : seq(0), weight(0), num_type(0) {}

		int seq;
		int weight;
		int num_type;
		ItemConfigData reward_item;
	};

	struct ActivityDayCfg
	{
		ActivityDayCfg() : activity_day(0), reward_cfg_max_seq(0), total_weight(0) {}

		int activity_day;
		int reward_cfg_max_seq;
		int total_weight;
		RewardCfg reward_cfg_list[RAND_ACTIVITY_EXPENSE_NICE_GIFT_LOTTERY_DRAW_CFG_MAX_COUNT + 1];
	};

	int opengame_day;
	ActivityDayCfg activity_day_cfg_list[MAX_RAND_ACTIVITY_OPEN_DAY_NUM + 1];
};

struct RandActivityExpenseNiceGift2NumCfg
{
	RandActivityExpenseNiceGift2NumCfg() : opengame_day(0) {}

	struct NumCfg
	{
		NumCfg() :decade(0), decade_weight(0), units_digit(0), units_digit_weight(0) { }

		int decade;					// 十位数
		int decade_weight;			// 十位数权重
		int units_digit;			// 个位数
		int units_digit_weight;		// 个位数权重
	};

	struct NumTypeCfg
	{
		NumTypeCfg() : num_type(0), num_cfg_count(0), decade_total_weight(0), units_digit_total_weight(0) {}

		int num_type;
		int num_cfg_count;
		int decade_total_weight;
		int units_digit_total_weight;

		NumCfg num_cfg_list[RAND_ACITIVTY_EXPENSE_NICE_GIFT_NUM_TYPE_CONFIG_MAX_COUNT];
	};

	int opengame_day;
	NumTypeCfg num_type_cfg_list[RAND_ACTIVITY_EXPENSE_NICE_GIFT_NUM_TYPE_COUNT_MAX + 1];
};

struct RandActivityExpenseNiceGift2GrandTotal
{
	RandActivityExpenseNiceGift2GrandTotal() : opengame_day(0) {}

	struct RewardCfg
	{
		RewardCfg() : seq(0), need_consume_gold(0), reward_item_count(0) {}

		int seq;
		int need_consume_gold;
		int reward_item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	struct ActivityDayCfg
	{
		ActivityDayCfg() : activity_day(0), reward_cfg_max_seq(0) {}

		int activity_day;
		int reward_cfg_max_seq;
		RewardCfg reward_cfg_list[RAND_ACTIVITY_EXPENSE_NICE_GIFT_EXPENSE_REWARD_CFG_COUNT + 1];
	};

	int opengame_day;
	ActivityDayCfg activity_day_cfg_list[MAX_RAND_ACTIVITY_OPEN_DAY_NUM + 1];
};

struct RandActivityPlantingTreeRankRewardConfig
{
	RandActivityPlantingTreeRankRewardConfig() : rank(0) {}

	int rank;
	ItemConfigData planting_rank_reward[MAX_ATTACHMENT_ITEM_NUM];
	ItemConfigData watering_rank_reward[MAX_ATTACHMENT_ITEM_NUM];
};

struct RandActivityChongzhiRank2Cfg
{
	struct ConfigItem
	{
		ConfigItem() : rank(0), limit_chongzhi(0), item_count(0){}

		int rank;
		int limit_chongzhi;
		int item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	RandActivityChongzhiRank2Cfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_CHONGZHI_RANK_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityConsumeGoldRank2Cfg
{
	struct ConfigItem
	{
		ConfigItem() : rank(0), limit_comsume(0), item_count(0) {}

		int rank;
		int limit_comsume;
		int item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	RandActivityConsumeGoldRank2Cfg() : cfg_count(0), opengame_day(0) {}

	int cfg_count;
	int opengame_day;
	ConfigItem cfg_list[RAND_ACTIVITY_CONSUME_GOLD_RANK_REWARD_CONFIG_MAX_COUNT];
};

struct RandActivityLoginActiveGiftCfg
{
	RandActivityLoginActiveGiftCfg() : openserver_day(0) {}

	struct GiftCfg
	{
		GiftCfg() : seq(0), gift_type(0), condition_param(0), item_count(0) {}

		int seq;
		int gift_type;
		int condition_param;
		int item_count;
		ItemConfigData reward_item_list[RAND_ACTIVITY_LOGIN_ACTIVE_REWARD_ITEM_COUNT];
	};

	struct GiftTypeCfg
	{
		GiftTypeCfg() : gift_cfg_count(0){}

		int gift_cfg_count;
		GiftCfg gift_cfg_list[RAND_ACTIVITY_LOGIN_ACTIVE_CFG_COUNT_MAX];
	};

	int openserver_day;
	GiftTypeCfg gift_type_cfg_list[RA_LOGIN_ACTIVE_GIFT_TYPE_MAX];
};

struct RandActivityCrazyGiftCfg
{
	RandActivityCrazyGiftCfg() : openserver_day(0) {}

	struct GiftCfg
	{
		GiftCfg() : gift_type(0), seq(0), need_gold(0), max_buy_times(0), item_count() {}

		int gift_type;
		int seq;
		int need_gold;
		int max_buy_times;
		int item_count;
		ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
	};

	int openserver_day;
	GiftCfg crazy_gift_cfg_list[RA_CRAZY_GIFT_GIFT_TYPE_MAX][RA_CRAZY_GIFT_CFG_COUNT_MAX];
};

class RandActivityConfig : public ConfigBase
{
public:
	RandActivityConfig();
	~RandActivityConfig();
	
	bool Init(const std::string &path, std::string *err);
	
	const RandActivityLuckyRollCfg * GetLuckyRollCfg();
	const RandActivityLuckyRollRewardCfg * RandLuckyRollYaojiangRewardCfg(long long gold_poll, int *result_index);
	const RandActivityDayChongZhiFanLiCfg::ConfigItem * GetDayChongZhiFanLiRewardCfg(int reward_seq);
	const RandActivityDayConsumeGoldCfg::ConfigItem * GetDayConsumeGoldRewardCfg(int reward_seq);
	const RandActivityServerPanicBuyCfg::ConfigItem * GetServerPanicBuyItemCfg(int item_idx);
	const RandActivityPersonalPanicBuyCfg::ConfigItem * GetPersonalPanicBuyItemCfg(int item_idx);
	const RandActivityChestShopCfg::ConfigItem * GetChestshopCfgBySeq(int seq);
	const RandActivityStoneUplevelCfg::ConfigItem * GetStoneUplevelCfgByLevel(int total_stone_level);
	const RandActivityStoneUplevelCfg::ConfigItem * GetStoneUplevelCfgBySeq(int seq);
	const RandActivityChongzhiRankCfg::ConfigItem * GetChongzhiRankRewardCfg(int user_rank, int chongzhi);
	const RandActivityConsumeGoldRankCfg::ConfigItem * GetConsumeGoldRankRewardCfg(int user_rank, int consume);
	const RandActivityEquipStrengthenCfg::ConfigItem * GetEquipStrengthRewardCfg(int strengthen_level);
	
	const RandActivityTotalConsumeGoldCfg::ConfigItem * GetTotalConsumeGoldRewardCfg(int reward_seq);
	const RandActivityTotalConsumeGoldCfg * GetDiffTotalConsumeGoldRewardCfg();

	const RandActivityDayActiveDegreeCfg::ConfigItem * GetDayActiveRewardRewardCfg(int reward_seq);
	const RandActivityXiannvChanmianUplevelCfg::ConfigItem * GetXiannvChanmianUplevelCfgByLevel(int level);
	const RandActivityXiannvChanmianUplevelCfg::ConfigItem * GetXiannvChanmianUplevelCfgBySeq(int seq);
	const RandActivityMountUpgradeCfg::ConfigItem * GetMountUpgradeCfgBySeq(int seq);
	const RandActivityMountUpgradeCfg::ConfigItem * GetMountUpgradeCfgByGrade(int grade);
	const RandActivityQibingUpgradeCfg::ConfigItem * GetQibingUpgradeCfgBySeq(int seq);
	const RandActivityQibingUpgradeCfg::ConfigItem * GetQibingUpgradeCfgByGrade(int grade);
	const RandActivityMentalityTotalLevelCfg::ConfigItem * GetMentalityTotalLevelCfgBySeq(int seq);
	const RandActivityMentalityTotalLevelCfg::ConfigItem * GetMentalityTotalLevelCfgByLevel(int level);
	const RandActivityWingUpgradeCfg::ConfigItem * GetWingUpgradeCfgBySeq(int seq);
	const RandActivityWingUpgradeCfg::ConfigItem * GetWingUpgradeCfgByGrade(int grade);
	const RandActivityDayOnlineGiftCfg::ConfigItem * GetNextDayOnlineGiftCfg(int now_hour);
	const ItemConfigData * GetDayOnlineGiftCfgRewardItem();
	const RandActivityQuanminQifuCfg::ConfigItem * GetQuanminQifuCfgBySeq(int seq);
	const RandActivityXianmengBipinCfg::ConfigItem * GetXianmengBipinCfg(int rank);
	const RandActivityKillBossCfg & GetKillBossRewardCfg() { return m_kill_boss_reward_cfg;}
	const RandActivityXianmengJueQiCfg::ConfigItem * GetXianmengJueQiCfg(int rank);
	const RandActivityLoginGiftCfg * GetLoginGiftCfg();
	const RandActivityLoginGiftCfg::ConfigItem * GetLoginGiftRewardCfg(int seq);
	const RandActivityShouYouYuXiangCfg::ConfigItem * GetShouYouYuXiangRewardCfg(int reward_seq);
	const RandActivityRankBipinCfg * GetRankBipinCfg(int activity_type);
	const RandActivityAllBipinCfg::ConfigItem * GetAllBipinCfg(int activity_type, int seq);
	const RandActivityChargeRepaymentCfg::ConfigItem * GetChargeRepaymentCfgWithSeq(int seq);
	const RandActivityChargeRepaymentCfg::ConfigItem * GetChargeRepaymentCfgWithCharge(long long charge_value);
	const RandActivitySingleChargeCfg::ConfigItem * GetSingleChargeCfg(long long charge_value);
	const RandActivityCornucopiaCfg *GetCornucopiaCfg(int lun);

	const RandActivityDanbiChongzhiRewardCfg * GetDanbiChongzhiRewardBySeq(int activity_day, int seq);
	const RandActivityDanbiChongzhiDayDiffCfg * GetDanbiChongzhiRewardDiffCfg();
	const RandActivityDanbiChongzhiRewardCfg * GetDanbiChongzhiRewardByChongzhi(int activity_day, int chongzhi);

	const RandActivityTotalChargeDayCfg::TotalChargeDayItem *GetTotalChargeDayCfgWithSeq(int seq);
	const RandActivityTotalChargeDayCfg::TotalChargeDayItem *GetTotalChargeDayCfgWithDayCount(int charge_day_count);
	const RandActivityTomorrowRewardCfg *GetTomorrowRandomRewardCfg();

	const RandActivityTotalChargeRewardConfig::ConfigItem * GetTotalChargeRewardWithSeq(int seq);
	const RandActivityTotalChargeRewardConfig * GetTotalChargeRewardCfg();
	const RandActivityTimeLimitExchangeConfig * GetTimeLimitExchangeEquiCfg(int seq);
	const RandActivityTimeLimitExchangeConfig * GetTimeLimitExchangeJLCfg(int seq);

	const RandActivityAdditionLotteryConfig::ConfigItem * GetLevelLotteryRandomRewardCfg(int level);
	const RandActivityAdditionLotteryConfig::ConfigItem * GetLevelLotteryBaodiRewardCfg(int server_chou_times);
	const RandActivityLevelLotteryOtherCfg & GetLevelLotteryOhterCfg() { return m_level_lottery_other_cfg; }
	const RandActivityLevelLotteryTotalTimesCfg * GetLevelLotteryTotalTimesRewardCfg(int total_times);
	const std::map<int, RandActivityLevelLotteryTotalTimesCfg > & GetLevelLotteryOpengameDayRewardCfg(int join_day);

	const RandActivityNiuEggChouRewardConfig::RANiuEggConfigItem * GetRandomNiuEggRewardCfg();
	const RandActivityNiuEggChouRewardConfig::RANiuEggConfigItem * GetNiuEggBaodiRewardCfg(const int server_chou_times);
	const RandActivityNiuEggServerRewardConfig::RANiuEggConfigItem * GetNiuServerCfgWithServerNiuTimes(int server_total_niu_times);
	const RandActivityNiuEggChouRewardConfig::RANiuEggConfigItem * GetNiuRewardCfgWithReq(int req);
	const RandActivityNiuEggServerRewardConfig::RANiuEggConfigItem * GetNiuServerCfgWithReq(int req);

	const RandActivityZhenBaoGeFlushRewardCfg * GetZhenBaoGeFlushReward();
	const RandActivityZhenBaoGeConfig * GetZhenbaogeCfg(int seq);
	const RandActivityZhenBaoGeAddWeightConfig * GetZhenbaogeAddWeight(int index);
	const RandActivityZhenBaoGeServerConfig * GetZhenbaogeServerCfg(int seq);
	const ItemConfigData & GetZhenbaogeAllBuyReward() { return m_zhenbaoge_all_buy_reward; }
	bool GetZhenbaogeRandomResult(const ZhenbaogeAddWeightInfo *self_weight, int length, int is_free, RandActivityZhenBaoGeConfig *result_list, int result_list_length, int server_chou_times);

	const RandActivityDayChongzhiRankRewardConfig::ConfigItem * GetDayChongzhiRankRewardCfg(int day, int rank, int gold_num);
	const RandActivityDayChongzhiRankRewardDiffConfig * GetDayChongzhiRankRewardDayCfg();

	const RandActivityDayConsumeRankRewardConfig::ConfigItem * GetDayConsumeRankRewardCfg(int day, int rank, int gold_num);
	const RandActivityDayConsumeRankRewardDiffConfig * GetDayConsumeRankRewardDayCfg();

	const RandActivityJiSuChongZhanConfig * GetJiSuChongZhanRewardCfg(const int charge_value);

	const RandActivityMoneyTreeRewardConfig * GetRandomMoneyTreeRewardCfg();
	const RandActivityMoneyTreeRewardConfig * GetRandomMoneyTreeItemRewardCfg();
	const RandActivityMoneyTreeRewardConfig * GetMoneyTreeBaodiRewardCfg(int server_chou_times);
	const RandActivityMoneyTreeServerRewardConfig * GetTreeServerCfgWithServerMoneyTreeTimes(int server_total_money_tree_times, int join_day = 0);
	const RandActivityMoneyTreeServerRewardConfig * GetMoneyTreeServerCfgWithReq(int req, int join_day = 0);

	const RandActivityKingDrawRewardConfig * GetKingDrawBaodiRewardCfg(int level, const int server_chou_times);
	const RandActivityKingDrawRewardConfig * GetKingDrawRandomRewardCfg(int level, const RAKingDrawSelfWeight self_weight_list[]);
	const RandActivitySelfWeightConfig * GetKingDrawSelfWeightCfg(int level, int index);
	int GetKingDrwaRewardCount(int level);
	int GetKingDrawOpenGameDay(int level, int index);

	const RandActivityTotalCharge3Cfg::ConfigItem * GetTotalCharge3Cfg(int day_idx, int seq);

	const ItemConfigData * GetAppearaceRankReward(int rank);				// 获取变身排行活动的排行奖励
	const ItemConfigData & GetAppearaceRankJoinReward() { return m_appearance_rank_join_reward; }// 获取变身排行活动参与奖励
	const ItemConfigData * GetAppearacePassiveRankReward(int rank);				// 获取被动变身排行活动的排行奖励
	const ItemConfigData & GetAppearacePassiveRankJoinReward() { return m_appearance_passive_rank_join_reward; }// 获取被动变身排行活动参与奖励

	const RandActivityAnyMonsterDropConfig * GetAndyMonsterDropCfg(UInt16 item_id = 0);

	const RandActivityTotalCharge4Cfg::ConfigItem * GetTotalCharge4Cfg(int day_idx, int seq);

	const RandActivityMineServerRewardStageConfig * GetMineServerRewardCfg(int seq);
	const RandActivityMineInfoStageConfig * GetMineInfoCfg(int seq);

	const RandActivityTianMingDivinationRewardConfig * GetTianMingDivinationRewardCfg(int seq);
	const RandActivityTianMingDivinationRewardConfig * GetTianMingDivinationBaodiRewardCfg(const int server_chou_times);
	const RandActivityTianMingDivinationGoldConsumeConfig * GetTianMingDivinationGoldConsumeCfg(int times);

	const RandActivityArmyDayExchangeFlagConfig * GetArmyDayExhangeFlagCfg(const int seq);
	const RandActivityArmyDayExchangeItemConfig * GetArmyDayExhangeItemCfg(const int side_type);
	const ItemConfigData &GetArmyDayWinReward() { return m_army_day_win_side_reward; }

	const RandActivityCirculationChongzhiStageRewardConfig * GetCirculationChongzhiRewardCfg(int reward_seq);

	bool GetExtremLuckyFlushRewardList(int flush_tiems, RAExtremeLuckyRewardInfo *reward_list, const int list_length, const int server_chou_times);
	const RandActivityExtremeLuckyDrawRewardConfig * GetExtremeLuckyRewardCfg(const int seq);
	const RandActivityExtremeLuckyReturnRewardStageCfg * GetExtremeLuckyReturnRewardCfg(const int seq);

	const RandActivityNationalDayConfig * GetNationalDayRewardCfg(const int seq);

	const RandActivityNewTotalChargeRewardConfig::ConfigItem * GetNewTotalChargeRewardWithSeq(int seq);
	const RandActivityNewTotalChargeRewardConfig * GetNewTotalChargeRewardCfg();

	const RandActivityMagicShopConfig * GetMagicShopCfg(int type, int index);
	const RandActivityMagicShopConfig * GetMagicShopCfgByIndex(int index);

	// RMB购买
	const RandActivityRmbBuyChestShopOpenDayCfg::RmbRewardCfg * GetRmbBuyChestShopCfg(int rmb_num);

	int GetDayChongZhiFanLiRewardCfgCount();
	int GetDayConsumeGoldRewardCfgCount();
	int GetConsumeGoldFanliRate() { return m_consume_gold_fanli_rate; }
	int GetChestshopRewardCfgCount() { return m_chestshop_reward_cfg.cfg_count; }
	int GetDayActiveDegreeCfgRewardCfgCount();
	int GetStoneTotalLevelRewardCfgCount() { return m_stone_uplevel_cfg.cfg_count; }
	int GetXiannvChanmianUplevelRewardCfgCount() { return m_xiannv_chanmian_uplevel_cfg.cfg_count; }
	int GetMountUpgradeRewardCfgCount();
	int GetQibingUpgradeRewardCfgCount() { return m_qibing_upgrade_cfg.cfg_count; }
	int GetMentalityTotalLevelRewardCfgCount() { return m_mentality_total_level_cfg.cfg_count; }
	int GetWingUpgradeRewardCfgCount();
	int GetDayOnlineGiftCfgCount();
	int GetVipQifuRewardCfgCount() { return m_quanmin_qifu_cfg.cfg_count; }
	int GetChestshopDiscount() { return m_chestshop_discount; }
	int GetQuanminQifuDiscount() { return m_quanmin_qifu_discount; }
	int GetShouYouYuXiangCfgRewardCfgCount() { return m_shouyou_yuxiang_cfg.cfg_count;}
	int GetBiPinActivityTypeByOpenDayIndex(int openday_idx);
	int GetTomorrowRewardNeedActiveDegree() { return m_tomorrow_reward_need_active_degree; }
	int GetRelateBipinActivity(int person_rank_type);
	int GetTotalChargeSeqWithCharge(int total_charge);
	int GetNewTotalChargeSeqWithCharge(int total_charge);
	int GetIntervalOpenGameDay(int activity_type);
	int GetIntervalOpenActivityDay(int activity_type);
	int GetLevelLotteryNeedGold(int level);
	ItemID GetLevelLotteryConsumeItem() { return m_level_lottery_consume_item; }
	int GetNiuEggNeedCharge() { return m_niu_egg_need_charge; }
	int GetZhenbaogeAddWeightSeq(int index);
	int GetZhenbaogeFlushConsumeGold() { return m_zhenbaoge_reflush_gold; }
	int GetZhenbaogeAutoFlushTimes() { return m_zhenbaoge_auto_flush_times; }
	int GetChargeRewardPrecent(const int type, const int chongzhi_num);
	
	int GetMiJingXunBaoAddWeightSeq(int index);
	int GetMiJingXunBaoCfgAddWeight(int seq);
	int GetMiJingXunBaoInterval() { return m_mijingxunbao_interval; }
	int GetMiJingXunBaoTaoGold(int type);
	int GetMiJingXunBaoTaoItem(){ return m_mijingxunbao_fifthtimes_item_id; }
	int GetMiJingXunBaoAutoWeightAddCount();
	int GetMiJingXunBaoAddWeightTaoTimes() { return m_add_weight_tao_times;}
	bool GetMiJingXunBaoRandomResult(MiJingXunBaoAddWeightInfo *self_weight, int length, int is_free, RandActivityMiJingXunBaoConfig *result_list, int result_list_length);
	const RandActivityMiJingXunBaoRewardConfig * GetRandActivityMiJingXunBaoPersonalRewardCfg(int seq, int chou_times);

	int GetMoneyTreeInitGold() { return m_money_tree_init_pool_gold; }
	int GetMoneyTreeNeedGold() { return m_rock_money_tree_need_gold; }
	int GetMoneyTreeIntoGold() { return m_money_tree_into_pool; }
	int GetMoneyTreeFreeTimes() { return m_money_tree_free_times; }
	int GetMoneyTreeFreeInterval() { return m_money_tree_free_interval; }
	ItemID GetMoneyTreeConsumeItem() { return m_money_tree_consume_item; }
	const RandActivityDailyLoveConfig * GetDailyLoveRewardPrecent();
	int GetKingDrawPlayOnceGold(int level);
	int GetKingDrawSelfWeigthCfgCount(int level);
	int GetKingDrawReturnRewardCfgCount(int level);
	const RandActivityKingDrawReturnRewardStageCfg * GetKingDrawReturnRewardCfg(int level, int seq, int join_day = 0);
	ItemID GetKingDrawConsumeItem() { return m_king_draw_gaoji_consume_item; }
	int GetTotalCharge3CfgCount(int day_idx);
	bool CheckIsResetTotalCharge3Day(int day_idx);
	int GetAnyMonsterDropLimitDropTime() { return m_any_monster_drop_limit_drop_time; }
	int GetAnyMonsterDropID() { return m_any_monster_drop_id; }
	int GetAnyMonsterDropDayLimitRate() { return m_any_monster_drop_day_limit_rate; }
	int GetChongzhiRankCfgCount();
	int GetConsumeRankCfgCount();
	int GetTotalCharge4CfgCount(int day_idx);
	bool CheckIsResetTotalCharge4Day(int day_idx);
	int GetMineServerRewardCfgCount() { return m_mine_server_reward_cfg_count; }
	int GetMineFetchServerRewardLevel() { return m_mine_server_reward_level_limit; }
	int GetMineInfoCfgCount() { return m_mine_info_cfg_count; }
	int GetMineRefreshGold() { return m_mine_refresh_gold; }
	int GetMineFreeGatherTimes() { return m_mine_free_times; }
	int GetMineRefreshCount() { return m_mine_refresh_count; }
	bool GetMineRefreshResult(char result_list[], int result_list_len, int refresh_max_times, int server_chou_times);
	int GetGuaGuaPlayTimesGold(int type);
	int GetGuaGuaFreeTimeInterval();
	ItemID GetGuaGuaRollItemID() { return m_guagua_roll_item_id; }
	bool GetGuaGuaRandomRewardCfg(RandActivityGuaGuaConfig *guagua_cfg, int *is_win, int server_roll_times);
	const RandActivityGuaGuaAccConfig *GetGuaGuaAccRewardByIndex(int index);
	int GetTianMingDivinationRewardMaxSeq() { return m_tianming_reward_max_seq; }
	int GetTianMingDivinationGoldConsumeMaxAddLotTimes() { return m_tianming_gold_consume_max_add_lot_times; }
	int GetTianMingDivinationSeqWithLotIndex(int lot_index);
	int GetTianMingDivinationLotIndexWithSeq(int seq);
	int GetTianMingDivinationFreeChouTimes() { return m_tianming_free_chou_times; }
	int GetTianMingDivinationTotalWeight() { return m_tianming_reward_total_weight; }

	const RandActivityFanFanItemInfo * GetFanFanItemInfoCfg(int seq);
	const RandActivityFanFanWordInfo * GetFanFanWordInfoCfg(int seq);
	int GetFanFanFreeTimesPerDay() { return m_fanfan_free_fan_times_per_day; }
	int GetFanFanOnceNeedGold() { return m_fanfan_once_need_gold; }
	int GetFanFanRefreshNeedGold() { return m_fanfan_refresh_need_gold; }
	int GetFanFanAutoRefreshInterval() { return m_fanfan_auto_refresh_interval; }
	int GetFanFanWordIncreaseRate() { return m_fanfan_word_increase_rate; }
	int GetFanFanRandomRewardSeq(int letter_occur_rate, int *is_reward_word);
	RAFanFanHiddenWordInfo GetFanFanRandomHiddenWord(int role_refresh_times, int server_chou_times);
	const RandActivityFanFanBaodiConfig * GetFanFanBaodi(int index);
	int GetFanFanBaodiTimes() { return m_fanfan_baodi_reward_cfg_count; }

	int GetContinueChongzhiMaxDayIndax() { return m_continue_chongzhi_max_day_index; }
	int GetContinueChongzhiFetchExtraRewardNeedDays() { return m_continue_chongzhi_fetch_extra_reward_need_days; }
	const ItemConfigData & GetContinueChonghziExtraReward() { return m_continue_chongzhi_extra_reward; }
	const RandActivityContinueChongzhiRewardConfig * GetContinueChongzhiRewardInfoWithdayindex(int day_index);
	const RandActivityContinueChongzhiRewardConfig * GetContinueChongzhiRewardInfoWithdayindexChu(int day_index, bool is_chongzhi, bool is_bu_fa_reward);
	const RandActivityContinueChongzhiRewardConfig * GetContinueChongzhiRewardInfoWithdayindexGao(int day_index, bool is_chongzhi, bool is_bu_fa_reward);

	int GetContinueConsumeMaxDayIndax() { return m_continue_consume_max_reward_day_cfg_count; }
	int GetContinueConsumeFetchExtraRewardNeedDays();
	const RandActivityContinueConsumeRewardConfig * GetContinueConsumeRewardInfoWithdayindex(int day_index);
	const ItemConfigData * GetContinueConsumeExtraReward();

	int GetExtremeLuckyFlushNeedGold() { return m_extreme_lucky_flush_consume_glod; }
	int GetExtremeLuckyFreeDrawTimes() { return m_extreme_lucky_free_draw_times; }
	int GetExtremeLuckyReturnRewardCount() { return m_extreme_lucky_return_reward_cfg_count; }
	int GetExtremeLuckyDrawConsumeByDrawTimes(int draw_times) const;

	int GetMiJingXunBao2AddWeightSeq(int index);
	int GetMiJingXunBao2CfgAddWeight(int seq);
	int GetMiJingXunBao2Interval() { return m_mijingxunbao2_interval; }
	int GetMiJingXunBao2TaoGold(int type);
	int GetMiJingXunBao2TaoItem(){ return m_mijingxunbao2_fifthtimes_item_id; }
	int GetMiJingXunBao2AutoWeightAddCount();
	int GetMiJingXunBao2AddWeightTaoTimes() { return m_add_weight_tao2_times;}
	bool GetMiJingXunBao2RandomResult(MiJingXunBaoAddWeightInfo *self_weight, int length, int is_free, RandActivityMiJingXunBaoConfig *result_list, int result_list_length);

	int GetMoneyTree2InitGold() { return m_money_tree2_init_pool_gold; }
	int GetMoneyTree2NeedGold() { return m_rock_money_tree2_need_gold; }
	int GetMoneyTree2IntoGold() { return m_money_tree2_into_pool; }
	const RandActivityMoneyTreeRewardConfig * GetRandomMoneyTree2RewardCfg();
	const RandActivityMoneyTreeRewardConfig * GetRandomMoneyTree2ItemRewardCfg();
	const RandActivityMoneyTreeServerRewardConfig * GetTreeServerCfgWithServerMoneyTree2Times(int server_total_money_tree_times);
	const RandActivityMoneyTreeServerRewardConfig * GetMoneyTree2ServerCfgWithReq(int req);

	int GetZhenbaoge2AddWeightSeq(int index);
	int GetZhenbaoge2FlushConsumeGold() { return m_zhenbaoge2_reflush_gold; }
	int GetZhenbaoge2AutoFlushTimes() { return m_zhenbaoge2_auto_flush_times; }
	const RandActivityZhenBaoGeConfig * GetZhenbaoge2Cfg(int seq);
	const RandActivityZhenBaoGeAddWeightConfig * GetZhenbaoge2AddWeight(int index);
	const RandActivityZhenBaoGeServerConfig * GetZhenbaoge2ServerCfg(int seq);
	const ItemConfigData & GetZhenbaoge2AllBuyReward() { return m_zhenbaoge2_all_buy_reward; }
	bool GetZhenbaoge2RandomResult(const ZhenbaogeAddWeightInfo *self_weight, int length, int is_free, RandActivityZhenBaoGeConfig *result_list, int result_list_length, int server_chou_times);

	int GetPromotingPositionFreePlayInterval() { return m_promoting_position_free_play_interval; }
	ItemID GetPromotingPosition10TimesUseItem() { return m_promoting_position_10_times_use_item; }
	int GetPromotingPositionExtraTimePerChongzhi() { return m_promoting_position_extra_time_per_chongzhi_gold; }
	int GetPromotingPositionPlayOnceGold() { return m_promoting_position_play_once_gold; }
	int GetPromotingPositionPlay10TimesGold() { return m_promoting_position_10_times_gold; }
	int GetPromotingPositionOutsideCfgCount() { return m_promoting_position_outside_max_seq; }
	int GetPromotingPositionInsideCfgCount() { return m_promoting_position_inside_max_seq; }
	int GetPromotingPositionRewardCfgCount() { return m_promoting_position_reward_cfg_count; }
	const RandActivityPromotingPositionConfig * GetPromotingPositionOutsideCfg(int seq);
	const RandActivityPromotingPositionConfig * GetPromotingPositionInsideCfg(int seq);
	const RandActivityPromotingPositionConfig * GetRandomPromotingPositionReward(int begin_index, int end_index, int play_type, int circle_type, bool is_split_mode = false);
	const RandActivityPromotingPositionConfig * GetPromotingPositionBaodiReward(const int server_chou_times);
	const RandActivityPromotingPositionRewardCfg * GetPromotingPositionRewardCfg(int seq);

	const RandActivityBlackMarketItemCfg::ItemConfig * GetBlackMarketItemCfg(int day, int seq);

	const RandActivityTreasuresMallBuyConfig::BuyItemConfig * GetTreasuresMallBuyRewardCfg(int buy_index);
	const RandActivityTreasuresMallExchangeConfig::ExchangeItemConfig * GetTreasuresMallExchangeRewardCfg(int exchange_index);

	const RandActivityOpenServerRewardItemConfig * GetRandActivityOpenServerRewardConfig(int activity_type, int seq, bool is_reward_yesterday = false);

	int GetNewCornucopiaPercent() { return m_new_cornucopia_percent; }
	const RandActivityNewCornucopiaConfig * GetRandActivityNewCornucopiaConfig(int opengame_day);
	const RandActivityNewCornucopiaTotalConfig * GetRandActivityNewCornucopiaTotalConfig(int seq);

	//集字
	const RandActivityItemCollectionRewardCfg::ConfigItem * GetItemCollectionRewardCfg(int seq);
	
	//红包好礼
	const RandActivityRedEnvelopeGiftCfg &GetRedEnvelopeGiftCfg(){ return m_red_envelope_gift_cfg; };

	// 经验炼制
	const RandActivityExpRefineRewardCfg * GetRandActivityExpRefineRewardCfg(int seq);

	// 我们结婚吧
	bool IsMarryMeRewardCountLimit(int count) { return count >= m_marry_me_reward_title_count; }
	const ItemConfigData * GetMarryMeRewardItem(int hunli_type);

	// 金猪召唤
	const RandActivityGoldenPigOtherCfg * GetRAGoldenPigOtherCfg() { return &m_golden_pig_other_cfg; }
	ItemConfigData * GetRAGoldenPigRewardCfg(int summon_type, int reward_type, int &boss_id);
	int IsGoldenPigBoss(int boss_id);
	int GetGoldenPigJoinerRewardFlag(int boss_id);
	void SetGoldenPigJoinerRewardFlag(int flag, int boss_id);

	// 开服投资
	const RandActivityOpenServerInvestOtherCfg * GetRAServerInvestOtherCfg(int invest_type);
	const RandActivityOpenServerInvestRewardCfg * GetRAServerInvestRewardCfg(int invest_type, int seq);

	// 单返豪礼
	const RandActivitySingleChongZhiRewardCfg::ItemConfig *GetSingleChongZhiCfgByGoldNum(int chongzhi);
	const RandActivitySingleChongZhiRewardCfg::ItemConfig *GetSingleChongZhiCfgBySeq(int seq);

	// 聚划算
	const RandActivityXianyuanTreasConfig * GetXianyuanTreasCfg(int seq);
	int GetXianyuanTreasCount() { return m_xianyuan_treas_cfg_count; }
	int GetXianyuanTreasBuyLimitDay() { return m_xianyuan_treas_buy_limit_day; }
	const ItemConfigData & GetXianyuanTreasAllBuyReward() { return m_xianyuan_treas_all_buy_reward; }
	int GetActivityLastedDays(int activity_type);

	// 限时秒杀
	int GetRushBuyingDuration() { return m_rush_buying_duration; }
	int GetRushBuyingPhase(time_t timestamp);
	int GetRushBuyingSaleItemsCount(int phase_seq);
	unsigned int GetRushBuyingPhaseBeginTimestamp(int phase_seq);
	const RandActivityRushBuyingPhaseConfig::SaleItemConfig * GetRushBuyingSaleItemCfg(int phase_seq, int item_index);

	const RandActivitySingleChargeCfg::ConfigItem * GetSingleChargeCfg2(long long charge_value);
	const RandActivitySingleChargeCfg::ConfigItem * GetSingleChargeCfg3(long long charge_value);
	const RandActivitySingleChargeCfg::ConfigItem * GetSingleChargeCfg4(long long charge_value);
	const RandActivitySingleChargeCfg::ConfigItem * GetSingleChargeCfg5(long long charge_value);

	//地图寻宝
	const int GetMapHuntFreeXunbaoCount() { return m_map_hunt_free_xunbao_count; }
	const int GetMapHuntFlushInterval() { return m_map_hunt_free_flush_interval; }
	const int GetMapHuntXunbaoGold() { return m_map_hunt_xunbao_glod; }
	const int GetMapHuntFlushNeedGold() { return m_map_hunt_flush_gold; }
	bool GetMapHuntRandCityCfg(int max_get_count, RandActivityMapHuntCityConfig::CityCfg *rand_list[MAX_RA_MAP_HUNT_CITY_COUNT_OF_ROUTE], int server_chou_times = 0);
	const ItemConfigData * GetMapHuntBaseReward(const int city_id);
	const RandActivityMapHuntRouteConfig::RouteCfg * GetMapHuntRouteCfg(const int route_index);
	const int GetMapHuntRouteIndex(const int first_city_id);
	const RandActivityMapHuntServerRewardConfig::RewardCfg * GetMapHuntServerRewardCfg(const int index);

	//灯塔寻宝
	int GetLightTowerExploreDrawOneGold() { return m_light_tower_explore_one_gold; }
	int GetLightTowerExploreDrawTenGold() { return m_light_tower_explore_ten_gold; }
	const RandActivityLightTowerExploreCfg::LayerConfig * GetLightTowerExploreReward(const int cur_layer, bool is_fixed = false);  //fixed时返回下标为0值
	const RandActivityLightTowerExploreCfg * GetLightTowerExploreLayerCfg(const int layer);
	const RandActivityLightTowerExploreExternCfg * GetLightTowerExploreExternReward(const int layer);
	const RandActivityLightTowerExploreReturnCfg * GetLightTowerExploreReturnReward(const int index);

	// 限时回馈
	const RandActivityLimitTimeRebateCfg *GetLimitTimeRebateCfg();
	const LimitTimeRebateItem *GetLimitTimeRebateItemCfg(int seq);

	// 限时礼包
	const RandActivityLimitTimeGiftCfg::SubItemCfg * GetLimitTimeGiftRewardCfg(int opengame_day, const int vip_level);
	const RandActivityLimitTimeGiftCfg::SubItemCfg * GetLimitTimeGiftRewardCfgBySeq(int opengame_day, const int seq);

	// 光环、足迹、战斗坐骑、神弓、神翼进阶
	int GetHaloUpgradeRewardCfgCount();
	const RandActivityUpgradeCfg::ConfigItem * GetHaloUpgradeCfgBySeq(int seq);
	const RandActivityUpgradeCfg::ConfigItem * GetHaloUpgradeCfgByGrade(int grade);

	int GetFootPrintUpgradeRewardCfgCount();
	const RandActivityUpgradeCfg::ConfigItem * GetFootPrintUpgradeCfgBySeq(int seq);
	const RandActivityUpgradeCfg::ConfigItem * GetFootPrintUpgradeCfgByGrade(int grade);

	int GetFightmountUpgradeRewardCfgCount();
	const RandActivityUpgradeCfg::ConfigItem * GetFightMountUpgradeCfgBySeq(int seq);
	const RandActivityUpgradeCfg::ConfigItem * GetFightMountUpgradeCfgByGrade(int grade);

	int GetShengongUpgradeRewardCfgCount();
	const RandActivityUpgradeCfg::ConfigItem * GetShengongUpgradeCfgBySeq(int seq);
	const RandActivityUpgradeCfg::ConfigItem * GetShengongUpgradeCfgByGrade(int grade);

	int GetShenyiUpgradeRewardCfgCount();
	const RandActivityUpgradeCfg::ConfigItem * GetShenyiUpgradeCfgBySeq(int seq);
	const RandActivityUpgradeCfg::ConfigItem * GetShenyiUpgradeCfgByGrade(int grade);

	//循环充值2
	int GetCirculationChongzhiSecondNeedChongzhi() { return m_circulation_chongzhi_2_need_chongzhi; }
	const ItemConfigData * GetCirculationChongzhiSecondRewardItem(int level);

	// 疯狂摇钱树
	const RandActivityShakeMoneyConfig * GetShakeMoneyCfg(int opengame_day);

	// 消费返礼
	const RandActivityConsumeRewardStageCfg * GetConsumeRewardCfg(int vip_level, int activity_day = 0);

	// 狂返元宝
	int GetChongzhiCrazyRebateRewardGold(int total_chongzhi_count, int had_rabate_count);

	const RandActivityDailyLoveConfig * GetDailyLove2RewardPrecent();
	// 限时豪礼
	const RandActivityLimitTimeLuxuryGiftBagCfg::SubItemCfg * GetLimitTimeLuxuryGiftBagRewardCfg(int opengame_day, const int vip_level);
	const RandActivityLimitTimeLuxuryGiftBagCfg::SubItemCfg * GetLimitTimeLuxuryGiftBagRewardCfgBySeq(int opengame_day, const int seq);

	// 腰饰
	int GetYaoShiUpgradeRewardCfgCount();
	const RandActivityYaoShiUpgradeCfg::ConfigItem * GetYaoShiUpgradeCfgBySeq(int seq);
	const RandActivityYaoShiUpgradeCfg::ConfigItem * GetYaoShiUpgradeCfgByGrade(int grade);

	// 头饰
	int GetTouShiUpgradeRewardCfgCount();
	const RandActivityTouShiUpgradeCfg::ConfigItem * GetTouShiUpgradeCfgBySeq(int seq);
	const RandActivityTouShiUpgradeCfg::ConfigItem * GetTouShiUpgradeCfgByGrade(int grade);

	// 麒麟臂
	int GetQiLinBiUpgradeRewardCfgCount();
	const RandActivityQiLinBiUpgradeCfg::ConfigItem * GetQiLinBiUpgradeCfgBySeq(int seq);
	const RandActivityQiLinBiUpgradeCfg::ConfigItem * GetQiLinBiUpgradeCfgByGrade(int grade);


	// 买一送一
	const BuyOneGetOneFreeItemCfg* GetBuyOneGetOneFreeCfg(int opengame_day, int item_index);

	// 消费送礼
	const int GetConsumeForGiftItemCount();
	int GetConsumeForGiftPointsPerGold();
	const RandActivityConsumeForGiftItemConfig * GetConsumeForGiftItemCfg(int seq);

	// 面具
	int GetMaskUpgradeRewardCfgCount();
	const RandActivityMaskUpgradeCfg::ConfigItem * GetMaskUpgradeCfgBySeq(int seq);
	const RandActivityMaskUpgradeCfg::ConfigItem * GetMaskUpgradeCfgByGrade(int grade);

	// 仙宝
	int GetXianBaoUpgradeRewardCfgCount();
	const RandActivityXianBaoUpgradeCfg::ConfigItem * GetXianBaoUpgradeCfgBySeq(int seq);
	const RandActivityXianBaoUpgradeCfg::ConfigItem * GetXianBaoUpgradeCfgByGrade(int grade);

	// 灵珠
	int GetLingZhuUpgradeRewardCfgCount();
	const RandActivityLingZhuUpgradeCfg::ConfigItem * GetLingZhuUpgradeCfgBySeq(int seq);
	const RandActivityLingZhuUpgradeCfg::ConfigItem * GetLingZhuUpgradeCfgByGrade(int grade);

	// 秘境寻宝3
	int GetMiJingXunBao3AutoWeightAddCount();
	int GetMiJingXunBao3CfgAddWeight(int seq);
	int GetMiJingXunBao3AddWeightSeq(int index);
	int GetMiJingXunBao3TaoGold(int type);
	int GetMiJingXunBao3Interval() { return m_mijingxunbao3_interval; }
	int GetMiJingXunBao3TaoItem() { return m_mijingxunbao3_thirtytimes_item_id; }
	int GetMiJingXunBao3AddWeightTaoTimes() { return m_add_weight_tao3_times; }
	bool GetMiJingXunBao3RandomResult(MiJingXunBaoAddWeightInfo *self_weight, int length, int is_free, RandActivityMiJingXunBaoConfig *result_list, int result_list_length);
	const RandActivityMiJingXunBaoRewardConfig * GetRandActivityMiJingXunBao3PersonalRewardCfg(int seq, int chou_times);
	const RandActivityMiJingXunBaoConfig * GetMiJingXUnBao3BaodiRewardCfg(int server_chou_times);
	int GetMiJingXunBao3FreeTimes() { return m_mijingxunbao3_free_times; }
	int GetMiJingXunBao3TotalRewardNum() { return m_mijingxunbao3_reward_cfg_count; }

	// 欢乐砸蛋
	int GetHuanLeZaDanAutoWeightAddCount();
	int GetHuanLeZaDanAddWeightSeq(int index);
	int GetHuanLeZaDanCfgAddWeight(int seq);
	int GetHuanLeZaDanTaoGold(int type);
	int GetHuanLeZaDanInterval() { return m_huanlezadan_interval; }
	int GetHuanLeZaDanTaoItem() { return m_huanlezadan_thirtytimes_item_id; }
	int GetHuanLeZaDanAddWeightTaoTimes() { return m_huanlezadan_add_weight_tao_times; }
	bool GetHuanLeZaDanRandomResult(MiJingXunBaoAddWeightInfo *self_weight, int length, int is_free, RandActivityMiJingXunBaoConfig *result_list, int result_list_length);
	const RandActivityMiJingXunBaoRewardConfig * GetRandActivityHuanLeZaDanPersonalRewardCfg(int seq, int chou_times);
	const RandActivityMiJingXunBaoConfig * GetHuanLeZaDanBaodiRewardCfg(int server_chou_times);
	int GetHuanLeZaDanFreeTimes() { return m_huanlezadan_free_times; }
	int GetHuanLeZaDanTotalRewardNum() { return m_huanlezadan_reward_cfg_count; }

	// 欢乐摇奖
	int GetHuanLeYaoJiangAutoWeightAddCount();
	int GetHuanLeYaoJiangAddWeightSeq(int index);
	int GetHuanLeYaoJiangCfgAddWeight(int seq);
	int GetHuanLeYaoJiangTaoGold(int type);
	int GetHuanLeYaoJiangInterval() { return m_huanleyaojiang_interval; }
	int GetHuanLeYaoJiangTaoItem() { return m_huanleyaojaing_thirtytimes_item_id; }
	int GetHuanLeYaoJiangAddWeightTaoTimes() { return m_huanleyaojiang_add_weight_tao_times; }
	bool GetHuanLeYaoJiangRandomResult(MiJingXunBaoAddWeightInfo *self_weight, int length, int is_free, RandActivityMiJingXunBaoConfig *result_list, int result_list_length);
	const RandActivityMiJingXunBaoRewardConfig * GetRandActivityHuanLeYaoJiangPersonalRewardCfg(int seq, int chou_times);
	const RandActivityMiJingXunBaoConfig * GetHuanLeYaoJiangBaodiRewardCfg(int server_chou_times);
	int GetHuanLeYaoJiangFreeTimes() { return m_huanleyaojiang_free_times; }
	int GetHuanLeYaoJiangTotalRewardNum() { return m_huanleyaojiang_reward_cfg_count; }

	//集月饼
	const RandActivityItemCollectionSecondRewardCfg::ConfigItem * GetItemCollectionSecondRewardCfg(int seq);

	// 消费好礼
	bool GetExpenseNiceGiftReward(ItemConfigData &reward_item, short &reward_seq, int &num_type);
	bool GetExpenseNiceGiftRewardNum(int &rand_value, int num_type);
	bool GetExpenseNiceGiftGrandTotalReward(ItemConfigData **reward_item_list, long long consume_gold, int seq);
	int  GetExpenseNiceGiftConsumeGoldNum() { return m_expense_nice_gift_need_gold_num; }
	int  GetExpenseNiceGiftMaxChoujiangTimes() { return m_expense_nice_gift_max_choujiang_times; }
	bool GetExpenseNiceGiftTotalConsumeGold(int consume_gold, int &seq);
	int  GetEepenseNiceGiftTotalStageNum() { return m_expense_nice_gift_grand_total_reward_cfg_vec.size(); }
	bool GetExpenseNiceGiftTotalFetchReward(ItemConfigData **rewared_list, int seq);
	bool GetExpenseNiceGiftRewardIdBySeq(ItemConfigData &reward_item, short seq);

	// 版本累计充值
	const RandActivityTotalChargeRewardConfig * GetVersionGrandotalChargeRewardCfg();
	int GetVersionTotalChargeSeqWithCharge(int total_charge);
	const RandActivityTotalChargeRewardConfig::ConfigItem * GetVersionTotalChargeRewardWithSeq(int seq);

	// 版本连续充值
	const RandActivityContinueChongzhiRewardConfig * GetVersionContinueChargeRewardInfoWithdayindex(int day_index, bool is_chongzhi, bool is_bu_fa_reward);

	// 累计充值5
	const RandActivityTotalCharge5Cfg::ConfigItem * GetTotalCharge5Cfg(int day_idx, int seq);
	int GetTotalCharge5CfgCount(int day_idx);
	bool CheckIsResetTotalCharge5Day(int day_idx);

	// 欢乐摇奖2
	int GetHuanLeYaoJiang2AutoWeightAddCount();
	int GetHuanLeYaoJiang2AddWeightSeq(int index);
	int GetHuanLeYaoJiang2CfgAddWeight(int seq);
	int GetHuanLeYaoJiang2TaoGold(int type);
	int GetHuanLeYaoJiang2Interval() { return m_huanleyaojiang_interval; }
	int GetHuanLeYaoJiang2TaoItem() { return m_huanleyaojaing_thirtytimes_item_id; }
	int GetHuanLeYaoJiang2AddWeightTaoTimes() { return m_huanleyaojiang_add_weight_tao_times; }
	bool GetHuanLeYaoJiang2RandomResult(MiJingXunBaoAddWeightInfo *self_weight, int length, int is_free, RandActivityMiJingXunBaoConfig *result_list, int result_list_length);
	const RandActivityMiJingXunBaoRewardConfig * GetRandActivityHuanLeYaoJiang2PersonalRewardCfg(int seq, int chou_times);
	const RandActivityMiJingXunBaoConfig * GetHuanLeYaoJiang2BaodiRewardCfg(int server_chou_times);
	int GetHuanLeYaoJiang2FreeTimes() { return m_huanleyaojiang_free_times; }
	int GetHuanLeYaoJiang2TotalRewardNum() { return m_huanleyaojiang_reward_cfg_count; }

	// 灵宠进阶
	int GetLingChongUpgradeRewardCfgCount();
	const RandActivityLingChongUpgradeCfg::ConfigItem * GetLingChongUpgradeCfgBySeq(int seq);
	const RandActivityLingChongUpgradeCfg::ConfigItem * GetLingChongUpgradeCfgByGrade(int grade);

	// 灵弓进阶
	int GetLingGongUpgradeRewardCfgCount();
	const RandActivityLingGongUpgradeCfg::ConfigItem * GetLingGongUpgradeCfgBySeq(int seq);
	const RandActivityLingGongUpgradeCfg::ConfigItem * GetLingGongUpgradeCfgByGrade(int grade);

	// 灵骑进阶
	int GetLingQiUpgradeRewardCfgCount();
	const RandActivityLingQiUpgradeCfg::ConfigItem * GetLingQiUpgradeCfgBySeq(int seq);
	const RandActivityLingQiUpgradeCfg::ConfigItem * GetLingQiUpgradeCfgByGrade(int grade);

	// 线下单笔充值0
	const RandActivityOfflineSingleChargeCfg::ConfigItem * GetOfflineSingleChargeCfg0(long long charge_value, unsigned int join_timestamp = 0);
	// 线下单笔充值1
	const RandActivityOfflineSingleChargeCfg::ConfigItem * GetOfflineSingleChargeCfg1(long long charge_value, unsigned int join_timestamp = 0);
	// 线下单笔充值2
	const RandActivityOfflineSingleChargeCfg::ConfigItem * GetOfflineSingleChargeCfg2(long long charge_value, unsigned int join_timestamp = 0);

	// 线下累计充值0
	const RandActivityOfflineTotalChargeCfg * GetTotalOfflineChargeCfg0(unsigned int timestamp = 0);
	// 线下累计充值1
	const RandActivityOfflineTotalChargeCfg * GetTotalOfflineChargeCfg1(unsigned int timestamp = 0);
	// 线下累计充值2
	const RandActivityOfflineTotalChargeCfg * GetTotalOfflineChargeCfg2(unsigned int timestamp = 0);

	const RandActivityLoginGiftCfg * GetLoginGiftCfg_0();
	const RandActivityLoginGiftCfg * GetLoginGiftCfg_1();
	const RandActivityLoginGiftCfg * GetLoginGiftCfg_2();

	const RandActivityLoginGiftCfg::ConfigItem * GetLoginGiftRewardCfg_0(int seq);
	const RandActivityLoginGiftCfg::ConfigItem * GetLoginGiftRewardCfg_1(int seq);
	const RandActivityLoginGiftCfg::ConfigItem * GetLoginGiftRewardCfg_2(int seq);

	// 消费好礼2
	const int GetExpenseNiceGift2ConsumeGoldNum() { return m_expense_nice_gift2_roll_need_gold_num; }
	const int GetExpenseNiceGift2MaxChoujiangTimes() { return m_expense_nice_gift2_max_choujiang_times; }
	const int GetEepenseNiceGift2RewardCfgSeqMax();

	const RandActivityExpenseNiceGift2LotteryDrawCfg::RewardCfg * GetExpenseNiceGift2LotteryDrawReward();
	const int GetExpenseNiceGift2RewardNum(int num_type);
	const RandActivityExpenseNiceGift2GrandTotal::RewardCfg * GetExpenseNiceGift2GrandTotalReward(int seq, int activity_day);
	const int GetExpenseNiceGift2MaxActiveRewardSeq(int consume_gold);
	const RandActivityExpenseNiceGift2LotteryDrawCfg::RewardCfg * GetExpenseNiceGift2RewardCfgBySeq(short seq);

	// 趣味植树
	ItemConfigData GetPlantingTreeCanyuReward() { return m_planting_tree_canyu_reward; }
	int GetPlantingTreeGatherID() { return m_planting_tree_gather_id; }
	int GetPlantingTreeWaterTime() { return m_planting_tree_watering_time; }
	int GetPlantingTreeSceneid() { return m_planting_tree_scene_id; }

	const RandActivityPlantingTreeRankRewardConfig * GetPlantingTreeRankRewardCfg(int rank);
	int GetPlantingTreeTreeLivingTime() { return m_planting_tree_tree_living_time; }
	int GetPlantingTreeMaxWateringTimes() { return m_planting_tree_max_watering_times; }

	// 充值排行2奖励
	int GetChongzhiRank2CfgCount();
	const RandActivityChongzhiRank2Cfg::ConfigItem * GetChongzhiRank2RewardCfg(int user_rank, int chongzhi);

	// 消费排行2奖励
	int GetConsumeRank2CfgCount();
	const RandActivityConsumeGoldRank2Cfg::ConfigItem * GetConsumeGoldRank2RewardCfg(int user_rank, int consume);

	// 登录活跃有礼
	const RandActivityLoginActiveGiftCfg::GiftCfg * GetLoginActiveGiftCfg(int gift_type, int seq);

	// 疯狂礼包
	const RandActivityCrazyGiftCfg::GiftCfg * GetCrazyGiftCfg(int gift_type, int seq);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitLuckyRollCfg(TiXmlElement *RootElement);
	int InitDayChongZhiFanLiCfg(TiXmlElement *RootElement);
	int InitDayConsumeGoldCfg(TiXmlElement *RootElement);
	int InitServerPanicBuyCfg(TiXmlElement *RootElement);
	int InitPersonalPanicBuyCfg(TiXmlElement *RootElement);
	int InitChongzhiRankRewardCfg(TiXmlElement *RootElement);
	int InitConsumeGoldRankRewardCfg(TiXmlElement *RootElement);
	int InitEquipStrengthenRewardCfg(TiXmlElement *RootElement);
	int InitChestshopRewardCfg(TiXmlElement *RootElement);
	int InitTotalConsumeGoldRewardCfg(TiXmlElement *RootElement);
	int InitDayActiveDegreeRewardCfg(TiXmlElement *RootElement);
	int InitStoneUplevelRewardCfg(TiXmlElement *RootElement);
	int InitXiannvChanmianUplevelRewardCfg(TiXmlElement *RootElement);
	int InitMountUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitQibingUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitMentalityTotalLevelRewardCfg(TiXmlElement *RootElement);
	int InitWingUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitDayOnlineGiftCfg(TiXmlElement *RootElement);
	int InitQuanminQifuRewardCfg(TiXmlElement *RootElement);
	int InitXianmengBipinRewardCfg(TiXmlElement *RootElement);
	int InitXianmengJueQiRewardCfg(TiXmlElement *RootElement);
	int InitLoginGiftRewardCfg(TiXmlElement *RootElement);
	int InitShouYouYuXiangRewardCfg(TiXmlElement *RootElement);
	int InitRankBipinRewordCfg(TiXmlElement *RootElement);
	int InitAllBipinRewordCfg(TiXmlElement *RootElement);
	int InitChargeRepaymentCfg(TiXmlElement *RootElement);
	int InitSingleChargeCfg(TiXmlElement *RootElement);
	int InitCornucopiaCfg(TiXmlElement *RootElement);
	int InitDanbiChongzhiCfg(TiXmlElement *RootElement);
	int InitTotalChargeDayCfg(TiXmlElement *RootElement);
	int InitTomorrowRewardCfg(TiXmlElement *RootElement);
	int InitDayChongzhiRankCfg(TiXmlElement *RootElement);
	int InitDayConsumeRankCfg(TiXmlElement *RootElement);
	int InitTotalChongzhiCfg(TiXmlElement *RootElement);
	int InitTimeLimitExchangeEquiCfg(TiXmlElement *RootElement);
	int InitTimeLimitExchangeJLCfg(TiXmlElement *RootElement);
	int InitLevelLotteryOtherCfg(TiXmlElement *RootElement);
	int InitLevelLotteryConsumeCfg(TiXmlElement *RootElement);
	int InitLevelLotteryRewardCfg(TiXmlElement *RootElement);
	int InitLevelLotteryTotalTimesCfg(TiXmlElement *RootElement);
	int InitNiuEggCfg(TiXmlElement *RootElement);
	int InitZhenbaogeCfg(TiXmlElement *RootElement);
	int InitChargeRewardGold(TiXmlElement *RootElement);
	int InitMiJingXunBaoCfg(TiXmlElement *RootElement);
	int InitMiJingXunBaoRewardCfg(TiXmlElement *RootElement);
	int InitJiSuChongZhanCfg(TiXmlElement *RootElement);
	int InitMoneyTreeCfg(TiXmlElement *RootElement);
	int InitDailyLoveCfg(TiXmlElement *RootElement);
	int InitKingDrawLevelCfg(TiXmlElement *RootElement);
	int InitKingDrawReturnRewardCfg(TiXmlElement *RootElement);
	int InitTotalChongzhi3Cfg(TiXmlElement *RootElement);
	int InitAppearacePassiveRankCfg(TiXmlElement *RootElement);
	int InitAppearaceRankCfg(TiXmlElement *RootElement);
	int InitAnyMonsterDropCfg(TiXmlElement *RootElement);
	int InitTotalChongzhi4Cfg(TiXmlElement *RootElement);
	int InitMineInfoCfg(TiXmlElement *RootElement);
	int InitMineServerRewardCfg(TiXmlElement *RootElement);
	int InitGuaGuaCfg(TiXmlElement *RootElement);
	int InitGuaGuaAccRewardCfg(TiXmlElement *RootElement);
	int InitTianMingDivinationRewardCfg(TiXmlElement *RootElement);
	int InitTianMingDivinationGoldConsumeCfg(TiXmlElement *RootElement);
	int InitFanFanItemInfoCfg(TiXmlElement *RootElement);
	int InitFanFanWordInfoCfg(TiXmlElement *RootElement);
	int InitFanFanBaodiCfg(TiXmlElement *RootRlement);
	int InitContinueChongzhiRewardCfg(TiXmlElement *RootElement);
	int InitContinueChongzhiRewardChuCfg(TiXmlElement *RootElement);
	int InitContinueChongzhiRewardGaoCfg(TiXmlElement *RootElement);
	int InitContinueConsumeRewardCfg(TiXmlElement *RootElement);
	int InitArmyDayExchangeFlagCfg(TiXmlElement *RootElement);
	int InitArmyDayExchangeItemCfg(TiXmlElement *RootElement);
	int InitCirculationChongzhiRewardCfg(TiXmlElement *RootElement);
	int InitExtremeLuckyDrawConsumeCfg(TiXmlElement *RootElement);
	int InitExtremeLuckyDrawRewardCfg(TiXmlElement *RootElement);
	int InitExtremeLuckyDrawReturnRewardCfg(TiXmlElement *RootElement);
	int InitMiJingXunBao2Cfg(TiXmlElement *RootElement);
	int InitMoneyTree2Cfg(TiXmlElement *RootElement);
	int InitNationalDayCfg(TiXmlElement *RootElement);
	int InitZhenbaoge2Cfg(TiXmlElement *RootElement);
	int InitPromotingPositionOutsideCfg(TiXmlElement *RootElement);
	int InitPromotingPositionInsideCfg(TiXmlElement *RootElement);
	int InitPromotingReturnRewardCfg(TiXmlElement *RootElement);
	int InitBlackMarketCfg(TiXmlElement *RootElement);
	int InitTreasuresMallCfg(TiXmlElement *RootElement);
	int InitTreasuresMallExchangeCfg(TiXmlElement *RootElement);
	int InitOpenServerRewardCfg(TiXmlElement *RootElement);
	int InitNewCornucopiaCfg(TiXmlElement *RootElement);
	int InitNewCornucopiaTotalCfg(TiXmlElement *RootElement);
	int InitItemCollectionRewardCfg(TiXmlElement *RootElement);
	int InitExpRefineRewardCfg(TiXmlElement *RootElement);
	int InitRedEnvelopeGift(TiXmlElement *RootElement);
	int InitMarryMeCfg(TiXmlElement *RootElement);
	int InitGoldenPigOtherCfg(TiXmlElement *RootElement);
	int InitGoldenPigRewardCfg(TiXmlElement *RootElement);
	int InitOpenServerInvestOtherCfg(TiXmlElement *RootElement);
	int InitOpenServerInvestRewardCfg(TiXmlElement *RootElement);
	int InitSingleChongZhiRewardCfg(TiXmlElement *RootElement);
	int InitXianyuanTreasCfg(TiXmlElement *RootElement);
	int InitRushBuyingPhaseCfg(TiXmlElement *RootElement);
	int InitSingleChargeCfg2(TiXmlElement *RootElement);
	int InitSingleChargeCfg3(TiXmlElement *RootElement);
	int InitSingleChargeCfg4(TiXmlElement *RootElement);
	int InitSingleChargeCfg5(TiXmlElement *RootElement);
	int InitMapHuntCityCfg(TiXmlElement *RootElement);
	int InitMapHuntRouteCfg(TiXmlElement *RootElement);
	int InitMapHuntServerRewardCfg(TiXmlElement *RootElement);
	int InitLightTowerExploreCfg(TiXmlElement *RootElement);
	int InitLightTowerExploreExternCfg(TiXmlElement *RootElement);
	int InitLightTowerExploreServerCfg(TiXmlElement *RootElement);
	int InitNewTotalChongzhiCfg(TiXmlElement *RootElement);
	int InitMagicShopCfg(TiXmlElement *RootElement);
	int InitLimitTimeRebateCfg(TiXmlElement *RootElement);
	int InitLimitTimeGiftCfg(TiXmlElement *RootElement);
	int InitHaloUpgradeCfg(TiXmlElement *RootElement);
	int InitFootPrintUpgradeCfg(TiXmlElement *RootElement);
	int InitFightMountUpgradeCfg(TiXmlElement *RootElement);
	int InitShengongUpgradeCfg(TiXmlElement *RootElement);
	int InitShenyiUpgradeCfg(TiXmlElement *RootElement);
	int InitCirculationChongzhiSecondRewardCfg(TiXmlElement *RootElement);
	int InitShakeMoneyCfg(TiXmlElement *RootElement);
	int InitRmbBuyChestShopCfg(TiXmlElement *RootElement);
	int InitYaoShiUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitTouShiUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitQiLinBiUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitConsumeRewardCfg(TiXmlElement *RootElement);
	int InitChongzhiCrazyRabateCfg(TiXmlElement *RootElement);
	int InitBuyOneGetOneFreeCfg(TiXmlElement *RootElement);
	int InitConsumeForGiftCfg(TiXmlElement *RootElement);
	int InitMaskUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitXianBaoUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitLingZhuUpgradeRewardCfg(TiXmlElement *RootElement);
	int InitTimeLimitLuxuryGiftBag(TiXmlElement *RootElement);
	int InitMiJingXunBao3Cfg(TiXmlElement *RootElement);
	int InitMiJingXunBao3RewardCfg(TiXmlElement *RootElement);
	int InitHuanLeZaDanCfg(TiXmlElement *RootElement);
	int InitHuanLeZaDanRewardCfg(TiXmlElement *RootElement);
	int InitHuanLeYaoJiangCfg(TiXmlElement *RootElement);
	int InitHuanLeYaoJiangRewardCfg(TiXmlElement *RootElement);
	int InitItemCollectionSecondRewardCfg(TiXmlElement *RootElement);
	int InitExpenseNiceGiftRewardCfg(TiXmlElement *RootElement);
	int InitExpenseNiceGiftNumCfg(TiXmlElement *RootElement);
	int InitExpenseNiceGiftGrandTotalRewardCfg(TiXmlElement *RootElement);
	int InitGrandTotalChargeCfg(TiXmlElement * RootElement);
	int InitContinueChargeRewardChuCfg(TiXmlElement * RootElement);
	int InitTotalChongzhi5Cfg(TiXmlElement * RootElement);
	int InitHuanLeYaoJiang2Cfg(TiXmlElement *RootElement);
	int InitHuanLeYaoJiang2RewardCfg(TiXmlElement *RootElement);
	int InitLingChongUpgradeCfg(TiXmlElement *RootElement);
	int InitLingGongUpgradeCfg(TiXmlElement *RootElement);
	int InitLingQiUpgradeCfg(TiXmlElement *RootElement);
	int InitOfflineSingleChargeCfg0(TiXmlElement *RootElement);
	int InitOfflineSingleChargeCfg1(TiXmlElement *RootElement);
	int InitOfflineSingleChargeCfg2(TiXmlElement *RootElement);
	int InitOfflineTotalChargeCfg0(TiXmlElement *RootElement);
	int InitOfflineTotalChargeCfg1(TiXmlElement *RootElement);
	int InitOfflineTotalChargeCfg2(TiXmlElement *RootElement);
	int InitLoginGiftRewardCfg_0(TiXmlElement *RootElement);
	int InitLoginGiftRewardCfg_1(TiXmlElement *RootElement);
	int InitLoginGiftRewardCfg_2(TiXmlElement *RootElement);
	int InitExpenseNiceGift2RewardCfg(TiXmlElement *RootElement);
	int InitExpenseNiceGift2NumCfg(TiXmlElement *RootElement);
	int InitExpenseNiceGift2GrandTotalRewardCfg(TiXmlElement *RootElement);
	int InitPlantingTreeRankRewardCfg(TiXmlElement *RootElement);
	int InitChongzhiRank2RewardCfg(TiXmlElement *RootElement);
	int InitConsumeGoldRank2RewardCfg(TiXmlElement *RootElement);
	int InitLoginActiveGiftCfg(TiXmlElement *RootElement);
	int InitCrazyGiftCfg(TiXmlElement *RootElement);

	RandActivityLuckyRollCfg m_luckyroll_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityDayChongZhiFanLiCfg m_day_chongzhi_fanli_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityServerPanicBuyCfg m_server_panic_buy_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_personal_panic_buy_cfg_stage_count;
	RandActivityPersonalPanicBuyCfg m_personal_panic_buy_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	RandActivityDayConsumeGoldCfg m_day_consume_gold_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityChestShopCfg m_chestshop_reward_cfg;
	RandActivityStoneUplevelCfg m_stone_uplevel_cfg;
	RandActivityChongzhiRankCfg m_chongzhi_rank_reward_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityConsumeGoldRankCfg m_consume_gold_rand_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityEquipStrengthenCfg m_strengthen_reward_cfg;
	RandActivityTotalConsumeGoldCfg m_diff_total_consume_gold_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	
	RandActivityDayActiveDegreeCfg m_day_active_degree_reward_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityXiannvChanmianUplevelCfg m_xiannv_chanmian_uplevel_cfg;
	RandActivityMountUpgradeCfg m_mount_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityQibingUpgradeCfg m_qibing_upgrade_cfg;
	RandActivityMentalityTotalLevelCfg m_mentality_total_level_cfg;
	RandActivityWingUpgradeCfg m_wing_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityQuanminQifuCfg m_quanmin_qifu_cfg;
	RandActivityXianmengBipinCfg m_xianmeng_bipin_cfg;
	RandActivityXianmengJueQiCfg m_xianmeng_jueqi_cfg;
	RandActivityLoginGiftCfg m_login_gift_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityShouYouYuXiangCfg m_shouyou_yuxiang_cfg;
	
	int m_consume_gold_fanli_rate;
	RandActivityKillBossCfg m_kill_boss_reward_cfg;
	RandActivityDayOnlineGiftCfg m_day_online_gift_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	int m_chestshop_discount;
	int m_quanmin_qifu_discount;

	int m_rank_bipin_cfg_count;
	RandActivityRankBipinCfg m_rank_bipin_cfglist[RAND_ACTIVITY_BIPIN_ACTIVITY_MAX_COUNT];

	int m_all_bipin_cfg_count;
	RandActivityAllBipinCfg m_all_bipin_cfglist[RAND_ACTIVITY_BIPIN_ACTIVITY_MAX_COUNT];

	RandActivityChargeRepaymentCfg m_charge_repayment_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivitySingleChargeCfg m_single_charge_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_cornucopia_max_lun;
	RandActivityCornucopiaCfg m_cornucopia_cfglist[RAND_ACTIVITY_CORNUCOPIA_MAX_LUN + 1];
	
	//单笔充值奖励
	RandActivityDanbiChongzhiDayDiffCfg m_diff_danbi_chongzhi_day_cfglist[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	UNSTD_STATIC_CHECK(RAND_ACTIVITY_TOTAL_CHARGE_DAY_CFG_MAX_SEQ < 16);

	int m_total_charge_day_max_seq;
	RandActivityTotalChargeDayCfg m_total_charge_day_cfglist[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_tomorrow_reward_need_active_degree;
	int m_tomorrow_reward_cfg_total_weight;
	int m_tomorrow_reward_cfg_count;
	RandActivityTomorrowRewardCfg m_tomorrow_reward_cfglist[RAND_ACTIVITY_TOMORROW_REWARD_CFG_MAX_COUNT];

	int m_person_rank_bipin_activity_map[PERSON_RANK_TYPE_MAX];

	// 每日充值排行
	RandActivityDayChongzhiRankRewardDiffConfig m_diff_daychongzhirank_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 每日消费排行
	RandActivityDayConsumeRankRewardDiffConfig m_diff_dayconsume_rank_reward_cfglist[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	
	//累计充值
	RandActivityTotalChargeRewardConfig m_diff_totalcharge_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//限时--积分兑换稀有装备
	RandActivityTimeLimitExchangeConfig m_time_limit_exchange_equi_list[TIME_LIMIT_EXCHANGE_ITEM_COUNT];
	RandActivityTimeLimitExchangeConfig m_time_limit_exchange_jl_list[TIME_LIMIT_EXCHANGE_ITEM_COUNT];

	//金银塔抽奖活动
	int m_level_lottery_max_level;											// 金银塔抽奖活动，最大层数
	int m_level_lottery_consume_gold_level_list[RA_LEVEL_LOTTERY_MAX_LEVEL_LIMIT + 1];

	ItemID m_level_lottery_consume_item;									// 金银塔10抽代替道具
	int m_level_lottery_cfg_list_count;										// 金银塔抽奖活动，配置数量
	RandActivityAdditionLotteryConfig m_level_lottery_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	RandActivityLevelLotteryOtherCfg m_level_lottery_other_cfg;				// 金银塔其他配置

	std::map<int, std::map<int, RandActivityLevelLotteryTotalTimesCfg> > m_level_lottery_total_times_map; // 金银塔累计次数奖励
	 
	//充值扭蛋活动
	int m_niu_egg_need_charge;												// 扭蛋一次所需充值额度

	int m_niu_egg_chou_total_weight;
	int m_niu_egg_chou_reward_cfg_count;
	RandActivityNiuEggChouRewardConfig m_niu_egg_chou_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 扭蛋抽奖物品列表

	int m_niu_egg_server_reward_cfg_count;
	RandActivityNiuEggServerRewardConfig m_niu_egg_server_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];// 扭蛋全服奖励物品列表

	//珍宝阁
	int m_zhenbaoge_reflush_gold;																				// 珍宝阁刷新一次消耗元宝
	int m_zhenbaoge_auto_flush_times;																			// 珍宝阁一键刷新的次数
	ItemConfigData m_zhenbaoge_all_buy_reward;																	// 珍宝阁全购买赠送礼包
	RandActivityZhenBaoGeFlushRewardCfg m_zhenbaoge_flush_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 珍宝阁刷新奖励

	int m_zhenbaoge_auto_add_cfg_count;																			// 珍宝阁自增权重配置数量
	RandActivityZhenBaoGeAddWeightDayCfg m_zhenbaoge_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_zhenbaoge_max_seq;
	RandActivityZhenBaoGeDayCfg m_zhenbaoge_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM + 1];				// 珍宝阁刷新物品列表

	int m_zhenbaoge_reward_max_seq;
	RandActivityZhenBaoGeServerDayCfg m_zhenbaoge_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM + 1];   // 珍宝阁全服礼包列表

	//充值返元宝
	typedef std::vector<RandActivityChargeRewardGoldConfig> ChargeRewardGoldVec;
	ChargeRewardGoldVec m_charge_reward_gold_vec;

	//秘境寻宝
	int m_mijingxunbao_once_gold;																			//秘境寻宝淘宝一次消耗非绑定元宝      
	int m_mijingxunbao_tentimes_gold;																		//秘境寻宝淘宝十次消耗非绑定元宝  
	int m_mijingxunbao_fifthtimes_gold;																		//秘境寻宝淘宝五十次消耗非绑定元宝  
	int m_mijingxunbao_interval;																			//秘境寻宝淘宝免费时间间隔(分钟)
	int m_add_weight_tao_times;																				//秘境寻宝增加权重需要淘不到珍稀物品次数
	int m_mijingxunbao_fifthtimes_item_id;																	//秘境寻宝淘宝五十次消耗物品 

	int m_mijingxunbao_auto_add_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];																	// 秘境寻宝自增权重配置数量
	RandActivityMiJingXunBaoAddWeightCfgList m_mijingxunbao_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	
	int m_mijingxunbao_reward_cfg_count;																	
	RandActivityMiJingXunBaoRewardDayCfg m_mijingxunbao_reward_list_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		//秘境寻宝累抽奖励

	int m_mijingxunbao_max_seq_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMiJingXunBaoCfgList m_mijingxunbao_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 秘境寻宝物品列表

	//急速冲战
	RandActivityJiSuChongZhanCfg m_jisuchongzhan_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 急速冲战奖励配置表

	//摇钱树
	int m_rock_money_tree_need_gold;												// 摇钱树一次需要的元宝
	int m_money_tree_init_pool_gold;												// 摇钱树奖池初始金额
	int m_money_tree_into_pool;														// 摇钱树一次进入奖池的元宝
	int m_money_tree_free_times;													// 摇钱树 免费次数
	int m_money_tree_free_interval;													// 摇钱树 免费间隔
	ItemID m_money_tree_consume_item;												// 摇钱树10次顶替道具

	int m_money_tree_max_stage;														// 摇钱树 最大段数

	int m_money_tree_total_weight_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	int m_money_tree_item_reward_total_weight_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	int m_money_tree_reward_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMoneyTreeRewardCfgList m_money_tree_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 摇钱树抽奖物品列表

	int m_money_tree_server_reward_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMoneyTreeServerRewardCfgList m_money_tree_server_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];  // 摇钱树全服物品列表

	// 每日爱一次(首充返元宝百分比)
	RandActivityDailyLoveConfig m_daily_love_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		//每日一爱配置

	// 陛下请翻牌
	int m_kingdraw_level_chuji_consume;								// 陛下请翻牌，初级消耗配置信息
	int m_kingdraw_level_zhongji_consume;							// 陛下请翻牌，中级消耗配置信息
	int m_kingdraw_level_gaoji_consume;								// 陛下请翻牌，高级消耗配置信息
	ItemID m_king_draw_gaoji_consume_item;								// 陛下请翻牌，高级顶替道具

	RandActivityKingDrawLevelConfig m_kingdraw_level_cfg_list[RA_KING_DRAW_LEVEL_COUNT][MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 陛下请翻牌，奖励配置信息
	int m_kingdraw_return_reward_cfg_count[RA_KING_DRAW_LEVEL_COUNT];
	RandActivityKingDrawReturnRewardCfg m_kingdraw_return_reward_cfg_list[RA_KING_DRAW_LEVEL_COUNT][MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 陛下请翻牌，累抽奖励配置信息

	// 累计充值3
	RandActivityTotalCharge3Config m_total_charge_3_cfglist[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//特殊形象变身榜
	ItemConfigData m_appearance_rank_join_reward;											// 变身排行榜活动，参与奖励
	ItemConfigData m_appearance_rank_reward_list[RA_SPECIAL_APPEARANCE_RANK_MAX_COUNT + 1][MAX_ATTACHMENT_ITEM_NUM]; // 变身排行榜活动排行奖励列表

	//被动变身榜
	ItemConfigData m_appearance_passive_rank_join_reward;							// 被动变身排行榜活动，参与奖励
	ItemConfigData m_appearance_passive_rank_reward_list[RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT + 1][MAX_ATTACHMENT_ITEM_NUM];// 被动变身排行榜活动排行奖励列表

	//全场怪物掉落
	unsigned int m_any_monster_drop_limit_drop_time;						// 全场景怪物掉落活动,杀死任意怪物掉落物品的最小时间间隔
	UInt16 m_any_monster_drop_id;											// 全场景怪物掉落活动,掉落ID
	int m_any_monster_drop_day_limit_rate;									// 全场景怪物掉落活动,每日限制使用物品数量
	int m_any_monster_drop_cfg_list_count;									// 配置数量
	RandActivityAnyMonsterDropConfig m_any_monster_drop_cfg_list[RAND_ACTIVITY_ANY_MONSTER_DROP_CFG_COUNT];

	//累计充值4(新三件套)
	RandActivityTotalCharge4Config m_total_charge_4_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//趣味挖矿3333333333
	int m_mine_refresh_gold;										// 挖矿，刷新矿石所需元宝
	int m_mine_refresh_count;										// 挖矿，一次刷新出的矿石数
	int m_mine_free_times;											// 挖矿，每天免费挖矿次数
	int m_mine_server_reward_level_limit;							// 挖矿，领取全服礼包等级限制
	int m_mine_info_cfg_count;										// 挖矿，矿石信息配置数
	RandActivityMineInfoConfig m_mine_info_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];						// 挖矿，矿石类型配置
	int m_mine_server_reward_cfg_count;								// 挖矿，全服礼包配置数
	RandActivityMineServerRewardConfig m_mine_server_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 挖矿，个人礼包配置

	//	顶刮刮
	int m_guagua_free_time_interval;								// 顶刮刮，免费刮一次的间隔时间
	int m_guagua_need_gold_list[RA_GUAGUA_TYPE_MAX];				// 顶刮刮, 元宝花费列表
	std::map<int, int> m_guagua_total_weight;						// 顶刮刮, 配置总权重
	ItemID m_guagua_roll_item_id;										// 顶刮刮，30抽替代物
	int m_guagua_cfg_count;											// 顶刮刮，奖励配置数
	std::vector<RandActivityGuaGuaConfig> m_guagua_cfg_list;		// 顶刮刮，所有奖励配置信息
	std::vector<RandActivityGuaGuaAccConfig> m_guagua_acc_cfg_list;

	// 天命卜卦
	int m_tianming_free_chou_times;									// 天命卜卦, 每天免费卜卦次数
	int m_tianming_reward_total_weight;								// 天命卜卦，配置总权重
	int m_tianming_reward_max_seq;									// 天命卜卦, 奖池最大下标
	RandActivityTianMingDivinationRewardConfig m_tianming_reward_cfg_list[RAND_ACTIVITY_TIANMING_DIVINATION_REWARD_MAX_SEQ]; // 天命卜卦奖励配置信息
	RandActivityTianMingDivinationBaodiConfig m_tianming_baodi_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];				// 天命卜卦保底次数奖励

	int m_tianming_reward_add_lot_seq_count;						// 天命卜卦，竹签数量
	int m_tianming_reward_add_lot_seq_list[RA_TIANMING_LOT_COUNT];	// 天命卜卦, 可加注奖品下标数组
	int m_tianming_gold_consume_max_add_lot_times;					// 天命卜卦, 最大加注次数
	RandActivityTianMingDivinationGoldConsumeConfig m_tianming_gold_consume_cfg_list[RAND_ACTIVITY_TIANMING_DIVINATION_TOTAL_MAX_ADD_LOT_TIMES + 1];	// 天命卜卦元宝消耗信息

	// 翻翻转
	int m_fanfan_free_fan_times_per_day;							// 翻翻转，每天免费翻次数
	int m_fanfan_once_need_gold;									// 翻翻转，一次所需元宝
	int m_fanfan_refresh_need_gold;									// 翻翻转，重置所需元宝
	int m_fanfan_auto_refresh_interval;                             // 翻翻转，自动重置间隔（小时）
	int m_fanfan_word_increase_rate;								// 翻翻转，字组增长概率

	int m_fanfan_item_info_cfg_count;
	RandActivityFanFanItemDayCfg m_fanfan_item_info_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 翻翻转，物品信息配置

	int m_fanfan_word_info_cfg_count;
	RandActivityFanFanWordDayCfg m_fanfan_word_info_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 翻翻转，字组信息配置
	
	int m_fanfan_baodi_reward_cfg_count;
	RandActivityFanFanBaodiDayConfig m_fanfan_baodi_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 翻翻转累抽奖励配置

	//连续充值
	ItemConfigData	m_continue_chongzhi_extra_reward;				// 连续充值，额外奖励
	int m_continue_chongzhi_fetch_extra_reward_need_days;			// 连续充值, 获取额外奖励所需的连续充值达标天数
	int m_continue_chongzhi_max_day_index;							// 连续充值，最大天数下标
	RandActivityContinueChongzhiRewardConfig m_continue_chongzhi_reward_cfg_list[RA_CONTINUE_CHONGZHI_MAX_DAY_INDEX + 1];

	//连充特惠初
	std::vector<RandActivityContinueChongzhiRewardConfig> m_continue_chongzhi_reward_cfg_vec_chu;

	//连充特惠高
	std::vector<RandActivityContinueChongzhiRewardConfig> m_continue_chongzhi_reward_cfg_vec_gao;

	//连续消费
	int m_continue_consume_other_day_cfg_count;
	RandActivityContinueConsumeOtherDayCfg m_continue_consume_other_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 连续消费，其他配置
	int m_continue_consume_max_reward_day_cfg_count;																	// 连续消费，最大天数下标
	RandActivityContinueConsumeRewardDayCfg m_continue_consume_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//军歌嘹亮
	RandActivityArmyDayExchangeFlagConfig m_army_day_exchange_flag_cfg_list[RA_ARMY_DAY_ACTIVE_DEGREE_EXCHANGE_NUM];			// 军歌嘹亮 活跃度兑换旗帜
	RandActivityArmyDayExchangeItemConfig m_army_day_exchange_item_cfg_list[RA_ARMY_DAY_ARMY_SIDE_NUM];							// 军歌嘹亮 旗帜兑换物品
	ItemConfigData m_army_day_win_side_reward;										// 军歌嘹亮 胜出方奖励

	//循环充值
	int m_circulation_chongzhi_max_reward_count;						// 循环充值，可领取奖励数
	RandActivityCirculationChongzhiRewardConfig m_circulation_chongzhi_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//至尊幸运
	int m_extreme_lucky_flush_consume_glod;													// 刷新所需元宝
	int m_extreme_lucky_free_draw_times;
	RandActivityExtremeLuckyDrawConsumeConfig  m_extreme_lucky_draw_consume_gold_list[RA_EXTREME_LUCKY_DRAW_CONSUME_GOLD_CFG_COUNT];		//抽奖次数对应消耗元宝

	int m_extreme_lucky_reward_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	int m_extreme_lucky_total_weight_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];													// 抽奖物品总权重
	RandActivityExtremeLuckyRewardCfg m_extreme_lucky_draw_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];						//抽奖物品
	int m_extreme_lucky_return_reward_cfg_count;																					//返利配置數
	RandActivityExtremeLuckyReturnRewardCfg m_extreme_lucky_return_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			//返利配置

	//秘境寻宝2
	int m_mijingxunbao2_once_gold;																			//秘境寻宝淘宝一次消耗非绑定元宝      
	int m_mijingxunbao2_tentimes_gold;																		//秘境寻宝淘宝十次消耗非绑定元宝  
	int m_mijingxunbao2_fifthtimes_gold;																	//秘境寻宝淘宝五十次消耗非绑定元宝  
	int m_mijingxunbao2_interval;																			//秘境寻宝淘宝免费时间间隔(分钟)
	int m_add_weight_tao2_times;																			//秘境寻宝增加权重需要淘不到珍稀物品次数
	int m_mijingxunbao2_fifthtimes_item_id;																	//秘境寻宝淘宝五十次消耗物品 

	int m_mijingxunbao2_auto_add_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];																	// 秘境寻宝自增权重配置数量
	RandActivityMiJingXunBaoAddWeightCfgList m_mijingxunbao2_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];


	int m_mijingxunbao2_max_seq_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMiJingXunBaoCfgList m_mijingxunbao2_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 秘境寻宝物品列表

	//摇钱树2
	int m_rock_money_tree2_need_gold;												// 摇钱树一次需要的元宝
	int m_money_tree2_init_pool_gold;												// 摇钱树奖池初始金额
	int m_money_tree2_into_pool;													// 摇钱树一次进入奖池的元宝

	int m_money_tree2_max_stage;														// 最大段数

	int m_money_tree2_total_weight_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	int m_money_tree2_item_reward_total_weight_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	int m_money_tree2_reward_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMoneyTreeRewardCfgList m_money_tree2_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 摇钱树抽奖物品列表

	int m_money_tree2_server_reward_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMoneyTreeServerRewardCfgList m_money_tree2_server_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];  // 摇钱树全服物品列表

	//欢度国庆
	int m_national_day_cfg_count;																			//兑换配置个数
	RandActivityNationalDayConfig m_national_day_exchange_cfg_list[RA_NATIONAL_DAY_EXCHANGE_CFG_COUNT];		//欢度国庆兑换配置列表

	//珍宝阁2
	int m_zhenbaoge2_reflush_gold;																				// 珍宝阁刷新一次消耗元宝
	int m_zhenbaoge2_auto_flush_times;																			// 珍宝阁一键刷新的次数
	ItemConfigData m_zhenbaoge2_all_buy_reward;																	// 珍宝阁全购买赠送礼包

	int m_zhenbaoge2_auto_add_cfg_count;																			// 珍宝阁自增权重配置数量
	RandActivityZhenBaoGeAddWeightDayCfg m_zhenbaoge2_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_zhenbaoge2_max_seq;
	RandActivityZhenBaoGeDayCfg m_zhenbaoge2_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM + 1];						// 珍宝阁刷新物品列表

	int m_zhenbaoge2_reward_max_seq;
	RandActivityZhenBaoGeServerDayCfg m_zhenbaoge2_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM + 1];   // 珍宝阁全服礼包列表

	// 步步高升
	int m_promoting_position_free_play_interval;						// 步步高升，免费抽时间间隔（小时）
	ItemID m_promoting_position_10_times_use_item;						// 步步高升，10抽替代物品
	int m_promoting_position_extra_time_per_chongzhi_gold;				// 步步高升，获取一次额外抽奖次数的抽奖金额
	int m_promoting_position_play_once_gold;							// 步步高升，单抽所需元宝
	int m_promoting_position_10_times_gold;								// 步步高升，10抽所需元宝

	int m_promoting_position_outside_max_seq;
	RandActivityPromotingPositionConfig m_promoting_position_outside_cfg_list[RA_PROMOTING_POSITION_OUTSIDE_REWARD_MAX_SEQ + 1];		// 步步高升，外圈奖励配置
	RandActivityPromotingPositionBaodiCfg m_promoting_position_outside_baodi_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 步步高升，保底奖励配置

	int m_promoting_position_inside_max_seq;
	RandActivityPromotingPositionConfig m_promoting_position_inside_cfg_list[RA_PROMOTING_POSITION_INSIDE_REWARD_MAX_SEQ + 1];			// 步步高升，内圈奖励配置
	RandActivityPromotingPositionBaodiCfg m_promoting_position_inside_baodi_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 步步高升，保底奖励配置

	int m_promoting_position_reward_cfg_count;
	RandActivityPromotingPositionRewardCfg m_promoting_position_reward_cfg_list[RA_PROMOTION_POSITION_REWARD_CFG_MAX_COUNT];			// 步步高升，抽奖次数返利配置

	// 黑市竞拍
	RandActivityBlackMarketConfig m_black_market_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 黑市拍卖配置

	// 珍宝商城
	RandActivityTreasuresMallBuyConfig m_treasures_mall_buy_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityTreasuresMallExchangeConfig m_treasures_mall_exchange_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 开服活动
	std::map<int, RandActivityOpenServerRewardConfig> m_openserver_reward_map;

	// 新聚宝盆
	int m_new_cornucopia_percent;
	RandActivityNewCornucopiaConfig m_new_cornucopia_cfg_list[RAND_ACTIVITY_NEW_CORNUCOPIA_CFG_COUNT_MAX];
	RandActivityNewCornucopiaTotalConfig m_new_cornucopia_total_cfg_list[RAND_ACTIVITY_NEW_CORNUCOPIA_TOTAL_CFG_COUNT_MAX];
	
	// 集字活动
	RandActivityItemCollectionRewardCfg m_item_collection_reward_cfg;

	// 经验炼制
	int m_exp_refine_stage_count;
	RandActivityExpRefineRewardStageCfg m_exp_refine_stage_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 红包好礼
	RandActivityRedEnvelopeGiftCfg m_red_envelope_gift_cfg;

	// 我们结婚吧
	int m_marry_me_reward_title_count;
	std::vector<RandActivityMarryMeCfg> m_marryme_cfg_vec;

	// 金猪召唤
	RandActivityGoldenPigOtherCfg m_golden_pig_other_cfg;
	std::vector<RandActivityGoldenPigRewardCfg> m_golden_pig_reward_vec_list[RandActivityGoldenPigOtherCfg::GOLDEN_PIG_SUMMON_TYPE_MAX_COUNT];

	// 开服投资
	RandActivityOpenServerInvestOtherCfg m_openserver_invest_other_cfg[RandActivityOpenServerInvestOtherCfg::MAX_INVEST_TYPE];
	RandActivityOpenServerInvestRewardCfg m_openserver_invest_reward_cfg[RandActivityOpenServerInvestOtherCfg::MAX_INVEST_TYPE][RAND_ACTIVITY_OPEN_SERVER_INVEST_MAX_COUNT];

	// 单返豪礼
	RandActivitySingleChongZhiRewardCfg m_single_chongzhi_cfg;

	// 聚划算
	int m_xianyuan_treas_buy_limit_day;										// 仙缘宝库购买天数限制
	ItemConfigData m_xianyuan_treas_all_buy_reward;							// 仙缘宝库全购买赠送礼包 
	int m_xianyuan_treas_cfg_count;
	RandActivityXianyuanTreasConfig m_xianyuan_treas_cfg_list[RAND_ACTIVITY_XIANYUAN_TREAS_CFG_COUNT];	// 仙缘宝库

	// 限时秒杀
	int m_rush_buying_duration;												// 限时秒杀-抢购持续时间（分钟）
	RandActivityRushBuyingPhaseDayConfig m_rush_buying_phase_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 极速冲战2
	RandActivitySingleChargeCfg m_single_charge_cfg2[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 极速冲战3
	RandActivitySingleChargeCfg m_single_charge_cfg3[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 极速冲战4
	RandActivitySingleChargeCfg m_single_charge_cfg4[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 极速冲战5
	RandActivitySingleChargeCfg m_single_charge_cfg5[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//地图寻宝
	int m_map_hunt_free_xunbao_count;																		//每天免费次数
	int m_map_hunt_free_flush_interval;																		//自动刷新间隔（分钟）
	int m_map_hunt_xunbao_glod;																				//寻宝所需元宝
	int m_map_hunt_flush_gold;																				//刷新所需元宝
	int m_map_hunt_total_city_weight_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];							//城市总权重

	RandActivityMapHuntCityConfig m_map_hunt_city_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];						//寻宝地图城市配置
	RandActivityMapHuntRouteConfig m_map_hunt_route_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];					//地图寻宝路线配置
	RandActivityMapHuntServerRewardConfig m_map_hunt_server_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			//全服奖励配置

	//灯塔寻宝
	int m_light_tower_explore_one_gold;					//寻宝一次所需元宝
	int m_light_tower_explore_ten_gold;					//寻宝十次所需元宝

	RandActivityLightTowerExploreConfig m_light_tower_explore_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];								//灯塔寻宝
	RandActivityLightTowerExploreExternConfig m_light_tower_explore_extern_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			//每层额外奖励
	RandActivityLightTowerExploreServerConfig m_light_tower_explore_server_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			//灯塔寻宝全服奖励

	//新累计充值
	RandActivityNewTotalChargeRewardConfig m_diff_new_totalcharge_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//幻装商店
	std::vector<RandActivityMagicShopConfig> m_magic_shop_cfg_list;

	//限时反馈
	RandActivityLimitTimeRebateCfg m_limit_time_rebate_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 限时礼包
	RandActivityLimitTimeGiftCfg m_limit_time_gift_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 坐骑、羽翼、光环、足迹、战斗坐骑、神弓、神翼进阶
	RandActivityUpgradeCfg m_halo_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityUpgradeCfg m_footprint_upgarde_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityUpgradeCfg m_fight_mount_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityUpgradeCfg m_shengong_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityUpgradeCfg m_shenyi_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_circulation_chongzhi_2_need_chongzhi;																			//循环充值2所需充值数
	std::vector<RandActivityCirculationChongzhiSecondRewardCfg> m_circulation_chongzhi_2_reward_cfg_vec;				//循环充值2配置

	// 疯狂摇钱树
	RandActivityShakeMoneyConfig m_shakemoney_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 疯狂摇钱树

	// 每日一爱2
	RandActivityDailyLoveConfig m_daily_love_2_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 腰饰
	RandActivityYaoShiUpgradeCfg m_yaoshi_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 头饰
	RandActivityTouShiUpgradeCfg m_toushi_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 麒麟臂
	RandActivityQiLinBiUpgradeCfg m_qilinbi_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// RMB购买
	RandActivityRmbBuyChestShopOpenDayCfg m_rmb_buy_ches_shop_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 消费返礼
	int m_consume_reward_stage_cfg_count;
	RandActivityConsumeRewardCfg m_consume_reward_stage_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 狂返元宝配置
	RandActivityChongzhiCrazyRebateStageConfig m_chongzhi_crazy_rebate_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 买一送一配置
	RandActivityBuyOneGetOneFreeConfig m_buy_one_get_one_free_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 消费换大礼
	int m_consume_for_gift_points_per_gold;								// 消费换大礼，每个元宝换几个积分
	std::map<int, int> m_consume_for_gift_item_count_map;
	std::vector<RandActivityConsumeForGiftItemConfig> m_consume_for_gift_item_cfg_list;

	// 面具
	RandActivityMaskUpgradeCfg m_mask_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 仙宝
	RandActivityXianBaoUpgradeCfg m_xianbao_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 灵珠
	RandActivityLingZhuUpgradeCfg m_lingzhu_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 限时豪礼
	RandActivityLimitTimeLuxuryGiftBagCfg m_limit_time_luxury_gift_bag_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//秘境寻宝3
	int m_mijingxunbao3_once_gold;																			//秘境寻宝淘宝一次消耗非绑定元宝      
	int m_mijingxunbao3_tentimes_gold;																		//秘境寻宝淘宝十次消耗非绑定元宝  
	int m_mijingxunbao3_thirtytimes_gold;																	//秘境寻宝淘宝三十次消耗非绑定元宝  
	int m_mijingxunbao3_interval;																			//秘境寻宝淘宝免费时间间隔(分钟)
	int m_add_weight_tao3_times;																			//秘境寻宝增加权重需要淘不到珍稀物品次数
	int m_mijingxunbao3_thirtytimes_item_id;																	//秘境寻宝淘宝三十次消耗物品 
	int m_mijingxunbao3_free_times;																			//秘境寻宝3免费抽奖次数

	int m_mijingxunbao3_auto_add_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];						// 秘境寻宝自增权重配置数量
	RandActivityMiJingXunBaoAddWeightCfgList m_mijingxunbao3_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_mijingxunbao3_reward_cfg_count;
	RandActivityMiJingXunBaoRewardDayCfg m_mijingxunbao3_reward_list_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		//秘境寻宝累抽奖励

	int m_mijingxunbao3_daily_cfg_max_count;				
	int m_mijingxunbao3_max_seq_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMiJingXunBaoCfgList m_mijingxunbao3_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 秘境寻宝物品列表

	//欢乐砸蛋
	int m_huanlezadan_once_gold;																			//欢乐砸蛋淘宝一次消耗非绑定元宝      
	int m_huanlezadan_tentimes_gold;																		//欢乐砸蛋淘宝十次消耗非绑定元宝  
	int m_huanlezadan_thirtytimes_gold;																		//欢乐砸蛋淘宝三十次消耗非绑定元宝  
	int m_huanlezadan_interval;																				//欢乐砸蛋淘宝免费时间间隔(分钟)
	int m_huanlezadan_add_weight_tao_times;																	//欢乐砸蛋增加权重需要淘不到珍稀物品次数
	int m_huanlezadan_thirtytimes_item_id;																	//欢乐砸蛋淘宝三十次消耗物品 
	int m_huanlezadan_free_times;																			//欢乐砸蛋免费抽奖次数
	 
	int m_huanlezadan_auto_add_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];						// 欢乐砸蛋自增权重配置数量
	RandActivityMiJingXunBaoAddWeightCfgList m_huanlezadan_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_huanlezadan_reward_cfg_count;
	RandActivityMiJingXunBaoRewardDayCfg m_huanlezadan_reward_list_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		//欢乐砸蛋累抽奖励

	int m_huanlezadan_daily_cfg_max_count;
	int m_huanlezadan_max_seq_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMiJingXunBaoCfgList m_huanlezadan_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 欢乐砸蛋物品列表

	//欢乐摇奖
	int m_huanleyaojiang_once_gold;																			//欢乐摇奖淘宝一次消耗非绑定元宝      
	int m_huanleyaojiang_tentimes_gold;																		//欢乐摇奖淘宝十次消耗非绑定元宝  
	int m_huanleyaojiang_thirtytimes_gold;																	//欢乐摇奖淘宝三十次消耗非绑定元宝  
	int m_huanleyaojiang_interval;																			//欢乐摇奖淘宝免费时间间隔(分钟)
	int m_huanleyaojiang_add_weight_tao_times;																//欢乐摇奖增加权重需要淘不到珍稀物品次数
	int m_huanleyaojaing_thirtytimes_item_id;																//欢乐摇奖淘宝三十次消耗物品 
	int m_huanleyaojiang_free_times;																		//欢乐摇奖免费抽奖次数

	int m_huanleyaojiang_auto_add_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];					// 欢乐摇奖自增权重配置数量
	RandActivityMiJingXunBaoAddWeightCfgList m_huanleyaojiang_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_huanleyaojiang_reward_cfg_count;																				//欢乐摇奖累抽奖励数量
	RandActivityMiJingXunBaoRewardDayCfg m_huanleyaojiang_reward_list_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		//欢乐摇奖累抽奖励

	int m_huanleyaojiang_stage_cfg_max_count;
	int m_huanleyaojiang_max_seq_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMiJingXunBaoCfgList m_huanleyaojiang_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 欢乐摇奖物品列表

	// 集月饼活动
	RandActivityItemCollectionSecondRewardCfg m_item_collection_2_reward_cfg;

	//消费好礼
	int m_expense_nice_gift_need_gold_num;																		// 消费好礼消耗元宝数量
	int m_expense_nice_gift_max_choujiang_times;																// 消费豪礼最大抽奖次数
	std::vector<RandActivityExpenseNiceGiftCfg> m_expense_nice_gift_reward_cfg_vec;								// 消费好礼奖励配置
	std::vector<RandActivityExpenseNiceGiftNumCfg> m_expense_nice_gift_num_cfg_vec;								// 消费好礼数量配置
	std::vector<RandActivityExpenseNiceGiftGrandTotal> m_expense_nice_gift_grand_total_reward_cfg_vec;			// 消费好礼累计消费奖励配置

	// 版本累计充值
	RandActivityTotalChargeRewardConfig m_grand_total_charge_reward_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 版本连续充值
	std::vector<RandActivityContinueChongzhiRewardConfig> m_continue_charge_reward_cfg_vec;

	// 累计充值5
	RandActivityTotalCharge5Config m_total_charge_5_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	//欢乐摇奖2
	int m_huanleyaojiang_2_once_gold;																			//欢乐摇奖2淘宝一次消耗非绑定元宝      
	int m_huanleyaojiang_2_tentimes_gold;																		//欢乐摇奖2淘宝十次消耗非绑定元宝  
	int m_huanleyaojiang_2_thirtytimes_gold;																	//欢乐摇奖2淘宝三十次消耗非绑定元宝  
	int m_huanleyaojiang_2_interval;																			//欢乐摇奖2淘宝免费时间间隔(分钟)
	int m_huanleyaojiang_2_add_weight_tao_times;																//欢乐摇奖2增加权重需要淘不到珍稀物品次数
	int m_huanleyaojaing_2_thirtytimes_item_id;																	//欢乐摇奖2淘宝三十次消耗物品 
	int m_huanleyaojiang_2_free_times;																			//欢乐摇奖2免费抽奖次数

	int m_huanleyaojiang_2_auto_add_cfg_count_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];						// 欢乐摇奖2自增权重配置数量
	RandActivityMiJingXunBaoAddWeightCfgList m_huanleyaojiang_2_add_weight_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	int m_huanleyaojiang_2_reward_cfg_count;																	//欢乐摇奖2累抽奖励数量
	RandActivityMiJingXunBaoRewardDayCfg m_huanleyaojiang_2_reward_list_cfg[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		//欢乐摇奖2累抽奖励

	int m_huanleyaojiang_2_stage_cfg_max_count;
	int m_huanleyaojiang_2_max_seq_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
	RandActivityMiJingXunBaoCfgList m_huanleyaojiang_2_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 欢乐摇奖2物品列表

	RandActivityLingChongUpgradeCfg m_lingchong_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];		// 灵宠进阶配置
	RandActivityLingGongUpgradeCfg m_linggong_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 灵弓进阶配置
	RandActivityLingQiUpgradeCfg m_lingqi_upgrade_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];				// 灵骑进阶配置

	RandActivityOfflineSingleChargeCfg m_offline_single_charge_cfg_0[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 线下单笔充值0
	RandActivityOfflineSingleChargeCfg m_offline_single_charge_cfg_1[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 线下单笔充值0
	RandActivityOfflineSingleChargeCfg m_offline_single_charge_cfg_2[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 线下单笔充值0
																											
	RandActivityOfflineTotalChargeCfg m_offline_total_charge_cfg_0[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 线下累计充值0
	RandActivityOfflineTotalChargeCfg m_offline_total_charge_cfg_1[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 线下累计充值1
	RandActivityOfflineTotalChargeCfg m_offline_total_charge_cfg_2[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];	// 线下累计充值2

	RandActivityLoginGiftCfg m_login_gift_cfg_0;
	RandActivityLoginGiftCfg m_login_gift_cfg_1;
	RandActivityLoginGiftCfg m_login_gift_cfg_2;

	//消费好礼2
	int m_expense_nice_gift2_roll_need_gold_num;																							// 消费好礼2抽奖所需消费元宝数量
	int m_expense_nice_gift2_max_choujiang_times;																							// 消费豪礼2最大抽奖次数
	RandActivityExpenseNiceGift2LotteryDrawCfg m_expense_nice_gift2_lottery_draw_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];			// 消费好礼2抽奖配置
	RandActivityExpenseNiceGift2NumCfg m_expense_nice_gift2_num_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];							// 消费好礼2数量配置
	RandActivityExpenseNiceGift2GrandTotal m_expense_nice_gift2_expense_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];				// 消费好礼2累计消费奖励配置

		//植树
	int m_planting_tree_tree_living_time;								// 趣味植树，树存活时间
	int m_planting_tree_max_watering_times;								// 趣味植树，一棵树最多浇水次数
	int m_planting_tree_gather_id;										// 趣味植树，采集物id
	int m_planting_tree_watering_time;									// 趣味植树，浇水(采集)花费时间
	int m_planting_tree_scene_id;										// 趣味植树，场景id
	ItemConfigData m_planting_tree_canyu_reward;						// 趣味植树，参与奖

	int m_planting_tree_rank_reward_count;								// 趣味植树，排行榜配置数
	RandActivityPlantingTreeRankRewardConfig m_planting_tree_rank_reward_cfg_list[RA_TREE_PLANTING_RANK_MAX_COUNT + 1];

	// 充值排行2
	RandActivityChongzhiRank2Cfg m_chongzhi_rank2_reward_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 消费排行2
	RandActivityConsumeGoldRank2Cfg m_consume_gold_rank2_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 登录活跃有礼配置
	RandActivityLoginActiveGiftCfg m_login_active_gift_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];

	// 疯狂礼包
	RandActivityCrazyGiftCfg m_crazy_gift_cfg_list[MAX_RAND_ACTIVITY_DAY_OPENGAMEDAY_NUM];
};

#endif
