#include "specialyaoshoujitanteamfb.hpp"
#include "config/logicconfigmanager.hpp"
#include "other/fb/yaoshoujitanteamfbconfig.hpp"
#include "monster/monsterpool.h"
#include "engineadapter.h"
#include "global/team/team.hpp"
#include "obj/character/role.h"
#include "protocal/msgfb.h"
#include "obj/character/monster.h"
#include "other/event/eventhandler.hpp"
#include "global/team/teammanager.hpp"
#include "item/knapsack.h"
#include "friend/teaminfo.hpp"
#include "other/daycounter/daycounter.hpp"
#include "monster/drop/droppool.hpp"
#include "other/event/eventhandler.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "globalconfig/globalconfig.h"

SpecialYaoShouJiTanTeamFb::SpecialYaoShouJiTanTeamFb(Scene *scene) 
	: SpecialLogic(scene), m_is_init(false), m_is_finish(false), m_is_pass(false), m_mode(0), m_pass_wave(0), m_team_index(0), 
	m_boss_attr_type(0), m_next_calc_boss_attr_time(0), m_add_monster_maxhp_per(0)
{
	for (int i = 0; i < YAOSHOUJITAN_TEAMFB_MAX_ATTR_NUM; ++ i)
	{
		m_role_attrs[i].Reset();
	}
}

SpecialYaoShouJiTanTeamFb::~SpecialYaoShouJiTanTeamFb()
{
	
}

void SpecialYaoShouJiTanTeamFb::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (!m_is_init)
	{
		m_is_init = true;

		m_mode = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetModeBySceneId(m_scene->GetSceneID());
	}

	if (m_is_finish)
	{
		return;
	}

	// do other
	if (m_next_calc_boss_attr_time >= 0 && now_second >= m_next_calc_boss_attr_time)
	{
		const YaoShouJiTanTeamFBModeConfig *mode_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetFbModeCfg(m_mode);
		if (NULL != mode_cfg)
		{
			this->CalcBossAttr();
			m_next_calc_boss_attr_time = static_cast<unsigned int>(now_second) + mode_cfg->change_time_gap;
		}
	}

	this->CheckSceneMonsterStatus(interval, now_second);
}

void SpecialYaoShouJiTanTeamFb::CreateMonster(int mode)
{
	const YaoshoujitanMonsterConfig::WaveConfig *wave_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetWaveCfg(mode, m_pass_wave + 1);
	if (nullptr == wave_cfg) return;

	Attribute add_maxhp = 0;

	if (m_add_monster_maxhp_per > 0)
	{
		const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(wave_cfg->monster_id);
		if (nullptr != monster_param)
		{
			add_maxhp = static_cast<Attribute>(m_add_monster_maxhp_per * ROLE_ATTR_PER * monster_param->hp);
		}
	}

	MONSTERPOOL->CreateMonster(wave_cfg->monster_id, m_scene, wave_cfg->pos, add_maxhp);
	this->SyncSceneLogicInfo();
}

void SpecialYaoShouJiTanTeamFb::OnRoleEnterScene(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	this->CalcRoleAttr(role);

	if (0 == m_team_index)
	{
		m_team_index = role->GetTeamInfo()->GetTeamIndex();

		Team *team = TeamManager::Instance().GetTeam(m_team_index);
		if (nullptr != team)
		{
			m_add_monster_maxhp_per = GLOBALCONFIG->GetTeamFbMonsterHpPercent(team->GetMemberNum());
		}
		else
		{
			m_add_monster_maxhp_per = GLOBALCONFIG->GetTeamFbMonsterHpPercent(MAX_TEAM_MEMBER_NUM);
		}

		this->CreateMonster(m_mode);
	}

	this->SyncSceneLogicInfo();
}

void SpecialYaoShouJiTanTeamFb::OnRoleLeaveScene(Role *role, bool is_logout)
{
	if (nullptr != role)
	{
		this->AutoPickFallingItem(role);
	}
}

bool SpecialYaoShouJiTanTeamFb::OnTimeout()
{
	this->OnFinish(false);
	return true;		// return true, 由finish 延时踢出
}

void SpecialYaoShouJiTanTeamFb::OnAllMonsterDead()
{
	++m_pass_wave;

	const int max_wave = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetWaveCount(m_mode);
	if (m_pass_wave >= max_wave)
	{
		this->OnFinish(true);
	}
	else
	{
		this->CreateMonster(m_mode);
	}
}

void SpecialYaoShouJiTanTeamFb::OnAttack(Character *cha, ObjID enemy_id, int delta_hp)
{
	if (NULL == cha) return;

	Obj *attacker = m_scene->GetObj(enemy_id);
	if (NULL == attacker || !attacker->IsCharactor(attacker->GetObjType())) return;

	int ke_type = this->CalcAttrKe(cha, (Character *)attacker);
	if (KE_1K2 == ke_type && Obj::OBJ_TYPE_MONSTER == cha->GetObjType())  //仅boss被打相克时才加血
	{	
		const YaoShouJiTanTeamFBModeConfig *mode_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetFbModeCfg(m_mode);
		if (NULL != mode_cfg && cha->IsAlive())
		{
			Attribute hp_add_value = Attribute(cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * mode_cfg->boss_js_per / 10000);
			cha->ChangeHp(&hp_add_value, true);
		}
	}
}

int SpecialYaoShouJiTanTeamFb::SpecialRecalcInjure(Character *attacker, Character *injurer, int injure)
{
	int ke_type = this->CalcAttrKe(injurer, attacker);
	if (KE_2K1 == ke_type)  //攻击者克被攻击者
	{
		return injure * 2;
	}
	else if (KE_1K2 == ke_type)
	{
		return 1;
	}
	
	return injure;
}

bool SpecialYaoShouJiTanTeamFb::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		return false;
	}

	return SpecialLogic::SpecialIsEnemy(role, obj);
}

void SpecialYaoShouJiTanTeamFb::OnLeaveFB(Role *role)
{
	if (NULL == role) return;

	if (m_team_index == role->GetTeamInfo()->GetTeamIndex())
	{
		Team *team = TeamManager::Instance().GetTeam(m_team_index);
		if (NULL != team)
		{
			TeamManager::Instance().RemoveTeamMember(role, m_team_index, role->GetUserId());
		}
	}
}

void SpecialYaoShouJiTanTeamFb::OnCharacterDie(Character *dead, ObjID killer_id)
{
	if (nullptr == dead || INVALID_OBJ_ID == killer_id)
	{
		return;
	}

	int free_join_time = 0;

	const YaoShouJiTanTeamFBModeConfig *mode_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetFbModeCfg(m_mode);
	if (mode_cfg != nullptr)
	{
		free_join_time = mode_cfg->free_join_times;
	}

	if (free_join_time <= 0)
	{
		return;
	}

	Obj *obj = m_scene->GetObj(killer_id);
	if (nullptr == obj || Obj::OBJ_TYPE_ROLE != obj->GetObjType())
	{
		return;
	}

	Role *killer_role = static_cast<Role *>(obj);

	if (Obj::OBJ_TYPE_MONSTER == dead->GetObjType())
	{
		Monster *monster = static_cast<Monster *>(dead);

		int monster_id = monster->GetMonsterId();
		Posi monster_pos = monster->GetPos();
		int drop_index = 0;

		if (killer_role->GetTeamInfo()->GetTeamIndex() > 0)
		{
			Team *team = killer_role->GetTeamInfo()->GetMyTeam();
			if (nullptr == team)
			{
				return;
			}

			int member_uid_list[MAX_TEAM_MEMBER_NUM];
			int team_count = team->GetMemberUidList(member_uid_list, MAX_TEAM_MEMBER_NUM);

			for (int i = 0; i < team_count && i < MAX_TEAM_MEMBER_NUM; ++i)
			{
				Role *member_role = m_scene->GetRoleByUID(member_uid_list[i]);
				if (nullptr == member_role) continue;

				//进入即扣除次数，因此进入次数小于等于都可以掉落
				const int join_times = member_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_YAOSHOUJITAN_JOIN_TIMES);
				if (join_times > free_join_time) continue;

				const YaoshoujitanMonsterDropCfg::DropConfig *drop_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetMonsterDropCfg(monster_id, member_role->GetLevel());
				if (nullptr != drop_cfg)
				{
					for (std::vector<int>::const_iterator it = drop_cfg->drop_id_vec.begin(); it != drop_cfg->drop_id_vec.end(); ++it)
					{
						DROPPOOL->DropHelper(*it, m_scene, monster_pos, member_role->GetUserId(), member_role->GetProf(), monster_id, true, true, &drop_index);
					}
				}
			}
		}
	}
}

bool SpecialYaoShouJiTanTeamFb::IsInTeam(int uid)
{
	Team *team = TeamManager::Instance().GetTeam(m_team_index);
	if (NULL == team)
	{
		return false;
	}

	bool is_in_team = NULL != team->GetTeamMember(IntToUid(uid), NULL);
	return is_in_team;
}

void SpecialYaoShouJiTanTeamFb::CalcRoleAttr(Role *role)
{
	if (NULL == role) return;
	if (this->GetRoleAttrType(role) >= ATTR_MIN) return;

	int empty_index = RandomNum(YAOSHOUJITAN_TEAMFB_MAX_ATTR_NUM);
	for (; empty_index < YAOSHOUJITAN_TEAMFB_MAX_ATTR_NUM;)
	{
		if (m_role_attrs[empty_index].IsEmpty())
		{
			break;
		}
		else
		{
			empty_index = (empty_index + 1) % YAOSHOUJITAN_TEAMFB_MAX_ATTR_NUM;
		}
	}

	if (empty_index >= 0 && empty_index < YAOSHOUJITAN_TEAMFB_MAX_ATTR_NUM)
	{
		m_role_attrs[empty_index].uid = role->GetUID();
		int attr = empty_index;  //一定对应
		m_role_attrs[empty_index].attr = attr;
	}
}

void SpecialYaoShouJiTanTeamFb::CalcBossAttr()
{
	++ m_boss_attr_type;
	if (m_boss_attr_type >= ATTR_MAX)
	{
		m_boss_attr_type = ATTR_MIN;
	}

	this->SyncSceneLogicInfo();
}

int SpecialYaoShouJiTanTeamFb::GetRoleAttrType(Role *role)
{
	if (NULL == role) return -1;

	for (int i = 0; i < YAOSHOUJITAN_TEAMFB_MAX_ATTR_NUM; ++ i)
	{
		if (role->GetUID() == m_role_attrs[i].uid)
		{
			return m_role_attrs[i].attr;
		}
	}
	
	return -1;
}

int SpecialYaoShouJiTanTeamFb::CalcAttrKe(Character *be_attack, Character *attacker)
{
	if (NULL == be_attack || NULL == attacker) return KE_NONE;

	if (be_attack->GetObjType() == attacker->GetObjType()) return KE_NONE;

	int be_attack_attr = 0, attacker_attr = 0;
	if (Obj::OBJ_TYPE_ROLE == be_attack->GetObjType())
	{
		Role *role = (Role *)be_attack;
		be_attack_attr = this->GetRoleAttrType(role);	
	}

	if (Obj::OBJ_TYPE_MONSTER == be_attack->GetObjType())
	{
		be_attack_attr = m_boss_attr_type;
	}

	if (Obj::OBJ_TYPE_ROLE == attacker->GetObjType())
	{
		Role *role = (Role *)attacker;
		attacker_attr = this->GetRoleAttrType(role);	
	}

	if (Obj::OBJ_TYPE_MONSTER == attacker->GetObjType())
	{
		attacker_attr = m_boss_attr_type;
	}

	return this->CalcAttrKe(be_attack_attr, attacker_attr);
}

//属性有相克，如：金克木，火克金，水克火，木克水		
int SpecialYaoShouJiTanTeamFb::CalcAttrKe(int attr1, int attr2)
{
	if (attr1 < ATTR_MIN || attr1 >= ATTR_MAX || attr2 < ATTR_MIN || attr2 >= ATTR_MAX)
	{
		return KE_NONE;
	}

	if (1 == attr1 - attr2 || (ATTR_MIN == attr1 && ATTR_MAX - 1 == attr2))
	{
		return KE_1K2;
	}

	else if (1 == attr2 - attr1 || (ATTR_MIN == attr2 && ATTR_MAX - 1 == attr1))
	{
		return KE_2K1;
	}

	else
	{
		return KE_NONE;
	}
}

void SpecialYaoShouJiTanTeamFb::OnFinish(bool is_pass)
{
	if (m_is_finish)
	{
		return;
	}

	m_is_finish = true;
	m_is_pass = is_pass;

	if (m_is_finish && m_is_pass)
	{
		this->PutPassReward();
	}

	this->SyncSceneLogicInfo();

	Team *team = TeamManager::Instance().GetTeam(m_team_index);
	if (team != nullptr)
	{
		Role *leader_role = team->GetLeader();
		if (leader_role != nullptr)
		{
			EventHandler::Instance().OnPassTeamFb(leader_role, FBManager::FBCT_YAOSHOUJITANG_TEAM, m_mode);
		}
	}

	this->DelayKickOutAllRole(5000);
}

void SpecialYaoShouJiTanTeamFb::PutPassReward()
{
	if (!m_is_finish || !m_is_pass)
	{
		return;
	}

	//const YaoShouJiTanTeamFBModeConfig *mode_cfg = LOGIC_CONFIG->GetYaoShouJiTanTeamFbCfg().GetFbModeCfg(m_mode);
	//if (NULL == mode_cfg)
	//{
	//	return;
	//}

	//// 不在本场景里的队员不拿奖励也不扣次数
	//ItemConfigData item_configdata_list[MAX_ATTACHMENT_ITEM_NUM] = {mode_cfg->reward_item1, mode_cfg->reward_item2, mode_cfg->reward_item3};
	//for (int i = 0; i < (int)m_scene->RoleNum(); ++ i)
	//{
	//	Role *temp_role = m_scene->GetRoleByIndex(i);

	//	if (NULL == temp_role || !this->IsInTeam(temp_role->GetUID()))
	//	{
	//		continue;
	//	}

	//	if (temp_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_YAOSHOUJITAN_JOIN_TIMES) < mode_cfg->free_join_times)
	//	{
	//		temp_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_YAOSHOUJITAN_JOIN_TIMES);

	//		temp_role->GetKnapsack()->PutListOrMail(item_configdata_list, PUT_REASON_YAOSHOUJITAN_PASS_REWARD);

	//		EventHandler::Instance().OnPassYsjtTeamFb(temp_role);
	//	}
	//}
}

void SpecialYaoShouJiTanTeamFb::SyncSceneLogicInfo()
{
	static Protocol::SCYsjtTeamFbSceneLogicInfo cmd;

	cmd.time_out_stamp = m_scene->GetSceneTimeOutStamp();
	cmd.scene_type = this->GetSceneType();
	cmd.is_finish = m_is_finish ? 1 : 0;
	cmd.is_pass = m_is_pass ? 1 : 0;
	cmd.pass_wave = m_pass_wave;
	cmd.kill_boss_num = m_is_pass ? 1 : 0;
	cmd.pass_time_s = this->GetPassTime();
	cmd.boss_attr_type = m_boss_attr_type;
	cmd.mode = m_mode;
	memcpy(cmd.role_attrs, m_role_attrs, sizeof(cmd.role_attrs));

	for (int i = 0; i < (int)m_scene->RoleNum(); ++ i)
	{
		Role *temp_role = m_scene->GetRoleByIndex(i);
		if (NULL != temp_role && this->IsInTeam(temp_role->GetUID()))
		{
			EngineAdapter::Instance().NetSend(temp_role->GetNetId(), (const char*)&cmd, sizeof(cmd));
		}
	}

	static Protocol::SCFBSceneLogicInfo sli;

	sli.time_out_stamp = m_scene->GetSceneTimeOutStamp();
	sli.scene_type = m_scene->GetSceneType();
	sli.is_pass = m_is_pass;
	sli.is_finish = m_is_finish;
	sli.pass_time_s = this->GetPassTime();

	m_scene->SendToRole((const char *)&sli, sizeof(sli));
}
