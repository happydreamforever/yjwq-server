#include "fallingitem.h"
#include "scene/scene.h"
#include "obj/character/role.h"
#include "item/itempool.h"
#include "item/knapsack.h"
#include "servercommon/errornum.h"
#include "globalconfig/globalconfig.h"
#include "protocal/msgitem.h"
#include "engineadapter.h"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "scene/scenemanager.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "monster/monsterinitparam.h"
#include "monster/monsterpool.h"
#include "world.h"
#include "other/event/eventhandler.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "equipment/equipmentfunction.h"
#include "equipment/equipmentmanager.h"
#include "chat/chatmanager.h"
#include "protocal/msgfriendgift.hpp"
#include "task/newtaskmanager.h"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "other/friendgift/friendgiftmanager.hpp"
#include "other/shenshou/shenshou.hpp"
#include "item/expense/norexitem.hpp"
#include "global/guild/roleguild.hpp"
#include "global/guild/guildmanager.hpp"
#include "global/guild/guild.hpp"
#include "global/droplog/droplogmanager.hpp"

FallingItem::FallingItem()
	: Obj(OBJ_TYPE_FALLINGITEM), m_is_create(true), m_item_id(ItemBase::INVALID_ITEM_ID), m_item_num(0), m_item_is_bind(false),
	m_owner_user_id(), m_drop_time(0), m_disappear_time(0), m_coin_or_gold(0), m_has_pick(false), m_monster_id(0),
	m_broadcast(false), m_is_from_body(false), m_is_buff_falling(false), m_buff_appearan(FALLING_APPEARAN_INVALID)
{

}

FallingItem::~FallingItem()
{

}

void FallingItem::Init(UInt16 item_id, int item_num, bool item_is_bind, int coin_or_gold, const UserID &owner_user_id, unsigned int disappear_time, 
					   UInt16 monster_id, bool is_broadcast, bool is_from_body)
{
	m_is_create = true;

	m_drop_time = EngineAdapter::Instance().Time();

	m_coin_or_gold = coin_or_gold;
	m_item_id = item_id;
	m_item_num = item_num;
	m_item_is_bind = item_is_bind;
	m_owner_user_id = owner_user_id;
	m_monster_id = monster_id;
	m_broadcast = is_broadcast;
	m_is_from_body = is_from_body;

	if (disappear_time > 0)
	{
		m_disappear_time = m_drop_time + disappear_time;
	}
	else
	{
		m_disappear_time = 0;
	}
}

void FallingItem::Update(unsigned long interval, time_t now_second, unsigned int now_dayid)
{
	m_is_create = false;
	if (m_disappear_time > 0 && now_second > m_disappear_time)	
	{
		m_scene->DeleteObj(m_obj_id);
	}
}

int FallingItem::Pick(Role *role, bool is_auto_pick, MailContentParam *contentparam)
{
	if (m_has_pick) return PR_HAS_PICK;

	if (!is_auto_pick && !role->IsAlive())
	{
		role->NoticeNum(errornum::EN_FALLING_ROLE_DEAD);
		return PR_ROLE_DEAD;
	}

	if (!this->IsOwner(role)) 
	{
		if (!is_auto_pick) role->NoticeNum(errornum::EN_FALLING_NOT_YOURS);
		return PR_NOT_YOURS;
	}

	if (!is_auto_pick)
	{
		const unsigned int pick_length = GLOBALCONFIG->GetOtherConfig_ItemDrop_Length();
		if ((role->GetPos() - m_posi).IsLongerThan(pick_length))
		{
			role->NoticeNum(errornum::EN_FALLING_TOO_FAR);
			return PR_TOO_FAR;
		}
	}

	const ItemBase *item_base = ITEMPOOL->GetItem(m_item_id);
	if (NULL != item_base)
	{
		EquipmentParam equip_param;
		ItemDataWrapper item_wrapper;

		if (!this->GetPickItem(item_wrapper, &equip_param))
		{
			return PR_EXCEPTION;
		}

		//神兽系统，拾取相关主动消耗类时直接放入神兽背包
		bool is_put_in_knapsack = true;
		if (ItemBase::I_TYPE_EXPENSE == item_base->GetItemType())
		{
			const NorexItem *norex_item = static_cast<const NorexItem *>(item_base);
			if (NorexItem::I_NOREX_ITEM_SHENSHOU == norex_item->GetUseType())
			{
				if (!role->GetShenshou()->TransformFromKnapsackItem(m_item_id, m_item_num,
					static_cast<short>(norex_item->GetParam1()), static_cast<short>(norex_item->GetParam2()),
					norex_item->GetParam3() > 0, norex_item->GetParam4(), "Pick Shenshou"))
				{
					return PR_KNAPSACK_NO_SPACE;
				}
				is_put_in_knapsack = false;
			}
		}

		if (is_put_in_knapsack)
		{
			if (!role->GetKnapsack()->Put(item_wrapper, PUT_REASON_PICK, NULL, m_monster_id))
			{
				if (NULL == contentparam || contentparam->item_count >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return PR_KNAPSACK_NO_SPACE;
				}

				// 自动拾取的时候背包已满邮件补发
				contentparam->item_list[contentparam->item_count++] = item_wrapper;
			}
		}

		role->GetTaskManager()->OnPickUpItem(m_item_id, m_item_num);

		const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(m_monster_id);
		if (NULL != monster_param && MonsterInitParam::MONSTER_TYPE_BOSS != monster_param->monster_type)
		{
			m_broadcast = false;
		}

		if (m_broadcast && item_base->GetColor() >= ItemBase::I_COLOR_ORANGE)
		{
			int length = 0;

			if (m_is_from_body)
			{
				if (item_base->GetItemType() == ItemBase::I_TYPE_EQUIPMENT)  //装备类要带天赋属性显示
				{
					const char *equip_param_string = EquipFunction::EquipParamDataClientString(UidToInt(role->GetUserId()), m_item_id, true, 0, &equip_param);
					if (NULL != equip_param_string)
					{
						length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_pick_body_drop_equipment,
							UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), m_monster_id, (int)m_item_id, equip_param_string);
					}
				}
				else
				{
					length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_pick_body_drop,
						UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), m_monster_id, (int)m_item_id,
						m_scene->GetSceneID(), m_posi.x, m_posi.y);
				}
			}
			else
			{
				if (item_base->GetItemType() == ItemBase::I_TYPE_EQUIPMENT)  //装备类要带天赋属性显示
				{
					const char *equip_param_string = EquipFunction::EquipParamDataClientString(UidToInt(role->GetUserId()), m_item_id, true, 0, &equip_param);
					if (NULL != equip_param_string)
					{
						length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_pick_equipment,
							UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), m_monster_id, (int)m_item_id, equip_param_string);
					}
				}
				else
				{
					length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_pick,
						UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), m_monster_id, (int)m_item_id);
				}

				DropLogManager::Instance().AddLog(role->GetUID(), role->GetName(), m_monster_id, (int)m_item_id, 1, m_scene->GetSceneID());
			}

			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		bool is_notice_to_guild = false;
		if (m_broadcast)
		{
			is_notice_to_guild = true;
		}

		//获得红色以及橙色二星以上装备时，在公会里通告
		if (!is_notice_to_guild && ItemBase::I_TYPE_EQUIPMENT == item_base->GetItemType() && item_base->GetColor() >= ItemBase::I_COLOR_ORANGE)
		{
			if (item_base->GetColor() >= ItemBase::I_COLOR_RED)			//红色以上装备
			{
				is_notice_to_guild = true;
			}
			else
			{
				int good_xianpin_count = 0;
				for (int index = 0; index < ItemNamespace::MAX_XIANPIN_NUM; ++index)
				{
					const EquipXianPinConfig *xianpin_cfg = GLOBALCONFIG->GetEquipConfig().GetXianPinEquipCfg(equip_param.xianpin_type_list[index]);
					if (NULL == xianpin_cfg)
					{
						continue;
					}

					if (xianpin_cfg->hight_quality_color == QUALITY_COLOR_TYPE_GOOD)
					{
						++good_xianpin_count;

						//橙色二星以上装备
						if (good_xianpin_count >= 2)
						{
							is_notice_to_guild = true;
							break;
						}
					}
				}
			}
		}

		if (is_notice_to_guild)
		{
			const char *equip_param_string = EquipFunction::EquipParamDataClientString(role->GetUID(), m_item_id, true, 0, &equip_param);
			if (NULL != equip_param_string)
			{
				//Protocol::CSChannelChat *cc = (Protocol::CSChannelChat *)gamestring::GAMESTRING_BUF;
				//cc->msg_length = SNPRINTF(gamestring::GAMESTRING_BUF + sizeof(Protocol::CSChannelChat),
				//	sizeof(gamestring::GAMESTRING_BUF) - sizeof(Protocol::CSChannelChat), gamestring::g_item_get_equipment_send_to_guild,
				//	m_scene->GetSceneName(), role->GetPos().x, role->GetPos().y, m_scene->GetSceneID(), m_scene->GetSceneKey(),
				//	m_monster_id, m_item_id, equip_param_string);

				//if (cc->msg_length > 0)
				//{
				//	cc->channel_type = chatdef::CHANNEL_TYPE_GUILD;
				//	ChatManager::Instance().OnChannelChat(role, cc, sizeof(Protocol::CSChannelChat) + cc->msg_length);
				//}

				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_item_get_equipment_send_to_guild,
					role->GetUID(), role->GetName(), role->GetCamp(),
					m_scene->GetSceneName(), role->GetPos().x, role->GetPos().y, m_scene->GetSceneID(), m_scene->GetSceneKey(),
					m_monster_id, m_item_id, equip_param_string);
				Guild *guild = GuildManager::Instance().GetGuild(role->GetGuildID());
				if (length > 0 && nullptr != guild)
				{
					guild->GuildSystemMsg(length, gamestring::GAMESTRING_BUF);
				}

			}
		}

		if (NULL != item_base)
		{
			Role * role = World::GetInstWorld()->GetSceneManager()->GetRole(m_owner_user_id);
			if (NULL != role)
			{
				role->GetFriendGiftManager()->ReqHeliNotice(Protocol::SC_FRIEND_HELI_SKILL_BOSS_FETCH_EQUI_REQ, m_monster_id, m_item_id);
			}
		}

		EventHandler::Instance().OnPickFallingItem(role, this, &item_wrapper);
	}
	else 
	{
		if (m_coin_or_gold > 0)
		{
			if (COIN_ITEM_ID == m_item_id)
			{
				role->GetKnapsack()->GetMoney()->AddCoinBind(m_coin_or_gold, "Pick");
			}
			else if (BIND_GOLD_ITEM_ID == m_item_id)
			{
				role->GetKnapsack()->GetMoney()->AddGoldBind(m_coin_or_gold, "Pick");
			}
		}

		EventHandler::Instance().OnPickFallingItem(role, this, NULL);
	}

	{
		static Protocol::SCPickItemAck pi_ack;
		pi_ack.count = 1;
		pi_ack.obj_id_list[0] = this->GetId();

		UInt32 sendlen = sizeof(Protocol::SCPickItemAck) - sizeof(ObjID) * (Protocol::SCPickItemAck::MAX_PICK_TIME_ACK - pi_ack.count);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pi_ack, sendlen);
	}
	
	m_has_pick = true;
	m_scene->DeleteObj(m_obj_id);

	return PR_SUC;
}

bool FallingItem::GetPickItem(ItemDataWrapper &item_wrapper, EquipmentParam *equip_param)
{
	return this->GetPickItem(m_monster_id, m_item_id, m_item_num, m_item_is_bind, item_wrapper, equip_param);
}

// 警告:不熟物品创建过程不要改这里
bool FallingItem::GetPickItem(int monster_id, ItemID item_id, int item_num, bool is_bind, ItemDataWrapper &item_wrapper, EquipmentParam *equip_param)
{
	const ItemBase *itembase = ITEMPOOL->GetItem(item_id);
	if (NULL == itembase) return false;

	item_wrapper.item_id = item_id;
	item_wrapper.num = item_num;
	item_wrapper.is_bind = is_bind;
	item_wrapper.invalid_time = itembase->CalInvalidTime();
	item_wrapper.gold_price = 0;
	item_wrapper.has_param = false;
	item_wrapper.param_data.Reset();

	if (ItemBase::I_TYPE_EQUIPMENT == itembase->GetItemType())
	{
		static ItemGridData grid_data;
		grid_data.Reset();
		grid_data.Set(item_wrapper, itembase->GetColor());

		EquipmentManager::GetFixSpecialAttr(&grid_data, Equipment::EQUIPMENT_FIX_GETWAY_MONSTER_DROP, monster_id);

		if (NULL != grid_data.param)
		{
			if (NULL != equip_param) *equip_param = *((EquipmentParam *)grid_data.param);
			grid_data.param->SetInStructData(&item_wrapper.param_data);
			item_wrapper.has_param = true;

			delete grid_data.param;
			grid_data.param = NULL;
		}
	}

	return true;
}

bool FallingItem::IsOwner(Role *role)
{
	if (role->GetUserId() == m_owner_user_id || INVALID_USER_ID == m_owner_user_id) // 1：是该玩家的物品或没有属主
	{
		return true;
	}

	if (role->GetRoleStatusManager()->IsInFB()) // 2：在副本中不允许拾取别人的东西 
	{
		return false;
	}

	const int owner_interval = GLOBALCONFIG->GetOtherConfig_ItemDrop_Interval_Owner();
	if (EngineAdapter::Instance().Time() > (m_drop_time + owner_interval))
	{
		return true;
	}

	return false;
}

