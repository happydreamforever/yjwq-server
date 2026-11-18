#include "teamequipfbmanager.hpp"
#include "gameworld/world.h"
#include "obj/character/role.h"
#include "scene/scene.h"
#include "engineadapter.h"
#include "internalcomm.h"
#include "servercommon/string/gameworldstr.h"
#include "world.h"
#include "other/fb/rolefbequip.hpp"
#include "gameworld/config/logicconfigmanager.hpp"
#include "other/fb/fbequipconfig.hpp"
#include "protocal/msgfb.h"
#include "other/event/eventhandler.hpp"
#include "global/team/teammanager.hpp"
#include "global/team/team.hpp"
#include "npc/transmit/fbmanager.hpp"

TeamEquipFBManager & TeamEquipFBManager::Instance()
{
	static TeamEquipFBManager tefbm;
	return tefbm;
}

TeamEquipFBManager::TeamEquipFBManager() : m_clear_fb_interval(0)
{

}

TeamEquipFBManager::~TeamEquipFBManager()
{

}

void TeamEquipFBManager::Update(unsigned long interval)
{
	m_clear_fb_interval += interval;

	if (m_clear_fb_interval >= 2000)
	{
		m_clear_fb_interval = 0;

		// 2秒一次，这里只是把场景中的role踢掉，这时场景删除不掉，因为role是延迟删除，删场景留到下一帧

		for (EquipFBTeamMapIt it = m_equipfb_team_map.begin(); it != m_equipfb_team_map.end();)
		{
			EquipFBTeam &teamfb_info = it->second;
			if (teamfb_info.is_allover || teamfb_info.active_number <= 0)
			{
				Team *team = TeamManager::Instance().GetTeam(it->first);
				if (nullptr != team)
				{
					Role *leader_role = team->GetLeader();
					if (nullptr != leader_role)
					{
						EventHandler::Instance().OnPassTeamFb(leader_role, FBManager::FBCT_EQUIP_TEAM_FB, 0);
					}
				}

				World::GetInstWorld()->GetSceneManager()->DestroyTeamEquipFB(it->first, false);

				m_scenekey_to_delete_set.insert(it->first);

				m_equipfb_team_map.erase(it++);
			}
			else
			{
				++ it;
			}
		}
	}
	else
	{
		// 这帧真正删除副本场景
		for (std::set<int>::iterator iter = m_scenekey_to_delete_set.begin(); iter != m_scenekey_to_delete_set.end(); ++iter)
		{
			World::GetInstWorld()->GetSceneManager()->DestroyTeamEquipFB(*iter, true);
		}

		m_scenekey_to_delete_set.clear();
	}
}

void TeamEquipFBManager::OnEnterScene(Role *role, int scene_key, int scene_id)
{
	int total_pass_exp = 0;

	EquipFBTeamMapIt iter = m_equipfb_team_map.find(scene_key);
	if (iter == m_equipfb_team_map.end())
	{
		EquipFBTeam fb_team_info;
		fb_team_info.active_number = 1;
		fb_team_info.user_list[0].user_id = role->GetUserId();
		fb_team_info.user_list[0].user_camp = role->GetCamp();
		role->GetName(fb_team_info.user_list[0].user_name);

		m_equipfb_team_map[scene_key] = fb_team_info;

		role->GetFBEquip()->OnTeamFBMemberEnter(scene_id);
	}
	else
	{
		EquipFBTeam *fb_team = &iter->second;
	
		++ fb_team->active_number;

		for (int i = 0; i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (role->GetUserId() == fb_team->user_list[i].user_id)
			{
				total_pass_exp = fb_team->total_pass_exp_list[i];
				break;
			}

			if (INVALID_USER_ID == fb_team->user_list[i].user_id)
			{
				fb_team->user_list[i].user_id = role->GetUserId();
				fb_team->user_list[i].user_camp = role->GetCamp();
				role->GetName(fb_team->user_list[i].user_name);
				break;
			}
		}

		role->GetFBEquip()->OnTeamFBMemberEnter(scene_id);

		for (int i = 0; i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (role->GetUserId() != fb_team->user_list[i].user_id)
			{
				Role *tmp_role = World::GetInstWorld()->GetSceneManager()->GetRole(fb_team->user_list[i].user_id);
				if (NULL != tmp_role)
				{
					tmp_role->GetFBEquip()->OnTeamFBMemberEnter(scene_id);
				}
			}
		}
	}

	this->SendTotalPassExp(role, total_pass_exp);
}

void TeamEquipFBManager::OnLeaveScene(Role *role, int scene_key)
{
	EquipFBTeamMapIt iter = m_equipfb_team_map.find(scene_key);
	if (iter != m_equipfb_team_map.end())
	{
		-- iter->second.active_number;
	}
}

void TeamEquipFBManager::OnLayerFinish(int scene_key, int scene_id, bool is_pass, bool can_jump, int finish_time)
{
	EquipFBTeamMapIt iter = m_equipfb_team_map.find(scene_key);
	if (iter != m_equipfb_team_map.end())
	{
		EquipFBTeam *fb_team = &iter->second;

		if (false == is_pass)
		{
			iter->second.is_allover = true;
		}
		//else
		//{
		//	this->SyncResultToTeamRank(fb_team, scene_id, finish_time);
		//}

		bool is_pass_all = false;

		const FBEquipLayerCfg *cur_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(scene_id);
		if (nullptr != cur_layer_cfg)
		{
			const int max_layer = LOGIC_CONFIG->GetEquipFBConfig().GetTeamMaxLayer();

			if (cur_layer_cfg->layer >= max_layer)
			{
				is_pass_all = true;
			}
		}

		for (int i = 0; i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(fb_team->user_list[i].user_id);
			if (NULL != role)
			{
				if (role->GetScene() && role->GetScene()->GetSceneID() == scene_id)
				{
					role->GetFBEquip()->OnFBFinish(is_pass, can_jump, is_pass_all || iter->second.is_allover);
				}
			}
		}

		//if (is_pass)
		//{
		//	const FBEquipLayerCfg *equip_layer_cfg = LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(scene_id);
		//	if (NULL != equip_layer_cfg)
		//	{
		//		if (equip_layer_cfg->show_layer >= 10 && 0 == equip_layer_cfg->show_layer % 5)
		//		{
		//			char temp_role_list[256] = {0};
		//			int total_len = 0;

		//			for (int i = 0; i < MAX_TEAM_MEMBER_NUM; ++i)
		//			{
		//				if (INVALID_USER_ID == fb_team->user_list[i].user_id)
		//				{
		//					continue;
		//				}

		//				int tmp_len = SNPRINTF(temp_role_list + total_len, sizeof(temp_role_list) - total_len, "{r;%d;%s;%d} ",
		//						UidToInt(fb_team->user_list[i].user_id), fb_team->user_list[i].user_name, fb_team->user_list[i].user_camp);
		//				total_len += tmp_len;
		//			}

		//			int str_len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_equipfb_team_notice,
		//							temp_role_list, equip_layer_cfg->show_layer);
		//			if (str_len > 0)
		//			{
		//				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, str_len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		//			}
		//		}
		//	}
		//}
	}
}

void TeamEquipFBManager::OnAddPassExp(Role *role, int scene_key, int addexp)
{
	EquipFBTeamMapIt iter = m_equipfb_team_map.find(scene_key);
	if (iter != m_equipfb_team_map.end())
	{
		EquipFBTeam *fb_team = &iter->second;

		for (int i = 0; i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (role->GetUserId() == fb_team->user_list[i].user_id)
			{
				fb_team->total_pass_exp_list[i] += addexp;

				this->SendTotalPassExp(role, fb_team->total_pass_exp_list[i]);

				break;
			}
		}
	}
}

void TeamEquipFBManager::SendTotalPassExp(Role *role, int total_pass_exp)
{
	Protocol::SCEquipFBTotalPassExp tefi;
	tefi.total_pass_exp = total_pass_exp;
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&tefi, sizeof(tefi));
}

void TeamEquipFBManager::SyncResultToTeamRank(EquipFBTeam *fbteam, int scene_id, int finish_time)
{
	//if (NULL == fbteam) return;
	//
	//const FBEquipLayerCfg *layer_cfg =  LOGIC_CONFIG->GetEquipFBConfig().GetTeamLayerCfgBySceneID(scene_id);
	//if (NULL == layer_cfg || layer_cfg->is_mystery) return;							// 神秘层不参与排名

	//static gglobalprotocal::SyncTeamRankInfo rank_info;

	//for (int i = 0; i < MAX_TEAM_MEMBER_NUM; i++)
	//{
	//	rank_info.member_list[i].Reset();
	//}

	//int count = 0;
	//for (int i = 0; i < MAX_TEAM_MEMBER_NUM && count < MAX_TEAM_MEMBER_NUM; ++i)
	//{
	//	if (INVALID_USER_ID == fbteam->user_list[i].user_id)
	//	{
	//		continue;
	//	}

	//	rank_info.member_list[count].uid = UidToInt(fbteam->user_list[i].user_id);
	//	F_STRNCPY(rank_info.member_list[count].user_name, fbteam->user_list[i].user_name, sizeof(rank_info.member_list[count].user_name));
	//	rank_info.member_list[count].camp = fbteam->user_list[i].user_camp;

	//	++count;
	//}

	//rank_info.rank_type = TEAM_RANK_TYPE_EQUIP_FB;
	//rank_info.rank_value = this->GetEquipFBRankValueHelper(layer_cfg->show_layer, finish_time);

	//InternalComm::Instance().NetSend(InternalComm::Instance().m_golbal_server_id, (const char*)&rank_info, sizeof(rank_info));
}

long long TeamEquipFBManager::GetEquipFBRankValueHelper(int layer, int finish_time)
{
	union EquipFBTeamRankValue
	{
		EquipFBTeamRankValue() : val(0) {}

		long long val;

		struct
		{
			int finish_time;			// 所花时间
			int layer;					// 层数
		};
	};

	EquipFBTeamRankValue ll;
	ll.finish_time = 30000 - finish_time;
	ll.layer = layer;

	return ll.val;
}
