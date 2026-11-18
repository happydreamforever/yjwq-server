#include "specialcrossboss.hpp"
#include "obj/character/role.h"
#include "protocal/msgactivity.hpp"
#include "protocal/msgfight.h"
#include "engineadapter.h"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "effect/skilleffect/effectbuff.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/serverconfig/crossbossconfig.hpp"
#include "globalconfig/globalconfig.h"

SpecialCrossBoss::SpecialCrossBoss(Scene *scene)
: SpecialLogic(scene), m_first(true), m_boss_count(0)
{
}

SpecialCrossBoss::~SpecialCrossBoss()
{

}

void SpecialCrossBoss::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (m_first)
	{
		m_first = false;
		m_boss_count = CrossBossConfig::Instance().GetCrossBossCount(this->GetSceneId());
	}
	
	bool is_need_sync = false;
	for (int i = 0; i < m_boss_count && i < MAX_CROSS_BOSS_PER_SCENE; i++)
	{
		if (0 == m_boss_list[i].is_exist && static_cast<unsigned int>(now_second) >= m_boss_list[i].next_flush_time)
		{ 
			const CrossBossFlushCfg *cross_boss_cfg = CrossBossConfig::Instance().GetCrossBossFlushCfg(this->GetSceneId(), i);
			if (NULL != cross_boss_cfg)
			{
				Monster *monster = MONSTERPOOL->CreateMonster(cross_boss_cfg->boss_id, m_scene, cross_boss_cfg->flush_pos);
				if (NULL != monster)
				{
					m_boss_list[i].boss_id = cross_boss_cfg->boss_id;
					m_boss_list[i].is_exist = 1;
					m_boss_list[i].next_flush_time = 0;
					m_boss_list[i].x = cross_boss_cfg->flush_pos.x;
					m_boss_list[i].y = cross_boss_cfg->flush_pos.y;
					
					is_need_sync = true;
				}
			}
		}
	}

	if (is_need_sync)
	{
		this->SyncSceneInfo();
	}
}

void SpecialCrossBoss::OnCharacterDie(Character *dead_cha, ObjID killer_objid)
{
	if (NULL == dead_cha) return;

	Monster *monster = (Monster *)dead_cha;
	if (NULL == monster || Obj::OBJ_TYPE_MONSTER != monster->GetObjType())
	{
		return;
	}

	Role *killer_role = (Role*)m_scene->GetObj(killer_objid);
	if (NULL == killer_role || Obj::OBJ_TYPE_ROLE != killer_role->GetObjType()) 
	{
		return;
	}

	bool is_need_sync = false;
	for (int i = 0; i < m_boss_count && i < MAX_CROSS_BOSS_PER_SCENE; i++)
	{
		if (m_boss_list[i].boss_id == monster->GetMonsterId())
		{
			const CrossBossFlushCfg *cross_boss_cfg = CrossBossConfig::Instance().GetCrossBossFlushCfg(this->GetSceneId(), i);
			if (NULL != cross_boss_cfg)
			{
				m_boss_list[i].is_exist = 0;
				m_boss_list[i].next_flush_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + cross_boss_cfg->flush_interval;
				
				is_need_sync = true;
			}
		}
	}

	if (is_need_sync)
	{
		this->SyncSceneInfo();
	}
}

void SpecialCrossBoss::RefreshCrossBoss(int index)
{
	if (index < 0 || index >= MAX_CROSS_BOSS_PER_SCENE)
	{
		return;
	}


}

void SpecialCrossBoss::OnAddObj(Obj *obj)
{
	if (NULL == obj) return;

	if (Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		Role *role = (Role *)obj;
		if (NULL != role)
		{
			this->SyncSceneInfo(role);
		}
	}
}

bool SpecialCrossBoss::SpecialRelive(Role *role, int realive_type)
{
// 	if (Protocol::CSRoleReAliveReq::REALIVE_TYPE_BACK_HOME == realive_type)
// 	{
// 		role->BackToOriginalServer();
// 	}

	return false;
}

void SpecialCrossBoss::OnRoleLeaveScene(Role *role, bool is_logout)
{
	//this->SyncResultToCross(role);
	role->BackToOriginalServer();
}

bool SpecialCrossBoss::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (NULL == role || NULL == obj)
	{
		return false;
	}

	if (role->GetId() == obj->GetId())
	{
		return false;
	}

	return true;
}

void SpecialCrossBoss::OnActivityOpen()
{

}

void SpecialCrossBoss::OnActivityClose()
{

}

bool SpecialCrossBoss::GetCrossBossInfo(int index, int *boss_id, unsigned int *next_flush_time)
{
	if (index < 0 || index >= m_boss_count || index >= MAX_CROSS_BOSS_PER_SCENE)
	{
		return false;
	}

	*boss_id = m_boss_list[index].boss_id;
	*next_flush_time = m_boss_list[index].next_flush_time;

	return true;
}

void SpecialCrossBoss::SyncSceneInfo(Role *role)
{
	static Protocol::SCCrossBossSceneInfo cbpi;

	UNSTD_STATIC_CHECK(sizeof(cbpi.boss_list) == sizeof(m_boss_list));
	memcpy(cbpi.boss_list, m_boss_list, sizeof(cbpi.boss_list));
	
	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (char*)&cbpi, sizeof(cbpi));
	}
	else
	{
		const int role_num = (int)m_scene->RoleNum();
		for (int i = 0; i < role_num; ++ i)
		{
			Role *temp_role = m_scene->GetRoleByIndex(i);
			if (NULL != temp_role)
			{
				EngineAdapter::Instance().NetSend(temp_role->GetNetId(), (char*)&cbpi, sizeof(cbpi));
			}
		}
	}
}

void SpecialCrossBoss::SyncResultToCross(Role *role)
{
	
}