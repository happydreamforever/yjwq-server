#ifndef TALENTDEF_DEF_HPP
#define TALENTDEF_DEF_HPP

#include "servercommon.h"
#include "greatesoldierdef.hpp"

#pragma pack(push, 4)

static const int TALENT_CHOUJIANG_GRID_MAX_NUM = 9;				//天赋抽奖最大格子数量
static const int TALENT_SKILL_GRID_MAX_NUM = 13;				//天赋技能最大格子数量
static const int TALENT_TYPE_MAX = GREATE_SOLDIER_MAX_COUNT;	//开放天赋类型
static const int TALENT_ATTENTION_SKILL_MAX_SAVE_NUM = 8;		//关注的技能列表

enum TALENT_SKILL_TYPE
{
	TALENT_SKILL_TYPE_0 = 0,		//气血
	TALENT_SKILL_TYPE_1,			//攻击
	TALENT_SKILL_TYPE_2,			//防御
	TALENT_SKILL_TYPE_3,			//命中
	TALENT_SKILL_TYPE_4,			//闪避
	TALENT_SKILL_TYPE_5,			//暴击
	TALENT_SKILL_TYPE_6,			//抗暴
	TALENT_SKILL_TYPE_7,			//固定增伤
	TALENT_SKILL_TYPE_8,			//固定免伤
	TALENT_SKILL_TYPE_9,			//对应系统进阶属性百分比
	TALENT_SKILL_TYPE_10,			//本天赋页气血百分比+固定值
	TALENT_SKILL_TYPE_11,			//本天赋页攻击百分比+固定值
	TALENT_SKILL_TYPE_12,			//本天赋页防御百分比+固定值
	TALENT_SKILL_TYPE_13,			//本天赋页命中百分比+固定值
	TALENT_SKILL_TYPE_14,			//本天赋页闪避百分比+固定值
	TALENT_SKILL_TYPE_15,			//本天赋页暴击百分比+固定值
	TALENT_SKILL_TYPE_16,			//本天赋页抗暴百分比+固定值
	TALENT_SKILL_TYPE_17,			//本天赋页固定增伤百分比+固定值
	TALENT_SKILL_TYPE_18,			//本天赋页固定免伤百分比+固定值

	TALENT_SKILL_TYPE_26 = 19,		//名将终极技能1
	TALENT_SKILL_TYPE_27,			//名将终极技能2
	TALENT_SKILL_TYPE_28,			//名将终极技能3
	TALENT_SKILL_TYPE_29,			//名将终极技能4
	TALENT_SKILL_TYPE_30,			//名将终极技能5
	TALENT_SKILL_TYPE_31,			//名将终极技能6
	TALENT_SKILL_TYPE_32,			//名将终极技能7

	TALENT_SKILL_TYPE_19 = 26,		//终极技能1	(保留，暂时不用)
	TALENT_SKILL_TYPE_20,			//终极技能2	(保留，暂时不用)
	TALENT_SKILL_TYPE_21,			//终极技能3	(保留，暂时不用)
	TALENT_SKILL_TYPE_22,			//终极技能4	(保留，暂时不用)
	TALENT_SKILL_TYPE_23,			//终极技能5	(保留，暂时不用)
	TALENT_SKILL_TYPE_24,			//终极技能6	(保留，暂时不用)
	TALENT_SKILL_TYPE_25,			//终极技能7	(保留，暂时不用)

	TALENT_SKILL_TYPE_COUNT,
};

/*
天赋技能格
*/
struct SCTalentGrid
{
public:
	SCTalentGrid()
	{
		Reset();
	}
	void Reset()
	{
		is_open = 0;
		skill_star = 0;
		skill_id = 0;
	}

	char is_open;				//格子是否开启
	char skill_star;			//技能星级
	short skill_id;				//技能ID
};

/*
单个天赋
*/
struct SCTalentSingle
{
public:
	SCTalentSingle()
	{
		Reset();
	}

	void Reset()
	{
		memset(grid_array, 0, sizeof(grid_array));
	}

	SCTalentGrid grid_array[TALENT_SKILL_GRID_MAX_NUM];
};

struct TalentParam
{
	TalentParam()
	{
		this->Reset();
	}

	void Reset()
	{
		flush_count = 0;
		memset(choujiang_grid_skill, 0, sizeof(choujiang_grid_skill));
		for (int i = 0; i < TALENT_TYPE_MAX; ++i)
		{
			skill_info_list[i].Reset();
		}
		free_chou_count = 0;
		reserve_sh = 0;

		memset(attention_skill_id, 0, sizeof(attention_skill_id));
	}

	void ResetChoujiang()
	{
		flush_count = 0;
		memset(choujiang_grid_skill, 0, sizeof(choujiang_grid_skill));
	}

	short flush_count;
	unsigned short choujiang_grid_skill[TALENT_CHOUJIANG_GRID_MAX_NUM];						//抽奖格技能
	SCTalentSingle skill_info_list[TALENT_TYPE_MAX];
	short free_chou_count;
	short reserve_sh;

	short attention_skill_id[TALENT_ATTENTION_SKILL_MAX_SAVE_NUM];
};

typedef char TalentParamHex[sizeof(TalentParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(TalentParamHex) < 4096);

#pragma pack(pop)
#endif