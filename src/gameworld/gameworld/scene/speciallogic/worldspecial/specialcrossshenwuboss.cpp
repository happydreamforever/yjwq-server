#include "specialcrossshenwuboss.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "world.h"
#include "servercommon/noticenum.h"
#include "obj/otherobj/fallingitem.h"
#include "other/cross/rolecross.h"
#include "servercommon/serverconfig/crossshenwubossconfig.hpp"
#include "gameworld/scene/generater/monstergenerater.h"
#include "gameworld/gameworld/internalcomm.h"
#include "gameworld/monster/monsterpool.h"

SpecialCrossShenwuBoss::SpecialCrossShenwuBoss(Scene *scene) : SpecialLogic(scene), m_is_first(true), m_close_act_kickout_timestamp(0)
{

}

SpecialCrossShenwuBoss::~SpecialCrossShenwuBoss()
{

}

void SpecialCrossShenwuBoss::Update(unsigned long interval, time_t now_second)
{
	if (m_is_first)
	{
		m_is_first = false;		

		this->RecalcKickOutTimestamp();
		this->SyncMonsterInfo();
	}

	if (0 != m_close_act_kickout_timestamp && (unsigned int)now_second >= m_close_act_kickout_timestamp)
	{
		UInt32 role_num = m_scene->RoleNum();
		for (UInt32 i = 0; i < role_num; ++i)
		{
			Role *role = m_scene->GetRoleByIndex(i);
			if (nullptr != role)
			{
				role->BackToOriginalServer();
			}
		}
	}
}

void SpecialCrossShenwuBoss::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	this->RecalcKickOutTimestamp();
}

void SpecialCrossShenwuBoss::OnAddObj(Obj *obj)
{
	if (nullptr == obj)
	{
		return;
	}

	if (!m_is_first && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
	{
		Monster *monster = static_cast<Monster *>(obj);

		// 同步boss状态信息
		if (MonsterInitParam::MONSTER_TYPE_BOSS == monster->GetMonsterType())
		{
			static crossgameprotocal::CrossGameCrossShenwuBossStatus ctjbs;

			ctjbs.scene_id = m_scene->GetSceneID();
			ctjbs.boss_count = 0;

			SceneMonsterLogic::MonsterGeneraterList &monster_gen_list = m_scene->GetMonsterLogic()->GetMonsterGenList();

			for (SceneMonsterLogic::MonsterGeneraterListIt it = monster_gen_list.begin(); it != monster_gen_list.end(); ++it)
			{
				if (ctjbs.boss_count >= CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX)
				{
					break;
				}

				MonsterGenerater *monster_generter = *it;

				if (monster->GetMonsterId() == monster_generter->GetMonsterID())
				{
					ctjbs.boss_info_list[ctjbs.boss_count].scene_id = m_scene->GetSceneID();
					ctjbs.boss_info_list[ctjbs.boss_count].monster_id = monster_generter->GetMonsterID();
					ctjbs.boss_info_list[ctjbs.boss_count].status = 1;
					ctjbs.boss_info_list[ctjbs.boss_count].next_refresh_timestamp = 0;

					++ctjbs.boss_count;
					break;
				}
			}

			int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameCrossShenwuBossStatus, boss_info_list) + ctjbs.boss_count * sizeof(ctjbs.boss_info_list[0]);

			InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_ALL, 0, (const char *)&ctjbs, send_len);
		}
	}
}

void SpecialCrossShenwuBoss::OnRoleEnterScene(Role *role)
{
	if (nullptr == role) return;

	Protocol::SCCrossShenwuBossSceneInfo swbsi;

	swbsi.act_end_timestamp = m_close_act_kickout_timestamp;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&swbsi, sizeof(swbsi));
}

void SpecialCrossShenwuBoss::OnRoleLeaveScene(Role *role, bool is_logout)
{
	this->AutoPickFallingItem(role);
}

void SpecialCrossShenwuBoss::OnCharacterDie(Character *dead_cha, ObjID killer_objid)
{
	if (nullptr == dead_cha)
	{
		return;
	}

	if (Obj::OBJ_TYPE_MONSTER == dead_cha->GetObjType())
	{
		Monster *monster = static_cast<Monster *>(dead_cha);

		Obj *obj = m_scene->GetObj(killer_objid);

		if (nullptr != obj && Obj::OBJ_TYPE_ROLE == obj->GetObjType())
		{
			Role *killer_role = static_cast<Role *>(obj);

			// 同步boss状态信息
			if (MonsterInitParam::MONSTER_TYPE_BOSS == monster->GetMonsterType())
			{
				unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

				static crossgameprotocal::CrossGameCrossShenwuBossStatus ctjbs;

				ctjbs.scene_id = m_scene->GetSceneID();
				ctjbs.boss_count = 0;

				SceneMonsterLogic::MonsterGeneraterList &monster_gen_list = m_scene->GetMonsterLogic()->GetMonsterGenList();
				for (SceneMonsterLogic::MonsterGeneraterListIt it = monster_gen_list.begin(); it != monster_gen_list.end(); ++it)
				{
					if (ctjbs.boss_count >= CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX)
					{
						break;
					}

					MonsterGenerater *monster_generter = *it;

					if (monster->GetMonsterId() == monster_generter->GetMonsterID())
					{
						CrossBossStatusInfo &boss_info = ctjbs.boss_info_list[ctjbs.boss_count];

						boss_info.scene_id = m_scene->GetSceneID();
						boss_info.monster_id = monster_generter->GetMonsterID();
						boss_info.status = 0;
						boss_info.next_refresh_timestamp = now_sec + monster_generter->GetMonsterCreaterInterval() / 1000;

						boss_info.kill_info_count = 0;
						boss_info.kill_info_list[boss_info.kill_info_count].killer_server_id = killer_role->GetRoleCross()->GetMergeServerId();
						killer_role->GetName(boss_info.kill_info_list[boss_info.kill_info_count].killer_name);
						boss_info.kill_info_list[boss_info.kill_info_count].kill_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
						++boss_info.kill_info_count;

						++ctjbs.boss_count;
						break;
					}
				}

				int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameCrossShenwuBossStatus, boss_info_list) + ctjbs.boss_count * sizeof(ctjbs.boss_info_list[0]);

				InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_ALL, 0, (const char *)&ctjbs, send_len);
			}
		}
	}
}

void SpecialCrossShenwuBoss::OnAttackCalcHurt(Character *cha, ObjID enemy_id, int &delta_hp)
{
	if (nullptr == cha)
	{
		return;
	}

	Obj *enemy_obj = m_scene->GetObj(enemy_id);
	if (nullptr != enemy_obj && Obj::OBJ_TYPE_ROLE == enemy_obj->GetObjType() && Obj::OBJ_TYPE_MONSTER == cha->GetObjType())
	{
		const CrossShenwuBossOtherCfg &other_cfg = CrossShenwuBossConfig::Instance().GetOtherCfg();

		Role *role = static_cast<Role *>(enemy_obj);

		const int cur_weary_val = role->GetRoleCross()->GetCrossShenwuBossWearyVal();
		const int buy_weary_val_limit = role->GetRoleCross()->GetCrossShenwuBossBuyWearyValLimit();
		if (cur_weary_val >= buy_weary_val_limit + other_cfg.free_weary_val_limit)
		{
			delta_hp = 0;
		}
	}
}

void SpecialCrossShenwuBoss::SyncMonsterInfo(unsigned int global_netid)
{
	static crossgameprotocal::CrossGameCrossShenwuBossStatus ctjbs;

	ctjbs.scene_id = m_scene->GetSceneID();
	ctjbs.boss_count = 0;

	SceneMonsterLogic::MonsterGeneraterList &monster_gen_list = m_scene->GetMonsterLogic()->GetMonsterGenList();
	for (SceneMonsterLogic::MonsterGeneraterListIt it = monster_gen_list.begin(); it != monster_gen_list.end(); ++it)
	{
		if (ctjbs.boss_count >= CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX)
		{
			break;
		}

		MonsterGenerater *monster_generter = *it;

		ctjbs.boss_info_list[ctjbs.boss_count].scene_id = m_scene->GetSceneID();
		ctjbs.boss_info_list[ctjbs.boss_count].monster_id = monster_generter->GetMonsterID();

		const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(monster_generter->GetMonsterID());
		if (nullptr == monster_param || MonsterInitParam::MONSTER_TYPE_NORMAL == monster_param->monster_type) continue;

		//只处理一个刷怪点只刷一个怪的情况，否则由配置控制生产，不能地图编辑
		if (monster_generter->GetCurMonsterCount() > 0)
		{
			ctjbs.boss_info_list[ctjbs.boss_count].status = 1;
			ctjbs.boss_info_list[ctjbs.boss_count].next_refresh_timestamp = 0;
		}
		else
		{
			ctjbs.boss_info_list[ctjbs.boss_count].status = 0;
			ctjbs.boss_info_list[ctjbs.boss_count].next_refresh_timestamp = monster_generter->GetMonsterNextFlushTime();
		}

		++ctjbs.boss_count;
	}

	int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameCrossShenwuBossStatus, boss_info_list) + ctjbs.boss_count * sizeof(ctjbs.boss_info_list[0]);

	if (UINT_MAX == global_netid)
	{
		InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_ALL, 0, (const char *)&ctjbs, send_len);
	}
	else
	{
		InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_BY_GLOBAL_NETID, global_netid, (const char *)&ctjbs, send_len);
	}
}

void SpecialCrossShenwuBoss::RecalcKickOutTimestamp()
{
	const CrossShenwuBossOtherCfg &other_cfg = CrossShenwuBossConfig::Instance().GetOtherCfg();

	if (other_cfg.delay_kickout_interval > 0)
	{
		unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		unsigned int zero_timestamp = static_cast<unsigned int>(GetZeroTime(now_sec));
		m_close_act_kickout_timestamp = zero_timestamp + (other_cfg.close_time / 100) * SECOND_PER_HOUR + (other_cfg.close_time % 100) * SECOND_PER_MIN + other_cfg.delay_kickout_interval;

		Protocol::SCCrossShenwuBossSceneInfo swbsi;

		swbsi.act_end_timestamp = m_close_act_kickout_timestamp;

		m_scene->SendToRole((const char *)&swbsi, sizeof(swbsi));
	}
}
