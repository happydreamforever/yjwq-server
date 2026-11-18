#include "impguard.hpp"
#include "impguardconfig.hpp"
#include "protocal/msgimpguard.hpp"

#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "servercommon/errornum.h"
#include "scene/scene.h"
#include "servercommon/noticenum.h"
#include "world.h"
#include "servercommon/string/gameworldstr.h"
#include "gameworld/equipment/equipment.h"
#include "gameworld/item/itempool.h"
#include "gameworld/item/knapsack.h"
#include "protocal/msgrole.h"

ImpGuard::ImpGuard() : m_role(nullptr)
{
}

ImpGuard::~ImpGuard()
{
	if(m_grid_angel_data.param != nullptr)
		delete m_grid_angel_data.param;

	if (m_grid_devil_data.param != nullptr)
		delete m_grid_devil_data.param;
}

void ImpGuard::Init(Role *role, const ImpGuardParam &impguard_param)
{
	m_role = role;
	m_grid_angel_data.Reset();
	m_grid_devil_data.Reset();
	const ImpConfig *imp_cfg = nullptr;
	m_param = impguard_param;

	// 小天使
	imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(IMP_GRUAD_ANGEL_TYPE);
	if (nullptr != imp_cfg && impguard_param.grid_equip_angel)
	{
		m_grid_angel_data.item_id = imp_cfg->item_id;
		m_grid_angel_data.invalid_time = m_param.imp_guard_end_timestamp_angel;
		m_grid_angel_data.param = new EquipmentParam();
	}
	// 小恶魔
	imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(IMP_GUARD_DEVIL_TYPE);
	if (nullptr != imp_cfg && impguard_param.grid_equip_devil)
	{
		m_grid_devil_data.item_id = imp_cfg->item_id;
		m_grid_devil_data.invalid_time = m_param.imp_guard_end_timestamp_devil;
		m_grid_devil_data.param = new EquipmentParam();
	}
}

void ImpGuard::GetOtherInitParam(ImpGuardParam *param)
{
	*param = m_param;
}

void ImpGuard::Update( unsigned int now_second)
{
	// 判断小天使过期时间
	if (!m_grid_angel_data.Invalid() && now_second >= m_grid_angel_data.invalid_time)
	{
		this->TakeOff(IMP_GRUAD_ANGEL_TYPE,true);
	}
	// 判断小恶魔过期时间
	if (!m_grid_devil_data.Invalid() && now_second >= m_grid_devil_data.invalid_time)
	{
		this->TakeOff(IMP_GUARD_DEVIL_TYPE,true);
	}
}

void ImpGuard::ReCalcAttr(CharIntAttrs & base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		const ImpConfig *imp_cfg = nullptr;

		// 小天使
		if (!m_grid_angel_data.Invalid())
		{
			imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(IMP_GRUAD_ANGEL_TYPE);
			if (nullptr != imp_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += imp_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += imp_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += imp_cfg->maxhp;
			}
		}

		// 小恶魔
		if (!m_grid_devil_data.Invalid())
		{
			imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(IMP_GUARD_DEVIL_TYPE);
			if (nullptr != imp_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += imp_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += imp_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += imp_cfg->maxhp;
			}
		}

		m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_IMP_GUARD, m_attrs_add);
	}

	base_add.Add(m_attrs_add.m_attrs);
}

void ImpGuard::OnRoleLogin()
{
	SendImpGuardAllInfo();
}

void ImpGuard::OnAttackCalcHurt(ObjID attacker, int &delta_hp)
{
	if (!m_grid_devil_data.Invalid())
	{
		const ImpConfig *imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(IMP_GUARD_DEVIL_TYPE);
		if (nullptr != imp_cfg)
		{
			if (imp_cfg->per_mianshang > 0 && imp_cfg->per_mianshang < 10000)
			{
				delta_hp = delta_hp - static_cast<int>(imp_cfg->per_mianshang * ROLE_ATTR_PER * delta_hp);
			}
		}
	}
}

void ImpGuard::OnImpGuardOperaReq(int opera_type, int param1, int param2)
{
	if (opera_type < 0 || opera_type >= Protocol::IMP_GUARD_REQ_TYPE_MAX)
	{
		return;
	}

	int result = 0;

	switch (opera_type)
	{
	case Protocol::IMP_GUARD_REQ_TYPE_RENEW_PUTON:
	{
		if ((result = this->RenewImpGuardPutOn(param1)) < 0)
		{
			gamelog::g_log_imp_guard.printf(LL_INFO, "ImpGuard role(%d,%s)"
				"opera_type:%d, param1:%d, param2:%d, Result：%d ;",
				m_role->GetUID(), m_role->GetName(),
				opera_type,param1,param2,result);
		}
	}
	break;

	case Protocol::IMP_GUARD_REQ_TYPE_RENEW_KNAPSACK:
	{
		if ((result = this->RenewImpGuardKnapsack(param1)) < 0)
		{
			gamelog::g_log_imp_guard.printf(LL_INFO, "ImpGuard role(%d,%s)"
				"opera_type:%d, param1:%d, param2:%d, Result：%d ;",
				m_role->GetUID(), m_role->GetName(),
				opera_type, param1, param2,result);
		}
	}
	break;

	case Protocol::IMP_GUARD_REQ_TYPE_TAKEOFF:
	{
		if ((result = this->TakeOff(param1)) < 0)
		{
			gamelog::g_log_imp_guard.printf(LL_INFO, "ImpGuard role(%d,%s)"
				"opera_type:%d, param1:%d, param2:%d, Result：%d ;",
				m_role->GetUID(), m_role->GetName(),
				opera_type, param1, param2,result);
		}
	}
	break;

	case Protocol::IMP_GUARD_REQ_TYPE_ALL_INFO:
	{
		this->SendImpGuardAllInfo();
	}
	break;

	default:
		break;
	}
}

int ImpGuard::PutOn(const ItemDataWrapper & item_wrapper)
{
	// 装备检查
	const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(item_wrapper.item_id);

	if (nullptr == equip || ItemBase::I_TYPE_EQUIPMENT != equip->GetItemType()) return -1;

	if (0 == item_wrapper.has_param) return -2;

	if (equip->GetEquipType() != Equipment::E_TYPE_SPECIAL_IMP_GUARD) return -3;

	EquipmentParam *equip_param = equip->CreateParamFromStruct(&item_wrapper.param_data);
	if (nullptr == equip_param)
	{
		return -4;
	}

	// 获取配置
	const ImpConfig *imp_cfg = nullptr;
	ImpGuardOtherCfg* other_cfg = IMP_GUARD_CFG().GetOtherCfg();
	if (other_cfg == nullptr)
	{
		return -2;
	}

	if (item_wrapper.item_id == other_cfg->free_imp_item_id)
	{
		imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(other_cfg->free_imp_type);
	}
	else
	{
		imp_cfg = IMP_GUARD_CFG().GetImpCfgByItemId(item_wrapper.item_id);
	}

	if (nullptr == imp_cfg)
	{
		return -5; // id不对
	}

	// 选择小天使/小恶魔
	ItemGridData* target_gride = nullptr;
	if (imp_cfg->imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		target_gride = &m_grid_angel_data;
	}
	else if (imp_cfg->imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		target_gride = &m_grid_devil_data;
	}

	if (target_gride == nullptr)
	{
		return -6;	// 类型错误
	}

	// 若部位上有装备，则先脱卸
	if (!target_gride->Invalid())
	{
		int ret = this->TakeOff(imp_cfg->imp_type);
		if (0 != ret)
		{
			return -7;
		}
	}

	// 设置对应虚拟装备栏信息 及 Param数据
	target_gride->item_id = item_wrapper.item_id;
	target_gride->param = equip_param;
	target_gride->num = 1;
	target_gride->invalid_time = item_wrapper.invalid_time;
	target_gride->is_bind = (item_wrapper.is_bind == 1);
	
	if (imp_cfg->imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		m_param.grid_equip_angel = 1;
		m_param.imp_guard_end_timestamp_angel = item_wrapper.invalid_time;
	}
	else if (imp_cfg->imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		m_param.grid_equip_devil = 1;
		m_param.imp_guard_end_timestamp_devil = item_wrapper.invalid_time;
	}

	// 计算属性
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_IMP_GUARD);

	// 通知客户端
	this->SendImpGuardAllInfo();
	return 0;
}

int ImpGuard::RenewImpGuardPutOn(int imp_type)
{
	// 选择小天使/小恶魔
	ItemGridData* target_gride = nullptr;
	if (imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		target_gride = &m_grid_angel_data;
	}
	else if (imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		target_gride = &m_grid_devil_data;
	}

	if (nullptr == target_gride)
	{
		return -1;	// 类型错误
	}

	if (target_gride->Invalid())
	{
		return -2;	// 该部位没有装备
	}

	// 获取配置
	const ImpConfig *imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(imp_type);
	if (nullptr == imp_cfg)
	{
		return -3;
	}

	// 元宝充足判断
	bool is_use_bind_gold = false;

	if (imp_cfg->is_bind_gold > 0)
	{
		is_use_bind_gold = true;
	}

	if (is_use_bind_gold && !m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(imp_cfg->bind_gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return -4;
	}

	
	if (!is_use_bind_gold && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(imp_cfg->gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return -5;
	}

	// 消耗
	if (is_use_bind_gold)
	{
		// 可以消耗绑元，也可以元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(imp_cfg->bind_gold_price, "RenewImpGuardPutOn"))
		{
			m_role->NoticeNum(errornum::EN_BIND_GOLD_NOT_ENOUGH);
			return -6;
		}
	}
	else
	{
		// 只能消耗元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(imp_cfg->gold_price, "RenewImpGuardPutOn"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return -7;
		}
	}

	// 更新对应虚拟装备栏信息 及 Param数据
	target_gride->invalid_time = target_gride->invalid_time + imp_cfg->use_day * SECOND_PER_DAY;

	if (imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		m_param.imp_guard_end_timestamp_angel = target_gride->invalid_time;
	}
	else if (imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		m_param.imp_guard_end_timestamp_devil = target_gride->invalid_time;
	}
	
	// 通知客户端
	m_role->SendOperateResult(Protocol::SCOperateResult::OP_IMP_GUARD_RENEW,1,imp_type);
	this->SendImpGuardAllInfo();
	return 0;
}

int ImpGuard::RenewImpGuardKnapsack(int index)
{
	// 获取背包栏物品
	ItemGridData* item_data = m_role->GetKnapsack()->GetItemGridDataPtr(index);
	if (nullptr == item_data)
	{
		return -1;
	}

	// 获取配置
	const ImpConfig *imp_cfg = nullptr;
	ImpGuardOtherCfg* other_cfg = IMP_GUARD_CFG().GetOtherCfg();
	if (other_cfg == nullptr)
	{
		return -2;
	}
	if (item_data->item_id == other_cfg->free_imp_item_id)
	{
		imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(other_cfg->free_imp_type);
	}
	else
	{
		imp_cfg = IMP_GUARD_CFG().GetImpCfgByItemId(item_data->item_id);
	}
	if (nullptr == imp_cfg)
	{
		return -3;
	}

	// 元宝充足判断
	bool is_use_bind_gold = false;

	if (imp_cfg->is_bind_gold > 0)
	{
		is_use_bind_gold = true;
	}

	if (is_use_bind_gold && !m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(imp_cfg->bind_gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return -4;
	}

	if (!is_use_bind_gold && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(imp_cfg->gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return -5;
	}

	// 元宝消耗
	if (is_use_bind_gold)
	{
		// 可以消耗绑元，也可以元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(imp_cfg->bind_gold_price, "RenewImpGuardKnapsack"))
		{
			m_role->NoticeNum(errornum::EN_BIND_GOLD_NOT_ENOUGH);
			return -6;
		}
	}
	else
	{
		// 只能消耗元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(imp_cfg->gold_price, "RenewImpGuardKnapsack"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return -7;
		}
	}

	// 为物品添加有效时间
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (item_data->invalid_time > now)
	{
		item_data->invalid_time = item_data->invalid_time + imp_cfg->use_day * SECOND_PER_DAY;
	}
	else
	{
		item_data->invalid_time = now + imp_cfg->use_day * SECOND_PER_DAY;
	}
	m_role->GetKnapsack()->SetItemDirty(index, false);
	m_role->GetKnapsack()->SendKnapsackInfoToRole();

	// 通知客户端
	m_role->SendOperateResult(Protocol::SCOperateResult::OP_IMP_GUARD_RENEW, 1, imp_cfg->imp_type);
	this->SendImpGuardAllInfo();

	// 自动穿上
	m_role->GetKnapsack()->Use(index, 1);
	return 0;
}

int ImpGuard::TakeOff(int imp_type, bool is_out_date)
{
	// 选择小天使/小恶魔
	ItemGridData* target_gride = nullptr;
	if (imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		target_gride = &m_grid_angel_data;
	}
	else if (imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		target_gride = &m_grid_devil_data;
	}

	if (nullptr == target_gride)
	{
		return -2;	// 类型错误
	}

	if (target_gride->Invalid())
	{
		return -3;	// id错误
	}

	// 取装备信息
	EquipmentParam *equip_param = (EquipmentParam *)target_gride->param;
	if (nullptr == equip_param) return -3;

	const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(target_gride->item_id);
	if (nullptr == equip || equip->GetItemType() != ItemBase::I_TYPE_EQUIPMENT
		|| equip->GetEquipType() != Equipment::E_TYPE_SPECIAL_IMP_GUARD)
	{
		return -4;
	}

	// 背包空位检查
	Knapsack *knapsack = m_role->GetKnapsack();
	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return -5;
	}

	// 往背包中放入物品
	ItemDataWrapper item_wrapper(target_gride->item_id, 1, (short)target_gride->is_bind,
		target_gride->param, target_gride->invalid_time, 0);

	int put_index = -1;
	if (!knapsack->Put(item_wrapper, PUT_REASON_NO_NOTICE, &put_index))
	{
		return -6;
	}

	// 清空对应虚拟装备栏信息 及 Param数据
	target_gride->Clear(); 
	if (imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		m_param.grid_equip_angel = 0;
		m_param.imp_guard_end_timestamp_angel = 0;
	}
	else if (imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		m_param.grid_equip_devil = 0;
		m_param.imp_guard_end_timestamp_devil = 0;
	}

	// 计算属性
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_IMP_GUARD);

	// 通知客户端
	int out_date_imp = 0;
	if (is_out_date)
	{
		out_date_imp = imp_type;
	}
	this->SendImpGuardAllInfo(out_date_imp,put_index);
	return 0;
}

void ImpGuard::SendImpGuardAllInfo(int out_date_imp,int pack_index)
{
	static Protocol::SCImpGuardInfo igi;

	igi.item_wrapper_angel.item_id = m_grid_angel_data.item_id;
	igi.item_wrapper_angel.invalid_time = m_grid_angel_data.invalid_time;
	igi.item_wrapper_angel.is_pop_up = 0;
	igi.item_wrapper_angel.pack_index = pack_index;

	igi.item_wrapper_devil.item_id = m_grid_devil_data.item_id;
	igi.item_wrapper_devil.invalid_time = m_grid_devil_data.invalid_time;
	igi.item_wrapper_devil.is_pop_up = 0;
	igi.item_wrapper_devil.pack_index = pack_index;

	if (out_date_imp == IMP_GRUAD_ANGEL_TYPE)
	{
		igi.item_wrapper_angel.is_pop_up = 1;
	}
	else if(out_date_imp == IMP_GUARD_DEVIL_TYPE)
	{
		igi.item_wrapper_devil.is_pop_up = 1;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&igi, sizeof(igi));
}

int ImpGuard::GetAddPerExp()
{
	if (nullptr == m_role) return 0;

	// 要求小天使槽位有装备“小天使”
	if (m_grid_angel_data.Invalid()) return 0;

	const ImpConfig *imp_cfg = IMP_GUARD_CFG().GetImpCfgByImpType(IMP_GRUAD_ANGEL_TYPE);
	if (nullptr == imp_cfg)
	{
		return 0;
	}

	return imp_cfg->add_per_exp;
}

unsigned int ImpGuard::GetUseImpGuardLetfTime(int imp_type)
{
	// 选择小天使/小恶魔
	ItemGridData* target_gride = nullptr;
	if (imp_type == IMP_GRUAD_ANGEL_TYPE)
	{
		target_gride = &m_grid_angel_data;
	}
	else if (imp_type == IMP_GUARD_DEVIL_TYPE)
	{
		target_gride = &m_grid_devil_data;
	}

	if (nullptr == target_gride)
	{
		return 0;	// 类型错误
	}

	if (target_gride->Invalid())
	{
		return 0;	// 该部位没有装备
	}

	// 
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (now >= target_gride->invalid_time)
	{
		return 0;
	}

	return target_gride->invalid_time - now;
}



