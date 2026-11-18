#ifndef __MSG_IMP_GUARD_H_
#define __MSG_IMP_GUARD_H_

#include "gamedef.h"
#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/cardzudef.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	enum IMP_GUARD_REQ_TYPE
	{
		IMP_GUARD_REQ_TYPE_RENEW_PUTON = 0,			// 续费 穿在身上的恶魔天使 （param1：恶魔还是天使，param2 : 是否使用绑元）
		IMP_GUARD_REQ_TYPE_RENEW_KNAPSACK,			// 续费 背包中的恶魔天使   （param1：背包index，   param2 ：是否使用绑元）
		IMP_GUARD_REQ_TYPE_TAKEOFF,					// 脱下 恶魔天使		   （param1：恶魔还是天使）
		IMP_GUARD_REQ_TYPE_ALL_INFO,				// 请求信息

		IMP_GUARD_REQ_TYPE_MAX,
	};

	class CSImpGuardOperaReq	// 通用请求
	{
	public:
		CSImpGuardOperaReq();
		MessageHeader header;

		int opera_type;		// 操作类型
		short param1;
		short param2;
	};

	class SCImpGuardInfo	  // 恶魔天使信息
	{
	public:
		SCImpGuardInfo();
		MessageHeader header;

		struct ImpGridInfo
		{
			ItemID item_id;
			char is_pop_up; // 0不弹窗 1弹窗
			char pack_index;// 背包索引（只有弹窗时才有用）
			UInt32 invalid_time;
		};

		ImpGridInfo item_wrapper_angel;	// 小天使
		ImpGridInfo item_wrapper_devil;	// 小恶魔
	};
}

#pragma pack(pop)

#endif

