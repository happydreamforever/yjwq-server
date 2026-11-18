#pragma once
#ifndef __MSG_XIANZUNKA_H__
#define __MSG_XIANZUNKA_H__
#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/struct/xianzunkadef.hpp"

#pragma pack(push, 4)

namespace Protocol
{
	enum XIANZUNKA_OPERA_REQ_TYPE
	{
		XIANZUNKA_OPERA_REQ_TYPE_ALL_INFO = 0,				// 请求所有信息
		XIANZUNKA_OPERA_REQ_TYPE_BUY_CARD,					// 购买仙尊卡 param_1 : 仙尊卡类型
		XIANZUNKA_OPERA_REQ_TYPE_FETCH_DAILY_REWARD,		// 拿取每日奖励 param_1 :仙尊卡类型
		XIANZUNKA_OPERA_REQ_TYPE_ACTIVE,					// 激活永久仙尊 param_1:仙尊卡类型

		XIANZUNKA_OPERA_REQ_TYPE_MAX
	};

	struct CSXianZunKaOperaReq			// 2731
	{
		CSXianZunKaOperaReq();
		MessageHeader header;

		short opera_req_type;
		short param_1;
		int param_2;
	};

	struct SCXianZunKaAllInfo		//2732
	{
		SCXianZunKaAllInfo();
		MessageHeader header;

		short forever_active_flag;						// 永久激活位标记	
		char first_active_reward_flag;					// 首次激活奖励标记
		char daily_reward_fetch_flag;					// 每日奖励拿取标记

		unsigned int temporary_valid_end_timestamp_list[XIANZUNKA_TYPE_MAX];		// 临时激活结束时间戳
	};
}

#pragma pack(pop)
#endif