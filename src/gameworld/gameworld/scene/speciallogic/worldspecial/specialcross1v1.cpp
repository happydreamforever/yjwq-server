#include "specialcross1v1.hpp"
#include "obj/character/role.h"
#include "protocal/msgactivity.hpp"
#include "protocal/msgfight.h"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "engineadapter.h"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"
#include "internalcomm.h"
#include "gamelog.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/event/eventhandler.hpp"
#include "other/cross/rolecross.h"

SpecialCross1v1::SpecialCross1v1(Scene *scene)
	: SpecialLogic(scene), m_inited(false), m_finish(false), m_fight_start(false), m_fight_start_time(0), m_fight_end_time(0)
{

}

SpecialCross1v1::~SpecialCross1v1()
{

}

void SpecialCross1v1::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (!m_inited)
	{
		m_inited = true;

		m_fight_start_time = m_scene->GetCreateTime() + Cross1V1CommonConfig::Instance().GetFightWaitTime() + 3;
		m_fight_end_time = m_scene->GetCreateTime() + CROSS_ACTIVITY_1V1_BATTLE_TIME_S;
	}
	
	if (m_finish)
	{
		return;
	}

	unsigned int now = (unsigned int)now_second;
	if (m_fight_start_time > 0 && now >= m_fight_start_time)
	{
		this->OnFightStart();
	}

	if (m_fight_end_time > 0 && now >= m_fight_end_time)
	{
		this->OnFightTimeout();
	}
}

void SpecialCross1v1::OnAttack(Character *cha, ObjID enemy_id, int delta_hp)
{
	if (!m_fight_start)
	{
		return;
	}

	if (NULL == cha) return;

	if (Obj::OBJ_TYPE_ROLE != cha->GetObjType()) return;

	Role *attack_role = m_scene->GetPrincipal(enemy_id);
	if (NULL == attack_role) return;

	for (int i = 0; i < FIGHTER_COUNT; ++i)
	{
		if (m_fighter_list[i].role_userid == attack_role->GetUserId())
		{
			m_fighter_list[i].hurt += (-delta_hp);
		}
	}
}

void SpecialCross1v1::OnCharacterDie(Character *dead_cha, ObjID killer_objid)
{
	if (!m_fight_start || m_finish)
	{
		return;
	}

	if (NULL == dead_cha) return;

	if (Obj::OBJ_TYPE_ROLE != dead_cha->GetObjType()) return;

	Role *dead_role = (Role *)dead_cha;
	Role *winner = NULL;

	for (int i = 0; i < FIGHTER_COUNT; ++i)
	{
		if (INVALID_USER_ID != m_fighter_list[i].role_userid && 
			m_fighter_list[i].role_userid != dead_role->GetUserId())
		{
			// 找到了胜利者
			winner = this->GetRole(i);
			if (NULL != winner)
			{
				this->OnFightResult("die", winner, true, dead_role);
			}

			this->SyncResultToCross(i);

			break;
		}
	}

	this->OnFightResult("die", dead_role, false, winner);

	m_finish = true;
}

void SpecialCross1v1::OnRoleEnterScene(Role *role)
{
	if (m_finish)	// 开始了不让进
	{
		return;
	}

	if (NULL == role) return;
	
	for (int i = 0; i < FIGHTER_COUNT; ++i)
	{
		if (m_fighter_list[i].role_userid == role->GetUserId())
		{
			m_fighter_list[i].role_obj_id = role->GetId();
			break;
		}

		if (INVALID_USER_ID == m_fighter_list[i].role_userid && 
			role->GetRoleCross()->GetCrossOriginalUniqueUserID() == LongLongToUniqueUserID(m_fighter_list[i].uuid))
		{
			m_fighter_list[i].role_obj_id = role->GetId();
			m_fighter_list[i].role_userid = role->GetUserId();
			m_fighter_list[i].start_hp = role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);

			gamelog::g_log_debug.printf(LL_DEBUG, "role[%d,%s] enter 1v1[%d]",
				UidToInt(role->GetUserId()), role->GetName(), m_scene->GetSceneKey());
			break;
		}
	}
}

void SpecialCross1v1::OnRoleLeaveScene(Role *role, bool is_logout)
{
	if (NULL == role) return;

	if (role->IsAlive())
	{
		//role->Recover();
	}
	else
	{
		role->ReAlive(100, 100);
	}

	// 把需要同步的个人信息同步回原服
	{
		if (is_logout)
		{
			long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
			SyncUserInfoOnBack *info = ActivityShadow::Instance().GetCrossUserInfoOnBack(uuid);

			if (NULL != info && info->cost_gold_in_cross > 0)
			{
				int use_gold = info->cost_gold_in_cross;
				info->cost_gold_in_cross = 0;

				static crossgameprotocal::GameCrossCommonInfoSync cis;
				cis.uuid = uuid;
				cis.has_use_gold = use_gold;
				InternalComm::Instance().SendToCross((const char*)&cis, sizeof(cis));
			}

			ActivityShadow::Instance().DeleteCrossUserInfoOnBack(uuid); // 用完即移除
		}
	}

	role->BackToOriginalServer();

	if (!m_fight_start || m_finish)
	{
		return;
	}

	Role *winner = NULL;

	for (int i = 0; i < FIGHTER_COUNT; ++i)
	{
		if (INVALID_USER_ID != m_fighter_list[i].role_userid && 
			m_fighter_list[i].role_userid != role->GetUserId())
		{
			// 找到了胜利者
			winner = this->GetRole(i);
			if (NULL != winner)
			{
				this->OnFightResult("leave", winner, true, role);
			}

			this->SyncResultToCross(i);

			break;
		}
	}

	this->OnFightResult("leave", role, false, winner);

	m_finish = true;
}

bool SpecialCross1v1::SpecialCanPerformSkill(Role *role)
{
	if (m_fight_start)
	{
		return true;
	}

	return false;
}

Role * SpecialCross1v1::GetRole(int index)
{
	if (index < 0 || index >= FIGHTER_COUNT)
	{
		return NULL;
	}

	Obj *obj = m_scene->GetObj(m_fighter_list[index].role_obj_id);
	if (NULL != obj && Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		Role *role = (Role*)obj;
		if (m_fighter_list[index].role_userid == role->GetUserId()) 
		{
			return role;
		}
	}

	return NULL;
}

void SpecialCross1v1::OnFightResult(const char *reason, Role *role, bool is_win, Role *op_role)
{
	if (NULL == role) return;
	EventHandler::Instance().OnCoss1v1FightResult(role, is_win);

	int uid = UidToInt(role->GetUserId());
	std::set<int>::iterator iter = m_reward_set.find(uid);

	if (iter != m_reward_set.end())
	{
		return;
	}

	m_reward_set.insert(uid);

// 	int got_score = 0, got_honor = 0;
// 	role->GetRoleActivity()->On1v1FightResult(is_win, &got_score, &got_honor);
// 
// 	gglobalprotocal::Add1v1FightResult fs;
// 	fs.win_this_week = role->GetRoleActivity()->Get1v1WinCountWeek();
// 	fs.lose_this_week = role->GetRoleActivity()->Get1v1LoseCountWeek();
// 	fs.record.result = (is_win ? 1 : 0);
// 	fs.record.uid = UidToInt(role->GetUserId());
// 	fs.record.add_score = got_score;
// 	fs.record.add_honor = got_honor;
// 
// 	if (NULL != op_role)	// 有对手才有对战记录
// 	{
// 		fs.record.oppo_uid = UidToInt(op_role->GetUserId());
// 		SNPRINTF(fs.record.oppo_name, sizeof(fs.record.oppo_name), "%s", op_role->GetName());
// 	}
// 	else
// 	{
// 		fs.record.oppo_uid = 0;
// 		memset(fs.record.oppo_name, 0, sizeof(fs.record.oppo_name));
// 	}
// 
// 	InternalComm::Instance().NetSend(InternalComm::Instance().m_golbal_server_id, (const char*)&fs, sizeof(fs));
}

void SpecialCross1v1::SyncResultToCross(int winner_index)
{
	crossgameprotocal::GameCrossCross1V1FightResult gccfr;
	gccfr.uuid1 = m_fighter_list[0].uuid;
	gccfr.uuid2 = m_fighter_list[1].uuid;

	if (0 == winner_index)
	{
		gccfr.user1_is_win = 1; gccfr.user2_is_win = 0;
		gccfr.winner_left_hp = m_fighter_list[0].start_hp - m_fighter_list[1].hurt;
	}
	else if (1 == winner_index)
	{
		gccfr.user1_is_win = 0; gccfr.user2_is_win = 1;
		gccfr.winner_left_hp = m_fighter_list[1].start_hp - m_fighter_list[0].hurt;
	}
	else
	{
		gccfr.user1_is_win = 0; gccfr.user2_is_win = 0;
		gccfr.winner_left_hp = 0;
	}

	InternalComm::Instance().SendToCross((const char*)&gccfr, sizeof(gccfr));
}

void SpecialCross1v1::OnFightTimeout()
{
	int winner_index = -1;
	int loser_index1 = -1, loser_index2 = -1;

	if (INVALID_USER_ID != m_fighter_list[0].role_userid && INVALID_USER_ID != m_fighter_list[1].role_userid)
	{
		if (m_fighter_list[0].hurt > m_fighter_list[1].hurt)
		{
			winner_index = 0;
			loser_index1 = 1;
		}
		else if (m_fighter_list[1].hurt > m_fighter_list[0].hurt)
		{
			winner_index = 1;
			loser_index1 = 0;
		}
		else
		{
			loser_index1 = 0;
			loser_index2 = 1;
		}
	}
	else if (INVALID_USER_ID != m_fighter_list[0].role_userid && INVALID_USER_ID == m_fighter_list[1].role_userid)
	{
		winner_index = 0;
	}
	else if (INVALID_USER_ID == m_fighter_list[0].role_userid && INVALID_USER_ID != m_fighter_list[1].role_userid)
	{
		winner_index = 1;
	}

	Role *winner = this->GetRole(winner_index);
	Role *loser1 = this->GetRole(loser_index1);
	Role *loser2 = this->GetRole(loser_index2);

	if (NULL != winner)
	{
		this->OnFightResult("fighttimeout", winner, true, (NULL != loser1 ? loser1 : loser2));
	}

	if (NULL != loser1)
	{
		this->OnFightResult("fighttimeout", loser1, false, (NULL != winner ? winner : loser2));
	}

	if (NULL != loser2)
	{
		this->OnFightResult("fighttimeout", loser2, false, (NULL != winner ? winner : loser1));
	}

	this->SyncResultToCross(winner_index);

	m_finish = true;
}

void SpecialCross1v1::OnFightStart()
{
	if (INVALID_USER_ID != m_fighter_list[0].role_userid && INVALID_USER_ID != m_fighter_list[1].role_userid && 
		NULL != this->GetRole(0) && NULL != this->GetRole(1))
	{
		// 两个人都到位了，战斗开始
		Protocol::SCCross1v1FightStart fs;
		m_scene->SendToRole((const char *)&fs, sizeof(fs));

		m_fight_start = true;
		m_fight_start_time = 0;
	}
	else 
	{
		// 开战时间到，只有一个人，这个人直接胜利
		int winner_index = -1;

		if ((INVALID_USER_ID != m_fighter_list[0].role_userid && INVALID_USER_ID == m_fighter_list[1].role_userid) || 
			(NULL != this->GetRole(0) && NULL == this->GetRole(1)))
		{
			winner_index = 0;
		}
		else if ((INVALID_USER_ID == m_fighter_list[0].role_userid && INVALID_USER_ID != m_fighter_list[1].role_userid) || 
			(NULL == this->GetRole(0) && NULL != this->GetRole(1)))
		{
			winner_index = 1;
		}

		Role *winner = this->GetRole(winner_index);
		if (NULL != winner)
		{
			this->OnFightResult("startnobody", winner, true, NULL);
		}

		this->SyncResultToCross(winner_index);

		m_finish = true;
	}
}

bool SpecialCross1v1::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (!m_fight_start)
	{
		return false;
	}

	bool is_enemy = false;

	switch (obj->GetObjType())	
	{
	case Obj::OBJ_TYPE_ROLE:
		{
			Role *target_role = (Role*)obj;

			bool is_friend = (role->GetUserId() == target_role->GetUserId());
			is_enemy = target_role->IsAlive() && !is_friend;
		}
		break;
	}

	return is_enemy;
}

void SpecialCross1v1::OnReady(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	if (m_fight_start || m_finish)
	{
		return;
	}

	for (int i = 0; i < FIGHTER_COUNT; ++i)
	{
		if (m_fighter_list[i].role_userid == role->GetUserId())
		{
			m_fighter_list[i].ready = true;

			break;
		}
	}

	bool all_ready = true;
	for (int i = 0; i < FIGHTER_COUNT; ++i)
	{
		if (!m_fighter_list[i].ready)
		{
			all_ready = false;
			break;
		}
	}

	if (all_ready)
	{
		m_fight_start_time = (unsigned int)(EngineAdapter::Instance().Time());
	}
}

void SpecialCross1v1::OnSetFighterInfo(long long uuid1, long long uuid2)
{
	UNSTD_STATIC_CHECK(FIGHTER_COUNT >= 2);
	
	m_fighter_list[0].uuid = uuid1;
	m_fighter_list[1].uuid = uuid2;
}

bool SpecialCross1v1::SpecialCanSupplyEffect(Role *role, int supply_type)
{
	if (SUPPLY_TYPE_ROLE_HP == supply_type)
	{
		return false;
	}

	return true;
}

bool SpecialCross1v1::CanDestroy()
{
	if (m_fight_start || m_finish)
	{
		return true;
	}

	return false;
}

int SpecialCross1v1::GetSpecialParam(Role *role)
{
	if (NULL != role)
	{
		return role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MP);
	}

	return 0;
}


