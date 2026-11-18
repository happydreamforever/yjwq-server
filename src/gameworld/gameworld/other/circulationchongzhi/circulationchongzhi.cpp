#include "circulationchongzhi.hpp"
#include "circulationchongzhiconfig.hpp"
#include "protocal/msgactivity.hpp"
#include "obj/character/role.h"
#include "servercommon/commondata.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "gameworld/engineadapter.h"
#include "config/logicconfigmanager.hpp"
#include "item/knapsack.h"
#include "item/itempool.h"
#include "other/route/mailroute.hpp"
#include "servercommon/string/gameworldstr.h"

CirculationChongzhi & CirculationChongzhi::Instance()
{
	static CirculationChongzhi _circulation_chongzhi;
	return _circulation_chongzhi;
}

CirculationChongzhi::CirculationChongzhi()
{
	
}

CirculationChongzhi::~CirculationChongzhi()
{
	
}

void CirculationChongzhi::OnDayChange(Role *role)
{
	//int need_chongzhi = LOGIC_CONFIG->GetCirculationChongzhiConfig().GetOtherCfg().need_chongzhi;
	//if (need_chongzhi <= 0)
	//{
	//	return;
	//}

	//int can_fetch_times = role->GetCommonDataParam()->circulation_chongzhi_cur_chongzhi / need_chongzhi;
	//if (can_fetch_times <= 0)
	//{
	//	return;
	//}

	//const ItemConfigData *item = LOGIC_CONFIG->GetCirculationChongzhiConfig().GetRewardItem(role->GetLevel());
	//if (nullptr == item || item->num <= 0)
	//{
	//	return;
	//}

	//const ItemBase *item_base = ITEMPOOL->GetItem(item->item_id);
	//if (nullptr == item_base || item_base->GetPileLimit() <= 0)
	//{
	//	return;
	//}

	//// 消耗
	//role->GetCommonDataParam()->circulation_chongzhi_cur_chongzhi -= need_chongzhi * can_fetch_times;

	//// 给予
	//static MailContentParam contentparam; contentparam.Reset();

	//int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_circulation_chongzhi_not_ra_reward_content);
	//if (length > 0)
	//{
	//	int pile_limit = item_base->GetPileLimit();
	//	int real_item_count = item->num * can_fetch_times;
	//	int mail_count = real_item_count / (MAX_ATTACHMENT_ITEM_NUM * pile_limit) + 1;

	//	for (int i = 0; i < mail_count; ++i)
	//	{
	//		bool is_send_finish = false;
	//		for (int item_count = 0; item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
	//		{
	//			ItemConfigData put_item(*item);
	//			if (real_item_count > pile_limit)
	//			{
	//				put_item.num = pile_limit;
	//				real_item_count -= pile_limit;

	//				contentparam.AddItem(put_item);
	//			}
	//			else
	//			{
	//				put_item.num = real_item_count;

	//				contentparam.AddItem(put_item);

	//				is_send_finish = true;
	//				break;
	//			}
	//		}

	//		MailRoute::MailToRole(role, SYSTEM_MAIL_REASON_INVALID, contentparam);

	//		contentparam.item_count = 0;
	//		memset(contentparam.item_list, 0, sizeof(contentparam.item_list));

	//		if (is_send_finish)
	//		{
	//			break;
	//		}
	//	}
	//}
}

void CirculationChongzhi::OnRACirculationChongzhiOperaReq(Role *role, int opera_type)
{
	//if (nullptr == role)
	//{
	//	return;
	//}

	//switch (opera_type)
	//{
	//case Protocol::CIRCULATION_CHONGZHI_OPERA_TYPE_QUERY_INFO:
	//{
	//	this->SendCirculationChongzhiInfo(role);
	//}
	//break;

	//case Protocol::CIRCULATION_CHONGZHI_OPEAR_TYPE_FETCH_REWARD:
	//{
	//	this->OnCirculationChongzhiFetchReward(role);
	//}
	//break;
	//}
}

void CirculationChongzhi::OnAddchongzhi(Role *role, int chongzhi_gold)
{
	//if (nullptr == role)
	//{
	//	return;
	//}

	//role->GetCommonDataParam()->circulation_chongzhi_cur_chongzhi += chongzhi_gold;

	//this->SendCirculationChongzhiInfo(role);
}

void CirculationChongzhi::SendCirculationChongzhiInfo(Role *role)
{
	//if (nullptr == role)
	//{
	//	return;
	//}

	//static Protocol::SCCirculationChongzhiInfo cci;

	//cci.total_chongzhi = static_cast<unsigned int>(role->GetRoleActivity()->GetHistoryChongZhi());
	//cci.cur_chongzhi = role->GetCommonDataParam()->circulation_chongzhi_cur_chongzhi;

	//unsigned int send_len = sizeof(cci);
	//EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cci, send_len);
}

void CirculationChongzhi::OnCirculationChongzhiFetchReward(Role *role)
{
	//if (nullptr == role)
	//{
	//	return;
	//}

	//int need_chongzhi = LOGIC_CONFIG->GetCirculationChongzhiConfig().GetOtherCfg().need_chongzhi;
	//if (need_chongzhi <= 0)
	//{
	//	return;
	//}

	//int can_fetch_times = role->GetCommonDataParam()->circulation_chongzhi_cur_chongzhi / need_chongzhi;
	//if (can_fetch_times <= 0)
	//{
	//	return;
	//}

	//const ItemConfigData *item = LOGIC_CONFIG->GetCirculationChongzhiConfig().GetRewardItem(role->GetLevel());
	//if (nullptr == item || item->num <= 0)
	//{
	//	return;
	//}

	//const ItemBase *item_base = ITEMPOOL->GetItem(item->item_id);
	//if (nullptr == item_base)
	//{
	//	return;
	//}

	//if (item->num * can_fetch_times > item_base->GetPileLimit())
	//{
	//	//修正can_fetch_times
	//	can_fetch_times = item_base->GetPileLimit() / item->num;
	//}

	//// 消耗
	//role->GetCommonDataParam()->circulation_chongzhi_cur_chongzhi -= need_chongzhi * can_fetch_times;

	//// 给与
	//ItemConfigData put_item(*item);
	//put_item.num = item->num * can_fetch_times;

	//role->GetKnapsack()->PutOrMail(put_item, PUT_REASON_CIRCULATION_CHONGZHI);

	//this->SendCirculationChongzhiInfo(role);
}