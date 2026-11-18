#ifndef __CONVER_RECORD_PARAM_HPP__
#define __CONVER_RECORD_PARAM_HPP__

#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)

static const int MAX_CONVERT_RECORD_ITEM_COUNT = 60;
static const int MAX_GOUYU_CONVERT_TYPE = 120;
UNSTD_STATIC_CHECK(MAX_GOUYU_CONVERT_TYPE % 4 == 0)

static const int MAX_RED_EQUIP_CONVERT_COUNT = 500;			// 红装兑换个数最大值

struct ConvertRecordItem
{
	ConvertRecordItem() { this->Reset(); }

	void Reset()
	{
		reserve = 0;
		convert_type = 0;
		reserve_1 = 0;
		convert_count = 0;
		seq = 0;
	}

	short reserve;
	char convert_type;
	char reserve_1;
	short convert_count;		
	short seq;
};

struct ConvertRecordParam
{
	void OnResetData()
	{
		record_count = 0;

		for (int i = 0; i < MAX_CONVERT_RECORD_ITEM_COUNT; ++i)
		{
			record_list[i].Reset();
		}
	}

	void Reset()
	{			
		lifetime_record_count = 0;
		record_count = 0;

		for (int i = 0; i < MAX_CONVERT_RECORD_ITEM_COUNT; ++i)
		{
			record_list[i].Reset();
			lifetime_record_list[i].Reset();
		}

		memset(gouyu_convert, 0, sizeof(gouyu_convert));
		memset(red_equip_convert_list, 0, sizeof(red_equip_convert_list));
	}

	short lifetime_record_count;
	short record_count;
	ConvertRecordItem record_list[MAX_CONVERT_RECORD_ITEM_COUNT];
	ConvertRecordItem lifetime_record_list[MAX_CONVERT_RECORD_ITEM_COUNT];

	char gouyu_convert[MAX_GOUYU_CONVERT_TYPE];
	char red_equip_convert_list[MAX_RED_EQUIP_CONVERT_COUNT];
};

#pragma pack(pop)

typedef char ConvertRecordParamHex[sizeof(ConvertRecordParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(ConvertRecordParamHex) < 4096);

#endif // __CONVER_RECORD_PARAM_HPP__

