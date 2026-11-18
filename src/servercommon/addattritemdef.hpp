#ifndef __ADD_ATTR_ITEM_DEF_HPP__
#define __ADD_ATTR_ITEM_DEF_HPP__

#include "servercommon.h"

static const int ADD_ATTR_ITEM_MAX_TYPE_COUNT = 64;							//最多类型

#pragma pack(push, 4)

struct AddAttrItemParam
{
	AddAttrItemParam()
	{
		this->Reset();
	}

	void Reset()
	{
		memset(use_count_list, 0, sizeof(use_count_list));
	}

	int use_count_list[ADD_ATTR_ITEM_MAX_TYPE_COUNT];
};

typedef char AddAttrItemParamHex[sizeof(AddAttrItemParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(AddAttrItemParamHex) < 1024);

#pragma pack(pop)

#endif // __ADD_ATTR_ITEM_DEF_HPP__

