#include "lovecontract.hpp"
#include "config/logicconfigmanager.hpp"
#include "other/qingyuan/qingyuanconfig.hpp"
#include "servercommon/errornum.h"
#include "obj/character/role.h"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/usercache/usercache.hpp"
#include "servercommon/noticenum.h"
#include "item/knapsack.h"
#include "gameworld/engineadapter.h"

LoveContract::LoveContract(GlobalRole *g_role) : IGlobalRoleItem(g_role)
{
}

LoveContract::~LoveContract()
{
}

void LoveContract::Init(const LoveContractData &love_contract_attr)
{
	m_love_contract_param = love_contract_attr;
}

void LoveContract::GetAttr(LoveContractData &love_contract_attr)
{
	love_contract_attr = m_love_contract_param;
}

void LoveContract::OnDivorce()
{
	m_love_contract_param.Reset();
	this->OnDataChange();
	this->SendLoveContractInfo();
}

void LoveContract::OnMarry()
{
	this->SendLoveContractInfo();
}

void LoveContract::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid) return;
	Role *role = this->GetRole();
	if (NULL == role) return;

	this->CheckNeedReset();
	this->ChekCanReceiveDayNum(role);
	this->SendLoveContractInfo();
}

void LoveContract::CheckNeedReset(){
	m_love_contract_param.today_remind_times = 0;

	bool is_contract_finish = true;
	for (int i = 0; i < LOVE_CONTRACT_DAY_COUNT; i++)
	{
		if (0 == (m_love_contract_param.love_contract_reward_falg & (1 << i)))
		{
			is_contract_finish = false;
			break;
		}
	}

	// ÁìÍê½±Àø
	if (is_contract_finish)
	{
		m_love_contract_param.love_contract_reward_falg = 0;
		m_love_contract_param.love_contract_start_timestamp = 0;
		m_love_contract_param.can_receive_day_num = -1;
	}
}

void LoveContract::OnRoleLogin(Role *role)
{
	this->ChekCanReceiveDayNum(role);
}

void LoveContract::ChekCanReceiveDayNum(Role *role)
{
	if (NULL == role) return;

	if (EngineAdapter::Instance().DayID() != role->GetLastOnlineDayID())
	{
		if (m_love_contract_param.love_contract_start_timestamp != 0)
		{
			m_love_contract_param.can_receive_day_num ++;
			this->OnDataChange();
		}
	}
}

void LoveContract::BuyLoveContractReq(Role *role, void *msg, int msg_length)
{
	if (NULL == role) return;

	LoveContract * lover_love_contract = GLOBAL_ROLE_MGR.GetLoveContract(role->GetLoverUid());
	if (NULL == lover_love_contract || 0 != lover_love_contract->GetContractStartTimestamp()) return;

	++msg_length;
	if (msg_length >= LOVE_CONTRACT_MAX_MSG_LENGTH)
	{
		role->NoticeNum(errornum::EN_LOVE_CONTRACT_MSG_TOO_LONG);
		return;
	}

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	if (!role->GetKnapsack()->GetMoney()->UseGold(other_cfg.lovecontract_price, "LoveContract"))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_love_contract_param.permission_length = msg_length;
	memset(m_love_contract_param.permission, 0, sizeof(m_love_contract_param.permission));
	F_STRNCPY(m_love_contract_param.permission, (char *)msg + sizeof(Protocol::CSQingyuanBuyLoveContract), msg_length);

	//m_love_contract_param.love_contract_reward_falg = 0;
	//m_love_contract_param.love_contract_start_timestamp = 0;
	//m_love_contract_param.can_receive_day_num = 0;

	lover_love_contract->BuyLoveContract();

	this->SendLoveContractInfo();
	lover_love_contract->SendLoveContractInfo(true);

	lover_love_contract->OnDataChange(); 

	role->NoticeNum(noticenum::NT_BUY_LOVE_CONTRACT_SUCCESS);
}

void LoveContract::BuyLoveContract()
{ 
	m_love_contract_param.love_contract_reward_falg = 0;
	m_love_contract_param.love_contract_start_timestamp_for_title = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_love_contract_param.is_already_get_title = 0;
	m_love_contract_param.love_contract_start_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_love_contract_param.can_receive_day_num = 0;

	for (int i = 0; i < MAX_NOTICE_COUNT; i++)
	{
		m_love_contract_param.love_contract_notice_list[i].Reset();
	}
}

void LoveContract::FetchLoveContractReward(Role *role, int day_num, LoveContractNotice notice)
{
	if (NULL == role) return;

	if (day_num < 0 || day_num >= LOVE_CONTRACT_DAY_COUNT) return;

	if (0 == m_love_contract_param.love_contract_start_timestamp) return;

	if (day_num > m_love_contract_param.can_receive_day_num) return;

	const QingyuanLoveContractReward *reward_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetLoveContractReward(day_num);
	if (NULL == reward_cfg) return;

	if (0 != (m_love_contract_param.love_contract_reward_falg & (1 << day_num))) return;

	role->GetKnapsack()->PutListOrMail(reward_cfg->reward_item_list, PUT_REASON_ITEM_LOVE_CONTRACT_REWARD);

	if (reward_cfg->return_bind_gold > 0)
	{
		role->GetKnapsack()->GetMoney()->AddGoldBind(reward_cfg->return_bind_gold, __FUNCTION__);
	}

	m_love_contract_param.love_contract_reward_falg |= (1 << day_num);

	this->InsertNotice(notice, day_num + 1);

	this->SendLoveContractInfo();
	this->OnDataChange();
}

void LoveContract::OnFetchTitleReward(Role *role)
{
	int cur_open_gameday = GetDayIndex(m_love_contract_param.love_contract_start_timestamp_for_title, static_cast<unsigned int>(EngineAdapter::Instance().Time())) + 1;

	if (0 == m_love_contract_param.love_contract_start_timestamp_for_title || cur_open_gameday < LOVE_CONTRACT_DAY_COUNT)
	{
		role->NoticeNum(errornum::EN_LOVE_CONTRACT_DAY_NOT_ENOUGH);
		return;
	}

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	if (FEMALE == this->GetRole()->GetSex())
	{
		role->GetKnapsack()->PutOrMail(other_cfg.lovecontract_title_girl, PUT_REASON_ITEM_LOVE_CONTRACT_REWARD);
	}
	else
	{
		role->GetKnapsack()->PutOrMail(other_cfg.lovecontract_title_boy, PUT_REASON_ITEM_LOVE_CONTRACT_REWARD);
	}

	m_love_contract_param.love_contract_start_timestamp_for_title = 0;
	m_love_contract_param.is_already_get_title = 1;

	this->SendLoveContractInfo();
	this->OnDataChange();
}

void LoveContract::OnRemindLover(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();

	if(m_love_contract_param.today_remind_times < other_cfg.remind_times)
	{
		++m_love_contract_param.today_remind_times;
		this->SendLoveContractInfo();
		this->OnDataChange();
		role->NoticeNum(noticenum::NT_LOVE_CONTRACT_REMIND_SUCC);
	}
	else
	{
		role->NoticeNum(noticenum::NT_LOVE_CONTRACT_REMIND_LIMIT);
	}
}


void LoveContract::SendLoveContractInfo(bool is_buy_contract)
{	
 	Role *role = this->GetRole();
	if (NULL == role) return;

	static Protocol::SCQingyuanLoveContractInfo pro;
	pro.self_notice_list_count = 0;
	pro.lover_notice_list_count = 0;
	for (int i = 0; i < MAX_NOTICE_COUNT; i++)
	{
		pro.self_notice_list[i].time = 0;
		memset(pro.self_notice_list[i].contract_notice, 0, sizeof(LoveContractNotice));

		pro.lover_notice_list[i].time = 0;
		memset(pro.lover_notice_list[i].contract_notice, 0, sizeof(LoveContractNotice));
	}
	
	pro.can_receive_day_num = m_love_contract_param.can_receive_day_num;
	pro.self_love_contract_reward_flag = m_love_contract_param.love_contract_reward_falg;
	pro.self_avatar = role->GetAvatar();

	pro.is_buy_contract = is_buy_contract ? 1 : 0;
	pro.permission_length = m_love_contract_param.permission_length;
	memset(pro.permission, 0, sizeof(pro.permission));
	F_STRNCPY(pro.permission, m_love_contract_param.permission, m_love_contract_param.permission_length);

	pro.my_love_contract_timestamp = m_love_contract_param.love_contract_start_timestamp;
	memset(pro.lover_permission, 0, sizeof(pro.lover_permission));
	
	this->GetContractNotice(pro.self_notice_list, pro.self_notice_list_count);

	LoveContract * lover_love_contract = GLOBAL_ROLE_MGR.GetLoveContract(role->GetLoverUid());
	if (NULL != lover_love_contract)
	{
		pro.lover_love_contract_timestamp = lover_love_contract->GetContractStartTimestamp();
		lover_love_contract->GetContractNotice(pro.lover_notice_list, pro.lover_notice_list_count);
		pro.lover_permission_length = lover_love_contract->m_love_contract_param.permission_length;
		F_STRNCPY(pro.lover_permission, lover_love_contract->m_love_contract_param.permission, lover_love_contract->m_love_contract_param.permission_length);
	}
	else
	{
		pro.lover_love_contract_timestamp = 0;
		pro.lover_permission_length = 0;
	}

	UserCacheNode *lover = UserCacheManager::Instance().GetUserNode(role->GetLoverUid());
	if (NULL != lover)
	{
		pro.lover_avater = lover->avatar_timestamp;
	}
	else
	{
		pro.lover_avater = -1;
	}
	pro.is_already_get = m_love_contract_param.is_already_get_title;
	pro.today_remind_times = m_love_contract_param.today_remind_times;

	int real_length = sizeof(pro) - sizeof(pro.lover_permission) + pro.lover_permission_length;
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pro, real_length);
}

void LoveContract::GetContractNotice(Protocol::ContractNoticePack (&contract_notice)[MAX_NOTICE_COUNT], int &notice_list_count)
{
	for (int i = 0; i < MAX_NOTICE_COUNT; i++)
	{
		if (0 != m_love_contract_param.love_contract_notice_list[i].time)
		{
			contract_notice[i].time = m_love_contract_param.love_contract_notice_list[i].time;
			F_STRNCPY(contract_notice[i].contract_notice, m_love_contract_param.love_contract_notice_list[i].contract_notice, sizeof(LoveContractNotice));

			notice_list_count ++;
		}
	}
}

void LoveContract::InsertNotice(LoveContractNotice notice, int day_num)
{
	int insert_succ = false;
	for (int i = 0; i < MAX_NOTICE_COUNT; i++)
	{
		for (int j = 0; j < MAX_NOTICE_COUNT; j++)
		{
			if (m_love_contract_param.love_contract_notice_list[i].time > m_love_contract_param.love_contract_notice_list[j].time)
			{
				break;
			}

			if (MAX_NOTICE_COUNT - 1 == j)
			{
				insert_succ = true;
				F_STRNCPY(m_love_contract_param.love_contract_notice_list[i].contract_notice, notice, sizeof(LoveContractNotice))
				m_love_contract_param.love_contract_notice_list[i].time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) - m_love_contract_param.love_contract_start_timestamp;
				break;
			}
		}

		if (insert_succ)
		{
			break;
		}
	}
}