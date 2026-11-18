#ifndef __RECENT_SINGLE_CHAT_VIP_DEF_HPP__
#define __RECENT_SINGLE_CHAT_VIP_DEF_HPP__

static const int RECETN_SINGLE_CHAT_RECORD_MAX_NUM = 100;

struct RecentSingleChatVipParam
{
	RecentSingleChatVipParam() { this->Reset(); }

	void Reset()
	{
		count = 0;
		memset(recent_single_chat_vip_uid, 0, sizeof(recent_single_chat_vip_uid));
	}

	int count;
	int recent_single_chat_vip_uid[RECETN_SINGLE_CHAT_RECORD_MAX_NUM];       // 记录私聊过自己的是vip的人

};

using RecentSingleChatVipParamHex = char[sizeof(RecentSingleChatVipParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(RecentSingleChatVipParamHex) < 1024);

#endif  // __RECENT_SINGLE_CHAT_VIP_DEF_HPP__