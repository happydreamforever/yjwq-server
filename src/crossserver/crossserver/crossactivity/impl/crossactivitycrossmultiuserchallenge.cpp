#include "crossactivitycrossmultiuserchallenge.hpp"

#include "engineadapter.h"
#include "internalcomm.h"

#include "servercommon/string/crossstr.h"

#include "servercommon/serverconfig/crosscommonconfig.hpp"

#include "crossserver.h"
#include "crossserver/crossuser/crossuser.h"

#include "servercommon/noticenum.h"
#include "servercommon/errornum.h"

#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "servercommon/internalprotocal/ggprotocal.h"

#include "servercommon/serverconfig/crossmultiuserchallengeconfig.hpp"

union LongLongMultiuserChallengeMatchingMapKey
{
	struct
	{
		int inc_num;
		int user_count : 4;
		int score : 28;
	};

	long long val;
};

static long long MultiuserChallengeSideInfoToLongLong(int inc_num, int score, char user_count)
{
	LongLongMultiuserChallengeMatchingMapKey ll;

	ll.inc_num = inc_num;
	ll.score = score;
	ll.user_count = user_count;

	return ll.val;
}

CrossActivityCrossMultiuserChallenge::CrossActivityCrossMultiuserChallenge(CrossActivityManager *cross_activity_manager)
	: CrossActivity(cross_activity_manager, CROSS_ACTIVITY_TYPE_CROSS_MULTIUSER_CHALLENGE), m_inc_num(0), m_last_matching_time(0)
{
	m_match_register.SetCrossMultiuserChallengeActivity(this);
}

CrossActivityCrossMultiuserChallenge::~CrossActivityCrossMultiuserChallenge()
{

}

void CrossActivityCrossMultiuserChallenge::Init()
{
	m_status_end_time = this->CalcActivityNextOpenTime();

	m_is_init_finish = true;
}

void CrossActivityCrossMultiuserChallenge::Update(unsigned long interval, time_t now_second)
{
	if (ACTIVITY_STATUS_OPEN == m_activity_status)
	{
		if (now_second >= m_last_matching_time + CROSS_MULTIUSER_CHALLENGE_MATCHING_INTERVAL)
		{
			this->TeammateMatching(false);		// 先匹配2人队伍的，在匹配单个人的
			this->TeammateMatching(true);
			this->OpponentMatching();

			m_last_matching_time = static_cast<unsigned int>(now_second);
		}
	}

	m_match_register.Update(interval, now_second);

	CrossActivity::Update(interval, now_second);
}

static int RankSortCmp(const void *v1, const void *v2)
{
	CrossMultiuserChallengeUserRankItem *item1 = *((CrossMultiuserChallengeUserRankItem**)v1);
	CrossMultiuserChallengeUserRankItem *item2 = *((CrossMultiuserChallengeUserRankItem**)v2);

	if (NULL == item1 || NULL == item2) return 0;

	if (item2->rank_value == item1->rank_value)
	{
		if (item2->match_total_count == item1->match_total_count)
		{
			return item2->win_percent > item1->win_percent ? 1 : -1;
		}
		else
		{
			return item2->match_total_count > item1->match_total_count ? 1 : -1;
		}
	}

	return item2->rank_value > item1->rank_value ? 1 : -1;
}

void CrossActivityCrossMultiuserChallenge::OnDayChange()
{
	
}

void CrossActivityCrossMultiuserChallenge::OnWeekChange()
{
	static CrossMultiuserChallengeUserRankItem *temp_list[CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX] = {NULL};
	memset(temp_list, 0, sizeof(temp_list));

	int temp_list_size = 0;
	for (int i = 0; i < m_user_rank_list[CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_SCORE].count && i < CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX; i++)
	{
		temp_list[temp_list_size] = &m_user_rank_list[CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_SCORE].user_rank_list[i];
		++ temp_list_size;
	}

	qsort(temp_list, temp_list_size, sizeof(temp_list[0]), RankSortCmp);

	for (int i = 0; i < temp_list_size; i++)
	{
		crossgameprotocal::CrossGameMultiuserChallengeScoreRankReward cgmcsrr;
		cgmcsrr.uid = temp_list[i]->role_id;
		cgmcsrr.rank_pos = i;

		CrossServer::GetInstCrossServer()->SendToGameWorld(UniqueUserID(temp_list[i]->plat_type, IntToUid(temp_list[i]->role_id)), (const char *)&cgmcsrr, sizeof(cgmcsrr));
	}
}

time_t CrossActivityCrossMultiuserChallenge::CalcActivityNextOpenTime()
{
	const tm * now_tm = EngineAdapter::Instance().LocalTime();
	int now_day_second = now_tm->tm_hour * 3600 + now_tm->tm_min * 60 + now_tm->tm_sec;

	CrossMultiUserChallengeActivityTimeCfg *time_cfg = CrossMultiUserChallengeConfig::Instance().GetActivityTimeCfg();
	if (NULL == time_cfg || !time_cfg->is_open) return 0;

	int min_interval = 0;
	for (int i = 0; i < 7; i++)
	{
		int interval = 0;
		int week_day = (now_tm->tm_wday + i) % 7;
		if (0 <= week_day && week_day < CROSS_MULTIUSER_CHALLENGE_MAX_WEEK_DAYS)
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

void CrossActivityCrossMultiuserChallenge::OnChangeToNextStatus()
{
	if (ACTIVITY_STATUS_CLOSE == m_activity_status)
	{
		int standby_time = CrossMultiUserChallengeConfig::Instance().GetActivityStandbyTime();
		if (standby_time > 0)
		{
			m_activity_status = ACTIVITY_STATUS_STANDY;
			m_status_end_time = EngineAdapter::Instance().Time() + standby_time;
		}
		else
		{
			m_activity_status = ACTIVITY_STATUS_OPEN;
			m_status_end_time = EngineAdapter::Instance().Time() + CrossMultiUserChallengeConfig::Instance().GetActivityOpenTime();
			this->OnActivityOpen();
		}
	}
	else if (ACTIVITY_STATUS_STANDY == m_activity_status)
	{
		m_activity_status = ACTIVITY_STATUS_OPEN;
		m_status_end_time = EngineAdapter::Instance().Time() + CrossMultiUserChallengeConfig::Instance().GetActivityOpenTime();
		this->OnActivityOpen();
	}
	else
	{
		m_activity_status = ACTIVITY_STATUS_CLOSE;
		this->OnActivityClose();
		m_status_end_time = this->CalcActivityNextOpenTime();
	}
}

void CrossActivityCrossMultiuserChallenge::OnActivityOpen()
{
	this->ClearAllData();
	int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_multiuser_challenge_open_notice);
	if (length > 0)
	{
		m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
	}
}

void CrossActivityCrossMultiuserChallenge::OnActivityClose()
{
	this->ClearAllData();
}

void CrossActivityCrossMultiuserChallenge::ClearAllData()
{
	int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_multiuser_challenge_close_notice);
	if (length > 0)
	{
		m_cross_activity_manager->GetCrossServer()->SystemMsgToAllGlobalUser(gamestring::GAMESTRING_BUF, length);
	}

	for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end(); ++ it)
	{
		this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL, &it->second);
	}
	m_teammate_matching_map.clear();

	for (UserMatchingMapIt it = m_opponent_matching_map.begin(); it != m_opponent_matching_map.end(); ++ it)
	{
		this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL, &it->second);
	}
	m_opponent_matching_map.clear();

	m_last_matching_time = 0;

	m_user_skill_map.clear();
}

void CrossActivityCrossMultiuserChallenge::OnMatchingReq(NetID global_netid, crossgameprotocal::GameCrossCrossMuliuserChallengeMatchingReq *gccmcmr)
{
	if (gccmcmr->count <= 0 || gccmcmr->count > CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT) return;
	if (ACTIVITY_STATUS_CLOSE == m_activity_status) return;
	
	CrossMultiuserChallengeSideUserList side_user_list;
	for (int i = 0; i < gccmcmr->count && i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT; i++)
	{
		if (gccmcmr->user_info_list[i].uuid <= 0) return;

		side_user_list.user_list[i].unique_user_id = LongLongToUniqueUserID(gccmcmr->user_info_list[i].uuid);
		side_user_list.user_list[i].sex = gccmcmr->user_info_list[i].sex;
		side_user_list.user_list[i].prof = gccmcmr->user_info_list[i].prof;
		side_user_list.user_list[i].camp = gccmcmr->user_info_list[i].camp;
		side_user_list.user_list[i].level = gccmcmr->user_info_list[i].level;
		side_user_list.user_list[i].capability = gccmcmr->user_info_list[i].capability;
		side_user_list.user_list[i].challenge_score = gccmcmr->user_info_list[i].challenge_score;
		side_user_list.user_list[i].challenge_exp = gccmcmr->user_info_list[i].challenge_exp;
		side_user_list.user_list[i].win_percent = gccmcmr->user_info_list[i].win_percent;
		side_user_list.user_list[i].challenge_level = gccmcmr->user_info_list[i].challenge_level;
		side_user_list.user_list[i].match_total_count = gccmcmr->user_info_list[i].match_total_count;
		side_user_list.user_list[i].match_win_count = gccmcmr->user_info_list[i].match_win_count;
		side_user_list.user_list[i].mvp_count = gccmcmr->user_info_list[i].mvp_count;
		F_STRNCPY(side_user_list.user_list[i].user_name, gccmcmr->user_info_list[i].user_name, sizeof(side_user_list.user_list[i].user_name));
	}
	side_user_list.user_count = gccmcmr->count;
	side_user_list.CalcAverageScore();
	side_user_list.CalcAverageCapability();

	for (int i = 0; i < side_user_list.user_count; ++ i)
	{
		if (NULL != m_match_register.GetMatch(side_user_list.user_list[i].unique_user_id))
		{
			static Protocol::SCCrossMultiuserChallengeMatchingState cmcms;
			cmcms.matching_state = CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_FINISH;
			cmcms.user_count = 0;
			CrossServer::GetInstCrossServer()->SendToUser(side_user_list.user_list[i].unique_user_id, (const char*)&cmcms, sizeof(cmcms));

			side_user_list.user_list[i].unique_user_id = INVALID_UNIQUE_USER_ID;
 			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL, &side_user_list);
			return;
		}

		if (this->IsUserInMatching(side_user_list.user_list[i].unique_user_id))
		{
			//CrossServer::GetInstCrossServer()->NoticeNum(global_netid, LongLongToUniqueUserID(gccmcmr->req_uuid).user_id, errornum::EN_MULTIUSER_CHALLENGE_MEMBER_IN_MATCHING);
			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL, &side_user_list);
			return;
		}
	}

	long long map_key = MultiuserChallengeSideInfoToLongLong(++ m_inc_num, side_user_list.average_score, side_user_list.user_count);

	if (side_user_list.user_count < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT)
	{
		for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end(); ++ it)
		{
			if (it->second.is_matched) continue;

			if (it->second.user_count + side_user_list.user_count == CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT && 
				(int)(fabs(static_cast<float>(it->second.average_score - side_user_list.average_score))) <= CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_SCORE)
			{
				it->second.is_matched = true;

				side_user_list.AddUserList(it->second);
				m_opponent_matching_map[map_key] = side_user_list;

				this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_OPPONENT, &side_user_list);

				m_teammate_matching_map.erase(it);
				return;
			}
		}

		m_teammate_matching_map[map_key] = side_user_list;

		this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_TEAMMATE, &side_user_list);
	}
	else
	{
		for (UserMatchingMapIt it = m_opponent_matching_map.begin(); it != m_opponent_matching_map.end(); ++ it)
		{
			if (it->second.is_matched) continue;

			if ((int)(fabs(static_cast<float>(it->second.average_score - side_user_list.average_score))) <= CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_SCORE || 
				(int)(fabs(static_cast<float>(it->second.average_capability - side_user_list.average_capability))) <= CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_CAPABILITY)
			{
				it->second.is_matched = true;

				m_match_register.CreateMatch(&it->second, &side_user_list);

				this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_FINISH, &it->second, &side_user_list);

				m_opponent_matching_map.erase(it);
				return;
			}
		}

		++ side_user_list.matching_count;
		m_opponent_matching_map[map_key] = side_user_list;

		this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_OPPONENT, &side_user_list);
	}
}

void CrossActivityCrossMultiuserChallenge::OnMatchingCancel(NetID global_netid, UniqueUserID unique_user_id)
{
	if (NULL != m_match_register.GetMatch(unique_user_id)) return;

	for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end(); ++ it)
	{
		CrossMultiuserChallengeUser *cancel_user = it->second.GetUser(unique_user_id);
		if (NULL != cancel_user)
		{
			CrossMultiuserChallengeSideUserList cancel_user_list; cancel_user_list.AddUser(*cancel_user);
			it->second.RemoveUser(unique_user_id);

			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_TEAMMATE, &it->second);
			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL, &cancel_user_list);

			if (it->second.user_count <= 0) m_teammate_matching_map.erase(it);

			return;
		}
	}

	for (UserMatchingMapIt it = m_opponent_matching_map.begin(); it != m_opponent_matching_map.end(); ++ it)
	{
		CrossMultiuserChallengeUser *cancel_user = it->second.GetUser(unique_user_id);
		if (NULL != cancel_user)
		{
			CrossMultiuserChallengeSideUserList cancel_user_list; cancel_user_list.AddUser(*cancel_user);
			it->second.RemoveUser(unique_user_id);

			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_TEAMMATE, &it->second);
			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL, &cancel_user_list);

			if (it->second.user_count > 0) m_teammate_matching_map[it->first] = it->second;
			m_opponent_matching_map.erase(it);

			return;
		}
	}

	// 前端要求取消状态，上面都没进去，说明跨服里是没有在匹配，前端本地数据有误，取消他的匹配状态
	crossgameprotocal::CrossGameMultiuserChallengeMatchingStateNotify scmcms;
	scmcms.matching_state = CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_CANCEL;
	scmcms.cross_uid = UidToInt(unique_user_id.user_id);
	CrossServer::GetInstCrossServer()->SendToGameWorld(unique_user_id, (const char *)&scmcms, sizeof(scmcms));
}

bool CrossActivityCrossMultiuserChallenge::IsUserInMatching(const UniqueUserID &unique_user_id)
{
	for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end(); ++ it)
	{
		if (it->second.HasUser(unique_user_id)) return true;
	}

	for (UserMatchingMapIt it = m_opponent_matching_map.begin(); it != m_opponent_matching_map.end(); ++ it)
	{
		if (it->second.HasUser(unique_user_id)) return true;
	}

	return false;
}

void CrossActivityCrossMultiuserChallenge::TeammateMatching(bool is_matching_singel_user)
{
	if (is_matching_singel_user)
	{
		CrossMultiuserChallengeSideUserList side_user_list;
		long long matched_map_key_list[CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT] = {0};
		
		for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end(); ++ it)
		{
			if (it->second.is_matched) continue;

			if (it->second.user_count == 1)
			{
				if (0 <= side_user_list.user_count && side_user_list.user_count < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT)
				{
					matched_map_key_list[side_user_list.user_count] = it->first;
					side_user_list.AddUserList(it->second);

					if (CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT == side_user_list.user_count)
					{
						for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT; i++)
						{
							UserMatchingMapIt matched_map_it = m_teammate_matching_map.find(matched_map_key_list[i]);
							if (matched_map_it != m_teammate_matching_map.end())
							{
								matched_map_it->second.is_matched = true;
							}
						}

						long long map_key = MultiuserChallengeSideInfoToLongLong(++ m_inc_num, side_user_list.average_score, side_user_list.user_count);
						m_opponent_matching_map[map_key] = side_user_list;

						this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_OPPONENT, &side_user_list);

						side_user_list.Reset();
					}
				}
			}
		}
	}
	else
	{
		for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end(); ++ it)
		{
			if (it->second.is_matched) continue;

			UserMatchingMapIt other_it = it; ++ other_it;
			for (; other_it != m_teammate_matching_map.end(); ++ other_it)
			{
				if (other_it->second.is_matched) continue;

				if (it->second.user_count + other_it->second.user_count == CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT)
				{
					it->second.is_matched = true; other_it->second.is_matched = true;

					CrossMultiuserChallengeSideUserList side_user_list;
					side_user_list.AddUserList(it->second); side_user_list.AddUserList(other_it->second);

					long long map_key = MultiuserChallengeSideInfoToLongLong(++ m_inc_num, side_user_list.average_score, side_user_list.user_count);
					m_opponent_matching_map[map_key] = side_user_list;

					this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_OPPONENT, &side_user_list);

					break;
				}
			}
		}
	}

	for (UserMatchingMapIt it = m_teammate_matching_map.begin(); it != m_teammate_matching_map.end();)
	{
		if (it->second.is_matched)
		{
			m_teammate_matching_map.erase(it++);
		}
		else
		{
			++ it;
		}
	}
}

void CrossActivityCrossMultiuserChallenge::OpponentMatching()
{
	for (UserMatchingMapIt it = m_opponent_matching_map.begin(); it != m_opponent_matching_map.end(); ++ it)
	{
		if (it->second.is_matched) continue;

		UserMatchingMapIt other_it = it; ++ other_it;
		for (; other_it != m_opponent_matching_map.end(); ++ other_it)
		{
			if (other_it->second.is_matched) continue;

			if (it->second.matching_count <= 1 && (int)(fabs(static_cast<float>(it->second.average_score - other_it->second.average_score))) > CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_SCORE * 2 && 
				(int)(fabs(static_cast<float>(it->second.average_capability - other_it->second.average_capability))) > CROSS_MULTIUSER_CHALLENGE_MATCHING_DELTA_CAPABILITY * 2)
			{
				continue;
			}

			it->second.is_matched = true; other_it->second.is_matched = true;

			m_match_register.CreateMatch(&it->second, &other_it->second);

			this->SendMatchingStateToUser(CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_FINISH, &it->second, &other_it->second);

			break;
		}

		++ it->second.matching_count;
	}

	for (UserMatchingMapIt it = m_opponent_matching_map.begin(); it != m_opponent_matching_map.end();)
	{
		if (it->second.is_matched)
		{
			m_opponent_matching_map.erase(it++);
		}
		else
		{
			++ it;
		}
	}
}

void CrossActivityCrossMultiuserChallenge::UpdateUserRank(int rank_type, const CrossMultiuserChallengeUserRankItem &rank_item)
{
	if (rank_type <= CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_INVALID || rank_type >= CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MAX) return;
	if (m_user_rank_list[rank_type].count < 0 || m_user_rank_list[rank_type].count > CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX) return;

	UniqueUserID unique_user_id(rank_item.plat_type, IntToUid(rank_item.role_id));

	CrossMultiuserChallengeUserRankItem *user_rank_item = m_user_rank_list[rank_type].GetUserRankItem(unique_user_id);
	if (NULL != user_rank_item)
	{
		*user_rank_item = rank_item;
		return;
	}

	if (m_user_rank_list[rank_type].count < CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX)
	{
		int index = m_user_rank_list[rank_type].count;
		m_user_rank_list[rank_type].user_rank_list[index] = rank_item;
		m_user_rank_list[rank_type].user_rank_map[unique_user_id] = index;

		++ m_user_rank_list[rank_type].count;
	}
	else
	{
		int min_rank_slot = 0;
		for (int i = 0; i < m_user_rank_list[rank_type].count; i++)
		{
			if (m_user_rank_list[rank_type].user_rank_list[i].rank_value < m_user_rank_list[rank_type].user_rank_list[min_rank_slot].rank_value)
			{
				min_rank_slot = i;
			}
		}

		if (rank_item.rank_value > m_user_rank_list[rank_type].user_rank_list[min_rank_slot].rank_value)
		{
			UniqueUserID min_rank_unique_user_id(m_user_rank_list[rank_type].user_rank_list[min_rank_slot].plat_type, IntToUid(m_user_rank_list[rank_type].user_rank_list[min_rank_slot].role_id));

			m_user_rank_list[rank_type].user_rank_map.erase(min_rank_unique_user_id);
			m_user_rank_list[rank_type].user_rank_list[min_rank_slot] = rank_item;
			m_user_rank_list[rank_type].user_rank_map[unique_user_id] = min_rank_slot;
		}
	}
}

void CrossActivityCrossMultiuserChallenge::SendMatchingStateToUser(int matching_state, CrossMultiuserChallengeSideUserList *side_user_list, CrossMultiuserChallengeSideUserList *other_side_user_list)
{
	static Protocol::SCCrossMultiuserChallengeMatchingState cmcms;
	cmcms.matching_state = matching_state;
	cmcms.user_count = 0;

	if (NULL != side_user_list)
	{
		for (int i = 0; i < side_user_list->user_count && cmcms.user_count < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
		{
			cmcms.user_list[cmcms.user_count].plat_type = side_user_list->user_list[i].unique_user_id.plat_type;
			cmcms.user_list[cmcms.user_count].server_id = side_user_list->user_list[i].unique_user_id.user_id.db_index;
			cmcms.user_list[cmcms.user_count].role_id = UidToInt(side_user_list->user_list[i].unique_user_id.user_id);
			cmcms.user_list[cmcms.user_count].reserved = 0;
			cmcms.user_list[cmcms.user_count].sex = side_user_list->user_list[i].sex;
			cmcms.user_list[cmcms.user_count].prof = side_user_list->user_list[i].prof;
			cmcms.user_list[cmcms.user_count].camp = side_user_list->user_list[i].camp;
			cmcms.user_list[cmcms.user_count].level = side_user_list->user_list[i].level;
			cmcms.user_list[cmcms.user_count].challenge_score = side_user_list->user_list[i].challenge_score;
			cmcms.user_list[cmcms.user_count].win_percent = side_user_list->user_list[i].win_percent;
			cmcms.user_list[cmcms.user_count].capability = side_user_list->user_list[i].capability;
			F_STRNCPY(cmcms.user_list[cmcms.user_count].role_name, side_user_list->user_list[i].user_name, sizeof(cmcms.user_list[cmcms.user_count].role_name));

			++ cmcms.user_count;
		}
	}

	if (NULL != other_side_user_list)
	{
		for (int i = 0; i < other_side_user_list->user_count && cmcms.user_count < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
		{
			cmcms.user_list[cmcms.user_count].plat_type = other_side_user_list->user_list[i].unique_user_id.plat_type;
			cmcms.user_list[cmcms.user_count].server_id = other_side_user_list->user_list[i].unique_user_id.user_id.db_index;
			cmcms.user_list[cmcms.user_count].role_id = UidToInt(other_side_user_list->user_list[i].unique_user_id.user_id);
			cmcms.user_list[cmcms.user_count].reserved = 0;
			cmcms.user_list[cmcms.user_count].sex = other_side_user_list->user_list[i].sex;
			cmcms.user_list[cmcms.user_count].prof = other_side_user_list->user_list[i].prof;
			cmcms.user_list[cmcms.user_count].camp = other_side_user_list->user_list[i].camp;
			cmcms.user_list[cmcms.user_count].level = other_side_user_list->user_list[i].level;
			cmcms.user_list[cmcms.user_count].challenge_score = other_side_user_list->user_list[i].challenge_score;
			cmcms.user_list[cmcms.user_count].win_percent = other_side_user_list->user_list[i].win_percent;
			cmcms.user_list[cmcms.user_count].capability = other_side_user_list->user_list[i].capability;
			F_STRNCPY(cmcms.user_list[cmcms.user_count].role_name, other_side_user_list->user_list[i].user_name, sizeof(cmcms.user_list[cmcms.user_count].role_name));

			++ cmcms.user_count;
		}
	}

	crossgameprotocal::CrossGameMultiuserChallengeMatchingStateNotify scmcms;
	scmcms.matching_state = matching_state;

	for (int i = 0; i < cmcms.user_count; i++)
	{
		UniqueUserID unique_user_id = UniqueUserID(cmcms.user_list[i].plat_type, IntToUid(cmcms.user_list[i].role_id));

		scmcms.cross_uid = cmcms.user_list[i].role_id;
		CrossServer::GetInstCrossServer()->SendToUser(unique_user_id, (const char*)&cmcms, sizeof(cmcms));
		CrossServer::GetInstCrossServer()->SendToGameWorld(unique_user_id, (const char *)&scmcms, sizeof(scmcms));
	}
}

void CrossActivityCrossMultiuserChallenge::OnMatchStart(CrossMultiuserChallengeMatchInfo *match_info)
{
	// 匹配完成会有通知 这里并不需要额外通知
}

void CrossActivityCrossMultiuserChallenge::OnMatchTimeoutFinish(CrossMultiuserChallengeMatchInfo *match_info)
{
	m_match_register.RemoveMatch(match_info->key);
	match_info = NULL;
}

void CrossActivityCrossMultiuserChallenge::OnMatchResult(crossgameprotocal::GameCrossCrossMultiuserChallengeMatchResult *gccmcmr)
{
	if (-1 != gccmcmr->win_side && (gccmcmr->win_side < 0 || gccmcmr->win_side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)) return;		// -1 表示平局

	CrossMultiuserChallengeMatchInfo *match_info = m_match_register.GetMatch(gccmcmr->match_key);
	if (NULL == match_info) return;

	match_info->win_side = gccmcmr->win_side;

	{
		static crossgameprotocal::CrossGameUpdateCrossRecord cgucr;
		cgucr.update_cross_record_type = crossgameprotocal::CrossGameUpdateCrossRecord::UPDATE_CROSS_RECORD_CROSS_MULTIUSER_CHALLENGE;

		for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
		{
			UniqueUserID unique_user_id = LongLongToUniqueUserID(gccmcmr->sync_user_info_list[i].uuid);

			{
				cgucr.uid = UidToInt(unique_user_id.user_id);

				UNSTD_STATIC_CHECK(sizeof(cgucr.record_param_list) / sizeof(cgucr.record_param_list[0]) >= 5);
				UNSTD_STATIC_CHECK(CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT > 0);

				cgucr.record_param_list[0] = gccmcmr->sync_user_info_list[i].add_challenge_score;
				cgucr.record_param_list[1] = (i / CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT == gccmcmr->win_side ? 1 : 0);
				cgucr.record_param_list[2] = (gccmcmr->sync_user_info_list[i].is_mvp ? 1 : 0);
				cgucr.record_param_list[3] = gccmcmr->sync_user_info_list[i].add_honor;
				cgucr.record_param_list[4] = match_info->capability_list[i];

				CrossServer::GetInstCrossServer()->SendToGameWorld(unique_user_id, (const char *)&cgucr, sizeof(cgucr));
			}

			{
				CrossMultiuserChallengeUserRankItem rank_item;
				rank_item.plat_type = unique_user_id.plat_type;
				rank_item.server_id = unique_user_id.user_id.db_index;
				rank_item.role_id = cgucr.uid;
				rank_item.level = gccmcmr->sync_user_info_list[i].level;
				rank_item.prof = gccmcmr->sync_user_info_list[i].prof;
				rank_item.sex = gccmcmr->sync_user_info_list[i].sex;
				rank_item.match_total_count = gccmcmr->sync_user_info_list[i].match_total_count;
				rank_item.win_percent = 0;
				rank_item.capability = match_info->capability_list[i];
				if (rank_item.match_total_count > 0)
				{
					rank_item.win_percent = gccmcmr->sync_user_info_list[i].match_win_count * 100 / rank_item.match_total_count;
				}
				F_STRNCPY(rank_item.name, gccmcmr->sync_user_info_list[i].user_name, sizeof(rank_item.name));
				
				for (int rank_type = CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_INVALID + 1; rank_type < CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MAX; rank_type++)
				{
					switch (rank_type)
					{
					case CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_SCORE:
						{
							rank_item.rank_value = gccmcmr->sync_user_info_list[i].challenge_score;
						}
						break;

					case CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MVP:
						{
							rank_item.rank_value = gccmcmr->sync_user_info_list[i].mvp_count;
						}
						break;
					}

					this->UpdateUserRank(rank_type, rank_item);
				}
			}
		}
	}

	{
		m_match_register.RemoveMatch(gccmcmr->match_key);
		match_info = NULL;
	}
}

void CrossActivityCrossMultiuserChallenge::OnGlobalSyncRankList(crossgameprotocal::GlobalCrossMultiuserChallengeRankList *gcmcrl)
{
	for (int i = 0; i < gcmcrl->count && crossgameprotocal::MAX_MULTIUSER_CHALLENGE_RANK_COUNT; i++)
	{
		{
			CrossMultiuserChallengeUserRankItem rank_item;
			rank_item.plat_type = gcmcrl->rank_list[i].plat_type;
			rank_item.role_id = gcmcrl->rank_list[i].role_id;
			F_STRNCPY(rank_item.name, gcmcrl->rank_list[i].name, sizeof(rank_item.name));
			rank_item.level = gcmcrl->rank_list[i].level;
			rank_item.sex = gcmcrl->rank_list[i].sex;
			rank_item.prof = gcmcrl->rank_list[i].prof;
			rank_item.match_total_count = gcmcrl->rank_list[i].match_total_count;
			rank_item.win_percent = gcmcrl->rank_list[i].win_percent;
			rank_item.capability = gcmcrl->rank_list[i].capability;
			rank_item.rank_value = 0;

			for (int rank_type = CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_INVALID + 1; rank_type < CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MAX; rank_type++)
			{
				switch (rank_type)
				{
				case CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_SCORE:
					{
						rank_item.rank_value = gcmcrl->rank_list[i].challenge_score;
					}
					break;

				case CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MVP:
					{
						rank_item.rank_value = gcmcrl->rank_list[i].mvp_count;
					}
					break;
				}

				this->UpdateUserRank(rank_type, rank_item);
			}
		}
	}
}

void CrossActivityCrossMultiuserChallenge::OnGetRankList(NetID global_netid, const UniqueUserID &unique_user_id, int rank_type)
{
	if (rank_type <= CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_INVALID || rank_type >= CROSS_MULTIUSER_CHALLENGE_USER_RANK_TYPE_MAX) return;

	static Protocol::SCMultiuserChallengeRankList mcrl;
	mcrl.rank_type = rank_type;
	mcrl.count = m_user_rank_list[rank_type].count;
	memcpy(mcrl.rank_list, m_user_rank_list[rank_type].user_rank_list, sizeof(mcrl.rank_list));

	int sendlen = sizeof(mcrl) - sizeof(mcrl.rank_list[0]) * (CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX - mcrl.count);
	CrossServer::GetInstCrossServer()->SendToUser(global_netid, unique_user_id.user_id, (const char*)&mcrl, sendlen);
}

void CrossActivityCrossMultiuserChallenge::OnCheckUserHasMatch(NetID global_netid, const UniqueUserID &unique_user_id)
{
	static Protocol::SCMultiuserChallengeHasMatchNotice mchmn;

	if (NULL != m_match_register.GetMatch(unique_user_id))
	{
		mchmn.has_match = 1;
	}
	else
	{
		mchmn.has_match = 0;
	}

	CrossServer::GetInstCrossServer()->SendToUser(global_netid, unique_user_id.user_id, (const char*)&mchmn, sizeof(mchmn));
}

bool CrossActivityCrossMultiuserChallenge::CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id)
{
	CrossMultiuserChallengeMatchInfo *match_info = m_match_register.GetMatch(unique_user_id);
	return (NULL != match_info && CROSS_MULTIUSER_CHALLENGE_MATCH_STATUS_FINISH != match_info->status);
}

void CrossActivityCrossMultiuserChallenge::OnCrossUserLogin(CrossUser *cross_user)
{
	CrossMultiuserChallengeMatchInfo *match_info = m_match_register.GetMatch(cross_user->GetOriginalUniqueUserID());
	if (NULL != match_info)
	{
		int side = match_info->GetSide(cross_user->GetOriginalUniqueUserID());
		if (side >= 0 && side < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)
		{
			crossgameprotocal::CrossGameMultiuserChallengeGotoScene cmcgs;
			cmcgs.cross_uid = cross_user->GetCrossUid();
			cmcgs.fb_key = match_info->key;
			cmcgs.side = side;
			CrossServer::GetInstCrossServer()->SendToHiddenGameWorld((const char *)&cmcgs, sizeof(cmcgs));
		}
	}
}


