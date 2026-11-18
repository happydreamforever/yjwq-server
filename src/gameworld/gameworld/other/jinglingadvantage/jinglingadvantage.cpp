#include "jinglingadvantage.hpp"
#include "jinglingadvantageconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "gameworld/engineadapter.h"
#include "obj/otherobj/gatherobj.h"
#include "obj/character/role.h"
#include "gameworld/world.h"
#include "gameworld/scene/scene.h"
#include "gameworld/item/knapsack.h"
#include "protocal/msgjingling.h"
#include "servercommon/commondata.hpp"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/errornum.h"
#include "other/event/eventhandler.hpp"
#include "config/monsterreplaceconfig.hpp"
#include "other/vip/vip.hpp"
#include "monster/monsterpool.h"

JinglingAdvantage::JinglingAdvantage()
{

}

JinglingAdvantage::~JinglingAdvantage()
{

}

JinglingAdvantage & JinglingAdvantage::Instance()
{
	static JinglingAdvantage obj;
	return obj;
}

void JinglingAdvantage::OnServerStart()
{
	const std::vector<JinglingAdvantageGatherPosCfg> &pos_cfg_vec = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageGatherRandPosCfg();
	for (std::vector<JinglingAdvantageGatherPosCfg>::const_iterator it = pos_cfg_vec.begin(); it != pos_cfg_vec.end(); it++)
	{
		GatherScene &info = m_gather_scene_map[it->scene_id];
		info.scene_id = it->scene_id;
		info.valid_pos_vec.push_back(it->pos);
	}
}

void JinglingAdvantage::OnAdvantageReq(Role *role)
{
	if (NULL != role)
	{
		this->SyncGatherSceneInfo(role);
		this->SynJinglingCountToRole(role);
	}
}

bool JinglingAdvantage::CanGather(Role *role, int gather_id)
{
	const JinglingAdvantageGatherCfg *gather = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageGatherCfg(gather_id);
	if (NULL == gather)
	{
		return true;
	}

	const JinglingAdvantageOtherCfg *other_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();
	if (NULL != other_cfg && role->GetLevel() < other_cfg->gather_level_limit)
	{
		role->NoticeNum(errornum::EN_JINGLING_ADVANTAGE_LEVEL_LIMIT);
		return false;
	}

	if (JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE == gather->gather_type)
	{
		if (NULL != other_cfg && role->GetCommonDataParam()->jingling_advantage_gather_blue >= other_cfg->times)
		{
			role->NoticeNum(errornum::EN_JINGLING_ADVANTAGE_TIMES_LIMIT);
			return false;
		}
	}

	return true;
}

void JinglingAdvantage::Update(unsigned int now_second)
{
	bool is_change = false;

	const JinglingAdvantageOtherCfg *other_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();
	for (std::map<int, GatherScene>::iterator it = m_gather_scene_map.begin(); it != m_gather_scene_map.end(); it++)
	{
		GatherScene &info = it->second;

		int gather_count = info.blue_count;
		if (gather_count >= other_cfg->min_num) continue;

		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(info.scene_id, 0);
		if (NULL == scene) continue;

		for (int i = 0; i < other_cfg->max_num - gather_count && i < 1000; i++)
		{
			if (!this->RefreshOneGather(scene, info, JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE))
			{
				break;
			}

			is_change = true;
		}
	}

	if (is_change)
	{
		this->SyncGatherSceneInfo();
	}

	if (!m_boss_scene_deque.empty())
	{
		if (now_second >= m_boss_scene_deque.front().invalid_time)
		{
			m_boss_scene_deque.pop_front();
		}
	}
}

void JinglingAdvantage::OnGather(Role *role, int gather_id, const Posi &gather_pos)
{
	const JinglingAdvantageGatherCfg *gather_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageGatherCfg(gather_id);
	if (NULL == gather_cfg)
	{
		return;
	}

	std::map<int, GatherScene>::iterator it = m_gather_scene_map.find(role->GetScene()->GetSceneID());
	if (it == m_gather_scene_map.end())
	{
		return;
	}
	GatherScene &info = it->second;
	info.valid_pos_vec.push_back(gather_pos);

	role->GetKnapsack()->PutListOrMail(gather_cfg->reward_item_list, PUT_REASON_JINGLING_ADVANTAGE);

	if (JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE == gather_cfg->gather_type)
	{
		info.blue_count--;

		role->GetCommonDataParam()->jingling_advantage_gather_blue++;
		EventHandler::Instance().OnJinglingAdvantageGather(role, 1);
		
		const JinglingAdvantageOtherCfg *other_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();
		if (RandomNum(10000) < other_cfg->rate)
		{
			if (this->RefreshOneGather(role->GetScene(), info, JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_PUEPLE))
			{
				int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_jingling_refresh_purple,
					role->GetUID(), role->GetName(), (int)role->GetCamp());
				if (sendlen > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}
	else
	{
		info.purple_count--;
	}

	this->CheckRefreshBoss(role, gather_pos);

	this->SynJinglingCountToRole(role);
	this->SyncGatherSceneInfo();
}

void JinglingAdvantage::OnSkipGather(Role *role)
{
	const JinglingAdvantageOtherCfg *other_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}

	if (role->GetLevel() < other_cfg->gather_level_limit || role->GetLevel() < other_cfg->skip_level_limit)
	{
		return;
	}

	int times = other_cfg->times - role->GetCommonDataParam()->jingling_advantage_gather_blue;
	if (times <= 0)
	{
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->UseAllGold(other_cfg->skip_gather_consume * times, "Skip jingling_advantage blue gather"))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	for (int i = 0; i < times; ++i)
	{
		const JinglingAdvantageGatherCfg *gather_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageRandGatherCfg(JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE);
		if (NULL == gather_cfg)
		{
			continue;
		}

		role->GetKnapsack()->PutListOrMail(gather_cfg->reward_item_list, PUT_REASON_JINGLING_ADVANTAGE);
	}

	role->GetCommonDataParam()->jingling_advantage_gather_blue += times;
	EventHandler::Instance().OnJinglingAdvantageGather(role, times);

	this->SynJinglingCountToRole(role);
}

bool JinglingAdvantage::RefreshOneGather(Scene *scene, GatherScene &info, int gather_type)
{
	const JinglingAdvantageGatherCfg *gather_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageRandGatherCfg(gather_type);
	if (NULL == gather_cfg)
	{
		return false;
	}

	int pos_size = (int)info.valid_pos_vec.size();
	if (pos_size <= 0)
	{
		return false;
	}

	int pos_index = rand() % pos_size;

	Posi pos = info.valid_pos_vec[pos_index];
	info.valid_pos_vec[pos_index] = info.valid_pos_vec[pos_size - 1];
	info.valid_pos_vec.pop_back();

	const JinglingAdvantageOtherCfg *other_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();

	GatherObj *gather_obj = new GatherObj();
	gather_obj->Init(NULL, gather_cfg->gather_id, other_cfg->gather_time, 0, true);
	gather_obj->SetPos(pos);
	scene->AddObj(gather_obj);

	if (JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE == gather_type)
	{
		info.blue_count++;
	}
	else
	{
		info.purple_count++;
	}

	return true;
}

void JinglingAdvantage::SyncGatherSceneInfo(Role *role)
{
	Protocol::SCJingLingAdvantageInfo jingling_advantage_info;

	int index = 0;
	for (std::map<int, GatherScene>::iterator iter = m_gather_scene_map.begin(); iter != m_gather_scene_map.end() && index < Protocol::SCJingLingAdvantageInfo::SCENE_COUNT; ++iter, ++index)
	{
		jingling_advantage_info.pos_list[index].scene_id = iter->second.scene_id;
		jingling_advantage_info.pos_list[index].purple_count = iter->second.purple_count;
		jingling_advantage_info.pos_list[index].blue_count = iter->second.blue_count;
	}

	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&jingling_advantage_info, sizeof(jingling_advantage_info));
	}
	else
	{
		World::GetInstWorld()->SendToAllGateway((const char *)&jingling_advantage_info, sizeof(jingling_advantage_info));
	}
}

void JinglingAdvantage::SynJinglingCountToRole(Role *role)
{
	if (NULL != role)
	{
		static Protocol::SCJingLingAdvantageCount pro;
		pro.today_gather_blue_jingling_count = role->GetCommonDataParam()->jingling_advantage_gather_blue;
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, sizeof(pro));
	}
}

void JinglingAdvantage::OnEnterBossScene(Role *role, int monster_id)
{
	if (nullptr != role)
	{
		for (auto iter = m_boss_scene_deque.rbegin(); iter != m_boss_scene_deque.rend(); ++iter)
		{
			if (iter->monster_id == monster_id)
			{
				World::GetInstWorld()->GetSceneManager()->GoTo(role, iter->scene_id, iter->scene_key, iter->pos);
				return;
			}
		}
	}
}

void JinglingAdvantage::CheckRefreshBoss(Role *role, const Posi &gather_pos)
{
	if (nullptr != role)
	{
		const JinglingAdvantageBossCfg *boss_cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageBossCfg(role->GetVip()->GetVipLevel());
		if (nullptr != boss_cfg)
		{
			if (RandomNum(10000) < boss_cfg->rate)
			{
				int real_monster_id = LOGIC_CONFIG->GetReMonsterCfg().GetReMonsterIdByWorldLevel(boss_cfg->monster_id);

				if (MONSTERPOOL->CreateMonster(real_monster_id, role->GetScene(), gather_pos))
				{
					static Protocol::SCJingLingAdvantageBossInfo pro;
					pro.monster_id = real_monster_id;
					pro.reserve_sh = 0;

					BossSceneCfg scene_cfg;
					scene_cfg.monster_id = real_monster_id;
					scene_cfg.pos.x = gather_pos.x;
					scene_cfg.pos.y = gather_pos.y;
					scene_cfg.scene_id = role->GetScene()->GetSceneID();
					scene_cfg.scene_key = role->GetScene()->GetSceneKey();
					scene_cfg.invalid_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + BOSS_SCENE_CFG_VALID_TIME_S;

					m_boss_scene_deque.push_back(scene_cfg);

					World::GetInstWorld()->GetSceneManager()->SendToVipPhaseUser((char *)&pro, sizeof(pro), boss_cfg->vip_level_min, boss_cfg->vip_level_max);
				}
			}
		}
	}
}
