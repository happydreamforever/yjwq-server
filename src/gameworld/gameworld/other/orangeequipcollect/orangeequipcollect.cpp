#include "orangeequipcollect.hpp"
#include "gamecommon.h"
#include "servercommon/maildef.hpp"
#include "globalconfig/otherconfig.h"
#include "protocal/msgother.h"
#include "config/logicconfigmanager.hpp"
#include "globalconfig/globalconfig.h"
#include "servercommon/string/gameworldstr.h"
#include "other/capability/capability.hpp"
#include "gameworld/equipment/equipmentmanager.h"
#include "gameworld/world.h"
#include "gameworld/scene/scenemanager.h"
#include "gameworld/other/route/mailroute.hpp"

OrangeEquipCollect::OrangeEquipCollect() : m_role(nullptr)
{
}

void OrangeEquipCollect::InitParam(Role *role, const OrangeEquipCollectParam &param)
{
	m_role = role;
	m_param = param;

	this->RefreshCollectInfo();
}

void OrangeEquipCollect::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (!is_recalc)
	{
		base_add.Add(m_attrs_add.m_attrs);
		return;
	}

	m_attrs_add.Reset();

	// 装备属性，屏蔽
	//if (false)
	//{
	//	for (const auto &item : m_param.equip_slot)
	//	{
	//		if (item.Invalid()) continue;

	//		const Equipment *equip_cfg = (const Equipment *)ITEMPOOL->GetItem(item.item_id);
	//		if (!equip_cfg) continue;

	//		// 基础属性
	//		CharIntAttrs equip_base_attrs;
	//		equip_cfg->GetBaseAttr(equip_base_attrs);
	//		m_attrs_add.Add(equip_base_attrs.m_attrs);

	//		// 仙品属性
	//		{
	//			int xianpin_value_list[Equipment::E_XIANPIN_MAX] = { 0 }; // 该装备的仙品属性
	//			for (int type = 0; type < ItemNamespace::MAX_XIANPIN_NUM; ++type)
	//			{
	//				int attr_type = item.param_data.xianpin_type_list[type];

	//				auto xianpin_cfg = GLOBALCONFIG->GetEquipConfig().GetXianPinEquipCfg(attr_type);
	//				if (!xianpin_cfg)
	//				{
	//					continue;
	//				}

	//				int shuxing_type = xianpin_cfg->shuxing_type;
	//				if (shuxing_type > Equipment::E_XIANPIN_INVALID && shuxing_type < Equipment::E_XIANPIN_MAX)
	//				{
	//					xianpin_value_list[shuxing_type] += xianpin_cfg->add_value;
	//				}
	//			}

	//			int min_level = 0;
	//			const EquipOtherCfg &other_cfg = GLOBALCONFIG->GetEquipConfig().GetOtherCfg();
	//			if (Equipment::I_COLOR_GOLD == equip_cfg->GetColor())
	//			{
	//				min_level = other_cfg.xianpin_attr_level_color_gold;
	//			}
	//			else
	//			{
	//				min_level = equip_cfg->GetLimitLevel() + other_cfg.xianpin_attr_level_param;
	//			}

	//			EquipmentManager::ReCalcXianpinAttrPerEquip(m_attrs_add, min_level, xianpin_value_list);
	//		}
	//	}
	//}

	// 个数属性
	for (int seq = 0; seq < ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT; ++seq)
	{
		const auto &collect_info = m_collect_info_list[seq];

		double attr_factor = 1;
		//auto other_cfg = LOGIC_CONFIG->GetOtherCfg().GetOrangeEquipCollectOtherCfg(seq, m_role->GetProf());
		//if (other_cfg)
		//{
		//	attr_factor += (collect_info.stars * 0.01 * other_cfg->star_add_attr_percent);
		//}

		for (int item_cnt = 1; item_cnt <= collect_info.item_count; ++item_cnt)
		{
			auto cfg = LOGIC_CONFIG->GetOtherCfg().GetOrangeEquipCollectAttrCfg(seq, item_cnt);
			if (cfg)
			{
				cfg->attr_cfg.AddAttrs(m_attrs_add, attr_factor);
			}
		}
	}

	base_add.Add(m_attrs_add.m_attrs);
	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_ORANGE_EQUIP_COLLET, m_attrs_add);
}

//void OrangeEquipCollect::OnDayChange()
//{
//	//this->CheckGiveActReward();
//}

void OrangeEquipCollect::OnRoleLogin()
{
	this->OnCheckActive(m_role->GetLevel());
}

void OrangeEquipCollect::OnCheckActive(int to_level)
{
	bool has_change = false;
	for (int suit_seq = 0; suit_seq < ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT; ++suit_seq)
	{
		auto orange_suit_cfg = LOGIC_CONFIG->GetOtherCfg().GetOrangeEquipCollectOtherCfg(suit_seq);
		if (orange_suit_cfg != nullptr)
		{
			if (to_level >= orange_suit_cfg->active_level && !IS_BIT_SET(m_param.seq_active_flag, orange_suit_cfg->seq))
			{
				SET_BIT(m_param.seq_active_flag, orange_suit_cfg->seq);
				has_change = true;
			}
		}
	}

	if (has_change)
	{
		this->SendOtherInfo();
	}
}

//bool OrangeEquipCollect::IsSuitActive(int seq)
//{
//	if (!IsValidOrangeEquipCollectSeq(seq))
//	{
//		return false;
//	}
//
//	const OtherOtherConfig &other_cfg = LOGIC_CONFIG->GetOtherCfg().GetOtherCfg();
//
//	int put_on_count = 0;
//	const int beg_slot = seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT;
//
//	for (int i = beg_slot; i < beg_slot + ORANGE_EQUIP_COLLECT_SLOT_COUNT; ++i)
//	{
//		if (i - beg_slot != Equipment::E_INDEX_GOUYU_LEFT && i - beg_slot != Equipment::E_INDEX_GOUYU_RIGHT && !m_param.equip_slot[i].Invalid())
//		{
//			++put_on_count;
//		}
//	}
//
//	if (put_on_count >= other_cfg.orange_equip_collect_active_puton_count)
//	{
//		return true;
//	}
//
//	return false;
//}

ItemDataWrapper * OrangeEquipCollect::GetItem(int seq, int slot)
{
	if (!IsValidOrangeEquipCollectSeq(seq) || !IsValidOrangeEquipCollectSlot(slot))
	{
		return nullptr;
	}

	return &m_param.equip_slot[seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT + slot];
}

void OrangeEquipCollect::RefreshCollectInfo()
{
	memset(m_collect_info_list, 0, sizeof(m_collect_info_list));

	bool need_send = false;

	const OtherOtherConfig &other_cfg = LOGIC_CONFIG->GetOtherCfg().GetOtherCfg();

	for (int seq = 0; seq < ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT; ++seq)
	{
		auto &collect_info = m_collect_info_list[seq];

		for (int slot = 0; slot < ORANGE_EQUIP_COLLECT_SLOT_COUNT; ++slot)
		{
			const auto &item = m_param.equip_slot[seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT + slot];
			if (!item.Invalid())
			{
				++collect_info.item_count;

				int stars = m_role->GetEquipmentManager()->GetXianPinHightQualityCount(item.param_data.xianpin_type_list);
				collect_info.stars += stars;
			}
		}

		// 首次集齐套装，发传闻
		if (!IS_BIT_SET(m_param.collect_succ_msg_send_flag, seq))
		{
			if (collect_info.item_count >= other_cfg.orange_equip_collect_active_puton_count)
			{
				int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_orange_equip_collect_notice_content,
					m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), seq);

				if (sendlen > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_ROLL);

					SET_BIT(m_param.collect_succ_msg_send_flag, seq);
					need_send = true;
				}
			}
		}
	}

	if (need_send)
	{
		this->SendOtherInfo();
	}
}

void OrangeEquipCollect::CheckGiveActReward()
{
	// 在开服活动结束前创建的角色，才可以补发奖励
	//if ((UInt32)m_role->GetCreateRoleTimestamp() >= ActivityShadow::Instance().GetSpecialActivityEndTime(SPECIAL_ACTIVITY_TYPE_OPENGAME))
	//{
	//	return;
	//}

	//int collect_count = this->GetCollectCount();
	//for (int seq = 0; seq < ORANGE_EQUIP_COLLECT_ACT_REWARD_MAX_COUNT; ++seq)
	//{
	//	if ((m_param.opengame_act_reward_fetch_flag & (1 << seq)) != 0)
	//	{
	//		continue;
	//	}

	//	// 如果不在活动时间内了，也设置已领取，活动结束后就无法领取了
	//	if (!ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_OPENGAME))
	//	{
	//		m_param.opengame_act_reward_fetch_flag |= 1 << seq;
	//	}

	//	auto reward_cfg = LOGIC_CONFIG->GetOtherCfg().GetOrangeEquipCollectActCfg(seq);
	//	if (!reward_cfg || collect_count < reward_cfg->collect_count)
	//	{
	//		continue;
	//	}

	//	// 邮件发送奖励
	//	static MailContentParam mail_param;  mail_param.Reset();

	//	mail_param.AddItem(reward_cfg->reward_item);

	//	int length = SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_red_equip_collect_act_reward_mail_content);
	//	if (length > 0)
	//	{
	//		MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, mail_param);
	//	}
	//	
	//	SET_BIT(m_param.opengame_act_reward_fetch_flag, seq);
	//}
}

void OrangeEquipCollect::SendAllInfo()
{
	for (int seq = 0; seq < ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT; ++seq)
	{
		this->SendSeqInfo(seq);
	}

	this->SendOtherInfo();
}

int OrangeEquipCollect::GetCollectCount() const
{
	int cnt = 0;
	for (int i = 0; i < ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT; ++i)
	{
		if (IS_BIT_SET(m_param.collect_succ_msg_send_flag, i))
		{
			++cnt;
		}
	}
	return cnt;
}

void OrangeEquipCollect::SendSeqInfo(int seq)
{
	if (!IsValidOrangeEquipCollectSeq(seq))
	{
		return;
	}

	static Protocol::SCOrangeEquipCollect msg;
	msg.seq = seq;

	int beg_index = seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT;
	int count = 0;
	for (int i = beg_index; i < beg_index + ORANGE_EQUIP_COLLECT_SLOT_COUNT; ++i)
	{
		msg.equip_slot[count++] = m_param.equip_slot[i];
	}

	SEND_TO_ROLE(m_role, msg);
}

void OrangeEquipCollect::SendOtherInfo()
{
	static Protocol::SCOrangeEquipCollectOther msg;
	msg.seq_active_flag = m_param.seq_active_flag;
	msg.act_reward_can_fetch_flag = 0;
	msg.collect_count = this->GetCollectCount();
	msg.active_reward_fetch_flag = m_param.active_reward_fetch_flag;
	for (int seq = 0; seq < ORANGE_EQUIP_COLLECT_ACT_REWARD_MAX_COUNT; ++seq)
	{
		if (IS_BIT_SET(m_param.opengame_act_reward_fetch_flag, seq))
		{
			continue;
		}

		auto reward_cfg = LOGIC_CONFIG->GetOtherCfg().GetOrangeEquipCollectActCfg(seq);
		if (reward_cfg && msg.collect_count >= reward_cfg->collect_count)
		{
			SET_BIT(msg.act_reward_can_fetch_flag, seq);
		}
	}

	ARRAYCPY(msg.collect_info_list, m_collect_info_list);

	SEND_TO_ROLE(m_role, msg);
}