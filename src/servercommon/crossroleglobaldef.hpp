#ifndef __CROSS_ROLE_GLOBAL_DEF_HPP__
#define __CROSS_ROLE_GLOBAL_DEF_HPP__

#include "servercommon.h"

static const int CROSS_GLOBAL_ATTR_VALUE_MAX_TYPE = 10;

static constexpr int ADJUST_CAP_TYPE_FLAG_LENGTH = 3;

enum ADJUST_CAP_TYPE
{
	ADJUST_CAP_TYPE_TITLE = 0,				//称号
	ADJUST_CAP_TYPE_OTHER = 1,				//其它

	ADJUST_CAP_TYPE_COUNT,
};

enum CROSS_GLOBAL_ATTR_VALUE_TYPE
{
	CROSS_GLOBAL_ATTR_VALUE_TYPE_MIN = 0,
	CROSS_GLOBAL_ATTR_VALUE_TYPE_HP = CROSS_GLOBAL_ATTR_VALUE_TYPE_MIN,								//气血
	CROSS_GLOBAL_ATTR_VALUE_TYPE_GONGJI,															//攻击
	CROSS_GLOBAL_ATTR_VALUE_TYPE_FANGYU,															//防御
	CROSS_GLOBAL_ATTR_VALUE_TYPE_FUJIASHANGHAI,														//增伤
	CROSS_GLOBAL_ATTR_VALUE_TYPE_DIKANG_SHANGHAI,													//减伤
	CROSS_GLOBAL_ATTR_VALUE_TYPE_MINGZHONG,															//命中
	CROSS_GLOBAL_ATTR_VALUE_TYPE_SHANBI,															//闪避
	CROSS_GLOBAL_ATTR_VALUE_TYPE_BAOJI,																//暴击
	CROSS_GLOBAL_ATTR_VALUE_TYPE_JIANREN,															//坚韧

	CROSS_GLOBAL_ATTR_VALUE_TYPE_MAX = CROSS_GLOBAL_ATTR_VALUE_TYPE_JIANREN,
};
UNSTD_STATIC_CHECK(CROSS_GLOBAL_ATTR_VALUE_MAX_TYPE > CROSS_GLOBAL_ATTR_VALUE_TYPE_MAX);

#pragma pack(push, 4)

/*
* 给跨服用的个人数据（主要是战力要带过去）
*/
struct RoleCrossGlobalData
{
	RoleCrossGlobalData() { this->Reset(); }

	void Reset()
	{
		memset(attrs, 0, sizeof(attrs));
		little_pet_cur_id = 0;
		reserve_sh = 0;
		memset(adjust_cap_flag_list, 0, sizeof(adjust_cap_flag_list));
	}

	void ResetGlobalRole()
	{
		memset(attrs, 0, sizeof(attrs));
		little_pet_cur_id = 0;
		reserve_sh = 0;
	}

	int attrs[CROSS_GLOBAL_ATTR_VALUE_MAX_TYPE];										// 所有GLobalRole里的总战力转化成的属性

	short little_pet_cur_id;															// 当前使用的小宠物id；
	short reserve_sh;

	unsigned int adjust_cap_flag_list[ADJUST_CAP_TYPE_COUNT * ADJUST_CAP_TYPE_FLAG_LENGTH];			// 用于保存原服存在的战力标志，在隐藏服检查该标志，若存在则不去掉战力

	UNSTD_STATIC_CHECK(ADJUST_CAP_TYPE_COUNT * ADJUST_CAP_TYPE_FLAG_LENGTH == 6)		// 改变两个常量的时候提醒一下，数据库要变更
};

typedef char RoleCrossGlobalDataHex[sizeof(RoleCrossGlobalData) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(RoleCrossGlobalDataHex) < 1024);

#pragma pack(pop)

#endif  // __JIANGHUN_DEF_HPP__