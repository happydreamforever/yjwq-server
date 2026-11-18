#include "specialcombineserverboss.hpp"
#include "global/combineserveractivity/combineserveractivitybossconfig.hpp"
#include "global/combineserveractivity/combineserveractivitymanager.hpp"
#include "protocal/msgactivity.hpp"
#include "engineadapter.h"
#include "config/logicconfigmanager.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "monster/monsterpool.h"
#include "obj/character/role.h"
#include "other/roleactivity/roleactivity.hpp"
#include "global/guild/guild.hpp"
#include "global/guild/guildmanager.hpp"
#include "obj/character/monster.h"
#include "obj/otherobj/gatherobj.h"
#include "item/knapsack.h"
#include "scene/worldshadow/worldshadow.hpp"
#include "other/event/eventhandler.hpp"

SpecialCombineServerBoss::SpecialCombineServerBoss(Scene *scene)
: SpecialLogic(scene), m_great_boss_refresh_status(STATUS_NOT_IN_TIME), m_great_boss_count(0), m_gather_count(0),
	m_common_boss_refresh_begin_time(0), m_common_boss_refresh_end_time(0), m_is_finish(false)
{
	time_t now_time = EngineAdapter::Instance().Time();
	time_t zero_time = GetZeroTime(now_time);
	m_common_boss_refresh_begin_time = static_cast<unsigned int>(zero_time) + LOGIC_CONFIG->GetCSABossConfig().GetCSABossOtherCfg().common_boss_begin_time;
	if (m_common_boss_refresh_begin_time > static_cast<unsigned int>(now_time))
	{
		m_common_boss_refresh_begin_time -= SECOND_PER_DAY;
	}

	m_common_boss_refresh_end_time = m_common_boss_refresh_begin_time + LOGIC_CONFIG->GetCSABossConfig().GetCSABossOtherCfg().common_boss_refresh_time;

	unsigned int common_boss_next_flush_time = 0;
	if (IsInCommonBossRefreshTime())
	{
		common_boss_next_flush_time = static_cast<unsigned int>(now_time);
	}
	else
	{
		common_boss_next_flush_time = m_common_boss_refresh_begin_time + SECOND_PER_DAY;
	}

	const std::map<int, CombineServerActivityBossCfg> &csa_boss_cfg_map = LOGIC_CONFIG->GetCSABossConfig().GetCSABossCfgMap();
	for (std::map<int, CombineServerActivityBossCfg>::const_iterator iter = csa_boss_cfg_map.begin(); iter != csa_boss_cfg_map.end(); ++iter)
	{
		CSABossInfo boss_info;
		switch (iter->second.boss_type)
		{
		case CombineServerActivityBossConfig::BOSS_TYPE_COMMON:
		{
			boss_info.next_flush_time = common_boss_next_flush_time;
			boss_info.boss_id = iter->second.boss_id;
			boss_info.born_pos = iter->second.pos;
			m_common_boss_map[boss_info.boss_id] = boss_info;
		}
		break;

		case CombineServerActivityBossConfig::BOSS_TYPE_GREAT:
		{
			boss_info.next_flush_time = 0;						//活动boss不是按时间刷新的
			boss_info.boss_id = iter->second.boss_id;
			boss_info.born_pos = iter->second.pos;
			m_great_boss_map[boss_info.boss_id] = boss_info;
		}
		break;

		default:
			break;
		}
	}
}

SpecialCombineServerBoss::~SpecialCombineServerBoss()
{

}

void SpecialCombineServerBoss::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	if (static_cast<unsigned int>(now_second) >= m_common_boss_refresh_begin_time + SECOND_PER_DAY)
	{
		m_common_boss_refresh_begin_time += SECOND_PER_DAY;
		m_common_boss_refresh_end_time += SECOND_PER_DAY;
	}

	if (this->IsInGreatBossRefreshTime() && STATUS_NOT_IN_TIME == m_great_boss_refresh_status)
	{
		this->KillAllMonster();

		m_great_boss_refresh_status = STATUS_IN_TIME;
		this->RefreshGreatBoss();
	}

	if (!this->IsInGreatBossRefreshTime() && STATUS_IN_TIME == m_great_boss_refresh_status)
	{
		this->KillAllMonster();

		m_great_boss_refresh_status = STATUS_NOT_IN_TIME;
		m_great_boss_count = 0;
		this->CheckRefreshCommonBoss(static_cast<unsigned int>(now_second), true);
	}

	if (this->IsInCommonBossRefreshTime() && STATUS_NOT_IN_TIME == m_great_boss_refresh_status)
	{
		this->CheckRefreshCommonBoss(static_cast<unsigned int>(now_second));
	}
}

void SpecialCombineServerBoss::OnCharacterDie(Character *dead_cha, ObjID killer_objid)
{
	if (Obj::OBJ_TYPE_MONSTER == dead_cha->GetObjType())
	{
		Monster *dead_monster = (Monster *)dead_cha;
		std::map<int, CSABossInfo>::iterator iter = m_great_boss_map.find(dead_monster->GetMonsterId());
		if (iter != m_great_boss_map.end())
		{
			iter->second.next_flush_time = 1;							//仅发给客户端，活动boss不随时间刷新
			--m_great_boss_count;
			if (m_great_boss_count <= 0 && this->IsInGreatBossRefreshTime())
			{
				this->RefreshGather();
			}
		}
		else
		{
			iter = m_common_boss_map.find(dead_monster->GetMonsterId());
			if (iter != m_common_boss_map.end())
			{
				unsigned int next_flush_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) +
					LOGIC_CONFIG->GetCSABossConfig().GetCSABossOtherCfg().common_boss_refresh_interval;

				if (next_flush_time > m_common_boss_refresh_begin_time + LOGIC_CONFIG->GetCSABossConfig().GetCSABossOtherCfg().common_boss_refresh_time)
				{
					next_flush_time = m_common_boss_refresh_begin_time + SECOND_PER_DAY;
				}

				iter->second.next_flush_time = next_flush_time;
			}
		}

		Role *killer = m_scene->GetPrincipal(killer_objid);
		if (NULL != killer)
		{
			//合服活动击杀boss计数
			const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(iter->second.boss_id);
			if (MonsterInitParam::MONSTER_TYPE_BOSS == monster_param->monster_type)
			{
				EventHandler::Instance().OnKillCSABossCount(killer, monster_param);
			}


			++killer->GetRoleActivity()->GetParam()->csa_boss_daily_kill_count;
			CombineServerActivityManager::Instance().OnCSABossCheckRank(CombineServerActivityManager::BOSS_RANK_TYPE_PERSONAL,
				killer->GetUID(), killer->GetRoleActivity()->GetParam()->csa_boss_daily_kill_count);

			int guild_id = killer->GetGuildID();
			Guild *guild = GuildManager::Instance().GetGuild(guild_id);
			if (NULL != guild)
			{
				++guild->GetGuildCommonDataParam()->kill_csa_boss_num;
				CombineServerActivityManager::Instance().OnCSABossCheckRank(CombineServerActivityManager::BOSS_RANK_TYPE_GUILD,
					guild_id, guild->GetGuildCommonDataParam()->kill_csa_boss_num);
			}

			killer->GetRoleActivity()->SendCSABossRoleInfo();
		}

		this->SendBossInfo(NULL);
	}
}

void SpecialCombineServerBoss::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	const ItemConfigData *item = LOGIC_CONFIG->GetCSABossConfig().GetGatherRandRewardItem(gather_id);
	if (NULL != item)
	{
		role->GetKnapsack()->PutOrMail(*item, PUT_REASON_CSA_BOSS_GATHER);
		--m_gather_count;
		if (m_gather_count <= 0 && this->IsInGreatBossRefreshTime())
		{
			this->RefreshGreatBoss();
		}
	}

	this->SendBossInfo(NULL);
}

void SpecialCombineServerBoss::SendBossInfo(Role *role)
{
	static Protocol::SCCSABossInfo csa_boss_info;
	int boss_count = 0;
	for (std::map<int, CSABossInfo>::iterator iter = m_common_boss_map.begin();
		iter != m_common_boss_map.end() && boss_count < COMBINE_SERVER_BOSS_MAX_COUNT; ++iter)
	{
		csa_boss_info.boss_info[boss_count].boss_id = static_cast<unsigned short>(iter->second.boss_id);
		csa_boss_info.boss_info[boss_count].boss_type = CombineServerActivityBossConfig::BOSS_TYPE_COMMON;
		csa_boss_info.boss_info[boss_count].next_refresh_time = iter->second.next_flush_time;
		++boss_count;
	}

	for (std::map<int, CSABossInfo>::iterator iter = m_great_boss_map.begin();
		iter != m_great_boss_map.end() && boss_count < COMBINE_SERVER_BOSS_MAX_COUNT; ++iter)
	{
		csa_boss_info.boss_info[boss_count].boss_id = static_cast<unsigned short>(iter->second.boss_id);
		csa_boss_info.boss_info[boss_count].boss_type = CombineServerActivityBossConfig::BOSS_TYPE_GREAT;
		csa_boss_info.boss_info[boss_count].next_refresh_time = iter->second.next_flush_time;
		++boss_count;
	}

	csa_boss_info.refresh_status = m_great_boss_refresh_status;
	csa_boss_info.gather_count = m_gather_count;
	if (NULL != role)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&csa_boss_info, sizeof(csa_boss_info));
	}
	else
	{
		m_scene->SendToRole((const char*)&csa_boss_info, sizeof(csa_boss_info));
	}
}

void SpecialCombineServerBoss::OnActivityStatusChange(int status)
{
	switch (status)
	{
	case CSA_SUB_ACTIVITY_STATE_FINISH:
		{
			m_is_finish = true;
			this->KillAllMonster();
			this->DelayKickOutAllRole();
		}
		break;
	default:
		break;
	}
}

void SpecialCombineServerBoss::CheckRefreshCommonBoss(unsigned int now_second, bool is_force)
{
	if (m_is_finish)
	{
		return;
	}

	bool is_refresh = false;
	for (std::map<int, CSABossInfo>::iterator iter = m_common_boss_map.begin(); iter != m_common_boss_map.end(); ++iter)
	{
		if ((iter->second.next_flush_time != 0 && now_second > iter->second.next_flush_time) || is_force)
		{
			const MonsterInitParam *param = MONSTERPOOL->GetMonsterParam(iter->second.boss_id);
			if (NULL != param)
			{
				long long temp_hp = param->hp;
				long long extra_hp = temp_hp * this->CalcBossExtraHpHelper();
				if (extra_hp + param->hp >= INT_MAX)
				{
					extra_hp = INT_MAX - param->hp;
				}

				Monster *monster = MONSTERPOOL->CreateMonster(iter->second.boss_id, m_scene, iter->second.born_pos, (int)extra_hp);
				if (NULL != monster)
				{
					iter->second.next_flush_time = 0;
					is_refresh = true;
				}
			}
		}
	}

	if (is_refresh)
	{
		this->SendBossInfo(NULL);
	}
}

void SpecialCombineServerBoss::RefreshGreatBoss()
{
	if (m_is_finish)
	{
		return;
	}

	for (std::map<int, CSABossInfo>::iterator iter = m_great_boss_map.begin(); iter != m_great_boss_map.end(); ++iter)
	{
		const MonsterInitParam *param = MONSTERPOOL->GetMonsterParam(iter->second.boss_id);
		if (NULL != param)
		{
			long long temp_hp = param->hp;
			long long extra_hp = temp_hp * this->CalcBossExtraHpHelper();
			if (extra_hp + param->hp >= INT_MAX)
			{
				extra_hp = INT_MAX - param->hp;
			}

			Monster *monster = MONSTERPOOL->CreateMonster(iter->second.boss_id, m_scene, iter->second.born_pos, (int)extra_hp);
			if (NULL != monster)
			{
				iter->second.next_flush_time = 0;
				++m_great_boss_count;
			}
		}
	}

	this->SendBossInfo(NULL);
}

void SpecialCombineServerBoss::RefreshGather()
{
	if (m_is_finish)
	{
		return;
	}

	const std::vector<Posi> &pos_vec = LOGIC_CONFIG->GetCSABossConfig().GetCSARandomPosiCfg();
	std::vector<Posi>::const_iterator iter = pos_vec.begin();
	for (int gather_type = CombineServerActivityBossConfig::GATHER_TYPE_GOLD; gather_type < CombineServerActivityBossConfig::GATHER_TYPE_MAX; ++gather_type)
	{
		const CombineServerActivityGatherCfg *gather_cfg = LOGIC_CONFIG->GetCSABossConfig().GetCSAGatherCfgByGatherType(gather_type);
		if (NULL == gather_cfg)
		{
			continue;
		}

		for (int i = 0; i < gather_cfg->count && iter != pos_vec.end(); ++i)
		{
			GatherObj *gather_obj = new GatherObj();
			gather_obj->SetPos(*iter);
			gather_obj->Init(NULL, gather_cfg->gather_id, gather_cfg->gather_time_ms, 0, true);
			m_scene->AddObj(gather_obj);
			++iter;
			++m_gather_count;
		}
	}

	this->SendBossInfo(NULL);
}

inline bool SpecialCombineServerBoss::IsInCommonBossRefreshTime()
{
	time_t now_time = EngineAdapter::Instance().Time();
	unsigned int today_zero_time = static_cast<unsigned int>(now_time - GetZeroTime(now_time));
	const CombineServerActivityBossOtherCfg &cfg = LOGIC_CONFIG->GetCSABossConfig().GetCSABossOtherCfg();
	if (cfg.common_boss_begin_time > cfg.common_boss_end_time)
	{
		return today_zero_time >= cfg.common_boss_begin_time || today_zero_time <= cfg.common_boss_end_time;
	}
	else
	{
		return today_zero_time >= cfg.common_boss_begin_time && today_zero_time <= cfg.common_boss_end_time;
	}
}

inline bool SpecialCombineServerBoss::IsInGreatBossRefreshTime()
{
	time_t now_time = EngineAdapter::Instance().Time();
	unsigned int today_zero_time = static_cast<unsigned int>(now_time - GetZeroTime(now_time));
	const CombineServerActivityBossOtherCfg &cfg = LOGIC_CONFIG->GetCSABossConfig().GetCSABossOtherCfg();
	if (cfg.great_boss_begin_time > cfg.great_boss_end_time)
	{
		return today_zero_time >= cfg.great_boss_begin_time || today_zero_time <= cfg.great_boss_end_time;
	}
	else
	{
		return today_zero_time >= cfg.great_boss_begin_time && today_zero_time <= cfg.great_boss_end_time;
	}
}

inline int SpecialCombineServerBoss::CalcBossExtraHpHelper()
{
	int world_level = WorldShadow::Instance().GetWorldLevel();
	return static_cast<int>(0.00005f * world_level * world_level - 0.02f * world_level + 1.875f);
}
