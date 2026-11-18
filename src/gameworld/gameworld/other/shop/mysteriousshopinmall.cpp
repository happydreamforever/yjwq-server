#include "mysteriousshopinmall.hpp"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "world.h"
#include "servercommon/string/gameworldstr.h"
#include "config/logicconfigmanager.hpp"
#include "other/shop/roleshop.hpp"
#include "item/knapsack.h"
#include "protocal/msgshop.h"

MysteriousShopInMall::MysteriousShopInMall() : m_role(NULL)
{

}

MysteriousShopInMall::~MysteriousShopInMall()
{

}

void MysteriousShopInMall::Init(Role *role, const MysteriousShopInMallParam &param)
{
	m_role = role;
	m_param = param;
}

void MysteriousShopInMall::GetInitParam(MysteriousShopInMallParam *param)
{
	if (NULL != param)
	{
		*param = m_param;
	}
}

void MysteriousShopInMall::Update(unsigned int now_second)
{
	//this->CheckRefreshTime();
}

void MysteriousShopInMall::OnRoleLogin()
{
	//this->CheckRefreshTime();
	//this->SendMoneyShopItemSeq();
}

void MysteriousShopInMall::MysteriousshopinmallOp(int type, int seq)
{
	//switch (type)
	//{
	//case Protocol::MYSTERIOUSSHOP_IN_MALL_OPERATE_TYPE_MONEY:
	//	this->OnBuyMoneyShopItemReq(seq);
	//	break;

	//case Protocol::MYSTERIOUSSHOP_IN_MALL_OPERATE_TYPE_REFRESH:
	//	this->OnRefreshMoneyShopItemReq();
	//	break;

	//case Protocol::MYSTERIOUSSHOP_IN_MALL_OPERATE_REQ:
	//	this->SendMoneyShopItemSeq();
	//	break;
	//}
}

void MysteriousShopInMall::OnBuyMoneyShopItemReq(int seq)
{
	const MysteriousShopInMallOtherCfg *other_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopInMallOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}

	if (seq < 0 || seq >= other_cfg->item_count)
	{
		return;
	}

	const MysteriousShopItem* shop_item_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopItemCfg(m_param.seq_list[seq].seq);
	if (NULL == shop_item_cfg)
	{
		return;
	}

	if (NULL == m_role)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (NULL == knapsack)
	{
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (MysteriousShopInMallItemInfo::HAD_BUY_STATE == m_param.seq_list[seq].state)
	{
		m_role->NoticeNum(errornum::NT_MYSTERIOUS_SHOP_BUY_LIMIT);
		return;
	}

	// 消耗
	{
		static const double rate = 0.0001;
		long long real_price = static_cast<long long>(shop_item_cfg->price * (rate * shop_item_cfg->dicount));
		Money *money = knapsack->GetMoney();
		if (real_price > 0 && !money->GoldMoreThan(real_price))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		if (!knapsack->GetMoney()->UseGold(real_price, "OnMysteriousshopBuy")) return;
	}

	// 给予
	{
		if (!m_role->GetKnapsack()->PutOrMail(shop_item_cfg->item, PUT_REASON_MYSTERIOUSSHOP))
		{
			return;
		}

		if (shop_item_cfg->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_mysteriousshop_buy_good_item,
				m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), shop_item_cfg->dicount / 1000,
				shop_item_cfg->item.item_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
			}
		}

		m_param.seq_list[seq].state = MysteriousShopInMallItemInfo::HAD_BUY_STATE;
	}

	m_role->NoticeNum(noticenum::NT_SHOP_BUY_SUCC);
	this->SendMoneyShopItemSeq();
}

void MysteriousShopInMall::OnRefreshMoneyShopItemReq()
{
	if (NULL == m_role)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (NULL == knapsack)
	{
		return;
	}

	// 消耗
	{
		Money *money = knapsack->GetMoney();
		if (NULL == money)
		{
			return;
		}

		const MysteriousShopInMallOtherCfg *other_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopInMallOtherCfg();
		if (NULL != other_cfg)
		{
			if (other_cfg->consume_diamond > 0 && !money->GoldMoreThan(other_cfg->consume_diamond))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}

		long long consume_gold = other_cfg->consume_diamond;
		if (!knapsack->GetMoney()->UseGold(consume_gold, "OnMysteriousshopBuy")) return;
	}

	// 给予
	m_role->GetRoleShop()->AddChestShopMysteriousShopCredit(1, "Chestshop");
	this->RefreshMoneyShopItem();
}

void MysteriousShopInMall::CheckRefreshTime()
{
	unsigned int current_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (current_time > m_param.next_refresh_item_time)
	{
		const MysteriousShopInMallOtherCfg *other_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopInMallOtherCfg();
		if (NULL != other_cfg)
		{
			unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(EngineAdapter::Instance().Time()));
			unsigned int today_sec = current_time - today_zero_time;
			int refresh_count = 0;
			for (; refresh_count < MAX_REFRESH_COUNT; ++refresh_count)
			{
				if (today_sec < other_cfg->refresh_time[refresh_count])
				{
					break;
				}
			}

			if (refresh_count < MAX_REFRESH_COUNT)
			{
				m_param.next_refresh_item_time = other_cfg->refresh_time[refresh_count] + static_cast<unsigned int>(today_zero_time);
			}
			else
			{
				m_param.next_refresh_item_time = other_cfg->refresh_time[0] + static_cast<unsigned int>(today_zero_time) + 60 * 60 * 24;
			}

			this->RefreshMoneyShopItem();
		}
	}
}

int MysteriousShopInMall::GetIndexBySeq(int seq)
{
	const MysteriousShopInMallOtherCfg *other_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopInMallOtherCfg();
	if (NULL == other_cfg)
	{
		return -1;
	}

	for (int i = 0; i < other_cfg->item_count; i++)
	{
		if (m_param.seq_list[i].seq == seq)
		{
			return i;
		}
	}

	return -1;
}

void MysteriousShopInMall::RefreshMoneyShopItem()
{
	if (NULL == m_role)
	{
		return;
	}

	const MysteriousShopInMallOtherCfg *other_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopInMallOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}

	static int seq_list[MYSTERIOUSSHOP_ITEM_MAX_COUNT];
	memset(seq_list, -1, sizeof(seq_list));

	LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetRandSeqList(m_role, seq_list, other_cfg->item_count);

	for (int i = 0; i < other_cfg->item_count; i++)
	{
		if (seq_list[i] < 0)
		{
			return;
		}
		else
		{
			m_param.seq_list[i].seq = seq_list[i];
		}
		m_param.seq_list[i].state = MysteriousShopInMallItemInfo::HAD_REFRESH_STATE;
	}

	this->SendMoneyShopItemSeq();
}

void MysteriousShopInMall::SendMoneyShopItemSeq()
{
	const MysteriousShopInMallOtherCfg *other_cfg = LOGIC_CONFIG->GetMysteriousShopInMallCfg().GetMysteriousShopInMallOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}

	static Protocol::SCSendMysteriosshopItemInfo shop_seq_info;
	shop_seq_info.next_shop_item_refresh_time = m_param.next_refresh_item_time;
	shop_seq_info.item_count = other_cfg->item_count;
	memcpy(shop_seq_info.item, m_param.seq_list, sizeof(m_param.seq_list[0]) * other_cfg->item_count);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&shop_seq_info, 
		sizeof(shop_seq_info) - sizeof(m_param.seq_list[0]) * (MYSTERIOUSSHOP_ITEM_MAX_COUNT - other_cfg->item_count));
}
