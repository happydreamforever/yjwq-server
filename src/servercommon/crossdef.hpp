/******************************************************************************************
FileName: crossdef.hpp
Author: dreamwang
Description: cross相关定义 
Version: 1.0
History: 
<author>    <time>					<version >    <desc>
dreamwang   2011/08/08/ 09:04:05     1.0           创建
*****************************************************************************************/

#ifndef __CROSS_DEF_HPP__
#define __CROSS_DEF_HPP__

#include "servercommon.h"
#include "servercommon/activitydef.hpp"
#include "gameworld/gameworld/gamedef.h"

static const int CROSS_CONNECT_ASYN_TIME_OUT_MS = 10000;		// 异步连接cross超时限制 毫秒

static const int CROSS_PROTOCAL_VERSION = 1;					// cross通讯协议版本号

static const int CROSS_USER_DB_INDEX = 2046;					// 跨服玩家固定db_index
static const int CROSS_USER_CROSS_ACTIVITY_MARK_BIT = 14;		// 跨服玩家role_id分两部分 cross_activity_type 7bit + 自增分配 14bit
static const int CROSS_USER_INC_ID_MAX = 16383;					// 自增分配id最大值

static const int WAIT_SCENE_MAX = 16;							// 一个跨服活动等待场景最大数

inline bool IsCrossUser(const UserID &user_id)
{
	return (CROSS_USER_DB_INDEX == user_id.db_index);
}

inline int GetCrossUserCrossActivityType(const UserID &user_id)
{
	if (IsCrossUser(user_id))
	{
		int cross_activity_type = (user_id.role_id >> CROSS_USER_CROSS_ACTIVITY_MARK_BIT);
		if (cross_activity_type > 0 && cross_activity_type < CROSS_ACTIVITY_TYPE_MAX)
		{
			return cross_activity_type + CROSS_ACTIVITY_TYPE_INVALID;
		}
	}

	return CROSS_ACTIVITY_TYPE_INVALID;
}

struct UniqueServerID
{
	UniqueServerID() : plat_type(-1), server_id(0) {}
	UniqueServerID(const UniqueServerID &v) : plat_type(v.plat_type), server_id(v.server_id) {}
	UniqueServerID(int _plat_type, int _server_id) : plat_type(_plat_type), server_id(_server_id) {}

	bool operator<(const UniqueServerID &right) const
	{
		return plat_type < right.plat_type || (plat_type == right.plat_type && server_id < right.server_id);
	}

	bool operator==(const UniqueServerID &right) const
	{
		return plat_type == right.plat_type && server_id == right.server_id;
	}

	bool operator!=(const UniqueServerID &right) const
	{
		return plat_type != right.plat_type || server_id != right.server_id;
	}

	int plat_type;												// 平台类型
	int server_id;												// 服ID
};

static const UniqueServerID INVALID_UNIQUE_SERVER_ID(-1, 0);

struct UniqueUserID
{
	UniqueUserID() : plat_type(-1), user_id(INVALID_USER_ID) {}
	UniqueUserID(const UniqueUserID &v) : plat_type(v.plat_type), user_id(v.user_id) {}
	UniqueUserID(int _plat_type, const UserID &_user_id) : plat_type(_plat_type), user_id(_user_id) {}

	bool operator<(const UniqueUserID& right) const
	{
		return plat_type < right.plat_type || (plat_type == right.plat_type && user_id < right.user_id);
	}

	bool operator==(const UniqueUserID &right) const
	{
		return plat_type == right.plat_type && user_id == right.user_id;
	}

	bool operator!=(const UniqueUserID &right) const
	{
		return plat_type != right.plat_type || user_id != right.user_id;
	}

	int plat_type;												// 平台类型
	UserID user_id;												// UserID
};

static const UniqueUserID INVALID_UNIQUE_USER_ID(-1, INVALID_USER_ID);

inline long long UniqueUserIDToLongLong(const UniqueUserID &unique_user_id)
{
	return TranslateInt64(unique_user_id.plat_type, UidToInt(unique_user_id.user_id));
}

inline UniqueUserID LongLongToUniqueUserID(long long uuid)
{
	UniqueUserID unique_user_id;
	unique_user_id.plat_type = static_cast<int>(uuid >> 32);
	unique_user_id.user_id = IntToUid(static_cast<int>(uuid & 0xffffffff));
	return unique_user_id;
}

//-------------------------------------------------------------------------------------
static const int CROSS_ACTIVITY_XIULUO_TOWER_MAX_WEEK_DAYS = 7;	
static const int CROSS_ACTIVITY_XIULUO_TOWER_ROLE_CAPABILITY = 30000;
static const int CROSS_ACTIVITY_XIULUO_TOWER_ROLE_LEVEL = 60;
static const int CROSS_ACTIVITY_XIULUO_TOWER_ROOM_USER_MAX_NUM = 50;
static const int CROSS_ACTIVITY_XIULUO_TOWER_ROOM_MAX = 20;
static const int CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER = 10;
static const int CROSS_ACTIVITY_XIULUO_TOWER_REALIVE_POINT_MAX = 6;
static const int CROSS_ACTIVITY_XIULUO_TOWER_SCENE_KEY = 1;
static const int CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM = 10;
static const int CROSS_ACTIVITY_XIULUO_TOWER_REWARD_CFG_MAX = 10;
static const int CROSS_ACTIVITY_XIULUO_TOWER_RANK_REWARD_CFG_MAX = 10;
static const int CROSS_ACTIVITY_XIULUO_TOWER_RANK_REWARD_LEVEL_CFG_MAX = 2;
static const int CROSS_ACTIVITY_XIULUO_TOWER_DUR_DEAD_BUFF_MAX = 5;
static const int CROSS_ACTIVITY_XIULUO_TOWER_DUR_KILL_BUFF_MAX = 5;
static const int CROSS_ACTIVITY_XIULUO_TOWER_DROP_LOG_COUNT_MAX = 100;			// 跨服修罗塔掉落日志最大数
static const int CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX = 5;		// 跨服修罗塔掉落限制配置最大数

struct CrossXiuluoTowerUser
{
	CrossXiuluoTowerUser() : uuid(0), prof(0), sex(0), camp(0), rank_pos(0), level(0), cur_layer(0), max_layer(0), total_kill_count(0), 
		kill_role_count(0), kill_boss_count(0), cur_layer_kill_count(0), not_drop_layer_count(0), kill_reward_cross_honor(0), score_reward_cross_honor(0), immediate_realive_count(0), 
		continually_kills(0), continually_deads(0), finish_time(0), buff_num(0), reward_layer(-1), score(0), score_reward_flag(0)
	{
		memset(user_name, 0, sizeof(user_name));
	}

	long long uuid;
	char prof;
	char sex;
	char camp;
	char rank_pos;
	int level;
	int cur_layer;
	int max_layer;
	int total_kill_count;
	int kill_role_count;
	int kill_boss_count;
	int cur_layer_kill_count;
	int not_drop_layer_count;
	int kill_reward_cross_honor;
	int score_reward_cross_honor;
	int immediate_realive_count;
	int continually_kills;
	int continually_deads;
	int finish_time;
	GameName user_name;
	short buff_num;
	short reward_layer;
	int score;
	int score_reward_flag;
};

struct CrossXiuluoTowerUserRankItem
{
	CrossXiuluoTowerUserRankItem() : uuid(0), max_layer(0), finish_time(0), prof(0), camp(0), reserve_sh(0) 
	{
		memset(user_name, 0, sizeof(user_name));
	}

	long long uuid;
	GameName user_name;
	int max_layer;
	int finish_time;
	char prof;
	char camp;
	short reserve_sh;
};

enum CROSS_XIULUO_TOWER_DROP_LOG_TYPE
{
	CROSS_XIULUO_TOWER_DROP_LOG_TYPE_MONSTER = 1,		// 怪物掉落
	CROSS_XIULUO_TOWER_DROP_LOG_TYPE_GOLD_BOX = 2,		// 金箱子掉落

	CROSS_XIULUO_TOWER_DROP_LOG_TYPE_MAX
};

struct CrossXiuluoTowerDropLog
{
	CrossXiuluoTowerDropLog() : log_type(0), timestamp(0), item_id(0), item_num(0)
	{
		memset(name, 0, sizeof(name));
	}

	int log_type;
	GameName name;
	unsigned int timestamp;
	unsigned short item_id;
	short item_num;
};

//-------------------------------------------------------------------------------------

//-------------------------------------------------------------------------------------
static const int CROSS_ACTIVITY_1V1_ROLE_LEVEL = 10;							// 1V1限制进入等级 50
static const int CROSS_ACTIVITY_1V1_ROLE_CAPABILITY = 3000;						// 1V1限制战斗力  30000
static const int CROSS_ACTIVITY_1V1_MATCH_TIME_S = 5;							// 1V1匹配时长  5
static const int CROSS_ACTIVITY_1V1_BATTLE_TIME_S = 40;							// 1V1战斗场景存在时长  50
static const int CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS = 7;							// 1V1一周天数		
static const int CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT = 5;						// 本周战绩数量
static const int CROSS_ACTIVITY_1V1_USER_RANK_MAX = 100;						// 排行榜最大人数

struct CrossActivity1v1FightUnit
{
	CrossActivity1v1FightUnit()
	{
		fight_seq = 0;
		uuid1 = 0; prof1 = 0; sex1 = 0; camp1 = 0; reserved1 = 0; level1 = 0; capability1 = 0; memset(user_name1, 0, sizeof(user_name1));
		uuid2 = 0; prof2 = 0; sex2 = 0; camp2 = 0; reserved2 = 0; level2 = 0; capability2 = 0; memset(user_name2, 0, sizeof(user_name2));
	}

	int fight_seq;
	long long uuid1;
	char prof1;
	char sex1;
	char camp1;
	char reserved1;
	int level1;
	int capability1;
	GameName user_name1;
	long long uuid2;
	char prof2;
	char sex2;
	char camp2;
	char reserved2;
	int level2;
	int capability2;
	GameName user_name2;
};

struct CrossWeekRecord1v1
{
	CrossWeekRecord1v1()
	{
		result = 0;
		uuid = 0;
		oppo_plat_type = 0;
		oppo_role_uid = 0;
		oppo_capability = 0;
		memset(oppo_name, 0, sizeof(oppo_name));
		add_score = add_honor = 0;
	}

	short result;				// 1：胜利，0：失败
	short reserve;
	long long uuid;				// 自己的唯一ID
	int oppo_plat_type;			// 对手平台类型
	int oppo_server_id;			// 对手所在服ID
	int oppo_role_uid;			// 对手uid
	int oppo_capability;		// 对手战力
	GameName oppo_name;			// 对手名字
	short add_score;			// 本次获得积分
	short add_honor;			// 本次活动荣誉
};

#pragma pack(push, 4)

struct CrossActivity1V1RankItem
{
	CrossActivity1V1RankItem() : plat_type(0), role_id(0), level(0), prof(0), sex(0), score(0), max_dur_win_count(0), win_percent(0), capability(0) 
	{
		memset(name, 0, sizeof(name));
	}

	int plat_type;
	int role_id;
	int oppo_server_id;			// 对手所在服ID
	GameName name;
	short level;
	char prof;
	char sex;
	int score;
	int max_dur_win_count;
	int win_percent;
	int capability;
	RoleAppearance appearance;
};

#pragma pack(pop)


//-------------------------------------------------------------------------------------
static const int CROSS_MULTIUSER_CHALLENGE_ACTIVITY_TIME_INTERVAL_COUNT = 2;// 每天活动开放时间段数

static const int CROSS_MULTIUSER_CHALLENGE_INIT_SCORE = 1000;				// 积分初始值
static const int CROSS_MULTIUSER_CHALLENGE_MIN_SCORE = 800;					// 积分最小值
static const int CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT = 3;			// 跨服3v3一方参赛人数
static const int CROSS_MULTIUSER_CHALLENGE_MATCHING_INTERVAL = 5;			// 跨服3V3每次匹配的时间间隔
static const int CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM = 3;				// 跨服3V3据点数量
static const int CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_GATHER_TIME_MS = 10000;// 跨服3V3据点占领时间
static const int CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_SCORE = 100;		// 跨服3V3有优先配分数差范围
static const int CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_CAPABILITY = 10000;	// 跨服3V3有优先配战斗力差范围
static const int CROSS_MULTIUSER_CHALLENGE_MATCH_READY_TIME_S = 20;			// 一场比赛准备时间
static const int CROSS_MULTIUSER_CHALLENGE_MATCH_FIGHT_TIME_S = 300;		// 一场比赛战斗时间
static const int CROSS_MULTIUSER_CHALLENGE_MATCH_DELAY_KICK_TIME_S = 35;	// 一场比赛延迟踢人时间
static const int CROSS_MULTIUSER_CHALLENGE_RELIVE_INTERVAL_MS = 4000;		// 复活时间限制
static const int CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_ADD_SCORE_INTERVAL = 2; // 比赛中据点定时加分时间间隔
static const int CROSS_MULTIUSER_CHALLENGE_MATCH_ASSIST_TIME_LIMIT = 5;		// 比赛计算助攻有效时间
static const int CROSS_MULTIUSER_CHALLENGE_MAX_CHALLENGE_LEVEL = 24;		// 天梯等级最大等级
static const int CROSS_MULTIUSER_CHALLENGE_EXIT_REDUCE_SCORE = 5;			// 玩家退赛减少的分数
static const int CROSS_MULTIUSER_CHALLENGE_SCORE_RANK_REWARD_MAX_COUNT = 15;// 积分排行奖励最大数量
static const int CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX = 100;				// 排行榜最大人数
static const int CROSS_MULTIUSER_CHALLENGE_MAX_WEEK_DAYS = 7;				// 3V3一周天数		

enum CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE
{
	CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_TEAMMATE,						// 匹配队友中
	CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_OPPONENT,						// 匹配对手中
	CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_FINISH,						// 匹配完成
	CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL,						// 匹配取消
};

enum CROSS_MULTIUSER_CHALLENGE_SIDE
{
	CROSS_MULTIUSER_CHALLENGE_SIDE_0,										// 对战方0
	CROSS_MULTIUSER_CHALLENGE_SIDE_1,										// 对战方1
	CROSS_MULTIUSER_CHALLENGE_SIDE_MAX
};

enum CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE
{
	CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_INVALID = 0,
	CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_SCORE,
	CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MVP,
	CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MAX,
};

#pragma pack(push, 4)

struct CrossMultiuserChallengeUserRankItem
{
	CrossMultiuserChallengeUserRankItem() : plat_type(0), server_id(0), role_id(0), level(0), prof(0), sex(0), match_total_count(0), win_percent(0), rank_value(0), capability(0) 
	{
		memset(name, 0, sizeof(name));
	}

	int plat_type;
	int server_id;
	int role_id;
	GameName name;
	short level;
	char prof;
	char sex;
	short match_total_count;
	short win_percent;
	int rank_value;
	int capability;
};

#pragma pack(pop)

#pragma pack(push, 4)

struct SyncUserInfoOnBack
{
	SyncUserInfoOnBack() : uuid(0), cost_gold_in_cross(0)
	{

	}
	
	long long uuid;
	int cost_gold_in_cross;
};

#pragma pack(pop)

//-------------------------------------------------------------------------------------
#pragma pack(push, 4)

static const int CROSS_RECORD_SAVE_INTERVAL = 30;			// 个人跨服记录保存间隔

struct UserCrossRecordData									// 个人跨服记录数据 会用在协议中 注意对齐
{
	UserCrossRecordData() { this->Reset(); }

	void Reset()
	{
		cross_score_1v1 = 0;
		cross_week_win_1v1_count = 0;
		cross_week_lose_1v1_count = 0;
		cross_day_win_1v1_count = 0;
		cross_dur_win_1v1_count = 0;			
		cross_dur_lose_1v1_count = 0;
		cross_1v1_left_hp = 0;
		cross_1v1_add_honor = 0;
		has_sync_cross_1v1_record_to_role = 0;
		user_capabilit = 0;
		appearance_old.Reset();
		cross_day_lose_1v1_count = 0;
		cross_1v1_day_match_fail_count = 0;
		cross_max_dur_win_1v1_count = 0;
		cross_1v1_xiazhu_seq = 0;
		cross_1v1_fetch_xiazhu_reward = 0;
		cross_1v1_xiazhu_gold = 0;

		cross_multiuser_challenge_score = CROSS_MULTIUSER_CHALLENGE_INIT_SCORE;
		cross_multiuser_challenge_match_total_count = 0;
		cross_multiuser_challenge_match_win_count = 0;
		cross_multiuser_challenge_mvp_count = 0;
		cross_multiuser_challenge_add_honor = 0;
		has_sync_cross_multiuser_challenge_to_role = 0;

		cross_tuanzhan_score = 0;
		cross_tuanzhan_is_win = 0;
		cross_tuanzhan_side_rank = 0;
		cross_tuanzhan_has_sync_to_role = 0;

		cross_pasture_need_sync_to_role = 0;
		cross_pasture_get_score = 0;
		cross_pasture_get_score_times = 0;

		cross_boss_relive_times = 0;
		cross_boss_need_sync_to_role = 0;
		cross_boss_score = 0;
		cross_boss_honor = 0;
		cross_boss_elite_honor = 0;

		cross_common_need_sync_to_role = 0;
		cross_common_use_gold = 0;

		is_use_new_appearance = 0;
		appearance.Reset();
	}

	int cross_score_1v1;
	short cross_week_win_1v1_count;
	short cross_week_lose_1v1_count;
	short cross_day_win_1v1_count;
	char cross_dur_win_1v1_count;			
	char cross_dur_lose_1v1_count;
	int cross_1v1_left_hp;
	short cross_1v1_add_honor;
	short has_sync_cross_1v1_record_to_role;
	int user_capabilit;
	RoleAppearanceVer1 appearance_old;
	short cross_day_lose_1v1_count;
	short cross_1v1_day_match_fail_count;
	short cross_max_dur_win_1v1_count;
	char cross_1v1_xiazhu_seq;
	char cross_1v1_fetch_xiazhu_reward;
	short cross_1v1_xiazhu_gold;

	short cross_multiuser_challenge_add_honor;
	int cross_multiuser_challenge_score;
	short cross_multiuser_challenge_match_total_count;
	short cross_multiuser_challenge_match_win_count;
	short cross_multiuser_challenge_mvp_count;
	short has_sync_cross_multiuser_challenge_to_role;

	unsigned int cross_tuanzhan_score;										// 团战获得积分
	short cross_tuanzhan_is_win;											// 团战是否胜利，0 失败， 1 胜利
	short cross_tuanzhan_side_rank;											// 团战所在阵营内排名
	short cross_tuanzhan_has_sync_to_role;									// 团战数据是否已同步	
	short cross_pasture_need_sync_to_role;									// 跨服牧场数据是否需要同步(之前保留字段)

	int cross_pasture_get_score;											// 跨服牧场获得的积分
	int cross_pasture_get_score_times;										// 跨服牧场获得积分的次数

	short cross_boss_relive_times;											// 跨服boss场景使用的复活次数
	short cross_boss_need_sync_to_role;										// 跨服boss数据是否需要同步	
	int cross_boss_score;													// 跨服boss场景获得的积分
	int cross_boss_honor;													// 跨服boss场景获得的荣耀
	int cross_boss_elite_honor;												// 跨服boss场景获得的精英荣耀

	// 通用数据回传-在跨服里消耗的内容
	int cross_common_need_sync_to_role;										// 通用数据 - 数据是否需要同步
	int cross_common_use_gold;												// 通用数据 - 消耗的元宝

	int is_use_new_appearance;												// 是否启用新数据
	RoleAppearance appearance;
};

static const int CROSS_TUANZHAN_SCENE_KEY = 1;								// 团战场景KEY
static const int CROSS_TUANZHAN_RANK_LIST_SIZE = 20;						// 团战排名列表数量
static const int CROSS_TUANZHAN_RELIVE_POS_MAX_COUNT = 10;					// 复活点最大数量
static const int CROSS_TUANZHAN_PILLA_MAX_COUNT = 6;						// 柱子最大数量
static const int CROSS_TUANZHAN_OPEN_TIME_MAX_COUNT = 10;					// 活动开启时间最配置数
static const int CROSS_TUANZHAN_ASSIST_VALID_TIME_S = 5;					// 玩家死亡前一段时间内的攻击者算是助攻者
static const int CROSS_TUANZHAN_NOTIFY_SCORE_RANK_LIST_TIME_S = 4;			// 每隔一段时间广播最新的积分排行榜信息
static const int CROSS_TUANZHAN_WINNER_REWARD_ITEM_MAX_COUNT = 2;			// 胜利阵营前几名奖励物品最大数量
static const int CROSS_ACTIVITY_DEFAULT_READY_TIME_S = 60;					// 活动默认等待时间（gm开活动时）
static const int CROSS_ACTIVITY_DEFAULT_OPEN_TIME_S = 1200;					// 活动默认开启时间（gm开活动时）

enum CROSS_TUANZHAN_SIDE
{
	CROSS_TUANZHAN_SIDE_MIN = 0,

	CROSS_TUANZHAN_SIDE_0 = CROSS_TUANZHAN_SIDE_MIN,						// 对战方0
	CROSS_TUANZHAN_SIDE_1,													// 对战方1

	CROSS_TUANZHAN_SIDE_MAX
};

typedef char UserCrossRecordDataHex[sizeof(UserCrossRecordData) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(UserCrossRecordDataHex) < 512);

#pragma pack(pop)

//-------------------------------------------------------------------------------------

static const int CROSS_PUBLIC_SCENE_KEY = 1;								// 跨服通用场景KEY
static const int CROSS_PASTURE_OPEN_TIME_MAX_COUNT = 10;					// 活动开启时间最配置数
static const int CROSS_PASTURE_RELIVE_POS_MAX_COUNT = 50;					// 复活点最大数量
static const int CROSS_PASTURE_MONSTER_CFG_MAX_COUNT = 6;					// 农场怪物配置最大数量
static const int CROSS_PASTURE_FENCE_CFG_MAX_COUNT = 6;						// 农场栅栏配置最大数量
static const int CROSS_PASTURE_SKILL_CFG_MAX_COUNT = 4;						// 农场技能配置最大数量
static const int CROSS_ACTIVITY_OPEN_TIME_CFG_MAX_COUNT = 10;				// 活动开启时间最大配置数

//-------------------------------------------------------------------------------------
static const int CROSS_BOSS_SCENE_KEY = 1;									// 跨服BOSS场景KEY
const static int CROSS_BOSS_MAX_GATHER_NUM = 70;							// 最大采集物数量
const static int CROSS_BOSS_MAX_RANK_NUM = 20;								// 跨服boss的伤害排名最大个数
static const int CROSS_BOSS_MAX_MONSTER_NUM = 200;							// 跨服boss小怪最大数量
static const int CROSS_BOSS_KILL_MONSTER_REWARD_COUNT = 10;					// 跨服boss击杀小怪奖励分段数量
static const int CROSS_BOSS_SCENE_MAX = 10;									// 跨服boss场景最大个数
static const int MAX_CROSS_BOSS_PER_SCENE = 20;							    // 每个场景boss最大个数

//------------------------------------------------------------------------------------- 跨服组队
static const int CROSS_TEAM_FB_ROLE_MAX = 4;								// 跨服组队每个房间最大角色数
static const int CROSS_TEAM_FB_ROOM_MAX = 500;								// 跨服组队最大房间数

//------------------------------------------------------------------------------------- 跨服温泉
static const int CROSS_HS_SCENE_KEY = 1;									// 跨服温泉场景KEY

static const int CROSS_RA_CHONGZHI_RANK_MAX_NUM = 50;						// 跨服随机活动-充值排行最大个数

static const int CROSS_ACTIVITY_GUILD_BATTLE_DROP_LOG_COUNT_MAX = 100;		// 跨服六界掉落日志最大数

enum CROSS_TEAM_FB_STATE_TYPE
{
	CROSS_TEAM_FB_STATE_TYPE_READY = 0,										// 准备中
	CROSS_TEAM_FB_STATE_TYPE_WAIT,											// 等待中
	CROSS_TEAM_FB_STATE_TYPE_LEADER,										// 队长
	CROSS_TEAM_FB_STATE_TYPE_START,											// 副本已开始
};

enum CROSS_TEAM_FB_OPTION_TYPE
{
	CROSS_TEAM_FB_STATE_OPTION_INVALID = 0,

	CROSS_TEAM_FB_STATE_OPTION_CREATE,										// 创建房间
	CROSS_TEAM_FB_STATE_OPTION_JOIN,										// 加入房间
	CROSS_TEAM_FB_STATE_OPTION_REMOVE,										// 移出房间
	CROSS_TEAM_FB_STATE_OPTION_QUIT,										// 退出房间
	CROSS_TEAM_FB_STATE_OPTION_READY,										// 准备/取消准备
	CROSS_TEAM_FB_STATE_OPTION_START,										// 开始副本
	CROSS_TEAM_FB_STATE_OPTION_ENTER,										// 进入副本
	CROSS_TEAM_FB_STATE_OPTION_FINDMATE,									// 发送寻找队友传闻
	CROSS_TEAM_FB_STATE_OPTION_SET_AUTO_START,								// 设置自动开始

	CROSS_TEAM_FB_STATE_OPTION_MAX,
};

enum CROSS_TEAM_FB_OPTION2_TYPE
{
	CROSS_TEAM_FB_OPTION2_TYPE_INVALID = 0,

	CROSS_TEAM_FB_OPTION2_TYPE_DELETE_ROOM,									// 关闭房间
	CROSS_TEAM_FB_OPTION2_TYPE_FB_END,										// 副本结束

	CROSS_TEAM_FB_OPTION2_TYPE_MAX,
};

struct CrossTeamFBUserInfo
{
	CrossTeamFBUserInfo()
	{
		this->Reset();
	}

	void Reset()
	{
		uuid = 0;
		prof = 0;
		sex = 0;
		camp = 0;
		user_state = CROSS_TEAM_FB_STATE_TYPE_READY;

		memset(name, 0, sizeof(name));

		capability = 0;
		layer = -1;
		room = -1;
	}

	long long uuid;
	char prof;
	char sex;
	char camp;
	char user_state;
	GameName name;
	int capability;
	int layer;
	int room;
};

struct CrossTeamFBRoomInfo
{
	CrossTeamFBRoomInfo() : need_capability(0), password(0), is_auto_start(0), leader_prof(0), leader_sex(0), fb_state(0), user_count(0)
	{
		memset(leader_name, 0, sizeof(leader_name));
		memset(user_uuid, 0, sizeof(user_uuid));
	}

	UniqueServerID unique_server_id;
	int need_capability;
	int password;
	int is_auto_start;
	GameName leader_name;
	char leader_prof;
	char leader_sex;
	char fb_state;
	char user_count;
	long long user_uuid[CROSS_TEAM_FB_ROLE_MAX];
};

struct CrossGuildBattleUserInfo
{
	CrossGuildBattleUserInfo() : role_id(INVALID_UNIQUE_USER_ID), old_score(0), score(0) {}

	UniqueUserID role_id;
	int old_score;
	int score;
};

struct CrossGuildBattleRankItem
{
	CrossGuildBattleRankItem() : score(0), prof(0), sex(0), reserve_sh(0)
	{
		memset(guild_name, 0, sizeof(guild_name));
		memset(guild_tuanzhang_name, 0, sizeof(guild_tuanzhang_name));
	}

	GuildName guild_name;
	GameName guild_tuanzhang_name;
	UniqueUserID guild_id;
	int score;
	char prof;
	char sex;
	short reserve_sh;
};

struct CrossGuildBattleSceneInfo
{
	CrossGuildBattleSceneInfo() {}

	CrossGuildBattleRankItem rank_list[CROSS_GUILDBATTLE_MAX_GUILD_RANK_NUM];
};

struct CrossGuildBattleRankLogItem
{
	CrossGuildBattleRankLogItem()
		: server_id(0)
		, score(0)
	{
		memset(guild_name, 0, sizeof(guild_name));
	}

	void Reset()
	{
		server_id = 0;
		score = 0;
		memset(guild_name, 0, sizeof(guild_name));
	}

	GuildName	guild_name;
	int			server_id;
	int			score;
};

struct CrossGuildBattleSceneLogInfo
{
	CrossGuildBattleSceneLogInfo() {}

	void Reset()
	{
		for (int i = 0; i < CROSS_GUILDBATTLE_MAX_LOG_RANK_NUM; ++i)
		{
			rank_list[i].Reset();
		}
	}

	CrossGuildBattleRankLogItem rank_list[CROSS_GUILDBATTLE_MAX_LOG_RANK_NUM];
};

struct CrossGuildBattleDropLog
{
	CrossGuildBattleDropLog() : timestamp(0), item_id(0), item_num(0)
	{
		memset(name, 0, sizeof(name));
	}

	GameName name;
	unsigned int timestamp;
	unsigned short item_id;
	short item_num;
};

///////////////////////////////////////////////////////// 跨服天将boss\神武boss //////////////////////////////////////////////////////////
static const int CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX = 50;				// 跨服天将boss、神武boss场景怪物最大数量
static const int CROSS_TJ_SW_BOSS_KILL_LOG_COUNT = 5;						// 跨服天将boss 神武boss击杀记录数

struct CrossBossStatusInfo
{
	struct KillInfo
	{
		void Reset()
		{
			killer_server_id = 0;
			memset(killer_name, 0, sizeof(killer_name));
			kill_timestamp = 0;
		}

		KillInfo() { this->Reset(); }

		int killer_server_id;						// 原服id
		GameName killer_name;						// 玩家名字
		unsigned int kill_timestamp;				// 击杀时间戳
	};

	CrossBossStatusInfo() : scene_id(0), monster_id(0), status(0), next_refresh_timestamp(0), kill_info_count(0) {}

	short scene_id;							// 场景id
	unsigned short monster_id;				// 怪物id
	int status;								// 状态 0:死亡 1:存活
	unsigned int next_refresh_timestamp;	// 死亡状态下的下次刷新时间
	int kill_info_count;					// 击杀信息个数
	KillInfo kill_info_list[CROSS_TJ_SW_BOSS_KILL_LOG_COUNT];
};

typedef std::map<int, CrossBossStatusInfo> CrossBossStatusMap;

#endif // __CROSS_DEF_HPP__

