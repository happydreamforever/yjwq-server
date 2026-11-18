#ifndef __SHENBING_PARAM_HPP__
#define __SHENBING_PARAM_HPP__

#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)

struct ShenBingParam
{
	ShenBingParam()
	{
		this->Reset();
	}

	void Reset()
	{
		level = 1;
		use_image = 0;
		shuxingdan_count = 0;
		exp = 0;

		last_skill1_time = 0;
		last_skill2_time = 0;
	}

	short level;
	short use_image;
	int shuxingdan_count;									//  Ù–‘µ§ ˝¡ø
	int exp;

	unsigned long long last_skill1_time;
	unsigned long long last_skill2_time;
};

#pragma pack(pop)

typedef char ShenBingParamHex[sizeof(ShenBingParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(ShenBingParamHex) < 128);

#endif // __SHENBING_PARAM_HPP__
