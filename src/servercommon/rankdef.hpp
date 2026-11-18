/******************************************************************************************
FileName: rankdef.hpp
Author: 
Description: 排行榜系统 
Version: 1.0
History: 
<author>    <time>					<version >    <desc>
dreanwang    2011/08/26/ 09:04:05     1.0           创建
*****************************************************************************************/

#ifndef __RANK_DEF_HPP__
#define __RANK_DEF_HPP__

#include "servercommon/servercommon.h"
#include "servercommon/campdef.hpp"

static const int RANK_DATA_SAVE_TO_DB_TIME = 60;			 // 排行榜数据保存到DB的时间间隔

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static const int PERSON_RANK_LEVEL_LIMIT = 40;				 // 上榜等级限制
static const int PERSON_RANK_UPDATE_TO_GLOBAL_TIME = 1 * 60; // 同步到排行榜的时间间隔 
static const int PERSON_RANK_SNAPSHOT_INTERVAL = 60;		 // 个人排行榜快照时间间隔 秒

// 个人榜类型  
enum PERSON_RANK_TYPE
{
	PERSON_RANK_TYPE_CAPABILITY_ALL,						// 综合战力榜
	PERSON_RANK_TYPE_LEVEL,									// 等级榜
	PERSON_RANK_TYPE_XIANNV_CAPABILITY,						// 仙女战力榜
	PERSON_RANK_TYPE_EQUIP,									// 装备战力榜
	PERSON_RANK_TYPE_ALL_CHARM,								// 魅力总榜	
	PERSON_RANK_TYPE_CAPABILITY_CAMP_1,						// 阵营1综合战力榜
	PERSON_RANK_TYPE_CAPABILITY_CAMP_2,						// 阵营2综合战力榜
	PERSON_RANK_TYPE_CAPABILITY_CAMP_3,						// 阵营3综合战力榜
	PERSON_RANK_TYPE_MOUNT,									// 坐骑战力榜
	PERSON_RANK_TYPE_XIANJIAN,								// 仙剑战力榜
	PERSON_RANK_TYPE_MENTALITY,								// 修炼战力榜
	PERSON_RANK_TYPE_WING,									// 羽翼战力榜
	PERSON_RANK_TYPE_CHARM,									// 魅力榜
	PERSON_RANK_TYPE_CHARM_MALE,							// 男性魅力榜
	PERSON_RANK_TYPE_CHARM_FEMALE,							// 女性魅力榜
	PERSON_RANK_TYPE_GONGCHENGZHAN,							// 攻城战排行榜
	PERSON_RANK_TYPE_QUNXIANLUANDOU,						// 群仙乱斗排行榜
	PERSON_RANK_TYPE_ZHANSHENDIAN,							// 战神殿排行榜
	PERSON_RANK_TYPE_KILL_WORLDBOSS,						// 击杀世界boss 
	PERSON_RANK_TYPE_RA_CHONGZHI,							// 充值排行榜
	PERSON_RANK_TYPE_RA_CONSUME_GOLD,						// 消费排行榜
	PERSON_RANK_TYPE_RED_PAPER_CONSUME_GOLD,				// 红包土豪榜
	PERSON_RANK_TYPE_RED_PAPER_LUCKY_VALUE,					// 红包幸运榜
	PERSON_RANK_TYPE_EVIL,									// 罪恶榜

	PERSON_RANK_TYPE_HISTORY_TOTAL_CAP_CAMP1,				// 阵营1历史总战力榜
	PERSON_RANK_TYPE_HISTORY_TOTAL_CAP_CAMP2,				// 阵营2历史总战力榜
	PERSON_RANK_TYPE_HISTORY_TOTAL_CAP_CAMP3,				// 阵营3历史总战力榜

	PERSON_RANK_TYPE_HISTORY_EQUIP_CAP_CAMP1,				// 阵营1历史装备战力榜
	PERSON_RANK_TYPE_HISTORY_EQUIP_CAP_CAMP2,				// 阵营2历史装备战力榜
	PERSON_RANK_TYPE_HISTORY_EQUIP_CAP_CAMP3,				// 阵营3历史装备战力榜

	PERSON_RANK_TYPE_HISTORY_XIANNV_CAP_CAMP1,				// 阵营1历史仙女战力榜
	PERSON_RANK_TYPE_HISTORY_XIANNV_CAP_CAMP2,				// 阵营2历史仙女战力榜
	PERSON_RANK_TYPE_HISTORY_XIANNV_CAP_CAMP3,				// 阵营3历史仙女战力榜

	PERSON_RANK_TYPE_HISTORY_JINGMAI_CAP_CAMP1,				// 阵营1历史经脉战力榜
	PERSON_RANK_TYPE_HISTORY_JINGMAI_CAP_CAMP2,				// 阵营2历史经脉战力榜
	PERSON_RANK_TYPE_HISTORY_JINGMAI_CAP_CAMP3,				// 阵营3历史经脉战力榜

	PERSON_RANK_TYPE_HISTORY_MOUNT_CAP_CAMP1,				// 阵营1历史坐骑战力榜
	PERSON_RANK_TYPE_HISTORY_MOUNT_CAP_CAMP2,				// 阵营2历史坐骑战力榜
	PERSON_RANK_TYPE_HISTORY_MOUNT_CAP_CAMP3,				// 阵营3历史坐骑战力榜

	PERSON_RANK_TYPE_HISTORY_WING_CAP_CAMP1,				// 阵营1历史羽翼战力榜
	PERSON_RANK_TYPE_HISTORY_WING_CAP_CAMP2,				// 阵营2历史羽翼战力榜
	PERSON_RANK_TYPE_HISTORY_WING_CAP_CAMP3,				// 阵营3历史羽翼战力榜

	PERSON_RANK_TYPE_RA_DAY_CHONGZHI_NUM,					// 随机活动每日充值
	PERSON_RANK_TYPE_RA_DAY_CONSUME_NUM,					// 随机活动每日消费

	PERSON_RANK_TYPE_HALO,									// 光环战力榜
	PERSON_RANK_TYPE_SHENGONG,								// 神弓战力榜
	PERSON_RANK_TYPE_SHENYI,								// 神翼战力榜

	PERSON_RANK_TYPE_CAPABILITY_SHENZHUANG,					// 神装战力榜
	PERSON_RANK_TYPE_CAPABILITY_JINGLING,					// 精灵战力榜
	PERSON_RANK_TYPE_CAPABILITY_WASH,						// 精炼战力榜

	PERSON_RANK_TYPE_EQUIP_STRENGTH_LEVEL,					// 全身装备强化总等级榜
	PERSON_RANK_TYPE_STONE_TOATAL_LEVEL,					// 全身宝石总等级榜
	
	PERSON_RANK_TYPE_FIGHT_MOUNT,							// 战骑总等级榜
	PERSON_RANK_TYPE_WORLD_RIGHT_ANSWER,					// 世界题目对题榜
	PERSON_RANK_TYPE_FIGHTING_CHALLENGE_SCORE,				// 决斗场 - 挑衅积分排行
	PERSON_RANK_TYPE_DAY_CHARM,								// 每日魅力榜
	PERSON_RANK_TYPE_FOOTPRINT,								// 足迹战力榜

	// 57 58 客户端用来做其他了
	PERSON_RANK_TYPE_YAOSHI = 59,							// 腰饰战力榜
	PERSON_RANK_TYPE_TOUSHI,								// 头饰战力榜
	PERSON_RANK_TYPE_QILINBI,								// 麒麟臂战力榜

	PERSON_RANK_TYPE_MASK,									// 面具战力榜
	PERSON_RANK_TYPE_XIANBAO,								// 仙宝战力榜
	PERSON_RANK_TYPE_LINGZHU,								// 灵珠战力榜
	// 65 客户端用作夫妻小宠物榜了--理论应该和个人榜分开
	PERSON_RANK_TYPE_LINGCHONG = 66,						// 灵宠战力榜
	PERSON_RANK_TYPE_LINGGONG,								// 灵弓战力榜
	PERSON_RANK_TYPE_LINGQI,								// 灵骑战力榜

	PERSON_RANK_TYPE_PLANTING_TREE_PLANTING,				// 随机活动-植树
	PERSON_RANK_TYPE_PLANTING_TREE_WATERING,				// 随机活动-植树浇水

	PERSON_RANK_TYPE_RA_CHONGZHI_RANK_2,					// 充值排行榜2
	PERSON_RANK_TYPE_RA_CONSUME_GOLD_RANK_2,				// 消费排行榜2

	PERSON_RANK_TYPE_PATA_FB_NEW,							// 新爬塔副本排行榜

	PERSON_RANK_TYPE_MAX
};

static const int PERSON_RANK_MAX_SIZE = 100;				// 上榜人数100 存多20个 

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 军团榜类型  
enum GUILD_RANK_TYPE
{
	GUILD_RANK_TYPE_LEVEL = 0,								// 军团等级榜
	GUILD_RANK_TYPE_XIANMENGZHAN,							// 仙盟战排行
	GUILD_RANK_TYPE_KILL_WORLD_BOSS,						// 击杀世界boss数量
	GUILD_RANK_TYPE_XIANMENG_BIPIN_KILL_WORLD_BOSS,			// 仙盟比拼期间击杀世界boss数量
	GUILD_RANK_TYPE_DAY_INCREASE_CAPABILITY,				// 仙盟每日增加战力
	GUILD_RANK_TYPE_CAPABILITY,								// 仙盟战力榜
	GUILD_RANK_TYPE_GUILDBATTLE,							// 公会争霸排行榜
	GUILD_RANK_TYPE_TERRITORYWAR,							// 领土战排行榜

	GUILD_RANK_TYPE_MAX,
};

static const int GUILD_RANK_MAX_SIZE = 120;					// 上榜军团 存多20个
static const int GUILD_RANK_SNAPSHOT_INTERVAL = 60;			// 军团排行榜快照时间间隔 秒

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 组队榜类型
enum TEAM_RANK_TYPE
{
	TEAM_RANK_TYPE_EQUIP_FB = 0,							// 装备
	TEAM_RANK_TYPE_TOWERDEFEND,								// 塔防
	TEAM_RANK_TYPE_MAX
};

static const int TEAM_RANK_MAX_SIZE = 120;					// 上榜记录数 存多20个

static const int TEAM_RANK_SNAPSHOT_INTERVAL = 60;			// 组队排行榜快照时间间隔 秒

#pragma pack(push, 4)

struct TeamRankMemberInfo									// 组队排行队员信息 会用在协议中 注意对齐
{
	TeamRankMemberInfo() : uid(0), camp(CAMP_TYPE_INVALID) { memset(user_name, 0, sizeof(user_name)); }

	void Reset() { uid = 0; camp = CAMP_TYPE_INVALID; memset(user_name, 0, sizeof(user_name)); }

	int uid;												// 用户ID
	GameName user_name;										// 用户名
	int camp;												// 国家
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 前十名排行类型定义
enum RANK_TOP_TYPE
{
	RANK_TOP_TYPE_MIN = 0,

	RANK_TOP_TYPE_CAPABILITY = RANK_TOP_TYPE_MIN,		// 战力前10
	RANK_TOP_TYPE_LEVEL,								// 等级前10
	RANK_TOP_TYPE_XIANNV,								// 仙女前10
	RANK_TOP_TYPE_CAPABILITY_CAMP_1,					// 阵营1战力前10
	RANK_TOP_TYPE_CAPABILITY_CAMP_2,					// 阵营2战力前10
	RANK_TOP_TYPE_CAPABILITY_CAMP_3,					// 阵营3战力前10
	RANK_TOP_TYPE_CHARM_MALE,							// 男性魅力前10
	RANK_TOP_TYPE_CHARM_FEMALE,							// 女性魅力前10
	RANK_TOP_TYPE_QUNXIANLUANDOU,						// 三界战场前10
	RANK_TOP_TYPE_ZHANSHENDIAN,							// 战神殿前10
	RANK_TOP_TYPE_KILL_WORLDBOSS,						// 击杀世界boss前10
	RANK_TOP_TYPE_RED_PAPER_CONSUME_GOLD,				// 红包土豪前10
	RANK_TOP_TYPE_RED_PAPER_LUCKY_VALUE,				// 红包幸运前10
	RANK_TOP_TYPE_MOUNT,								// 坐骑战力
	RANK_TOP_TYPE_WING,									// 羽翼战力
	RANK_TOP_TYPE_HALO,									// 光环战力
	RANK_TOP_TYPE_SHENGONG,								// 神弓战力
	RANK_TOP_TYPE_SHENYI,								// 神翼战力
	RANK_TOP_TYPE_EQUIPT_STRENGTH_LEVEL,				// 全身装备强化总等级
	RANK_TOP_TYPE_STONE_TOTAL_LEVEL,					// 全身宝石总等级
	RANK_TOP_TYPE_FIGHT_MOUNT,							// 战骑战力
	RANK_TOP_TYPE_CHARM,								// 魅力榜
	RANK_TOP_TYPE_WORLD_RIGHT_ANSWER,					// 世界题目对题榜
	RANK_TOP_TYPE_JINGLING,								// 精灵战力
	RANK_TOP_TYPE_DAY_CHARM,							// 每日魅力榜
	RANK_TOP_TYPE_FOOTPRINT,							// 足迹战力
	RANK_TOP_TYPE_YAOSHI,								// 腰饰战力
	RANK_TOP_TYPE_TOUSHI,								// 头饰战力
	RANK_TOP_TYPE_QILINBI,								// 麒麟臂战力
	RANK_TOP_TYPE_MASK,									// 面具战力
	RANK_TOP_TYPE_XIANBAO,								// 仙宝战力
	RANK_TOP_TYPE_LINGZHU,								// 灵珠战力

	RANK_TOP_TYPE_MAX,
};

static const int TOP_TEN = 10;							// 前10名

struct TopUidList
{
	TopUidList() { this->Reset(); }	

	void Reset() { memset(uid_list, 0, sizeof(uid_list)); }

	int uid_list[TOP_TEN];
};

struct TopRankParam
{
	TopUidList all_top_rank_list[RANK_TOP_TYPE_MAX];
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// 跨服排行榜类型
enum CROSS_PERSON_RANK_TYPE
{
	CROSS_PERSON_RANK_TYPE_CAPABILITY_ALL,							// 跨服战力榜
	CROSS_PERSON_RANK_TYPE_WEEK_ADD_CHARM,							// 跨服魅力榜
	CROSS_PERSON_RANK_TYPE_XIULUO_TOWER,							// 跨服修罗塔
	CROSS_PERSON_RANK_TYPE_1V1,										// 跨服1V1
	CROSS_PERSON_RANK_TYPE_MAX,									
};

static const int CROSS_RANK_UPDATE_TO_GLOBAL_TIME = 3 * 60; // 同步到排行榜的时间间隔 
static const int CROSS_RANK_SNAPSHOT_INTERVAL = 60;		    // 个人排行榜快照时间间隔 秒
static const int CROSS_PERSON_RANK_MAX_SIZE = 120;			// 上榜人数100 存多20个 

static const int TOP_HUNDRED = 100;							// 前一百名
static const int CROSS_RANK_WEEK_REWARD_MAX_ROLE_COUNT = 20;// 跨服排行榜每周奖励最大人数

enum CROSS_RANK_TOP_TYPE
{
	CROSS_RANK_TOP_TYPE_MIN = 0,

	CROSS_RANK_TOP_TYPE_CAPABILITY = CROSS_RANK_TOP_TYPE_MIN,		// 战力前一百
	CROSS_RANK_TOP_TYPE_XIULUO_TOWER,								// 跨服魅力榜
	CROSS_RANK_TOP_TYPE_1V1,										// 跨服1V1

	CROSS_RANK_TOP_TYPE_MAX,
};

struct CrossPersonRankTitleUuidInfo
{
	CrossPersonRankTitleUuidInfo() : rank_type(-1), uuid_count(0) 
	{
		memset(rank_title_uuid_list, 0, sizeof(rank_title_uuid_list));
	}

	int rank_type;
	int uuid_count;
	long long rank_title_uuid_list[CROSS_PERSON_RANK_MAX_SIZE];
};

struct CrossPersonRankTitleParam
{
	CrossPersonRankTitleUuidInfo rank_title_uuid_info_list[CROSS_RANK_TOP_TYPE_MAX];
};

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
static const int COUPLE_RANK_TYPE_MAX_COUNT = 8;

// 夫妻排行
enum  COUPLE_RANK_TYPE
{
	COUPLE_RANK_TYPE_MIN = 0,
	COUPLE_RANK_TYPE_QINGYUAN_CAP = COUPLE_RANK_TYPE_MIN,				// 夫妻情缘战力榜
	COUPLE_RANK_TYPE_BABY_CAP,											// 夫妻宝宝战力榜
	COUPLE_RANL_TYPE_LITTLE_PET,										// 夫妻小宠物战力榜

	COUPLE_RANK_TYPE_MAX
};

UNSTD_STATIC_CHECK(COUPLE_RANK_TYPE_MAX_COUNT >= COUPLE_RANK_TYPE_MAX);

static const int COUPLE_RANK_MAX_SIZE = 120;							// 夫妻排行榜最大数
static const int COUPLE_RANK_TOP_COUNT = 10;							// 夫妻排行top 数
static const int COUPLE_RANK_SNASHOT_INTERVAL = 60;

#pragma pack(pop)

#endif  // __RANK_DEF_HPP__

