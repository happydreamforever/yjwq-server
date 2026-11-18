
#ifndef __COMMON_DATA_GOLBAL_HPP__
#define __COMMON_DATA_GOLBAL_HPP__

#include "servercommon/struct/itemlistparam.h"

#pragma pack(push) 
#pragma pack(4)

struct CommonDataGlobalParam
{

	CommonDataGlobalParam()
	{
		this->Reset();
	}

	void Reset()
	{
		baby_fun_open_timestamp = 0;
	}

	unsigned int baby_fun_open_timestamp;					// 宝宝功能开启时间  

};

#pragma pack(pop)

typedef char CommonDataGlobalParamHex[sizeof(CommonDataGlobalParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(CommonDataGlobalParamHex) < 1024);

#endif  // __COMMON_DATA_GOLBAL_HPP__