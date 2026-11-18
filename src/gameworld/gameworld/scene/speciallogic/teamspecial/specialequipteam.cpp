#include "specialequipteam.hpp"
#include "engineadapter.h"
#include "gamecommon.h"
#include "servercommon/errornum.h"
#include "obj/character/role.h"
#include "protocal/msgfight.h"
#include "config/logicconfigmanager.hpp"
#include "other/fb/fbequipconfig.hpp"
#include "internalcomm.h"
#include "world.h"
#include "item/itempool.h"
#include "servercommon/string/gameworldstr.h"
#include "other/route/mailroute.hpp"
#include "other/event/eventhandler.hpp"
#include "other/fb/rolefbequip.hpp"
#include "scene/teamequipfbmanager/teamequipfbmanager.hpp"
#include "friend/teaminfo.hpp"
#include "global/team/teammanager.hpp"
#include "global/team/team.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "protocal/msgfb.h"
#include "obj/character/monster.h"
#include "globalconfig/globalconfig.h"

SpecialEquipTeam::SpecialEquipTeam(Scene *scene) 
	: SpecialLogic(scene), m_is_passed(false), m_is_over(false), m_is_first_enter(true), m_can_jump(false), m_total_monster_num(0),
	m_totall_boss_num(0), m_kill_boss_num(0), m_kill_monster_num(0), m_jumplayer_limit_time(0), m_monster_hp_percent(0), m_team_index(0), m_add_monster_maxhp_per(0)
{
}

SpecialEquipTeam::~SpecialEquipTeam()
{

}

void SpecialEquipTeam::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	this->CheckSceneMonsterStatus(interval, now_second);
}

void SpecialEquipTeam::OnAddObj(Obj *obj)
{
	if (nullptr != obj && Obj::OBJ_TYPE_MONSTER == obj->GetObjType())
	{
		++m_total_monster_num;

		Monster *monster = static_cast<Monster *>(obj);
		if (monster->IsBossMonster())
		{
			++m_totall_boss_num;
		}

		this->SyncSceneLogicInfo();

		Attribute maxhp = monster->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
		Attribute add_maxhp = static_cast<Attribute>(m_add_monster_maxhp_per * ROLE_ATTR_PER * maxhp);
		long long total_maxhp = maxhp + add_maxhp;

		if (total_maxhp > INT_MAX)
		{
			add_maxhp = INT_MAX - maxhp;
		}
		
		monster->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP, add_maxhp);
		monster->ChangeHp(&add_maxhp, true);
	}
}

void SpecialEquipTeam::OnCharacterDie(Character *dead, ObjID killer_id)
{
	if (nullptr == dead)
	{
		return;
	}

	if (Obj::OBJ_TYPE_MONSTER == dead->GetObjType())
	{
		Monster *monster = static_cast<Monster *>(dead);
		
		if (monster->IsBossMonster())
		{
			++m_kill_boss_num;
		}

		++m_kill_monster_num;

		this->SyncSceneLogicInfo();
	}
}

void SpecialEquipTeam::OnRoleEnterScene(Role *role)
{
	TeamEquipFBManager::Instance().OnEnterScene(role, m_scene->GetSceneKey(), m_scene->GetSceneID());

	if (m_is_first_enter)
	{
		m_is_first_enter = false;
		
		const FBEquipJumpLayerCfg *jump_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamJumpCfgBySceneID(m_scene->GetSceneID());
		if (NULL != jump_layer_cfg && jump_layer_cfg->CanJump())
		{
			m_jumplayer_limit_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + jump_layer_cfg->limit_time);
		}

		m_team_index = role->GetTeamInfo()->GetTeamIndex();

		Team *team = TeamManager::Instance().GetTeam(m_team_index);
		if (NULL != team)
		{
			m_add_monster_maxhp_per = GLOBALCONFIG->GetTeamFbMonsterHpPercent(team->GetMemberNum());
		}
		else
		{
			m_add_monster_maxhp_per = GLOBALCONFIG->GetTeamFbMonsterHpPercent(MAX_TEAM_MEMBER_NUM);
		}
	}

	if (m_is_passed)
	{
		bool is_allover = false;

		const FBEquipLayerCfg *cur_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(m_scene->GetSceneID());
		if (nullptr != cur_layer_cfg)
		{
			const int max_layer = LOGIC_CONFIG->GetEquipFBConfig().GetTeamMaxLayer();

			if (cur_layer_cfg->layer >= max_layer)
			{
				is_allover = true;
			}
		}

		role->GetFBEquip()->OnFBFinish(m_is_passed, m_can_jump, is_allover);

		if (m_rewardexp_user_id_set.find(role->GetUserId()) == m_rewardexp_user_id_set.end())
		{
			const FBEquipLayerCfg *equip_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(m_scene->GetSceneID());
			if (NULL != equip_layer_cfg)
			{
				role->AddExp(equip_layer_cfg->pass_exp, "SpecialEquipTeam pass");
				TeamEquipFBManager::Instance().OnAddPassExp(role, m_scene->GetSceneKey(), equip_layer_cfg->pass_exp);

				role->GetFBEquip()->OnTeamPass(equip_layer_cfg->show_layer);

				m_rewardexp_user_id_set.insert(role->GetUserId());
			}
		}
	}
	else
	{
		role->GetFBEquip()->OnFBFinish(m_is_passed, m_can_jump, false);
	}

	this->SyncSceneLogicInfo(role);
}

void SpecialEquipTeam::OnRoleLeaveScene(Role *role, bool is_logout)
{
	TeamEquipFBManager::Instance().OnLeaveScene(role, m_scene->GetSceneKey());
	this->AutoPickFallingItem(role);
}

bool SpecialEquipTeam::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		return false;
	}

	return SpecialLogic::SpecialIsEnemy(role, obj);
}


bool SpecialEquipTeam::SpecialCanTransport(Role *role)
{
	if (m_is_passed) return true;

	return false;
}

bool SpecialEquipTeam::OnTimeout()
{
	if (m_is_passed)
	{
		return true;
	}
	else
	{
		this->OnOver();
		this->DelayKickOutAllRole(2000);

		return true;
	}
}

void SpecialEquipTeam::OnJumpLayerReq(Role *role)
{
	if (NULL == role) return;

	if (NULL != role && m_is_passed && m_can_jump && NULL != m_scene)
	{
		const FBEquipJumpLayerCfg *jump_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamJumpCfgBySceneID(m_scene->GetSceneID());
		if (NULL != jump_layer_cfg)
		{
			int target_scene_id = LOGIC_CONFIG->GetEquipFBConfig().GetTeamSceneIDByLayer(jump_layer_cfg->target_layer);
			if (target_scene_id > 0)
			{
				{	// 跳层通关经验
					int total_pass_exp = 0;
					const FBEquipLayerCfg *equip_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(NULL != m_scene ? m_scene->GetSceneID() : 0);
					if (NULL != equip_layer_cfg)
					{
						for (int i = equip_layer_cfg->layer + 1; i < jump_layer_cfg->target_layer; ++i)
						{
							const FBEquipLayerCfg *temp_equip_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgByLayer(i);
							if (NULL != temp_equip_layer_cfg)
							{
								total_pass_exp += temp_equip_layer_cfg->pass_exp;
							}
						}

						if (total_pass_exp > 0)
						{
							role->AddExp(total_pass_exp, "SpecialEquipTeam JumpLayer");
							TeamEquipFBManager::Instance().OnAddPassExp(role, m_scene->GetSceneKey(), total_pass_exp);
						}
					}
				}

				{	// 发送跳层奖励
					const ItemBase *itembase = ITEMPOOL->GetItem(jump_layer_cfg->gift_item.item_id);
					if (NULL != itembase)
					{
						static MailContentParam contentparam; contentparam.Reset();

						contentparam.item_list[0].item_id = jump_layer_cfg->gift_item.item_id;
						contentparam.item_list[0].is_bind = jump_layer_cfg->gift_item.is_bind ? 1 : 0;
						contentparam.item_list[0].num = jump_layer_cfg->gift_item.num;
						contentparam.item_list[0].invalid_time = itembase->CalInvalidTime();

						int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_equipfb_team_jump_subject);
						int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_equipfb_team_jump_content, 
							LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerBySceneID(m_scene->GetSceneID()), jump_layer_cfg->target_layer, jump_layer_cfg->gift_item.item_id);

						if (length1 > 0 && length2 > 0)
						{
							MailRoute::MailToUser(role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
						}
					}
				}

				{	// 传送
					if (nullptr != role->GetTeamInfo()->GetMyTeam())
					{
						int scene_key = role->GetTeamInfo()->GetMyTeam()->GetTeamSeq();
						World::GetInstWorld()->GetSceneManager()->GoTo(role, target_scene_id, scene_key, jump_layer_cfg->enter_pos);
					}
				}
			}
		}
	}
}

void SpecialEquipTeam::OnAllMonsterDead()
{
	if (!m_is_passed)
	{
		m_is_passed = true;
		m_can_jump = (m_jumplayer_limit_time > 0 && EngineAdapter::Instance().Time() <= m_jumplayer_limit_time);
		this->OnOver();
	}
}

void SpecialEquipTeam::SyncSceneLogicInfo(Role *role)
{
	Protocol::SCFBSceneLogicInfo sli;

	sli.scene_type = m_scene->GetSceneType();
	sli.is_finish = m_is_over ? 1 : 0;
	sli.is_pass = m_is_passed ? 1 : 0;
	sli.time_out_stamp = m_scene->GetSceneTimeOutStamp();
	sli.total_allmonster_num = m_total_monster_num;
	sli.total_boss_num = m_totall_boss_num;
	sli.kill_allmonster_num = m_kill_monster_num;
	sli.kill_boss_num = m_kill_boss_num;
	sli.pass_time_s = this->GetPassTime();
	
	if (role != nullptr)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&sli, sizeof(sli));
	}
	else
	{
		m_scene->SendToRole((const char *)&sli, sizeof(sli));
	}
}

void SpecialEquipTeam::OnOver()
{
	if (!m_is_over)
	{
		m_is_over = true;

		{
			int finish_time = static_cast<int>(EngineAdapter::Instance().Time() - m_scene->GetCreateTime());
			if (m_scene->GetTimeOut() > 0 && finish_time > (int)m_scene->GetTimeOut())
			{
				finish_time = m_scene->GetTimeOut();
			}

			TeamEquipFBManager::Instance().OnLayerFinish(m_scene->GetSceneKey(), m_scene->GetSceneID(), m_is_passed, m_can_jump, finish_time);
		}

		//if (m_is_passed)
		//{
		//	const FBEquipLayerCfg *equip_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(m_scene->GetSceneID());
		//	if (NULL != equip_layer_cfg)
		//	{
		//		for (int i = 0; i < (int)m_scene->RoleNum(); ++ i)
		//		{
		//			Role *role = m_scene->GetRoleByIndex(i);
		//			if (NULL != role)
		//			{
		//				role->AddExp(equip_layer_cfg->pass_exp, "SpecialEquipTeam pass");
		//				TeamEquipFBManager::Instance().OnAddPassExp(role, m_scene->GetSceneKey(), equip_layer_cfg->pass_exp);

		//				role->GetFBEquip()->OnTeamPass(equip_layer_cfg->show_layer);

		//				m_rewardexp_user_id_set.insert(role->GetUserId());
		//			}
		//		}
		//	}
		//}

		this->SyncSceneLogicInfo();
	}
}

bool SpecialEquipTeam::SpecialRelive(Role *role, int realive_type)
{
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
