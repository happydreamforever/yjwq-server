#ifndef __SHIZHUANG_EXTEND_PARAM_HPP__
#define __SHIZHUANG_EXTEND_PARAM_HPP__

#include "servercommon/servercommon.h"
#include "servercommon/struct/shizhuangparam.hpp"

const static int NEW_SHIZHUANG_MAX_INDEX = 31; 
UNSTD_STATIC_CHECK(NEW_SHIZHUANG_MAX_INDEX < 8 * (int)sizeof(int));

#pragma pack(push) 
#pragma pack(4)

struct ShizhuangItemTimestamp
{
	ShizhuangItemTimestamp() { this->Reset(); }
	void Reset()
	{
		memset(valid_timestamp_list, 0, sizeof(valid_timestamp_list));
	}

	unsigned int valid_timestamp_list[NEW_SHIZHUANG_MAX_INDEX + 1];
};

struct ShizhuangExtendParam
{
	ShizhuangExtendParam() { this->Reset(); }

	void Reset()
	{
		for (int i = 0; i < SHIZHUANG_TYPE_MAX; ++ i)
		{
			item_list[i].Reset();
		}
	}

	ShizhuangItemTimestamp item_list[SHIZHUANG_TYPE_MAX];
};

#pragma pack(pop)

typedef char ShizhuangExtendParamHex[sizeof(ShizhuangExtendParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(ShizhuangExtendParamHex) < 1024)


#endif // __SHIZHUANG_PARAM_HPP__
