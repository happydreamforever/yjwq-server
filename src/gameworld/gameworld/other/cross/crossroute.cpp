#include "crossroute.hpp"

#include "internalcomm.h"

#include "servercommon/serverconfig/crossmultiuserchallengeconfig.hpp"

#include "servercommon/maildef.hpp"
#include "servercommon/string/crossstr.h"
#include "other/route/mailroute.hpp"
#include "gamelog.h"
#include "global/usercache/usercache.hpp"

CrossRoute::CrossRoute()
{

}

CrossRoute::~CrossRoute()
{

}

CrossRoute & CrossRoute::Instance()
{
	static CrossRoute cr;
	return cr;
}

void CrossRoute::OnCrossMultiuserChallengeScoreRankReward(crossgameprotocal::CrossGameMultiuserChallengeScoreRankReward *cgmcsrr)
{
	if (cgmcsrr->uid <= 0) return;

	UserID reward_user_id = IntToUid(cgmcsrr->uid);

	UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(cgmcsrr->uid);
	if (NULL == user_node)
	{
		gamelog::g_log_cross.printf(LL_INFO, "OnCrossMultiuserChallengeScoreRankReward not exist this user: %d", cgmcsrr->uid);
	}
	else
	{
		int reward_honor = 0;

		if (CrossMultiUserChallengeConfig::Instance().GetChallengeScoreRankReward(cgmcsrr->rank_pos, &reward_honor))
		{
			static MailContentParam contentparam; contentparam.Reset();
			contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_CROSS_HONOR] = reward_honor;
			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_cross_multiuser_challenge_score_rank_reward_content, cgmcsrr->rank_pos + 1, reward_honor);
			if (length > 0)
			{
				MailRoute::MailToUser(reward_user_id, SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_cross.printf(LL_INFO, "OnCrossMultiuserChallengeScoreRankReward : user %d %s, rank %d, reward_honor %d",
					user_node->uid, user_node->user_name, cgmcsrr->rank_pos, reward_honor);
			}
		}
	}
	
}

