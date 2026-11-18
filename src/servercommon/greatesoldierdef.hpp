// 名将系统相关定义

#ifndef __GREATE_SOLDIER_DEF_HPP__
#define __GREATE_SOLDIER_DEF_HPP__

#include "servercommon.h"

static constexpr int GREATE_SOLDIER_MAX_COUNT = 32;						// 名将最大数量
static constexpr int GREATE_SOLDIER_PASSIVE_SKILL_MAX_COUNT = 30;		// 最多的被动技能数量
static constexpr int GREATE_SOLDIER_WASH_RATE_MAX_COUNT = 4;			// 最多的洗练段数
static constexpr int GREATE_SOLDIER_SLOT_MAX_COUNT = 5;					// 最多的将位槽数
static constexpr int GREATE_SOLDIER_LEVEL_MAX_COUNT = 100;				// 最多等级数
static constexpr int GREATE_SOLDIER_ZUHE_MAX_COUNT = 12;				// 最多组合数
static constexpr int GREATE_SOLDIER_GRADE_MAX_COUNT = 200;				// 最多阶数
static constexpr int GREATE_SOLDIER_GUANGWU_MAX_COUNT = 29999;			// 光武最多等级数
static constexpr int GREATE_SOLDIER_FAZHEN_MAX_COUNT = 29999;			// 法阵最多等级数
static const int GREATE_SOLDIER_EQUIP_PART_COUNT = 10;					// 装备部位数量
static const int GREATE_SOLDIER_EQUIP_VIRTUAL_BAG_NUM = 160;			// 装备虚拟背包数量
static const int GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX = 32;				// 名将特殊形象数
static const int GREATE_SOLDIER_SPECIAL_IMG_LEVEL_MAX = 100;			// 名将特殊形象最大等级
static const int GREATE_SOLDIER_SPECILA_IMG_ID_OFFSET = 1000;


enum GREATE_SOLDIER_COLOR
{
	GREATE_SOLDIER_COLOR_INVALID = 0,

	GREATE_SOLDIER_COLOR_GREEN,         // 1 绿色
	GREATE_SOLDIER_COLOR_BLUE,			// 2 蓝色
	GREATE_SOLDIER_COLOR_YELLOW,		// 3 黄色
	GREATE_SOLDIER_COLOR_ORANGE,		// 4 橘色
	GREATE_SOLDIER_COLOR_RED,			// 5 红色

	GREATE_SOLDIER_COLOR_MAX,
};

// 特殊技能类型
enum GREATE_SOLDIER_SPECIAL_SKILL_TYPE
{
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_INVALID = 0,

	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_1 = 1,				// 全队每秒回血5%
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_2 = 2,				// 免疫控制技能
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_3 = 3,				// 激活/结束时，晕眩周围对象2秒，
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_4 = 4,				// 变身时全队回复生命50%
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_5 = 5,				// 变身时对周围玩家造成攻击*3的伤害（攻击范围35）
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_6 = 6,				// 变身时自身受到伤害降低50%
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_7 = 7,				// 变身时全队成员额外暴击率+20%
	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_8 = 8,				// 变身时全队成员额外闪避率+20%

	GREATE_SOLDIER_SPECIAL_SKILL_TYPE_MAX,
};

// 潜能类型
enum GREATE_SOLDIER_POTENTIAL_TYPE
{
	GREATE_SOLDIER_POTENTIAL_TYPE_INVALID = 0,

	GREATE_SOLDIER_POTENTIAL_TYPE_GONGJI = 1,
	GREATE_SOLDIER_POTENTIAL_TYPE_FANGYU = 2,
	GREATE_SOLDIER_POTENTIAL_TYPE_HP = 3,

	GREATE_SOLDIER_POTENTIAL_TYPE_MAX
};

// 洗练属性类型
enum GRAETE_SOLDIER_WASH_ATTR_TYPE
{
	GRAETE_SOLDIER_WASH_ATTR_TYPE_BEGIN = 0,
	GRAETE_SOLDIER_WASH_ATTR_TYPE_GONGJI = GRAETE_SOLDIER_WASH_ATTR_TYPE_BEGIN,
	GRAETE_SOLDIER_WASH_ATTR_TYPE_FANGYU,
	GRAETE_SOLDIER_WASH_ATTR_TYPE_MAXHP,

	GRAETE_SOLDIER_WASH_ATTR_TYPE_MAX,
};

// 抽奖类型
enum GREATE_SOLDIER_DRAW_TYPE
{
	GREATE_SOLDIER_DRAW_TYPE_INVALID = 0,

	GREATE_SOLDIER_DRAW_TYPE_1_DRAW = 1,
	GREATE_SOLDIER_DRAW_TYPE_10_DRAW = 2,
	GREATE_SOLDIER_DRAW_TYPE_50_DRAW = 3,

	GREATE_SOLDIER_DRAW_TYPE_SPECIAL_10_DRAW = 10,
	GREATE_SOLDIER_DRAW_TYPE_SPECIAL_50_DRAW = 11,

	GREATE_SOLDIER_DRAW_TYPE_MAX
};

#pragma pack(push, 4)

// 其它信息
struct GreateSoldierOtherParam
{
	GreateSoldierOtherParam() { this->Reset(); }
	void Reset()
	{
		cur_used_seq = -1;
		is_on_bianshen_trail = 0;
		has_dailyfirst_draw_ten = 0;
		main_slot_seq = -1;
	

		bianshen_end_timestamp = 0;
		bianshen_cd = 0;

		reserve_ll = 0;
	}

	char cur_used_seq;					// 当前使用的名将seq
	char is_on_bianshen_trail;			// 是否处于体验变身状态
	char has_dailyfirst_draw_ten;		// 名将抽奖每日是否已经十连抽
	char main_slot_seq;					// 出战名将

	UInt32 bianshen_end_timestamp;		// 变身结束时间
	int bianshen_cd;					// 变身剩余cd (ms)

	long long reserve_ll;
};

// 名将信息
struct GreateSoldierItemInfo
{
	bool HasActive() { return grade > 0; }

	short grade = 0;					// 阶
	short level = 0;					// 等级
	short guangwu = 0;
	short fazhen = 0;					

	int cur_level_exp = 0;				// 当前等级经验值
	int reverse_i = 0;			
	int reverse_i2 = 0;

	UInt32 unactive_timestamp = 0;		// 形象ID结束时间（0代表永久）

};

struct GreateSoldierItemParam
{
	GreateSoldierItemParam() { this->Reset(); }
	void Reset() { memset(item_list, 0, sizeof(item_list)); }

	GreateSoldierItemInfo item_list[GREATE_SOLDIER_MAX_COUNT];
};

// 装备格子信息
struct GreateSoldierEquipSlotInfo
{
	short slot_level = 0;
	ItemID slot_equip_item_id = 0;
};
UNSTD_STATIC_CHECK(sizeof(GreateSoldierEquipSlotInfo) == 4);

struct GreateSoldierEquipParam
{
	GreateSoldierEquipParam()
	{
		this->Reset();
	}

	void Reset()
	{
		memset(virtual_bag_itemid_list, 0, sizeof(virtual_bag_itemid_list));
		memset(slot_info_list, 0, sizeof(slot_info_list));
	}

	ItemID virtual_bag_itemid_list[GREATE_SOLDIER_EQUIP_VIRTUAL_BAG_NUM];
	GreateSoldierEquipSlotInfo slot_info_list[GREATE_SOLDIER_MAX_COUNT][GREATE_SOLDIER_EQUIP_PART_COUNT];
};

//-------------------------------------------------------------------------------------------

struct GreateSoldierParam
{
	GreateSoldierParam() { this->Reset(); }

	void Reset()
	{
		other_param.Reset();
		item_param.Reset();
		equip_param.Reset();

		memset(xinghun_level_list, 0, sizeof(xinghun_level_list));
		memset(xinghun_level_max_list, 0, sizeof(xinghun_level_max_list));
		memset(xinghun_baoji_value_list, 0, sizeof(xinghun_baoji_value_list));
		xinghun_progress = 1;

		system_open_timestamp = 0;
		special_img_active_flag = 0;
		func_open_special_img_can_fetch_flag = 0;
		func_open_special_img_fetch_flag = 0;
		memset(special_img_level_list, 0, sizeof(special_img_level_list));
		cur_used_special_img_id = 0;
		small_goal_active_flag = 0;
		small_goal_fetch_flag = 0;
	}

	GreateSoldierOtherParam other_param;
	GreateSoldierItemParam item_param;

	//-------------------------------------------------------------------------------------------名将根骨BEGIN（从星魂窃取的逻辑）
	short xinghun_level_list[GREATE_SOLDIER_MAX_COUNT];
	short xinghun_level_max_list[GREATE_SOLDIER_MAX_COUNT];
	short xinghun_baoji_value_list[GREATE_SOLDIER_MAX_COUNT];
	int xinghun_progress;			// 星魂开锁进度
	//-------------------------------------------------------------------------------------------名将根骨END
	GreateSoldierEquipParam equip_param;

	//---------------------------------------------------------------------------------------------
	unsigned int system_open_timestamp;										// 系统开启时间
	unsigned int special_img_active_flag;									// 特殊形象激活标记
	unsigned int func_open_special_img_can_fetch_flag;						// 功能开启特殊形象可领取标记	
	unsigned int func_open_special_img_fetch_flag;							// 功能开启特殊形象领取标记
	short special_img_level_list[GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX];
	short cur_used_special_img_id;
	char small_goal_active_flag;											// 小目标激活标记
	char small_goal_fetch_flag;												// 小目标领取标记
};

using GreateSoldierParamHex = char[sizeof(GreateSoldierParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(GreateSoldierParamHex) < 6144);


//-------------------------------------------------------------------------------------------

#pragma pack(pop)

#endif // __GREATE_SOLDIER_DEF_HPP__