#include "randactivitychongzhirank2.hpp"
#include "obj/character/role.h"
#include "gamelog.h"
#include "global/rank/rankmanager.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "servercommon/string/gameworldstr.h"
#include "other/route/mailroute.hpp"
#include "item/itempool.h"

RandActivityChongzhiRank2::RandActivityChongzhiRank2(RandActivityManager *rand_activity_manager) : RandActivity(rand_activity_manager, RAND_ACTIVITY_TYPE_CHONGZHI_RANK_2)
{

}

RandActivityChongzhiRank2::~RandActivityChongzhiRank2()
{

}

void RandActivityChongzhiRank2::OnSpecialActivityStatusChange(int from_status, int to_status)
{
	RandActivity::OnSpecialActivityStatusChange(from_status, to_status);

	if (ACTIVITY_STATUS_CLOSE == to_status)
	{
		const int GET_MAX_ROLE_NUM = 100;
		PersonRankItem rank_item_list[GET_MAX_ROLE_NUM];
		//UserID user_id_list[GET_MAX_ROLE_NUM];

		int rank_count = RankManager::Instance().GetPersonRank()->GetRankTopItem(PERSON_RANK_TYPE_RA_CHONGZHI_RANK_2, GET_MAX_ROLE_NUM, rank_item_list);
		if (rank_count > 0)
		{
			for (int i = 0; i < rank_count && i < GET_MAX_ROLE_NUM; ++ i)
			{
				if (INVALID_USER_ID != rank_item_list[i].user_id)
				{
					const RandActivityChongzhiRank2Cfg::ConfigItem *item_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetChongzhiRank2RewardCfg(i, static_cast<int>(rank_item_list[i].rank_value));
					if (NULL != item_cfg)
					{
						gamelog::g_log_rand_activity.buff_printf("RoleActivity::OnRaChongzhiRank2 user[%d] rank[%d] item_list[",
							UidToInt(rank_item_list[i].user_id), i);

						static MailContentParam contentparam; contentparam.Reset();

						for (int item_count = 0; item_count < item_cfg->item_count && item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
						{
							const ItemBase *item_base = ITEMPOOL->GetItem(item_cfg->reward_item_list[item_count].item_id);
							if (NULL != item_base && contentparam.item_count < MAX_ATTACHMENT_ITEM_NUM)
							{
								contentparam.item_list[contentparam.item_count].item_id = item_cfg->reward_item_list[item_count].item_id;
								contentparam.item_list[contentparam.item_count].num = item_cfg->reward_item_list[item_count].num;
								contentparam.item_list[contentparam.item_count].is_bind = item_cfg->reward_item_list[item_count].is_bind;
								contentparam.item_list[contentparam.item_count].invalid_time = item_base->CalInvalidTime();
								++contentparam.item_count;

								gamelog::g_log_roleactivity.buff_printf("%s, ", ItemConfigDataLog(&(item_cfg->reward_item_list[item_count]), NULL));
							}
						}

						gamelog::g_log_roleactivity.buff_printf(" ]");
						gamelog::g_log_rand_activity.commit_buff(LL_INFO);

						if (contentparam.item_count > 0)
						{
							int rank_count = LOGIC_CONFIG->GetRandActivityCfg().GetChongzhiRank2CfgCount();
							int length = 0;

							if (rank_count > 0 && i < rank_count - 1 && i != item_cfg->rank)
							{
								length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_chongzhi_rank_reward_content_reserve, 
									static_cast<int>(rank_item_list[i].rank_value), i + 1, item_cfg->rank + 1);
							}
							else
							{
								length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_chongzhi_rank_reward_content, 
									static_cast<int>(rank_item_list[i].rank_value), i + 1);
							}

							if (length > 0)
							{
								MailRoute::MailToUser(rank_item_list[i].user_id, SYSTEM_MAIL_REASON_INVALID, contentparam);
							}
						}
					}
				}
			}
		}

		RankManager::Instance().ClearPersonRankType(PERSON_RANK_TYPE_RA_CHONGZHI_RANK_2);
	}
}


