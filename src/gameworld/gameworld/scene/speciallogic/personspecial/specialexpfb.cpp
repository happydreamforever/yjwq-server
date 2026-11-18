#include "specialexpfb.hpp"
#include "config/logicconfigmanager.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "engineadapter.h"
#include "protocal/msgfight.h"
#include "obj/otherobj/bigcoinobj.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effecthurtinc.hpp"
#include "protocal/msgfb.h"
#include "gameworld/item/itempool.h"
#include "gameworld/other/fb/dailyfbconfig.hpp"
#include <vector>
#include "global/team/team.hpp"
#include "world.h"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "global/usercache/usercache.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "serverlogic.h"
#include "item/knapsack.h"
#include "task/newtaskmanager.h"
#include "other/fb/roledailyfb.hpp"

SpecialExpFB::SpecialExpFB(Scene *scene)
	: SpecialLogic(scene), m_is_finish(false), m_is_pass(false), m_timeout_time(0), m_start_time(0), m_total_allmonster_num(0), m_kill_allmonster_num(0), m_wave(1), 
	m_wave_refresh_count(0), m_team_member_top_level(0), m_member_num(0), m_next_refresh_monster_time(0), m_is_first_enter_enter(0)
{
}

SpecialExpFB::~SpecialExpFB()
{
	for (std::map<int, MemberItem *>::iterator it = m_member_map.begin(); it != m_member_map.end(); it++)
	{
		delete it->second;
	}

	m_member_map.clear();
}

void SpecialExpFB::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (m_is_finish)
	{
		return;
	}

	this->CreateWaveMonsters();
};

void SpecialExpFB::CreateWaveMonsters()
{
	const ExpFbOtherCfg &exp_other_cfg = LOGIC_CONFIG->GetDailyFbCfg().GetExpOtherCfg();

	if (m_total_allmonster_num - m_kill_allmonster_num > exp_other_cfg.start_refresh_monster_count)
	{
		return;
	}

	if (1 == m_wave && m_wave_refresh_count >= exp_other_cfg.fir_wave_refresh_count)
	{
		++m_wave;
		m_wave_refresh_count = 0;
	}
	else if (2 == m_wave && m_wave_refresh_count >= exp_other_cfg.sec_wave_refresh_count)
	{
		++m_wave;
		m_wave_refresh_count = 0;
	}
	else if (m_wave >= exp_other_cfg.total_wave && m_wave_refresh_count >= exp_other_cfg.other_wave_refresh_count)
	{
		return;
	}

	// 延迟5秒刷怪 +3秒的场景进度条时间
	if (EngineAdapter::Instance().Time() - m_start_time <= 8)
	{
		return;
	}
	
	if (0 == m_timeout_time)
	{		
		Role * role = NULL;
		for (std::map<int, MemberItem *>::iterator it = m_member_map.begin(); it != m_member_map.end(); it++)
		{
			role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(it->first));
			if (NULL != role && role->GetLevel() > m_team_member_top_level)
			{
				m_team_member_top_level = role->GetLevel();
			}
		}

		if (m_member_map.size() <= 0) return;

		if (NULL != role && 1 == m_member_map.size() && 1 == role->GetRoleDailyFb()->GetExpFbHistoryEnterTimes())
		{
			m_timeout_time = EngineAdapter::Instance().Time() + exp_other_cfg.first_time_limit;
			m_team_member_top_level = 0;
			m_is_first_enter_enter = 1;
		}
		else
		{
			m_timeout_time = EngineAdapter::Instance().Time() + exp_other_cfg.time_limit;
		}

		this->SyncFBSceneLogicInfoAll();
	}

	const ExpFbWaveItem *wave_item = LOGIC_CONFIG->GetDailyFbCfg().GetExpFbWaveItemCfg(m_team_member_top_level);
	if (NULL == wave_item)
	{
		return;
	}
	
	std::vector<ExpFbWaveMonsterPos> &pos_vec = LOGIC_CONFIG->GetDailyFbCfg().GetExpMonsterPos();

	int pos_count = static_cast<int>(pos_vec.size());
	if (pos_count <= 0)
	{
		return;
	}

	for (int i = 0; i < exp_other_cfg.monster_count; ++i)
	{
		int monster_id = 0;

		if (1 == m_wave)
		{
			monster_id = wave_item->monster_id;
		}
		else if (2 == m_wave)
		{
			monster_id = wave_item->monster_id2;
		}
		else
		{
			monster_id = wave_item->monster_id3;
		}

		MONSTERPOOL->CreateMonster(monster_id, m_scene, pos_vec[i % pos_count].pos);

		m_total_allmonster_num++;
	}

	++m_wave_refresh_count;

	this->SyncFBSceneLogicInfoAll();
}

SpecialExpFB::MemberItem *SpecialExpFB::GetMemberItem(int uid)
{
	std::map<int, MemberItem *>::iterator iter = m_member_map.find(uid);
	if (m_member_map.end() == iter)
	{
		return NULL;
	}

	return iter->second;
}

void SpecialExpFB::OnRoleLeaveScene(Role *role, bool is_logout)
{
	if (NULL == role) return;

	// 前3次保底经验
	{
		if (!is_logout)
		{
			int enter_times = role->GetRoleDailyFb()->GetExpFbHistoryEnterTimes();
			if (enter_times <= 3)
			{
				MemberItem *member_item = this->GetMemberItem(role->GetUID());
				if (NULL != member_item)
				{
					int baodi_exp = LOGIC_CONFIG->GetDailyFbCfg().GetExpBaodiByEnterTimes(enter_times);
					if (member_item->exp < baodi_exp)
					{
						role->AddExp(baodi_exp - member_item->exp, "ExpFB_baodi", Role::EXP_ADD_REASON_EXP_FB_BAODI);
						member_item->exp = baodi_exp;
					}
				}
			}
		}
	}

	m_member_num--;
	role->GetRoleDailyFb()->SetLastQuitFbTime((unsigned int)(EngineAdapter::Instance().Time()));
	this->SyncFBSceneLogicInfoAll();
	this->SyncFBSceneLogicInfo(role->GetUID(), true);

}

void SpecialExpFB::OnRoleEnterScene(Role *role)
{
	if (m_is_finish)
	{
		this->DelayKickOutRole(role, CHANGE_SCENE_REASON_FB_FINISH);
		return;
	}

	if (0 == m_start_time)
	{
		m_start_time = EngineAdapter::Instance().Time();
	}

	MemberItem *member_item = this->GetMemberItem(role->GetUID());
	if (NULL == member_item)
	{
		member_item = new MemberItem();
		member_item->uid = role->GetUID();
		m_member_map[member_item->uid] = member_item;
	}

	this->AddBuff(role);
	
	this->CreateWaveMonsters();

	m_member_num++;
	this->SyncFBSceneLogicInfoAll();
}

void SpecialExpFB::OnCharacterDie(Character *dead, ObjID killer_id)
{
	if (NULL == dead)
	{
		return;
	}

	if (Obj::OBJ_TYPE_MONSTER == dead->GetObjType())
	{
		m_kill_allmonster_num++;

		const ExpFbOtherCfg &exp_other_cfg = LOGIC_CONFIG->GetDailyFbCfg().GetExpOtherCfg();

		Obj *killer_obj = m_scene->GetObj(killer_id);

		if(NULL != killer_obj && Obj::OBJ_TYPE_ROLE == killer_obj->GetObjType())
		{
			Role *killer = m_scene->GetPrincipal(killer_id);
			if (NULL != killer)
			{
				Monster *monster = (Monster *)dead;
				
				int member_num = static_cast<int>(m_member_map.size());

				if (member_num > 1)
				{
					// 其他队员获得额外经验
					long long extra_exp = monster->GetRewardExp();
					extra_exp *= static_cast<long long>(exp_other_cfg.extra_exp_per * ROLE_ATTR_PER);

					for (std::map<int, MemberItem *>::iterator it = m_member_map.begin(); it != m_member_map.end(); it++)
					{
						if (it->first == killer->GetUID())
						{
							continue;
						}

						Role *member_role = m_scene->GetRoleByUID(it->first);
						if (NULL == member_role)
						{
							continue;
						}

						MemberItem *member_item = it->second;
						if (NULL == member_item) continue;

						int add_percent = 0;

						if (1 == member_num)		// 一个人打副本 没有加成--理论上也不会走到这
						{
							add_percent = 0;
						}
						else if (2 == member_num)   // 两人组队 额外加成30%
						{
							add_percent = 30;
						}
						else if (3 == member_num)	// 三人组队 额外加成60%
						{
							add_percent = 60;
						}

						member_role->AddExp(extra_exp, "ExpFB", Role::EXP_ADD_EXP_FB, nullptr, add_percent);
					}
				}

				this->SyncFBSceneLogicInfoAll();
			}
		}


		if (m_wave >= exp_other_cfg.total_wave && m_wave_refresh_count >= exp_other_cfg.other_wave_refresh_count && this->IsAllMonsterDead())
		{
			this->OnExpFBFinish();
		}
	}
}

void SpecialExpFB::OnAddExp(Role *role, long long add_exp, int reason)
{
	if (NULL == role || add_exp < 0) return;

	MemberItem * member_item = this->GetMemberItem(role->GetUID());
	if (NULL == member_item) return;

	member_item->exp += add_exp;
	if (Role::EXP_ADD_REASON_KILL_MONSTER == reason)
	{
		member_item->kill_monster_add_exp += add_exp;
	}

	role->GetRoleDailyFb()->SetExpFbLastExp(member_item->kill_monster_add_exp);
}

bool SpecialExpFB::OnTimeout()
{
	if (EngineAdapter::Instance().Time() >= m_timeout_time)
	{
		this->OnExpFBFinish();
		return false;
	}

	return true;
}

void SpecialExpFB::OnExpFBFinish()
{
	if (m_is_finish)
	{
		return;
	}

	m_is_finish = true;
	
	this->KillAllMonster();
	this->SyncFBSceneLogicInfoAll();

	for (std::map<int, MemberItem *>::iterator it = m_member_map.begin(); it != m_member_map.end(); it++)
	{
		UserCacheNode *user_node = UserCacheManager::Instance().GetUserNode(it->first);
		if (NULL != user_node)
		{
			LOG_QUICK8(gamelog::g_log_quick, LOG_TYPE_EXP_FB, user_node->uid, user_node->user_name, NULL, user_node->level, m_wave, NULL, NULL);
		}
	}

	for (int i = 0; i < (int)m_scene->RoleNum(); ++ i)
	{
		Role *temp_role = m_scene->GetRoleByIndex(i);
		if (NULL != temp_role)
		{
			temp_role->GetTaskManager()->OnPassFB(FBManager::FBCT_DAILY_FB);
		}
	}
}

void SpecialExpFB::OnPayBuff(Role *role)
{
	if (NULL == role) return;

	const ExpFbOtherCfg &exp_other_cfg = LOGIC_CONFIG->GetDailyFbCfg().GetExpOtherCfg();

	MemberItem *member_item = this->GetMemberItem(role->GetUID());
	if (NULL == member_item)
	{
		return;
	}

	if (member_item->buff_times >= exp_other_cfg.max_buff_time)
	{
		role->NoticeNum(errornum::EN_EXP_FB_GUWU_LIMIT);
		return;
	}

	if (member_item->buff_times * exp_other_cfg.buff_add_gongji_per >= 10000)
	{
		role->NoticeNum(errornum::EN_EXP_FB_GUWU_LIMIT);
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->AllGoldMoreThan(exp_other_cfg.buff_cost))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->UseAllGold(exp_other_cfg.buff_cost, "ExpFbGuWuCost"))
	{
		return;
	}

	member_item->buff_times++;
	this->AddBuff(role);
	role->NoticeNum(noticenum::NT_EQUI_EXP_FB_GUWU_SUCC);

	this->SyncFBSceneLogicInfo(role->GetUID());
}

void SpecialExpFB::AddBuff(Role *role)
{
	if (NULL == role) return;

	const ExpFbOtherCfg &exp_other_cfg = LOGIC_CONFIG->GetDailyFbCfg().GetExpOtherCfg();

	MemberItem *member_item = this->GetMemberItem(role->GetUID());
	if (NULL == member_item || member_item->buff_times <= 0)
	{
		return;
	}

	int guwu_per = member_item->buff_times * exp_other_cfg.buff_add_gongji_per;
	if (guwu_per > 10000)
	{
		guwu_per = 10000;
	}

	EffectIncHurt *effect = new EffectIncHurt(role->GetId(), 0, exp_other_cfg.time_limit * 1000, 1, EffectBase::PRODUCT_METHOD_SCENE_SKILL);
	effect->SetIncPercent(guwu_per);
	effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
	role->AddEffect(effect);
}

bool SpecialExpFB::SpecialRelive(Role *role, int realive_type)
{
	if (NULL == role) return false;
	if (Protocol::CSRoleReAliveReq::REALIVE_TYPE_BACK_HOME == realive_type)
	{
		Posi realive_pos;
		int target_scene_id = m_scene->GetTownPoint(role, &realive_pos);
		if (target_scene_id == m_scene->GetSceneID())
		{
			if (role->ReAlive(10, 10, realive_pos)) return true;
		}
	}

	return false;
}

bool SpecialExpFB::SpecialIsEnemy(Role *role, Obj *obj)
{	
	if (NULL == obj || NULL == role) return false;

	if (Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		return false;
	}

	return true;
}

void SpecialExpFB::SyncFBSceneLogicInfoAll()
{
	for (std::map<int, MemberItem *>::iterator it = m_member_map.begin(); it != m_member_map.end(); it++)
	{
		this->SyncFBSceneLogicInfo(it->first);
	}
}

void SpecialExpFB::SyncFBSceneLogicInfo(int uid, bool is_leave)
{
	Role *role = m_scene->GetRoleByUID(uid);
	if (NULL == role)
	{
		return;
	}

	MemberItem *member_item = this->GetMemberItem(uid);
	if (NULL == member_item)
	{
		return;
	}

	static Protocol::SCExpFbInfo cmd; 
	cmd.reset();

	cmd.time_out_stamp = m_timeout_time;
	cmd.scene_type = this->GetSceneType();

	cmd.is_finish = m_is_finish ? 1 : 0;
	if (is_leave) 
	{
		cmd.is_finish = 1;
	}

	cmd.exp = member_item->exp;
	cmd.guwu_times = member_item->buff_times;
	cmd.team_member_num = m_member_num;
	cmd.wave = m_wave;
	cmd.kill_allmonster_num = m_kill_allmonster_num;
	cmd.start_time = m_start_time;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&cmd, sizeof(cmd));
}