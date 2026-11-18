#ifndef __CARD_PARAM_HPP__
#define __CARD_PARAM_HPP__

#include "servercommon/servercommon.h"

const static int CARD_MAX_COUNT = 32;										// 卡牌最大数量
const static int CARD_MAX_LEVEL = 501;										// 最大卡牌等级
const static int SLOT_PER_CARD = 4;											// 每张卡牌组成数量
const static int CARD_PER_PAGE = 4;											// 每章节4个卡牌
const static int PAGE_MAX_COUNT = 6;										// 章节最大数量
const static int SLOT_TOTAL_COUNT = CARD_MAX_COUNT * SLOT_PER_CARD;			// slot总数量

enum CARD_COLOR
{
	CARD_COLOR_INVALID = 0,

	CARD_COLOR_GREEN,
	CARD_COLOR_BLUE,
	CARD_COLOR_YELLOW,
	CARD_COLOR_ORANGE,
	CARD_COLOR_RED,

	//CARD_COLOR_RED_1STAR,
	//CARD_COLOR_RED_2STAR,
	//CARD_COLOR_RED_3STAR,

	CARD_COLOR_PINK,

	CARD_COLOR_MAX,
};

enum CardBindType
{
	CARD_NOT_BIND = 0,
	CARD_BIND = 1,
};

#pragma pack(push)
#pragma pack(4)

struct SlotItem
{
	SlotItem()
	{
		this->Reset();
	}

	void Reset()
	{
		item_id = 0;
		is_bind = CARD_BIND;
	}

	ItemID item_id;
	short is_bind;
};

struct CardParam
{
	CardParam()
	{
		this->Reset();
	}

	void Reset()
	{
		card_level = 0;
		card_exp = 0;
		for (int i = 0; i < SLOT_TOTAL_COUNT; ++i)
		{
			slot_item_list[i].Reset();
		}
	}

	int card_level;												// 卡牌等级
	int card_exp;												// 卡牌经验
	SlotItem slot_item_list[SLOT_TOTAL_COUNT];					// 卡牌数据
};

#pragma pack(pop)

typedef char CardParamHex[sizeof(CardParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(CardParamHex) < 2048)

#endif // __CARD_PARAM_HPP__

