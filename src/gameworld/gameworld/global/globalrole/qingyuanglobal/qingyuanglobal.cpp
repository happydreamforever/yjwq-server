#include "qingyuanglobal.hpp"
#include "config/logicconfigmanager.hpp"
#include "other/qingyuan/qingyuanconfig.hpp"
#include "servercommon/errornum.h"
#include "obj/character/role.h"
#include "item/itempool.h"
#include "scene/scene.h"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/usercache/usercache.hpp"
#include "servercommon/noticenum.h"
#include "other/capability/capability.hpp"
#include "item/knapsack.h"
#include "world.h"
#include "equipment/equipment.h"
#include "other/magicalprecious/magicalpreciouscfg.hpp"
#include "other/magicalprecious/magicalprecious.hpp"

QingyuanGlobal::QingyuanGlobal(GlobalRole *g_role) : IGlobalRoleItem(g_role)
{
}

QingyuanGlobal::~QingyuanGlobal()
{
}

void QingyuanGlobal::Init(const QingyuanGlobalParam &attr_data)
{
	m_param = attr_data;

	if (m_param.equiped_couple_halo_type <= -1 || m_param.equiped_couple_halo_type >= LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloMaxType() || m_param.equiped_couple_halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		m_param.equiped_couple_halo_type = -1;
	}
	else
	{
		const QingyuanCoupleHaloLevelConfig *cur_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloLevelCfg(m_param.equiped_couple_halo_type, m_param.couple_halo_level_list[m_param.equiped_couple_halo_type]);
		if (NULL == cur_level_cfg || 1 != cur_level_cfg->is_active_image)
		{
			m_param.equiped_couple_halo_type = -1;
		}
	}
}

void QingyuanGlobal::GetAttr(QingyuanGlobalParam &attr_data)
{
	attr_data = m_param;
}

void QingyuanGlobal::Update(unsigned int now_second)
{

}

void QingyuanGlobal::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	m_param.hunyan_answer_question_rank_reward_times = 0;
}

void QingyuanGlobal::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc, Role *role)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		this->GetTotalAttr(m_attrs_add, true);

		QingyuanGlobal * qingyuuan_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_param.lover_id);
		if (NULL != qingyuuan_global)
		{
			qingyuuan_global->GetTotalAttr(m_attrs_add, false);
		}

		int qingyuan_global_capability = Capability::GetCapByAttr(m_attrs_add);
		int qingyuan_capability = role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_QINGYUAN);
		role->GetCapability()->SetCap(CAPABILITY_TYPE_QINGYUAN, qingyuan_global_capability + qingyuan_capability);
	}

	base_add.Add(m_attrs_add.m_attrs);
}

void QingyuanGlobal::OnRoleLogin(Role *role)
{
	this->SetLoverId(role->GetLoverUid(), false);
	this->SendCoupleHaloInfo(role);
}

int QingyuanGlobal::GetLoverId()
{
	return m_param.lover_id;
}

void QingyuanGlobal::GetTotalAttr(CharIntAttrs &tmp_attr, bool is_self)
{
	// 自己情缘加成
	if (is_self)
	{
		// 结婚等级
		const QingyuanMarryLevelConfig *marry_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetMarryLevelCfg(m_param.marry_level);
		if (NULL != marry_level_cfg)
		{
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += marry_level_cfg->maxhp;
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += marry_level_cfg->gongji;
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += marry_level_cfg->fangyu;
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += marry_level_cfg->mingzhong;
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += marry_level_cfg->shanbi;
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += marry_level_cfg->baoji;
			tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += marry_level_cfg->jianren;
		}

		// 装备套装
		for (int suit_type = 0; suit_type < QINGYUAN_EQUIPSUIT_MAX_COUNT; suit_type++)
		{
			unsigned char suit_flag = m_param.qingyuan_suit_flag[suit_type];
			for (int suit_solt = 0; suit_solt < QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT; suit_solt++)
			{
				if (0 == (suit_flag & (1 << suit_solt))) continue;

				const QingyuanEquipSuitConfig *suit_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanEquipSuitCfg(suit_type, suit_solt);
				if (NULL == suit_cfg) continue;

				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += suit_cfg->maxhp;
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += suit_cfg->gongji;
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += suit_cfg->fangyu;
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += suit_cfg->mingzhong;
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += suit_cfg->shanbi;
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += suit_cfg->baoji;
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += suit_cfg->jianren;
			}
		}

		// 结婚装备
		for (int equip_index = 0; equip_index < QINGYUAN_EQUIP_TYPE_MAX; ++equip_index)
		{
			ItemDataWrapper &itemdata = m_param.qingyuan_equip_list[equip_index];
			if (itemdata.Invalid())
			{
				continue;
			}

			const Equipment *equip_item = (const Equipment *)ITEMPOOL->GetItem(itemdata.item_id);

			if (NULL != equip_item && ItemBase::I_TYPE_EQUIPMENT == equip_item->GetItemType() &&
				equip_item->GetEquipType() >= Equipment::E_TYPE_QINGYUAN_MIN && equip_item->GetEquipType() < Equipment::E_TYPE_QINGYUAN_MAX)
			{
				equip_item->GetBaseAttr(tmp_attr);
			}
		}
	}
	// 伴侣情缘加成
	else
	{
		// 装备套装
		for (int suit_type = 0; suit_type < QINGYUAN_EQUIPSUIT_MAX_COUNT; suit_type++)
		{
			unsigned char suit_flag = m_param.qingyuan_suit_flag[suit_type];
			for (int suit_solt = 0; suit_solt < QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT; suit_solt++)
			{
				if (0 == (suit_flag & (1 << suit_solt))) continue;

				const QingyuanEquipSuitConfig *suit_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanEquipSuitCfg(suit_type, suit_solt);
				if (NULL == suit_cfg) continue;

				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<int>(suit_cfg->maxhp * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<int>(suit_cfg->gongji * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<int>(suit_cfg->fangyu * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<int>(suit_cfg->mingzhong * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<int>(suit_cfg->shanbi * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<int>(suit_cfg->baoji * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
				tmp_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<int>(suit_cfg->jianren * (suit_cfg->banglv_add_per * ROLE_ATTR_PER));
			}
		}

		// 结婚装备
		CharIntAttrs temp_attrs_add;
		temp_attrs_add.Reset();

		const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
		for (int equip_index = 0; equip_index < QINGYUAN_EQUIP_TYPE_MAX; ++equip_index)
		{
			ItemDataWrapper &itemdata = m_param.qingyuan_equip_list[equip_index];
			if (itemdata.Invalid())
			{
				continue;
			}

			const Equipment *equip_item = (const Equipment *)ITEMPOOL->GetItem(itemdata.item_id);

			if (NULL != equip_item && ItemBase::I_TYPE_EQUIPMENT == equip_item->GetItemType() &&
				equip_item->GetEquipType() >= Equipment::E_TYPE_QINGYUAN_MIN && equip_item->GetEquipType() < Equipment::E_TYPE_QINGYUAN_MAX)
			{
				temp_attrs_add.Reset();
				equip_item->GetBaseAttr(temp_attrs_add);

				for (int i = 0; i < CharIntAttrs::CHARINTATTR_TYPE_MAX; i++)
				{
					tmp_attr.m_attrs[i] += static_cast<int>(temp_attrs_add.m_attrs[i] * (other_cfg.equip_add_per * ROLE_ATTR_PER));
				}
			}
		}
	}
}

void QingyuanGlobal::SetLoverId(int lover_id, bool is_calc)
{
	Role * role = this->GetRole();
	if (NULL == role) return;

	if (m_param.lover_id != lover_id)
	{
		m_param.lover_id = lover_id;
		this->OnDataChange();
	}
	
	if (is_calc)
	{
		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LOVE_TREE);
	}
}

void QingyuanGlobal::QingyuanEquipOperate(Role *role, int operate_type, int param_1, int param_2, int param_3)
{
	if (NULL == role) return;

	switch (operate_type)
	{
	case Protocol::QINGYUAN_EQUIP_REQ_SELF_EQUIP_INFO:
	{
		this->SendQingyuanGlobalInfo(role, true);
	}
	break;

	case Protocol::QINGYUAN_EQUIP_REQ_OTHER_EQUIP_INFO:
	{
		this->SendQingyuanGlobalInfo(role, false);
	}
	break;

	case Protocol::QINGYUAN_EQUIP_REQ_ACTIVE_SUIT:
	{
		this->ActiveQingyuanSuitSlot(role, param_1, param_2, param_3);
	}
	break;

	case Protocol::QINGYUAN_EQUIP_REQ_TAKE_OFF:
	{
		this->TakeOffQingyuanEquip(role, param_1);
	}
	break;

	default:
		break;
	}
}

void QingyuanGlobal::SendQingyuanGlobalInfo(Role *role, bool is_self)
{
	if (NULL == role) return;

	Protocol::SCQingyuanEquipInfo qyei;
	qyei.is_self = is_self ? 1 : 0;

	if (is_self)
	{
		qyei.marry_level = m_param.marry_level;
		qyei.marry_level_exp = m_param.marry_level_exp;
		memcpy(qyei.qingyuan_suit_flag, m_param.qingyuan_suit_flag, sizeof(qyei.qingyuan_suit_flag));
		qyei.reserve = 0;
		memcpy(qyei.qingyuan_equip_list, m_param.qingyuan_equip_list, sizeof(qyei.qingyuan_equip_list));
	}
	else
	{
		QingyuanGlobal * self_love_tree = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_param.lover_id);
		if (NULL == self_love_tree)
		{
			role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_NO_MARRY);
			return;
		}

		qyei.marry_level = self_love_tree->m_param.marry_level;
		qyei.marry_level_exp = self_love_tree->m_param.marry_level_exp;
		memcpy(qyei.qingyuan_suit_flag, self_love_tree->m_param.qingyuan_suit_flag, sizeof(qyei.qingyuan_suit_flag));
		qyei.reserve = 0;
		memcpy(qyei.qingyuan_equip_list, self_love_tree->m_param.qingyuan_equip_list, sizeof(qyei.qingyuan_equip_list));
	}
	
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&qyei, sizeof(qyei));
}

bool QingyuanGlobal::AddMarryLevelExp(Role *role ,int exp)
{
	if (NULL == role || exp <= 0) return false;

	const QingyuanMarryLevelConfig *cur_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetMarryLevelCfg(m_param.marry_level);
	if (NULL == cur_level_cfg)
	{
		return false;
	}

	const QingyuanMarryLevelConfig *next_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetMarryLevelCfg(m_param.marry_level + 1);
	if (NULL == next_level_cfg)
	{
		return false;
	}

	int old_marry_level = m_param.marry_level;
	m_param.marry_level_exp += exp;

	int up_level_need_exp = cur_level_cfg->up_level_exp;
	while (m_param.marry_level_exp > 0 && m_param.marry_level_exp >= up_level_need_exp)
	{
		next_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetMarryLevelCfg(m_param.marry_level + 1);
		if (NULL == next_level_cfg)
		{
			m_param.marry_level_exp = 0;
			break;
		}

		++m_param.marry_level;
		m_param.marry_level_exp -= up_level_need_exp;
		up_level_need_exp = next_level_cfg->up_level_exp;
	}

	if (old_marry_level != m_param.marry_level)
	{
		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
		role->NoticeNum(noticenum::NT_MARRY_UP_LEVEL_SUCC);
	}
	
	this->SendQingyuanGlobalInfo(role, true);

	gamelog::g_log_qingyuan.printf(LL_INFO, "MarryLevel: old_level[%d], cur_level[%d], add_exp_value[%d]", old_marry_level, m_param.marry_level, exp);

	return true;
}

int QingyuanGlobal::PutOnQingyuanEquip(Role *role, const ItemDataWrapper &item_wrapper)
{
	const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(item_wrapper.item_id);
	if (NULL == role || NULL == equip || ItemBase::I_TYPE_EQUIPMENT != equip->GetItemType())
	{
		return -1;
	}

	if (0 == item_wrapper.has_param)
	{
		return -2;
	}

	// 结婚等级是否满足
	if (m_param.marry_level < equip->GetLimitLevel())
	{
		role->NoticeNum(errornum::EN_QINGYUAN_MARRY_LEVEL_NOT_ENOUGH);
		return -3;
	}

	// 性别是否满足
	if (role->GetSex() != equip->GetLimitSex())
	{
		return -4;
	}

	if (equip->GetEquipType() < Equipment::E_TYPE_QINGYUAN_MIN || equip->GetEquipType() >= Equipment::E_TYPE_QINGYUAN_MAX)
	{
		return -5;
	}

	const int equip_index = this->GetEquipIndexByType(equip->GetEquipType());
	if (equip_index < QINGYUAN_EQUIP_TYPE_1 || equip_index >= QINGYUAN_EQUIP_TYPE_MAX)
	{
		return -6;
	}

	ItemDataWrapper &itemdata = m_param.qingyuan_equip_list[equip_index];
	if (!itemdata.Invalid())
	{
		if (this->TakeOffQingyuanEquip(role, equip_index) < 0)
		{
			return -8;
		}
	}

	// 加强判断
	if (!itemdata.Invalid() || item_wrapper.Invalid())
	{
		return -7;
	}

	itemdata.Reset(item_wrapper);

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	this->SendQingyuanGlobalInfo(role, true);
	this->OnDataChange();

	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WEAR_MARRY_EQUIPMENT);

	Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_param.lover_id));
	if (NULL != love_role)
	{
		love_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	}

	return 0;
}

int QingyuanGlobal::GetSatisfyMagicalPreciousEquipCount(int order, int color)
{
	int suit_equip_count = 0;
	for (const auto &equip_warpper : m_param.qingyuan_equip_list)
	{
		const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(equip_warpper.item_id);
		if (nullptr != equip && ItemBase::I_TYPE_EQUIPMENT == equip->GetItemType())
		{
			// 策划需求，粉装以上直接满足条件
			if (equip->GetColor() >= ItemBase::I_COLOR_PINK)
			{
				++suit_equip_count;
				continue;
			}

			if (equip->GetColor() >= color && equip->GetOrder() >= order)
			{
				++suit_equip_count;
			}
		}
	}

	return suit_equip_count;
}

void QingyuanGlobal::SetIsAllTaskComplete(short is_all_task_complete)
{
	if (m_param.is_all_task_complete != is_all_task_complete)
	{
		m_param.is_all_task_complete = is_all_task_complete;
		this->OnDataChange();
	}
}

void QingyuanGlobal::SetQingyuanTimeLimitGiftNoticeFlag(short openserver_day, short buy_seq)
{
	m_param.time_limit_gift_buy_openserver_day = openserver_day;
	m_param.time_limit_gift_buy_notice_seq = buy_seq;
}

bool QingyuanGlobal::GetTimeLimitGiftNeedNotice(int *openserver_day, int *buy_seq)
{
	if (nullptr == openserver_day || nullptr == buy_seq)
	{
		return false;
	}

	if (0 == m_param.time_limit_gift_buy_notice_seq)
	{
		return false;
	}

	*openserver_day = m_param.time_limit_gift_buy_openserver_day;
	*buy_seq = m_param.time_limit_gift_buy_notice_seq;

	return true;
}

int QingyuanGlobal::TakeOffQingyuanEquip(Role *role, int equip_index)
{
	// 判断传入的下标以及用其取出的装备
	if (NULL == role || equip_index < 0 || equip_index >= QINGYUAN_EQUIP_TYPE_MAX)
	{
		return -1;
	}

	const ItemDataWrapper &item_data = m_param.qingyuan_equip_list[equip_index];
	if (item_data.Invalid())
	{
		return -2;
	}

	const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(item_data.item_id);
	if (NULL == equip || equip->GetItemType() != ItemBase::I_TYPE_EQUIPMENT ||
		equip->GetEquipType() < Equipment::E_TYPE_QINGYUAN_MIN || equip->GetEquipType() >= Equipment::E_TYPE_QINGYUAN_MAX)
	{
		return -3;
	}

	// 判断背包
	Knapsack *knapsack = role->GetKnapsack();
	if (!knapsack->HaveSpace())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return -4;
	}

	if (!knapsack->Put(item_data, PUT_REASON_NO_NOTICE))
	{
		return -5;
	}

	m_param.qingyuan_equip_list[equip_index].Reset();

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	this->SendQingyuanGlobalInfo(role, true);
	this->OnDataChange();

	role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_WEAR_MARRY_EQUIPMENT);

	Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_param.lover_id));
	if (NULL != love_role)
	{
		love_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	}

	return 0;
}

int QingyuanGlobal::GetEquipIndexByType(int equip_type)
{
	return equip_type - Equipment::E_TYPE_QINGYUAN_MIN;
}

void QingyuanGlobal::ActiveQingyuanSuitSlot(Role *role, int type, int slot, int knapack_index)
{
	if (NULL == role) return;

	if (knapack_index < 0 || knapack_index >= ItemNamespace::MAX_KNAPSACK_GRID_NUM) return;

	if (type < 0 || type >= QINGYUAN_EQUIPSUIT_MAX_COUNT) return;

	if (slot < 0 || slot >= QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT) return;

	unsigned char &slot_flag = m_param.qingyuan_suit_flag[type];

	if (0 != (slot_flag & 1 << slot))
	{
		role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_SUIT_ACTIVE_LIMIT);
		return;
	}

	const QingyuanEquipSuitConfig *suit_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanEquipSuitCfg(type, slot);
	if (NULL == suit_cfg) return;

	if (!CheckSuitCondition(role, type, slot))
	{
		return;
	}

	ItemGridData item_grid_data;
	role->GetKnapsack()->GetItemGridData(knapack_index, &item_grid_data);

	int consume_item_id = MALE == role->GetSex() ? suit_cfg->man_item : suit_cfg->woman_item;
	if (item_grid_data.Invalid() || item_grid_data.item_id != consume_item_id)
	{
		return;
	}

	if (!role->GetKnapsack()->ConsumeItemByIndex(knapack_index, 1, "ActiveEquipSuit")) return;

	slot_flag |= (1 << slot);

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	this->SendQingyuanGlobalInfo(role, true);
	this->OnDataChange();

	Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_param.lover_id));
	if (NULL != love_role)
	{
		love_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	}
}

bool QingyuanGlobal::CheckSuitCondition(Role *role, int type, int slot)
{
	const QingyuanEquipSuitConfig *suit_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanEquipSuitCfg(type, slot);
	if (NULL == suit_cfg) return false;

	for (int equip_index = 0; equip_index < QINGYUAN_EQUIP_TYPE_MAX; equip_index++)
	{
		ItemDataWrapper &itemdata = m_param.qingyuan_equip_list[equip_index];
		if (itemdata.Invalid())
		{
			role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_SUIT_EQUIP_ATTR_LIMIT);
			return false;
		}

		const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(itemdata.item_id);
		if (NULL == equip || ItemBase::I_TYPE_EQUIPMENT != equip->GetItemType())
		{
			return false;
		}

		if (equip->GetColor() < suit_cfg->color_limit || equip->GetOrder() < suit_cfg->order_limit)
		{
			role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_SUIT_EQUIP_ATTR_LIMIT);
			return false;
		}
	}

	return true;
}

void QingyuanGlobal::SendCoupleHaloInfo(Role *role)
{
	if (nullptr == role) return;

	static Protocol::SCQingyuanCoupleHaloInfo qychi;

	qychi.equiped_couple_halo_type = m_param.equiped_couple_halo_type;
	qychi.couple_halo_max_type_count = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloMaxType();
	memcpy(qychi.couple_halo_level_list, m_param.couple_halo_level_list, sizeof(qychi.couple_halo_level_list));
	memcpy(qychi.couple_halo_exp_list, m_param.couple_halo_exp_list, sizeof(qychi.couple_halo_exp_list));

	qychi.other_equiped_couple_halo_type = 0;
	memset(qychi.other_couple_halo_level_list, 0, sizeof(qychi.other_couple_halo_level_list));

	QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(role->GetLoverUid());
	if (NULL != qy_blobal)
	{
		qychi.other_equiped_couple_halo_type = qy_blobal->m_param.equiped_couple_halo_type;
		memcpy(qychi.other_couple_halo_level_list, qy_blobal->m_param.couple_halo_level_list, sizeof(qychi.other_couple_halo_level_list));
	}

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&qychi, sizeof(qychi));
}

int QingyuanGlobal::GetCoupleHaloTypeLevel(int halo_type)
{
	if (halo_type < 0 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		return 0;
	}

	return m_param.couple_halo_level_list[halo_type];
}

int QingyuanGlobal::GetCoupleHaloTypeExp(int halo_type)
{
	if (halo_type < 0 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		return 0;
	}

	return m_param.couple_halo_exp_list[halo_type];
}

bool QingyuanGlobal::CoupleHaloAddExp(int halo_type, int add_exp)
{
	if (halo_type < 0 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		return false;
	}

	const QingyuanCoupleHaloLevelConfig *cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloLevelCfg(halo_type, m_param.couple_halo_level_list[halo_type]);
	if (NULL == cfg)
	{
		return false;
	}

	m_param.couple_halo_exp_list[halo_type] += add_exp;

	//升级
	if (m_param.couple_halo_exp_list[halo_type] >= cfg->stuff_count)
	{
		m_param.couple_halo_exp_list[halo_type] = 0;
		++m_param.couple_halo_level_list[halo_type];

		return true;
	}

	return false;
}

int QingyuanGlobal::GetMaxActiveHaloType()
{
	int max_halo_type = -1;
	int couple_halo_max_type_count = QINGYUAN_CFG().GetQingyuanCoupleHaloMaxType();
	for (int halo_type = 0; halo_type < couple_halo_max_type_count && halo_type < QINGYUAN_COUPLE_HALO_MAX_TYPE; ++halo_type)
	{
		int halo_level = this->GetCoupleHaloTypeLevel(halo_type);
		if(halo_level > 0 && halo_type > max_halo_type)
		{
			max_halo_type = halo_type;
		}
	}
	return max_halo_type;
}

