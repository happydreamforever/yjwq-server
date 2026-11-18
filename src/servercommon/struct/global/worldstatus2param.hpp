// 此模块用于存储跨服gs全局数据

#ifndef __WORLD_STATUS2_PARAM_HPP__
#define __WORLD_STATUS2_PARAM_HPP__

#include "common/tlvprotocol.h"
#include "servercommon/crossrandactivitydef.hpp"
#include "servercommon/weddingdef.hpp"
#include "servercommon/droploglistdef.hpp"
#include "servercommon/activitydef.hpp"

class WorldStatus2Param
{
public:
	bool Serialize(TLVSerializer &outstream) const;
	bool Unserialize(TLVUnserializer &instream);

	CrossRandActivityParam cross_rand_activity_param;
	CrossRandActivityBigParam cross_rand_activity_big_param;
	WeddingParam wedding_param;
	CrossCloudPurchaseParam cross_cloudpurchase_param;
	DropLogListParam drop_log_list_param;
	RandActivityParam2 rand_activity_param2;

};

typedef char CrossRandActivityParamHex[sizeof(CrossRandActivityParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(CrossRandActivityParamHex) < 1024);

typedef char CrossRandActivityBigParamHex[sizeof(CrossRandActivityBigParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(CrossRandActivityBigParamHex) < 1024);

typedef char WeddingParamHex[sizeof(WeddingParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(WeddingParamHex) < 1024);

typedef char CrossCloudPurchaseParamHex[sizeof(CrossCloudPurchaseParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(CrossCloudPurchaseParamHex) < 30720);

typedef char DropLogListParamHex[sizeof(DropLogListParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(DropLogListParamHex) < 8192);

typedef char RandActivityParam2Hex[sizeof(RandActivityParam2) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(RandActivityParam2Hex) < 12800);

#endif // __WORLD_STATUS2_PARAM_HPP__

