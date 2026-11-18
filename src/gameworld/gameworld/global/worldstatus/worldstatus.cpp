#include "worldstatus.hpp"
#include "global/rmibackobjdef.h"
#include "internalcomm.h"
#include "engineadapter.h"
#include "global/camp/campmanager.hpp"
#include "global/rank/topranker.hpp"
#include "global/challengefield/challengefield.hpp"
#include "world.h"
#include "global/usercache/usercache.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "global/worldevent/worldeventmanager.hpp"
#include "global/combineserveractivity/combineserveractivitymanager.hpp"
#include "other/event/eventhandler.hpp"
#include "global/guild/guildmanager.hpp"
#include "global/guild/guild.hpp"
#include "scene/speciallogic/worldspecial/campdefendmanager.hpp"
#include "other/famousman/famousmanconfig.hpp"
#include "servercommon/string/gameworldstr.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/questionconfig.hpp"
#include "servercommon/errornum.h"
#include "other/route/mailroute.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "globalconfig/namecreateconfig.hpp"
#include "other/achieve/title/titlemanager.hpp"
#include "other/shizhuang/shizhuang.h"
#include "protocal/msgshop.h"
#include "global/bossfamily/bossfamilymanager.hpp"
#include "other/mount/mountmanager.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"

WorldStatus::WorldStatus()
	: m_data_state(WORLDSTATE_DATA_STATUS_INVALID), m_start_time(0), m_world_time(0), m_last_update_dayid(0), m_xianmengzhan_mengzhu_id(0),
	m_challengefield_king_userid(0), m_question_id(0), m_question_answer(-1), m_question_cur_begin(0), m_question_cur_end(0), m_question_next_begin(0),
	m_question_cur_right_num(0), m_hidden_server_opengame_day(0)
{
	memset(m_question_fast_uid, 0, sizeof(m_question_fast_uid));
}

WorldStatus::~WorldStatus()
{

}

void WorldStatus::Init(const WorldStatusParam &worldstatus_param)
{
	m_start_time = worldstatus_param.start_time;
	m_world_time = worldstatus_param.world_time;
	m_last_update_dayid = worldstatus_param.last_update_dayid;
	m_xianmengzhan_mengzhu_id = worldstatus_param.xianmengzhan_mengzhu_id;

	if (0 == m_start_time) m_start_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (0 == m_last_update_dayid) m_last_update_dayid = static_cast<unsigned int>(EngineAdapter::Instance().DayID());
	if (0 == m_common_data.last_reset_role_module_dayid) m_common_data.last_reset_role_module_dayid = static_cast<unsigned int>(EngineAdapter::Instance().DayID());
	if (0 == m_common_data.last_reset_role_modlue_timestamp) m_common_data.last_reset_role_modlue_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	m_activity_open_record = worldstatus_param.activity_open_records;
	m_common_data = worldstatus_param.common_data;
	m_cross_guildbattle_param = worldstatus_param.cross_guildbattle_param;

	TopRanker::Instance().Init(worldstatus_param.toprank_param);
	ChallengeField::Instance().Init(worldstatus_param.challenge_field_data);
	RandActivityManager::Instance().Init(worldstatus_param.rand_activity_param);
	WorldEventManager::Instance().Init(worldstatus_param.world_event_param);
	CombineServerActivityManager::Instance().Init(worldstatus_param.csa_activity_rank_param, worldstatus_param.csa_activity_other_param,
		worldstatus_param.csa_boss_rank_param);
	BossFamilyManager::Instance().Init(worldstatus_param.boss_refresh_param);

	this->LoadWorldStatusSucc();
}

void WorldStatus::OnServerStart()
{
	this->LoadWorldStatus(0);
	this->CalcNextQuestionTime();
}

void WorldStatus::OnServerStop()
{
	this->SaveWorldStatus(); 
}

void WorldStatus::OnEnterScene(Role *role)
{
}

void WorldStatus::Update(unsigned long interval, time_t now_second)
{
	if (WORLDSTATE_DATA_STATUS_LOAD_FINISH != m_data_state) return;

	static time_t last_save_time = now_second;

	if (now_second >= last_save_time + WORLDSTATUS_SAVE_INTERVAL)
	{
		m_world_time += static_cast<int>(now_second - last_save_time);	

		this->SaveWorldStatus(); 

		last_save_time = now_second;
	}

	if (m_question_next_begin > 0 && static_cast<unsigned int>(now_second) > m_question_next_begin)
	{
		const WGQuestionCfg *question_cfg = LOGIC_CONFIG->GetQuestionConfig().GetWGQuestionCfg(QUESTION_TYPE_WORLD);
		if (NULL == question_cfg)
		{
			m_question_next_begin = 0;
			return;
		}

		m_question_id = LOGIC_CONFIG->GetQuestionConfig().RandQuestionID(&m_question_answer, QUESTION_TYPE_WORLD);
		m_question_cur_begin = static_cast<unsigned int>(now_second);
		m_question_cur_end = static_cast<unsigned int>(now_second) + question_cfg->answer_continue_time;
		this->CalcNextQuestionTime();

		this->BrocastWorldQuestion(NULL);
	}

	if (m_question_cur_end > 0 && static_cast<unsigned int>(now_second) > m_question_cur_end)
	{
		m_question_id = 0;
		m_question_answer = -1;
		m_question_cur_begin = 0;
		m_question_cur_end = 0;
		m_question_cur_right_num = 0;

		UNSTD_STATIC_CHECK(WORLDSTATUS_QUESTION_RECORD_NUM >= 3);
		UserCacheNode *first_user_node = UserCacheManager::Instance().GetUserNode(m_question_fast_uid[0]);
		UserCacheNode *second_user_node = UserCacheManager::Instance().GetUserNode(m_question_fast_uid[1]);
		UserCacheNode *third_user_node = UserCacheManager::Instance().GetUserNode(m_question_fast_uid[2]);
		if (NULL != first_user_node && NULL != second_user_node && NULL != third_user_node)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_question_fast_world_reward,
				first_user_node->uid, first_user_node->user_name, (int)first_user_node->camp,
				second_user_node->uid, second_user_node->user_name, (int)second_user_node->camp,
				third_user_node->uid, third_user_node->user_name, (int)third_user_node->camp);
			if (length)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
			}
		}

		memset(m_question_fast_uid, 0, sizeof(m_question_fast_uid));
	}
}

void WorldStatus::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid) return;

	m_activity_open_record.OnResetData();
	m_common_data.yesterday_chongzhi_role_count = m_common_data.today_chongzhi_role_count;
	m_common_data.today_chongzhi_role_count = 0;
	m_common_data.new_cornucopia_total_value = 0;
}

bool WorldStatus::LoadWorldStatus(long long id_fram)
{
	if (WORLDSTATE_DATA_STATUS_LOAD_FINISH == m_data_state) return false;

	m_data_state = WORLDSTATE_DATA_STATUS_LOADING;

	RMIInitWorldStatusBackObjectImpl *impl = new RMIInitWorldStatusBackObjectImpl();

	RMIGlobalClient gc;
	gc.__bind_session(InternalComm::Instance().GetDBHandler().GetGlobalDB());
	return gc.InitWorldStatusAsyn(id_fram, impl);	
}

void RMIInitWorldStatusBackObjectImpl::InitWorldStatusRet(int ret, const WorldStatusParam &worldstatus_param)
{
	if (ret < 0)
	{
		printf(" RMIInitWorldStatusBackObjectImpl::InitWorldStatusRet Failed \n");
		EngineAdapter::Instance().StopGame();
		return;
	}

	WorldStatus::Instance().Init(worldstatus_param);
}

void WorldStatus::LoadWorldStatusSucc()
{
	if (WORLDSTATE_DATA_STATUS_LOAD_FINISH != m_data_state)
	{
		m_data_state = WORLDSTATE_DATA_STATUS_LOAD_FINISH;
		CampManager::Instance().OnWorldStatusFirstStart();
		CampDefendMgr::Instance().OnWorldStatusFirstStart();
	}
}

bool WorldStatus::SaveWorldStatus()
{
	static WorldStatusParam worldstate_param; 

	worldstate_param.start_time = m_start_time;
	worldstate_param.world_time = m_world_time;
	worldstate_param.last_update_dayid = m_last_update_dayid;
	worldstate_param.activity_open_records = m_activity_open_record;
	worldstate_param.common_data = m_common_data;
	worldstate_param.cross_guildbattle_param = m_cross_guildbattle_param;
	worldstate_param.xianmengzhan_mengzhu_id = m_xianmengzhan_mengzhu_id;

	TopRanker::Instance().GetInitParam(&worldstate_param.toprank_param);
	ChallengeField::Instance().GetInitParam(&worldstate_param.challenge_field_data);
	RandActivityManager::Instance().GetInitParam(&worldstate_param.rand_activity_param);
	WorldEventManager::Instance().GetInitParam(&worldstate_param.world_event_param);
	CombineServerActivityManager::Instance().GetInitParam(&worldstate_param.csa_activity_rank_param, &worldstate_param.csa_activity_other_param,
		&worldstate_param.csa_boss_rank_param);
	BossFamilyManager::Instance().GetInitParam(&worldstate_param.boss_refresh_param);

	RMISaveWorldStatusBackObjectImpl *impl = new RMISaveWorldStatusBackObjectImpl();

	RMIGlobalClient gc;
	gc.__bind_session(InternalComm::Instance().GetDBHandler().GetGlobalDB());
	return gc.SaveWorldStatusAsyn(worldstate_param, impl);
}

WorldStatus & WorldStatus::Instance()
{
	static WorldStatus ws;
	return ws;
}

unsigned int WorldStatus::GetLastUpdateDayId()
{
	return m_last_update_dayid;
}

void WorldStatus::SetLastUpdateDayId( unsigned int dayid )
{
	m_last_update_dayid = dayid;
}

bool WorldStatus::IsLoadFinish() const
{
	return (WORLDSTATE_DATA_STATUS_LOAD_FINISH == m_data_state);
}

void WorldStatus::OnActivityFinish(int activity_find_type)
{
	m_activity_open_record.record_list[0] |= (1 << activity_find_type);
}

void WorldStatus::SetChallengeFieldKingUserId(int king_userid)
{
	int old_king_userid = m_challengefield_king_userid;
	m_challengefield_king_userid = king_userid;

	if (old_king_userid != m_challengefield_king_userid)
	{
		Role *old_king = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_king_userid));
		if (NULL != old_king)
		{
			this->SynOtherTitleInfo(old_king, SYNC_REASON_ACTIVITY);
		}

		Role *new_king = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_challengefield_king_userid));
		if (NULL != new_king)
		{
			this->SynOtherTitleInfo(new_king, SYNC_REASON_ACTIVITY);
		}
	}
}

void WorldStatus::SetXianmengzhanMengzhu(int mengzhu_id)
{
	int old_mengzhu_id = m_xianmengzhan_mengzhu_id;
	m_xianmengzhan_mengzhu_id = mengzhu_id;

	if (old_mengzhu_id != m_xianmengzhan_mengzhu_id)
	{
		Role *old_mengzhu = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_mengzhu_id));
		if (NULL != old_mengzhu)
		{
			this->SynActivityTitleInfo(old_mengzhu, SYNC_REASON_ACTIVITY);
		}

		Role *new_mengzhu = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_xianmengzhan_mengzhu_id));
		if (NULL != new_mengzhu)
		{
			this->SynActivityTitleInfo(new_mengzhu, SYNC_REASON_ACTIVITY);
		}
	}

	EventHandler::Instance().OnChangeXianmengzhanWiner(old_mengzhu_id, mengzhu_id);
}

void WorldStatus::SetYiZhanDaoDiKingUserId(int user_id, int rank)
{
	switch (rank)
	{
	case 0:
		{
			int old_userid = m_common_data.yizhandaodi_win_user_id;
			m_common_data.yizhandaodi_win_user_id = user_id;

			this->ChangeYizhanDaodiRankUser(rank, old_userid, user_id);
		}
		break;

	case 1:
		{
			int old_userid = m_common_data.yizhandaodi_second_user_id;
			m_common_data.yizhandaodi_second_user_id = user_id;

			this->ChangeYizhanDaodiRankUser(rank, old_userid, user_id);
		}
		break;

	case 2:
		{
			int old_userid = m_common_data.yizhandaodi_third_user_id;
			m_common_data.yizhandaodi_third_user_id = user_id;

			this->ChangeYizhanDaodiRankUser(rank, old_userid, user_id);
		}
		break;

	default:
		break;
	}
}

void WorldStatus::SynActivityTitleInfo(Role *role, int reason)
{
	if (NULL == role)
	{
		return;
	}

	ActivityTitleInfo activity_title_info;
	activity_title_info.xianmengzhan_mengzhu_id = m_xianmengzhan_mengzhu_id;
	activity_title_info.gongchengzhan_mengzhu_id = m_common_data.gcz_chengzhu_id;
	activity_title_info.guildbattle_mengzhu_guild_id = m_common_data.guildbattle_mengzhu_guild_id;

	activity_title_info.yizhandaodi_win_user_id = m_common_data.yizhandaodi_win_user_id;
	activity_title_info.yizhandaodi_second_user_id = m_common_data.yizhandaodi_second_user_id;
	activity_title_info.yizhandaodi_third_user_id = m_common_data.yizhandaodi_third_user_id;

	memcpy(activity_title_info.qunxian_luandou_user_id_list, m_common_data.qunxian_luandou_user_id_list, sizeof(activity_title_info.qunxian_luandou_user_id_list));

	role->GetTitleManager()->OnActivityTitleInfo(activity_title_info, reason);
}

void WorldStatus::SynOtherTitleInfo(Role *role, int reason)
{
	if (NULL == role)
	{
		return;
	}

	OtherTitleInfo other_title_info;
	other_title_info.challengefield_king_userid = m_challengefield_king_userid;

	UNSTD_STATIC_CHECK(sizeof(other_title_info.camp_toprank3_uid) == sizeof(m_common_data.camp_toprank3_uid))
	memcpy(other_title_info.camp_toprank3_uid, m_common_data.camp_toprank3_uid, sizeof(other_title_info.camp_toprank3_uid));

	other_title_info.qingyuan_cap_top_male_uid = m_common_data.qingyuan_cap_top_male_uid;
	other_title_info.qingyuan_cap_top_female_uid = m_common_data.qingyuan_cap_top_female_uid;
	other_title_info.baby_cap_top_male_uid = m_common_data.baby_cap_top_male_uid;
	other_title_info.baby_cap_top_female_uid = m_common_data.baby_cap_top_female_uid;
	other_title_info.littlepet_cap_top_male_uid = m_common_data.little_pet_cap_rank_top_male_uid;
	other_title_info.littlepet_cap_top_female_uid = m_common_data.little_pet_cap_rank_top_female_uid;
	ARRAYCPY(other_title_info.cross_mining_top_rank_uid_list, m_common_data.cross_mining_top_rank_uid_list);
	ARRAYCPY(other_title_info.cross_fishing_top_rank_uid_list, m_common_data.cross_fishing_top_rank_uid_list);
	role->GetTitleManager()->OnOtherTitleInfo(other_title_info, reason);
}

void WorldStatus::SendYizhanDaoDiKingUserId(Role *role)
{
	static Protocol::SCYiZhanDaoDiLastFirstInfo ebi;
	ebi.uid = 0;
	memset(ebi.game_name, 0, sizeof(ebi.game_name));

	if (m_common_data.yizhandaodi_win_user_id > 0)
	{
		UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(m_common_data.yizhandaodi_win_user_id);
		if (NULL != user_node)
		{
			ebi.uid = user_node->uid;
			user_node->GetName(ebi.game_name);
		}
	}

	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&ebi, sizeof(ebi));
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char*)&ebi, sizeof(Protocol::SCYiZhanDaoDiLastFirstInfo));
	}
}

void WorldStatus::SetQunxianlundouSideFirstUser(int side_first_user_list[], int list_len)
{
	for (int i = 0; i < list_len; ++i)
	{
		int old_user_id = m_common_data.qunxian_luandou_user_id_list[i];
		m_common_data.qunxian_luandou_user_id_list[i] = side_first_user_list[i];

		if (old_user_id != side_first_user_list[i])
		{
			Role *old_user = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_user_id));
			if (NULL != old_user)
			{
				this->SynActivityTitleInfo(old_user, SYNC_REASON_ACTIVITY);
			}

			Role *new_user = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(side_first_user_list[i]));
			if (NULL != new_user)
			{
				this->SynActivityTitleInfo(new_user, SYNC_REASON_ACTIVITY);
			}
		}
	}

	this->SendQuanxianLuandouSideFirstUser(nullptr);
}

void WorldStatus::SendQuanxianLuandouSideFirstUser(Role *role)
{
	static Protocol::SCQunxianLuandouFirstRankInfo pro;
	memset(pro.first_rank_num, 0, sizeof(pro.first_rank_num));

	for (int i = 0; i < QUNXIANLUANDOU_SIDE_MAX; ++i)
	{
		int user_id = m_common_data.qunxian_luandou_user_id_list[i];
		UserCacheNode *user = UserCacheManager::Instance().GetUserNode(user_id);
		if (nullptr != user)
		{
			user->GetName(pro.first_rank_num[i]);
		}
	}

	if (nullptr != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, sizeof(pro));
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char *)&pro, sizeof(pro));
	}
}

void WorldStatus::OnXunbao(int xunbao_times)
{
	// m_common_data.xunbao_times += xunbao_times;
}

void WorldStatus::OnUpgradeVipLevel(int vip_level)
{
	/*
	if (vip_level > 0 && vip_level <= MAX_VIP_LEVEL)
	{
		++ m_common_data.vip_level_role_num[vip_level];
	}
	*/
}

void WorldStatus::OnBuyMonthCard()
{
	// ++ m_common_data.buy_month_card_times;
}

void WorldStatus::OnSyncGBMenzhuInfo(GuildID guild_id)
{
	GuildID old_guild_id = m_common_data.guildbattle_mengzhu_guild_id;
	m_common_data.guildbattle_mengzhu_guild_id = guild_id;

	int old_guild_master_id = 0, new_guild_master_id = 0;
	if (old_guild_id != guild_id)
	{
		Guild *old_guild = GuildManager::Instance().GetGuild(old_guild_id);
		if (nullptr != old_guild)
		{
			old_guild_master_id = old_guild->GetGuildMemberManager().GetTuanZhangUid();
			Role *old_guild_master = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_guild_master_id));
			if (nullptr != old_guild_master)
			{
				old_guild_master->GetMountManager()->CheckGuildBattleSpecailImage();
			}
		}

		Guild *new_guild = GuildManager::Instance().GetGuild(guild_id);
		if (nullptr != new_guild)
		{
			new_guild_master_id = new_guild->GetGuildMemberManager().GetTuanZhangUid();
			Role *new_guild_master = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(new_guild_master_id));
			if (nullptr != new_guild_master)
			{
				new_guild_master->GetMountManager()->CheckGuildBattleSpecailImage();
			}
		}
	}

	CombineServerActivityManager::Instance().OnChangeXianmengzhanWiner(old_guild_master_id, new_guild_master_id);
}

void WorldStatus::OnSyncGCZInfo(int wing_guild, int chengzhu_id)
{
	if (INVALID_GUILD_ID == wing_guild)  //清除守城一方 
	{
		int old_chengzhu_id = m_common_data.gcz_chengzhu_id;

		m_common_data.gcz_series_win = 0;
		m_common_data.gcz_chengzhu_id = 0;
		m_common_data.gcz_win_guild = INVALID_GUILD_ID;

		this->SendGongChengZhangOwnerInfo();

		Role *old_chengzhu = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_chengzhu_id));
		if (NULL != old_chengzhu)
		{
			this->SynActivityTitleInfo(old_chengzhu, SYNC_REASON_ACTIVITY);
			old_chengzhu->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
		}

		UserCacheNode *old_cz = UserCacheManager::Instance().GetUserNode(IntToUid(old_chengzhu_id));
		if (nullptr != old_cz)
		{
			Role *old_lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_cz->lover_id));
			if (nullptr != old_lover)
			{
				this->SynActivityTitleInfo(old_lover, SYNC_REASON_ACTIVITY);
				old_lover->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
			}
		}

		return;
	}

	if (0 == chengzhu_id)			//清除城主
	{
		int old_chengzhu_id = m_common_data.gcz_chengzhu_id;

		m_common_data.gcz_chengzhu_id = 0;
		this->SendGongChengZhangOwnerInfo();

		Role *old_chengzhu = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_chengzhu_id));
		if (NULL != old_chengzhu)
		{
			this->SynActivityTitleInfo(old_chengzhu, SYNC_REASON_ACTIVITY);
			old_chengzhu->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
		}

		UserCacheNode *old_cz = UserCacheManager::Instance().GetUserNode(IntToUid(old_chengzhu_id));
		if (nullptr != old_cz)
		{
			Role *old_lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_cz->lover_id));
			if (nullptr != old_lover)
			{
				this->SynActivityTitleInfo(old_lover, SYNC_REASON_ACTIVITY);
				old_lover->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
			}
		}

		return;
	}

	// 替换守城一方和城主
	{
		int old_chengzhu_id = m_common_data.gcz_chengzhu_id;

		m_common_data.gcz_chengzhu_id = chengzhu_id;

		Guild *guild = GuildManager::Instance().GetGuild(wing_guild);
		if (NULL != guild)
		{
			if (wing_guild == m_common_data.gcz_win_guild)
			{
				++ m_common_data.gcz_series_win;
			}
			else
			{
				m_common_data.gcz_series_win = 0;
			}

			m_common_data.gcz_win_guild = wing_guild;
		}

		if (old_chengzhu_id != m_common_data.gcz_chengzhu_id)
		{
			Role *old_chengzhu = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_chengzhu_id));
			if (NULL != old_chengzhu)
			{
				this->SynActivityTitleInfo(old_chengzhu, SYNC_REASON_ACTIVITY);
				old_chengzhu->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
			}

			UserCacheNode *old_cz = UserCacheManager::Instance().GetUserNode(IntToUid(old_chengzhu_id));
			if (nullptr != old_cz)
			{
				Role *old_lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_cz->lover_id));
				if (nullptr != old_lover)
				{
					this->SynActivityTitleInfo(old_lover, SYNC_REASON_ACTIVITY);
					old_lover->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
				}
			}

			Role *new_mengzhu = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_common_data.gcz_chengzhu_id));
			if (NULL != new_mengzhu)
			{
				this->SynActivityTitleInfo(new_mengzhu, SYNC_REASON_ACTIVITY);
				new_mengzhu->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
			}

			UserCacheNode *new_cz = UserCacheManager::Instance().GetUserNode(IntToUid(m_common_data.gcz_chengzhu_id));
			if (nullptr != new_cz)
			{
				Role *new_lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(new_cz->lover_id));
				if (nullptr != new_lover)
				{
					this->SynActivityTitleInfo(new_lover, SYNC_REASON_ACTIVITY);
					new_lover->GetShizhuang()->CheckActiveByCondition(SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ);
				}
			}

			this->SendGongChengZhangOwnerInfo();
		}

		EventHandler::Instance().OnChangeGongchengzhanWiner(old_chengzhu_id, chengzhu_id);

		gamelog::g_log_activity.printf(LL_INFO, "OnSyncGCZInfo old_cz[%d] new_cz[%d]", old_chengzhu_id, chengzhu_id);
	}
}

void WorldStatus::SendGongChengZhangOwnerInfo(Role *role)
{
	static Protocol::SCGongChengZhanOwnerInfo gczoi;
	gczoi.owner_id = 0;

	if (m_common_data.gcz_chengzhu_id > 0)
	{
		UserCacheNode *cache_user = UserCacheManager::Instance().GetUserNode(m_common_data.gcz_chengzhu_id);
		if (NULL != cache_user)
		{
			gczoi.owner_id = cache_user->uid;
			F_STRNCPY(gczoi.owner_name, cache_user->user_name, sizeof(gczoi.owner_name));
			gczoi.vip_level = cache_user->vip_level;
			gczoi.sex = cache_user->sex;
			gczoi.prof = cache_user->prof;
			gczoi.guild_id = m_common_data.gcz_win_guild;
		}
	}

	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&gczoi, sizeof(gczoi));
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char*)&gczoi, sizeof(gczoi));
	}
}

int WorldStatus::GetCampExistsDiaoXiangNum(int camp)
{
	if (camp <= CAMP_TYPE_INVALID || camp >= CAMP_TYPE_MAX)
	{
		return 0;
	}

	int exist_num = 0;

	for (int i = 0; i < MAX_CAMP_RECORD_RANK3_NUM; ++ i)
	{
		if (MAX_CAMP_TOPRANK3 > 0 && i / MAX_CAMP_TOPRANK3 + 1 == camp && 
			DIAO_XIANG_STATUS_EXIST == m_common_data.camp_diaoxiang_status[i])
		{
			++ exist_num;
		}
	}

	return exist_num;
}

int WorldStatus::GetCampDiaoXiangStatus(int index)
{
	if (index >= 0 && index < MAX_CAMP_RECORD_RANK3_NUM)
	{
		return m_common_data.camp_diaoxiang_status[index];
	}

	return DIAO_XIANG_STATUS_DESTORY;
}

void WorldStatus::SetCampDiaoXiangStatus(int index, int result)
{
	if (index >= 0 && index < MAX_CAMP_RECORD_RANK3_NUM && 
		result >= DIAO_XIANG_STATUS_DESTORY && result <= DIAO_XIANG_STATUS_EXIST)
	{
		m_common_data.camp_diaoxiang_status[index] = result;
	}
}

void WorldStatus::ResetCampDiaoXiangStatus(int camp)
{
	for (int i = 0; i < MAX_CAMP_RECORD_RANK3_NUM; ++ i)
	{
		if (MAX_CAMP_TOPRANK3 > 0 && (i / MAX_CAMP_TOPRANK3) + 1 == camp)
		{
			m_common_data.camp_diaoxiang_status[i] = DIAO_XIANG_STATUS_EXIST;
		}
	}
}

int WorldStatus::GetFamousManID(int famous_type)
{
	if (famous_type <= FAMOUSN_MAN_INVAILD || famous_type >= FAMOUS_MAN_MAX_TYPE)
	{
		return 0;
	}

	switch(famous_type)
	{
	case FAMOUS_MAN_ROLE_LEVEL:
		{
			return m_common_data.famous_man_type_1_uid;
		}
		break;

	case FAMOUS_MAN_MOUNT_GRADE:
		{
			return m_common_data.famous_man_type_2_uid;
		}
		break;

	case FAMOUS_MAN_WING_GRADE:
		{
			return m_common_data.famous_man_type_3_uid;
		}
		break;

	case FAMOUS_MAN_EQUIP_GRADE:
		{
			return m_common_data.famous_man_type_4_uid;
		}
		break;

	case FAMOUS_MAN_TOWER_LEVEL:
		{
			return m_common_data.famous_man_type_5_uid;
		}
		break;

	case FAMOUS_MAN_ACTIVE_XIANNV:
		{
			return m_common_data.famous_man_type_6_uid;
		}
		break;
	}

	return 0;
}

void WorldStatus::SetFamousManID(int famous_type, int uid)
{
	if (famous_type <= FAMOUSN_MAN_INVAILD || famous_type >= FAMOUS_MAN_MAX_TYPE)
	{
		return;
	}

	switch(famous_type)
	{
	case FAMOUS_MAN_ROLE_LEVEL:
		{
			m_common_data.famous_man_type_1_uid = uid;
		}
		break;

	case FAMOUS_MAN_MOUNT_GRADE:
		{
			m_common_data.famous_man_type_2_uid = uid;
		}
		break;

	case FAMOUS_MAN_WING_GRADE:
		{
			m_common_data.famous_man_type_3_uid = uid;
		}
		break;

	case FAMOUS_MAN_EQUIP_GRADE:
		{
			m_common_data.famous_man_type_4_uid = uid;
		}
		break;

	case FAMOUS_MAN_TOWER_LEVEL:
		{
			m_common_data.famous_man_type_5_uid = uid;
		}
		break;

	case FAMOUS_MAN_ACTIVE_XIANNV:
		{
			m_common_data.famous_man_type_6_uid = uid;
		}
		break;
	}
}

// 假首冲传闻
void WorldStatus::OnFakeFirstChongzhiSystemMsg()
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	time_t open_days = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), now_sec) + 1;
	if (open_days > 1)
	{
		return;
	}

	m_common_data.role_create_count++;

	if (0 == m_common_data.role_create_count % WORLDSTATUS_FAKE_CHONGZHI_MSG_ROLE_NUM && now_sec - m_common_data.last_send_fake_recharge_msg_time >= WORLDSTATUS_FAKE_CHONGZHI_MSG_MIN_INTERVAL)
	{
		m_common_data.last_send_fake_recharge_msg_time = now_sec;

		GameName rand_name;
		if(!LOGIC_CONFIG->GetNameCreateCfg().GetRandName(rand_name))
		{
			return;
		}

		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_chongzhi_first_chongzhi_reward_content, 
			0, rand_name, 0);
		if (length > 0) 
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
		}	
	}
}

void WorldStatus::AddChestShopRecord(Role *role, ItemID item_id, int chest_shop_type)
{
	if (NULL == role || item_id <= 0) return;

	if (CHEST_SHOP_TYPE_EQUIP == chest_shop_type)
	{
		if (m_common_data.chestshop_index < 0 || m_common_data.chestshop_index >= MAX_CHEST_SHOP_RECORD_COUNT)
		{
			m_common_data.chestshop_index = 0;
		}

		WorldStatusCommonDataParam::ChestRecord &record = m_common_data.chestshop_record_list[m_common_data.chestshop_index];
		record.uid = role->GetUID();
		record.item_id = item_id;
		m_common_data.chestshop_index++;
	}
	else if (CHEST_SHOP_TYPE_JINGLING == chest_shop_type)
	{
		if (m_common_data.chestshop_jl_index < 0 || m_common_data.chestshop_jl_index >= MAX_CHEST_SHOP_RECORD_COUNT)
		{
			m_common_data.chestshop_jl_index = 0;
		}

		WorldStatusCommonDataParam::ChestRecord &record = m_common_data.chestshop_jl_record_list[m_common_data.chestshop_jl_index];
		record.uid = role->GetUID();
		record.item_id = item_id;
		m_common_data.chestshop_jl_index++;
	}
}

void WorldStatus::SendChestShopRecord(Role *role, int chest_shop_type)
{
	if (NULL == role || (CHEST_SHOP_TYPE_EQUIP != chest_shop_type && CHEST_SHOP_TYPE_JINGLING != chest_shop_type)) return;

	Protocol::SCChestShopRecordList cmd;
	cmd.count = 0;
	cmd.record_type = chest_shop_type;

	if (CHEST_SHOP_TYPE_EQUIP == chest_shop_type)
	{
		for (int i = 0; i < MAX_CHEST_SHOP_RECORD_COUNT && cmd.count < Protocol::SCChestShopRecordList::MAX_RECORD_COUNT; i++)
		{
			WorldStatusCommonDataParam::ChestRecord &record = m_common_data.chestshop_record_list[i];
			if (record.uid <= 0) break;

			UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(record.uid);
			if (NULL == user_node)
			{
				continue;
			}

			cmd.record_list[cmd.count].item_id = record.item_id;
			user_node->GetName(cmd.record_list[cmd.count].role_name);
			cmd.count++;
		}
	}
	else if(CHEST_SHOP_TYPE_JINGLING == chest_shop_type)
	{
		for (int j = 0; j < MAX_CHEST_SHOP_RECORD_COUNT && cmd.count < Protocol::SCChestShopRecordList::MAX_RECORD_COUNT; j++)
		{
			WorldStatusCommonDataParam::ChestRecord &record = m_common_data.chestshop_jl_record_list[j];
			if (record.uid <= 0) break;

			UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(record.uid);
			if (NULL == user_node)
			{
				continue;
			}

			cmd.record_list[cmd.count].item_id = record.item_id;
			user_node->GetName(cmd.record_list[cmd.count].role_name);
			cmd.count++;
		}
	}

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cmd, 
		sizeof(Protocol::SCChestShopRecordList) - sizeof(Protocol::SCChestShopRecordList::ListItem) * (MAX_CHEST_SHOP_RECORD_COUNT - cmd.count));
}

void WorldStatus::OnSyncQingyuanCapTop(int male_uid, int female_uid)
{
	int last_top_male_uid = m_common_data.qingyuan_cap_top_male_uid;
	int last_top_female_uid = m_common_data.qingyuan_cap_top_female_uid;

	m_common_data.qingyuan_cap_top_male_uid = male_uid;
	m_common_data.qingyuan_cap_top_female_uid = female_uid;

	{
		// 昨日top同步称号
		Role *last_top_male_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(last_top_male_uid));
		if (nullptr != last_top_male_role)
		{
			this->SynOtherTitleInfo(last_top_male_role, SYNC_REASON_RANK);
		}

		Role *last_top_female_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(last_top_female_uid));
		if (nullptr != last_top_female_role)
		{
			this->SynOtherTitleInfo(last_top_female_role, SYNC_REASON_RANK);
		}
	}

	{
		// 今日top同步称号
		Role *male_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(male_uid));
		if (nullptr != male_role)
		{
			this->SynOtherTitleInfo(male_role, SYNC_REASON_RANK);
		}

		Role *female_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(female_uid));
		if (nullptr != female_role)
		{
			this->SynOtherTitleInfo(female_role, SYNC_REASON_RANK);
		}
	}
}

void WorldStatus::OnSyncBabyCapTop(int male_uid, int female_uid)
{
	int last_top_male_uid = m_common_data.baby_cap_top_male_uid;
	int last_top_female_uid = m_common_data.baby_cap_top_female_uid;

	m_common_data.baby_cap_top_male_uid = male_uid;
	m_common_data.baby_cap_top_female_uid = female_uid;

	{
		// 昨日top同步称号
		Role *last_top_male_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(last_top_male_uid));
		if (nullptr != last_top_male_role)
		{
			this->SynOtherTitleInfo(last_top_male_role, SYNC_REASON_RANK);
		}

		Role *last_top_female_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(last_top_female_uid));
		if (nullptr != last_top_female_role)
		{
			this->SynOtherTitleInfo(last_top_female_role, SYNC_REASON_RANK);
		}
	}

	{
		// 今日top同步称号
		Role *male_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(male_uid));
		if (nullptr != male_role)
		{
			this->SynOtherTitleInfo(male_role, SYNC_REASON_RANK);
		}

		Role *female_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(female_uid));
		if (nullptr != female_role)
		{
			this->SynOtherTitleInfo(female_role, SYNC_REASON_RANK);
		}
	}
}

void WorldStatus::OnSyncLittePetCapTop(int male_uid, int female_uid)
{
	int last_top_male_uid = m_common_data.little_pet_cap_rank_top_male_uid;
	int last_top_female_uid = m_common_data.little_pet_cap_rank_top_female_uid;

	m_common_data.little_pet_cap_rank_top_male_uid = male_uid;
	m_common_data.little_pet_cap_rank_top_female_uid = female_uid;

	{
		// 昨日top同步称号
		Role *last_top_male_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(last_top_male_uid));
		if (nullptr != last_top_male_role)
		{
			this->SynOtherTitleInfo(last_top_male_role, SYNC_REASON_RANK);
		}

		Role *last_top_female_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(last_top_female_uid));
		if (nullptr != last_top_female_role)
		{
			this->SynOtherTitleInfo(last_top_female_role, SYNC_REASON_RANK);
		}
	}

	{
		// 今日top同步称号
		Role *male_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(male_uid));
		if (nullptr != male_role)
		{
			this->SynOtherTitleInfo(male_role, SYNC_REASON_RANK);
		}

		Role *female_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(female_uid));
		if (nullptr != female_role)
		{
			this->SynOtherTitleInfo(female_role, SYNC_REASON_RANK);
		}
	}
}

void WorldStatus::OnGMNextQuestion()
{
	m_question_next_begin = static_cast<unsigned int>(EngineAdapter::Instance().Time());
}

void WorldStatus::CalcNextQuestionTime()
{
	if (CrossConfig::Instance().IsHiddenServer()) return;

	const WGQuestionCfg *question_cfg = LOGIC_CONFIG->GetQuestionConfig().GetWGQuestionCfg(QUESTION_TYPE_WORLD);
	if (NULL == question_cfg) return;

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(static_cast<time_t>(now_sec)));
	unsigned today_sec = now_sec - today_zero_time;

	if (today_sec < static_cast<unsigned int>(question_cfg->begin_time))
	{
		m_question_next_begin = today_zero_time + question_cfg->begin_time;
	}
	else if (today_sec > static_cast<unsigned int>(question_cfg->end_time))
	{
		int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + question_cfg->begin_time;
		m_question_next_begin = now_sec + next_day_refresh_interval;
	}
	else if (question_cfg->question_interval > 0)
	{
		m_question_next_begin = now_sec + (question_cfg->question_interval - (today_sec - question_cfg->begin_time) % question_cfg->question_interval);
	}
}

void WorldStatus::BrocastWorldQuestion(Role *role)
{
	if (m_question_id <= 0) return;

	static Protocol::SCQuestionBroadcast question_info;
	question_info.question_type = QUESTION_TYPE_WORLD;
	question_info.curr_question_id = m_question_id;

	question_info.curr_question_begin_time = m_question_cur_begin;
	question_info.curr_question_end_time = m_question_cur_end;
	question_info.next_question_begin_time = m_question_next_begin;

	LOGIC_CONFIG->GetQuestionConfig().GetQuestionStr(m_question_id, question_info.curr_question_str, QUESTION_TYPE_WORLD);
	LOGIC_CONFIG->GetQuestionConfig().GetAnswer0DescStr(m_question_id, question_info.curr_answer0_desc_str, QUESTION_TYPE_WORLD);
	LOGIC_CONFIG->GetQuestionConfig().GetAnswer1DescStr(m_question_id, question_info.curr_answer1_desc_str, QUESTION_TYPE_WORLD);
	LOGIC_CONFIG->GetQuestionConfig().GetAnswer2DescStr(m_question_id, question_info.curr_answer2_desc_str, QUESTION_TYPE_WORLD);
	LOGIC_CONFIG->GetQuestionConfig().GetAnswer3DescStr(m_question_id, question_info.curr_answer3_desc_str, QUESTION_TYPE_WORLD);
	
	if (NULL != role)
	{
		if (role->GetCommonDataParam()->world_question_last_answer_time < m_question_cur_begin)
		{
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&question_info, sizeof(Protocol::SCQuestionBroadcast));
		}
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char*)&question_info, sizeof(Protocol::SCQuestionBroadcast));

		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_question_system_message_world,
			question_info.curr_question_str);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_ONLY_WORLD_QUESTION);
		}
	}
}

void WorldStatus::OnAnswerWorldQuestion(Role *role, int choose)
{
	if (NULL == role) return;

	const WGQuestionCfg *question_cfg = LOGIC_CONFIG->GetQuestionConfig().GetWGQuestionCfg(QUESTION_TYPE_WORLD);
	if (NULL == question_cfg) return;

	if (role->GetLevel() < question_cfg->open_level)
	{
		role->NoticeNum(errornum::EN_QUESTION_LEVEL_LIMIT);
		return;
	}

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (m_question_id <= 0 || now_sec < m_question_cur_begin || now_sec > m_question_cur_end)
	{
		role->NoticeNum(errornum::EN_QUESTION_TIME_LIMIT);
		return;
	}

	CommonDataParam *common_data = role->GetCommonDataParam();
	if (NULL == common_data) return;

	if (common_data->world_question_last_answer_time >= m_question_cur_begin)
	{
		role->NoticeNum(errornum::EN_QUESTION_HAS_ANSWER_LIMIT);
		return;
	}

	common_data->world_question_last_answer_time = now_sec;
	common_data->world_question_right_num_change_time = now_sec;

	static Protocol::SCQuestionAnswerResult result;
	result.answer_type = QUESTION_TYPE_WORLD;
	result.right_result = choose == m_question_answer ? 1 : 0;
	result.result = m_question_answer;
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&result, sizeof(result));

	if (1 == result.right_result)
	{
		common_data->world_question_right_num++;

		long long reward_exp = role->RecalcExp(question_cfg->right_exp_reward);
		role->AddExp(reward_exp, "WorldQuestiong");

		role->SendQuestionRightAnswerNum();
	}
	else
	{
		long long reward_exp = role->RecalcExp(question_cfg->wrong_exp_reward);
		role->AddExp(reward_exp, "WorldQuestiong");
	}

	if (m_question_cur_right_num < question_cfg->fast_reward_num && 1 == result.right_result)
	{
		if (m_question_cur_right_num >= 0 && m_question_cur_right_num < WORLDSTATUS_QUESTION_RECORD_NUM)
		{
			m_question_fast_uid[m_question_cur_right_num] = role->GetUID();
		}

		m_question_cur_right_num++;

		static MailContentParam contentparam;
		contentparam.Reset();
		int item_count = 0;

		for (; item_count < MAX_ATTACHMENT_ITEM_NUM; item_count++)
		{
			if (question_cfg->fast_reward[item_count].item_id <= 0) break;

			contentparam.item_list[item_count].item_id = question_cfg->fast_reward[item_count].item_id;
			contentparam.item_list[item_count].num = question_cfg->fast_reward[item_count].num;
			contentparam.item_list[item_count].is_bind = (question_cfg->fast_reward[item_count].is_bind) ? 1 : 0;
		}

		int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_question_fast_world_reward_mail, m_question_cur_right_num);
		if (length > 0 && item_count > 0)
		{
			MailRoute::MailToUser(role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

			gamelog::g_log_question.printf(LL_INFO, "WorldQusestionReward::user[%d, %s], reward_item_1[%d],num_1[%d],reward_item_2[%d],num_2[%d],reward_item_3[%d],num_3[%d]",
				role->GetUID(), role->GetName(), contentparam.item_list[0].item_id, contentparam.item_list[0].num,
				contentparam.item_list[1].item_id, contentparam.item_list[1].num, contentparam.item_list[2].item_id, contentparam.item_list[2].num);
		}
	}
}

void WorldStatus::GetCrossGuildBattleInfo(CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM])
{
	CrossGuildBattleParam &param = m_cross_guildbattle_param;
	UNSTD_STATIC_CHECK(sizeof(cross_guildbattle_list[0]) * CROSS_GUILDBATTLE_MAX_SCENE_NUM == sizeof(param.cross_guildbattle_list));
	memcpy(cross_guildbattle_list, param.cross_guildbattle_list, sizeof(param.cross_guildbattle_list));
}

void WorldStatus::GetCrossGuildBattleTuanzhangInfo(CrossGuildBattleTuanzhangInfo cross_guildbattle_tuanzhang_info_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM])
{
	CrossGuildBattleParam &param = m_cross_guildbattle_param;
	UNSTD_STATIC_CHECK(sizeof(cross_guildbattle_tuanzhang_info_list[0]) * CROSS_GUILDBATTLE_MAX_SCENE_NUM == sizeof(param.info_list));
	memcpy(cross_guildbattle_tuanzhang_info_list, param.info_list, sizeof(param.info_list));
}

int WorldStatus::GetCrossGuildBattleAverageLevel()
{
	return m_cross_guildbattle_param.average_level;
}

void WorldStatus::SetCrossGuildBattleAverageLevel(int level)
{
	m_cross_guildbattle_param.average_level = level;
}

int WorldStatus::GetCrossGuildBattleRewardCalctime()
{
	return m_cross_guildbattle_param.reward_calc_time;
}

void WorldStatus::ResetCrossGuildBattleInfo()
{
	CrossGuildBattleParam &param = m_cross_guildbattle_param;

	memset(param.cross_guildbattle_list, 0, sizeof(param.cross_guildbattle_list));
	param.reward_calc_time = 0;
	memset(param.info_list, 0, sizeof(param.info_list));
}

void WorldStatus::SetCrossGuildBattleInfo(CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM])
{
	CrossGuildBattleParam &param = m_cross_guildbattle_param;
	param.reward_calc_time = static_cast<int>(EngineAdapter::Instance().Time());

	UNSTD_STATIC_CHECK(sizeof(cross_guildbattle_list[0]) * CROSS_GUILDBATTLE_MAX_SCENE_NUM == sizeof(param.cross_guildbattle_list));
	memcpy(param.cross_guildbattle_list, cross_guildbattle_list, sizeof(param.cross_guildbattle_list));
}

void WorldStatus::SetCrossGuildBattleTuanzhangInfo(CrossGuildBattleTuanzhangInfo cross_guildbattle_tuanzhang_info_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM])
{
	CrossGuildBattleParam &param = m_cross_guildbattle_param;

	UNSTD_STATIC_CHECK(sizeof(cross_guildbattle_tuanzhang_info_list[0]) * CROSS_GUILDBATTLE_MAX_SCENE_NUM == sizeof(param.info_list));
	memcpy(param.info_list, cross_guildbattle_tuanzhang_info_list, sizeof(param.info_list));
}

void WorldStatus::SetCrossMiningTopRankUid(Int32 rank, Int32 uid)
{
	if (rank <= 0 || rank > CROSS_MINING_TOP_RANK_COUNT_MAX) return;

	Int32 old_uid = m_common_data.cross_mining_top_rank_uid_list[rank - 1];
	m_common_data.cross_mining_top_rank_uid_list[rank - 1] = uid;

	Role *old_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_uid));
	if (old_role != nullptr)
	{
		this->SynOtherTitleInfo(old_role, SYNC_REASON_ACTIVITY);
	}

	Role *new_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(uid));
	if (new_role != nullptr)
	{
		this->SynOtherTitleInfo(new_role, SYNC_REASON_ACTIVITY);
	}
}

const short WorldStatus::GetChannelVipLevelLimit(short channel_type)
{
	if (channel_type < OPENLEVEL_LIMIT_TYPE_WORLD || channel_type >= OPENLEVEL_LIMIT_TYPE_MAX) return 0;

	return m_common_data.channel_vip_level_limit_list[channel_type];
}

bool WorldStatus::GetChannelVipLevelLimit(short *vip_level_list, int list_len)
{
	if (nullptr == vip_level_list) return false;

	for (int i = 0; i < OPENLEVEL_LIMIT_TYPE_MAX && i < list_len; ++i)
	{
		vip_level_list[i] = m_common_data.channel_vip_level_limit_list[i];
	}

	return true;
}

bool WorldStatus::CmdSetChannelVipLevelLimit(short channel_type, short vip_level)
{
	if (channel_type >= OPENLEVEL_LIMIT_TYPE_WORLD && channel_type < OPENLEVEL_LIMIT_TYPE_MAX)
	{
		m_common_data.channel_vip_level_limit_list[channel_type] = vip_level;
	}
	else
	{
		for (int i = 0; i < OPENLEVEL_LIMIT_TYPE_MAX; ++i)
		{
			m_common_data.channel_vip_level_limit_list[i] = vip_level;
		}
	}

	return true;
}

int WorldStatus::GetFirst3StarPassTuituUid(int chapter)
{
	if (chapter >= 0 && chapter < FAMOUS_MAN_PASS_TUITU_FB_CHAP_NUM)
	{
		return m_common_data.first_3_star_pass_tuitu_uid[chapter];
	}

	return 0;
}

void WorldStatus::SetFirst3StarPassTuituUid(int chapter, int uid)
{
	if (chapter >= 0 && chapter < FAMOUS_MAN_PASS_TUITU_FB_CHAP_NUM)
	{
		m_common_data.first_3_star_pass_tuitu_uid[chapter] = uid;
	}

}

int WorldStatus::GetFirst3StarPassSuoyaotaUid(int chapter)
{
	if (chapter >= 0 && chapter < FAMOUS_MAN_PASS_SUOYAOTA_FB_CHAP_NUM)
	{
		return m_common_data.first_3_star_pass_suoyaota_uid[chapter];
	}

	return 0;
}

void WorldStatus::SetFirst3StarPassSuoyaotaUid(int chapter, int uid)
{
	if (chapter >= 0 && chapter < FAMOUS_MAN_PASS_SUOYAOTA_FB_CHAP_NUM)
	{
		m_common_data.first_3_star_pass_suoyaota_uid[chapter] = uid;
	}

}

void WorldStatus::ChangeYizhanDaodiRankUser(int rank, int old_userid, int new_userid)
{
	if (old_userid != new_userid)
	{
		Role *old_user = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_userid));
		if (NULL != old_user)
		{
			this->SynActivityTitleInfo(old_user, SYNC_REASON_ACTIVITY);
		}

		Role *new_user = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(new_userid));
		if (NULL != new_user)
		{
			this->SynActivityTitleInfo(new_user, SYNC_REASON_ACTIVITY);
		}
	}
}

void WorldStatus::SetCrossFishingTopRankUid(Int32 rank, Int32 uid)
{
	if (rank <= 0 || rank > CROSS_FISHING_TOP_RANK_COUNT_MAX) return;

	Int32 old_uid = m_common_data.cross_fishing_top_rank_uid_list[rank - 1];
	m_common_data.cross_fishing_top_rank_uid_list[rank - 1] = uid;

	Role *old_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(old_uid));
	if (old_role != nullptr)
	{
		this->SynOtherTitleInfo(old_role, SYNC_REASON_ACTIVITY);
	}

	Role *new_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(uid));
	if (new_role != nullptr)
	{
		this->SynOtherTitleInfo(new_role, SYNC_REASON_ACTIVITY);
	}
}

void WorldStatus::OnCrossSyncWorldStatusInfo(crossgameprotocal::CrossGameWorldStatusInfo *cgwsi)
{
	for (int i = 0; i < cgwsi->count && i < crossgameprotocal::CrossGameWorldStatusInfo::MAX_SERVER_ID_NUM; ++i)
	{
		long long key = ConvertParamToLongLong(cgwsi->world_status_list[i].plat_type, cgwsi->world_status_list[i].server_id);

		if (m_other_server_worldstatus_info_map.end() == m_other_server_worldstatus_info_map.find(key))
		{
			OtherServerWorldStatusInfo world_status;

			world_status.plat_id = cgwsi->world_status_list[i].plat_type;
			world_status.server_id = cgwsi->world_status_list[i].server_id;
			world_status.opengame_day = cgwsi->world_status_list[i].opengame_day;

			m_other_server_worldstatus_info_map.emplace(key, world_status);
		}

		if (cgwsi->world_status_list[i].opengame_day > m_hidden_server_opengame_day)
		{
			m_hidden_server_opengame_day = cgwsi->world_status_list[i].opengame_day;
		}
	}
}
