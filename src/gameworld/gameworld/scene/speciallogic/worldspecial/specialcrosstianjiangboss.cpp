#include "specialcrosstianjiangboss.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "world.h"
#include "servercommon/noticenum.h"
#include "obj/otherobj/fallingitem.h"
#include "other/cross/rolecross.h"
#include "servercommon/serverconfig/crosstianjiangbossconfig.hpp"
#include "gameworld/scene/generater/monstergenerater.h"
#include "gameworld/gameworld/internalcomm.h"
#include "gameworld/monster/monsterpool.h"

SpecialCrossTianjiangBoss::SpecialCrossTianjiangBoss(Scene *scene) : SpecialLogic(scene), m_is_sync_monster_info(false), m_next_update_angry_val_timestamp(0)
{

}

SpecialCrossTianjiangBoss::~SpecialCrossTianjiangBoss()
{

}

void SpecialCrossTianjiangBoss::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (!m_is_sync_monster_info)
	{
		m_is_sync_monster_info = true;

		this->SyncMonsterInfo();
	}

	// 踢出
	int role_num = static_cast<int>(m_scene->RoleNum());
	for (int i = 0; i < role_num; ++i)
	{
		Role *role = m_scene->GetRoleByIndex(i);
		if (nullptr != role)
		{
			long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
			UserInfo &user_info = m_user_info_map[uuid];

			if (0 != user_info.kick_out_timestamp && now_second >= user_info.kick_out_timestamp)
			{
				role->BackToOriginalServer();
				continue;
			}
		}
	}

	if (0 == m_next_update_angry_val_timestamp)
	{
		m_next_update_angry_val_timestamp = static_cast<unsigned int>(now_second) + UPDATE_ANGRY_VAL_INTERVAL;
	}

	if (now_second >= m_next_update_angry_val_timestamp)
	{
		m_next_update_angry_val_timestamp = static_cast<unsigned int>(now_second) + UPDATE_ANGRY_VAL_INTERVAL;
		this->UpdateSceneUserAngryVal((unsigned int)now_second);
	}
}

void SpecialCrossTianjiangBoss::OnAddObj(Obj *obj)
{
	if (nullptr == obj)
	{
		return;
	}

	if (m_is_sync_monster_info && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
	{
		Monster *monster = static_cast<Monster *>(obj);

		// 同步boss状态信息
		if (MonsterInitParam::MONSTER_TYPE_BOSS == monster->GetMonsterType())
		{
			static crossgameprotocal::CrossGameCrossTianjiangBossStatus ctjbs;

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

			int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameCrossTianjiangBossStatus, boss_info_list) + ctjbs.boss_count * sizeof(ctjbs.boss_info_list[0]);

			InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_ALL, 0, (const char *)&ctjbs, send_len);
		}
	}
}

void SpecialCrossTianjiangBoss::OnRoleEnterScene(Role* role)
{
	if (nullptr == role) return;

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());

	std::map<long long, UserInfo>::iterator it = m_user_info_map.find(uuid);
	if (it != m_user_info_map.end())
	{
		UserInfo &user_info = it->second;
		user_info.update_angry_interval = 0;
		user_info.kick_out_timestamp = 0;
	}
	else
	{
		UserInfo user_info;

		user_info.uuid = uuid;

		m_user_info_map.insert(std::make_pair(uuid, user_info));
	}

	this->SendUserInfo(role);
}

void SpecialCrossTianjiangBoss::OnRoleLeaveScene(Role *role, bool is_logout)
{
	this->AutoPickFallingItem(role);
}

void SpecialCrossTianjiangBoss::OnAttackCalcHurt(Character *cha, ObjID enemy_id, int &delta_hp)
{
	if (nullptr == cha)
	{
		return;
	}

	const CrossTianjiangBossLayerConfig *layer_cfg = CrossTianjiangBossConfig::Instance().GetLayerCfg(m_scene->GetSceneID());
	if (nullptr == layer_cfg || layer_cfg->angry_val_limit <= 0)
	{
		return;
	}

	Obj *enemy_obj = m_scene->GetObj(enemy_id);
	if (nullptr != enemy_obj && Obj::OBJ_TYPE_ROLE == enemy_obj->GetObjType() && Obj::OBJ_TYPE_MONSTER == cha->GetObjType())
	{
		Role *role = static_cast<Role *>(enemy_obj);
		const int angry_val = role->GetRoleCross()->GetCrossTianjiangBossAngryVal();
	
		if (angry_val >= layer_cfg->angry_val_limit)
		{
			delta_hp = 0;
		}
	}
}

void SpecialCrossTianjiangBoss::OnCharacterDie(Character *dead_cha, ObjID killer_objid)
{
	if (nullptr == dead_cha)
	{
		return;
	}
	
	Obj *obj = m_scene->GetObj(killer_objid);
	if (nullptr != obj && Obj::OBJ_TYPE_ROLE == obj->GetObjType() && Obj::OBJ_TYPE_MONSTER == dead_cha->GetObjType())
	{
		Monster *monster = static_cast<Monster*>(dead_cha);
		Role *killer_role = static_cast<Role *>(obj);

		// 同步boss状态信息
		if (MonsterInitParam::MONSTER_TYPE_BOSS == monster->GetMonsterType())
		{
			unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

			static crossgameprotocal::CrossGameCrossTianjiangBossStatus ctjbs;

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

					// 击杀记录
					boss_info.kill_info_count = 0;
					boss_info.kill_info_list[boss_info.kill_info_count].killer_server_id = killer_role->GetRoleCross()->GetMergeServerId();
					killer_role->GetName(boss_info.kill_info_list[boss_info.kill_info_count].killer_name);
					boss_info.kill_info_list[boss_info.kill_info_count].kill_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					++boss_info.kill_info_count;

					++ctjbs.boss_count;
					break;
				}
			}

			int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameCrossTianjiangBossStatus, boss_info_list) + ctjbs.boss_count * sizeof(ctjbs.boss_info_list[0]);

			InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_ALL, 0, (const char *)&ctjbs, send_len);
		}
	}
}

void SpecialCrossTianjiangBoss::UpdateSceneUserAngryVal(unsigned int now_sec)
{
	const CrossTianjiangBossLayerConfig *layer_cfg = CrossTianjiangBossConfig::Instance().GetLayerCfg(m_scene->GetSceneID());
	if (nullptr == layer_cfg || layer_cfg->angry_val_limit <= 0)
	{
		return;
	}

	const CrossTianjiangBossOtherCfg &other_cfg = CrossTianjiangBossConfig::Instance().GetOtherCfg();

	int role_num = static_cast<int>(m_scene->RoleNum());
	for (int i = 0; i < role_num; ++i)
	{
		Role *role = m_scene->GetRoleByIndex(i);
		if (nullptr != role)
		{
			int angary_val = role->GetRoleCross()->GetCrossTianjiangBossAngryVal();
			long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
			UserInfo &user_info = m_user_info_map[uuid];

			if (angary_val >= layer_cfg->angry_val_limit && 0 == user_info.kick_out_timestamp)
			{
				user_info.kick_out_timestamp = now_sec + other_cfg.delay_kickout_times;
				
				this->SendUserInfo(role);
			}
			else
			{
				user_info.update_angry_interval += UPDATE_ANGRY_VAL_INTERVAL;

				if (user_info.update_angry_interval >= SECOND_PER_MIN)
				{
					user_info.update_angry_interval = 0;
					role->GetRoleCross()->AddCrossTianjiangBossAngryVal(layer_cfg->add_angry_val_per_min);

					this->SendUserInfo(role);
				}
			}
		}
	}
}

void SpecialCrossTianjiangBoss::SyncMonsterInfo(unsigned int global_netid)
{
	static crossgameprotocal::CrossGameCrossTianjiangBossStatus ctjbs;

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

		//只处理一个刷怪点只刷一个怪的情况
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

	int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameCrossTianjiangBossStatus, boss_info_list) + ctjbs.boss_count * sizeof(ctjbs.boss_info_list[0]);

	if (UINT_MAX == global_netid)
	{
		InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_ALL, 0, (const char *)&ctjbs, send_len);
	}
	else
	{
		InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_BY_GLOBAL_NETID, global_netid, (const char *)&ctjbs, send_len);
	}
}

void SpecialCrossTianjiangBoss::SendUserInfo(Role *role)
{
	if (nullptr == role) return;
	
	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());

	std::map<long long, UserInfo>::iterator it = m_user_info_map.find(uuid);
	if (it != m_user_info_map.end())
	{
		UserInfo &user_info = it->second;


		static Protocol::SCCrossTianjiangBossAngryInfo ctbai;

		ctbai.uuid = uuid;
		ctbai.angry_val = role->GetRoleCross()->GetCrossTianjiangBossAngryVal();
		ctbai.kick_out_timestamp = user_info.kick_out_timestamp;

		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&ctbai, sizeof(ctbai));
	}
}

