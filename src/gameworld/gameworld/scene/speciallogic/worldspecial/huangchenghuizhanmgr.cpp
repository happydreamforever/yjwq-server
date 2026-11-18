#include "huangchenghuizhanmgr.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/monsterreplaceconfig.hpp"
#include "config/activityconfig/huangchenghuizhanconfig.hpp"
#include "monster/monsterpool.h"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "world.h"
#include "scene/scene.h"
#include "protocal/msgrole.h"
#include "effect/skilleffect/effectbuff.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/achieve/title/titleconfig.hpp"
#include <algorithm>

HuangchenghuizhanMgr::HuangchenghuizhanMgr() : m_next_refresh_time(0), m_monster_num(0), m_had_refresh_first_wave_monster(false)
{
	
}

HuangchenghuizhanMgr::~HuangchenghuizhanMgr()
{

}

HuangchenghuizhanMgr & HuangchenghuizhanMgr::Instance()
{
	static HuangchenghuizhanMgr sshz;
	return sshz;
}

void HuangchenghuizhanMgr::OnRoleLogin(Role *role)
{
	//活动结束了，踢人
	if (!ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_HUANGCHENGHUIZHAN))
	{
		const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();
		if (nullptr != role && role->GetScene()->GetSceneID() == other_cfg.sceneid)
		{
			World::GetInstWorld()->GetSceneManager()->GoTo(role, other_cfg.leave_scene_id, -1, other_cfg.leave_pos);
		}
	}
}

void HuangchenghuizhanMgr::OnRoleEnterScene(Role *role)
{
	if (ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_HUANGCHENGHUIZHAN))
	{
		if (role->GetScene()->GetSceneID() == LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg().sceneid)
		{
			this->SyncHuangChengInfoToRole(role);
			this->SendJoinerInfo(role, this->GetJoinerItem(role->GetUID()));
		}
	}
}

HuangchenghuizhanMgr::JoinerItem * HuangchenghuizhanMgr::GetJoinerItem(int uid)
{
	return &m_joiner_item_map[uid];
}

void HuangchenghuizhanMgr::Update(unsigned long interval, time_t now_second)
{
	if (!ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_HUANGCHENGHUIZHAN))
	{
		return;
	}

	//活动开始刷一波怪
	if (!m_had_refresh_first_wave_monster)
	{
		const std::vector<HchzRefreshCfg> &refresh_vec = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetRefreshCfg();
		std::vector<HchzRefreshCfg>::const_iterator iter;
		for (iter = refresh_vec.begin(); refresh_vec.end() != iter; ++iter)
		{
			this->RefreshMonster(iter->monsterid);
		}

		m_had_refresh_first_wave_monster = true;
		this->SyncHuangChengInfoToAll();
	}
}

void HuangchenghuizhanMgr::OnMonsterDie(Monster *monster, Role *killer_role)
{
	if (!ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_HUANGCHENGHUIZHAN))
	{
		return;
	}

	if (NULL == monster)
	{
		return;
	}

	const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();

	if (NULL == monster->GetScene() || monster->GetScene()->GetSceneID() != other_cfg.sceneid)
	{
		return;
	}

	int monsterid = LOGIC_CONFIG->GetReMonsterCfg().GetOrginalWorldLevMonsterId(monster->GetMonsterId());
	if (!LOGIC_CONFIG->GetHuangChengHuiZhanCfg().IsHuangchenghuizhanMonsterId(monsterid))
	{
		return;
	}

	if (nullptr != killer_role)
	{
		long long exp = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetMonsterExp(monsterid);
		if (exp > 0)
		{
			exp *= killer_role->GetLevel() * 12 + 1800;
			killer_role->AddExp(exp, __FUNCTION__);

			JoinerItem *joiner = this->GetJoinerItem(killer_role->GetUID());
			if (nullptr != joiner)
			{
				joiner->add_exp += exp;
				this->SendJoinerInfo(killer_role, joiner);
			}
		}
	}


	--m_monster_num;

	int &monster_count = m_monster_count_map[monsterid];
	if (monster_count > 0)
	{
		--monster_count;
		if (monster_count <= 0)
		{
			this->RefreshMonster(monsterid);
		}

		this->SyncHuangChengInfoToAll();
	}
}

void HuangchenghuizhanMgr::OnActivityStatusChange(int status)
{
	switch (status)
	{
	case ACTIVITY_STATUS_OPEN:
		{
			m_next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
			m_had_refresh_first_wave_monster = false;
			this->SyncHuangChengInfoToAll();
		}
		break;

	case ACTIVITY_STATUS_CLOSE:
		{
			m_next_refresh_time = 0;
			m_monster_num = 0;
			m_had_refresh_first_wave_monster = true;
			this->KillAllMonster();

			this->SyncHuangChengInfoToAll();

			{
				//踢人
				const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();

				Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.sceneid, 0);
				if (nullptr != scene)
				{
					for (UInt32 i = 0; i < scene->RoleNum(); ++i)
					{
						Role *role = scene->GetRoleByIndex(i);
						if (nullptr != role)
						{
							World::GetInstWorld()->GetSceneManager()->GoTo(role, other_cfg.leave_scene_id, -1, other_cfg.leave_pos);
						}
					}
				}
			}

			m_monster_count_map.clear();
			m_joiner_item_map.clear();
		}
		break;
	}
}

void HuangchenghuizhanMgr::KillAllMonster()
{
	const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.sceneid, 0);
	if (NULL == scene)
	{
		return;
	}

	for (UInt32 i = 0; i < scene->MonsterNum(); ++i)
	{
		Monster *monster = scene->GetMonsterByIndex(i);
		if (NULL != monster)
		{
			int monsterid = LOGIC_CONFIG->GetReMonsterCfg().GetOrginalWorldLevMonsterId(monster->GetMonsterId());
			if (LOGIC_CONFIG->GetHuangChengHuiZhanCfg().IsHuangchenghuizhanMonsterId(monsterid))
			{
				monster->ForceSetDead();
			}
		}
	}
}

bool HuangchenghuizhanMgr::IsInHuangChengHuizhan(Role *role)
{
	if (NULL == role) return false;

	const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();

	if (ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_HUANGCHENGHUIZHAN) && 
		role->GetScene()->GetSceneID() == other_cfg.sceneid)
	{
		return true;
	}

	return false;
}

void HuangchenghuizhanMgr::CheckLogDropItem(Role *role, ItemID item_id)
{
	JoinerItem *joiner = this->GetJoinerItem(role->GetUID());
	if (nullptr != joiner)
	{
		if (LOGIC_CONFIG->GetHuangChengHuiZhanCfg().NeedLogItem(item_id))
		{
			int &count = joiner->drop_item_count_map[item_id];
			++count;
			this->SendJoinerInfo(role, joiner);
		}
	}
}

void HuangchenghuizhanMgr::OnRoleLeave(Role *role)
{
	if (nullptr != role)
	{
		const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();

		World::GetInstWorld()->GetSceneManager()->GoTo(role, other_cfg.leave_scene_id, -1, other_cfg.leave_pos);
	}
}

void HuangchenghuizhanMgr::SyncHuangChengInfoToAll()
{
	static Protocol::SCHuangChengHuiZhanInfo cmd;
	cmd.monster_num = m_monster_num;
	cmd.next_refrestime = m_next_refresh_time;
	cmd.list_count = 0;
	for (auto iter = m_monster_count_map.cbegin(); iter != m_monster_count_map.cend(); ++iter)
	{
		cmd.monster_list[cmd.list_count++] = Protocol::SCHuangChengHuiZhanInfo::MonsterCount(iter->first, iter->second);
		if (cmd.list_count >= Protocol::SCHuangChengHuiZhanInfo::MAX_MONSTER_TYPE_COUNT)
		{
			break;
		}
	}

	int send_len = sizeof(cmd) - sizeof(Protocol::SCHuangChengHuiZhanInfo::MonsterCount) * (Protocol::SCHuangChengHuiZhanInfo::MAX_MONSTER_TYPE_COUNT - cmd.list_count);

	World::GetInstWorld()->SendToAllGateway((const char*)&cmd, send_len);
}

void HuangchenghuizhanMgr::SyncHuangChengInfoToRole(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	static Protocol::SCHuangChengHuiZhanInfo cmd;
	cmd.monster_num = m_monster_num;
	cmd.next_refrestime = m_next_refresh_time;
	cmd.list_count = 0;
	memset(cmd.monster_list, 0, sizeof(cmd.monster_list));
	for (auto iter = m_monster_count_map.cbegin(); iter != m_monster_count_map.cend(); ++iter)
	{
		cmd.monster_list[cmd.list_count].monster_id = iter->first;
		cmd.monster_list[cmd.list_count].monster_count = iter->second;
		++cmd.list_count;
		if (cmd.list_count >= Protocol::SCHuangChengHuiZhanInfo::MAX_MONSTER_TYPE_COUNT)
		{
			break;
		}
	}

	int send_len = sizeof(cmd) - sizeof(Protocol::SCHuangChengHuiZhanInfo::MonsterCount) * (Protocol::SCHuangChengHuiZhanInfo::MAX_MONSTER_TYPE_COUNT - cmd.list_count);
	role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(role->GetObserHandle(), (void*)&cmd, send_len);
}

void HuangchenghuizhanMgr::SendJoinerInfo(Role *role, const JoinerItem *joiner)
{
	if (nullptr != role && nullptr != joiner)
	{
		static Protocol::SCHuangChengHuiZhanRoleInfo cmd;
		cmd.add_exp = joiner->add_exp;
		cmd.list_count = 0;
		memset(cmd.drop_list, 0, sizeof(cmd.drop_list));
		for (auto iter = joiner->drop_item_count_map.cbegin(); iter != joiner->drop_item_count_map.cend(); ++iter)
		{
			cmd.drop_list[cmd.list_count].item_id = iter->first;
			cmd.drop_list[cmd.list_count].drop_count = iter->second;
			++cmd.list_count;
			if (cmd.list_count >= Protocol::SCHuangChengHuiZhanRoleInfo::MAX_DROP_TYPE_COUNT)
			{
				break;
			}
		}

		int send_len = sizeof(cmd) - sizeof(Protocol::SCHuangChengHuiZhanRoleInfo::DropCount) * (Protocol::SCHuangChengHuiZhanRoleInfo::MAX_DROP_TYPE_COUNT - cmd.list_count);

		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmd, send_len);
	}
}

void HuangchenghuizhanMgr::RefreshMonster(int monster_id)	//这个参数是替换前的,配置都是替换前的
{
	const HchzOtherCfg &other_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetOtherCfg();
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.sceneid, 0);
	if (NULL == scene)
	{
		return;
	}

	int monsterid = LOGIC_CONFIG->GetReMonsterCfg().GetReMonsterIdByWorldLevel(monster_id);			//这个是替换后的

	const HchzRefreshCfg *refresh_cfg = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetMonsterRefreshCfg(monster_id);
	if (nullptr != refresh_cfg)
	{
		auto *pos_vec = LOGIC_CONFIG->GetHuangChengHuiZhanCfg().GetPosCfg(refresh_cfg->monsterid);
		if (nullptr != pos_vec)
		{
			auto pos_it = pos_vec->cbegin();
			for (int i = 0; i < refresh_cfg->num && pos_it != pos_vec->cend(); ++i, ++pos_it)
			{
				if (MONSTERPOOL->CreateMonster(monsterid, scene, *pos_it, 0, 0, 0, 0, refresh_cfg->drop_equipment))
				{
					int &monster_count = m_monster_count_map[refresh_cfg->monsterid];
					++monster_count;

					++m_monster_num;
				}
			}
		}
	}
}