#include "roleotherfunc.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/string/gameworldstr.h"
#include "obj/character/role.h"
#include "gameworld/world.h"
#include "gameworld/scene/scenemanager.h"
#include "gameworld/scene//scene.h"
#include "globalconfig/otherconfig.h"
#include "friend/teaminfo.hpp"
#include "global/team/teammanager.hpp"
#include "global/team/team.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "other/daycounter/daycounter.hpp"
#include "gameworld/other/route/mailroute.hpp"
#include "config/logicconfigmanager.hpp"
#include "fb/yaoshoujitanteamfbconfig.hpp"
#include "fb/towerdefendteamconfig.hpp"
#include "fb/fbequipconfig.hpp"

void RoleOtherFunc::CheckTeamFbAssistReward(Role *team_leader_role, int team_fb_type, int mode)
{
	return;

	//if (nullptr == team_leader_role)
	//{
	//	return;
	//}

	//TeamInfo *team_info = team_leader_role->GetTeamInfo();
	//if (team_info->GetTeamIndex() <= 0)
	//{
	//	return;
	//}

	//Team *team = TeamManager::Instance().GetTeam(team_info->GetTeamIndex());
	//if (nullptr == team)
	//{
	//	return;
	//}

	//if (!team->IsLeader(team_leader_role->GetUserId()))
	//{
	//	return;
	//}

	//int fb_daycount_id = 0;
	//int fb_max_times = 0;

	//switch (team_fb_type)
	//{
	//case FBManager::FBCT_YAOSHOUJITANG_TEAM:
	//{
	//	fb_daycount_id = DayCounter::DAYCOUNT_ID_YAOSHOUJITAN_JOIN_TIMES;

	//	const YaoShouJiTanTeamFBModeConfig *mode_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetFbModeCfg(mode);
	//	if (NULL != mode_cfg)
	//	{
	//		fb_max_times = mode_cfg->free_join_times;
	//	}
	//}
	//break;

	//case FBManager::FBCT_TOWERDEFEND_TEAM:
	//{
	//	fb_daycount_id = DayCounter::DAYCOUNT_ID_TEAM_TOWERDEFEND_JOIN_TIMES;

	//	const  TeamTowerDefendOtherCfg &other_cfg = LOGIC_CONFIG->GetTeamTowerDefendConfig().GetOtherCfg();
	//	fb_max_times = other_cfg.free_join_times;
	//}
	//break;

	//case FBManager::FBCT_EQUIP_TEAM_FB:
	//{
	//	fb_daycount_id = DayCounter::DAYCOUNT_ID_TEAM_EQUIP_FB_JOIN_TIMES;

	//	const FBEquipOtherCfg &other_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetOtherCfg();
	//	fb_max_times = other_cfg.join_times;
	//}
	//break;

	//default:
	//	return;
	//}

	//if (fb_max_times <= 0 || fb_daycount_id <= 0) return;

	//int assist_daycount_id = DayCounter::DAYCOUNT_ID_TEAM_FB_ASSIST_TIMES;
	//int assist_max_times = LOGIC_CONFIG->GetOtherCfg().GetOtherCfg().team_fb_assist_times;

	//if (assist_max_times <= 0) return;

	//int member_uid_list[MAX_TEAM_MEMBER_NUM] = { 0 };
	//int member_count = team->GetMemberUidList(member_uid_list, MAX_TEAM_MEMBER_NUM);
	//
	//for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
	//{
	//	Role *member_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(member_uid_list[i]));
	//	if (nullptr == member_role) continue;

	//	// 还有进入次数则不给予协助奖励，进入就扣次数了，所以 <=
	//	if (member_role->GetDayCounter()->GetDayCount(fb_daycount_id) <= fb_max_times) continue;
	//	// 协助次数没有则不给予协助奖励
	//	if (member_role->GetDayCounter()->GetDayCount(assist_daycount_id) >= assist_max_times) continue;

	//	member_role->GetDayCounter()->DayCountIncrease(assist_daycount_id);

	//	static MailContentParam mail_param;
	//	mail_param.Reset();

	//	SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_team_fb_assist_reward_mail_content);

	//	mail_param.AddItem(LOGIC_CONFIG->GetOtherCfg().GetOtherCfg().team_fb_assist_gift);

	//	MailRoute::MailToRole(member_role, SYSTEM_MAIL_REASON_INVALID, mail_param);
	//}
}