#include "xianzunka.hpp"
#include "xianzunkaconfig.hpp"
#include "gameworld/obj/character/role.h"
#include "servercommon/errornum.h"
#include "gameworld/engineadapter.h"
#include "protocal/msgxianzunka.h"
#include "gameworld/item/knapsack.h"
#include "gameworld/item/money.h"
#include "gameworld/config/logicconfigmanager.hpp"
#include "gameworld/gamelog.h"
#include "gameworld/other/wing/wingmanager.hpp"
#include "gameworld/other/mount/mountmanager.hpp"

XianZunKa::XianZunKa()
{

}

XianZunKa::~XianZunKa()
{

}

void XianZunKa::InitParam(Role *role, const XianZunKaParam &param)
{
	m_role = role;
	m_param = param;
}

void XianZunKa::GetInitParam(XianZunKaParam *param)
{
	*param = m_param;
}

void XianZunKa::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	m_param.daily_reward_fetch_flag = 0;
}

bool XianZunKa::OnUseXianZunKa(int card_type)
{
	if (card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
	{
		return false;
	}

	if (0 != (m_param.forever_active_flag & (1 << card_type)))
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_HAS_ACTIVE);
		return false;
	}

	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (m_param.temporary_valid_end_timestamp_list[card_type] < now_second)
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_NOT_ACTIVE);
		return false;
	}

	m_param.forever_active_flag |= (1 << card_type);

	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	}

	gamelog::g_log_xianzunka.printf(LL_INFO, "XianZunKa::OnUseXianZunKa User[%d %s] card_type[%d], active_flag[%d]",
		m_role->GetUID(), m_role->GetName(), card_type, m_param.forever_active_flag);

	this->SendAllInfo();

	return true;
}

void XianZunKa::OnBuyXianZunKa(int card_type)
{
	if (card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
	{
		return;
	}

	// ¼ì²éÏûºÄ
	if (0 != (m_param.forever_active_flag & (1 << card_type)))
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_HAS_ACTIVE);
		return;
	}

	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (m_param.temporary_valid_end_timestamp_list[card_type] > now_second)
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_HAS_ACTIVE);
		return;
	}

	int need_grid_count = 0;

	if (0 == (m_param.first_active_reward_flag & (1 << card_type)))
	{
		need_grid_count = 1;
	}

	if (need_grid_count > 0 && !m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_grid_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const XianZunKaBaseConfig *xianzunka_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaBaseCfg(card_type);
	if (nullptr == xianzunka_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(xianzunka_cfg->need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(xianzunka_cfg->need_gold, "XianZunKa::OnBuyXianZunKa"))
	{
		return;
	}

	if (0 == (m_param.first_active_reward_flag & (1 << card_type)))
	{
		m_param.first_active_reward_flag |= (1 << card_type);

		m_role->GetKnapsack()->Put(xianzunka_cfg->first_reward_item, PUT_REASON_XIANZUNKA_FIRST_ACTIVE_REWARD);
	}

	m_param.temporary_valid_end_timestamp_list[card_type] = now_second + xianzunka_cfg->valid_day * SECOND_PER_DAY;

	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOUNT);
	}

	gamelog::g_log_xianzunka.printf(LL_INFO, "XianZunKa::OnBuyXianZunKa User[%d %s] card_type[%d] consume_gold[%d] valid_end_timestamp[%u]",
		m_role->GetUID(), m_role->GetName(), card_type, xianzunka_cfg->need_gold, m_param.temporary_valid_end_timestamp_list[card_type]);

	this->SendAllInfo();
}

void XianZunKa::OnFetchDailyReward(int card_type)
{
	if (card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
	{
		return;
	}

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (m_param.temporary_valid_end_timestamp_list[card_type] < now_sec && (0 == (m_param.forever_active_flag & (1 << card_type))))
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_NOT_ACTIVE);
		return;
	}

	if (0 != (m_param.daily_reward_fetch_flag & (1 << card_type)))
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_DAILY_REWARD_HAS_FETCH);
		return;
	}

	const XianZunKaBaseConfig *xianzunka_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaBaseCfg(card_type);
	if (nullptr == xianzunka_cfg)
	{
		return;
	}

	m_param.daily_reward_fetch_flag |= (1 << card_type);

	m_role->GetKnapsack()->GetMoney()->AddGoldBind(xianzunka_cfg->daily_reward_bind_gold, "XianZunKa::OnFetchDailyReward");

	this->SendAllInfo();

	gamelog::g_log_xianzunka.printf(LL_INFO, "XianZunKa::OnFetchDailyReward User[%d %s] card_type[%d], fetch_flag[%d]",
		m_role->GetUID(), m_role->GetName(), card_type, m_param.daily_reward_fetch_flag);
}

void XianZunKa::OnActiveXianZunKa(int card_type)
{
	if (card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
	{
		return;
	}

	const XianZunKaBaseConfig *xianzun_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaBaseCfg(card_type);
	if (nullptr == xianzun_cfg)
	{
		return;
	}

	if (m_role->GetKnapsack()->Count(xianzun_cfg->active_item_id) <= 0)
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_ACTIVE_ITEM_LACK);
		return;
	}

	if (0 != (m_param.forever_active_flag & (1 << card_type)))
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_HAS_ACTIVE);
		return;
	}

	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (m_param.temporary_valid_end_timestamp_list[card_type] < now_second)
	{
		m_role->NoticeNum(errornum::EN_XIANZUNKA_NOT_ACTIVE);
		return;
	}

	if (!m_role->GetKnapsack()->ConsumeItem(xianzun_cfg->active_item_id, 1, "XianZunKa::OnActiveXianZunKa"))
	{
		return;
	}

	m_param.forever_active_flag |= (1 << card_type);

	gamelog::g_log_xianzunka.printf(LL_INFO, "XianZunKa::OnUseXianZunKa User[%d %s] card_type[%d], active_flag[%d]",
		m_role->GetUID(), m_role->GetName(), card_type, m_param.forever_active_flag);

	this->SendAllInfo();
}

const int XianZunKa::GetAddExpPer()
{
	unsigned int now_second = static_cast<unsigned>(EngineAdapter::Instance().Time());

	int addexp_per = 0;

	for (int i = XIANZUNKA_TYPE_SILVER; i < XIANZUNKA_TYPE_MAX; ++i)
	{
		if (0 == (m_param.forever_active_flag & (1 << i)) && now_second >= m_param.temporary_valid_end_timestamp_list[i])
		{
			continue;
		}

		const XianZunKaAdditionConfig *addition_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaAdditionCfg(i);
		if (nullptr == addition_cfg) continue;

		addexp_per += addition_cfg->add_exp_per;
	}

	return addexp_per;
}

const int XianZunKa::GetAddEquipStrengthSuccRate()
{
	unsigned int now_second = static_cast<unsigned>(EngineAdapter::Instance().Time());

	int strength_succ_rate = 0;

	for (int i = XIANZUNKA_TYPE_SILVER; i < XIANZUNKA_TYPE_MAX; ++i)
	{
		if (0 == (m_param.forever_active_flag & (1 << i)) && now_second >= m_param.temporary_valid_end_timestamp_list[i])
		{
			continue;
		}

		const XianZunKaAdditionConfig *addition_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaAdditionCfg(i);
		if (nullptr != addition_cfg)
		{
			strength_succ_rate += addition_cfg->add_equip_strength_succ_rate;
		}
	}

	return strength_succ_rate / 100;
}

const int XianZunKa::GetAddMountGradeAttrsPer()
{
	unsigned int now_second = static_cast<unsigned>(EngineAdapter::Instance().Time());

	int mount_grade_attrs_per = 0;

	for (int i = XIANZUNKA_TYPE_SILVER; i < XIANZUNKA_TYPE_MAX; ++i)
	{
		if (0 == (m_param.forever_active_flag & (1 << i)) && now_second > m_param.temporary_valid_end_timestamp_list[i])
		{
			continue;
		}

		const XianZunKaAdditionConfig *addition_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaAdditionCfg(i);
		if (nullptr != addition_cfg)
		{
			mount_grade_attrs_per += addition_cfg->add_mount_grade_attrs_per;
		}
	}

	return mount_grade_attrs_per;
}

const int XianZunKa::GetAddWingGradeAttrsPer()
{
	unsigned int now_second = static_cast<unsigned>(EngineAdapter::Instance().Time());

	int wing_grade_attrs_per = 0;

	for (int i = XIANZUNKA_TYPE_SILVER; i < XIANZUNKA_TYPE_MAX; ++i)
	{
		if (0 == (m_param.forever_active_flag & (1 << i)) && now_second > m_param.temporary_valid_end_timestamp_list[i])
		{
			continue;
		}

		const XianZunKaAdditionConfig *addition_cfg = LOGIC_CONFIG->GetXianZunKaConfig().GetXianZunKaAdditionCfg(i);
		if (nullptr != addition_cfg)
		{
			wing_grade_attrs_per += addition_cfg->add_wing_grade_attrs_per;
		}
	}

	return wing_grade_attrs_per;
}

void XianZunKa::SendAllInfo()
{
	Protocol::SCXianZunKaAllInfo xzkai;

	xzkai.forever_active_flag = m_param.forever_active_flag;
	xzkai.first_active_reward_flag = m_param.first_active_reward_flag;
	xzkai.daily_reward_fetch_flag = m_param.daily_reward_fetch_flag;

	UNSTD_STATIC_CHECK(sizeof(xzkai.temporary_valid_end_timestamp_list) == sizeof(m_param.temporary_valid_end_timestamp_list));
	memcpy(xzkai.temporary_valid_end_timestamp_list, m_param.temporary_valid_end_timestamp_list, sizeof(xzkai.temporary_valid_end_timestamp_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&xzkai, sizeof(xzkai));
}