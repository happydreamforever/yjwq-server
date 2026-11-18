#ifndef _GUILD_CONFIG_HPP_
#define _GUILD_CONFIG_HPP_

#include "servercommon/serverdef.h"
#include "servercommon/configcommon.h"
#include "servercommon/guilddef.hpp"
#include "servercommon/configbase.h"
#include "servercommon/maildef.hpp"
#include "gameworld/gamedef.h"
#include <stdlib.h>
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/struct/global/guildparam.hpp"
#include <string>

enum GUILD_MEMBER_LUCKY_COLOR
{
	GUILD_MEMBER_LUCKY_COLOR_INVALID = 0,

	GUILD_MEMBER_LUCKY_COLOR_WHITE,															// 白色
	GUILD_MEMBER_LUCKY_COLOR_GREEN,															// 绿色
	GUILD_MEMBER_LUCKY_COLOR_BLUE,															// 蓝色
	GUILD_MEMBER_LUCKY_COLOR_PURPLE,														// 紫色
	GUILD_MEMBER_LUCKY_COLOR_ORANGE,														// 橙色

	GUILD_MEMBER_LUCKY_COLOR_MAX,
};

enum GUILD_LUCKY_FACTOR_TYPE
{
	GUILD_LUCKY_FACTOR_TYPE_INVALID = 0,

	GUILD_LUCKY_FACTOR_TYPE_GUILDTASK,													// 仙盟任务加成
	GUILD_LUCKY_FACTOR_TYPE_BOSSDROP,													// 仙盟boss掉落几率
	GUILD_LUCKY_FACTOR_TYPE_FBDROP,														// 仙盟fb掉落几率

	GUILD_LUCKY_FACTOR_TYPE_MAX,
};

struct GuildOtherConfig
{
	GuildOtherConfig() : guild_create_coin(0), guild_create_item_id(0), guild_jianshe_item_id(0), guild_delate_item_id(0), guild_station_scene_id(0),
		guild_back_station_pos(0, 0), guild_lucky_zhufu_times(0), 
		guild_init_exp_1(0), creator_get_gongxian1(0), guild_init_exp_2(0), creator_get_gongxian2(0),
		box_free_up_count(0), box_up_gold(0), box_start_time(0), box_assist_max_count(0), 
		box_assist_cd(0), box_assist_cd_limit(0), box_assist_cd_gold(0), box_limit_time(0),
		totem_bless_interval(0), finish_task_totem_exp_reward(0), join_guild_level_limit(0),
		guild_call_in_level_limit(0), guild_call_in_free_time(0), guild_call_in_cost_gold(0),
		atuo_join_guild_cd(0), free_create_guild_times(0), extend_member_itemID(0), daily_relive_modulus(0), craete_guild_init_relive_times(0),
		singal_chat_max_time(0), singal_chat_interval(0), today_saizi_count(0), siai_cold_down(0), siai_mojing(0), chengyuan_event_notice_vip_level(0), 
		daily_invite_friend_succ_max_count(0)
	{
	}

	int guild_create_coin;													// 创建军团花费铜币
	int guild_create_item_id;												// 创建军团令

	int guild_jianshe_item_id;												// 军团建设令
	int guild_delate_item_id;												// 军团弹劾令
	
	int guild_station_scene_id;												// 军团驻地ID
	Posi guild_back_station_pos;											// 进入军团驻地坐标

	int guild_lucky_zhufu_times;

	int guild_init_exp_1;													// 仙盟1级初始财富
	int creator_get_gongxian1;												// 仙盟1级创建者获得贡献
	int guild_init_exp_2;													// 仙盟2级初始财富
	int creator_get_gongxian2;												// 仙盟2级创建者获得贡献

	int box_free_up_count;													// 宝箱免费升级次数
	int box_up_gold;														// 宝箱升级元宝
	int box_start_time;														// 宝箱开始时间
	int box_assist_max_count;												// 宝箱协助他人最大次数

	int box_assist_cd;														// 宝箱协助CD
	int box_assist_cd_limit;												// 宝箱协助CD限制
	int box_assist_cd_gold;													// 宝箱消除协助cd消耗元宝
	int box_limit_time;														// 宝箱重进仙盟限制时间

	int totem_bless_interval;												// 图腾祝福间隔
	int finish_task_totem_exp_reward;										// 完成全部公会任务图腾经验奖励
	int join_guild_level_limit;												// 军团功能最低等级

	int guild_call_in_level_limit;											// 公会招募等级限制
	int guild_call_in_free_time;											// 公会招募免费次数
	int guild_call_in_cost_gold;											// 公会招募所需元宝

	unsigned int atuo_join_guild_cd;										// 一键加入公会CD

	int free_create_guild_times;											// 免费创1级帮次数
	
	ItemID extend_member_itemID;											// 扩展公会成员物品ID
	int daily_relive_modulus;												// 每天重置复活系数
	int craete_guild_init_relive_times;										// 创建公会初始复活次数

	short singal_chat_max_time;												// 红包私聊次数限制
	int singal_chat_interval;												// 红包私聊间隔

	int today_saizi_count;													// 每天骰子数量
	int siai_cold_down;														// 骰子冷却时间
	int siai_mojing;														// 投骰子获得魔精

	int chengyuan_event_notice_vip_level;									// 仙盟成员事件提醒vip等级
	int daily_invite_friend_succ_max_count;									// 每日成功邀请好友最大次数
};	

struct GuildJuanXianConfig
{
	struct ConfigItem
	{
		ConfigItem() : item_id(0), add_gongxian(0), add_guild_exp(0)
		{

		}

		ItemID item_id;
		int add_gongxian;
		int add_guild_exp;
	};

	std::map<ItemID, ConfigItem> juanxian_map;
};

struct GuildLevelConfig
{
	struct ConfigItem
	{
		ConfigItem() : level(0), max_exp(0), max_member(0), comsume_exp_perday(0)
		{
		}

		int level;
		int max_exp;
		int max_member;
		int comsume_exp_perday;
		ItemConfigData daily_reward_item;
	};

	ConfigItem cfg_list[GUILD_LEVEL_MAX + 1];
};

struct GuildExchangeConfig
{
	struct ConfigItem
	{
		ConfigItem() : item_id(0), guild_level_limit(0), cost_gongxian(0), max_day_exchange_num(0)
		{

		}

		ItemID item_id;
		int guild_level_limit;
		int cost_gongxian;
		int max_day_exchange_num;
	};

	std::map<ItemID, ConfigItem> exchange_map;
};

struct MemberLuckBlessingCfg
{
	MemberLuckBlessingCfg()
		: task_factor(0), boss_drop_factor(0), fb_drop_factor(0)
	{
		memset(upgrade_prob_list, 0, sizeof(upgrade_prob_list));
	}

	int task_factor;																		// 仙盟任务奖励加成 要除100
	int boss_drop_factor;																	// 仙盟BOSS 掉落几率
	int fb_drop_factor;																		// 仙盟密境 掉落几率

	int upgrade_prob_list[GUILD_MEMBER_LUCKY_COLOR_MAX];									// 提升到其它颜色的概率
};

struct GuildStorgeCfg
{
	GuildStorgeCfg()
	{
		memset(storge_open_grid_list, 0, sizeof(storge_open_grid_list));
	}

	int storge_open_grid_list[GUILD_LEVEL_MAX + 1];
};

// 仙盟技能
struct GuildSkillCfg
{
	struct ConfigItem
	{
		ConfigItem() : skill_index(0), level(0), uplevel_gongxian(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), guild_level_limit(0)
		{
		}

		int skill_index;
		int level;
		int uplevel_gongxian;
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int guild_level_limit;
	};

	ConfigItem item_list[GUILD_SKILL_COUNT][MAX_GUILD_SKILL_LEVEL + 1];
};

// 仙盟图腾
struct GuildTotemCfg
{
	struct ConfigItem
	{
		ConfigItem() : level(0), uplevel_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0),
			leader_maxhp(0), leader_gongji(0), leader_fangyu(0), leader_mingzhong(0), leader_shanbi(0), leader_baoji(0), leader_jianren(0)
		{
		}

		int level;
		int uplevel_exp;
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int leader_maxhp;
		int leader_gongji;
		int leader_fangyu;
		int leader_mingzhong;
		int leader_shanbi;
		int leader_baoji;
		int leader_jianren;
		int bless_exp;
		int totem_hp;
	};

	ConfigItem item_list[MAX_GUILD_TOTEM_LEVEL + 1];
};

// 仙盟宝箱
struct GuildBoxCfg
{
	struct ConfigItem
	{
		ConfigItem() : level(0), be_assist_reward_bind_gold(0), init_rate(0), uplevel_rate(0), box_open_time(0), box_assist_dec_time(0), can_be_assist_max_count(0)
		{
		}

		int level;
		ItemConfigData item_reward;
		ItemConfigData assist_reward;
		int be_assist_reward_bind_gold;
		int init_rate;
		int uplevel_rate;
		int box_open_time;
		int box_assist_dec_time;
		int can_be_assist_max_count;
	};

	ConfigItem item_list[MAX_GUILD_BOX_LEVEL + 1];
};

// 领土福利
struct GuildTerritoryWelfCfg
{
	struct ConfigItem
	{
		ConfigItem():territory_index(0), banggong_one_limit(0), banggong_two_limit(0), banggong_three_limit(0), banggong_four_limit(0){}

		short territory_index;
		short banggong_one_limit;
		short banggong_two_limit;
		short banggong_three_limit;
		short banggong_four_limit;
		ItemConfigData phase_one_reward;
		ItemConfigData phase_two_reward;
		ItemConfigData phase_three_reward;
		ItemConfigData phase_four_reward;
		ItemConfigData guild_president_extra_reward;
	};

	ConfigItem item_list[MAX_TERRITORY_WELF_COUNT + 1];
};

// boss公会红包配置
struct BossGuildRedbagCfg
{
	BossGuildRedbagCfg():index(0), kill_boss_times(0), max_diamond(0), guild_relive_times(0){}
	
	int index;
	int kill_boss_times;
	int max_diamond;
	int guild_relive_times;
};

// 骰子配置
struct GuildSaiziCfg
{
	GuildSaiziCfg():rank1(-1), rank2(-1), reward_item_count(0){}

	int rank1;
	int rank2;
	
	int reward_item_count;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

const static int GUILD_EXTEND_MEMBER_CFG_MAX_COUNT = 20;
struct GuildExtendMemberCfg
{
	GuildExtendMemberCfg() : min_extend_member_num(0), need_item_count(0){}

	int min_extend_member_num;
	int need_item_count;
};

enum GUILD_RED_PAPER_TYPE
{
	GUILD_RED_PAPER_INVALID = -1,

	PAPER_TYPE_VIP_LEVEL_UP,
	PAPER_TYPE_BUY_GOLD_VIP,
	PAPER_TYPE_BUY_LEVEL_INVEST,
	PAPER_TYPE_BUY_MONTH_INVEST,
	PAPER_TYPE_BUY_HUNDRED_REWARD,
	PAPER_TYPE_BUY_ZERO_GIFT,
	PAPER_TYPE_DAY_FIRST_CHONGZHI,
	PAPER_TYPE_DAY_TOTOAL_CHONGZHI,
	PAPER_TYPE_LUCKY_PAPER,

	GUILD_RED_PAPER_MAX,
};

struct GuildRedPaperCfg
{
	GuildRedPaperCfg(): paper_seq(-1), paper_type(GUILD_RED_PAPER_INVALID), paper_level(0), cond_param(0), bind_gold(0)
	{
	}

	int paper_seq;
	int paper_type;
	int paper_level;
	int cond_param;
	int bind_gold;
};

struct GuildMazeCfg
{
	GuildMazeCfg() : layer(0), fail_down_layer(0), fail_cd(0) {}

	int layer;
	int fail_down_layer;
	int fail_cd;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

struct GuildMazeRankRewardCfg
{
	GuildMazeRankRewardCfg() : rank(0) {}

	int rank;
	ItemConfigData reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

class GuildConfig : public ConfigBase
{
public:
	GuildConfig();
	~GuildConfig();

	bool Init(const std::string &path, std::string *err);

	GuildOtherConfig & GetGuildOtherConfig() { return m_other_cfg; }
	int GetGuildCreateCoin() { return m_other_cfg.guild_create_coin; }
	int GetGuildCreateItemId() { return m_other_cfg.guild_create_item_id; }

	int GetGuildJiansheItemId() { return m_other_cfg.guild_jianshe_item_id; }
	int GetGuildDelateItemId() { return m_other_cfg.guild_delate_item_id; }

	int GetGuildStationSceneId() { return m_other_cfg.guild_station_scene_id; }
	Posi GetGuildBackStationPos() { return m_other_cfg.guild_back_station_pos; }
	
	const GuildJuanXianConfig::ConfigItem * GetJuanXianConfig(ItemID item_id);
	const GuildLevelConfig::ConfigItem * GetLevelConfig(int level);
	const GuildExchangeConfig::ConfigItem * GetExchangeConfig(ItemID item_id);
	int GetGuildReduceExpDay(int guild_level);

	int GetGuildLuckyFactor(int lucky_color, int lucky_type);
	int GetGuildLuckyZhufuTimes() { return m_other_cfg.guild_lucky_zhufu_times; }
	int GetGuildInitExp1() { return m_other_cfg.guild_init_exp_1; }
	int GetGuildInitExp2() { return m_other_cfg.guild_init_exp_2; }
	int GetGuildCreatorGetGongXian1() { return m_other_cfg.creator_get_gongxian1; }
	int GetGuildCreatorGetGongXian2() { return m_other_cfg.creator_get_gongxian2; }
	unsigned int GetGuildAutoJoinCD(){ return m_other_cfg.atuo_join_guild_cd;}
	int GetGuildFreeCreateGuildTimes(){ return m_other_cfg.free_create_guild_times;}
	ItemID GetGuildExtendMemberItemID(){ return m_other_cfg.extend_member_itemID;}	
	int GetGuildExtendMemberNeedItemCount(int cur_member_count);	
	
	GuildTerritoryWelfCfg::ConfigItem* GetGuildTerritoryWelf(int index);
	
	MemberLuckBlessingCfg * GetMemberLuckBlessingCfg(int lucky_color);
	int GetGuildStorgeOpenCount(int level);

	const GuildSkillCfg::ConfigItem * GetSkillConfig(int skill_index, int skill_level);
	const GuildTotemCfg::ConfigItem * GetTutemConfig(int tutem_level);

	GuildBoxCfg::ConfigItem * GetGuildBoxCfg(int box_level);
	int RandGuildBoxLevel();
	BossGuildRedbagCfg * GetBossGuildRedbagCfg(int index);
	BossGuildRedbagCfg * GetBossGuildRedbagCfgByKillBossTimes(int times);
	int GetPostReliveTimes(int post);
	std::map<int, GuildRedPaperCfg> & GetGuildRedPaperCfgMap(){ return m_guild_red_paper_map;}
	int GetGuildRedPaperSeq(int paper_type, int cond_parm);
	GuildSaiziCfg * GetGuildSaiziCfg(int rank);

	GuildMazeCfg * GetGuildMazeCfg(int layer);
	GuildMazeRankRewardCfg * GetGuildMazeRankRewardCfg(int rank);

	int GetGuildInitMemberByPlatName(std::string plat_name);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitJuanXianCfg(TiXmlElement *RootElement);
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitExchangeCfg(TiXmlElement *RootElement);
	int InitMemberLuckyCfg(TiXmlElement *RootElement);
	int InitStorgeCfg(TiXmlElement *RootElement);
	int InitSkillCfg(TiXmlElement *RootElement);
	int InitTotemCfg(TiXmlElement *RootElement);
	int InitBoxCfg(TiXmlElement *RootElement);
	int InitTerrityoryWelfCfg(TiXmlElement *RootElement);
	int InitExtendMemberCfg(TiXmlElement *RootElement);
	int InitPostReliveTimesCfg(TiXmlElement *RootElement);
	int InitBossGuildRedbagCfg(TiXmlElement *RootElement);
	int InitGuildRedPaperCfg(TiXmlElement *RootElement);
	int InitGuildSaiziCfg(TiXmlElement *RootElement);
	int InitGuildMazeCfg(TiXmlElement *RootElement);
	int InitGuildMazeRankRewardCfg(TiXmlElement *RootElement);
	int InitGuilInitMemberCfg(TiXmlElement *RootElement);

	GuildOtherConfig m_other_cfg;
	GuildLevelConfig m_level_cfg;
	GuildJuanXianConfig m_juanxian_cfg;
	GuildExchangeConfig m_exchange_cfg;
	GuildStorgeCfg m_storge_cfg;
	GuildSkillCfg m_skill_cfg;
	GuildTotemCfg m_totem_cfg;
	GuildBoxCfg m_box_cfg;
	GuildTerritoryWelfCfg m_territory_welf_cfg;
	int m_guild_box_total_rate;

	MemberLuckBlessingCfg m_luck_blessing_cfg_list[GUILD_MEMBER_LUCKY_COLOR_MAX];				// 运势祝福配置

	int m_guild_extend_member_cfg_count;
	GuildExtendMemberCfg m_extend_member_cfg_list[GUILD_EXTEND_MEMBER_CFG_MAX_COUNT];			// 扩展公会成员配置

	std::vector<BossGuildRedbagCfg> m_boss_guild_redbag_cfg;
	int m_post_relive_times[GUILD_POST_MAX];

	std::map<int, GuildRedPaperCfg> m_guild_red_paper_map;

	GuildSaiziCfg m_guild_saizi_cfg[MAX_GUILD_SAIZI_REWARD];

	GuildMazeCfg m_maze_cfg_list[GUILD_MAZE_LAYER_MAX + 1];
	std::vector<GuildMazeRankRewardCfg> m_maze_rank_reward_vec;

	std::map<std::string, int> m_plat_init_member_map;
};

#endif	// _GUILD_CONFIG_HPP_

