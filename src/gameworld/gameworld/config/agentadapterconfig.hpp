#pragma once
#ifndef __AGENT_ADAPTER_CONFIG_HPP__
#define __AGENT_ADAPTER_CONFIG_HPP__
#include "servercommon/configcommon.h"
#include "servercommon/configbase.h"
#include "servercommon/chatserverdef.h"

union PlatUnion
{
	int id;
	char spid[4];
};

struct AgentAdapterOtherCfg
{
	AgentAdapterOtherCfg() : gm_account_forbid_offline_interval(0) {}

	int gm_account_forbid_offline_interval;		//gm 测试账号封禁离线间隔
};

struct ChannelChatLimitCfg
{
	ChannelChatLimitCfg() : level_limit(0), vip_level_limit(0)
	{
	}

	int level_limit;
	int vip_level_limit;
};

class AgentAdapterConfig : public ConfigBase
{
public:
	AgentAdapterConfig();
	virtual ~AgentAdapterConfig();

	bool Init(const std::string &path, std::string *err);

	const AgentAdapterOtherCfg & GetOtherCfg() { return m_other_cfg; }

	bool IsSingleChatMustFirend() { return 0 != m_single_chat_must_be_friend_flag; }
	bool IsSingleChatMustVip() { return 0 != m_single_chat_must_be_vip_flag; }

	bool IsForbidGmAccountOfflineTooLong() { return m_is_forbid_gm_account_offline_too_long; }
	bool IsCreateRoleMailNotice() { return m_is_create_role_mail_notice; }
	bool IsForbidChagneAvatar() { return m_is_forbid_change_avatar; }

	const ChannelChatLimitCfg * GetChannelChatLimitCfg(int channel_type);
	void CmdSetChannelChatLevel(int channel_type, int level);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitSingleChatFriendLimitCfg(TiXmlElement *RootElement);
	int InitChannelChatLimitCfg(TiXmlElement *RootElement);
	int InitSingleChatVipLimitCfg(TiXmlElement *RootElement);
	int InitGmAccountForbidCfg(TiXmlElement *RootElement);
	int InitCreateRoleMailNoticeCfg(TiXmlElement *RootElement);
	int InitForbidChangeAvatarCfg(TiXmlElement *RootElement);

	AgentAdapterOtherCfg m_other_cfg;

	int m_single_chat_must_be_friend_flag;				// 私聊必须是好友关系
	int m_single_chat_must_be_vip_flag;					// vip才允许私聊 或者 vip私聊过你，你才允许跟这个玩家私聊

	ChannelChatLimitCfg m_channel_chat_limit_cfg_list[OPENLEVEL_LIMIT_TYPE_MAX];		// 频道聊天限制

	bool m_is_forbid_gm_account_offline_too_long;		// 是否封禁长时间离线gm账号
	bool m_is_create_role_mail_notice;					// 是否创角邮件提醒
	bool m_is_forbid_change_avatar;						// 是否禁止更换头像
};

#endif