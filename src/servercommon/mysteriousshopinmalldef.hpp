#ifndef __MYSTRIOUS_SHOP_IN_MALL_DEF_HPP__
#define __MYSTRIOUS_SHOP_IN_MALL_DEF_HPP__

#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)

static const int MYSTERIOUSSHOP_ITEM_MAX_COUNT = 12;

struct MysteriousShopInMallItemInfo
{
	MysteriousShopInMallItemInfo(): seq(0), state(0){}

	enum MYSTERIOUSSHOP_ITEM_STATE
	{
		HAD_REFRESH_STATE = 0,		// ÒÑË¢ÐÂ
		HAD_BUY_STATE,				// ÒÑ¹ºÂò
	};

	int seq;
	int state;
};

struct MysteriousShopInMallParam
{
	MysteriousShopInMallParam() { this->Reset(); }

	void Reset()
	{
		next_refresh_item_time = 0;

		memset(seq_list, 0, sizeof(seq_list));
	}

	unsigned int next_refresh_item_time;

	MysteriousShopInMallItemInfo seq_list[MYSTERIOUSSHOP_ITEM_MAX_COUNT];
};

#pragma pack(pop)

typedef char MysteriousShopInMallParamHex[sizeof(MysteriousShopInMallParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(MysteriousShopInMallParamHex) < 256);

#endif // __MYSTRIOUS_SHOP_IN_MALL_DEF_HPP__