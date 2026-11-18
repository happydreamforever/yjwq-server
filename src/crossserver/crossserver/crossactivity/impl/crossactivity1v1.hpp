#ifndef __CROSS_ACTIVITY_1V1_HPP__
#define __CROSS_ACTIVITY_1V1_HPP__

#include <map>
#include <set>
#include <vector>
#include <algorithm>

#include "engineadapter.h"

#include "servercommon/activitydef.hpp"
#include "servercommon/serverdef.h"
#include "servercommon/crossdef.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "servercommon/internalprotocal/crossglobalprotocal.h"

#include "crossactivity/crossactivity.hpp"

#include "protocal/msgcross.h"

struct CrossActivity1V1UserRank
{
	CrossActivity1V1UserRank() : count(0) {}

	int count;
	CrossActivity1V1RankItem user_rank_list[CROSS_ACTIVITY_1V1_USER_RANK_MAX];

	typedef std::map<long long, int> UserRankIndexMap;
	typedef std::map<long long, int>::iterator UserRankIndexMapIt;
	UserRankIndexMap user_rank_map;

	CrossActivity1V1RankItem * GetUserRankItem(long long uuid)
	{
		UserRankIndexMapIt it = user_rank_map.find(uuid);
		if (it != user_rank_map.end() && it->second >= 0 && it->second < CROSS_ACTIVITY_1V1_USER_RANK_MAX)
		{
			return &user_rank_list[it->second];
		}

		return NULL;
	}

	static int RankInfoSortCmp(const void *v1, const void *v2)
	{
		CrossActivity1V1RankItem *item1 = *((CrossActivity1V1RankItem**)v1);
		CrossActivity1V1RankItem *item2 = *((CrossActivity1V1RankItem**)v2);

		if (NULL == item1 || NULL == item2) return -1;

		if (item2->score == item1->score)
		{
			return item2->max_dur_win_count > item1->max_dur_win_count ? 1 : -1;
		}
		else
		{
			return item2->score > item1->score ? 1 : -1;
		}
	}

	int GetTopRankItem(int max_item_count, CrossActivity1V1RankItem *item_list)
	{
		int temp_list_size = 0;
		static CrossActivity1V1RankItem *temp_list[CROSS_ACTIVITY_1V1_USER_RANK_MAX] = {NULL};
		memset(temp_list, 0, sizeof(temp_list));

		for (int i = 0; i < CROSS_ACTIVITY_1V1_USER_RANK_MAX; i ++)
		{
			if (0 != user_rank_list[i].role_id)
			{
				temp_list[temp_list_size] = &user_rank_list[i];
				++ temp_list_size;
			}	
		}

		qsort(temp_list, temp_list_size, sizeof(temp_list[0]), RankInfoSortCmp);

		int count = 0;
		for (int i = 0; i < temp_list_size && count < max_item_count; ++i)
		{
			if (NULL != temp_list[i])
			{
				item_list[count] = *temp_list[i];
				++ count;
			}
		}

		return count;
	}
};

class CrossActivity1V1 : public CrossActivity
{
public:
	CrossActivity1V1(CrossActivityManager *cross_activity_manager);
	virtual ~CrossActivity1V1();

	void Init();

	virtual void Update(unsigned long interval, time_t now_second);
	virtual void OnDayChange();

	virtual bool CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id = 0);

	virtual void OnCrossUserLogin(CrossUser *cross_user);

	void OnWeekChange();

	void OnMatchQuery(NetID global_netid, const UniqueUserID &unique_user_id);
	void OnQueryWeekRecord(NetID global_netid, const UniqueUserID &unique_user_id);
	void OnGetRankList(NetID global_netid, const UniqueUserID &unique_user_id);

	void OnMatchReq(NetID global_netid, crossgameprotocal::GameCrossActivity1V1MatchReq *gcamr);
	void OnCancelMatchReq(NetID global_netid, crossgameprotocal::GameCrossActivity1V1CancelMatchReq *gcamr);
	void OnFightResult(NetID global_netid, crossgameprotocal::GameCrossCross1V1FightResult *gccfr);

	struct MatchUnit
	{
		MatchUnit() 
		{ 
			uuid = 0; prof = 0; sex = 0; camp = 0; level = 0; score = 0; week_win_count = 0; week_lose_count = 0; 
			day_win_count = 0; day_lose_count = 0; day_match_fail_count = 0; max_dur_win_count = 0; dur_win_count = 0; dur_lose_count = 0;
			left_hp = 0; max_hp = 0; capability = 0; memset(name, 0, sizeof(name)); 
			xiazhu_seq = 0; xiazhu_gold = 0; xiazhu_fetch_reward_flag = 0, match_score = 0;
		}

		long long uuid;
		char prof;
		char sex;
		char camp;
		int level;
		int score;
		short week_win_count;
		short week_lose_count;
		short day_win_count;
		short day_lose_count;
		short day_match_fail_count;
		char dur_win_count;
		char max_dur_win_count;
		char dur_lose_count;
		int left_hp;
		int max_hp;
		int capability;
		GameName name;
		RoleAppearance appearance;

		char xiazhu_seq;
		char xiazhu_fetch_reward_flag;
		short xiazhu_gold;
		int match_score;
	};

private:
	time_t CalcActivityNextOpenTime();
	virtual void OnChangeToNextStatus();

	void DoMatch();

	int GetFightSeq();
	int GetRankInterval();

	void PutMatchToFightUnit(MatchUnit &match_unit, CrossActivity1v1FightUnit &fight_unit, int side);
	void UpdataUserRank(const CrossActivity1V1RankItem &rank_item);

	std::vector<MatchUnit> m_matcher_list;
	std::map<long long, int> m_matcher_list_map;
	std::map<long long, MatchUnit> m_last_fight_matcher_map;
	std::map<long long, CrossActivity1v1FightUnit> m_match_map;

	unsigned int m_next_match_time;
	unsigned int m_next_rank_time;

	int m_fight_seq;

	struct CrossWeekRecord1v1List
	{
		CrossWeekRecord1v1List() { record_count = 0; }

		short win_this_week;
		short lose_this_week;
		int record_count;
		CrossWeekRecord1v1 record_list[CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT];
	};
	std::map<long long, CrossWeekRecord1v1List> m_cross_week_record_1v1_map;

	CrossActivity1V1UserRank m_user_rank;

	std::set<long long> m_join_activity_uuid;
};

#endif // __CROSS_ACTIVITY_1V1_HPP__


