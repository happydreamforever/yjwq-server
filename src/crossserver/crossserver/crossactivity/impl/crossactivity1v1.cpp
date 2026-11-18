#include "crossactivity1v1.hpp"

#include "engineadapter.h"
#include "internalcomm.h"

#include "servercommon/serverconfig/crosscommonconfig.hpp"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"

#include "crossserver.h"
#include "crossserver/crossuser/crossuser.h"
#include "crossserver/crosslog.hpp"

#include "servercommon/noticenum.h"
#include "servercommon/errornum.h"

#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "servercommon/string/crossstr.h"
#include "servercommon/serverconfig/localconfig.hpp"
#include "crossuser/crossusermanager.hpp"

CrossActivity1V1::CrossActivity1V1(CrossActivityManager *cross_activity_manager)
	: CrossActivity(cross_activity_manager, CROSS_ACTIVITY_TYPE_CROSS_1V1), m_next_match_time(0), m_next_rank_time(0), m_fight_seq(0) 
{

}

CrossActivity1V1::~CrossActivity1V1()
{

}

void CrossActivity1V1::Init()
{
	m_status_end_time = this->CalcActivityNextOpenTime();
	m_is_init_finish = true;
}

void CrossActivity1V1::Update(unsigned long interval, time_t now_second)
{
	CrossActivity::Update(interval, now_second);

	if (ACTIVITY_STATUS_OPEN != m_activity_status)
	{
		return;
	}

	if (0 != m_next_match_time && now_second >= m_next_match_time)
	{
		m_next_match_time = (unsigned int)now_second + (CROSS_ACTIVITY_1V1_MATCH_TIME_S + CROSS_ACTIVITY_1V1_BATTLE_TIME_S);

		this->DoMatch();
	}
}

void CrossActivity1V1::OnDayChange()
{

}

bool CrossActivity1V1::CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id)
{
	std::map<long long, CrossActivity1v1FightUnit>::iterator iter = m_match_map.find(UniqueUserIDToLongLong(unique_user_id));
	if (iter != m_match_map.end())
	{
		return true;
	}

	return false;
}

void CrossActivity1V1::OnCrossUserLogin(CrossUser *cross_user)
{
	long long uuid = UniqueUserIDToLongLong(cross_user->GetOriginalUniqueUserID());

	std::map<long long, CrossActivity1v1FightUnit>::iterator iter = m_match_map.find(uuid);
	if (iter != m_match_map.end())
	{
		crossgameprotocal::CrossGame1V1GotoScene cgs;
		cgs.uuid = UniqueUserIDToLongLong(cross_user->GetOriginalUniqueUserID());
		cgs.cross_uid = cross_user->GetCrossUserID();

		std::map<long long, MatchUnit>::iterator it = m_last_fight_matcher_map.find(uuid);
		if (it != m_last_fight_matcher_map.end())
		{
			cgs.left_hp = it->second.left_hp;
			cgs.dur_lose_count = it->second.dur_lose_count;
		}
		else
		{
			cgs.left_hp = 0;
			cgs.dur_lose_count = 0;
		}

		CrossServer::GetInstCrossServer()->SendToHiddenGameWorld((const char*)&cgs, sizeof(cgs));
	}
	else
	{
		crosslog::g_log_cross_activity.printf(LL_INFO, "CrossActivity1V1: Plat_type:%d Role_id:%d frist enter scene can not find fight unit", 
			cross_user->GetOriginalUniqueUserID().plat_type, UidToInt(cross_user->GetOriginalUniqueUserID().user_id));
	}
}

void CrossActivity1V1::OnWeekChange()
{
	CrossServer::GetInstCrossServer()->GetCrossPersonRank()->ClearRank(CROSS_PERSON_RANK_TYPE_1V1);

	static crossgameprotocal::GameCrossSyncCrossPersonRankInfo rank_info;
	for (int i = 0; i < m_user_rank.count && i < CROSS_ACTIVITY_1V1_USER_RANK_MAX; i++)
	{
		CrossActivity1V1RankItem &rank_item = m_user_rank.user_rank_list[i];

		rank_info.plat_type = rank_item.plat_type;
		rank_info.role_id = rank_item.role_id;
		rank_info.exp = 0;
		rank_info.level = rank_item.level;
		F_STRNCPY(rank_info.name, rank_item.name, sizeof(rank_info.name));
		rank_info.sex = rank_item.sex;
		rank_info.prof = rank_item.prof;
		rank_info.camp = 0;

		rank_info.items[0].rank_type = CROSS_PERSON_RANK_TYPE_1V1;
		rank_info.items[0].rank_value = rank_item.score;
		rank_info.items[0].record_index = 0;
		rank_info.items[0].flexible_ll = rank_item.max_dur_win_count;
		rank_info.item_count = 1;
		CrossServer::GetInstCrossServer()->GetCrossPersonRank()->OnRankInfoChange(rank_info);
	}

	m_user_rank.count = 0;
	memset(m_user_rank.user_rank_list, 0, sizeof(m_user_rank.user_rank_list));
	m_user_rank.user_rank_map.clear();
}

void CrossActivity1V1::OnMatchReq(NetID global_netid, crossgameprotocal::GameCrossActivity1V1MatchReq *gcamr)
{
	std::map<long long, int>::iterator iter = m_matcher_list_map.find(gcamr->uuid);
	if (iter != m_matcher_list_map.end())
	{
		return;
	}

	MatchUnit match_unit;
	match_unit.uuid = gcamr->uuid;
	match_unit.prof = gcamr->prof;
	match_unit.sex = gcamr->sex;
	match_unit.camp = gcamr->camp;
	match_unit.level = gcamr->level;
	match_unit.score = gcamr->score;
	match_unit.week_win_count = gcamr->week_win_count;
	match_unit.week_lose_count = gcamr->week_lose_count;
	match_unit.day_win_count = gcamr->day_win_count;
	match_unit.day_lose_count = gcamr->day_lose_count;
	match_unit.day_match_fail_count = gcamr->day_match_fail_count;
	match_unit.dur_win_count = gcamr->dur_win_count;
	match_unit.max_dur_win_count = gcamr->max_dur_win_count;
	match_unit.dur_lose_count = gcamr->dur_lose_count;
	match_unit.left_hp = gcamr->left_hp;
	match_unit.max_hp = gcamr->max_hp;
	match_unit.capability = gcamr->capability;
	match_unit.appearance = gcamr->appearance;
	match_unit.xiazhu_seq = gcamr->xiazhu_seq;
	match_unit.xiazhu_fetch_reward_flag = gcamr->xiazhu_fetch_reward_flag;
	match_unit.xiazhu_gold = gcamr->xiazhu_gold;
	match_unit.match_score = gcamr->match_score;

	SNPRINTF(match_unit.name, sizeof(match_unit.name), "%s", gcamr->name);

	m_matcher_list.push_back(match_unit);
	m_matcher_list_map[match_unit.uuid] = static_cast<int>(m_matcher_list.size()) - 1;

	Protocol::SCCross1v1MatchAck cam;
	cam.result = 1;
	cam.match_end_left_time = m_next_match_time - (unsigned int)(EngineAdapter::Instance().Time());
	CrossServer::GetInstCrossServer()->SendToUser(LongLongToUniqueUserID(gcamr->uuid), (const char*)&cam, sizeof(cam));

	m_join_activity_uuid.insert(gcamr->uuid);
}

void CrossActivity1V1::OnCancelMatchReq(NetID global_netid, crossgameprotocal::GameCrossActivity1V1CancelMatchReq *gcamr)
{
	if (NULL == gcamr) return;

	std::map<long long, int>::iterator iter = m_matcher_list_map.find(gcamr->uuid);
	if (iter == m_matcher_list_map.end())
	{
		return;
	}

	int match_list_size = static_cast<int>(m_matcher_list.size());
	if (match_list_size <= 0 || iter->second < 0 || iter->second >= match_list_size)
	{
		m_matcher_list_map.erase(iter);
		return;
	}

	if (iter->second == (match_list_size - 1))
	{
		m_matcher_list.pop_back();
	}
	else
	{
		m_matcher_list[iter->second] = m_matcher_list[match_list_size - 1];
		long long uuid = m_matcher_list[match_list_size - 1].uuid;
		m_matcher_list_map[uuid] = iter->second;
		m_matcher_list.pop_back();
	}

	m_matcher_list_map.erase(iter);

	Protocol::SCCross1v1MatchResult cmr;
	cmr.result = 2;
	CrossServer::GetInstCrossServer()->SendToUser(LongLongToUniqueUserID(gcamr->uuid), (const char*)&cmr, sizeof(cmr));
}

void CrossActivity1V1::OnMatchQuery(NetID global_netid, const UniqueUserID &unique_user_id)
{
	Protocol::SCCross1v1MatchAck cam;
	cam.result = 0;
	cam.match_end_left_time = 0;

	std::map<long long, int>::iterator iter = m_matcher_list_map.find(UniqueUserIDToLongLong(unique_user_id));
	if (iter != m_matcher_list_map.end())
	{
		cam.result = 1;
		cam.match_end_left_time = m_next_match_time - (unsigned int)(EngineAdapter::Instance().Time());
	}

	CrossServer::GetInstCrossServer()->SendToUser(unique_user_id, (const char*)&cam, sizeof(cam));
}

void CrossActivity1V1::OnQueryWeekRecord(NetID global_netid, const UniqueUserID &unique_user_id)
{
	static Protocol::SCCross1v1WeekRecord cwr;
	cwr.win_this_week = 0;
	cwr.lose_this_week = 0;
	cwr.record_count = 0;

	std::map<long long, CrossWeekRecord1v1List>::iterator iter = m_cross_week_record_1v1_map.find(UniqueUserIDToLongLong(unique_user_id));
	if (iter != m_cross_week_record_1v1_map.end())
	{
		CrossWeekRecord1v1List &record_list = iter->second;

		cwr.win_this_week = record_list.win_this_week;
		cwr.lose_this_week = record_list.lose_this_week;

		for (int i = 0; i < record_list.record_count && cwr.record_count < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT; ++i)
		{
			cwr.record_list[cwr.record_count].result = record_list.record_list[i].result;
			cwr.record_list[cwr.record_count].oppo_plat_type = record_list.record_list[i].oppo_plat_type;
			cwr.record_list[cwr.record_count].oppo_server_id = record_list.record_list[i].oppo_server_id;
			cwr.record_list[cwr.record_count].oppo_role_uid = record_list.record_list[i].oppo_role_uid;
			cwr.record_list[cwr.record_count].oppo_capability = record_list.record_list[i].oppo_capability;
			cwr.record_list[cwr.record_count].add_score = record_list.record_list[i].add_score;
			cwr.record_list[cwr.record_count].add_honor = record_list.record_list[i].add_honor;
			F_STRNCPY(cwr.record_list[cwr.record_count].oppo_name, record_list.record_list[i].oppo_name, sizeof(cwr.record_list[cwr.record_count].oppo_name));

			++ cwr.record_count;
		}
	}

	CrossServer::GetInstCrossServer()->SendToUser(unique_user_id, (const char*)&cwr, sizeof(cwr));
}

void CrossActivity1V1::OnGetRankList(NetID global_netid, const UniqueUserID &unique_user_id)
{
	static Protocol::SCCross1V1RankList crl;
	crl.count = m_user_rank.count;
	memcpy(crl.rank_list, m_user_rank.user_rank_list, sizeof(crl.rank_list));

	int sendlen = sizeof(crl) - sizeof(crl.rank_list[0]) * (CROSS_ACTIVITY_1V1_USER_RANK_MAX - crl.count);
	CrossServer::GetInstCrossServer()->SendToUser(unique_user_id, (const char*)&crl, sendlen);
}

void CrossActivity1V1::OnFightResult(NetID global_netid, crossgameprotocal::GameCrossCross1V1FightResult *gccfr)
{
	static crossgameprotocal::CrossGameUpdateCrossRecord cgucr;
	cgucr.update_cross_record_type = crossgameprotocal::CrossGameUpdateCrossRecord::UPDATE_CROSS_RECORD_CROSS_1V1;

	std::map<long long, MatchUnit>::iterator it1 = m_last_fight_matcher_map.find(gccfr->uuid1);
	std::map<long long, MatchUnit>::iterator it2 = m_last_fight_matcher_map.find(gccfr->uuid2);

	static Protocol::SCCross1v1FightResult cfr;

	if (it1 != m_last_fight_matcher_map.end() && it2 != m_last_fight_matcher_map.end())
	{
		int reward_honor = 0; int reward_score = 0;
		if (0 != gccfr->user1_is_win)
		{
			int tmp_honor = 0; int tmp_score = 0;
			Cross1V1CommonConfig::Instance().GetWinReward(it1->second.day_win_count + 1, &tmp_score, &tmp_honor);

			reward_honor += tmp_honor;
			reward_score += tmp_score;

			// 连胜积分
			//reward_score += (it1->second.dur_win_count) * Cross1V1CommonConfig::Instance().GetPerDurWinScore();
			reward_score += (std::min)((std::max)(it1->second.dur_win_count - 2, 0), 10) * 10;

			Cross1V1EndDurWinReward reward_cfg;
			if (it2 != m_last_fight_matcher_map.end() && Cross1V1CommonConfig::Instance().GetEndDurWinReward(it2->second.dur_win_count, &reward_cfg))
			{
				reward_honor += reward_cfg.honor;
				// 终结连胜积分
				reward_score += (std::min)((std::max)(it2->second.dur_win_count - 2, 0), 10) * 5;
			}

			{
				// 发传闻
				std::map<long long, MatchUnit>::iterator win_it = it1;
				std::map<long long, MatchUnit>::iterator lose_it = it2;

				int dur_kill_count = win_it->second.dur_win_count + 1;
				int end_dur_kill_count = lose_it->second.dur_win_count;

				if (5 == dur_kill_count || 10 == dur_kill_count || 15 == dur_kill_count || 20 == dur_kill_count || 25 == dur_kill_count || 30 == dur_kill_count)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_1v1_dur_kill_notice, 
						UidToInt(LongLongToUniqueUserID(win_it->second.uuid).user_id), win_it->second.name, win_it->second.camp, dur_kill_count);
					if (length > 0)
					{
						m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
					}
				}

				if (end_dur_kill_count >= 5)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_1v1_end_dur_kill_notice, 
						UidToInt(LongLongToUniqueUserID(win_it->second.uuid).user_id), win_it->second.name, win_it->second.camp, UidToInt(LongLongToUniqueUserID(lose_it->second.uuid).user_id), lose_it->second.name, lose_it->second.camp, end_dur_kill_count);
					if (length > 0)
					{
						m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
					}
				}
			}
		}
		else
		{
			Cross1V1CommonConfig::Instance().GetLoseReward(&reward_score, &reward_honor);
		}

		reward_honor = reward_honor * Cross1V1CommonConfig::Instance().GetXiaZhuRewardHonorTimes(it1->second.xiazhu_seq) / 100;

		int week_win_times = it1->second.week_win_count + (gccfr->user1_is_win ? 1 : 0); 
		int week_lose_times = it1->second.week_lose_count + (gccfr->user1_is_win ? 0 : 1);
		int self_left_hp = gccfr->user1_is_win ? gccfr->winner_left_hp : 0; if (self_left_hp < 0) self_left_hp = 0;
		int oppo_left_hp = gccfr->user2_is_win ? gccfr->winner_left_hp : 0; if (oppo_left_hp < 0) oppo_left_hp = 0;

		{
			cgucr.uid = UidToInt(LongLongToUniqueUserID(gccfr->uuid1).user_id);
			cgucr.record_param_list[0] = it1->second.score + reward_score;
			cgucr.record_param_list[1] = week_win_times;
			cgucr.record_param_list[2] = week_lose_times;
			cgucr.record_param_list[3] = it1->second.day_win_count + (gccfr->user1_is_win ? 1 : 0);
			cgucr.record_param_list[4] = gccfr->user1_is_win ? (it1->second.dur_win_count + 1) : 0;
			cgucr.record_param_list[5] = gccfr->user1_is_win ? 0 : (it1->second.dur_lose_count + 1);
			cgucr.record_param_list[6] = self_left_hp;
			cgucr.record_param_list[7] = reward_honor;
			cgucr.record_param_list[8] = it1->second.capability;
			cgucr.record_param_list[9] = it1->second.day_lose_count + (gccfr->user1_is_win ? 0 : 1);
			cgucr.record_param_list[10] = it1->second.xiazhu_seq;
			cgucr.record_param_list[11] = it1->second.xiazhu_gold;
			cgucr.record_param_list[12] = it1->second.xiazhu_fetch_reward_flag;
			cgucr.record_param_list[13] = it1->second.day_match_fail_count;
			cgucr.appearance = it1->second.appearance;
 
			CrossServer::GetInstCrossServer()->SendToGameWorld(LongLongToUniqueUserID(gccfr->uuid1), (const char *)&cgucr, sizeof(cgucr));
		}
		
		{
			cfr.result = gccfr->user1_is_win ? 1 : 0;
			cfr.this_score = reward_score;
			cfr.this_honor = reward_honor;
			cfr.week_score = it1->second.score + reward_score;
			cfr.week_win_times = week_win_times;
			cfr.week_lose_times = week_lose_times;
			cfr.dur_win_count = gccfr->user1_is_win ? (it1->second.dur_win_count + 1) : 0;
			cfr.max_dur_win_count = it1->second.max_dur_win_count > cfr.dur_win_count ? it1->second.max_dur_win_count : cfr.dur_win_count;
			cfr.oppo_dur_win_count = it2->second.dur_win_count;
			if (it1->second.max_hp > 0)
			{
				cfr.self_hp_per = self_left_hp * 100 / it1->second.max_hp;
			}
			if (it2->second.max_hp > 0)
			{
				cfr.oppo_hp_per = oppo_left_hp * 100 / it2->second.max_hp;
			}
			CrossServer::GetInstCrossServer()->SendToCrossUser(LongLongToUniqueUserID(gccfr->uuid1), (const char*)&cfr, sizeof(cfr));
		}
		
		{
			CrossWeekRecord1v1List &record_list = m_cross_week_record_1v1_map[gccfr->uuid1];

			record_list.win_this_week = week_win_times;
			record_list.lose_this_week = week_lose_times;

			CrossWeekRecord1v1 record;
			record.result = cfr.result;
			record.uuid = gccfr->uuid1;
			record.oppo_plat_type = LongLongToUniqueUserID(gccfr->uuid2).plat_type;
			record.oppo_server_id = LongLongToUniqueUserID(gccfr->uuid2).user_id.db_index;
			record.oppo_role_uid = UidToInt(LongLongToUniqueUserID(gccfr->uuid2).user_id);
			record.add_score = reward_score;
			record.add_honor = reward_honor;
			record.oppo_capability = it2->second.capability;
			F_STRNCPY(record.oppo_name, it2->second.name, sizeof(record.oppo_name));

			if (record_list.record_count >= 0 && record_list.record_count < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT)
			{
				record_list.record_list[record_list.record_count ++] = record;
			}
			else
			{
				for (int i = 1; i < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT; ++i)
				{
					record_list.record_list[i - 1] = record_list.record_list[i];
				}

				record_list.record_list[CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT - 1] = record;
			}
		}

		{
			CrossActivity1V1RankItem rank_item;
			rank_item.plat_type = LongLongToUniqueUserID(gccfr->uuid1).plat_type;
			rank_item.role_id = UidToInt(LongLongToUniqueUserID(gccfr->uuid1).user_id);
			rank_item.oppo_server_id = LongLongToUniqueUserID(gccfr->uuid1).user_id.db_index;
			rank_item.level = it1->second.level;
			rank_item.prof = it1->second.prof;
			rank_item.sex = it1->second.sex;
			rank_item.score = it1->second.score + reward_score;

			int dur_win_count = gccfr->user1_is_win ? (it1->second.dur_win_count + 1) : 0;
			rank_item.max_dur_win_count = it1->second.max_dur_win_count > dur_win_count ? it1->second.max_dur_win_count : dur_win_count;

			if (week_win_times + week_lose_times > 0) rank_item.win_percent = week_win_times * 100 / (week_win_times + week_lose_times);
			rank_item.capability = it1->second.capability;
			rank_item.appearance = it1->second.appearance;
			F_STRNCPY(rank_item.name, it1->second.name, sizeof(rank_item.name));

			this->UpdataUserRank(rank_item);
		}
	}
	
	if (it1 != m_last_fight_matcher_map.end() && it2 != m_last_fight_matcher_map.end())
	{
		int reward_honor = 0; int reward_score = 0;
		if (0 != gccfr->user2_is_win)
		{
			int tmp_honor = 0; int tmp_score = 0;
			Cross1V1CommonConfig::Instance().GetWinReward(it2->second.day_win_count + 1, &tmp_score, &tmp_honor);

			reward_honor += tmp_honor;
			reward_score += tmp_score;

			//reward_score += (it2->second.dur_win_count) * Cross1V1CommonConfig::Instance().GetPerDurWinScore();
			reward_score += (std::min)((std::max)(it2->second.dur_win_count - 2, 0), 10) * 10;

			Cross1V1EndDurWinReward reward_cfg;
			if (it1 != m_last_fight_matcher_map.end() && Cross1V1CommonConfig::Instance().GetEndDurWinReward(it1->second.dur_win_count, &reward_cfg))
			{
				reward_honor += reward_cfg.honor;
				// 终结连胜积分奖励
				reward_score += (std::min)((std::max)(it1->second.dur_win_count - 2, 0), 10) * 5;
			}

			{
				// 发传闻
				std::map<long long, MatchUnit>::iterator win_it = it2;
				std::map<long long, MatchUnit>::iterator lose_it = it1;

				int dur_kill_count = win_it->second.dur_win_count + 1;
				int end_dur_kill_count = lose_it->second.dur_win_count;

				if (5 == dur_kill_count || 10 == dur_kill_count || 15 == dur_kill_count || 20 == dur_kill_count || 25 == dur_kill_count || 30 == dur_kill_count)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_1v1_dur_kill_notice, 
						UidToInt(LongLongToUniqueUserID(win_it->second.uuid).user_id), win_it->second.name, win_it->second.camp, dur_kill_count);
					if (length > 0)
					{
						m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
					}
				}

				if (end_dur_kill_count >= 5)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_1v1_end_dur_kill_notice, 
						UidToInt(LongLongToUniqueUserID(win_it->second.uuid).user_id), win_it->second.name, win_it->second.camp, UidToInt(LongLongToUniqueUserID(lose_it->second.uuid).user_id), lose_it->second.name, lose_it->second.camp, end_dur_kill_count);
					if (length > 0)
					{
						m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
					}
				}
			}
		}
		else
		{
			Cross1V1CommonConfig::Instance().GetLoseReward(&reward_score, &reward_honor);
		}

		reward_honor = reward_honor * Cross1V1CommonConfig::Instance().GetXiaZhuRewardHonorTimes(it2->second.xiazhu_seq) / 100;

		int week_win_times = it2->second.week_win_count + (gccfr->user2_is_win ? 1 : 0); 
		int week_lose_times = it2->second.week_lose_count + (gccfr->user2_is_win ? 0 : 1);
		int self_left_hp = gccfr->user2_is_win ? gccfr->winner_left_hp : 0; if (self_left_hp < 0) self_left_hp = 0;
		int oppo_left_hp = gccfr->user1_is_win ? gccfr->winner_left_hp : 0; if (oppo_left_hp < 0) oppo_left_hp = 0;

		{
			cgucr.uid = UidToInt(LongLongToUniqueUserID(gccfr->uuid2).user_id);
			cgucr.record_param_list[0] = it2->second.score + reward_score;
			cgucr.record_param_list[1] = week_win_times;
			cgucr.record_param_list[2] = week_lose_times;
			cgucr.record_param_list[3] = it2->second.day_win_count + (gccfr->user2_is_win ? 1 : 0);
			cgucr.record_param_list[4] = gccfr->user2_is_win ? (it2->second.dur_win_count + 1) : 0;
			cgucr.record_param_list[5] = gccfr->user2_is_win ? 0 : (it2->second.dur_lose_count + 1);
			cgucr.record_param_list[6] = self_left_hp;
			cgucr.record_param_list[7] = reward_honor;
			cgucr.record_param_list[8] = it2->second.capability;
			cgucr.record_param_list[9] = it2->second.day_lose_count + (gccfr->user2_is_win ? 0 : 1);
			cgucr.record_param_list[10] = it2->second.xiazhu_seq;
			cgucr.record_param_list[11] = it2->second.xiazhu_gold;
			cgucr.record_param_list[12] = it2->second.xiazhu_fetch_reward_flag;
			cgucr.record_param_list[13] = it2->second.day_match_fail_count;
			cgucr.appearance = it2->second.appearance;

			CrossServer::GetInstCrossServer()->SendToGameWorld(LongLongToUniqueUserID(gccfr->uuid2), (const char *)&cgucr, sizeof(cgucr));
		}
		
		{
			cfr.result = gccfr->user2_is_win ? 1 : 0;
			cfr.this_score = reward_score;
			cfr.this_honor = reward_honor;
			cfr.week_score = it2->second.score + reward_score;
			cfr.week_win_times = week_win_times;
			cfr.week_lose_times = week_lose_times;
			cfr.dur_win_count = gccfr->user2_is_win ? (it2->second.dur_win_count + 1) : 0;
			cfr.max_dur_win_count = it2->second.max_dur_win_count > cfr.dur_win_count ? it2->second.max_dur_win_count : cfr.dur_win_count;
			cfr.oppo_dur_win_count = it1->second.dur_win_count;
			if (it2->second.max_hp > 0)
			{
				cfr.self_hp_per = self_left_hp * 100 / it2->second.max_hp;
			}
			if (it1->second.max_hp > 0)
			{
				cfr.oppo_hp_per = oppo_left_hp * 100 / it1->second.max_hp;
			}
			CrossServer::GetInstCrossServer()->SendToCrossUser(LongLongToUniqueUserID(gccfr->uuid2), (const char*)&cfr, sizeof(cfr));
		}
		
		{
			CrossWeekRecord1v1List &record_list = m_cross_week_record_1v1_map[gccfr->uuid2];

			record_list.win_this_week = week_win_times;
			record_list.lose_this_week = week_lose_times;

			CrossWeekRecord1v1 record;
			record.result = cfr.result;
			record.uuid = gccfr->uuid2;
			record.oppo_plat_type = LongLongToUniqueUserID(gccfr->uuid1).plat_type;
			record.oppo_server_id = LongLongToUniqueUserID(gccfr->uuid1).user_id.db_index;
			record.oppo_role_uid = UidToInt(LongLongToUniqueUserID(gccfr->uuid1).user_id);
			record.add_score = reward_score;
			record.add_honor = reward_honor;
			record.oppo_capability = it1->second.capability;
			F_STRNCPY(record.oppo_name, it1->second.name, sizeof(record.oppo_name));

			if (record_list.record_count >= 0 && record_list.record_count < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT)
			{
				record_list.record_list[record_list.record_count ++] = record;
			}
			else
			{
				for (int i = 1; i < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT; ++i)
				{
					record_list.record_list[i - 1] = record_list.record_list[i];
				}

				record_list.record_list[CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT - 1] = record;
			}
		}

		{
			CrossActivity1V1RankItem rank_item;
			rank_item.plat_type = LongLongToUniqueUserID(gccfr->uuid2).plat_type;
			rank_item.role_id = UidToInt(LongLongToUniqueUserID(gccfr->uuid2).user_id);
			rank_item.oppo_server_id = LongLongToUniqueUserID(gccfr->uuid2).user_id.db_index;
			rank_item.level = it2->second.level;
			rank_item.prof = it2->second.prof;
			rank_item.sex = it2->second.sex;
			rank_item.score = it2->second.score + reward_score;

			int dur_win_count = gccfr->user2_is_win ? (it2->second.dur_win_count + 1) : 0;
			rank_item.max_dur_win_count = it2->second.max_dur_win_count > dur_win_count ? it2->second.max_dur_win_count : dur_win_count;

			if (week_win_times + week_lose_times > 0) rank_item.win_percent = week_win_times * 100 / (week_win_times + week_lose_times);
			rank_item.capability = it2->second.capability;
			rank_item.appearance = it2->second.appearance;
			F_STRNCPY(rank_item.name, it2->second.name, sizeof(rank_item.name));

			this->UpdataUserRank(rank_item);
		}
	}

	m_match_map.erase(gccfr->uuid1);
	m_match_map.erase(gccfr->uuid2);
}

time_t CrossActivity1V1::CalcActivityNextOpenTime()
{
	const tm * now_tm = EngineAdapter::Instance().LocalTime();
	int now_day_second = now_tm->tm_hour * 3600 + now_tm->tm_min * 60 + now_tm->tm_sec;

	Cross1V1ActivityTimeCfg *time_cfg = Cross1V1CommonConfig::Instance().GetActivityTimeCfg();
	if (NULL == time_cfg || !time_cfg->is_open) return 0;

	int min_interval = 0;
	for (int i = 0; i < 7; i++)
	{
		int interval = 0;
		int week_day = (now_tm->tm_wday + i) % 7;
		if (0 <= week_day && week_day < CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS)
		{
			if (time_cfg->open_day_list[week_day])
			{
				if (now_tm->tm_wday == week_day)
				{
					if (now_day_second >= time_cfg->open_day_second)
					{
						interval = EngineAdapter::Instance().NextWeekInterval(week_day, 0, 0, 0) + time_cfg->open_day_second;
					}
					else
					{
						interval = time_cfg->open_day_second - now_day_second;
					}
				}
				else
				{
					interval = EngineAdapter::Instance().NextWeekInterval(week_day, 0, 0, 0) + time_cfg->open_day_second;
				}

				if (min_interval <= 0 || interval < min_interval)
				{
					min_interval = interval;
				}
			}
		}
	}

	return EngineAdapter::Instance().Time() + min_interval;
}

void CrossActivity1V1::OnChangeToNextStatus()
{
	if (ACTIVITY_STATUS_CLOSE == m_activity_status)
	{
		int standby_time = Cross1V1CommonConfig::Instance().GetActivityStandbyTime();
		if (standby_time > 0)
		{
			m_activity_status = ACTIVITY_STATUS_STANDY;
			m_status_end_time = EngineAdapter::Instance().Time() + standby_time;
		}
		else
		{
			m_activity_status = ACTIVITY_STATUS_OPEN;
			m_status_end_time = EngineAdapter::Instance().Time() + Cross1V1CommonConfig::Instance().GetActivityOpenTime();
		}
	}
	else if (ACTIVITY_STATUS_STANDY == m_activity_status)
	{
		m_activity_status = ACTIVITY_STATUS_OPEN;

		m_fight_seq = 0;
		m_matcher_list.clear();
		m_matcher_list_map.clear();
		m_next_match_time = (unsigned int)(EngineAdapter::Instance().Time()) + CROSS_ACTIVITY_1V1_MATCH_TIME_S + 10;		// 首次匹配增加10等待更多的玩家
		m_next_rank_time = (unsigned int)(EngineAdapter::Instance().Time()) + this->GetRankInterval();
		
		m_status_end_time = EngineAdapter::Instance().Time() + Cross1V1CommonConfig::Instance().GetActivityOpenTime();
	}
	else
	{
		m_activity_status = ACTIVITY_STATUS_CLOSE;

		m_fight_seq = 0;
		m_matcher_list.clear();
		m_match_map.clear();
		m_matcher_list_map.clear();

		m_status_end_time = this->CalcActivityNextOpenTime();
	}

	if (ACTIVITY_STATUS_OPEN == m_activity_status)
	{
	}
	else if (ACTIVITY_STATUS_CLOSE == m_activity_status)
	{
		const static int TOP_RANK_ITEM_COUNT = 5;
		CrossActivity1V1RankItem rank_item_list[TOP_RANK_ITEM_COUNT];
		int count = m_user_rank.GetTopRankItem(TOP_RANK_ITEM_COUNT, rank_item_list);

		char names[256] = {0}; memset(names, 0, sizeof(names));
		int names_len = 0;

		for (int i = 0; i < count && i < TOP_RANK_ITEM_COUNT; i ++)
		{
			int tmp_len = SNPRINTF(names + names_len, sizeof(names) - names_len, "%s ", rank_item_list[i].name);
			names_len += tmp_len;
		}

		if (names_len > 0)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_1v1_activity_close_notice, names);
			if (length > 0)
			{
				m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
			}
		}

		{
			// 统计数据
			std::map<int, int> plat_join_num;
			for (std::set<long long>::iterator it = m_join_activity_uuid.begin(); m_join_activity_uuid.end() != it; ++ it)
			{
				UniqueUserID uuid = LongLongToUniqueUserID(*it);

				if (plat_join_num.end() == plat_join_num.find(uuid.plat_type))
				{
					plat_join_num[uuid.plat_type] = 1;
				}
				else
				{
					++ plat_join_num[uuid.plat_type];
				}
			}

			for (std::map<int, int>::iterator it = plat_join_num.begin(); plat_join_num.end() != it; ++ it)
			{
				PlatName plat_name;

				LocalConfig::GetPlatName(it->first, plat_name);
				plat_name[sizeof(plat_name) - 1] = '\0';

				crosslog::g_log_cross_activity.printf(LL_INFO, "CrossActivity1V1 Join Number Plat_type:%s, num:%d", plat_name, it->second);
			}

			m_join_activity_uuid.clear();
		}
	}
}

static bool MatchSortFunc(const CrossActivity1V1::MatchUnit &item1, const CrossActivity1V1::MatchUnit &item2)
{
	return item1.match_score > item2.match_score;
}

static void MatchRandFunc(int *rand_list, int rand_size)
{
	if (NULL == rand_list || rand_size <= 0) return;

	for (int i = 0; i < rand_size && i < 32; i++)
	{
		rand_list[i] = i;
	}

	for (int j = rand_size - 1; j > 0; j--) 
	{
		int r = rand() % (j + 1);
		int t = rand_list[j];
		rand_list[j] = rand_list[r];
		rand_list[r] = t;
	}
}

void CrossActivity1V1::DoMatch()
{
	m_match_map.clear();
	m_last_fight_matcher_map.clear();

	static const int MAX_DIVIDE_COUNT = 32;
	static int DIVIDE_COUNT = 6;

	std::sort(m_matcher_list.begin(), m_matcher_list.end(), MatchSortFunc);

	static crossgameprotocal::CrossGameSyncCross1v1MatchInfo match_info;
	match_info.m_next_match_left_time = m_next_match_time - (unsigned int)(EngineAdapter::Instance().Time());
	match_info.unit_count = 0;

	int match_list_size = static_cast<int>(m_matcher_list.size());

	for (int match_list_seek = 0; match_list_seek < match_list_size; match_list_seek += DIVIDE_COUNT)
	{
		int temp_list[MAX_DIVIDE_COUNT] = {0};
		int temp_size = match_list_size - match_list_seek;
		if (temp_size > DIVIDE_COUNT) temp_size = DIVIDE_COUNT;
		MatchRandFunc(temp_list, temp_size);

		for (int i = 0; i < temp_size && i < DIVIDE_COUNT; i += 2)
		{
			CrossActivity1v1FightUnit fight_unit;
			fight_unit.fight_seq = this->GetFightSeq();

			int match_index = match_list_seek + temp_list[i];
			if (match_index >= 0 && match_index < match_list_size)
			{
				this->PutMatchToFightUnit(m_matcher_list[match_index], fight_unit, 1);
				m_last_fight_matcher_map[m_matcher_list[match_index].uuid] = m_matcher_list[match_index];
			}

			if (i + 1 < temp_size)
			{
				int match_index = match_list_seek + temp_list[i + 1];
				if (match_index >= 0 && match_index < match_list_size)
				{
					this->PutMatchToFightUnit(m_matcher_list[match_index], fight_unit, 2);
					m_last_fight_matcher_map[m_matcher_list[match_index].uuid] = m_matcher_list[match_index];
				}
			}

			if (match_info.unit_count < crossgameprotocal::CrossGameSyncCross1v1MatchInfo::MAX_FIGHT_UNIT_COUNT)
			{
				match_info.fight_unit_list[match_info.unit_count ++] = fight_unit;
			}

			if (fight_unit.uuid1 > 0 && fight_unit.uuid2 > 0)
			{
				m_match_map[fight_unit.uuid1] = fight_unit;
				m_match_map[fight_unit.uuid2] = fight_unit;

				unsigned int fight_start_left_time = Cross1V1CommonConfig::Instance().GetFightWaitTime();
				unsigned int fight_end_left_time = CROSS_ACTIVITY_1V1_BATTLE_TIME_S;

				Protocol::SCCross1v1MatchResult cmr;
				cmr.result = 0;
				cmr.fight_start_left_time = fight_start_left_time;
				cmr.side = 1;
				cmr.oppo_plat_type = LongLongToUniqueUserID(fight_unit.uuid2).plat_type;
				cmr.oppo_server_id = LongLongToUniqueUserID(fight_unit.uuid2).user_id.db_index;
				cmr.oppo_role_id = UidToInt(LongLongToUniqueUserID(fight_unit.uuid2).user_id);
				cmr.oppo_prof = fight_unit.prof2;
				cmr.oppo_sex = fight_unit.sex2;
				cmr.oppo_camp = fight_unit.camp2;
				cmr.oppo_level = fight_unit.level2;
				cmr.oppo_capability = fight_unit.capability2;
				cmr.fight_end_left_time = fight_end_left_time;
				SNPRINTF(cmr.oppo_name, sizeof(cmr.oppo_name), "%s", fight_unit.user_name2);
				CrossServer::GetInstCrossServer()->SendToUser(LongLongToUniqueUserID(fight_unit.uuid1), (const char*)&cmr, sizeof(cmr));

				cmr.result = 0;
				cmr.fight_start_left_time = fight_start_left_time;
				cmr.side = 2;
				cmr.oppo_plat_type = LongLongToUniqueUserID(fight_unit.uuid1).plat_type;
				cmr.oppo_server_id = LongLongToUniqueUserID(fight_unit.uuid1).user_id.db_index;
				cmr.oppo_role_id = UidToInt(LongLongToUniqueUserID(fight_unit.uuid1).user_id);
				cmr.oppo_prof = fight_unit.prof1;
				cmr.oppo_sex = fight_unit.sex1;
				cmr.oppo_camp = fight_unit.camp1;
				cmr.oppo_level = fight_unit.level1;
				cmr.oppo_capability = fight_unit.capability1;
				cmr.fight_end_left_time = fight_end_left_time;
				SNPRINTF(cmr.oppo_name, sizeof(cmr.oppo_name), "%s", fight_unit.user_name1);
				CrossServer::GetInstCrossServer()->SendToUser(LongLongToUniqueUserID(fight_unit.uuid2), (const char*)&cmr, sizeof(cmr));
			}
			else
			{
				Protocol::SCCross1v1MatchResult cmr;
				cmr.result = 1;

				long long uuid = 0;
				if (fight_unit.uuid1 > 0 && 0 == fight_unit.uuid2)
				{
					uuid = fight_unit.uuid1;
					CrossServer::GetInstCrossServer()->SendToUser(LongLongToUniqueUserID(fight_unit.uuid1), (const char*)&cmr, sizeof(cmr));
				}
				else if (fight_unit.uuid2 > 0 && 0 == fight_unit.uuid1)
				{
					uuid = fight_unit.uuid2;
					CrossServer::GetInstCrossServer()->SendToUser(LongLongToUniqueUserID(fight_unit.uuid2), (const char*)&cmr, sizeof(cmr));
				}

				if (uuid > 0)
				{
					std::map<long long, MatchUnit>::iterator matcher_map_it = m_last_fight_matcher_map.find(uuid);
					if (matcher_map_it != m_last_fight_matcher_map.end())
					{
						int match_fail_score = 0, match_fail_honor = 0;
						Cross1V1CommonConfig::Instance().GetMatchFailReward(&match_fail_score, &match_fail_honor);

						int reward_honor = match_fail_honor * Cross1V1CommonConfig::Instance().GetXiaZhuRewardHonorTimes(matcher_map_it->second.xiazhu_seq) / 100;

						{
							CrossActivity1V1RankItem rank_item;
							rank_item.plat_type = LongLongToUniqueUserID(uuid).plat_type;
							rank_item.role_id = UidToInt(LongLongToUniqueUserID(uuid).user_id);
							rank_item.oppo_server_id = LongLongToUniqueUserID(uuid).user_id.db_index;
							rank_item.level = matcher_map_it->second.level;
							rank_item.prof = matcher_map_it->second.prof;
							rank_item.sex = matcher_map_it->second.sex;
							rank_item.score = matcher_map_it->second.score + match_fail_score;
							rank_item.max_dur_win_count = matcher_map_it->second.max_dur_win_count;
							if (matcher_map_it->second.week_win_count + matcher_map_it->second.week_lose_count > 0)
							{
								rank_item.win_percent = matcher_map_it->second.week_win_count / (matcher_map_it->second.week_win_count + matcher_map_it->second.week_lose_count);
							}
							else
							{
								rank_item.win_percent = 0;
							}
							rank_item.capability = matcher_map_it->second.capability;
							rank_item.appearance = matcher_map_it->second.appearance;
							F_STRNCPY(rank_item.name, matcher_map_it->second.name, sizeof(rank_item.name));

							this->UpdataUserRank(rank_item);

							static crossgameprotocal::CrossGameUpdateCrossRecord cgucr;
							cgucr.update_cross_record_type = crossgameprotocal::CrossGameUpdateCrossRecord::UPDATE_CROSS_RECORD_CROSS_1V1;
							cgucr.uid = UidToInt(LongLongToUniqueUserID(uuid).user_id);
							cgucr.record_param_list[0] = matcher_map_it->second.score + match_fail_score;
							cgucr.record_param_list[1] = matcher_map_it->second.week_win_count;
							cgucr.record_param_list[2] = matcher_map_it->second.week_lose_count;
							cgucr.record_param_list[3] = matcher_map_it->second.day_win_count;
							cgucr.record_param_list[4] = matcher_map_it->second.dur_win_count;
							cgucr.record_param_list[5] = matcher_map_it->second.dur_lose_count;
							cgucr.record_param_list[6] = matcher_map_it->second.left_hp;
							cgucr.record_param_list[7] = reward_honor;
							cgucr.record_param_list[8] = matcher_map_it->second.capability;
							cgucr.record_param_list[9] = matcher_map_it->second.day_lose_count;
							cgucr.record_param_list[10] = matcher_map_it->second.xiazhu_seq;
							cgucr.record_param_list[11] = matcher_map_it->second.xiazhu_gold;
							cgucr.record_param_list[12] = matcher_map_it->second.xiazhu_fetch_reward_flag;
							cgucr.record_param_list[13] = matcher_map_it->second.day_match_fail_count + 1;
							cgucr.appearance = matcher_map_it->second.appearance;
							CrossServer::GetInstCrossServer()->SendToGameWorld(LongLongToUniqueUserID(uuid), (const char *)&cgucr, sizeof(cgucr));
						}

						{
							CrossWeekRecord1v1List &record_list = m_cross_week_record_1v1_map[uuid];
							record_list.win_this_week = matcher_map_it->second.week_win_count;
							record_list.lose_this_week = matcher_map_it->second.week_lose_count;

							CrossWeekRecord1v1 record;
							record.result = 1;
							record.uuid = uuid;
							record.oppo_plat_type = 0;
							record.oppo_role_uid = 0;
							record.oppo_capability = 0;
							record.add_score = match_fail_score;
							record.add_honor = reward_honor;
							memset(record.oppo_name, 0, sizeof(record.oppo_name));

							if (record_list.record_count >= 0 && record_list.record_count < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT)
							{
								record_list.record_list[record_list.record_count ++] = record;
							}
							else
							{
								for (int i = 1; i < CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT; ++i)
								{
									record_list.record_list[i - 1] = record_list.record_list[i];
								}

								record_list.record_list[CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT - 1] = record;
							}
						}
				}
			}
		}
	}
	}

	int sendlen = sizeof(match_info) - (crossgameprotocal::CrossGameSyncCross1v1MatchInfo::MAX_FIGHT_UNIT_COUNT - match_info.unit_count) * sizeof(match_info.fight_unit_list[0]);
	CrossServer::GetInstCrossServer()->SendToAllGameWorld((const char *)&match_info, sendlen, 0);

	m_matcher_list.clear();
	m_matcher_list_map.clear();
}

int CrossActivity1V1::GetFightSeq()
{
	return ++ m_fight_seq;
}

int CrossActivity1V1::GetRankInterval()
{
	return CROSS_ACTIVITY_1V1_MATCH_TIME_S + CROSS_ACTIVITY_1V1_BATTLE_TIME_S + 1;
}

void CrossActivity1V1::PutMatchToFightUnit(MatchUnit &match_unit, CrossActivity1v1FightUnit &fight_unit, int side)
{
	if (1 == side)
	{
		fight_unit.uuid1 = match_unit.uuid;
		fight_unit.prof1 = match_unit.prof;
		fight_unit.sex1 = match_unit.sex;
		fight_unit.camp1 = match_unit.camp;
		fight_unit.level1 = match_unit.level;
		fight_unit.capability1 = match_unit.capability;
		SNPRINTF(fight_unit.user_name1, sizeof(fight_unit.user_name1), "%s", match_unit.name);
	}
	else
	{
		fight_unit.uuid2 = match_unit.uuid;
		fight_unit.prof2 = match_unit.prof;
		fight_unit.sex2 = match_unit.sex;
		fight_unit.camp2 = match_unit.camp;
		fight_unit.level2 = match_unit.level;
		fight_unit.capability2 = match_unit.capability;
		SNPRINTF(fight_unit.user_name2, sizeof(fight_unit.user_name2), "%s", match_unit.name);
	}
}

void CrossActivity1V1::UpdataUserRank(const CrossActivity1V1RankItem &rank_item)
{
	if (m_user_rank.count < 0 || m_user_rank.count > CROSS_ACTIVITY_1V1_USER_RANK_MAX) return;

	long long uuid = UniqueUserIDToLongLong(UniqueUserID(rank_item.plat_type, IntToUid(rank_item.role_id)));

	CrossActivity1V1RankItem *user_rank_item = m_user_rank.GetUserRankItem(uuid);
	if (NULL != user_rank_item)
	{
		*user_rank_item = rank_item;
		return;
	}

	if (m_user_rank.count < CROSS_ACTIVITY_1V1_USER_RANK_MAX)
	{
		int index = m_user_rank.count;
		m_user_rank.user_rank_list[index] = rank_item;
		m_user_rank.user_rank_map[uuid] = index;

		++ m_user_rank.count;
	}
	else
	{
		int min_rank_slot = 0;
		for (int i = 0; i < m_user_rank.count; i++)
		{
			if (m_user_rank.user_rank_list[i].score < m_user_rank.user_rank_list[min_rank_slot].score)
			{
				min_rank_slot = i;
			}
			else if (m_user_rank.user_rank_list[i].score == m_user_rank.user_rank_list[min_rank_slot].score && 
				m_user_rank.user_rank_list[i].win_percent < m_user_rank.user_rank_list[min_rank_slot].win_percent)
			{
				min_rank_slot = i;
			}
		}

		if (rank_item.score > m_user_rank.user_rank_list[min_rank_slot].score || 
			(rank_item.score == m_user_rank.user_rank_list[min_rank_slot].score && rank_item.win_percent > m_user_rank.user_rank_list[min_rank_slot].win_percent))
		{
			long long min_rank_uuid = UniqueUserIDToLongLong(UniqueUserID(m_user_rank.user_rank_list[min_rank_slot].plat_type, IntToUid(m_user_rank.user_rank_list[min_rank_slot].role_id)));

			m_user_rank.user_rank_map.erase(min_rank_uuid);
			m_user_rank.user_rank_list[min_rank_slot] = rank_item;
			m_user_rank.user_rank_map[uuid] = min_rank_slot;
		}
	}
}

