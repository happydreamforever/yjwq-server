#include "specialvipfb.hpp"
#include "obj/character/role.h"
#include "engineadapter.h"
#include "config/logicconfigmanager.hpp"
#include "other/fb/vipfbconfig.hpp"
#include "other/event/eventhandler.hpp"
#include "other/fb/patafbconfig.hpp"
#include "protocal/msgfb.h"
#include "npc/transmit/fbmanager.hpp"
#include "task/newtaskmanager.h"
#include "other/fb/rolevipfb.hpp"

SpecialVipFb::SpecialVipFb(Scene *scene)
	: SpecialLogic(scene), m_owner_objid(INVALID_OBJ_ID), m_owner_user_id(INVALID_USER_ID), 
	m_is_finish(false), m_is_pass(false), m_monster_id(0)
{
}

SpecialVipFb::~SpecialVipFb()
{
}

void SpecialVipFb::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (m_is_finish || INVALID_USER_ID == m_owner_user_id) return;

	this->CheckSceneMonsterStatus(interval, now_second);
}

void SpecialVipFb::OnCharacterDie(Character *dead, ObjID killer_id)
{
	if (NULL == dead)
	{
		return;
	}

	Role *role = GetOwnerRole();
	if (NULL != role)
	{
		if(!role->IsAlive())
		{
			this->OnFinish(false);
			this->DelayKickOutRole(role);
			this->SyncFBSceneLogicInfo();
			role->ReAliveBackHome();
			return;
		}
	}
}

void SpecialVipFb::OnRoleEnterScene(Role *role)
{
	if (m_is_finish)
	{
		this->DelayKickOutRole(role, CHANGE_SCENE_REASON_FB_FINISH);
	}
	else
	{
		bool is_first_enter = (INVALID_USER_ID == m_owner_user_id);
		if (is_first_enter)
		{
			const VipLevelConfig *vip_cfg = LOGIC_CONFIG->GetVipFbCfg().GetLevelCfgBySceneID(m_scene->GetSceneID());
			if (NULL != vip_cfg)
			{
				m_monster_id = vip_cfg->boss_id;
				MONSTERPOOL->CreateMonster(vip_cfg->boss_id, role->GetScene(), vip_cfg->boss_pos);
			}
		}

		m_owner_user_id = role->GetUserId();
		m_owner_objid = role->GetId();
		this->SyncFBSceneLogicInfo();
	}
}

bool SpecialVipFb::OnTimeout()
{
	if (!m_is_finish)
	{
		this->KillAllMonster();
		this->OnFinish(false);
	}

	return m_is_pass;
}

bool SpecialVipFb::SpecialRelive(Role *role, int realive_type)
{
	if (m_is_finish) return false;

	this->OnFinish(false);
	this->DelayKickOutRole(role);

	return false;
}

Role * SpecialVipFb::GetOwnerRole()
{
	Obj *obj = m_scene->GetObj(m_owner_objid);
	if (NULL != obj && Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		Role *role = (Role*)obj;
		if (m_owner_user_id == role->GetUserId()) 
		{
			return role;
		}
	}

	return NULL;
}

void SpecialVipFb::OnAllMonsterDead()
{
	this->OnFinish(true);
}

void SpecialVipFb::OnFinish(bool is_pass)
{
	if (!m_is_finish)
	{
		m_is_finish = true;
		m_is_pass = is_pass;

		Role *role = this->GetOwnerRole();
		if (NULL != role)
		{
			this->NotifyBossHPPercent(m_monster_id);

			if (m_is_pass)
			{
				const VipLevelConfig *level_cfg = LOGIC_CONFIG->GetVipFbCfg().GetLevelCfgByMonsterID(m_monster_id);
				if (NULL != level_cfg)
				{
					role->Recover();
					role->GetRoleVipFB()->OnFinish(level_cfg->level);
					role->GetTaskManager()->OnPassFB(FBManager::FBCT_VIPFB);
				}
			}
		}

		this->SyncFBSceneLogicInfo();
	}
}

void SpecialVipFb::SyncFBSceneLogicInfo(bool is_active_leave_fb)
{
	Role *role = this->GetOwnerRole();
	if (NULL != role)
	{
		static Protocol::SCFBSceneLogicInfo cmd;
		cmd.reset();

		cmd.time_out_stamp = m_scene->GetSceneTimeOutStamp();
		cmd.scene_type = this->GetSceneType();

		cmd.is_finish = m_is_finish ? 1 : 0;
		cmd.is_pass = m_is_pass ? 1 : 0;
		cmd.is_active_leave_fb = is_active_leave_fb ? 1 : 0;

		cmd.total_boss_num = 1;
		cmd.total_allmonster_num = 1;
		cmd.kill_boss_num = m_is_pass ? 1 : 0;
		cmd.kill_allmonster_num = m_is_pass ? 1 : 0;

		cmd.pass_time_s = this->GetPassTime();

		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cmd, sizeof(cmd));
	}
}