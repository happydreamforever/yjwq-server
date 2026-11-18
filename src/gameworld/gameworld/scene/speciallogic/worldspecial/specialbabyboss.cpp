#include "specialbabyboss.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "world.h"
#include "servercommon/commondata.hpp"
#include "servercommon/noticenum.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/babybossconfig.hpp"
#include "obj/otherobj/fallingitem.h"
#include "global/bossfamily/bossfamilymanager.hpp"

SpecialBabyBoss::SpecialBabyBoss(Scene *scene) : SpecialLogic(scene)
{

}

SpecialBabyBoss::~SpecialBabyBoss()
{

}

void SpecialBabyBoss::OnRoleEnterScene(Role* role)
{
	auto kick_out_iter = m_user_logout_auto_kick_time_map.find(role->GetUID());
	if (kick_out_iter != m_user_logout_auto_kick_time_map.end())
	{
		if (static_cast<unsigned int>(EngineAdapter::Instance().Time()) >= kick_out_iter->second)
		{
			this->DelayKickOutRole(role);
		}

		m_user_logout_auto_kick_time_map.erase(kick_out_iter);
	}

	auto iter = m_user_auto_add_angry_value_map.find(role->GetUID());
	if (iter == m_user_auto_add_angry_value_map.end())
	{
		m_user_auto_add_angry_value_map[role->GetUID()] = 0;
	}
}

void SpecialBabyBoss::OnRoleLeaveScene(Role* role, bool is_logout)
{
	if (is_logout)
	{
		unsigned int &kick_out_time = m_user_logout_auto_kick_time_map[role->GetUID()];
		kick_out_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + LOGIC_CONFIG->GetBabyBossConfig().GetOtherCfg().logout_kick_out_time;
	}
	else
	{
		role->GetCommonDataParam()->baby_boss_angry_value = 0;
		role->GetCommonDataParam()->baby_boss_kick_time = 0;
	}
}

void SpecialBabyBoss::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	this->CheckAutoAddAngerValue(static_cast<unsigned int>(interval), static_cast<unsigned int>(now_second));
	this->CheckKickOut(static_cast<unsigned int>(now_second));
}

bool SpecialBabyBoss::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (nullptr != role && nullptr != obj && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
	{
		Monster *monster = static_cast<Monster *>(obj);
		if (nullptr != monster)
		{
			if (LOGIC_CONFIG->GetBabyBossConfig().IsBabyBoss(m_scene->GetSceneID(), Scene::SCENE_TYPE_BABY_BOSS, monster->GetMonsterId()))
			{
				if (role->GetCommonDataParam()->baby_boss_angry_value >= LOGIC_CONFIG->GetBabyBossConfig().GetOtherCfg().angry_value_limit)
				{
					return false;
				}
			}
		}
	}

	return SpecialLogic::SpecialIsEnemy(role, obj);
}

void SpecialBabyBoss::OnCharacterDie(Character *dead_cha, ObjID killer_objid)
{
	if (nullptr == dead_cha || Obj::OBJ_TYPE_MONSTER != dead_cha->GetObjType())
	{
		return;
	}

	Obj *killer_obj = m_scene->GetObj(killer_objid);
	if (nullptr != killer_obj && Obj::OBJ_TYPE_ROLE == killer_obj->GetObjType())
	{
		Monster *monster = (Monster *)dead_cha;
		int add_value = LOGIC_CONFIG->GetBabyBossConfig().GetKillAngryValue(monster->GetMonsterId());
		if (add_value > 0)
		{
			Role *killer_role = static_cast<Role *>(killer_obj);

			//»÷É±¼ÇÂ¼
			{
				Protocol::BabyBossInfo::KillerInfo killer_info;
				killer_role->GetName(killer_info.killer_name);
				killer_info.killer_uid = killer_role->GetUID();
				killer_info.killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());

				KillerInfoList &killer_list = m_boss_kill_info_map[monster->GetMonsterId()];
				killer_list.Push(killer_info);
			}

			BossFamilyManager::Instance().SendBabyBossRoleInfo(killer_role);
		}
	}
}

bool SpecialBabyBoss::GetKillerInfo(unsigned short boss_id, Protocol::BabyBossInfo::KillerInfo temp_kill_info_list[], int list_len)
{
	auto map_iter = m_boss_kill_info_map.find(boss_id);
	if (map_iter == m_boss_kill_info_map.end())
	{
		return false;
	}

	map_iter->second.GetKillerList(temp_kill_info_list, list_len);
	return true;
}

void SpecialBabyBoss::CheckKickOut(unsigned int now_sec)
{
	for (int i = 0; i < static_cast<int>(m_scene->RoleNum()); ++i)
	{
		Role *role = m_scene->GetRoleByIndex(i);
		if (NULL != role)
		{
			CommonDataParam *common_p = role->GetCommonDataParam();
			if (0 < common_p->baby_boss_kick_time && now_sec >= common_p->baby_boss_kick_time)
			{
				common_p->baby_boss_kick_time = 0;

				Posi target_pos(0, 0);
				int target_scene_id = role->GetLastScene(&target_pos);
				ChangeSceneDelayer *timer = new ChangeSceneDelayer(World::GetInstWorld()->GetSceneManager(), m_scene->GetIndex(), role->GetId(),
					role->GetUserId(), target_scene_id, 0, target_pos, CHANGE_SCENE_REASON_INVALID);

				EngineAdapter::Instance().CreateTimer(1, timer);
				role->NoticeNum(noticenum::NT_KICK_OUT_FROM_BABY_BOSS);
			}
		}
	}
}

void SpecialBabyBoss::CheckAutoAddAngerValue(unsigned int interval, unsigned int now_sec)
{
	for (int i = 0; i < static_cast<int>(m_scene->RoleNum()); ++i)
	{
		Role *role = m_scene->GetRoleByIndex(i);
		if (nullptr != role)
		{
			auto it = m_user_auto_add_angry_value_map.find(role->GetUID());
			if (it != m_user_auto_add_angry_value_map.end())
			{
				it->second += interval;
				if (it->second >= SECOND_PER_MIN * 1000)
				{
					const BabyBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBabyBossConfig().GetOtherCfg();

					short &angry_value = role->GetCommonDataParam()->baby_boss_angry_value;
					angry_value += other_cfg.angry_value_add_per_minute;

					if (angry_value >= other_cfg.angry_value_limit)
					{
						role->GetCommonDataParam()->baby_boss_kick_time = now_sec + other_cfg.delay_kick_out_time;
					}

					it->second = 0;
					BossFamilyManager::Instance().SendBabyBossRoleInfo(role);
				}
			}
		}
	}
}
