#ifndef __SHIZHUANG_PARAM_HPP__
#define __SHIZHUANG_PARAM_HPP__

#include "servercommon/servercommon.h"

enum SHIZHUANG_TYPE
{
	SHIZHUANG_TYPE_WUQI = 0,
	SHIZHUANG_TYPE_BODY,
// 	SHIZHUANG_TYPE_FOOT,
// 	SHIZHUANG_TYPE_GUANGHUAN,

	SHIZHUANG_TYPE_MAX,
};

const static int SHIZHUANG_MAX_INDEX = 63; 
UNSTD_STATIC_CHECK(SHIZHUANG_MAX_INDEX < 8 * (int)sizeof(unsigned long long));
const static int SHIZHUANG_CROSS_RANK_REWARD_INDEX = 30;

static const int SZXY_SHENBIN_PART = 0;		// 幸运神兵部位
static const int SZXY_SHENBIN_INDEX = 2;	// 幸运神兵时装编号
static const int SZXY_FUSHI_PART = 1;		// 幸运服饰部位
static const int SZXY_FUSHI_INDEX = 2;		// 幸运服饰时装编号
const static int SHIZHUANG_MAX_LEVEL = 100;

enum SZ_ACT_SPECIAL_TYPE
{
	SZ_ACT_SPECIAL_TYPE_SHENBIN = 1,	// 至尊神兵
	SZ_ACT_SPECIAL_TYPE_FUSHI = 2,		// 至尊服饰
};

#pragma pack(push) 
#pragma pack(4)

struct ShizhuangItem
{
	ShizhuangItem() { this->Reset(); }

	void Reset()
	{
		use_idx = 0;
		reserve_ch = 0;
		reserve_sh = 0;
		active_flag = 0;
		reserve_int = 0;
	}

	char use_idx;
	char reserve_ch;
	short reserve_sh;
	unsigned long long active_flag;
	int reserve_int;
};

struct ShizhuangItem2
{
	ShizhuangItem2 () { this->Reset(); }
	void Reset()	
	{
		memset(grade_list, 0, sizeof(grade_list));
	}

	char grade_list[SHIZHUANG_MAX_INDEX + 1];
};

struct ShizhuangParam
{
	ShizhuangParam() { this->Reset(); }

	void Reset()
	{
		reserve_ll = 0;
		reserve_ll2 = 0;

		for (int i = 0; i < SHIZHUANG_TYPE_MAX; ++ i)
		{
			item_list[i].Reset();
			item_list2[i].Reset();
		}
	}

	long long reserve_ll;
	long long reserve_ll2;
	ShizhuangItem item_list[SHIZHUANG_TYPE_MAX];
	ShizhuangItem2 item_list2[SHIZHUANG_TYPE_MAX];
};

#pragma pack(pop)

typedef char ShizhuangParamHex[sizeof(ShizhuangParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(ShizhuangParamHex) < 512)


#endif // __SHIZHUANG_PARAM_HPP__
