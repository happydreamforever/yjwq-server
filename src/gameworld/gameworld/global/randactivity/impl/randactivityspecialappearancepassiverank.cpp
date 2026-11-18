#include "randactivityspecialappearancepassiverank.hpp"
#include "obj/character/role.h"
#include "servercommon/struct/itemlistparam.h"
#include "item/itempool.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "servercommon/string/gameworldstr.h"
#include "other/route/mailroute.hpp"
#include "servercommon/servercommon.h"
#include "global/usercache/usercache.hpp"

RandActivitySpecialAppearancePassiveRank::RandActivitySpecialAppearancePassiveRank(RandActivityManager *rand_activity_manager)
: RandActivity(rand_activity_manager, RAND_ACTIVITY_TYPE_SPECIAL_APPEARANCE_PASSIVE_RANK)
{
}

RandActivitySpecialAppearancePassiveRank::~RandActivitySpecialAppearancePassiveRank()
{

}

void RandActivitySpecialAppearancePassiveRank::Init(const RandActivityData &data)
{
	RandActivity::Init(data);

	UNSTD_STATIC_CHECK(sizeof(m_param) <= sizeof(data.data));

	m_param = *((ActivityParam *)data.data);
}

void RandActivitySpecialAppearancePassiveRank::GetInitParam(RandActivityData *data)
{
	RandActivity::GetInitParam(data);

	UNSTD_STATIC_CHECK(sizeof(m_param) <= sizeof(data->data));

	*((ActivityParam *)data->data) = m_param;
}

void RandActivitySpecialAppearancePassiveRank::OnSpecialActivityStatusChange(int from_status, int to_status)
{
	RandActivity::OnSpecialActivityStatusChange(from_status, to_status);

	if (ACTIVITY_STATUS_OPEN == to_status)
	{
		m_param.Reset();
	}
	else if (ACTIVITY_STATUS_CLOSE == to_status)
	{
		this->CheckGiveRankReward();
	}
}

void RandActivitySpecialAppearancePassiveRank::UpdateRankUser(Role *role, int change_num)
{
	if (NULL == role)
	{
		return;
	}

	int cur_uid = role->GetUID();

	for (int index = 0; index < m_param.rank_count && index < RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT; ++ index)
	{
		if (m_param.rank_data[index].uid == cur_uid)
		{
			if (change_num > m_param.rank_data[index].change_num)
			{
				m_param.rank_data[index].change_num = change_num;
			}

			return;
		}
	}


	if (m_param.rank_count < RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT)
	{
		// 排行榜还没有满，直接往后插
		m_param.rank_data[m_param.rank_count].uid = cur_uid;
		m_param.rank_data[m_param.rank_count].change_num = change_num;

		++ m_param.rank_count;

		return;
	}

	// 找到已满排行榜里最小变身次数的玩家
	int min_change_num_role_index = 0;
	for (int index = 1; index < m_param.rank_count && index < RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT; ++ index)
	{
		if (m_param.rank_data[index].change_num < m_param.rank_data[min_change_num_role_index].change_num)
		{
			min_change_num_role_index = index;
		}
	}

	if (min_change_num_role_index >= 0 && min_change_num_role_index < RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT)
	{
		if (change_num > m_param.rank_data[min_change_num_role_index].change_num)
		{
			m_param.rank_data[min_change_num_role_index].uid = cur_uid;
			m_param.rank_data[min_change_num_role_index].change_num = change_num;
		}
	}
}

int RandActivitySpecialAppearancePassiveRank::GetRankList(RASpecialAppearacePassivePlayerRankInfo rank_list[RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT])
{
	if (NULL == rank_list)
	{
		return 0;
	}

	for (int i = 0; i < RA_SPECIAL_APPEARANCE_RANK_MAX_COUNT; ++i)
	{
		const RASpecialAppearacePassivePlayerRankData &data = m_param.rank_data[i];
		UserCacheNode *user_cache = UserCacheManager::Instance().GetUserNode(data.uid);
		if (nullptr != user_cache)
		{
			rank_list[i].uid = user_cache->uid;
			rank_list[i].change_num = data.change_num;
			rank_list[i].total_capablity = user_cache->capability;
			rank_list[i].prof = user_cache->prof;
			rank_list[i].sex = user_cache->sex;
			user_cache->GetName(rank_list[i].user_name);
		}
	}

	return m_param.rank_count;
}

int RandActivitySpecialAppearancePassiveRankSortCompare(const void *arg1, const void *arg2)
{
	RASpecialAppearacePassivePlayerRankInfo *s1 = (RASpecialAppearacePassivePlayerRankInfo*)arg1;
	RASpecialAppearacePassivePlayerRankInfo *s2 = (RASpecialAppearacePassivePlayerRankInfo*)arg2;

	if (s1->change_num < s2->change_num)
	{
		return 1;
	}
	else if (s1->change_num > s2->change_num)
	{
		return -1;
	}
	else
	{
		return s2->total_capablity - s1->total_capablity;
	}
}

void RandActivitySpecialAppearancePassiveRank::CheckGiveRankReward()
{
	RASpecialAppearacePassivePlayerRankInfo rank_list[RA_SPECIAL_APPEARANCE_RANK_MAX_COUNT];
	int rank_count = this->GetRankList(rank_list);
	qsort(rank_list, RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT, sizeof(RASpecialAppearacePassivePlayerRankInfo), RandActivitySpecialAppearancePassiveRankSortCompare);

	for (int index = 0; index < rank_count && index < RA_SPECIAL_APPEARANCE_PASSIVE_RANK_MAX_COUNT; ++ index)
	{
		const ItemConfigData *rank_reward = LOGIC_CONFIG->GetRandActivityCfg().GetAppearacePassiveRankReward(index + 1);
		
		if (NULL != rank_reward)
		{
			static MailContentParam contentparam; contentparam.Reset();
			for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
			{
				const ItemBase *item_base = ITEMPOOL->GetItem(rank_reward[i].item_id);
				if (nullptr != item_base)
				{
					contentparam.AddItem(rank_reward[i]);
				}
			}

			const RASpecialAppearacePassivePlayerRankInfo &player = rank_list[index];
			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_appearace_passive_rank_reward_content, index + 1);
			if (length > 0)
			{
				MailRoute::MailToUser(IntToUid(player.uid), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_rand_activity.printf(LL_INFO, "RandActivitySpecialAppearancePassiveRank::CheckGiveRankReward user %d %s, change_num %d, rank %d reward[0] %s, reward[1] %s, reward[2] %s,",
					player.uid, player.user_name, player.change_num, (index + 1), ItemConfigDataLog(&rank_reward[0], NULL),
					ItemConfigDataLog(&rank_reward[1], NULL), ItemConfigDataLog(&rank_reward[2], NULL));
			}
		}
	}
}
