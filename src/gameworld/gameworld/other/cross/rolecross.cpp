#include "rolecross.h"
#include <cmath>
#include "servercommon/struct/roleallparam.hpp"
#include "servercommon/struct/roleglobalmoduleinfo.hpp"
#include "obj/character/role.h"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "servercommon/serverconfig/localconfig.hpp"
#include "internalcomm.h"
#include "global/cross/crossactivity/crossrecordmanager.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "config/joinlimitconfig.hpp"
#include "config/crossteamfbconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "scene/scene.h"
#include "protocal/msgactivity.hpp"
#include "loginserver/engineadapter.h"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"
#include "servercommon/string/crossstr.h"
#include "other/route/mailroute.hpp"
#include "friend/teaminfo.hpp"
#include "servercommon/serverconfig/crossmultiuserchallengeconfig.hpp"
#include "global/team/team.hpp"
#include "servercommon/serverconfig/crosstuanzhanconfig.hpp"
#include "servercommon/serverconfig/crossbossconfig.hpp"
#include "servercommon/serverconfig/crossguildbattleconfig.hpp"
#include "servercommon/serverconfig/crosstianjiangbossconfig.hpp"
#include "servercommon/serverconfig/crossshenwubossconfig.hpp"
#include "servercommon/serverconfig/crossshuijingconfig.hpp"
#include "other/event/eventhandler.hpp"
#include "world.h"
#include "servercommon/string/gameworldstr.h"
#include "item/knapsack.h"
#include "other/capability/capability.hpp"
#include "other/daycounter/daycounter.hpp"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "global/guild/guild.hpp"
#include "global/guild/guildmanager.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "other/shenshou/shenshou.hpp"
#include "servercommon/struct/structcommon.h"
#include "item/itempool.h"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "global/team/teammanager.hpp"
#include "other/rank/crosspersonrankshadow.hpp"
#include "other/vip/vipconfig.hpp"
#include "other/vip/vip.hpp"
#include "gameworld/global/cross/crossmanager.h"
#include "servercommon/serverconfig/crossfishingconfig.hpp"
#include "protocal/msgfb.h"
#include "gameworld/global/bossfamily/bossfamilyconfig.hpp"
#include "gameworld/scene/sceneregister/sceneregister.hpp"

RoleCross::RoleCross() : m_role(NULL), m_last_cross_req_time(0), m_allow_to_cross_flag(0)
{
}

RoleCross::~RoleCross()
{

}

void RoleCross::InitParam(Role *role, const RoleCrossParam &param)
{
	m_role = role;
	m_param = param;

	{
		int init_cross_1v1_score = Cross1V1CommonConfig::Instance().GetInitScore();
		if (m_param.cross_1v1_score < init_cross_1v1_score)
		{
			m_param.cross_1v1_score = init_cross_1v1_score;
		}

		unsigned int cross_info_clear_time = Cross1V1CommonConfig::Instance().GetCrossInfoClearTime();
		if (m_param.cross_1v1_info_last_clear_time < cross_info_clear_time)
		{
			m_param.cross_1v1_score = init_cross_1v1_score;
			m_param.cross_1v1_week_win_count = 0;
			m_param.cross_1v1_week_lose_count = 0;
			m_param.cross_1v1_day_win_count = 0;
			m_param.cross_1v1_dur_win_count = 0;
			m_param.cross_1v1_dur_lose_count = 0;
			m_param.cross_1v1_left_hp = 0;
			m_param.cross_1v1_day_lose_count = 0;
			m_param.cross_1v1_dur_win_max_count = 0;
			m_param.cross_1v1_day_match_fail_count = 0;

			m_param.cross_1v1_info_last_clear_time = cross_info_clear_time;
		}
	}

	{
		if (m_param.cross_multiuser_challenge_score <= 0)
		{
			m_param.cross_multiuser_challenge_score = CROSS_MULTIUSER_CHALLENGE_INIT_SCORE;
		}
	}

	if (m_param.cross_original_uuid <= 0)
	{
		static const int PLAT_TYPE = LocalConfig::Instance().GetPlatType();
		m_param.cross_original_uuid = UniqueUserIDToLongLong(UniqueUserID(PLAT_TYPE, m_role->GetUserId()));
	}

	if (!CrossConfig::Instance().IsHiddenServer())
	{
		m_param.merge_server_id = LocalConfig::Instance().GetMergeServerId();
	}

	m_cross_original_unique_user_id = LongLongToUniqueUserID(m_param.cross_original_uuid);
}

void RoleCross::GetInitParam(RoleCrossParam *param)
{
	*param = m_param;
}

void RoleCross::Update(time_t now_sec, unsigned long interval)
{
	if (0 != m_param.cross_1v1_weekchange_reward_timestamp && (unsigned int)now_sec >= m_param.cross_1v1_weekchange_reward_timestamp)
	{
		this->OnCross1V1WeekChangeReward();
	}
}

void RoleCross::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid) return;

	{
		m_param.cross_xiuluo_tower_buy_realive_count = 0;
		m_param.cross_xiuluo_tower_add_gongji_per = 0;
		m_param.cross_xiuluo_tower_add_hp_per = 0;
		m_param.cross_xiuluotower_daily_drop_title_get_num = 0;
		m_param.cross_xiuluotower_daily_gold_box_title_get_num = 0;
		m_param.cross_xiuluotower_daily_drop_mount_get_num = 0;

		m_param.cross_guild_battle_daily_drop_wing_get_num = 0;

		this->SendCrossXiuluoTowerInfo();
	}

	{
		// 策划要求屏蔽1v1每日活动奖励
// 		int join_cross_1v1_times = m_param.cross_1v1_day_lose_count + m_param.cross_1v1_day_win_count;
// 		if (join_cross_1v1_times > 0)
// 		{
// 			// 发送跨服1v1每日活动奖励
// 			Cross1V1DayDurWinReward reward_cfg;
// 			Cross1V1CommonConfig::Instance().GetDayDurWinReward(m_param.cross_1v1_dur_win_max_count, &reward_cfg);
// 			int reward_honor = join_cross_1v1_times * Cross1V1CommonConfig::Instance().GetJoinHonor() + reward_cfg.honor; 
// 			static MailContentParam contentparam; contentparam.Reset();
// 
// 			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] = reward_honor;
// 
// 			int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_cross_1v1_join_reward_subject);
// 			int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_cross_1v1_join_reward_content);
// 			if (length1 > 0 && length2 > 0)
// 			{
// 				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
// 			}
// 		}

		m_param.cross_1v1_day_win_count = 0;
		m_param.cross_1v1_day_lose_count = 0;
		m_param.cross_1v1_dur_win_count = 0;
		m_param.cross_1v1_dur_lose_count = 0;
		m_param.cross_1v1_left_hp = 0;
		m_param.cross_1v1_dur_win_max_count = 0;
		m_param.cross_1v1_match_time = 0;
		m_param.cross_1v1_xiazhu_seq = 0;
		m_param.cross_1v1_xiazhu_gold = 0;
		m_param.cross_1v1_fetch_xiazhu_reward_flag = 0;
		m_param.cross_1v1_curr_activity_add_honor = 0;
		m_param.cross_1v1_curr_activity_add_score = 0;
		this->SendCross1V1SelfInfo();


		// 跨服1v1日志
		char tmp_buf[256] = {0}; memset(tmp_buf, 0, sizeof(tmp_buf));
		SNPRINTF(tmp_buf, sizeof(tmp_buf), "day_win:%d,lose:%d,match_fail:%d week_win:%d week_lose%d max_dur_win:%d left_hp:%d", 
			(int)m_param.cross_1v1_day_win_count, (int)m_param.cross_1v1_day_lose_count, (int)m_param.cross_1v1_day_match_fail_count,
			(int)m_param.cross_1v1_week_win_count, (int)m_param.cross_1v1_week_lose_count, (int)m_param.cross_1v1_dur_win_max_count,
			(int)m_param.cross_1v1_left_hp);

		ROLE_LOG_QUICK10(LOG_TYPE_CROSS_1V1, m_role, m_param.cross_1v1_score, m_role->GetCrossHonor(), NULL, NULL, 
			(int)m_param.cross_1v1_dur_win_count, (int)m_param.cross_1v1_dur_lose_count, 0, 0); 
	}

	// 跨服团战
	{
		// 全服奖励（目前叫参与奖励）每次活动期间只能领一次
		// m_param.cross_guildbattle_server_reward_flag = 0;
		// m_param.cross_guildbattle_guild_reward_flag = 0;
	}

	{
		// 跨服牧场获取积分的次数每天重置
		m_param.cross_pasture_today_get_score_times = 0;
	}

	{
		//跨服boss进入次数重置
		m_param.cross_boss_enter_times_limit = 0;
	}

	{
		// 跨服组队本
		m_param.cross_team_fb_day_count = 0;
		this->SendCrossTeamRBInfo();
	}

	{
		// 跨服帮派战
		memset(m_param.cross_guildbattle_task_reward_flag, 0, sizeof(m_param.cross_guildbattle_task_reward_flag));
		memset(m_param.cross_guildbattle_task_record, 0, sizeof(m_param.cross_guildbattle_task_record));
	}

	// 跨服天将boss
	{
		m_param.cross_tianjiang_boss_buy_enter_count = 0;
		m_param.cross_tianjiang_boss_enter_count = 0;

		this->SendCrossTianjiangBossInfo();
	}

	// 跨服神武boss
	{
		m_param.cross_shenwu_boss_buy_weary_value_limit = 0;
		m_param.cross_shenwu_boss_weary_value = 0;

		this->SendCrossShenwuBossInfo();
	}

	// 跨服水晶
	{
		this->OnCrossShuijingDayChagne();
	}
}

void RoleCross::OnWeekChange()
{
	if (0 == m_param.cross_1v1_weekchange_reward_timestamp)
	{
		unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		// 周奖励延迟10s结算，等待跨服1v1排行同步
		m_param.cross_1v1_weekchange_reward_timestamp = now_sec + 5;
	}
}

void RoleCross::OnLogin()
{
	// 同步基本在这里执行,OnUpdateCrossRecord里面基本执行不到
	this->OnSyncCross1V1Info();
	this->SyncCrossMultiuserChallengeRecordInfo();
	this->SyncCrossTuanzhanRecordInfo();
	this->SyncCrossPastureRecordInfo();
	this->SyncCrossBossRecordInfo();
	this->SyncCrossCommonRecordInfo();
}

void RoleCross::OnLogout()
{
	this->CancelCrossMultiuserChallengeMatching();
	this->OnCrossTeamFBOption(CROSS_TEAM_FB_STATE_OPTION_QUIT, 0, 0, 1);
}

void RoleCross::OnRoleLeaveTeam()
{
	this->CancelCrossMultiuserChallengeMatching();
}

void RoleCross::OnStartCrossReq(int activity_type, bool is_force, short param_1, unsigned short param_2, unsigned short param_3)
{
	if (m_role->IsInCross()) return;

	if (!m_role->GetRoleStatusManager()->CanEnterFB())
	{
		return;
	}
	
	if (activity_type <= CROSS_ACTIVITY_TYPE_INVALID || activity_type >= CROSS_ACTIVITY_TYPE_RESERVED)
	{
		return;
	}

	if (CROSS_ACTIVITY_TYPE_CROSS_XIULUO_TOWER == activity_type)
	{
		JoinLimitUnit limit_unit;
		bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_CROSS_XIULUOTA, &limit_unit);

		if (is_limit && m_role->GetLevel() < limit_unit.level)
		{
			m_role->NoticeNum(errornum::EN_CROSS_XIULUOTA_LEVEL_LIMIT);
			return;
		}
	}
	else if (CROSS_ACTIVITY_TYPE_CROSS_BOSS == activity_type)
	{
		JoinLimitUnit limit_unit;
		bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_CROSS_BOSS, &limit_unit);

		if (is_limit && m_role->GetLevel() < limit_unit.level)
		{
			m_role->NoticeNum(errornum::EN_CROSS_BOSS_LEVEL_LIMIT);
			return;
		}
	}
	else if (CROSS_ACTIVITY_TYPE_CROSS_GUILDBATTLE == activity_type)
	{
		const CrossGuildBattleOtherCfg &other = CrossGuildBattleConfig::Instance().GetOtherCfg();
		if (m_role->GetLevel() < other.level_limit)
		{
			return;
		}

		int opengame_day = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerDayIndex() + 1;
		if (opengame_day < other.openserver_limit)
		{
			return;
		}

		if (param_1 <= 0 || NULL == CrossGuildBattleConfig::Instance().GetBattleSceneCfg(param_1))
		{
			return;
		}

		Guild *guild = GuildManager::Instance().GetGuild(m_role->GetGuildID());
		if (NULL == guild)
		{
			m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_GUILD_LIMIT);
			return;
		}

		m_param.cross_guildbattle_scene_id = param_1;
		guild->GetTuanzhuangName(m_param.cross_guild_tuanzhang_name);
		this->SetCrossGuildBattleTuanzhangProf(guild->GetTuanzhangProf());
		this->SetCrossGuildBattleTuanzhangSex(guild->GetTuanzhangSex());
	}
	else if (CROSS_ACTIVITY_TYPE_TIANJIANG_BOSS == activity_type)
	{
		if (!CrossManager::Instance().IsCrossServerConnected())
		{
			return;
		}

		const CrossTianjiangBossOtherCfg &other_cfg = CrossTianjiangBossConfig::Instance().GetOtherCfg();
		if (!other_cfg.is_open)
		{
			return;
		}

		const int can_enter_count = LOGIC_CONFIG->GetVipConfig().GetAuthParam(m_role->GetVip()->GetVipLevel(), VAT_CROSS_TIANJIANG_BOSS_ENTER_TIMES);

		if (m_param.cross_tianjiang_boss_enter_count >= can_enter_count)
		{
			m_role->NoticeNum(errornum::EN_CROSS_TIANJIANG_BOSS_ENTER_COUNT_LIMIT);
			return;
		}

		const CrossTianjiangBossEnterCostConfig *cost_cfg = CrossTianjiangBossConfig::Instance().GetCostCfg(m_param.cross_tianjiang_boss_enter_count);
		if (nullptr == cost_cfg)
		{
			return;
		}

		if (cost_cfg->is_bind_gold)
		{
			if (cost_cfg->cost_num > 0 && !m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(cost_cfg->cost_num))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}

			m_role->GetKnapsack()->GetMoney()->UseAllGold(cost_cfg->cost_num, "enter_cross_tianjiang");
		}
		else
		{
			if (cost_cfg->cost_num > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(cost_cfg->cost_num))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}

			m_role->GetKnapsack()->GetMoney()->UseGold(cost_cfg->cost_num, "enter_cross_tianjiang");
		}

		// 增加进入次数、愤怒值清零
		++m_param.cross_tianjiang_boss_enter_count;
		m_param.cross_tianjiang_boss_angry_val = 0;
		m_param.cross_tianjiang_boss_enter_bossid = param_1;
	}
	else if (CROSS_ACTIVITY_TYPE_SHENWU_BOSS == activity_type)
	{
		if (!CrossManager::Instance().IsCrossServerConnected())
		{
			return;
		}

		const CrossShenwuBossOtherCfg &other_cfg = CrossShenwuBossConfig::Instance().GetOtherCfg();

		if (!other_cfg.is_open)
		{
			return;
		}

		const tm *local_time = EngineAdapter::Instance().LocalTime();
		
		if ((local_time->tm_hour < other_cfg.open_time / 100) || (local_time->tm_hour == other_cfg.open_time / 100 && local_time->tm_min < other_cfg.open_time % 100))
		{
			m_role->NoticeNum(errornum::EN_CROSS_SHENWU_BOSS_ENTER_TIMES_LIMIT);
			return;
		}

		if ((local_time->tm_hour > other_cfg.close_time / 100) || (local_time->tm_hour == other_cfg.close_time / 100 && local_time->tm_min > other_cfg.close_time % 100))
		{
			m_role->NoticeNum(errornum::EN_CROSS_SHENWU_BOSS_ENTER_TIMES_LIMIT);
			return;
		}

		m_param.cross_shenwu_boss_enter_bossid = param_1;
	}
	else if (CROSS_ACTIVITY_TYPE_COMMON_BOSS == activity_type)
	{
		if (!this->OnEnterCrossCommonBoss(param_1, param_2, param_3))
		{
			return;
		}
	}

	else if (CROSS_ACTIVITY_TYPE_FISHING == activity_type)
	{
		const CrossFishingOtherConfig& other_cfg = CrossFishingConfig::Instance().GetOtherCfg();
		if (m_role->GetLevel() < other_cfg.open_level)
		{
			m_role->NoticeNum(errornum::EN_CROSS_BOSS_LEVEL_LIMIT);
			return;
		}
	}

	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (now_second < m_last_cross_req_time + 5)
	{
		return;
	}

	m_last_cross_req_time = now_second;

	if (!is_force)
	{
		if (CROSS_ACTIVITY_TYPE_CROSS_GUILDBATTLE != activity_type && ActivityShadow::Instance().IsCrossActivityClose(activity_type))
		{
			return;
		}

		if (!m_role->GetRoleStatusManager()->CanStartCross())
		{
			return;
		}
	}

	if (CROSS_ACTIVITY_TYPE_CROSS_1V1 == activity_type)
	{
		EventHandler::Instance().OnEnterCross1v1(m_role);
	}
	else if (CROSS_ACTIVITY_TYPE_CROSS_GUILDBATTLE == activity_type)
	{
		// 六界战场开启状态下，进入活动才算参与
		if (ActivityShadow::Instance().IsCrossActivityOpen(activity_type))
		{
			Guild *guild = GuildManager::Instance().GetGuild(m_role->GetGuildID());
			if (NULL != guild)
			{
				guild->OnMemberEnterGuildBattle(m_role);
			}
		}
	}

	static RoleAllParam all_param;
	all_param.Reset();

	m_role->GetCrossRoleParam(&all_param);

	static const int PLAT_TYPE = LocalConfig::Instance().GetPlatType();

	static crossgameprotocal::GameCrossStartCrossReq gcscr;
	gcscr.is_force = (is_force ? 1 : 0);
	gcscr.cross_activity_type = activity_type;
	gcscr.plat_type = PLAT_TYPE;
	m_role->GetPlatName(gcscr.pname);
	gcscr.uid = UidToInt(m_role->GetUserId());

	TLVSerializer outstream;
	outstream.Reset(gcscr.role_cross_param_data, sizeof(gcscr.role_cross_param_data));
	if (!all_param.Serialize(outstream, true)) 
	{
		return;
	}

	gcscr.role_cross_param_data_len = outstream.Size();

	int send_len = sizeof(gcscr) - sizeof(gcscr.role_cross_param_data) + gcscr.role_cross_param_data_len;
	InternalComm::Instance().SendToCross((const char *)&gcscr, send_len);
}

void RoleCross::OnStartCrossAck(crossgameprotocal::CrossGameStartCrossAck *cgsca)
{
	if (0 != cgsca->result) return;

	// 通知玩家退出组队

	if (nullptr != m_role && m_role->GetTeamInfo()->InTeam())
	{
		TeamManager::Instance().OnExitTeam(m_role);
	}

	this->CheckCreateCrossRecord();

	static Protocol::SCCrossEnterServer ecs;
	ecs.cross_activity_type = cgsca->cross_activity_type;
	STRNCPY(ecs.login_server_ip, cgsca->login_server_ip, sizeof(ecs.login_server_ip));
	ecs.login_server_port = cgsca->login_server_port;
	F_STRNCPY(ecs.pname, cgsca->pname, sizeof(ecs.pname));
	ecs.login_time = cgsca->login_time;

	UNSTD_STATIC_CHECK(sizeof(ecs.login_str) == sizeof(cgsca->login_str));
	memcpy(ecs.login_str, cgsca->login_str, sizeof(ecs.login_str));

	ecs.anti_wallow = cgsca->anti_wallow;
	ecs.reserved1 = 0;
	ecs.server = cgsca->server;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ecs, sizeof(ecs));

	m_allow_to_cross_flag = 1;

	gamelog::g_log_debug.printf(LL_DEBUG, "StartCrossAck:: ip:%s port:%d  pname:%s server:%d", 
		ecs.login_server_ip, ecs.login_server_port, ecs.pname, ecs.server);

	ROLE_LOG_QUICK6(LOG_TYPE_CROSS_JOIN, m_role, m_role->GetLevel(), cgsca->cross_activity_type, "Join", NULL);
}

void RoleCross::CheckCreateCrossRecord()
{
	CrossRecordManager::Instance().GetCrossRecord(m_role, true);
}

bool RoleCross::IsFromSameGameServer(Role *role)
{
	if (nullptr == role)
	{
		return false;
	}

	if (role->GetRoleCross()->m_cross_original_unique_user_id.plat_type == m_cross_original_unique_user_id.plat_type &&
		role->GetRoleCross()->m_param.merge_server_id == m_param.merge_server_id)
	{
		return true;
	}

	return false;
}

void RoleCross::OnCrossXiuluoTowerBuyBuff(bool is_buy_realive)
{
	return;

	//if (ActivityShadow::Instance().IsCrossActivityClose(CROSS_ACTIVITY_TYPE_CROSS_XIULUO_TOWER))	
	//{
	//	return;
	//}

	//if (is_buy_realive)
	//{
	//	if (m_param.cross_xiuluo_tower_buy_realive_count >= 5)
	//	{
	//		m_role->NoticeNum(errornum::EN_CROSS_XIULUOTA_GUWU_LIMIT_TIMES);
	//		return;
	//	}

	//	if (!m_role->GetKnapsack()->GetMoney()->UseGold(30, "CrossXiuluoTowerBuyRealive"))
	//	{
	//		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
	//		return;
	//	}

	//	++ m_param.cross_xiuluo_tower_buy_realive_count;
	//	m_role->NoticeNum(noticenum::NT_CROSS_BUY_REALIVE_GUWU_SUCC);

	//	gamelog::g_log_cross.printf(LL_INFO, "CrossXiuluota BuyRealiveCount user %d %s, realive_count %d",
	//		m_role->GetUID(), m_role->GetName(), m_param.cross_xiuluo_tower_buy_realive_count);
	//}
	//else
	//{
	//	static const int GOLD_ADD_ATTR_PER_MAX = 50;

	//	if (m_param.cross_xiuluo_tower_add_gongji_per >= GOLD_ADD_ATTR_PER_MAX && m_param.cross_xiuluo_tower_add_hp_per >= GOLD_ADD_ATTR_PER_MAX)
	//	{
	//		m_role->NoticeNum(errornum::EN_CROSS_XIULUOTA_BUY_REALIVE_LIMIT_TIMES);
	//		return;
	//	}

	//	if (!m_role->GetKnapsack()->GetMoney()->UseGold(20, "CrossXiuluoTowerBuyBuff"))
	//	{
	//		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
	//		return;
	//	}

	//	m_param.cross_xiuluo_tower_add_gongji_per += 5;
	//	m_param.cross_xiuluo_tower_add_hp_per += 5;

	//	if (m_param.cross_xiuluo_tower_add_gongji_per > GOLD_ADD_ATTR_PER_MAX)
	//	{
	//		m_param.cross_xiuluo_tower_add_gongji_per = GOLD_ADD_ATTR_PER_MAX;
	//	}

	//	if (m_param.cross_xiuluo_tower_add_hp_per > GOLD_ADD_ATTR_PER_MAX)
	//	{
	//		m_param.cross_xiuluo_tower_add_hp_per = GOLD_ADD_ATTR_PER_MAX;
	//	}

	//	m_role->NoticeNum(noticenum::NT_CROSS_XIULUOTA_GUWU_SUCC);

	//	gamelog::g_log_cross.printf(LL_INFO, "CrossXiuluota BuyBuff user %d %s, add_hp %d, add_gongji %d",
	//		m_role->GetUID(), m_role->GetName(), m_param.cross_xiuluo_tower_add_hp_per, m_param.cross_xiuluo_tower_add_gongji_per);
	//}

	//this->SendCrossXiuluoTowerInfo();
}

void RoleCross::SendCrossXiuluoTowerInfo()
{
	static Protocol::SCCrossXiuluoTowerInfo cxti;
	cxti.buy_realive_count = m_param.cross_xiuluo_tower_buy_realive_count;
	cxti.add_gongji_per = m_param.cross_xiuluo_tower_add_gongji_per;
	cxti.add_hp_per = m_param.cross_xiuluo_tower_add_hp_per;
	cxti.uuid = UniqueUserIDToLongLong(m_role->GetUniqueUserID());

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cxti, sizeof(cxti));
}

void RoleCross::OnCrossMatch1v1Req()
{
	if (m_role->IsInCross())
	{
		return;
	}

	if (!ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_1V1))	
	{
		m_role->NoticeNum(errornum::EN_ENTER_ACTIVITY_NOT_START);
		return;
	}

	if (m_role->GetLevel() < CROSS_ACTIVITY_1V1_ROLE_LEVEL)
	{
		m_role->NoticeNum(errornum::EN_ENTER_ACTIVITY_FB_LEVEL_LIMIT);
		return;
	}

	if (m_role->GetCapability()->GetTotalCapability() < CROSS_ACTIVITY_1V1_ROLE_CAPABILITY)
	{
		m_role->NoticeNum(errornum::EN_CROSS_1V1_CAPABILITY_LIMIT);
		return;
	}

	if (NULL != m_role->GetScene() && Scene::SCENE_TYPE_CROSS_1V1 != m_role->GetScene()->GetSceneType())
	{
		if (!m_role->GetRoleStatusManager()->CanEnterFB(false, false))
		{
			m_role->NoticeNum(errornum::EN_1V1_CANNOT_MATCH_STATUS);
			return;
		}
	}

	m_param.cross_1v1_match_time = (unsigned int)(EngineAdapter::Instance().Time());

	crossgameprotocal::GameCrossActivity1V1MatchReq gcamr;
	gcamr.uuid = UniqueUserIDToLongLong(m_role->GetUniqueUserID());
	gcamr.prof = m_role->GetProf();
	gcamr.sex = m_role->GetSex();
	gcamr.camp = m_role->GetCamp();
	gcamr.level = m_role->GetLevel();
	gcamr.score = m_param.cross_1v1_score;
	gcamr.week_win_count = m_param.cross_1v1_week_win_count;
	gcamr.week_lose_count = m_param.cross_1v1_week_lose_count;
	gcamr.day_win_count = m_param.cross_1v1_day_win_count;
	gcamr.day_lose_count = m_param.cross_1v1_day_lose_count;
	gcamr.day_match_fail_count = m_param.cross_1v1_day_match_fail_count;
	gcamr.dur_win_count = m_param.cross_1v1_dur_win_count;
	gcamr.max_dur_win_count = m_param.cross_1v1_dur_win_max_count;
	gcamr.dur_lose_count = m_param.cross_1v1_dur_lose_count;
	gcamr.left_hp = m_param.cross_1v1_left_hp;
	if (gcamr.left_hp <= 0) gcamr.left_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
	gcamr.max_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
	gcamr.capability = m_role->GetCapability()->GetTotalCapability();

	m_role->GetName(gcamr.name);
	gcamr.appearance = m_role->GetAppearance();

	gcamr.xiazhu_seq = m_param.cross_1v1_xiazhu_seq;
	gcamr.xiazhu_fetch_reward_flag = m_param.cross_1v1_fetch_xiazhu_reward_flag;
	gcamr.xiazhu_gold = m_param.cross_1v1_xiazhu_gold;

	const int add_match_score = Cross1V1CommonConfig::Instance().GetContinuousAddMatchScore();
	gcamr.match_score = m_param.cross_1v1_score + add_match_score * (std::min)((std::max)(m_param.cross_1v1_dur_win_count - 3, 0), 8);

	InternalComm::Instance().SendToCross((const char*)&gcamr, sizeof(gcamr));

	this->CheckCreateCrossRecord();
}

void RoleCross::OnCrossCancelMatch1v1Req()
{
	if (m_role->IsInCross())
	{
		return;
	}

	if (!ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_1V1))
	{
		m_role->NoticeNum(errornum::EN_ENTER_ACTIVITY_NOT_START);
		return;
	}

	if (m_role->GetLevel() < CROSS_ACTIVITY_1V1_ROLE_LEVEL)
	{
		m_role->NoticeNum(errornum::EN_ENTER_ACTIVITY_FB_LEVEL_LIMIT);
		return;
	}

	if (m_role->GetCapability()->GetTotalCapability() < CROSS_ACTIVITY_1V1_ROLE_CAPABILITY)
	{
		m_role->NoticeNum(errornum::EN_CROSS_1V1_CAPABILITY_LIMIT);
		return;
	}

	if (NULL != m_role->GetScene() && Scene::SCENE_TYPE_CROSS_1V1 != m_role->GetScene()->GetSceneType())
	{
		if (!m_role->GetRoleStatusManager()->CanEnterFB(false, false))
		{
			m_role->NoticeNum(errornum::EN_1V1_CANNOT_MATCH_STATUS);
			return;
		}
	}

	CrossRecord *record = CrossRecordManager::Instance().GetCrossRecord(m_role, false);
	if (NULL == record)
	{
		return;
	}

	m_param.cross_1v1_match_time = 0;

	crossgameprotocal::GameCrossActivity1V1CancelMatchReq gcamr;
	gcamr.uuid = UniqueUserIDToLongLong(m_role->GetUniqueUserID());

	InternalComm::Instance().SendToCross((const char*)&gcamr, sizeof(gcamr));

	CrossRecordManager::Instance().ClearCrossRecord(m_role);
}

void RoleCross::OnCrossFetchRewardReq(int seq)
{
	if (seq < 0 || seq >= (int)sizeof(m_param.cross_1v1_score_reward_flag) * 8)
	{
		return;
	}

	const Cross1V1MaxScoreReward *cfg = Cross1V1CommonConfig::Instance().GetMaxScoreReward(seq);
	if (NULL == cfg)
	{
		return;
	}

	if (m_param.cross_1v1_max_score < cfg->min_score)
	{
		m_role->NoticeNum(errornum::EN_CROSS_1V1_REWARD_SCORE_LIMIT);
		return;
	}

	if (m_param.cross_1v1_score_reward_flag & (1 << seq))
	{
		m_role->NoticeNum(errornum::EN_CROSS_1V1_REWARD_FETCHED);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_param.cross_1v1_score_reward_flag |= (1 << seq);

	m_role->GetKnapsack()->PutList(cfg->reward_item_count, cfg->reward_item_list, PUT_REASON_CROSS_1V1);

	this->SendCross1V1SelfInfo();
}

void RoleCross::OnSyncCross1V1Info()
{
	CrossRecord *cross_record = CrossRecordManager::Instance().GetCrossRecord(m_role->GetUserId());
	if (NULL == cross_record || cross_record->user_record_data.has_sync_cross_1v1_record_to_role <= 0)
	{
		return;
	}

	unsigned int activity_begin_timestamp = ActivityShadow::Instance().GetCrossActivityBeginTime(CROSS_ACTIVITY_TYPE_CROSS_1V1);
	if (m_param.cross_1v1_curr_activity_begin_timestap != activity_begin_timestamp)
	{
		m_param.cross_1v1_curr_activity_begin_timestap = activity_begin_timestamp;
	}

	int add_score = cross_record->user_record_data.cross_score_1v1 - m_param.cross_1v1_score;
	if (add_score < 0) add_score = 0;

	int add_honor = cross_record->user_record_data.cross_1v1_add_honor;

	if (cross_record->user_record_data.cross_dur_win_1v1_count > m_param.cross_1v1_dur_win_count)
	{
		if (cross_record->user_record_data.cross_dur_win_1v1_count <= Cross1V1CommonConfig::Instance().GetFirstNWin())
		{
			m_role->GetKnapsack()->PutOrMail(Cross1V1CommonConfig::Instance().GetFirstNWinItem(), PUT_REASON_CROSS_1V1);
		}
	}

	m_param.cross_1v1_curr_activity_add_honor += add_honor;
	m_param.cross_1v1_curr_activity_add_score += add_score;
	m_param.cross_1v1_score = cross_record->user_record_data.cross_score_1v1;
	if (m_param.cross_1v1_score > m_param.cross_1v1_max_score) m_param.cross_1v1_max_score = m_param.cross_1v1_score;

	m_param.cross_1v1_week_win_count = cross_record->user_record_data.cross_week_win_1v1_count;
	m_param.cross_1v1_week_lose_count = cross_record->user_record_data.cross_week_lose_1v1_count;
	m_param.cross_1v1_day_win_count = cross_record->user_record_data.cross_day_win_1v1_count;
	m_param.cross_1v1_day_lose_count = cross_record->user_record_data.cross_day_lose_1v1_count;
	m_param.cross_1v1_day_match_fail_count = cross_record->user_record_data.cross_1v1_day_match_fail_count;
	m_param.cross_1v1_dur_win_count = cross_record->user_record_data.cross_dur_win_1v1_count;
	m_param.cross_1v1_dur_lose_count = cross_record->user_record_data.cross_dur_lose_1v1_count;
	//m_param.cross_1v1_left_hp = cross_record->user_record_data.cross_1v1_left_hp;
	m_param.cross_1v1_left_hp = 0;													// 恢复初始值，保证每场匹配满血

	int maxhp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
	if (m_param.cross_1v1_left_hp > maxhp)
	{
		m_param.cross_1v1_left_hp = maxhp;
	}

	m_role->AddCrossHonor(cross_record->user_record_data.cross_1v1_add_honor, "OnSyncCross1V1Info");
	m_param.cross_1v1_fetch_xiazhu_reward_flag = cross_record->user_record_data.cross_1v1_fetch_xiazhu_reward;

	cross_record->user_record_data.has_sync_cross_1v1_record_to_role = 0;

	if (m_param.cross_1v1_dur_win_count > m_param.cross_1v1_dur_win_max_count)
	{
		m_param.cross_1v1_dur_win_max_count = m_param.cross_1v1_dur_win_count;
	}

	m_param.cross_1v1_match_time = 0;

	this->SendCross1V1SelfInfo();

	ROLE_LOG_QUICK6(LOG_TYPE_CROSS_HONOR, m_role, m_role->GetCrossHonor(), cross_record->user_record_data.cross_1v1_add_honor, "OnSyncCross1V1Info", NULL);

	char tmp_buf[256] = {0}; memset(tmp_buf, 0, sizeof(tmp_buf));
	SNPRINTF(tmp_buf, sizeof(tmp_buf), "day_win:%d,lose:%d,match_fail:%d week_win:%d week_lose%d max_dur_win:%d left_hp:%d",
		(int)m_param.cross_1v1_day_win_count, (int)m_param.cross_1v1_day_lose_count, (int)m_param.cross_1v1_day_match_fail_count,
		(int)m_param.cross_1v1_week_win_count, (int)m_param.cross_1v1_week_lose_count, (int)m_param.cross_1v1_dur_win_max_count,
		(int)m_param.cross_1v1_left_hp);

	ROLE_LOG_QUICK10(LOG_TYPE_CROSS_1V1, m_role, m_param.cross_1v1_score, m_role->GetCrossHonor(), NULL, NULL, 
		(int)m_param.cross_1v1_dur_win_count, (int)m_param.cross_1v1_dur_lose_count, 0, 0); 

	CrossRecordManager::Instance().SaveCrossRecord(cross_record, structcommon::CS_UPDATE);
}

void RoleCross::SendCross1V1SelfInfo()
{
	static Protocol::SCCrossActivity1V1SelfInfo casi;
	casi.cross_score_1v1 = m_param.cross_1v1_score;
	casi.cross_week_win_1v1_count = m_param.cross_1v1_week_win_count;
	casi.cross_week_lose_1v1_count = m_param.cross_1v1_week_lose_count;
	casi.cross_day_win_1v1_count = m_param.cross_1v1_day_win_count;
	casi.cross_day_lose_1v1_count = m_param.cross_1v1_day_lose_count;
	casi.cross_1v1_day_match_fail_count = m_param.cross_1v1_day_match_fail_count;
	casi.cross_dur_win_1v1_count = m_param.cross_1v1_dur_win_count;
	casi.cross_dur_lose_1v1_count = m_param.cross_1v1_dur_lose_count;
	casi.cross_1v1_left_hp = m_param.cross_1v1_left_hp;
	casi.cross_honor = m_role->GetCrossHonor();
	casi.cross_dur_win_1v1_max_count = m_param.cross_1v1_dur_win_max_count;
	casi.cross_1v1_xiazhu_seq = m_param.cross_1v1_xiazhu_seq;
	casi.cross_1v1_xiazhu_gold = m_param.cross_1v1_xiazhu_gold;
	casi.cross_1v1_curr_activity_add_honor = m_param.cross_1v1_curr_activity_add_honor;
	casi.cross_1v1_curr_activity_add_score = m_param.cross_1v1_curr_activity_add_score;
	casi.cross_1v1_max_score = m_param.cross_1v1_max_score;
	casi.cross_1v1_score_reward_flag = m_param.cross_1v1_score_reward_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&casi, sizeof(casi));
}

bool RoleCross::IsInCross1v1Matching()
{
	if (ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_1V1))
	{
		unsigned int last_match_time = ActivityShadow::Instance().GetCross1v1LastMatchTime();
		unsigned int next_match_time = ActivityShadow::Instance().GetCross1v1NextMatchTime();
		unsigned int fight_start_time = next_match_time + Cross1V1CommonConfig::Instance().GetFightWaitTime();

		if (m_param.cross_1v1_match_time > 0)
		{
			if (m_param.cross_1v1_match_time > last_match_time && m_param.cross_1v1_match_time < fight_start_time)
			{
				return false;
			}
		}
	}

	return true;
}

void RoleCross::OnCross1V1WeekChangeReward()
{
	if (0 == m_param.cross_1v1_weekchange_reward_timestamp) return;

	m_param.cross_1v1_weekchange_reward_timestamp = 0;

	Cross1V1WeekScoreReward reward_cfg;
	if (Cross1V1CommonConfig::Instance().GetWeekScoreReward(m_param.cross_1v1_score, &reward_cfg))
	{
		//发送跨服1v1每周活动奖励
		static MailContentParam contentparam; contentparam.Reset();

		//contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] = reward_cfg.honor;
		//contentparam.AddItem(reward_cfg.reward_item.item_id, reward_cfg.reward_item.num, reward_cfg.reward_item.is_bind);

		// 排行奖励奖励荣耀
		CrossPersonRankInfo cross_personrank_info;
		CrossPersonRankShadow::Instance().GetTopRankInfo(m_role->GetUID(), &cross_personrank_info);

		const Cross1V1RankRewardCfg *rank_cfg = Cross1V1CommonConfig::Instance().GetRankRewardCfg(cross_personrank_info.rank_list[CROSS_RANK_TOP_TYPE_1V1]);
		if (NULL != rank_cfg)
		{
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] += rank_cfg->reward_honor;
		}

		int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_cross_1v1_week_score_reward_subject);
		int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_cross_1v1_week_score_reward_content,
			m_param.cross_1v1_score, contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR]);
		if (length1 > 0 && length2 > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}

		// 每个段位每周扣除一定的积分
		m_param.cross_1v1_score -= reward_cfg.weekly_dec_score;
		if (m_param.cross_1v1_score < 0)
		{
			m_param.cross_1v1_score = 0;
		}

		m_param.cross_1v1_week_win_count = 0;
		m_param.cross_1v1_week_lose_count = 0;
		this->SendCross1V1SelfInfo();

		//跨服1v1日志
		char tmp_buf[256] = { 0 }; memset(tmp_buf, 0, sizeof(tmp_buf));
		SNPRINTF(tmp_buf, sizeof(tmp_buf), "day_win:%d,lose:%d,match_fail%d week_win:%d week_lose%d max_dur_win:%d left_hp:%d",
			(int)m_param.cross_1v1_day_win_count, (int)m_param.cross_1v1_day_lose_count, (int)m_param.cross_1v1_day_match_fail_count,
			(int)m_param.cross_1v1_week_win_count, (int)m_param.cross_1v1_week_lose_count, (int)m_param.cross_1v1_dur_win_max_count,
			(int)m_param.cross_1v1_left_hp);

		ROLE_LOG_QUICK10(LOG_TYPE_CROSS_1V1, m_role, m_param.cross_1v1_score, m_role->GetCrossHonor(), NULL, NULL,
			(int)m_param.cross_1v1_dur_win_count, (int)m_param.cross_1v1_dur_lose_count, 0, 0);
	}
}

void RoleCross::OnSyncCrossMultiuserChallengeMatchingState(crossgameprotocal::CrossGameMultiuserChallengeMatchingStateNotify *scmcms)
{
	m_param.cross_multiuser_challenge_matching_state = scmcms->matching_state;

	if (CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL == m_param.cross_multiuser_challenge_matching_state)
	{
		m_param.cross_multiuser_challenge_matching_state = -1;
		this->SendCrossMultiuserChallengeSelfActivityInfo();
	}
	else if (CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_FINISH == m_param.cross_multiuser_challenge_matching_state)
	{
		m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_CROSS_MULTIUSER_CHALLENGE);
		m_param.cross_multiuser_challenge_matching_state = -1;
		this->OnCrossMultiuserChallengeFetchDaycountReward(); // 以前是手动领取，现在是指定次数后自动发，直接调用以前接口
	}
}

void RoleCross::OnCrossMultiuserChallengeOpera(bool is_matching_req)
{
	if (!ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_MULTIUSER_CHALLENGE)) return;
	if (m_role->IsInCross()) return;

	TeamInfo *team_info = m_role->GetTeamInfo();
	Role *role_list[16] = {NULL};
	int team_member_role_num = 0;

	if (team_info->InTeam()) 
	{
		if (is_matching_req && !team_info->GetMyTeam()->IsLeader(m_role->GetUserId()))
		{
			m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_IS_NOT_TEAM_LEADER);
			return;
		}

		team_member_role_num = team_info->GetOtherMemberInTheSameScene(role_list, 16);
		if (team_member_role_num != team_info->GetMyTeam()->GetMemberNum() - 1) 
		{
			m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_NOT_IN_SAME_SCENE);
			return;
		}
	}

	if (team_member_role_num < 0 || 16 <= team_member_role_num ) return;

	role_list[team_member_role_num] = m_role; ++ team_member_role_num;

	if (is_matching_req)
	{
		for (int i = 0; i < team_member_role_num; ++ i)
		{
			if (NULL == role_list[i])
			{
				continue;
			}
			if (role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeMatchingState() >= 0)
			{
				m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_IN_MATCHING);
				return;
			}

			if (!role_list[i]->GetRoleStatusManager()->CanStartCross())
			{
				m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_CAN_NOT_START_CROSS);
				return;
			}

			int CROSS_MULTIUSER_CHALLENGE_JOIN_MIN_LEVEL = CrossMultiUserChallengeConfig::Instance().GetJoinMinLevel();
			if (role_list[i]->GetLevel() < CROSS_MULTIUSER_CHALLENGE_JOIN_MIN_LEVEL)
			{
				m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_LEVEL_LIMIT);
				return;
			}

			int CROSS_MULTIUSER_CHALLENGE_JOIN_MIN_CAPABILITY = CrossMultiUserChallengeConfig::Instance().GetJoinMinCapability();
			if (role_list[i]->GetCapability()->GetTotalCapability() < CROSS_MULTIUSER_CHALLENGE_JOIN_MIN_CAPABILITY)
			{
				m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_CAPABILITY_LIMIT);
				return;
			}

			int CROSS_MULTIUSER_CHALLENGE_DAY_COUNT_LIMIT = CrossMultiUserChallengeConfig::Instance().GetJoinDayCountLimit();
			if (!role_list[i]->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_CROSS_MULTIUSER_CHALLENGE, CROSS_MULTIUSER_CHALLENGE_DAY_COUNT_LIMIT))
			{
				m_role->NoticeNum(errornum::EN_MULTIUSER_CHALLENGE_MEMBER_NO_DAYCOUNT);
				return;
			}
		}

		for (int i = 0; i < team_member_role_num; ++ i)
		{
			if (NULL == role_list[i])
			{
				continue;
			}
			role_list[i]->GetRoleCross()->CheckCreateCrossRecord();

			role_list[i]->GetRoleCross()->m_param.cross_multiuser_challenge_matching_state = CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_TEAMMATE;
		}

		static crossgameprotocal::GameCrossCrossMuliuserChallengeMatchingReq gccmcmr;
		gccmcmr.req_uuid = UniqueUserIDToLongLong(m_role->GetUniqueUserID());
		gccmcmr.count = 0;

		for (int i = 0; i < team_member_role_num && i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT; i++)
		{
			if (NULL == role_list[i])
			{
				continue;
			}
			gccmcmr.user_info_list[gccmcmr.count].uuid = UniqueUserIDToLongLong(role_list[i]->GetUniqueUserID());
			gccmcmr.user_info_list[gccmcmr.count].sex = role_list[i]->GetSex();
			gccmcmr.user_info_list[gccmcmr.count].prof = role_list[i]->GetProf();
			gccmcmr.user_info_list[gccmcmr.count].camp = role_list[i]->GetCamp();
			gccmcmr.user_info_list[gccmcmr.count].level = role_list[i]->GetLevel();
			gccmcmr.user_info_list[gccmcmr.count].challenge_score = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeScore();
			gccmcmr.user_info_list[gccmcmr.count].win_percent = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeWinPercent();
			gccmcmr.user_info_list[gccmcmr.count].capability = role_list[i]->GetCapability()->GetTotalCapability();
			gccmcmr.user_info_list[gccmcmr.count].match_total_count = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeMatchTotalCount();
			gccmcmr.user_info_list[gccmcmr.count].match_win_count = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeMatchWinCount();
			gccmcmr.user_info_list[gccmcmr.count].mvp_count = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeMvpCount();
			role_list[i]->GetName(gccmcmr.user_info_list[gccmcmr.count].user_name);

			++ gccmcmr.count;
		}

		InternalComm::Instance().SendToCross((const char *)&gccmcmr, sizeof(gccmcmr));
	}
	else
	{
		static Protocol::SCCrossMultiuserChallengeBaseSelfSideInfo cmcbssi;
		cmcbssi.user_count = 0;

		for (int i = 0; i < team_member_role_num && i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT; i++)
		{
			if (NULL == role_list[i])
			{
				continue;
			}
			cmcbssi.user_list[cmcbssi.user_count].plat_type = role_list[i]->GetUniqueUserID().plat_type;
			cmcbssi.user_list[cmcbssi.user_count].server_id = role_list[i]->GetUniqueUserID().user_id.db_index;
			cmcbssi.user_list[cmcbssi.user_count].uid = UidToInt(role_list[i]->GetUserId());
			cmcbssi.user_list[cmcbssi.user_count].sex = role_list[i]->GetSex();
			cmcbssi.user_list[cmcbssi.user_count].prof = role_list[i]->GetProf();
			cmcbssi.user_list[cmcbssi.user_count].camp = role_list[i]->GetCamp();
			cmcbssi.user_list[cmcbssi.user_count].level = role_list[i]->GetLevel();
			cmcbssi.user_list[cmcbssi.user_count].challenge_score = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeScore();
			cmcbssi.user_list[cmcbssi.user_count].win_percent = role_list[i]->GetRoleCross()->GetCrossMultiuserChallengeWinPercent();
			cmcbssi.user_list[cmcbssi.user_count].capability = role_list[i]->GetCapability()->GetTotalCapability();
			role_list[i]->GetName(cmcbssi.user_list[cmcbssi.user_count].user_name);

			++ cmcbssi.user_count;
		}

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmcbssi, sizeof(cmcbssi));
	}
}

void RoleCross::OnCrossMultiuserChallengeFetchDaycountReward()
{
	int CROSS_MULTIUSER_CHALLENGE_REWARD_DAY_COUNT = CrossMultiUserChallengeConfig::Instance().GetRewardDayCount();

	if (!m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_CROSS_MULTIUSER_CHALLENGE_DAYCOUNT_REWARD, 1) || 
		m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_CROSS_MULTIUSER_CHALLENGE, CROSS_MULTIUSER_CHALLENGE_REWARD_DAY_COUNT))
	{
		return;
	}

	{
		// 发邮件奖励
		int reward_honor = CrossMultiUserChallengeConfig::Instance().GetDayRewardHonor();
		if (reward_honor > 0)
		{
			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] = reward_honor;
			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_cross_multiuser_challenge_day_reward_mail_content, reward_honor);
			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
			m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_CROSS_MULTIUSER_CHALLENGE_DAYCOUNT_REWARD);
			this->SendCrossMultiuserChallengeSelfActivityInfo();
		}
	}
	//m_role->NoticeNum(noticenum::NT_FETCH_CROSS_MULTIUSER_CHALLENGE_DAYCOUNT_REWARD_SUCCESS);
}

void RoleCross::CancelCrossMultiuserChallengeMatching()
{
	if (CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_TEAMMATE == m_param.cross_multiuser_challenge_matching_state || CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_OPPONENT == m_param.cross_multiuser_challenge_matching_state)
	{
		TeamInfo *team_info = m_role->GetTeamInfo();

		if (NULL != team_info) 
		{
			if (team_info->InTeam() && NULL != team_info->GetMyTeam())
			{
				if (team_info->GetMyTeam()->IsLeader(m_role->GetUserId()))
				{
					Role *role_list[16] = {NULL};
					int team_member_role_num = team_info->GetOtherMemberInTheSameScene(role_list, 16);

					for (int i = 0; i < team_member_role_num; i++)
					{
						if (NULL == role_list[i])
						{
							continue;
						}
						role_list[i]->GetRoleCross()->CancelCrossMultiuserChallengeMatching();
					}
				}
			}
		}

		crossgameprotocal::GameCrossCrossMuliuserChallengeMatchingCancel gccmcmc;
		gccmcmc.uuid = UniqueUserIDToLongLong(m_role->GetUniqueUserID());
		InternalComm::Instance().SendToCross((const char *)&gccmcmc, sizeof(gccmcmc));
	}
}

void RoleCross::SendCrossMultiuserChallengeSelfActivityInfo()
{
	static Protocol::SCCrossMultiuserChallengeSelfActicityInfo cmcsai;
	cmcsai.challenge_score = m_param.cross_multiuser_challenge_score;
	cmcsai.challenge_mvp_count = m_param.cross_multiuser_challenge_mvp_count;
	cmcsai.challenge_total_match_count = m_param.cross_multiuser_challenge_total_match_count;
	cmcsai.challenge_win_match_count = m_param.cross_multiuser_challenge_win_match_count;
	cmcsai.win_percent = this->GetCrossMultiuserChallengeWinPercent();
	cmcsai.today_match_count = m_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_CROSS_MULTIUSER_CHALLENGE);
	cmcsai.matching_state = (short)m_param.cross_multiuser_challenge_matching_state;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmcsai, sizeof(cmcsai));
}

int RoleCross::GetCrossMultiuserChallengeWinPercent()
{
	if (m_param.cross_multiuser_challenge_total_match_count <= 0) return 0;

	return m_param.cross_multiuser_challenge_win_match_count * 100 / m_param.cross_multiuser_challenge_total_match_count;
}

void RoleCross::SyncCrossMultiuserChallengeRecordInfo()
{
	CrossRecord *cross_record = CrossRecordManager::Instance().GetCrossRecord(m_role->GetUserId());
	if (NULL == cross_record || cross_record->user_record_data.has_sync_cross_multiuser_challenge_to_role <= 0)
	{
		return;
	}

	m_param.cross_multiuser_challenge_score = cross_record->user_record_data.cross_multiuser_challenge_score;
	m_param.cross_multiuser_challenge_total_match_count = cross_record->user_record_data.cross_multiuser_challenge_match_total_count;
	m_param.cross_multiuser_challenge_win_match_count = cross_record->user_record_data.cross_multiuser_challenge_match_win_count;
	m_param.cross_multiuser_challenge_mvp_count = cross_record->user_record_data.cross_multiuser_challenge_mvp_count;
	m_role->AddCrossHonor(cross_record->user_record_data.cross_multiuser_challenge_add_honor, "CrossMultiuserChallengeFightReward");

	cross_record->user_record_data.has_sync_cross_multiuser_challenge_to_role = 0;

	this->SendCrossMultiuserChallengeSelfActivityInfo();
}

void RoleCross::SyncCrossTuanzhanRecordInfo()
{
	CrossRecord *cross_record = CrossRecordManager::Instance().GetCrossRecord(m_role->GetUserId());
	if (NULL == cross_record || cross_record->user_record_data.cross_tuanzhan_has_sync_to_role <= 0)
	{
		return;
	}

	const CrossTuanzhanOtherCfg &other_cfg = CrossTuanzhanConfig::Instance().GetOtherCfg();

	int join_reward_honor = 0;
	{
		// 参与奖励荣誉
		join_reward_honor = static_cast<int>(cross_record->user_record_data.cross_tuanzhan_score * other_cfg.join_honor_factor_percent * 1.0 / 100);

		if (join_reward_honor < other_cfg.join_honor_min) join_reward_honor = other_cfg.join_honor_min;
		if (join_reward_honor > other_cfg.join_honor_max) join_reward_honor = other_cfg.join_honor_max;
	}

	static MailContentParam reward_mail;  reward_mail.Reset();

	int mail_content_result = SNPRINTF(reward_mail.contenttxt, sizeof(reward_mail.contenttxt), gamestring::g_cross_tuanzhan_reward_loser_content);
	reward_mail.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] = join_reward_honor;

	if (cross_record->user_record_data.cross_tuanzhan_is_win > 0) // 胜利方额外奖励
	{
		mail_content_result = SNPRINTF(reward_mail.contenttxt, sizeof(reward_mail.contenttxt), gamestring::g_cross_tuanzhan_reward_winner_content);
		reward_mail.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] += other_cfg.winner_cross_honor;

		if (cross_record->user_record_data.cross_tuanzhan_side_rank <= other_cfg.winner_rank_num) // 胜利方前N名额外物品奖励
		{
			mail_content_result = SNPRINTF(reward_mail.contenttxt, sizeof(reward_mail.contenttxt), gamestring::g_cross_tuanzhan_reward_rank_winner_content,
				cross_record->user_record_data.cross_tuanzhan_side_rank);

			int mail_reward_index = 0;
			for (int reward_index = 0; reward_index < other_cfg.winner_rank_reward_item_list_count && reward_index < CROSS_TUANZHAN_WINNER_REWARD_ITEM_MAX_COUNT; ++ reward_index)
			{
				const ItemBase *itembase = ITEMPOOL->GetItem(other_cfg.winner_rank_reward_item_list[reward_index].item_id);
				if (NULL != itembase)
				{
					reward_mail.item_list[mail_reward_index].item_id = other_cfg.winner_rank_reward_item_list[reward_index].item_id;
					reward_mail.item_list[mail_reward_index].num = other_cfg.winner_rank_reward_item_list[reward_index].num;
					reward_mail.item_list[mail_reward_index].is_bind = (other_cfg.winner_rank_reward_item_list[reward_index].is_bind ? 1 : 0);
					reward_mail.item_list[mail_reward_index].invalid_time = itembase->CalInvalidTime();

					++ mail_reward_index;
				}
			}
		}
	}

	if (mail_content_result > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, reward_mail);
		cross_record->user_record_data.cross_tuanzhan_has_sync_to_role = 0;
		CrossRecordManager::Instance().SaveCrossRecord(cross_record, structcommon::CS_UPDATE);
	}
}

bool RoleCross::AddPastureScore(int add_score, const char *reason)
{
	if (0 == add_score || NULL == reason)
	{
		return false;
	}

	long long tmp_cross_pasture_score = m_param.cross_pasture_score + add_score;
	if (tmp_cross_pasture_score < 0)
	{
		tmp_cross_pasture_score = 0;
	}
	else if (tmp_cross_pasture_score > UINT_MAX)
	{
		tmp_cross_pasture_score	= UINT_MAX;
	}

	m_param.cross_pasture_score = static_cast<unsigned int>(tmp_cross_pasture_score);

	gamelog::g_log_cross.printf(LL_INFO, "AddPastureScore user[%d,%s] pasture_score[%d] add_score[%d] reason[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.cross_pasture_score, add_score, reason);

	return true;
}

bool RoleCross::AddPastureGetScoreTimes(int add_score_times, const char *reason)
{
	if (0 == add_score_times || NULL == reason)
	{
		return false;
	}

	long long tmp_cross_pasture_score = m_param.cross_pasture_today_get_score_times + add_score_times;
	if (tmp_cross_pasture_score < 0)
	{
		tmp_cross_pasture_score = 0;
	}
	else if (tmp_cross_pasture_score > SHRT_MAX)
	{
		tmp_cross_pasture_score	= SHRT_MAX;
	}

	m_param.cross_pasture_today_get_score_times = static_cast<short>(tmp_cross_pasture_score);

	gamelog::g_log_cross.printf(LL_INFO, "AddPastureGetScoreTimes user[%d,%s] today_get_score_times[%d] add_times[%d] reason[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.cross_pasture_today_get_score_times, add_score_times, reason);

	return true;
}

void RoleCross::SyncCrossPastureRecordInfo()
{
	CrossRecord *cross_record = CrossRecordManager::Instance().GetCrossRecord(m_role->GetUserId());
	if (NULL == cross_record || cross_record->user_record_data.cross_pasture_need_sync_to_role <= 0)
	{
		return;
	}

	m_role->GetRoleCross()->AddPastureScore(cross_record->user_record_data.cross_pasture_get_score, "SyncCrossPastureRecordInfo");
	m_role->GetRoleCross()->AddPastureGetScoreTimes(cross_record->user_record_data.cross_pasture_get_score_times, "SyncCrossPastureRecordInfo");

	cross_record->user_record_data.cross_pasture_need_sync_to_role = 0;
	CrossRecordManager::Instance().SaveCrossRecord(cross_record, structcommon::CS_UPDATE);
}


void RoleCross::SendCrossBossSelfInfo(int reason)
{
	if (reason < Protocol::SCCORSS_BOSS_PLAYER_INFO_REASON_DEFAULT|| reason >= Protocol::SCCORSS_BOSS_PLAYER_INFO_REASON_MAX)
	{
		return;
	}

	static Protocol::SCCrossBossPlayerInfo casi;
	casi.cur_score = m_param.cross_boss_score;
	casi.left_relive_times = m_param.cross_boss_relive_times;
	casi.notify_reason = reason;
	casi.cur_honor = m_param.cross_boss_honor;
	casi.cur_elite_honor = m_param.cross_boss_elite_honor;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&casi, sizeof(casi));
}

void RoleCross::SyncCrossBossRecordInfo()
{
	CrossRecord *cross_record = CrossRecordManager::Instance().GetCrossRecord(m_role->GetUserId());
	if (NULL == cross_record || cross_record->user_record_data.cross_boss_need_sync_to_role <= 0)
	{
		return;
	}

	++ m_param.cross_boss_enter_times_limit;

	int total_honor = cross_record->user_record_data.cross_boss_score + cross_record->user_record_data.cross_boss_elite_honor
		+ cross_record->user_record_data.cross_boss_honor;

	if (total_honor <= 0 ||total_honor > INT_MAX)
	{
		gamelog::g_log_cross.printf(LL_INFO, "AddCrossBossHonorFailed user[%d,%s] boss_score[%d] elite_honor[%d] boss_honor[%d]",
			m_role->GetUID(), m_role->GetName(), cross_record->user_record_data.cross_boss_score,
			cross_record->user_record_data.cross_boss_elite_honor, cross_record->user_record_data.cross_boss_honor);
	}

	m_role->AddCrossHonor(total_honor, "SyncCrossBossRecordInfo");
	m_role->GetRoleCross()->AddCrossBossReliveTimes(-cross_record->user_record_data.cross_boss_relive_times, "SyncCrossBossRecordInfo", false);

	// 策划更改产出为跨服荣誉
	//m_role->GetRoleCross()->AddCrossBossScore(cross_record->user_record_data.cross_boss_score, "SyncCrossBossRecordInfo", false);
	//m_role->GetRoleCross()->AddCrossBossHonor(cross_record->user_record_data.cross_boss_honor, "SyncCrossBossRecordInfo", false);
	//m_role->GetRoleCross()->AddCrossBossEliteHonor(cross_record->user_record_data.cross_boss_elite_honor, "SyncCrossBossRecordInfo", false);

	this->SendCrossBossSelfInfo(Protocol::SCCORSS_BOSS_PLAYER_INFO_REASON_CROSS_REWARD_SYNC);

	cross_record->user_record_data.cross_boss_need_sync_to_role = 0;
	CrossRecordManager::Instance().SaveCrossRecord(cross_record, structcommon::CS_UPDATE);
}

void RoleCross::OnEnterCrossBossScene(int scene_level)
{
	if (ActivityShadow::Instance().IsCrossActivityClose(CROSS_ACTIVITY_TYPE_CROSS_BOSS))
	{
		return;
	}

	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_CROSS_BOSS, &limit_unit);

	if (is_limit && m_role->GetLevel() < limit_unit.level)
	{
		m_role->NoticeNum(errornum::EN_CROSS_BOSS_LEVEL_LIMIT);
		return;
	}

	const int zhuansheng_level = m_role->GetLevel();
	const CrossBossSceneCfg *scene_cfg = CrossBossConfig::Instance().GetCrossBossSceneCfg(scene_level, zhuansheng_level);
	if (NULL == scene_cfg)
	{
		return;
	}

	//检查材料
	{
		if (scene_cfg->need_item_id > 0 && scene_cfg->need_item_num > 0)
		{
			static ItemExtern::ItemConsumeList consume_list; 
			consume_list.Reset();

			ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
			stuff_list[0].item_id = scene_cfg->need_item_id;
			stuff_list[0].num = scene_cfg->need_item_num;
			stuff_list[0].buyable = false;

			if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list))
			{
				m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
				return;
			}

			if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "OnEnterCrossBossScene"))
			{
				return;
			}
		}
	}

	m_param.cross_boss_scene_level = scene_level;

	this->OnStartCrossReq(CROSS_ACTIVITY_TYPE_CROSS_BOSS);

	{
		// 传闻
		int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_boss_enter_notice, 
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), scene_level);
		if (sendlen > 0) 
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	gamelog::g_log_cross.printf(LL_INFO, "CrossShuijing OnEnterCrossBossScene user %d %s, scene_level %d",
		m_role->GetUID(), m_role->GetName(), m_param.cross_boss_scene_level);
}

bool RoleCross::AddCrossBossScore(int add_score, const char *reason, bool send_info)
{
	if (0 == add_score || NULL == reason)
	{
		return false;
	}

	long long tmp_cross_boss_score = m_param.cross_boss_score + add_score;
	if (tmp_cross_boss_score < 0 || tmp_cross_boss_score > INT_MAX)
	{
		return false;
	}

	m_param.cross_boss_score = static_cast<int>(tmp_cross_boss_score);

	if (send_info)
	{
		this->SendCrossBossSelfInfo();
	}

	ROLE_LOG_QUICK6(LOG_TYPE_CROSS_BOSS_SCORE, m_role, m_param.cross_boss_score, add_score, reason, NULL);

	gamelog::g_log_cross.printf(LL_INFO, "AddCrossBossScore user[%d,%s] cur_score[%d] add_score[%d] reason[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.cross_boss_score, add_score, reason);

	return true;
}

bool RoleCross::AddCrossBossReliveTimes(int add_times, const char *reason, bool send_info)
{
	if (0 == add_times || NULL == reason)
	{
		return false;
	}

	int temp_relive_times = m_param.cross_boss_relive_times + add_times;
	if (temp_relive_times < 0 || temp_relive_times > SHRT_MAX)
	{
		return false;
	}

	m_param.cross_boss_relive_times = static_cast<short>(temp_relive_times);

	if (send_info)
	{
		this->SendCrossBossSelfInfo();
	}

	gamelog::g_log_cross.printf(LL_INFO, "AddCrossBossReliveTimes user[%d,%s] cur_relive_times[%d] add_times[%d] reason[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.cross_boss_relive_times, add_times, reason);

	return true;
}

void RoleCross::OnCrossBossBuyReliveTimes(int buy_times)
{
	if (buy_times <= 0)
	{
		return;
	}

	if (m_param.cross_boss_relive_times + buy_times > SHRT_MAX)
	{
		buy_times = SHRT_MAX - m_param.cross_boss_relive_times;
	}

	int need_comsume_gold = buy_times * CrossBossConfig::Instance().GetOtherCfg().buy_relive_times_need_gold;
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_comsume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 消耗
	m_role->GetKnapsack()->GetMoney()->UseGold(need_comsume_gold, "OnCrossBossBuyReliveTimes");

	// 给予
	m_param.cross_boss_relive_times += buy_times;

	this->SendCrossBossSelfInfo();
	m_role->NoticeNum(noticenum::NT_CROSS_BOSS_BUY_RELIVE_TIME_SUCC);

	gamelog::g_log_cross.printf(LL_INFO, "OnCrossBossBuyReliveTimes user[%d,%s] buy_times[%d] need_comsume_gold[%d] cur_relive_times[%d]",
		m_role->GetUID(), m_role->GetName(), buy_times, need_comsume_gold, m_param.cross_boss_relive_times);
}

bool RoleCross::AddCrossBossHonor(int honor_val, const char *reason, bool send_info)
{
	if (0 == honor_val || NULL == reason)
	{
		return false;
	}

	long long tmp_cross_boss_honor = m_param.cross_boss_honor + honor_val;
	if (tmp_cross_boss_honor < 0 || tmp_cross_boss_honor > INT_MAX)
	{
		return false;
	}

	m_param.cross_boss_honor = static_cast<int>(tmp_cross_boss_honor);

	if (send_info)
	{
		this->SendCrossBossSelfInfo();
	}

	gamelog::g_log_cross.printf(LL_INFO, "AddCrossBossHonor user[%d,%s] cur_honor[%d] add_honor[%d] reason[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.cross_boss_honor, honor_val, reason);

	return true;
}

bool RoleCross::AddCrossBossEliteHonor(int honor_val, const char *reason, bool send_info)
{
	if (0 == honor_val || NULL == reason)
	{
		return false;
	}

	long long tmp_cross_boss_honor = m_param.cross_boss_elite_honor + honor_val;
	if (tmp_cross_boss_honor < 0 || tmp_cross_boss_honor > INT_MAX)
	{
		return false;
	}

	m_param.cross_boss_elite_honor = static_cast<int>(tmp_cross_boss_honor);

	if (send_info)
	{
		this->SendCrossBossSelfInfo();
	}

	gamelog::g_log_cross.printf(LL_INFO, "AddCrossBossEliteHonor user[%d,%s] cur_honor[%d] add_honor[%d] reason[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.cross_boss_elite_honor, honor_val, reason);

	return true;
}

void RoleCross::SyncCrossCommonRecordInfo()
{
	CrossRecord *cross_record = CrossRecordManager::Instance().GetCrossRecord(m_role->GetUserId());
	if (NULL == cross_record || cross_record->user_record_data.cross_common_need_sync_to_role <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(cross_record->user_record_data.cross_common_use_gold, "SyncCrossCommonRecordInfo"))
	{
		// 消耗失败，输出日志

		gamelog::g_log_cross.printf(LL_INFO, "SyncCrossCommonRecordInfo UseGold Fail user[%d,%s] use_gold[%d]",
			m_role->GetUID(), m_role->GetName(), cross_record->user_record_data.cross_common_use_gold);
	}

	cross_record->user_record_data.cross_common_need_sync_to_role = 0;
	CrossRecordManager::Instance().SaveCrossRecord(cross_record, structcommon::CS_UPDATE);
}

void RoleCross::OnCrossTeamFBOption(int option_type, int layer, int room, int param, int param2, int param3)
{
	if (CROSS_TEAM_FB_STATE_OPTION_CREATE == option_type ||
		CROSS_TEAM_FB_STATE_OPTION_JOIN == option_type)
	{
		if (!m_role->GetRoleStatusManager()->CanEnterFB())
		{
			return;
		}

		const CrossTeamFBLayerCfg *cfg = LOGIC_CONFIG->GetCrossTeamFBConfig().GetCrossTeamFBLayerCfg(layer);
		if (NULL == cfg) return;

		if (m_role->GetLevel() < cfg->level_limit)
		{
			m_role->NoticeNum(errornum::EN_CROSS_TEAM_LEVEL_LIMIT);
			return;
		}
	}

	int temp_state = CROSS_TEAM_FB_STATE_TYPE_READY;
	if (CROSS_TEAM_FB_STATE_OPTION_JOIN == option_type && param2 >= CROSS_TEAM_FB_STATE_TYPE_READY && param2 <= CROSS_TEAM_FB_STATE_TYPE_START)
	{
		temp_state = param2;
	}

	static crossgameprotocal::CrossTeamFBOptionReq qctfb;
	qctfb.option_type = option_type;
	qctfb.user_info.uuid = UniqueUserIDToLongLong(m_role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	qctfb.user_info.prof = m_role->GetProf();
	qctfb.user_info.sex = m_role->GetSex();
	qctfb.user_info.camp = m_role->GetCamp();
	qctfb.user_info.user_state = temp_state;
	F_STRNCPY(qctfb.user_info.name, m_role->GetName(), sizeof(GameName));
	qctfb.user_info.capability = m_role->GetCapability()->GetTotalCapability();
	qctfb.user_info.layer = layer;
	qctfb.user_info.room = room;
	qctfb.param = param;
	qctfb.param2 = param2;
	qctfb.param3 = param3;

	InternalComm::Instance().SendToCross((const char *)&qctfb, sizeof(qctfb));
}

void RoleCross::OnCrossTeamFBEnter()
{
	m_param.cross_team_fb_day_count++;
	this->SendCrossTeamRBInfo();
}

bool RoleCross::IsCrossTeamFBPass(int layer)
{
	return (m_param.cross_team_fb_pass_flag & (1 << layer)) != 0;
}

int RoleCross::GetCrossTeamFBDayCount()
{
	return m_param.cross_team_fb_day_count;
}

void RoleCross::OnCrossTeamFBPassLayer(int layer)
{
	m_param.cross_team_fb_pass_flag |= (1 << layer);
	this->SendCrossTeamRBInfo();
}

void RoleCross::SendCrossTeamRBInfo()
{
	Protocol::SCCrossTeamFBSelfInfo pro;
	pro.cross_team_fb_pass_flag = m_param.cross_team_fb_pass_flag;
	pro.cross_team_fb_day_count = m_param.cross_team_fb_day_count;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&pro, sizeof(pro));
}

void RoleCross::CheckCrossGuildBattleClacTime()
{
	if (m_role->IsInCross())
	{
		return;
	}

	int cross_guildbattle_reward_calc_time = WorldStatus::Instance().GetCrossGuildBattleRewardCalctime();
	if (cross_guildbattle_reward_calc_time > 0 && m_param.cross_guildbattle_recalc_time != cross_guildbattle_reward_calc_time)
	{
		m_param.cross_guildbattle_recalc_time = cross_guildbattle_reward_calc_time;
		m_param.cross_guildbattle_server_reward_flag = 0;
		m_param.cross_guildbattle_guild_reward_flag = 0;
	}
}

void RoleCross::SyncCrossGuildBattleInfo()
{
	this->CheckCrossGuildBattleClacTime();

	static CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	WorldStatus::Instance().GetCrossGuildBattleInfo(cross_guildbattle_list);

	static CrossGuildBattleTuanzhangInfo cross_guildbattle_tuanzhang_info_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	WorldStatus::Instance().GetCrossGuildBattleTuanzhangInfo(cross_guildbattle_tuanzhang_info_list);

	static const int PLAT_TYPE = LocalConfig::Instance().GetPlatType();
	const GuildID role_guild_id = m_role->GetGuildID();
	int guild_id = INVALID_GUILD_ID;
	int plat_type = 0;

	Protocol::SCCrossGuildBattleInfo cmd;
	cmd.server_reward_flag = m_param.cross_guildbattle_server_reward_flag;
	cmd.guild_reward_flag = m_param.cross_guildbattle_guild_reward_flag;
	cmd.role_reward_flag = 0;
	if (INVALID_GUILD_ID != role_guild_id)
	{
		Guild *guild = GuildManager::Instance().GetGuild(role_guild_id);
		if (NULL != guild)
		{
			cmd.role_reward_flag = (guild->GetJoinGuildBattleFlag() == 1) ? 1 : 0;
		}
	}

	for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
	{
		guild_id = cross_guildbattle_list[i].guild_id;
		plat_type = cross_guildbattle_list[i].plat_type;

		cmd.guild_list[i].guild_id = guild_id;
		cmd.guild_list[i].server_id = IntToUid(guild_id).db_index;
		cmd.guild_list[i].plat_type = plat_type;
		cmd.guild_list[i].is_our_guild = (role_guild_id == guild_id && INVALID_GUILD_ID != role_guild_id && PLAT_TYPE == plat_type) ? 1 : 0;
		F_STRNCPY(cmd.guild_list[i].guild_name, cross_guildbattle_list[i].guild_name, sizeof(GuildName));
		F_STRNCPY(cmd.guild_list[i].guild_tuanzhang_name, cross_guildbattle_list[i].guild_tuanzhang_name, sizeof(GameName));
		cmd.guild_list[i].prof = cross_guildbattle_tuanzhang_info_list[i].tuanzhang_prof;
		cmd.guild_list[i].sex = cross_guildbattle_tuanzhang_info_list[i].tuanzhang_sex;
		cmd.guild_list[i].reserve_sh = cross_guildbattle_tuanzhang_info_list[i].reserve_sh;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}

void RoleCross::OnFetchCrossGuildBattleReward(int reward_type, int index)
{
	return; // 奖励改成打完直接发了，不需要手动领取
	int cross_guildbattle_reward_calc_time = WorldStatus::Instance().GetCrossGuildBattleRewardCalctime();
	if (m_role->IsInCross() || cross_guildbattle_reward_calc_time <= 0)
	{
		return;
	}

	if ((0 != reward_type && 1 != reward_type) || index < 0 || index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
	{
		return;
	}

	const CrossGuildBattleOwnRewardCfg *rewrd_cfg = CrossGuildBattleConfig::Instance().GetOwnServerRewardCfg(index);
	if (NULL == rewrd_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	Guild *guild = GuildManager::Instance().GetGuild(m_role->GetGuildID());
	if (NULL == guild)
	{
		m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_FETCH_LIMIT);
		return;
	}

	// 	GuildMember *member = guild->GetGuildMemberManager().GetMember(m_role->GetUserId());
	// 	if (NULL == member)
	// 	{
	// 		m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_FETCH_LIMIT);
	// 		return;
	// 	}

	// 进帮派当天不能领取奖励
	// 	int join_days = GetDayIndex(static_cast<time_t>(member->GetJoinTime()), EngineAdapter::Instance().Time());
	// 	if (join_days <= 0)
	// 	{
	// 		m_role->NoticeNum(errornum::EN_CROSS_GUILD_BATTLE_REWARD_DAY_LIMIT);
	// 		return;
	// 	}

	this->CheckCrossGuildBattleClacTime();

	CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	WorldStatus::Instance().GetCrossGuildBattleInfo(cross_guildbattle_list);

	if (0 == reward_type) // 全服奖励
	{
		// 全服奖励只能领一次
		index = 0;

		if (0 != (m_param.cross_guildbattle_server_reward_flag & (1 << index)))
		{
			m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_HAD_FETCHED);
			return;
		}

		if (guild->GetJoinGuildBattleFlag() <= 0)
		{
			m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_FETCH_LIMIT);
			return;
		}

		GuildID role_guild_id = m_role->GetGuildID();
		if (role_guild_id <= 0)
		{
			m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_FETCH_LIMIT);
			return;
		}

		// 占领过任何一个城池的帮派成员，不能领取参与奖
		for (int t_index = 0; t_index < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++t_index)
		{
			if (cross_guildbattle_list[t_index].guild_id > 0 && 
				cross_guildbattle_list[t_index].plat_type == LocalConfig::Instance().GetPlatType() &&
				role_guild_id == cross_guildbattle_list[t_index].guild_id)
			{
				m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_FETCH_LIMIT);
				return;
			}
		}

		m_param.cross_guildbattle_server_reward_flag |= (1 << index);

		m_role->GetKnapsack()->PutOrMail(rewrd_cfg->server_reward_item, PUT_REASON_CROSS_GUILDBATTLE_OWN);
	}
	else if (1 == reward_type) // 帮派奖励
	{
		if (0 != (m_param.cross_guildbattle_guild_reward_flag & (1 << index)))
		{
			m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_HAD_FETCHED);
			return;
		}

		int count = 0;
		for (int seq = 0; seq < CROSS_GUILDBATTLE_MAX_SCENE_NUM; seq++)
		{
			if (0 != (m_param.cross_guildbattle_guild_reward_flag & (1 << seq)))
			{
				count++;
			}

			if (count >= 2) // 一个帮派最多只能占领2个城，故最多只能领2次
			{
				m_role->NoticeNum(errornum::EN_EXP_JADE_FETCH_TIME_LIMIT);
				return;
			}
		}

		if (m_role->GetGuildID() <= 0
			|| cross_guildbattle_list[index].guild_id <= 0
			|| cross_guildbattle_list[index].plat_type != LocalConfig::Instance().GetPlatType()
			|| m_role->GetGuildID() != cross_guildbattle_list[index].guild_id)
		{
			m_role->NoticeNum(errornum::EN_CROSS_GUILDBATTLE_REWARD_FETCH_LIMIT);
			return;
		}

		m_param.cross_guildbattle_guild_reward_flag |= (1 << index);
		m_role->GetKnapsack()->PutOrMail(rewrd_cfg->guild_reward_item, PUT_REASON_CROSS_GUILDBATTLE_OWN);
	}

	this->SyncCrossGuildBattleInfo();

	gamelog::g_log_cross.printf(LL_INFO, "OnFetchCrossGuildBattleReward user[%d,%s] reward_type[%d] index[%d]",
		m_role->GetUID(), m_role->GetName(), reward_type, index);
}

void RoleCross::ReqCrossGuildBattleGetRankLog()
{
	static crossgameprotocal::GameCrossGetGuildBattleRankLogReq qcggbrl;
	qcggbrl.uni_user_id = this->m_role->GetUniqueUserID();

	InternalComm::Instance().SendToCross((const char *)&qcggbrl, sizeof(qcggbrl));
}

void RoleCross::RespCrossGuildBattleGetRankLog(CrossGuildBattleSceneLogInfo scene_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM])
{
	Protocol::SCCrossGuildBattleGetRankInfoResp cmd;
	memcpy(cmd.scene_list, scene_list, sizeof(cmd.scene_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}

void RoleCross::SendGuildBattleTaskInfo()
{
	Protocol::SCCrossGuildBattleTaskInfo cmd;
	memcpy(cmd.task_finish_flag, m_param.cross_guildbattle_task_reward_flag, sizeof(cmd.task_finish_flag));
	memcpy(cmd.task_record, m_param.cross_guildbattle_task_record, sizeof(cmd.task_record));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}

void RoleCross::SkipCrossGuildBattleTask()
{
	if (NULL == m_role) return;

	const CrossGuildBattleOtherCfg &other = CrossGuildBattleConfig::Instance().GetOtherCfg();
	if (m_role->GetLevel() < other.skip_task_level_limit)
	{
		return;
	}

	int consume = 0;
	//int task_count = 0;
	std::map<int, std::map<int, CrossGuildBattleTaskCfg> > &task_map = CrossGuildBattleConfig::Instance().GetGuildBattleTaskMap();
	for (std::map<int, std::map<int, CrossGuildBattleTaskCfg> >::iterator scene_iter = task_map.begin();
	scene_iter != task_map.end(); scene_iter++)
	{
		std::map<int, CrossGuildBattleTaskCfg> &task_cfg_map = scene_iter->second;
		for (std::map<int, CrossGuildBattleTaskCfg>::iterator task_iter = task_cfg_map.begin(); task_iter != task_cfg_map.end(); ++task_iter)
		{
			int scene_index = task_iter->second.task_index;
			int task_id = task_iter->second.task_id;
			if (0 == (m_param.cross_guildbattle_task_reward_flag[scene_index] & (1 << task_id)))
			{
				consume += task_iter->second.auto_complete_need_gold;
			}
		}
	}

	if (consume <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(consume, "Skip CrossGuildBattle Task"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int add_score = 0;
	//std::map<int, std::map<int, CrossGuildBattleTaskCfg> > &task_map = CrossGuildBattleConfig::Instance().GetGuildBattleTaskMap();
	for (std::map<int, std::map<int, CrossGuildBattleTaskCfg> >::iterator scene_iter = task_map.begin();
			scene_iter != task_map.end(); scene_iter++)
	{
		std::map<int, CrossGuildBattleTaskCfg> &task_cfg_map = scene_iter->second;
		for (std::map<int, CrossGuildBattleTaskCfg>::iterator task_iter = task_cfg_map.begin(); task_iter != task_cfg_map.end(); ++task_iter)
		{
			int scene_index = task_iter->second.task_index;
			int task_id = task_iter->second.task_id;

			if (scene_index >= 0 && scene_index < CROSS_GUILDBATTLE_MAX_SCENE_NUM
				&& task_id >= 0 && task_id < CROSS_GUILDBATTLE_MAX_TASK_NUM)
			{
				if (0 == (m_param.cross_guildbattle_task_reward_flag[scene_index] & (1 << task_id)))
				{
					m_param.cross_guildbattle_task_reward_flag[scene_index] |= (1 << task_id);
					m_param.cross_guildbattle_task_record[scene_index][task_id] = task_iter->second.task_count;
					add_score += task_iter->second.reward_credit;
					m_role->AddCrossHonor(task_iter->second.cross_honor, "RoleCross::SkipCrossGuildBattleTask");

					static CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
					memset(cross_guildbattle_list, 0, sizeof(cross_guildbattle_list));
					WorldStatus::Instance().GetCrossGuildBattleInfo(cross_guildbattle_list);
					if (cross_guildbattle_list[scene_index].guild_id > 0
						&& cross_guildbattle_list[scene_index].plat_type == m_cross_original_unique_user_id.plat_type
						&& m_role->GetGuildID() == cross_guildbattle_list[scene_index].guild_id)
					{
						add_score += task_iter->second.extra_credit;
						m_role->AddCrossHonor(task_iter->second.extra_cross_honor, __FUNCTION__);
					}
				}
			}
		}
	}
	
	m_role->GetShenshou()->AddHunalingScore(add_score);
	this->SendGuildBattleTaskInfo();
}

void RoleCross::AddCrossTianjiangBossAngryVal(const int add_angry_val)
{
	m_param.cross_tianjiang_boss_angry_val += add_angry_val;

	{
		static Protocol::SCCrossTianjiangBossAngryInfo ctbai;

		ctbai.uuid = UniqueUserIDToLongLong(m_cross_original_unique_user_id);
		ctbai.angry_val = m_role->GetRoleCross()->GetCrossTianjiangBossAngryVal();

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ctbai, sizeof(ctbai));
	}
}

void RoleCross::SendCrossTianjiangBossInfo()
{
	Protocol::SCCrossTianjiangBossInfo ctjbi;

	ctjbi.can_enter_count = m_param.cross_tianjiang_boss_buy_enter_count;
	ctjbi.enter_count = m_param.cross_tianjiang_boss_enter_count;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ctjbi, sizeof(ctjbi));
}

void RoleCross::OnBuyCrossShenwuBossWearyValLimit()
{
	const int can_buy_count = LOGIC_CONFIG->GetVipConfig().GetAuthParam(m_role->GetVip()->GetVipLevel(), VAT_CROSS_SHENWU_BOSS_BUY_TIMES);
	if (m_param.cross_shenwu_boss_buy_weary_value_limit >= can_buy_count)
	{
		m_role->NoticeNum(errornum::NT_MYSTERIOUS_SHOP_BUY_LIMIT);
		return;
	}

	const CrossShenwuBuyCostConfig *cost_cfg = CrossShenwuBossConfig::Instance().GetBuyCostCfg(m_param.cross_shenwu_boss_buy_weary_value_limit);
	if (nullptr == cost_cfg)
	{
		return;
	}

	if (cost_cfg->is_bind_gold)
	{
		if (cost_cfg->cost_num > 0 && !m_role->GetKnapsack()->GetMoney()->GoldBindMoreThan(cost_cfg->cost_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		m_role->GetKnapsack()->GetMoney()->UseGoldBind(cost_cfg->cost_num, __FUNCTION__);
	}
	else
	{
		if (cost_cfg->cost_num > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(cost_cfg->cost_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		m_role->GetKnapsack()->GetMoney()->UseGold(cost_cfg->cost_num, __FUNCTION__);
	}

	++m_param.cross_shenwu_boss_buy_weary_value_limit;

	this->SendCrossShenwuBossInfo();
}

void RoleCross::AddCrossShenwuBossWearyVal(const int weary_val)
{
	m_param.cross_shenwu_boss_weary_value += weary_val;

	this->SendCrossShenwuBossInfo();
}

void RoleCross::SendCrossShenwuBossInfo()
{
	Protocol::SCCrossShenwuBossInfo cswbi;

	cswbi.weary_val_limit = m_param.cross_shenwu_boss_buy_weary_value_limit;
	cswbi.weary_val = m_param.cross_shenwu_boss_weary_value;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cswbi, sizeof(cswbi));
}

bool RoleCross::OnEnterCrossCommonBoss(int enter_type, int scene_id, int boss_id)
{
	if (enter_type <= Protocol::BOSS_ENTER_TYPE_IVNALID || enter_type >= Protocol::BOSS_ENTER_TYPE_MAX)
	{
		return false;
	}

	if (m_role->GetRoleStatusManager()->IsInFB())
	{
		m_role->NoticeNum(errornum::EN_CAN_NOT_ENTER_BOSS);
		return false;
	}

	const BossFamilyEnterConditionCfg *enter_condition_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetEnterConditionInfo(m_role, scene_id);
	if (NULL == enter_condition_cfg) return false;

	if (!SceneRegister::Instance().CheckSceneLevelLimit(m_role, scene_id))
	{
		m_role->NoticeNum(errornum::EN_SCENE_TRANSPORT_LEVEL_LIMIT);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	stuff_list[0].item_id = enter_condition_cfg->need_item_id;
	stuff_list[0].num = enter_condition_cfg->need_item_num;
	stuff_list[0].buyable = false;
	int use_gold = 0;

	Knapsack *knapsack = m_role->GetKnapsack();

	if (enter_condition_cfg->free_vip_level == 0 || m_role->GetVip()->GetVipLevel() < enter_condition_cfg->free_vip_level)
	{
		if (0 == enter_condition_cfg->need_item_id)
		{
			use_gold = enter_condition_cfg->cost_gold;
			if (use_gold > 0 && !knapsack->GetMoney()->AllGoldMoreThan(use_gold))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return false;
			}
		}
		else
		{
			if (0 == enter_condition_cfg->need_item_num || NULL == ITEMPOOL->GetItem(enter_condition_cfg->need_item_id))
			{
				m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
				return false;
			}
			else
			{
				if (NULL == knapsack || knapsack->IsLock() || !ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
				{
					return false;
				}
			}
		}
	}

	switch (enter_type)
	{
	case Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY:
		{
			if (!Scene::IsBossFamilyScene(scene_id))
			{
				return false;
			}

			if (m_role->GetLevel() < enter_condition_cfg->min_lv || m_role->GetLevel() > enter_condition_cfg->max_lv) return false;

			const BossFamilyBossInfoCfg *boss_info_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyBossInfo(boss_id);
			if (nullptr == boss_info_cfg)
			{
				return false;
			}

			if (use_gold > 0 && !knapsack->GetMoney()->UseAllGold(use_gold, "EnterBossFamily"))
			{
				return false;
			}

			if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "EnterBossFamily"))
			{
				return false;
			}
		}
		break;

	}

	m_param.cross_common_boss_enter_type = enter_type;
	m_param.cross_common_boss_enter_scene_id = scene_id;
	m_param.cross_common_boss_enter_boss_id = boss_id;

	return true;
}

bool RoleCross::GetCrossCommonBossEnterInfo(Protocol::CSEnterBossFamily *ebf)
{
	if (nullptr == ebf) return false;

	ebf->enter_type = m_param.cross_common_boss_enter_type;
	ebf->scene_id = m_param.cross_common_boss_enter_scene_id;
	ebf->boss_id = m_param.cross_common_boss_enter_boss_id;

	return true;
}

void RoleCross::OnCrossShuijingDayChagne()
{
	// 换天重新计算保留采集次数
	const CrossShuiJingOtherCfg &other_cfg = CrossShuiJingConfig::Instance().GetOtherCfg();
	int remain_times = other_cfg.gather_max_times + m_param.cross_shuijing_lastday_remain_gather_times - m_param.cross_shuijing_gather_times;

	if (remain_times > 0)
	{
		remain_times = static_cast<int>(std::ceil(remain_times * (other_cfg.lastday_gather_times_remain_per * 0.0001)));

		m_param.cross_shuijing_lastday_remain_gather_times = remain_times;

		if (m_param.cross_shuijing_lastday_remain_gather_times > other_cfg.remain_gather_times_count_max)
		{
			m_param.cross_shuijing_lastday_remain_gather_times = other_cfg.remain_gather_times_count_max;
		}
	}
	else
	{
		m_param.cross_shuijing_lastday_remain_gather_times = 0;
	}

	m_param.cross_shuijing_gather_times = 0;

	this->SendCrossShuijingInfo();
}

void RoleCross::AddCrossShuijingGatherTimes(const short add_times)
{
	m_param.cross_shuijing_gather_times += add_times;

	this->SendCrossShuijingInfo();
}

void RoleCross::AddCrossShuijingGatherBuffTime(unsigned int add_time)
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (now_sec < m_param.cross_shuijing_gather_buff_end_timestamp)
	{
		m_param.cross_shuijing_gather_buff_end_timestamp = m_param.cross_shuijing_gather_buff_end_timestamp + add_time;
	}
	else
	{
		m_param.cross_shuijing_gather_buff_end_timestamp = now_sec + add_time;
	}

	this->SendCrossShuijingInfo();
}

void RoleCross::SendCrossShuijingInfo()
{
	Protocol::SCCrossShuijingUserInfo sjui;

	sjui.cur_gaterh_times = m_param.cross_shuijing_gather_times;
	sjui.lastday_remain_gather_times = m_param.cross_shuijing_lastday_remain_gather_times;
	sjui.wudi_gather_buff_end_timestamp = m_param.cross_shuijing_gather_buff_end_timestamp;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&sjui, sizeof(sjui));
}
