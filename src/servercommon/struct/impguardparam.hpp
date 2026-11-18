#ifndef _IMP_GUARD_PARAM_HPP_
#define _IMP_GUARD_PARAM_HPP_


#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)


static const int IMP_GUARD_CAN_PUT_MAX_NUM = 2;	// 最多能够穿戴2个，左边小天使，右边小恶魔
static const int IMP_GRUAD_ANGEL_TYPE = 1;	// 小天使的类型id
static const int IMP_GUARD_DEVIL_TYPE = 2;	// 小恶魔的类型id

struct ImpGuardParam
{
	void Reset()
	{
		imp_guard_end_timestamp_angel = 0;
		imp_guard_end_timestamp_devil = 0;
		grid_equip_angel = 0;
		grid_equip_devil = 0;
		reserve = 0;
	}

	ImpGuardParam(){this->Reset();}

	unsigned int imp_guard_end_timestamp_angel;		// 小天使结束时间
	unsigned int imp_guard_end_timestamp_devil;		// 小恶魔结束时间
	char grid_equip_angel;							// 是否穿戴小天使
	char grid_equip_devil;							// 是否穿戴小恶魔
	short reserve;
};


#pragma pack(pop)

typedef char ImpGuardParamHex[sizeof(ImpGuardParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(ImpGuardParamHex) < 64);

#endif