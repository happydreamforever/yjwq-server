#include "specialguildfb.hpp"

#include "engineadapter.h"
#include "world.h"

#include "globalconfig/globalconfig.h"
#include "obj/character/monster.h"
#include "obj/otherobj/bigcoinobj.hpp"
#include "obj/otherobj/gatherobj.h"
#include "monster/monsterpool.h"
#include "obj/character/role.h"
#include "other/route/guildroute.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/guildfbconfig.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "protocal/msgfight.h"
#include "protocal/msgfb.h"
#include "other/event/eventhandler.hpp"
#include "global/guild/guild.hpp"
#include "ai/monsterai/specialai/monsteraiguildfbguard.hpp"
#include "other/roleactivity/roleactivity.hpp"

SpecialGuildFb::SpecialGuildFb(Scene *scene)
	: SpecialLogic(scene), m_is_open(false), m_is_pass(false), m_is_finish(false), m_guard_boss_objid(INVALID_OBJ_ID), m_wave_index(0),
	m_wave_enemy_count(0), m_wave_enemy_max(0), m_next_wave_time(0), m_guard_boss_pos_idx(0), m_last_sync_time(0), m_kick_role_time(0)
{

}

SpecialGuildFb::~SpecialGuildFb()
{

}

void SpecialGuildFb::OnRoleEnterScene(Role *role)
{
	{
		role->GetRoleActivity()->SetFirstEnterGuildFb(m_scene->GetSceneKey());
	}

	this->SyncInfoToRole(role, Protocol::SCGuildFBInfo::NOTIFY_REASON_ENTER);

	EventHandler::Instance().OnEnterGuildFb(role);
}

void SpecialGuildFb::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (m_is_open && !m_is_finish)
	{
		if (m_next_wave_time > 0 && now_second >= m_next_wave_time) // 重算每一波的信息 
		{
			m_next_wave_time = 0;
			this->OnWaveStart();
		}

		this->UpdateGuardBossAI();

		if (now_second >= m_last_sync_time + 3) 
		{
			m_last_sync_time = now_second;
			this->SyncInfoToRole(NULL, Protocol::SCGuildFBInfo::NOTIFY_REASON_UPDATE);
		}
	}

	if (m_kick_role_time != 0 && (unsigned int)now_second > m_kick_role_time)
	{
		this->DelayKickOutAllRole();
	}
}

void SpecialGuildFb::OnCharacterDie(Character *dead, ObjID killer_id)
{
	if (NULL == dead) return;

	if (Obj::OBJ_TYPE_MONSTER == dead->GetObjType())
	{
		Monster *monster = (Monster *)dead;

		if (monster->GetId() == m_guard_boss_objid)  // 守卫挂了
		{
			this->OnGuardBossDead();
		}
		else  // 敌人挂了一个
		{
			this->OnEnemyDead();
		}
	}
}

bool SpecialGuildFb::OnTimeout()
{
	// 副本时间结束，但是通过guild来控制的OnGuildFbClose也会调用到
	// 所以这里不返回false给scene::update踢人

	return true;
}

bool SpecialGuildFb::SpecialRelive(Role *role, int realive_type)
{
	// 因为复活点不是使用场景的默认复活点，所以重载了这个函数，仅仅对复活点复活进行处理
	// 复活到这一波的第一个点

	if (Protocol::CSRoleReAliveReq::REALIVE_TYPE_BACK_HOME == realive_type)		
	{
		Posi birth_pos(0, 0);
		if (this->GetCurrWaveFirstPos(&birth_pos))
		{
			if (role->ReAliveTargetScene(m_scene->GetSceneID(), birth_pos))
			{
				return true;
			}
		}
	}

	return false;
}

bool SpecialGuildFb::SpecialIsEnemy(Role *role, Obj *obj)
{
	switch (obj->GetObjType())	
	{
	case Obj::OBJ_TYPE_ROLE:
		{
			return false;
		}
		break;

	case Obj::OBJ_TYPE_MONSTER:
		{
			if (obj->GetId() == m_guard_boss_objid)
			{
				return false;
			}

			Monster *monster = (Monster*)obj;
			return monster->IsAlive();
		}
		break;
	}

	return SpecialLogic::SpecialIsEnemy(role, obj);
}

bool SpecialGuildFb::SpecialIsFriend(Role *role, Obj *obj, bool check_alive)
{
	switch (obj->GetObjType())	
	{
	case Obj::OBJ_TYPE_ROLE:
		{
			Role *friend_role = (Role*)obj;
			return (!check_alive || friend_role->IsAlive());
		}
		break;

	case Obj::OBJ_TYPE_MONSTER:
		{
			return false;
		}
		break;
	}

	return SpecialLogic::SpecialIsFriend(role, obj, check_alive);
}

void SpecialGuildFb::OnGuildFbOpen()
{
	m_is_open = true;

	m_is_pass = false;
	m_is_finish = false;

	m_guard_boss_objid = INVALID_OBJ_ID;
	
	m_wave_index = 0;
	m_wave_enemy_count = 0;
	m_wave_enemy_max = 0;
	m_next_wave_time = EngineAdapter::Instance().Time() + LOGIC_CONFIG->GetGuildFbConfig().GetGuardWaitWaveTime();

	m_guard_boss_pos_idx = 0;

	m_last_sync_time = 0;
}

void SpecialGuildFb::OnGuildFbClose()
{
	this->OnFbFinish(false);
}

bool SpecialGuildFb::GetCurrWaveFirstPos(Posi *get_pos)
{
	Posi birth_pos(0, 0);
	if (LOGIC_CONFIG->GetGuildFbConfig().GetGuardPathPos(m_wave_index, 0, &birth_pos))
	{
		if (NULL != get_pos) *get_pos = birth_pos;
			
		return true;
	}
	
	return false;
}

bool SpecialGuildFb::GetGuardBossPos(Posi *get_pos)
{
	Obj *obj = m_scene->GetObj(m_guard_boss_objid);
	if (NULL != obj && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
	{
		if (NULL != get_pos) *get_pos = obj->GetPos();

		return true;
	}

	return false;
}

void SpecialGuildFb::OnWaveStart()
{
	{
		// 1、如果是第一波，创建出守卫

		m_guard_boss_pos_idx = 0;

		if (m_wave_index <= 0)
		{
			const int guard_bossid = LOGIC_CONFIG->GetGuildFbConfig().GetGuardBossID();

			Posi birth_pos(0, 0);
			if (LOGIC_CONFIG->GetGuildFbConfig().GetGuardPathPos(0, 0, &birth_pos))
			{
				Monster *monster = MONSTERPOOL->CreateMonster(guard_bossid, m_scene, birth_pos);
				if (NULL != monster)
				{
					m_guard_boss_objid = monster->GetId();
				}
			}
		}
		else 
		{
			// 2、如果不是第一波，重置守卫位置，并加血

			Obj *obj = m_scene->GetObj(m_guard_boss_objid);
			if (NULL != obj && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
			{
				Monster *guard_boss = (Monster*)obj;

				Posi birth_pos(0, 0);
				if (LOGIC_CONFIG->GetGuildFbConfig().GetGuardPathPos(m_wave_index, 0, &birth_pos))
				{
					guard_boss->ResetPos(birth_pos.x, birth_pos.y);

					{
						MonsterAIBase *ai = guard_boss->GetMonsterAI();
						if (NULL != ai && MonsterInitParam::AITYPE_GUILDFB_GUARD == ai->GetAIType())
						{
							Posi target_pos(0, 0);
							if (LOGIC_CONFIG->GetGuildFbConfig().GetGuardPathPos(m_wave_index, 0, &target_pos)) // 取第一个点作为目标点
							{
								MonsterAIGuildFbGuard *guard_ai = (MonsterAIGuildFbGuard*)ai;
								guard_ai->SetGuardBossTargetPos(target_pos);
							}
						}
					}
				}

				//{
				//	int old_maxhp = guard_boss->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
				//	int new_maxhp = LOGIC_CONFIG->GetGuildFbConfig().GetGuardBossMaxHp(m_wave_index);

				//	if (new_maxhp > old_maxhp && old_maxhp > 0) // 改变最大血量
				//	{
				//		{
				//			int scene_skill_id = GetSkillIDBySceneTypeAndIndex(m_scene->GetSceneType(), 1);

				//			EffectBuff *effect_maxhp = new EffectBuff(INVALID_OBJ_ID, scene_skill_id, 24 * 3600 * 1000, static_cast<char>(1), EffectBase::PRODUCT_METHOD_SCENE_SKILL);
				//			effect_maxhp->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP, new_maxhp - old_maxhp, (new_maxhp - old_maxhp) / old_maxhp);

				//			effect_maxhp->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				//			effect_maxhp->SetClearOnDie(false);

				//			guard_boss->AddEffect(effect_maxhp);
				//		}
				//		
				//		{
				//			int old_hp = guard_boss->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
				//			int new_hp = static_cast<int>((float)old_hp / (float)old_maxhp * new_maxhp);  

				//			int delta_hp = new_hp - old_hp;
				//			if (delta_hp > 0) // 回血 保持同样的血条百分比 
				//			{
				//				guard_boss->ChangeHp(&delta_hp, true);
				//			}
				//		}
				//	}
				//}
			}
		}
	}

	{
		// 3、如果不是第一波，所有人的位置重置回 守卫的位置 

		if (m_wave_index > 0)
		{
			Posi birth_pos(0, 0);
			if (LOGIC_CONFIG->GetGuildFbConfig().GetGuardPathPos(m_wave_index, 0, &birth_pos))
			{
				for (int i = 0; i < static_cast<int>(m_scene->RoleNum()); i++)
				{
					Role *role = m_scene->GetRoleByIndex(i);
					if (NULL != role)
					{
						birth_pos = gamecommon::GetDisRandPos(birth_pos, 5);

						role->ResetPos(birth_pos.x, birth_pos.y);
					}
				}
			}
		}
	}

	{
		// 4、刷新所有的敌人怪物
		
		GuildFbWaveCfg *guildfb_wavecfg = LOGIC_CONFIG->GetGuildFbConfig().GetGuildFbWaveCfg(m_wave_index);
		if (NULL != guildfb_wavecfg)
		{
			m_wave_enemy_max = guildfb_wavecfg->enemy_count;
			m_wave_enemy_count = guildfb_wavecfg->enemy_count;

			for (int i = 0; i < guildfb_wavecfg->enemy_count; i++)
			{
				GuildFbEnemyCfg *enemy_cfg = &guildfb_wavecfg->enemy_list[i];
				if (NULL != enemy_cfg)
				{
					MONSTERPOOL->CreateMonster(enemy_cfg->enemy_monster_id, m_scene, enemy_cfg->birth_pos);
				}
			}
		}
	}

	this->SyncInfoToRole(NULL, Protocol::SCGuildFBInfo::NOTIFY_REASON_UPDATE);
}

void SpecialGuildFb::OnGuardBossDead()
{
	m_guard_boss_objid = INVALID_OBJ_ID;

	this->OnFbFinish(false);
	GuildRoute::Instance().OnGuildFbFinish(m_scene->GetSceneKey(), false);
}

void SpecialGuildFb::OnEnemyDead()
{
	// 1、当前波的怪被干完了，还有新波就继续++，并通知客户端等待下一波的计算
	// 2、当前波的怪被干完了，没有波了，那么就结束副本

	-- m_wave_enemy_count;
	if (m_wave_enemy_count <= 0) 
	{
		++ m_wave_index;
		if (m_wave_index >= LOGIC_CONFIG->GetGuildFbConfig().GetGuardWaveCount())
		{
			this->OnFbFinish(true);
			GuildRoute::Instance().OnGuildFbFinish(m_scene->GetSceneKey(), true);
		}
		else 
		{	
			m_next_wave_time = EngineAdapter::Instance().Time() + LOGIC_CONFIG->GetGuildFbConfig().GetGuardWaitWaveTime();

			this->SyncInfoToRole(NULL, Protocol::SCGuildFBInfo::NOTIFY_REASON_WAIT);
		}
	}
	
	this->SyncInfoToRole(NULL, Protocol::SCGuildFBInfo::NOTIFY_REASON_UPDATE);
}

void SpecialGuildFb::UpdateGuardBossAI()
{
	if (INVALID_OBJ_ID != m_guard_boss_objid)
	{
		Obj *obj = m_scene->GetObj(m_guard_boss_objid);
		if (NULL != obj && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
		{
			GuildFbWaveCfg *guildfb_wavecfg = LOGIC_CONFIG->GetGuildFbConfig().GetGuildFbWaveCfg(m_wave_index);
			if (NULL != guildfb_wavecfg)
			{
				Monster *monster = (Monster*)obj;
				MonsterAIBase *ai = monster->GetMonsterAI();

				if (monster->GetDirDistance() <= 0 && NULL != ai && INVALID_OBJ_ID == ai->GetEnemy()) // 怪物没在走动，并且没敌人
				{
					if (m_guard_boss_pos_idx >= 0 && m_guard_boss_pos_idx < guildfb_wavecfg->guard_pt_count)
					{
						Posi last_target_pos = guildfb_wavecfg->guard_path_ptlist[m_guard_boss_pos_idx];

						Posi dist_pt = last_target_pos - monster->GetPos();
						if (!dist_pt.IsLongerThan(5)) // 已经到达目标点
						{
							++ m_guard_boss_pos_idx;
						}

						if (m_guard_boss_pos_idx < guildfb_wavecfg->guard_pt_count)
						{
							Posi target_pos = guildfb_wavecfg->guard_path_ptlist[m_guard_boss_pos_idx];
							if (MonsterInitParam::AITYPE_GUILDFB_GUARD == ai->GetAIType())
							{
								MonsterAIGuildFbGuard *guard_ai = (MonsterAIGuildFbGuard*)ai;
								guard_ai->SetGuardBossTargetPos(target_pos);
							}
						}
					}
				}
			}
		}
	}
}

void SpecialGuildFb::SyncInfoToRole(Role *role, int reason)
{
	static Protocol::SCGuildFBInfo gfi;
	gfi.notify_reason = reason;
	gfi.curr_wave = m_wave_index;
	gfi.next_wave_time = static_cast<unsigned int>(m_next_wave_time);
	gfi.wave_enemy_count = static_cast<short>(m_wave_enemy_count);
	gfi.wave_enemy_max = static_cast<short>(m_wave_enemy_max);
	gfi.is_pass = (true == m_is_pass);
	gfi.is_finish = (true == m_is_finish);
	gfi.kick_role_time = m_kick_role_time;

	gfi.hp = 0;
	gfi.maxhp = 0;

	if (INVALID_OBJ_ID != m_guard_boss_objid)
	{
		Obj *obj = m_scene->GetObj(m_guard_boss_objid);
		if (NULL != obj && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
		{
			Monster *monster = (Monster*)obj;
			
			gfi.hp = monster->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
			gfi.maxhp = monster->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
		}
	}

	if (NULL == role)
	{
		m_scene->SendToRole((const char*)&gfi, sizeof(gfi));
	}
	else
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sizeof(gfi));
	} 
}

void SpecialGuildFb::OnFbFinish(bool is_pass)
{
	m_is_pass = is_pass;
	m_is_finish = true;

	m_is_open = false;

	m_kick_role_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + LOGIC_CONFIG->GetGuildFbConfig().GetDelayKickTime();
	this->SyncInfoToRole(NULL, Protocol::SCGuildFBInfo::NOTIFY_REASON_FINISH);

	for (int i = 0; i < static_cast<int>(m_scene->MonsterNum()); i++)
	{
		Monster *monster = m_scene->GetMonsterByIndex(i);
		if (NULL != monster)
		{
			monster->ForceSetDead();
		}
	}
}


