#ifndef __BOSS_HANDBOOK_PARAM_HPP__
#define __BOSS_HANDBOOK_PARAM_HPP__

#include "servercommon/servercommon.h"

const static int BOSS_HANDBOOK_CARD_MAX_COUNT = 32;										// 卡牌最大数量
const static int BOSS_HANDBOOK_CARD_MAX_LEVEL = 101;									// 最大卡牌等级
const static int BOSS_HANDBOOK_PART_PER_CARD = 4;										// 每张卡牌组成数量
const static int BOSS_HANDBOOK_CARD_PER_PAGE = 4;										// 每章节卡牌数量

#pragma pack(push)
#pragma pack(4)

struct BossHandBookParam
{
	void Reset()
	{
		memset(handbook_level_list, 0, sizeof(handbook_level_list));
	}

	int handbook_level_list[BOSS_HANDBOOK_CARD_MAX_COUNT];						// 图鉴等级
};

#pragma pack(pop)

typedef char BossHandBookParamHex[sizeof(BossHandBookParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(BossHandBookParamHex) < 1024)

#endif // __BOSS_HANDBOOK_PARAM_HPP__

