#ifndef __MSGCHATMSG_H__
#define __MSGCHATMSG_H__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/chatserverdef.h"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	enum CHAT_CONTENT_TYPE
	{
		CHAT_CONTENT_TYPE_TEXT,
		CHAT_CONTENT_TYPE_AUDIO, 

		CHAT_CONTENT_TYPE_MAX,
	};

	struct CSChannelChat		// 8150	请求频道聊天
	{
		CSChannelChat();
		MessageHeader header;

		char content_type;
		char reserve_ch;
		short channel_type;		// 0：世界，1：阵营，2：场景，3：组队，4：仙盟
		int msg_length;
		// 后面紧跟着消息内容
	};

	struct SCChannelChat		// 8100	下发频道聊天
	{
		SCChannelChat();
		MessageHeader header;

		int	from_uid;
		UserName username;		// char [32]

		char sex;
		char camp;
		char prof;
		char authority_type;

		char content_type;
		char tuhaojin_color;		// 土豪金颜色，0 表示未激活
		char bigchatface_status;	// 聊天大表情，0 表示未激活
		char personalize_window_bubble_type;		// 个性聊天框（气泡），0 表示未激活
		long long avatar_timestamp;
		long long uuid;

		short level;
		char vip_level;
		char channel_type;

		short guild_signin_count;					// 仙盟月签到次数
		char is_msg_record;							// 是否是消息记录
		char personalize_window_avatar_type;		// 个性聊天框(头像), 0 表示未激活

		unsigned int msg_timestamp;
		
		unsigned int msg_length;
		// 后面紧跟着消息内容
	};

	struct CSSingleChat				// 8151	请求私聊
	{
		CSSingleChat();
		MessageHeader header;

		char content_type;
		char reserve_ch;
		short reserve_sh;
		int to_uid;
		int msg_length;
		// 后面紧跟着消息内容
	};

	struct CSForbidChatInfo		// 8152
	{
		CSForbidChatInfo();
		MessageHeader header;
	};

	struct SCSingleChat				// 8101	下发私聊
	{
		SCSingleChat();
		MessageHeader header;

		int	from_uid;
		long long from_uuid;
		UserName username;			// char [32]
		char sex;
		char camp;
		char vip_level;
		char prof;
		char authority_type;
		char content_type;
		short level;
		char tuhaojin_color;		// 土豪金颜色，0 表示未激活
		char bigchatface_status;	// 聊天大表情，0 表示未激活
		char personalize_window_bubble_type;		// 个性聊天框（气泡），0 表示未激活
		char personalize_window_avatar_type;		// 个性聊天框（头像），0 表示未激活
		long long avatar_timestamp;
		unsigned int msg_timestamp;
		unsigned int msg_length;
		// 后面紧跟着消息内容
	};

	struct SCSingleChatUserNotExist		// 8102	通知目标不在线
	{
		SCSingleChatUserNotExist();
		MessageHeader header;

		int	to_uid;
	};

	struct SCOpenLevelLimit
	{
		SCOpenLevelLimit();
		MessageHeader header;

		int ignore_level_limit;
		short is_forbid_audio_chat;
		short is_forbid_change_avatar;						// 是否允许更换头像
		int chat_limit_condition_type;						// 聊天限制条件类型 CHAT_LIMIT_CONDITION_TYPE_AND=0:同时满足角色等级和vip等级， CHAT_LIMIT_CONDITION_TYPE_OR=1:满足其中一个条件
		int open_level_list[OPENLEVEL_LIMIT_TYPE_MAX];
		short vip_level_list[OPENLEVEL_LIMIT_TYPE_MAX];
	};

	struct SCForbidChatInfo		//8104 封禁信息
	{
		SCForbidChatInfo();
		MessageHeader header;

		static const int MAX_FORBID_UID_COUNT = 500;

		int forbid_uid_count;
		int forbid_uid_list[MAX_FORBID_UID_COUNT];
	};

	struct SCForbidUserInfo		// 8105	个人禁言信息
	{
		SCForbidUserInfo();

		MessageHeader header;

		unsigned int forbid_talk_end_timestamp;
	};
}

#pragma pack(pop)

#endif // __MSGCHATMSG_H__

