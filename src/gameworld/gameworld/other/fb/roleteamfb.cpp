#include "roleteamfb.hpp"
#include "servercommon/commondata.hpp"
#include "obj/character/role.h"
#include "protocal/msgfb.h"

RoleTeamFB::RoleTeamFB() : m_role(NULL),  m_open_times(0), m_assist_reward_times(0)
{

}

RoleTeamFB::~RoleTeamFB()
{

}

void RoleTeamFB::Init(Role *role)
{
	m_role = role;
}

void RoleTeamFB::GetInitParam()
{

}

void RoleTeamFB::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
}

void RoleTeamFB::SendInfo()
{
	Protocol::SCTeamFBUserInfo tfbui;

	tfbui.team_equip_fb_is_first = 0; // m_role->GetCommonDataParam()->has_enter_team_fb_equip > 0 ? 0 : 1;
	tfbui.team_tower_defend_fb_is_first = 0; // m_role->GetCommonDataParam()->has_enter_team_fb_tower_defend > 0 ? 0 : 1; 去掉免费次数
	tfbui.team_yaoshoujitan_fb_is_first = m_role->GetCommonDataParam()->has_enter_team_yaoshoujitan_fb > 0 ? 0 : 1;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&tfbui, sizeof(tfbui));
}
