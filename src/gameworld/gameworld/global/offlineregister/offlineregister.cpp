#include "offlineregister.hpp"
#include "servercommon/servercommon.h"
#include "config/touzijihuaconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/chongzhiconfig.hpp"

OfflineRegister::OfflineRegister()
	: m_user_id(INVALID_USER_ID), m_increase_charm(0), m_last_divorce_time(0), m_chongzhi_cmd_flag(0), m_red_paper_consume_gold(0), m_red_paper_lucky_value(0),
	m_space_cai_count(0), m_space_gift_count(0), m_qingyuan_bless_days(0)
{
}

OfflineRegister::OfflineRegister(const UserID &user_id)
	: m_user_id(user_id), m_increase_charm(0), m_last_divorce_time(0), m_chongzhi_cmd_flag(0), m_red_paper_consume_gold(0), m_red_paper_lucky_value(0),
	m_space_cai_count(0), m_space_gift_count(0), m_qingyuan_bless_days(0)
{
}

OfflineRegister::~OfflineRegister()
{

}

void OfflineRegister::Init(const OfflineRegisterParam::OfflineRegisterAttr &attr)
{
	m_user_id = IntToUid(attr.role_id);
	m_increase_charm = attr.increase_charm;
	m_last_divorce_time = attr.last_divorce_time;
	m_chongzhi_cmd_flag = attr.chongzhi_cmd_flag;
	m_red_paper_consume_gold = attr.red_paper_consume_gold;
	m_red_paper_lucky_value = attr.red_paper_lucky_value;
	m_space_cai_count = attr.space_cai_count;
	m_space_gift_count = attr.space_gift_count;
	m_qingyuan_bless_days = attr.qingyuan_bless_days;
	m_guild_box_info = attr.guild_box_info;
}

void OfflineRegister::GetAttr(OfflineRegisterParam::OfflineRegisterAttr *attr)
{
	attr->role_id = UidToInt(m_user_id);
	attr->increase_charm = m_increase_charm;
	attr->last_divorce_time = m_last_divorce_time;
	attr->chongzhi_cmd_flag = m_chongzhi_cmd_flag;
	attr->red_paper_consume_gold = m_red_paper_consume_gold;
	attr->red_paper_lucky_value = m_red_paper_lucky_value;
	attr->space_cai_count = m_space_cai_count;
	attr->space_gift_count = m_space_gift_count;
	attr->qingyuan_bless_days = m_qingyuan_bless_days;
	attr->guild_box_info = m_guild_box_info;
}

void OfflineRegister::OnChongzhiCmd(int chongzhi_num)
{
	UNSTD_STATIC_CHECK(CHONGZHI_REWARD_CONFIG_MAX_NUM <= (int)sizeof(m_chongzhi_cmd_flag) * 8);

	const ChongzhiReward *reward_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetExtraRewardByNum(chongzhi_num);
	if (NULL != reward_cfg)
	{
		m_chongzhi_cmd_flag |= (1 << reward_cfg->seq);
	}
}

bool OfflineRegister::CanRemove(unsigned int now_second)
{
	if (0 != m_increase_charm || 0 != m_last_divorce_time || 0 != m_chongzhi_cmd_flag || 0 != m_red_paper_consume_gold || 0 != m_red_paper_lucky_value || 
		0 != m_space_cai_count || 0 != m_space_gift_count || 0 != m_qingyuan_bless_days || 0 != m_guild_box_info.dayid)
	{
		return false;
	}

	return true;
}

