#ifndef __ZERO_GIFT_PARAM_HPP__
#define __ZERO_GIFT_PARAM_HPP__

#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)

static const int ZERO_GIFT_PHASE_MAX = 5;

struct ZeroGiftPhaseInfo
{
	ZeroGiftPhaseInfo(): state(0), timestamp(0){}

	enum ZERO_GIFT_STATE
	{
		UN_ACTIVE_STATE = 0,		// 未达到购买等级，未激活
		ACTIVE_STATE,				// 达到购买等级，可购买
		HAD_BUY_STATE,				// 已购买
		HAD_FETCH_STATE,			// 已经领取奖励

		HAD_FETCH_DAY_MAX_STATE,
	};

	int state;
	unsigned int timestamp;
};

struct ZeroGiftParam
{
	ZeroGiftParam() { this->Reset(); }

	void Reset()
	{
		memset(zero_gift_list, 0, sizeof(zero_gift_list));
		memset(fetch_flag_list, 0, sizeof(fetch_flag_list));
		clear_data_flag = 0;
		reserve_ch = 0;
		reserve_sh = 0;
	}

	ZeroGiftPhaseInfo zero_gift_list[ZERO_GIFT_PHASE_MAX];
	int fetch_flag_list[ZERO_GIFT_PHASE_MAX];

	char clear_data_flag;
	char reserve_ch;
	short reserve_sh;
};

#pragma pack(pop)

typedef char ZeroGiftParamHex[sizeof(ZeroGiftParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(ZeroGiftParamHex) < 256);

#endif // __ZERO_GIFT_PARAM_HPP__



