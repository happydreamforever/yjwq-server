#include "specialcrossmultiuserchallenge.hpp"
#include "obj/character/role.h"
#include "obj/otherobj/gatherobj.h"
#include "engineadapter.h"
#include "internalcomm.h"
#include "protocal/msgactivity.hpp"
#include "protocal/msgfight.h"
#include "servercommon/crossdef.hpp"
#include "effect/effectbase.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "servercommon/serverconfig/crossmultiuserchallengeconfig.hpp"
#include "servercommon/userprotocal/msgcrosscommon.h"
#include "other/cross/rolecross.h"

SpecialCrossMultiuserChallenge::SpecialCrossMultiuserChallenge(Scene *scene)
	: SpecialLogic(scene), m_state(CROSS_MULTIUSER_CHALLENGE_MATCH_STATE_READY), m_next_state_time(0), m_delay_kick_time(0), m_return_origin_server_time(0), m_win_side(-1), 
	m_last_user_skill_effect_update_time(0), m_last_stronghold_add_score_time(0)
{
	memset(m_side_score_list, 0, sizeof(m_side_score_list));

	m_next_state_time = EngineAdapter::Instance().Time() + CROSS_MULTIUSER_CHALLENGE_MATCH_READY_TIME_S;
}

SpecialCrossMultiuserChallenge::~SpecialCrossMultiuserChallenge()
{

}

bool SpecialCrossMultiuserChallenge::CanDestroy()
{
	return this->IsFinish();
}

bool SpecialCrossMultiuserChallenge::SpecialCanReAlive(Role *role, int realive_type)
{	
	int real_inverval_ms = CROSS_MULTIUSER_CHALLENGE_RELIVE_INTERVAL_MS;

	return (Protocol::CSRoleReAliveReq::REALIVE_TYPE_BACK_HOME == realive_type &&
		role->GetDeadTime() >= real_inverval_ms);
}

bool SpecialCrossMultiuserChallenge::SpecialRelive(Role *role, int realive_type)
{
	Posi realive_pos = CrossMultiUserChallengeConfig::Instance().GetRelivePos(this->GetRoleSide(role->GetRoleCross()->GetCrossOriginalUniqueUserID()));

	if (!role->ReAlive(100, 100, realive_pos)) return false;

	return true;
}

bool SpecialCrossMultiuserChallenge::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (!this->IsFighting()) return false;

	return this->IsMatchTwoSides(role, obj);
}

bool SpecialCrossMultiuserChallenge::SpecialIsFriend(Role *role, Obj *obj, bool check_alive)
{
	if (!this->IsFighting()) return false;

	return (!this->IsMatchTwoSides(role, obj) && (!check_alive || role->IsAlive()));
}

bool SpecialCrossMultiuserChallenge::IsMatchTwoSides(Obj *obj1, Obj *obj2, bool is_check_alive)
{
	if (obj1->GetId() == obj2->GetId()) return false;

	if (Obj::IsCharactor(obj1->GetObjType()) && Obj::IsCharactor(obj2->GetObjType()))
	{
		Character *chr1 = (Character *)obj1;
		Character *chr2 = (Character *)obj2;

		if (!is_check_alive || (chr1->IsAlive() && chr2->IsAlive()))
		{
			int side1 = -1;
			if (Obj::OBJ_TYPE_ROLE == chr1->GetObjType())
			{
				side1 = this->GetObjSide(chr1->GetId());
			}
				
			if (side1 >= 0 && side1 < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)
			{
				int side2 = -1;
				if (Obj::OBJ_TYPE_ROLE == chr2->GetObjType())
				{
					side2 = this->GetObjSide(chr2->GetId());
				}

				if (side2 >= 0 && side2 < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)
				{
					return (side1 != side2);
				}
			}
		}
	}

	return false;
}

int SpecialCrossMultiuserChallenge::GetSpecialParam(Role *role)
{
	return this->GetRoleSide(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
}

void SpecialCrossMultiuserChallenge::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	unsigned int now = static_cast<unsigned int>(now_second);

	if (!this->IsFinish())
	{
		if (0 != m_next_state_time && now_second >= m_next_state_time)
		{
			++ m_state;
			m_next_state_time = 0;

			this->OnChangeToNextState();
		}
	}
	else
	{
		if (0 != m_return_origin_server_time && now_second >= m_return_origin_server_time)
		{
			m_return_origin_server_time = 0;

			static Protocol::SCReturnOriginalServer ros;
			m_scene->SendToRole((const char*)&ros, sizeof(ros));
		}

		if (0 != m_delay_kick_time && now_second >= m_delay_kick_time)
		{
			m_delay_kick_time = 0;

			this->DelayKickOutAllRole();
		}
	}

	if (this->IsFighting())
	{
		if (now >= m_last_stronghold_add_score_time + CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_ADD_SCORE_INTERVAL)
		{
			int STRONGHOLD_ADD_SCORE = CrossMultiUserChallengeConfig::Instance().GetStrongholdAddScore();

			for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM; i++)
			{
				if (0 <= m_stronghold_info_list[i].owner_side && m_stronghold_info_list[i].owner_side < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)
				{
					this->AddSideScore(m_stronghold_info_list[i].owner_side, STRONGHOLD_ADD_SCORE);
					this->RefreshMultiuserChallengeMatchInfo();
				}
			}

			m_last_stronghold_add_score_time = now;
		}
	}
}

void SpecialCrossMultiuserChallenge::OnRoleEnterScene(Role *role)
{
	if (this->IsFinish()) return;

	CrossMultiUserChallengeUserInfo *user_info = this->GetUserInfo(role);
	if (NULL != user_info)
	{
		user_info->obj_id = role->GetId();

		this->RefreshMultiuserChallengeSelfInfo(role);
		this->RefreshMultiuserChallengeMatchInfo(role);
		this->RefreshMultiuserChallengeMatchState();
	}
}

void SpecialCrossMultiuserChallenge::OnRoleLeaveScene(Role *role, bool is_logout)
{
	CrossMultiUserChallengeUserInfo *user_info = this->GetUserInfo(role);
	if (NULL != user_info)
	{
		user_info->obj_id = INVALID_OBJ_ID;
	}

	role->ClearFightBuffEffect(EffectBase::CLEAR_REASON_LEAVE_SCENE);
	this->RefreshMultiuserChallengeMatchState();
}

void SpecialCrossMultiuserChallenge::OnAttack(Character *cha, ObjID enemy_id, int delta_hp)
{
	if (Obj::OBJ_TYPE_ROLE == cha->GetObjType())
	{
		Role *role = (Role*)cha;
		Obj *enemy_obj = m_scene->GetObj(enemy_id);
		if (NULL != enemy_obj && Obj::OBJ_TYPE_ROLE == enemy_obj->GetObjType())
		{
			Role *enemy_role = (Role*)enemy_obj;

			CrossMultiUserChallengeUserInfo *user_info = this->GetUserInfo(role);
			if (NULL != user_info)
			{
				unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());

				CrossMultiUserChallengeUserInfo::HurtMapIt it = user_info->be_hurt_user_map.find(enemy_role->GetRoleCross()->GetCrossOriginalUniqueUserID());
				if (it != user_info->be_hurt_user_map.end())
				{
					it->second.obj_id = enemy_role->GetId();
					it->second.last_hurt_time = now;
				}
				else
				{
					user_info->be_hurt_user_map[enemy_role->GetRoleCross()->GetCrossOriginalUniqueUserID()] = ChallengeHurtInfo(enemy_role->GetId(), now);
				}
			}
		}
	}
}

void SpecialCrossMultiuserChallenge::OnCharacterDie(Character *dead, ObjID killer_id)
{
	UniqueUserID killer_unique_user_id;

	Role *kill_role = m_scene->GetPrincipal(killer_id);
	if (NULL != kill_role && Obj::OBJ_TYPE_ROLE == dead->GetObjType())
	{
		killer_unique_user_id = kill_role->GetRoleCross()->GetCrossOriginalUniqueUserID();

		{
			CrossMultiUserChallengeUserInfo *kill_user_info = this->GetUserInfo(kill_role);
			if (NULL != kill_user_info)
			{
				++ kill_user_info->kills;

				int KILL_ADD_SCORE = CrossMultiUserChallengeConfig::Instance().GetKillAddScore();

				int side = this->GetRoleSide(kill_role->GetRoleCross()->GetCrossOriginalUniqueUserID());
				if (0 <= side && side < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)
				{
					this->AddSideScore(side, KILL_ADD_SCORE);
				}
			}

			this->RefreshMultiuserChallengeSelfInfo(kill_role);
			this->RefreshMultiuserChallengeMatchInfo();
		}
	}

	if (Obj::OBJ_TYPE_ROLE == dead->GetObjType())
	{
		Role *dead_role = (Role*)dead;

		CrossMultiUserChallengeUserInfo *dead_user_info = this->GetUserInfo(dead_role);
		if (NULL != dead_user_info)
		{
			++ dead_user_info->dead;

			unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
			for (CrossMultiUserChallengeUserInfo::HurtMapIt it = dead_user_info->be_hurt_user_map.begin(), end = dead_user_info->be_hurt_user_map.end(); it != end; ++ it)
			{
				if (it->first != killer_unique_user_id && it->second.last_hurt_time + CROSS_MULTIUSER_CHALLENGE_MATCH_ASSIST_TIME_LIMIT >= now)
				{
					CrossMultiUserChallengeUserInfo *assist_user_info = this->GetUserInfo(it->first);
					if (NULL != assist_user_info)
					{
						++ assist_user_info->assist;

						Obj *assist_obj = m_scene->GetObj(it->second.obj_id);
						if (NULL != assist_obj && Obj::OBJ_TYPE_ROLE == assist_obj->GetObjType())
						{
							Role *assist_role = (Role*)assist_obj;
							this->RefreshMultiuserChallengeSelfInfo(assist_role);
						}
					}
				}
			}

			dead_user_info->be_hurt_user_map.clear();
		}

		this->RefreshMultiuserChallengeSelfInfo(dead_role);
	}
}

void SpecialCrossMultiuserChallenge::OnMatchStart(crossgameprotocal::CrossGameCrossMultiuserChallengeStartMatch *cgcmcsm)
{
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		m_side_user_list[i].obj_id = INVALID_OBJ_ID;
		m_side_user_list[i].unique_user_id = LongLongToUniqueUserID(cgcmcsm->user_info_list[i].uuid);
		F_STRNCPY(m_side_user_list[i].user_name, cgcmcsm->user_info_list[i].user_name, sizeof(m_side_user_list[i].user_name));
		m_side_user_list[i].level = cgcmcsm->user_info_list[i].level;
		m_side_user_list[i].prof = cgcmcsm->user_info_list[i].prof;
		m_side_user_list[i].sex = cgcmcsm->user_info_list[i].sex;
		m_side_user_list[i].challenge_score = cgcmcsm->user_info_list[i].challenge_score;
		m_side_user_list[i].challenge_exp = cgcmcsm->user_info_list[i].challenge_exp;
		m_side_user_list[i].challenge_level = cgcmcsm->user_info_list[i].challenge_level;
		m_side_user_list[i].match_total_count = cgcmcsm->user_info_list[i].match_total_count;
		m_side_user_list[i].match_win_count = cgcmcsm->user_info_list[i].match_win_count;
		m_side_user_list[i].mvp_count = cgcmcsm->user_info_list[i].mvp_count;
	}

	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM; i++)
	{
		m_stronghold_info_list[i].Reset();
	}

	int STRONGHOLD_GATHER_ID = CrossMultiUserChallengeConfig::Instance().GetStrongholdGatherId();
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM; i++)
	{
		Posi pos = CrossMultiUserChallengeConfig::Instance().GetStrongholdPos(i);
		GatherObj *gather_obj = new GatherObj();
		gather_obj->SetPos(pos);
		gather_obj->Init(NULL, STRONGHOLD_GATHER_ID, CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_GATHER_TIME_MS, 0, false);

		m_scene->AddObj(gather_obj);

		m_stronghold_info_list[i].gather_objid = gather_obj->GetId();
	}
}

void SpecialCrossMultiuserChallenge::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	if (NULL == role) return;

	int STRONGHOLD_GATHER_ID = CrossMultiUserChallengeConfig::Instance().GetStrongholdGatherId();
	if (STRONGHOLD_GATHER_ID == gather_id)
	{
		int stronghold_index = -1;
		for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM; i++)
		{
			if (m_stronghold_info_list[i].gather_objid == obj_id)
			{
				stronghold_index = i;
				break;
			}
		}

		if (stronghold_index < 0 || stronghold_index >= CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM) return;

		int side = this->GetRoleSide(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
		if (side == m_stronghold_info_list[stronghold_index].owner_side) return;

		m_stronghold_info_list[stronghold_index].owner_side = side;

		CrossMultiUserChallengeUserInfo *user_info = this->GetUserInfo(role);
		if (NULL != user_info)
		{
			++ user_info->occupy;
			this->RefreshMultiuserChallengeSelfInfo(role, user_info);
		}

		int OCCUPY_ADD_SCORE = CrossMultiUserChallengeConfig::Instance().GetOccupyAddScore();
		this->AddSideScore(side, OCCUPY_ADD_SCORE);

		this->RefreshMultiuserChallengeMatchInfo();
	}
}

void SpecialCrossMultiuserChallenge::ForceNextState()
{
	if (!this->IsFinish())
	{
		m_next_state_time = EngineAdapter::Instance().Time();
	}
}

void SpecialCrossMultiuserChallenge::SendSideMemberPosToRole(Role * role)
{
	int side = this->GetRoleSide(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	if (side < 0 || side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX) return;

	Protocol::SCMultiuserChallengeTeamMemberPosList mctmpl;
	mctmpl.member_count = 0;

	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT && mctmpl.member_count < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT; ++ i)
	{
		int locate_idx = side * CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT + i;
		ObjID obj_id = m_side_user_list[locate_idx].obj_id;

		Obj *obj = m_scene->GetObj(obj_id);
		if (NULL != obj && Obj::OBJ_TYPE_ROLE == obj->GetObjType())
		{
			Role *role = (Role*)obj;
			if (NULL != role) 
			{
				Posi pos = role->GetPos();
				mctmpl.member_list[mctmpl.member_count].dir = role->GetDir();
				mctmpl.member_list[mctmpl.member_count].role_id = UidToInt(role->GetUserId());
				mctmpl.member_list[mctmpl.member_count].obj_id = role->GetId();
				mctmpl.member_list[mctmpl.member_count].reserved = 0;
				mctmpl.member_list[mctmpl.member_count].is_leave_scene = 0;
				mctmpl.member_list[mctmpl.member_count].pos_x = pos.x;
				mctmpl.member_list[mctmpl.member_count].pos_y = pos.y;
				mctmpl.member_list[mctmpl.member_count].dir = role->GetDir();
				mctmpl.member_list[mctmpl.member_count].distance = role->GetDirDistance();
				mctmpl.member_list[mctmpl.member_count].move_speed = role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED);
				++ mctmpl.member_count;
			}
		}
	}

	int len = sizeof(mctmpl) - sizeof(mctmpl.member_list[0]) * (CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT - mctmpl.member_count);
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&mctmpl, len);
}

void SpecialCrossMultiuserChallenge::OnChangeToNextState()
{
	switch (m_state)
	{
	case CROSS_MULTIUSER_CHALLENGE_MATCH_STATE_FIGHTING:
		{
			m_next_state_time = EngineAdapter::Instance().Time() + CROSS_MULTIUSER_CHALLENGE_MATCH_FIGHT_TIME_S;
			this->RefreshMultiuserChallengeMatchState();

		}
		break;

	case CROSS_MULTIUSER_CHALLENGE_MATCH_STATE_FINISH:
		{
			int win_side = -1;
			if (m_side_score_list[CROSS_MULTIUSER_CHALLENGE_SIDE_0] != m_side_score_list[CROSS_MULTIUSER_CHALLENGE_SIDE_1])
			{
				win_side = (m_side_score_list[CROSS_MULTIUSER_CHALLENGE_SIDE_0] > m_side_score_list[CROSS_MULTIUSER_CHALLENGE_SIDE_1] ? CROSS_MULTIUSER_CHALLENGE_SIDE_0 : CROSS_MULTIUSER_CHALLENGE_SIDE_1);
			}

			this->OnFinish(win_side);
			this->RefreshMultiuserChallengeMatchState();
		}
		break;
	}
}

void SpecialCrossMultiuserChallenge::OnFinish(int win_side)
{
	if (-1 != win_side && (win_side < 0 || win_side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)) return;		// -1表示平局

	m_state = CROSS_MULTIUSER_CHALLENGE_MATCH_STATE_FINISH;
	m_next_state_time = 0;
	m_return_origin_server_time = EngineAdapter::Instance().Time() + CROSS_MULTIUSER_CHALLENGE_MATCH_DELAY_KICK_TIME_S;
	m_delay_kick_time = m_return_origin_server_time + 5;
	m_win_side = win_side;

	static crossgameprotocal::GameCrossCrossMultiuserChallengeMatchResult gccmcmr;
	gccmcmr.match_key = m_scene->GetSceneKey();
	gccmcmr.win_side = win_side;

	int side_average_score[CROSS_MULTIUSER_CHALLENGE_SIDE_MAX] = {0};
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; ++ i)
	{
		side_average_score[i] = this->CalSideAverageScore(i);
	}

	float max_mvp_value = -1000000.0f;
	UNSTD_STATIC_CHECK(CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT > 0);
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		CrossMultiUserChallengeUserInfo *user_info = &m_side_user_list[i];
		{
			UNSTD_STATIC_CHECK(CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT > 0);

			int side = i / CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT;
			if (side < 0 || side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX) continue;

			int opponent_side = this->GetOpponentSide(side);
			if (opponent_side < 0 || opponent_side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX) continue;

			if (side == win_side)
			{
				float mvp_value = user_info->kills * 0.5f + user_info->assist * 0.2f - user_info->dead * 0.3f + user_info->occupy;
				
				CrossMultiUserChallengeUserInfo *mvp_user_info = this->GetUserInfo(m_mvp_uuid);
				if (NULL == mvp_user_info || mvp_value > max_mvp_value || (mvp_value == max_mvp_value && user_info->kills > mvp_user_info->kills))
				{
					m_mvp_uuid = user_info->unique_user_id;
					max_mvp_value = mvp_value;
				}
			}

			++ user_info->match_total_count;
			if (win_side == side) ++ user_info->match_win_count;

			if (INVALID_OBJ_ID == user_info->obj_id)
			{
				user_info->add_challenge_score = - CROSS_MULTIUSER_CHALLENGE_EXIT_REDUCE_SCORE;
				user_info->challenge_score -= CROSS_MULTIUSER_CHALLENGE_EXIT_REDUCE_SCORE; 
				if (user_info->challenge_score < CROSS_MULTIUSER_CHALLENGE_MIN_SCORE) user_info->challenge_score = CROSS_MULTIUSER_CHALLENGE_MIN_SCORE;
			}
			else
			{
				float perform_add_factor = 2.0f * user_info->kills + 1.0f * user_info->assist + 0.5f * user_info->occupy;

				{
					int add_score = 0;
					if (side == win_side)
					{
						float base = side_average_score[side] + user_info->challenge_score * 2.0f;
						add_score = (int)(perform_add_factor * pow(1.0f * side_average_score[opponent_side] * 3 / (base > 1.0f ? base : 1), 3)) * 2;
					}
					else
					{
						float base = side_average_score[opponent_side] * 3.0f;
						add_score = (int)(perform_add_factor / 2 * pow(1.0f * (side_average_score[side] + user_info->challenge_score * 2) / (base > 1.0f ? base : 1), 3.0f)) * 2;
					}

					if (add_score > 100) add_score = 100;
					user_info->challenge_score += add_score; user_info->add_challenge_score = add_score;
				}
			}
			
			{
				int add_honor = 0;
				if (-1 == win_side)
				{
					add_honor += CrossMultiUserChallengeConfig::Instance().GetDrawAddHonor();
				}
				else if (side == win_side)
				{
					add_honor += CrossMultiUserChallengeConfig::Instance().GetWinAddHonor();
				}
				else
				{
					add_honor += CrossMultiUserChallengeConfig::Instance().GetLoseAddHonor();
				}

				if (m_mvp_uuid == user_info->unique_user_id)
				{
					add_honor += CrossMultiUserChallengeConfig::Instance().GetMvpAddHonor();
				}

				if (user_info->add_challenge_score > 0)
				{
					add_honor += user_info->add_challenge_score * 10;
				}

				user_info->add_honor = add_honor;
			}

			gccmcmr.sync_user_info_list[i].uuid = UniqueUserIDToLongLong(user_info->unique_user_id);
			F_STRNCPY(gccmcmr.sync_user_info_list[i].user_name, user_info->user_name, sizeof(gccmcmr.sync_user_info_list[i].user_name));
			gccmcmr.sync_user_info_list[i].level = user_info->level;
			gccmcmr.sync_user_info_list[i].prof = user_info->prof;
			gccmcmr.sync_user_info_list[i].sex = user_info->sex;
			gccmcmr.sync_user_info_list[i].challenge_score = user_info->challenge_score;
			gccmcmr.sync_user_info_list[i].challenge_exp = user_info->challenge_exp;
			gccmcmr.sync_user_info_list[i].challenge_level = user_info->challenge_level;
			gccmcmr.sync_user_info_list[i].match_total_count = user_info->match_total_count;
			gccmcmr.sync_user_info_list[i].match_win_count = user_info->match_win_count;
			gccmcmr.sync_user_info_list[i].mvp_count = user_info->mvp_count;
			gccmcmr.sync_user_info_list[i].add_challenge_score = user_info->add_challenge_score;
			gccmcmr.sync_user_info_list[i].add_challenge_exp = user_info->add_challenge_exp;
			gccmcmr.sync_user_info_list[i].is_mvp = 0;
			gccmcmr.sync_user_info_list[i].add_honor = user_info->add_honor;
		}
	}
	
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		if (m_mvp_uuid == m_side_user_list[i].unique_user_id)
		{
			++ gccmcmr.sync_user_info_list[i].mvp_count;
			gccmcmr.sync_user_info_list[i].is_mvp = 1;
			break;
		}
	}

	InternalComm::Instance().SendToCross((const char*)&gccmcmr, sizeof(gccmcmr));
}

int SpecialCrossMultiuserChallenge::GetObjSide(ObjID obj_id)
{
	if (INVALID_OBJ_ID == obj_id) return -1;

	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		if (m_side_user_list[i].obj_id == obj_id)
		{
			UNSTD_STATIC_CHECK(CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT > 0);
			return i / CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT;
		}
	}

	return -1;
}

int SpecialCrossMultiuserChallenge::GetRoleSide(const UniqueUserID &uuid)
{
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		if (m_side_user_list[i].unique_user_id == uuid)
		{
			UNSTD_STATIC_CHECK(CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT > 0);
			return i / CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT;
		}
	}

	return -1;
}

void SpecialCrossMultiuserChallenge::RefreshMultiuserChallengeSelfInfo(Role *role, CrossMultiUserChallengeUserInfo *user_info)
{
	if (NULL == user_info)
	{
		user_info = this->GetUserInfo(role);
	}

	if (NULL == user_info) return;

	static Protocol::SCCrossMultiuserChallengeSelfInfoRefresh cmcsir;
	cmcsir.self_side = this->GetRoleSide(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	cmcsir.kills = user_info->kills;
	cmcsir.assist = user_info->assist; 
	cmcsir.dead = user_info->dead;
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cmcsir, sizeof(cmcsir));
}

void SpecialCrossMultiuserChallenge::RefreshMultiuserChallengeMatchInfo(Role *role)
{
	static Protocol::SCCrossMultiuserChallengeMatchInfoRefresh cmcmir;

	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		cmcmir.side_score_list[i] = m_side_score_list[i];
	}

	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_STRONGHOLD_NUM; i++)
	{
		cmcmir.stronghold_list[i].obj_id = m_stronghold_info_list[i].gather_objid;
		cmcmir.stronghold_list[i].owner_side = m_stronghold_info_list[i].owner_side;
	}

	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cmcmir, sizeof(cmcmir));
	}
	else
	{
		m_scene->SendToRole((const char*)&cmcmir, sizeof(cmcmir));
	}
}

void SpecialCrossMultiuserChallenge::RefreshMultiuserChallengeMatchState(Role *role)
{
	static Protocol::SCCrossMultiuserChallengeMatchState cmcms;
	cmcms.match_state = m_state;
	cmcms.win_side = m_win_side;
	cmcms.next_state_time = static_cast<unsigned int>(m_next_state_time);
	
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		cmcms.user_info_list[i].plat_type = static_cast<short>(m_side_user_list[i].unique_user_id.plat_type);
		cmcms.user_info_list[i].obj_id = m_side_user_list[i].obj_id;
		cmcms.user_info_list[i].role_id = UidToInt(m_side_user_list[i].unique_user_id.user_id);
		cmcms.user_info_list[i].prof = m_side_user_list[i].prof;
		cmcms.user_info_list[i].sex	= m_side_user_list[i].sex;
		cmcms.user_info_list[i].kills = m_side_user_list[i].kills;
		cmcms.user_info_list[i].assist = m_side_user_list[i].assist;
		cmcms.user_info_list[i].dead = m_side_user_list[i].dead;
		cmcms.user_info_list[i].occupy = m_side_user_list[i].occupy;
		cmcms.user_info_list[i].origin_score = m_side_user_list[i].challenge_score - m_side_user_list[i].add_challenge_score;
		cmcms.user_info_list[i].add_score = m_side_user_list[i].add_challenge_score;
		cmcms.user_info_list[i].add_honor = m_side_user_list[i].add_honor;
		F_STRNCPY(cmcms.user_info_list[i].name, m_side_user_list[i].user_name, sizeof(cmcms.user_info_list[i].name));

		if (m_side_user_list[i].unique_user_id == m_mvp_uuid) cmcms.user_info_list[i].is_mvp = 1;
		else cmcms.user_info_list[i].is_mvp = 0;
	}

	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cmcms, sizeof(cmcms));
	}
	else
	{
		m_scene->SendToRole((const char*)&cmcms, sizeof(cmcms));
	}
}

CrossMultiUserChallengeUserInfo *SpecialCrossMultiuserChallenge::GetUserInfo(UniqueUserID original_unique_user_id)
{
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX; i++)
	{
		if (m_side_user_list[i].unique_user_id == original_unique_user_id)
		{
			return &m_side_user_list[i];
		}
	}

	return NULL;
}

CrossMultiUserChallengeUserInfo * SpecialCrossMultiuserChallenge::GetUserInfo(Role *role)
{
	return this->GetUserInfo(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
}

void SpecialCrossMultiuserChallenge::AddSideScore(int side, int add_score)
{
	if (side < 0 || side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX) return;

	m_side_score_list[side] += add_score;
	
	if (this->IsFighting())
	{
		int FINISH_MATCH_SCORE = CrossMultiUserChallengeConfig::Instance().GetFinishMatchScore();
		if (m_side_score_list[side] >= FINISH_MATCH_SCORE)
		{
			m_next_state_time = EngineAdapter::Instance().Time();
		}
	}
}

int SpecialCrossMultiuserChallenge::CalSideAverageScore(int side)
{
	if (side < 0 || side >= CROSS_MULTIUSER_CHALLENGE_SIDE_MAX) return 0;

	int average_score = 0;
	for (int i = 0; i < CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT; i++)
	{
		int index = side * CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT + i;

		if (index < 0 || index >= CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX)
		{
			continue;
		}

		average_score += m_side_user_list[index].challenge_score;
	}

	UNSTD_STATIC_CHECK(CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT > 0);

	return average_score / CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT;
}

int SpecialCrossMultiuserChallenge::GetOpponentSide(int side)
{
	if (CROSS_MULTIUSER_CHALLENGE_SIDE_0 == side) return CROSS_MULTIUSER_CHALLENGE_SIDE_1;
	else return CROSS_MULTIUSER_CHALLENGE_SIDE_0;
}

