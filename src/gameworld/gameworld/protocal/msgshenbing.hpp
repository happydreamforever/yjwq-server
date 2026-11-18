#ifndef __MSG_SHENBING_H__
#define __MSG_SHENBING_H__

#include "servercommon/userprotocal/msgheader.h"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	class CSShenBingUpLevel								// 1764 神兵升级请求
	{
	public:
		CSShenBingUpLevel();
		MessageHeader header;

		short stuff_index;
		short is_auto_buy;
		int	auto_uplevel_times;						// 自动升级次数
	};

	class SCAllShenBingInfo								// 神兵所有信息 1766
	{
	public:
		SCAllShenBingInfo();
		MessageHeader header;

		short level;
		short use_image;
		int shuxingdan_count;							// 属性丹数量
		int exp;
	};
}

#pragma pack(pop)

#endif