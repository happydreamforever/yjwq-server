#include "bossfamilymanager.hpp"
#include "obj/character/role.h"
#include "engineadapter.h"
#include "internalcomm.h"
#include "servercommon/internalprotocal/ggprotocal.h"
#include "servercommon/string/globalstr.h"
#include "servercommon/commondata.hpp"
#include "world.h"
#include "config/logicconfigmanager.hpp"
#include "scene/changescenedelayer.h"
#include "scene/sceneregister/sceneregister.hpp"
#include "scene/generater/scenemonsterlogic.h"
#include "scene/generater/monstergenerater.h"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "servercommon/string/gameworldstr.h"
#include "global/usercache/usercache.hpp"
#include "global/team/team.hpp"
#include "item/itemextern.hpp"
#include "other/magicalprecious/magicalpreciouscfg.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "other/rolegoal/rolegoalconfig.hpp"
#include "other/vip/vipconfig.hpp"
#include "global/bossfamily/bossfamilyconfig.hpp"
#include "monster/monsterpool.h"
#include "item/knapsack.h"
#include "friend/teaminfo.hpp"
#include "other/vip/vip.hpp"
#include "other/daycounter/daycounter.hpp"
#include "other/activedegree/activedegree.hpp"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "other/rolegoal/rolegoal.hpp"
#include "other/followboss/followbossmanager.hpp"
#include "other/magicalprecious/magicalprecious.hpp"
#include "other/shop/roleshop.hpp"
#include "scene/worldshadow/worldshadow.hpp"
#include "other/fb/rolepreciousboss.hpp"
#include "servercommon/fbdef.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "other/multimount/multimount.hpp"
#include "obj/otherobj/gatherobj.h"
#include "obj/character/monster.h"
#include "item/itempool.h"
#include "scene/map.h"
#include "other/route/mailroute.hpp"
#include "config/guajisceneconfig.hpp"
#include "config/activityconfig/babybossconfig.hpp"
#include "scene/speciallogic/worldspecial/specialbabyboss.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "gameworld/monster/drop/droppool.hpp"
#include "other/weekendboss/weekendbossconfig.hpp"
#include "effect/skilleffect/effecthspecialshield.hpp"
#include <algorithm>

BossFamilyManager::BossFamilyManager() :m_next_refresh_time(0), m_refresh_interval(0), m_kill_mikuboss_add_weary(0),
m_dabao_kick_delay_time(0), m_active_kick_delay_time(0), m_is_init_precious_boss(false)
{
}

BossFamilyManager::~BossFamilyManager()
{

}

BossFamilyManager & BossFamilyManager::Instance()
{
	static BossFamilyManager wbm;
	return wbm;
}


void BossFamilyManager::Init(const BossSpecialRefreshParam &param)
{
	m_special_refresh_param = param;
	this->UpdateMikuBossRefreshInterval();
}

void BossFamilyManager::GetInitParam(BossSpecialRefreshParam *param)
{
	*param = m_special_refresh_param;
}

void BossFamilyManager::OnRoleLogin(Role *role)
{
	if (role->GetScene()->IsDabaoBossScene(role->GetScene()->GetSceneID()))
	{
		this->SendDabaoBossInfo(role);
		//		this->CheckDabaoBossTime(role);
		this->SendDabaoBossNextFlushInfo(role, role->GetScene()->GetSceneID());
	}
	else if (role->GetScene()->IsActiveBossScene(role->GetScene()->GetSceneID()))
	{
		this->SendActiveBossInfo(role);
		this->SendActiveBossNextFlushInfo(role, role->GetScene()->GetSceneID());
	}
	else if (role->GetScene()->IsBossFamilyScene(role->GetScene()->GetSceneID()))
	{
		this->SendFamilyBossInfo(role);
	}
	else if (role->GetScene()->IsBossDongKuScene(role->GetScene()->GetSceneID()))
	{
		this->SendMikuBossInfo(role);
	}

	this->SendWeekendEquipBossInfo(role);
}

void BossFamilyManager::OnServerStart()
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(static_cast<time_t>(now_sec)));
	unsigned int today_sec = now_sec - today_zero_time;

	{
		// boss之家
		const std::map<int, BossFamilyBossInfoCfg> &m_familyboss_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyBossMap();
		std::map<int, BossFamilyBossInfoCfg>::const_iterator iter = m_familyboss_map.begin();
		for (; m_familyboss_map.end() != iter; iter++)
		{
			if (iter->second.is_cross_boss)
			{
				if (CrossConfig::Instance().IsHiddenServer())
				{
					FamilyBossInfo &cross_family_boss_scene = m_cross_familyboss_info_map[iter->second.scene_id];

					BossInfo &cross_family_boss = cross_family_boss_scene.boss_info_map[iter->second.bossID];
					cross_family_boss.boss_id = iter->second.bossID;
					cross_family_boss.scene_id = iter->second.scene_id;

					cross_family_boss.born_pos = iter->second.born_pos;
					cross_family_boss.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + 5;
					cross_family_boss.boss_status = ENBOSSSTATUS_NONEXIST;
					cross_family_boss.refresh_interval = iter->second.refresh_interval;

					memset(cross_family_boss.killer_info_list, 0, sizeof(cross_family_boss.killer_info_list));
				}
			}
			else
			{
				FamilyBossInfo &m_familyboss_info = m_familyboss_info_map[iter->second.scene_id];

				BossInfo &family_boss = m_familyboss_info.boss_info_map[iter->second.bossID];
				family_boss.boss_id = iter->second.bossID;
				family_boss.scene_id = iter->second.scene_id;

				family_boss.born_pos = iter->second.born_pos;
				family_boss.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				family_boss.boss_status = ENBOSSSTATUS_NONEXIST;
				family_boss.refresh_interval = iter->second.refresh_interval;

				memset(family_boss.killer_info_list, 0, sizeof(family_boss.killer_info_list));
			}
		}

		//// 跨服boss场景采集物--暂时不使用
		//if (CrossConfig::Instance().IsHiddenServer())
		//{
		//	auto &gather_cfg_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetCrossBossFamilyGatherMap();
		//	for (auto &gather_cfg_it : gather_cfg_map)
		//	{
		//		auto gather_map_it = m_cross_gather_info_map.find(gather_cfg_it.second.scene_id);
		//		if (gather_map_it == m_cross_gather_info_map.end())
		//		{
		//			CrossGatherInfo gather_info;

		//			gather_info.gather_id = gather_cfg_it.second.gather_id;
		//			gather_info.status = 0;
		//			gather_info.next_refresh_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + 5;
		//			gather_info.refresh_interval = gather_cfg_it.second.refresh_interval;
		//			gather_info.pos = gather_cfg_it.second.pos;

		//			std::unordered_map<int, CrossGatherInfo> gather_map;

		//			gather_map.emplace(std::make_pair(gather_info.gather_id, gather_info));

		//			m_cross_gather_info_map.emplace(std::make_pair(gather_info.scene_id, gather_map));
		//		}
		//		else
		//		{
		//			CrossGatherInfoMap &gather_map = gather_map_it->second;
		//			if (gather_map.find(gather_cfg_it.second.gather_id) == gather_map.end())
		//			{
		//				CrossGatherInfo gather_info;

		//				gather_info.gather_id = gather_cfg_it.second.gather_id;
		//				gather_info.status = 0;
		//				gather_info.next_refresh_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + 5;
		//				gather_info.refresh_interval = gather_cfg_it.second.refresh_interval;
		//				gather_info.pos = gather_cfg_it.second.pos;

		//				gather_map.emplace(std::make_pair(gather_info.gather_id, gather_info));
		//			}
		//		}
		//	}
		//}
	}

	{
		// 秘窟boss
		const std::map<int, BossFamilyMikuBossInfoCfg> &m_mikuboss_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyMikuBossMap();
		std::map<int, BossFamilyMikuBossInfoCfg>::const_iterator iter = m_mikuboss_map.begin();
		for (; m_mikuboss_map.end() != iter; iter++)
		{
			if (iter->second.is_cross_boss)
			{
				if (CrossConfig::Instance().IsHiddenServer())
				{
					MikuBossInfo &crossmiku = m_cross_mikuboss_info_map[iter->second.scene_id];

					BossInfo &cross_miku_boss = crossmiku.boss_info_map[iter->second.bossID];
					cross_miku_boss.boss_id = iter->second.bossID;
					cross_miku_boss.scene_id = iter->second.scene_id;

					cross_miku_boss.born_pos = iter->second.born_pos;
					cross_miku_boss.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + 5;
					cross_miku_boss.boss_status = ENBOSSSTATUS_NONEXIST;
					cross_miku_boss.refresh_interval = iter->second.refresh_interval;

					memset(cross_miku_boss.killer_info_list, 0, sizeof(cross_miku_boss.killer_info_list));
				}
			}
			else
			{
				MikuBossInfo &m_mikuboss_info = m_mikuboss_info_map[iter->second.scene_id];

				BossInfo &miku_boss = m_mikuboss_info.boss_info_map[iter->second.bossID];
				miku_boss.boss_id = iter->second.bossID;
				miku_boss.scene_id = iter->second.scene_id;

				miku_boss.born_pos = iter->second.born_pos;
				miku_boss.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				miku_boss.boss_status = ENBOSSSTATUS_NONEXIST;
				miku_boss.refresh_interval = iter->second.refresh_interval;

				memset(miku_boss.killer_info_list, 0, sizeof(miku_boss.killer_info_list));
			}
		}
	}

	{
		// 秘窟小怪
		//const std::map<int, MikuMonsterInfoCfg> &miku_monster_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetMikuMonsterMap();
		//std::map<int, MikuMonsterInfoCfg>::const_iterator iter = miku_monster_map.begin();
		//for (; miku_monster_map.end() != iter; iter++)
		//{
		//	MikuMonsterInfo &miku_monster_info = m_miku_monster_info_map[iter->second.scene_id];

		//	MonsterInfo &miku_monster = miku_monster_info.monster_info_map[iter->second.monster_id];
		//	miku_monster.monster_id = iter->second.monster_id;
		//	miku_monster.scene_id = iter->second.scene_id;
		//	miku_monster.born_pos = iter->second.born_pos;
		//	miku_monster.refresh_interval = iter->second.refresh_interval;
		//	miku_monster.begin_refresh_time = iter->second.start_refresh_time;
		//	miku_monster.end_refresh_time = iter->second.end_refresh_time;

		//	if (today_sec < static_cast<unsigned int>(iter->second.start_refresh_time))
		//	{
		//		miku_monster.next_refresh_time = today_zero_time + iter->second.start_refresh_time;
		//	}
		//	else if (today_sec > static_cast<unsigned int>(iter->second.end_refresh_time))
		//	{
		//		int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + iter->second.start_refresh_time;
		//		miku_monster.next_refresh_time = now_sec + next_day_refresh_interval;
		//	}
		//	else
		//	{
		//		if (iter->second.refresh_interval > 0)
		//		{
		//			miku_monster.next_refresh_time = now_sec + (iter->second.refresh_interval - (today_sec - iter->second.start_refresh_time) % iter->second.refresh_interval);
		//		}
		//	}

		//	miku_monster.monster_status = ENBOSSSTATUS_NONEXIST;
		//}
	}

	{
		// 打宝boss
		const std::map<int, DabaoBossInfoCfg> &m_dabaoboss_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetDabaoBossMap();
		std::map<int, DabaoBossInfoCfg>::const_iterator iter = m_dabaoboss_map.begin();
		for (; m_dabaoboss_map.end() != iter; iter++)
		{
			DabaoBossInfo &dabaoboss_info = m_dabaoboss_info_map[iter->second.scene_id];

			BossInfo &dabao_boss = dabaoboss_info.boss_info_map[iter->second.bossID];
			dabao_boss.boss_id = iter->second.bossID;
			dabao_boss.scene_id = iter->second.scene_id;
			dabao_boss.born_pos = iter->second.born_pos;
			dabao_boss.refresh_interval = iter->second.refresh_interval;
			dabao_boss.begin_refresh_time = iter->second.start_refresh_time;
			dabao_boss.end_refresh_time = iter->second.end_refresh_time;

			if (today_sec < static_cast<unsigned int>(iter->second.start_refresh_time))
			{
				dabao_boss.next_refresh_time = today_zero_time + iter->second.start_refresh_time;
			}
			else if (today_sec > static_cast<unsigned int>(iter->second.end_refresh_time))
			{
				int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + iter->second.start_refresh_time;
				dabao_boss.next_refresh_time = now_sec + next_day_refresh_interval;
			}
			else
			{
				if (iter->second.refresh_interval > 0)
				{
					dabao_boss.next_refresh_time = now_sec + (iter->second.refresh_interval - (today_sec - iter->second.start_refresh_time) % iter->second.refresh_interval);
				}
			}

			dabao_boss.boss_status = ENBOSSSTATUS_NONEXIST;

			if (dabaoboss_info.next_notice_time == 0)
			{
				dabaoboss_info.next_notice_time = dabao_boss.next_refresh_time;
				dabaoboss_info.scene_id = dabao_boss.scene_id;
			}

			for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
			{
				dabao_boss.killer_info_list[i].killer_uid = 0;
				dabao_boss.killer_info_list[i].killier_time = 0;
				memset(dabao_boss.killer_info_list[i].killer_name, 0, sizeof(dabao_boss.killer_info_list[i].killer_name));
			}
		}
	}

	{
		// 仙戒boss
		const XianjieBossOtherCfg &xianjie_boss_other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieBossOtherCfg();
		const std::map<int, XianjieBossCfg> &xianjie_boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieBossCfg();

		for (std::map<int, XianjieBossCfg>::const_iterator iter = xianjie_boss_cfg.begin(); xianjie_boss_cfg.end() != iter; iter++)
		{
			// 构建一个场景，放这个场景对应的boss 
			XianjieBossInfo &xianjie_scene_info = m_xianjie_sceneinfo_map[iter->second.scene_id];
			xianjie_scene_info.scene_id = iter->second.scene_id;

			// 把boss一个一个加进去 
			BossInfo &xianjie_boss = xianjie_scene_info.boss_info_map[iter->second.boss_id];
			xianjie_boss.boss_id = iter->second.boss_id;
			xianjie_boss.scene_id = iter->second.scene_id;

			if (LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieRandomPos(iter->second.boss_id, &xianjie_boss.born_pos))
			{
				xianjie_boss.refresh_interval = xianjie_boss_other_cfg.refresh_interval;
				xianjie_boss.begin_refresh_time = xianjie_boss_other_cfg.start_refresh_time;
				xianjie_boss.end_refresh_time = xianjie_boss_other_cfg.end_refresh_time;

				if (today_sec < static_cast<unsigned int>(xianjie_boss_other_cfg.start_refresh_time))
				{
					xianjie_boss.next_refresh_time = today_zero_time + xianjie_boss_other_cfg.start_refresh_time;
				}
				else if (today_sec > static_cast<unsigned int>(xianjie_boss_other_cfg.end_refresh_time))
				{
					int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + xianjie_boss_other_cfg.start_refresh_time;
					xianjie_boss.next_refresh_time = now_sec + next_day_refresh_interval;
				}
				else
				{
					xianjie_boss.next_refresh_time = now_sec + 5;  // 推迟5S后刷新 
				}

				xianjie_boss.boss_status = ENBOSSSTATUS_NONEXIST;

				for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
				{
					xianjie_boss.killer_info_list[i].killer_uid = 0;
					xianjie_boss.killer_info_list[i].killier_time = 0;
					memset(xianjie_boss.killer_info_list[i].killer_name, 0, sizeof(xianjie_boss.killer_info_list[i].killer_name));
				}
			}
		}
	}

	{
		// 活跃boss
		const std::map<int, ActiveBossInfoCfg> &m_activeboss_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetActiveBossMap();
		std::map<int, ActiveBossInfoCfg>::const_iterator iter = m_activeboss_map.begin();
		for (; m_activeboss_map.end() != iter; iter++)
		{
			ActiveBossInfo &m_activeboss_info = m_activeboss_info_map[iter->second.scene_id];

			BossInfo &active_boss = m_activeboss_info.boss_info_map[iter->second.bossID];
			active_boss.boss_id = iter->second.bossID;
			active_boss.scene_id = iter->second.scene_id;

			active_boss.born_pos = iter->second.born_pos;
			active_boss.next_refresh_time = now_sec + 5;
			active_boss.refresh_interval = iter->second.refresh_interval;
			active_boss.boss_status = ENBOSSSTATUS_NONEXIST;

			{
				BossHurtRankInfo hurt_rank_info;
				m_activeboss_info.hurt_rank_info_map.emplace((std::make_pair(active_boss.boss_id, hurt_rank_info)));
			}

			for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
			{
				active_boss.killer_info_list[i].killer_uid = 0;
				active_boss.killer_info_list[i].killier_time = 0;
				memset(active_boss.killer_info_list[i].killer_name, 0, sizeof(active_boss.killer_info_list[i].killer_name));
			}
		}
	}

	{
		const BossFamilyOtherCfg& other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
		m_refresh_interval = other_cfg.refresh_interval;
		m_next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		m_kill_mikuboss_add_weary = other_cfg.kill_add_weary;
		m_dabao_kick_delay_time = other_cfg.dabao_kick_delay_time;
		m_active_kick_delay_time = other_cfg.active_kick_delay_time;
	}

	{
		// 更新周末boss刷新时间
		this->UpdateWeekendBossNextRefreshTime(now_sec);
	}
}

void BossFamilyManager::OnStopServer()
{

}

void BossFamilyManager::GMRefreshFamilyBossNow()
{
	this->RefreshAllFamilyBoss();
}

void BossFamilyManager::GMRefreshMikuBossNow()
{
	this->RefreshAllMikuBoss();
}

void BossFamilyManager::GMRefreshXianjieBossNow()
{
	for (auto &xianjie_scene_info : m_xianjie_sceneinfo_map)
	{
		for (auto &xianjie_boss_info : xianjie_scene_info.second.boss_info_map)
		{
			if (ENBOSSSTATUS_NONEXIST == xianjie_boss_info.second.boss_status)
			{
				this->RefreshOneXianjieBoss(xianjie_boss_info.second);
			}
		}
	}
}

void BossFamilyManager::GMRefreshPreciousBossNow()
{
	for (auto &boss_info : m_precious_boss_info_map)
	{
		if (ENBOSSSTATUS_NONEXIST == boss_info.second.boss_status)
		{
			this->RefreshOnePreciousBoss(boss_info.second);
		}
	}
}

void BossFamilyManager::Update(unsigned long interval, time_t now_second)
{
	if (WorldShadow::Instance().IsLoadWordLevel() && !m_is_init_precious_boss)
	{

		//秘藏坐标
		m_precious_pos_pool = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossPosCfg();

		// 秘藏boss
		const std::vector<PreciousMonsterCfg> &precious_monster_vec = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousMonsterWorldLevelCfg();
		if (!precious_monster_vec.empty())
		{
			const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();

			for (std::vector<PreciousMonsterCfg>::const_iterator iter = precious_monster_vec.begin(); precious_monster_vec.end() != iter; iter++)
			{
				int monster_count = iter->refresh_max_count;
				//boss信息
				if (PreciousMonsterCfg::PRECIOUS_MONSTER_TYPE_BOSS == iter->monster_type)
				{
					BossInfo &boss_info = m_precious_boss_info_map[iter->monster_id];
					boss_info.boss_id = iter->monster_id;
					boss_info.scene_id = other_cfg.precious_boss_scene_id;

					//boss_info.born_pos = boss_pos_iter->pos;
					boss_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					boss_info.refresh_interval = iter->refresh_interval;
					boss_info.boss_status = ENBOSSSTATUS_NONEXIST;
					boss_info.seq = iter->seq;

					for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
					{
						boss_info.killer_info_list[i].killer_uid = 0;
						boss_info.killer_info_list[i].killier_time = 0;
						memset(boss_info.killer_info_list[i].killer_name, 0, sizeof(boss_info.killer_info_list[i].killer_name));
					}
				}
				//普通小怪信息
				else
				{
					//PreciousMonsterInfoVector &monster_vec = m_precious_monster_info_map[iter->second.monster_id];
					for (int index = 0; index < monster_count; ++index)
					{
						MonsterInfo monster_info;
						monster_info.monster_id = iter->monster_id;
						monster_info.scene_id = other_cfg.precious_boss_scene_id;
						//monster_info.born_pos = boss_pos_iter->pos;

						monster_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
						monster_info.refresh_interval = iter->refresh_interval;
						monster_info.monster_status = ENBOSSSTATUS_NONEXIST;
						monster_info.seq = iter->seq;
						if (PreciousMonsterCfg::PRECIOUS_MONSTER_TYPE_COMMON_MONSTER == iter->monster_type)
						{
							monster_info.is_great_monster = false;
						}
						else
						{
							//精英怪信息
							monster_info.is_great_monster = true;
						}

						m_refresh_precious_monster_vec.push_back(monster_info);
					}
				}
			}

			for (int i = 0; i < other_cfg.gather_num; ++i)
			{
				PreciousGatherInfo gather_info;
				gather_info.is_exist = 0;
				gather_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				m_precious_gather_vec.push_back(gather_info);
			}
		}

		m_is_init_precious_boss = true;
	}

	if ((unsigned int)now_second >= m_next_refresh_time)
	{
		BossFamilyBossMapIt family_it = m_familyboss_info_map.begin();
		for (; m_familyboss_info_map.end() != family_it; family_it++)
		{
			std::map<int, BossInfo>::iterator family_boss = family_it->second.boss_info_map.begin();
			for (; family_it->second.boss_info_map.end() != family_boss; family_boss++)
			{
				if (ENBOSSSTATUS_NONEXIST == family_boss->second.boss_status && (unsigned int)now_second > family_boss->second.next_refresh_time)
				{
					this->RefreshOneFamilyBoss(family_boss->second);
				}
			}
		}

		// cross family boss
		if (CrossConfig::Instance().IsHiddenServer())
		{
			BossFamilyBossMapIt family_it = m_cross_familyboss_info_map.begin();
			for (; m_cross_familyboss_info_map.end() != family_it; family_it++)
			{
				std::map<int, BossInfo>::iterator family_boss = family_it->second.boss_info_map.begin();
				for (; family_it->second.boss_info_map.end() != family_boss; family_boss++)
				{
					if (ENBOSSSTATUS_NONEXIST == family_boss->second.boss_status && (unsigned int)now_second > family_boss->second.next_refresh_time)
					{
						this->RefreshOneFamilyBoss(family_boss->second);
					}
				}
			}
		}

		MikuBossMapIt miku_it = m_mikuboss_info_map.begin();
		for (; m_mikuboss_info_map.end() != miku_it; miku_it++)
		{
			std::map<int, BossInfo>::iterator miku_boss = miku_it->second.boss_info_map.begin();
			for (; miku_it->second.boss_info_map.end() != miku_boss; miku_boss++)
			{
				if (ENBOSSSTATUS_NONEXIST == miku_boss->second.boss_status && (unsigned int)now_second > miku_boss->second.next_refresh_time)
				{
					this->RefreshOneMikuBoss(miku_boss->second);
				}
			}
		}

		// cross miku boss
		if (CrossConfig::Instance().IsHiddenServer())
		{
			MikuBossMapIt miku_it = m_cross_mikuboss_info_map.begin();
			for (; m_cross_mikuboss_info_map.end() != miku_it; miku_it++)
			{
				std::map<int, BossInfo>::iterator miku_boss_it = miku_it->second.boss_info_map.begin();
				for (; miku_it->second.boss_info_map.end() != miku_boss_it; miku_boss_it++)
				{
					if (ENBOSSSTATUS_NONEXIST == miku_boss_it->second.boss_status && (unsigned int)now_second > miku_boss_it->second.next_refresh_time)
					{
						this->RefreshOneMikuBoss(miku_boss_it->second);
					}
				}
			}
		}

		//MikuMonsterMapIt miku_monster_it = m_miku_monster_info_map.begin();
		//for (; m_miku_monster_info_map.end() != miku_monster_it; miku_monster_it++)
		//{
		//	bool is_broadcast_miku_info = false;
		//	std::map<int, MonsterInfo>::iterator miku_monster = miku_monster_it->second.monster_info_map.begin();
		//	for (; miku_monster_it->second.monster_info_map.end() != miku_monster; miku_monster++)
		//	{
		//		if (ENBOSSSTATUS_NONEXIST == miku_monster->second.monster_status && (unsigned int)now_second > miku_monster->second.next_refresh_time)
		//		{
		//			this->RefreshMikuMonster(miku_monster->second);
		//			is_broadcast_miku_info = true;
		//		}
		//	}

		//	if (is_broadcast_miku_info)
		//	{
		//		this->SendMikuMonsterInfoToAll(miku_monster_it->first);
		//	}
		//}

		DabaoBossMapIt dabao_it = m_dabaoboss_info_map.begin();
		for (; m_dabaoboss_info_map.end() != dabao_it; dabao_it++)
		{
			std::map<int, BossInfo>::iterator dabao_boss = dabao_it->second.boss_info_map.begin();
			for (; dabao_it->second.boss_info_map.end() != dabao_boss; dabao_boss++)
			{
				if (ENBOSSSTATUS_NONEXIST == dabao_boss->second.boss_status && (unsigned int)now_second > dabao_boss->second.next_refresh_time)
				{
					this->RefreshOneDabaoBoss(dabao_boss->second);
				}
			}

			if (dabao_it->second.next_notice_time > 0 && (unsigned int)now_second > dabao_it->second.next_notice_time)
			{
				int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_dabao_boss_refresh_notice,
					dabao_it->second.scene_id - 9019);
				if (sendlen > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}

				dabao_it->second.next_notice_time = 0;

				std::map<int, BossInfo>::iterator dabao_boss = dabao_it->second.boss_info_map.begin();
				if (dabao_boss != dabao_it->second.boss_info_map.end())
				{
					unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(static_cast<time_t>(now_sec)));
					unsigned int today_sec = now_sec - today_zero_time;

					if (today_sec < static_cast<unsigned int>(dabao_boss->second.begin_refresh_time))
					{
						dabao_it->second.next_notice_time = today_zero_time + dabao_boss->second.begin_refresh_time;
					}
					else if (today_sec > static_cast<unsigned int>(dabao_boss->second.end_refresh_time))
					{
						int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + dabao_boss->second.begin_refresh_time;
						dabao_it->second.next_notice_time = now_sec + next_day_refresh_interval;
					}
					else
					{
						if (dabao_boss->second.refresh_interval > 0)
						{
							dabao_it->second.next_notice_time = now_sec + (dabao_boss->second.refresh_interval - (today_sec - dabao_boss->second.begin_refresh_time) % dabao_boss->second.refresh_interval);
						}
					}
				}
			}
		}

		for (int scene_id = 9020; scene_id <= 9029; ++scene_id)
		{
			this->CheckKickOutDabao(scene_id, now_second);
		}

		for (XianjieBossMapIt xianjie_sceneinfo_it = m_xianjie_sceneinfo_map.begin(); m_xianjie_sceneinfo_map.end() != xianjie_sceneinfo_it; 
			xianjie_sceneinfo_it++)
		{
			for (std::map<int, BossInfo>::iterator xianjie_boss_it = xianjie_sceneinfo_it->second.boss_info_map.begin(); 
				xianjie_sceneinfo_it->second.boss_info_map.end() != xianjie_boss_it; xianjie_boss_it++)
			{
				if (ENBOSSSTATUS_NONEXIST == xianjie_boss_it->second.boss_status && (unsigned int)now_second > xianjie_boss_it->second.next_refresh_time)
				{
					this->RefreshOneXianjieBoss(xianjie_boss_it->second);
				}
			}
		}

		ActiveBossMapIt active_it = m_activeboss_info_map.begin();
		for (; m_activeboss_info_map.end() != active_it; active_it++)
		{
			std::map<int, BossInfo>::iterator active_boss = active_it->second.boss_info_map.begin();
			for (; active_it->second.boss_info_map.end() != active_boss; active_boss++)
			{
				if (ENBOSSSTATUS_NONEXIST == active_boss->second.boss_status && (unsigned int)now_second > active_boss->second.next_refresh_time)
				{
					this->RefreshOneActiveBoss(active_boss->second);
				}
			}

			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(active_it->first, 0);
			if (scene != nullptr)
			{
				int monster_num = scene->MonsterNum();
				for (int j = 0; j < monster_num; ++j)
				{
					Monster *monster = scene->GetMonsterByIndex(j);
					if (monster != nullptr)
					{
						auto hurt_rank_it = active_it->second.hurt_rank_info_map.find(monster->GetMonsterId());
						if (hurt_rank_it != active_it->second.hurt_rank_info_map.end() && hurt_rank_it->second.rank_data_dirty_flag > 0)
						{
							std::sort(hurt_rank_it->second.hurt_info_list.begin(), hurt_rank_it->second.hurt_info_list.end(), BossHurtInfo());

							hurt_rank_it->second.rank_data_dirty_flag = 0;
							this->SendBossHurtRankInfo(monster);
						}
					}
				}
			}
		}

		{
			// 秘藏boss
			for (std::map<int, BossInfo>::iterator iter = m_precious_boss_info_map.begin();
			m_precious_boss_info_map.end() != iter; iter++)
			{
				if (ENBOSSSTATUS_NONEXIST == iter->second.boss_status && (unsigned int)now_second > iter->second.next_refresh_time && iter->second.next_refresh_time != 0)
				{
					BossInfo boss_info = iter->second;
					this->RefreshOnePreciousBoss(boss_info);
					m_precious_boss_info_map.erase(iter);
					m_precious_boss_info_map[boss_info.boss_id] = boss_info;
					break;
				}
			}

			// 秘藏小怪
			for (PreciousMonsterInfoVectorIt monster_info = m_refresh_precious_monster_vec.begin(); monster_info != m_refresh_precious_monster_vec.end();)
			{
				if (ENBOSSSTATUS_NONEXIST == monster_info->monster_status && (unsigned int)now_second > monster_info->next_refresh_time && monster_info->next_refresh_time != 0)
				{
					this->RefreshPreciousMonster(*monster_info);
					monster_info = m_refresh_precious_monster_vec.erase(monster_info);
				}
				else
				{
					++monster_info;
				}
			}

			//秘藏采集物
			for (std::vector<PreciousGatherInfo>::iterator iter = m_precious_gather_vec.begin(); m_precious_gather_vec.end() != iter; ++iter)
			{
				if (0 == iter->is_exist && (unsigned int)now_second > iter->next_refresh_time && iter->next_refresh_time != 0)
				{
					iter->next_refresh_time = 0;
					this->PreciousBossRefreshGather(*iter);
				}
			}
		}

		{
			// 周末boss
			CheckRefreshWeekendEquipBoss(now_second);
		}

		for (int scene_id = 9040; scene_id <= 9049; ++scene_id)
		{
			this->CheckKickOutActive(scene_id, now_second);
		}
		for (int scene_id = 9140; scene_id <= 9149; ++scene_id)
		{
			this->CheckKickOutActive(scene_id, now_second);
		}

		// 跨服boss场景采集物
		{
			//for (auto &gather_map_it : m_cross_gather_info_map)
			//{
			//	CrossGatherInfoMap &gather_map = gather_map_it.second;

			//	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(gather_map_it.first, 0);
			//	if (nullptr == scene) continue;

			//	for (auto &gather_it : gather_map)
			//	{
			//		CrossGatherInfo &gathe_info = gather_it.second;

			//		const CrossBossFamilyGatherCfg *gather_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetCrossBossFamilyGatherCfg(gathe_info.gather_id);
			//		if (nullptr != gather_cfg && 0 == gathe_info.status && now_second >= gathe_info.next_refresh_timestamp)
			//		{
			//			gathe_info.status = 1;
			//			gathe_info.next_refresh_timestamp = static_cast<unsigned int>(now_second) + gathe_info.refresh_interval;

			//			GatherObj *gather_obj = new GatherObj();
			//			gather_obj->Init(nullptr, gathe_info.gather_id, gather_cfg->gather_time, 0, true);
			//			gather_obj->SetPos(gather_cfg->pos);

			//			scene->AddObj(gather_obj);
			//		}
			//	}
			//}
		}

		m_next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + m_refresh_interval);
	}
}

void BossFamilyManager::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	{
		BossFamilyBossMapIt family_it = m_familyboss_info_map.begin();
		for (; m_familyboss_info_map.end() != family_it; family_it++)
		{
			std::map<int, BossInfo>::iterator family_boss = family_it->second.boss_info_map.begin();
			for (; family_it->second.boss_info_map.end() != family_boss; family_boss++)
			{
				BossInfo &boss_info = family_boss->second;
				
				memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
			}
		}

		if (CrossConfig::Instance().IsHiddenServer())
		{
			BossFamilyBossMapIt family_it = m_cross_familyboss_info_map.begin();
			for (; m_cross_familyboss_info_map.end() != family_it; family_it++)
			{
				std::map<int, BossInfo>::iterator family_boss = family_it->second.boss_info_map.begin();
				for (; family_it->second.boss_info_map.end() != family_boss; family_boss++)
				{
					BossInfo &boss_info = family_boss->second;
		
					memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
				}
			}
		}
	}

	{
		MikuBossMapIt miku_it = m_mikuboss_info_map.begin();
		for (; m_mikuboss_info_map.end() != miku_it; miku_it++)
		{
			std::map<int, BossInfo>::iterator miku_boss = miku_it->second.boss_info_map.begin();
			for (; miku_it->second.boss_info_map.end() != miku_boss; miku_boss++)
			{
				BossInfo &boss_info = miku_boss->second;
				
				memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
			}
		}

		if (CrossConfig::Instance().IsHiddenServer())
		{
			MikuBossMapIt miku_it = m_cross_mikuboss_info_map.begin();
			for (; m_cross_mikuboss_info_map.end() != miku_it; miku_it++)
			{
				std::map<int, BossInfo>::iterator miku_boss = miku_it->second.boss_info_map.begin();
				for (; miku_it->second.boss_info_map.end() != miku_boss; miku_boss++)
				{
					BossInfo &boss_info = miku_boss->second;

					memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
				}
			}
		}

		//this->RecalcMikuFlushTime(); 改成boss死亡就刷新一下间隔
	}

	{
		DabaoBossMapIt dabao_it = m_dabaoboss_info_map.begin();
		for (; m_dabaoboss_info_map.end() != dabao_it; dabao_it++)
		{
			std::map<int, BossInfo>::iterator dabao_boss = dabao_it->second.boss_info_map.begin();
			for (; dabao_it->second.boss_info_map.end() != dabao_boss; dabao_boss++)
			{
				BossInfo &boss_info = dabao_boss->second;

				memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
			}
		}
	}

	{
		ActiveBossMapIt active_it = m_activeboss_info_map.begin();
		for (; m_activeboss_info_map.end() != active_it; active_it++)
		{
			std::map<int, BossInfo>::iterator active_boss = active_it->second.boss_info_map.begin();
			for (; active_it->second.boss_info_map.end() != active_boss; active_boss++)
			{
				BossInfo &boss_info = active_boss->second;

				memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
			}
		}
	}

	{
		for (std::map<int, BossInfo>::iterator iter = m_precious_boss_info_map.begin(); m_precious_boss_info_map.end() != iter; iter++)
		{
			BossInfo &boss_info = iter->second;

			memset(boss_info.killer_info_list, 0, sizeof(boss_info.killer_info_list));
		}
	}
}

void BossFamilyManager::MonsterDie(Role* killer, Monster *monster)
{
	if (NULL == killer || NULL == monster) return;

	this->OnBossFamilyBossDieGenerateGather(killer, monster);

	if (CrossConfig::Instance().IsHiddenServer())
	{
		this->HiddenServerMonsterDie(killer, monster);

		return;
	}

	unsigned short monster_id = monster->GetMonsterId();
	ObjID monster_objid = monster->GetId();

	long long  scene_id = monster->GetScene()->GetSceneID();
	long long monster_set_id = (long long)((scene_id << 32) + monster_objid);

	if (m_familyboss_set.end() != m_familyboss_set.find(monster_set_id))
	{
		if (m_familyboss_info_map.end() != m_familyboss_info_map.find(monster->GetScene()->GetSceneID()))
		{
			FamilyBossInfo& family_boss = m_familyboss_info_map[monster->GetScene()->GetSceneID()];

			if (family_boss.boss_info_map.end() != family_boss.boss_info_map.find(monster_id))
			{
				BossInfo & boss_family = family_boss.boss_info_map[monster_id];
				boss_family.boss_status = ENBOSSSTATUS_NONEXIST;
				boss_family.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + boss_family.refresh_interval);

				unsigned int min_kill_time = boss_family.killer_info_list[0].killier_time;
				int killer_index = -1;
				for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
				{
					if (0 == boss_family.killer_info_list[i].killer_uid)
					{
						boss_family.killer_info_list[i].killer_uid = killer->GetUID();
						boss_family.killer_info_list[i].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
						F_STRNCPY(boss_family.killer_info_list[i].killer_name, killer->GetName(), sizeof(GameName));
						killer_index = -1;
						break;
					}
					else
					{
						if (boss_family.killer_info_list[i].killier_time < min_kill_time)
						{
							min_kill_time = boss_family.killer_info_list[i].killier_time;
							killer_index = i;
						}
					}
				}

				if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
				{
					boss_family.killer_info_list[killer_index].killer_uid = killer->GetUID();
					boss_family.killer_info_list[killer_index].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					F_STRNCPY(boss_family.killer_info_list[killer_index].killer_name, killer->GetName(), sizeof(GameName));
				}

				this->SendBossInfoToAllGateway(boss_family, Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY, killer->GetUID());
				this->SendFamilyBossInfoToAll(boss_family.scene_id);
				killer->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_KILL_BOSS_TYPE, 1, COND_FAMILY_BOSS);
				killer->GetRoleGoal()->CheckCond(COND_TYPE_KILL_BOSS_TYPE, 1, COND_FAMILY_BOSS);
				killer->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_VIP_BOSS);
			}
		}

		m_familyboss_set.erase(monster_set_id);
	}

	if (m_mikuboss_set.end() != m_mikuboss_set.find(monster_set_id))
	{
		if (m_mikuboss_info_map.end() != m_mikuboss_info_map.find(monster->GetScene()->GetSceneID()))
		{
			MikuBossInfo& miku_boss = m_mikuboss_info_map[monster->GetScene()->GetSceneID()];

			if (miku_boss.boss_info_map.end() != miku_boss.boss_info_map.find(monster->GetMonsterId()))
			{
				BossInfo & boss_miku = miku_boss.boss_info_map[monster->GetMonsterId()];
				boss_miku.boss_status = ENBOSSSTATUS_NONEXIST;
				boss_miku.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + boss_miku.refresh_interval);

				unsigned int min_kill_time = boss_miku.killer_info_list[0].killier_time;
				int killer_index = -1;
				for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
				{
					if (0 == boss_miku.killer_info_list[i].killer_uid)
					{
						boss_miku.killer_info_list[i].killer_uid = killer->GetUID();
						boss_miku.killer_info_list[i].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
						F_STRNCPY(boss_miku.killer_info_list[i].killer_name, killer->GetName(), sizeof(GameName));
						killer_index = -1;
						break;
					}
					else
					{
						if (boss_miku.killer_info_list[i].killier_time < min_kill_time)
						{
							min_kill_time = boss_miku.killer_info_list[i].killier_time;
							killer_index = i;
						}
					}
				}

				if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
				{
					boss_miku.killer_info_list[killer_index].killer_uid = killer->GetUID();
					boss_miku.killer_info_list[killer_index].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					F_STRNCPY(boss_miku.killer_info_list[killer_index].killer_name, killer->GetName(), sizeof(GameName));
				}

				this->SendBossInfoToAllGateway(boss_miku, Protocol::BOSS_ENTER_TYPE_BOSS_MIKU, killer->GetUID());
				this->SendMikuBossInfoToAll(boss_miku.scene_id);
				killer->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_KILL_BOSS_TYPE, 1, COND_MIKU_BOSS);
				killer->GetRoleGoal()->CheckCond(COND_TYPE_KILL_BOSS_TYPE, 1, COND_MIKU_BOSS);
				killer->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_KILL_MIKU_BOSS, 1);
				killer->GetRoleActivity()->AddOpenServerInvestFinishParam(RandActivityOpenServerInvestOtherCfg::INVEST_TYPE_BOSS, 0);
				//合服活动
				killer->GetRoleActivity()->OnCombineServerKillBossActivity(monster->GetLevel());
			}
		}

		m_mikuboss_set.erase(monster_set_id);
	}
}

void BossFamilyManager::HiddenServerMonsterDie(Role *killer, Monster *monster)
{
	if (nullptr == killer || nullptr == monster)
	{
		return;
	}

	int scene_id = monster->GetScene()->GetSceneID();
	int monster_id = monster->GetMonsterId();

	// 同步到common gameworld
	crossgameprotocal::CrossGameCrossCommonBossInfoChange ccbsi;

	{
		ccbsi.boss_type = Protocol::BOSS_ENTER_TYPE_IVNALID;
		ccbsi.reason_type = crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_DIE;
		ccbsi.scene_id = scene_id;
		ccbsi.boss_id = monster_id;
		ccbsi.killer.uid = killer->GetUID();
		ccbsi.killer.kill_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		killer->GetName(ccbsi.killer.name);
	}

	auto family_it = m_cross_familyboss_info_map.find(scene_id);
	if (family_it != m_cross_familyboss_info_map.end())
	{
		auto monster_it = family_it->second.boss_info_map.find(monster_id);
		if (monster_it != family_it->second.boss_info_map.end())
		{
			BossInfo &boss_info = monster_it->second;

			boss_info.boss_status = ENBOSSSTATUS_NONEXIST;
			boss_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + boss_info.refresh_interval);
			this->UpdateBossKillerInfo(&boss_info, killer);

			this->SendBossInfoToAllGateway(boss_info, Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY, killer->GetUID());
			this->SendFamilyBossInfoToAll(boss_info.scene_id);
			
			ccbsi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY;
			ccbsi.next_refresh_timestamp = boss_info.next_refresh_time;
			ccbsi.tombstone_disappera_timestamp = boss_info.tombstone_gather_disappear_timestamp;
			ccbsi.tombstone_gather_remain_times = boss_info.tombstone_gather_remain_times;
		}	
	}

	// 关系虽然对立，但if else判断比较麻烦
	auto miku_it = m_cross_mikuboss_info_map.find(scene_id);
	if (miku_it != m_cross_mikuboss_info_map.end())
	{
		auto monster_it = miku_it->second.boss_info_map.find(monster_id);
		if (monster_it != miku_it->second.boss_info_map.end())
		{
			BossInfo &boss_info = monster_it->second;

			boss_info.boss_status = ENBOSSSTATUS_NONEXIST;
			boss_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + boss_info.refresh_interval);
			this->UpdateBossKillerInfo(&boss_info, killer);

			this->SendBossInfoToAllGateway(boss_info, Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY, killer->GetUID());
			this->SendFamilyBossInfoToAll(boss_info.scene_id);

			ccbsi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_MIKU;
			ccbsi.next_refresh_timestamp = boss_info.next_refresh_time;
		}
	}

	if (ccbsi.boss_type != Protocol::BOSS_ENTER_TYPE_IVNALID)
	{
		InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_COMMON, 0, (const char *)&ccbsi, sizeof(ccbsi));
	}	
}

void BossFamilyManager::OnDabaoMonsterDie(Monster *monster, Role *role)
{
	if (NULL == role || NULL == monster) return;

	bool is_boss = monster->IsBossMonster();
	const BossFamilyOtherCfg cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
	int scene_id = role->GetScene()->GetSceneID();
	if (!role->GetScene()->IsDabaoBossScene(scene_id))
	{
		return;
	}

	if (is_boss)
	{
		std::map<int, DabaoBossInfo>::iterator iter = m_dabaoboss_info_map.find(scene_id);
		if (m_dabaoboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator dabao_boss_it = iter->second.boss_info_map.find(monster->GetMonsterId());
			if (iter->second.boss_info_map.end() != dabao_boss_it)
			{
				BossInfo & dabao_boss = dabao_boss_it->second;
				dabao_boss.boss_status = ENBOSSSTATUS_NONEXIST;

				unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(static_cast<time_t>(now_sec)));
				unsigned today_sec = now_sec - today_zero_time;

				if (today_sec < static_cast<unsigned int>(dabao_boss.begin_refresh_time))
				{
					dabao_boss.next_refresh_time = today_zero_time + dabao_boss.begin_refresh_time;
				}
				else if (today_sec > static_cast<unsigned int>(dabao_boss.end_refresh_time))
				{
					int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + dabao_boss.begin_refresh_time;
					dabao_boss.next_refresh_time = now_sec + next_day_refresh_interval;
				}
				else
				{
					if (dabao_boss.refresh_interval > 0)
					{
						dabao_boss.next_refresh_time = now_sec + (dabao_boss.refresh_interval - (today_sec - dabao_boss.begin_refresh_time) % dabao_boss.refresh_interval);
					}
				}

				unsigned int min_kill_time = dabao_boss.killer_info_list[0].killier_time;
				int killer_index = -1;
				for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
				{
					if (0 == dabao_boss.killer_info_list[i].killer_uid)
					{
						dabao_boss.killer_info_list[i].killer_uid = role->GetUID();
						dabao_boss.killer_info_list[i].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
						F_STRNCPY(dabao_boss.killer_info_list[i].killer_name, role->GetName(), sizeof(GameName));
						killer_index = -1;
						break;
					}
					else
					{
						if (dabao_boss.killer_info_list[i].killier_time < min_kill_time)
						{
							min_kill_time = dabao_boss.killer_info_list[i].killier_time;
							killer_index = i;
						}
					}
				}

				if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
				{
					dabao_boss.killer_info_list[killer_index].killer_uid = role->GetUID();
					dabao_boss.killer_info_list[killer_index].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					F_STRNCPY(dabao_boss.killer_info_list[killer_index].killer_name, role->GetName(), sizeof(GameName));
				}

				this->SendBossInfoToAllGateway(dabao_boss, Protocol::BOSS_ENTER_TYPE_BOSS_DABAO, role->GetUID());
				role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_KILL_BOSS_TYPE, 1, COND_DABAO_BOSS);
				role->GetRoleGoal()->CheckCond(COND_TYPE_KILL_BOSS_TYPE, 1, COND_DABAO_BOSS);
				role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_KILL_DABAO_BOSS, 1);
			}
		}

		//合服活动
		role->GetRoleActivity()->OnCombineServerKillBossActivity(monster->GetLevel());
	}

	if (role->GetTeamInfo()->InTeam())
	{
		Team *team = role->GetTeamInfo()->GetMyTeam();
		if (NULL == team) return;

		int team_user_list[MAX_TEAM_MEMBER_NUM]; memset(team_user_list, 0, sizeof(team_user_list));
		int team_user_count = team->GetMemberUidList(team_user_list, MAX_TEAM_MEMBER_NUM);

		if (team_user_count <= 0)
		{
			return;
		}

		for (int i = 0; i < team_user_count; ++i)
		{
			Role *join_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(team_user_list[i]));
			if (NULL == join_role || join_role->GetScene()->GetSceneID() != role->GetScene()->GetSceneID())
			{
				continue;
			}

			CommonDataParam *common_p = join_role->GetCommonDataParam();
			if (common_p->dabao_angry_value >= 0 && common_p->dabao_angry_value < cfg.max_value)
			{
				if (is_boss)
				{
					this->SendDabaoBossNextFlushInfo(join_role, scene_id);
				}
				else
				{
					common_p->dabao_angry_value += cfg.kill_monster_value;
				}
			}

			this->SendDabaoBossInfo(join_role);
		}

	}
	else
	{
		CommonDataParam *common_p = role->GetCommonDataParam();
		if (common_p->dabao_angry_value >= 0 && common_p->dabao_angry_value < cfg.max_value)
		{
			if (is_boss)
			{
				this->SendDabaoBossNextFlushInfo(role, scene_id);
			}
			else
			{
				common_p->dabao_angry_value += cfg.kill_monster_value;
			}

			this->SendDabaoBossInfo(role);
		}
	}

	//	this->CheckDabaoBossTime(role);
}

void BossFamilyManager::OnXianjieMonsterDie(Monster *monster, Role *role)
{
	if (NULL == role || NULL == monster) return;

	int scene_id = role->GetScene()->GetSceneID();
	if (!role->GetScene()->IsXianjieBossScene(scene_id))
	{
		return;
	}

	if (monster->IsBossMonster())
	{
		std::map<int, XianjieBossInfo>::iterator sceneinfo_it = m_xianjie_sceneinfo_map.find(scene_id);
		if (m_xianjie_sceneinfo_map.end() != sceneinfo_it)
		{
			std::map<int, BossInfo>::iterator xianjie_boss_it = sceneinfo_it->second.boss_info_map.find(monster->GetMonsterId());
			if (sceneinfo_it->second.boss_info_map.end() != xianjie_boss_it)
			{
				BossInfo &xianjie_boss = xianjie_boss_it->second;
				if (xianjie_boss.boss_status == ENBOSSSTATUS_NONEXIST)
				{
					return;
				}

				xianjie_boss.boss_status = ENBOSSSTATUS_NONEXIST;

				unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(static_cast<time_t>(now_sec)));
				unsigned today_sec = now_sec - today_zero_time;

				unsigned today_next_refresh_time_stamp = today_sec + xianjie_boss.refresh_interval;

				if (today_next_refresh_time_stamp < static_cast<unsigned int>(xianjie_boss.begin_refresh_time))
				{
					xianjie_boss.next_refresh_time = today_zero_time + xianjie_boss.begin_refresh_time;
				}
				else if (today_next_refresh_time_stamp > static_cast<unsigned int>(xianjie_boss.end_refresh_time))
				{
					int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + xianjie_boss.begin_refresh_time;
					xianjie_boss.next_refresh_time = now_sec + next_day_refresh_interval;
				}
				else
				{
					if (xianjie_boss.refresh_interval > 0)
					{
						xianjie_boss.next_refresh_time = today_zero_time + today_next_refresh_time_stamp;
					}
				}

				const XianjieBossOtherCfg &xianjie_other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieBossOtherCfg();

				//{
				//	// 生成采集物
				//	XianjieBossCfg *xianjie_boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieBossCfgBySceneID(scene_id);
				//	if (NULL == xianjie_boss_cfg)
				//	{
				//		return;
				//	}

				//	int gold_box_num = xianjie_boss_cfg->gold_box_num;
				//	int wood_box_num = xianjie_boss_cfg->wood_box_num;

				//	if (monster->GetScene()->ForbidPK())
				//	{
				//		int drop_box_num = static_cast<int>(monster->GetScene()->RoleNum()) * xianjie_other_cfg.drop_box_num_one_role;
				//		int total_box_num = (std::min)(drop_box_num, xianjie_other_cfg.total_box_num_limit);

				//		gold_box_num = static_cast<int>(total_box_num  * (xianjie_other_cfg.gold_box_num_per / 100.0f));
				//		wood_box_num = total_box_num - gold_box_num > 0 ? total_box_num - gold_box_num : 0;
				//	}

				//	int get_randpos_idx = 0;   // 两个采集物公用一个循环参数 抽取随机点
				//	Posi gather_randpos(0, 0);
				//		
				//	// 刷金箱子
				//	for (int i = 0; i < gold_box_num && i < xianjie_other_cfg.total_box_num_limit; i++)
				//	{
				//		GatherObj *gather_obj = new GatherObj();
				//		gather_obj->Init(NULL, xianjie_boss_cfg->gold_box_gather_id, xianjie_other_cfg.gold_box_gather_time, 0, true);

				//		if (LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieGatharRandomPos(role->GetScene(), monster->GetPos(), &get_randpos_idx, &gather_randpos))
				//		{
				//			gather_obj->SetPos(gather_randpos);
				//			role->GetScene()->AddObj(gather_obj);
				//		}
				//	}

				//	// 刷木箱子
				//	for (int i = 0; i < wood_box_num && i < xianjie_other_cfg.total_box_num_limit; i++)
				//	{
				//		GatherObj *gather_obj = new GatherObj();
				//		gather_obj->Init(NULL, xianjie_boss_cfg->wood_box_gather_id, xianjie_other_cfg.wood_box_gather_time, 0, true);

				//		if (LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieGatharRandomPos(role->GetScene(), monster->GetPos(), &get_randpos_idx, &gather_randpos))
				//		{
				//			gather_obj->SetPos(gather_randpos);
				//			role->GetScene()->AddObj(gather_obj);
				//		}
				//	}
				//}

				{
					// 给参与者发奖励
					XianjieBossAllBossHurtMap::iterator boss_hurt_map_it = m_xianjie_boss_hurt_user_map.find(monster->GetMonsterId());
					if (m_xianjie_boss_hurt_user_map.end() != boss_hurt_map_it)
					{
						XianjieBossHurtSet &hurt_user_uid_set = boss_hurt_map_it->second;

						static MailContentParam contentparam; 
						contentparam.Reset();
						contentparam.item_list[0].item_id = xianjie_other_cfg.join_reward.item_id;
						contentparam.item_list[0].is_bind = xianjie_other_cfg.join_reward.is_bind ? 1 : 0;
						contentparam.item_list[0].num = xianjie_other_cfg.join_reward.num;

						for (std::set<int>::iterator uid_it = hurt_user_uid_set.begin(), end = hurt_user_uid_set.end(); uid_it != end; ++uid_it)
						{
							Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(*uid_it));
							if (NULL != target_role)
							{
								if (target_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_XIANJIE_BOSS_JOIN_TIMES) < xianjie_other_cfg.role_reward_limit)
								{
									target_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_XIANJIE_BOSS_JOIN_TIMES);

									int len = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_xianjie_boss_join_times_context, 
										xianjie_other_cfg.role_reward_limit - target_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_XIANJIE_BOSS_JOIN_TIMES));
									if (len > 0)
									{
										MailRoute::MailToUser(IntToUid(*uid_it), SYSTEM_MAIL_REASON_INVALID, contentparam);
									}
								}
							}
						}

						hurt_user_uid_set.clear();    // 清空当前的数据
					}
				}
			}
		}
	}

}

void BossFamilyManager::OnActiveMonsterDie(Monster *monster, Role *role)
{
	if (NULL == role || NULL == monster) return;

	bool is_boss = monster->IsBossMonster();
	const BossFamilyOtherCfg& cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

	int scene_id = role->GetScene()->GetSceneID();
	if (!role->GetScene()->IsActiveBossScene(scene_id))
	{
		return;
	}

	if (is_boss)
	{
		std::map<int, ActiveBossInfo>::iterator iter = m_activeboss_info_map.find(scene_id);
		if (m_activeboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator active_boss_it = iter->second.boss_info_map.find(monster->GetMonsterId());
			if (iter->second.boss_info_map.end() != active_boss_it)
			{
				BossInfo &active_boss = active_boss_it->second;

				active_boss.boss_shield_status = 0;
				active_boss.boss_status = ENBOSSSTATUS_NONEXIST;
				active_boss.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + active_boss.refresh_interval;

				unsigned int min_kill_time = active_boss.killer_info_list[0].killier_time;
				int killer_index = -1;
				for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
				{
					if (0 == active_boss.killer_info_list[i].killer_uid)
					{
						active_boss.killer_info_list[i].killer_uid = role->GetUID();
						active_boss.killer_info_list[i].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
						F_STRNCPY(active_boss.killer_info_list[i].killer_name, role->GetName(), sizeof(GameName));
						killer_index = -1;
						break;
					}
					else
					{
						if (active_boss.killer_info_list[i].killier_time < min_kill_time)
						{
							min_kill_time = active_boss.killer_info_list[i].killier_time;
							killer_index = i;
						}
					}
				}

				if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
				{
					active_boss.killer_info_list[killer_index].killer_uid = role->GetUID();
					active_boss.killer_info_list[killer_index].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					F_STRNCPY(active_boss.killer_info_list[killer_index].killer_name, role->GetName(), sizeof(GameName));
				}

				this->SendBossInfoToAllGateway(active_boss, Protocol::BOSS_ENTER_TYPE_BOSS_ACTIVE, role->GetUID());

				role->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_KILL_BOSS_TYPE, 1, COND_ACTIVE_BOSS);
				role->GetRoleGoal()->CheckCond(COND_TYPE_KILL_BOSS_TYPE, 1, COND_ACTIVE_BOSS);
				role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_KILL_ACTIVE_BOSS, 1);
				role->GetRoleActivity()->AddOpenServerInvestFinishParam(RandActivityOpenServerInvestOtherCfg::INVEST_TYPE_BOSS, 0);
			}
		}

		//合服活动
		role->GetRoleActivity()->OnCombineServerKillBossActivity(monster->GetLevel());
	}

	if (role->GetTeamInfo()->InTeam())
	{
		Team *team = role->GetTeamInfo()->GetMyTeam();

		int team_user_list[MAX_TEAM_MEMBER_NUM]; memset(team_user_list, 0, sizeof(team_user_list));
		int team_user_count = team->GetMemberUidList(team_user_list, MAX_TEAM_MEMBER_NUM);

		if (team_user_count <= 0)
		{
			return;
		}

		for (int i = 0; i < team_user_count; ++i)
		{
			Role *join_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(team_user_list[i]));
			if (NULL == join_role || join_role->GetScene()->GetSceneID() != role->GetScene()->GetSceneID())
			{
				continue;
			}

			CommonDataParam *common_p = join_role->GetCommonDataParam();
			if (common_p->active_angry_value >= 0 && common_p->active_angry_value < cfg.active_max_weary)
			{
				if (is_boss)
				{
					this->SendActiveBossNextFlushInfo(join_role, scene_id);
					join_role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_ACTIVE_BOSS);
				}
				else
				{
					//common_p->active_angry_value += cfg.kill_monster_value;
				}
			}

			this->SendActiveBossInfo(join_role);
		}

	}
	else
	{
		CommonDataParam *common_p = role->GetCommonDataParam();
		if (common_p->active_angry_value >= 0 && common_p->active_angry_value < cfg.active_max_weary)
		{
			if (is_boss)
			{
				this->SendActiveBossNextFlushInfo(role, scene_id);
				role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_ACTIVE_BOSS);
			}
			else
			{
				//common_p->active_angry_value += cfg.kill_monster_value;
			}

			this->SendActiveBossInfo(role);
		}
	}

	const ActiveBossInfoCfg *active_boss_info_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetActiveBossInfo(monster->GetMonsterId());
	if (active_boss_info_cfg != nullptr)
	{
		std::map<int, ActiveBossInfo>::iterator iter = m_activeboss_info_map.find(scene_id);
		if (m_activeboss_info_map.end() != iter)
		{
			std::map<int, BossHurtRankInfo>::iterator hurt_rank_info_it = iter->second.hurt_rank_info_map.find(monster->GetMonsterId());

			if (hurt_rank_info_it != iter->second.hurt_rank_info_map.end())
			{
				BossHurtRankInfo &hurt_rank_info = hurt_rank_info_it->second;
				int rank = 0;
				for (std::vector<BossHurtInfo>::iterator hurt_info_it = hurt_rank_info.hurt_info_list.begin(); hurt_info_it != hurt_rank_info.hurt_info_list.end(); ++hurt_info_it)
				{
					++rank;
					const BossFamilyBossHurtRankCfg::RankItem *rank_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossHurtRankCfg(monster->GetMonsterId(), rank);
					if (rank_cfg != nullptr)
					{
						Role *temp_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(hurt_info_it->uid));
						if (temp_role != nullptr)
						{
							CommonDataParam *common_data = temp_role->GetCommonDataParam();
							if (common_data->active_angry_value + active_boss_info_cfg->add_weary <= cfg.active_max_weary)
							{
								common_data->active_angry_value += active_boss_info_cfg->add_weary;

								int prof = temp_role->GetProf();
								if (prof > 0 && prof < PROF_TYPE_PROF_NO_LIMIT)
								{
									static MailContentParam mail_param; mail_param.Reset();

									SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_active_boss_rank_reward_mail_context, rank);

									for (int j = 0; j < rank_cfg->item_count_list[prof] && j < MAX_ATTACHMENT_ITEM_NUM; ++j)
									{
										mail_param.AddItem(rank_cfg->item_list[prof][j]);
									}

									MailRoute::Instance().MailToRole(temp_role, SYSTEM_MAIL_REASON_INVALID, mail_param);
								}
							}
						}
					}
				}
			}
		}
	}

	// 最后才伤害列表
	{
		std::map<int, ActiveBossInfo>::iterator iter = m_activeboss_info_map.find(scene_id);
		if (m_activeboss_info_map.end() != iter)
		{
			auto hurt_info_it = iter->second.hurt_rank_info_map.find(monster->GetMonsterId());
			if (iter->second.hurt_rank_info_map.end() != hurt_info_it)
			{
				hurt_info_it->second.hurt_info_list.clear();
			}
		}
	}
}

void BossFamilyManager::OnMikuMonsterDie(Monster *monster, Role *killer_role)
{
	this->OnMikuBossDieCheckGiveJoinReward(killer_role, monster);

	//std::map<int, MikuMonsterInfo>::iterator iter = m_miku_monster_info_map.find(scene_id);
	//if (m_miku_monster_info_map.end() != iter)
	//{
	//	std::map<int, MonsterInfo>::iterator miku_monster_it = iter->second.monster_info_map.find(monster->GetMonsterId());
	//	if (iter->second.monster_info_map.end() != miku_monster_it)
	//	{
	//		MonsterInfo & miku_monster = miku_monster_it->second;
	//		miku_monster.monster_status = ENBOSSSTATUS_NONEXIST;
	//		--m_miku_monster_num[miku_monster.scene_id];
	//		this->SendMikuMonsterInfoToAll(scene_id);

	//		unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	//		unsigned int today_zero_time = static_cast<unsigned int>(GetZeroTime(static_cast<time_t>(now_sec)));
	//		unsigned today_sec = now_sec - today_zero_time;

	//		if (today_sec < static_cast<unsigned int>(miku_monster.begin_refresh_time))
	//		{
	//			miku_monster.next_refresh_time = today_zero_time + miku_monster.begin_refresh_time;
	//		}
	//		else if (today_sec > static_cast<unsigned int>(miku_monster.end_refresh_time))
	//		{
	//			int next_day_refresh_interval = EngineAdapter::Instance().NextDayInterval(0, 0, 0) + miku_monster.begin_refresh_time;
	//			miku_monster.next_refresh_time = now_sec + next_day_refresh_interval;
	//		}
	//		else
	//		{
	//			if (miku_monster.refresh_interval > 0)
	//			{
	//				miku_monster.next_refresh_time = now_sec + (miku_monster.refresh_interval - (today_sec - miku_monster.begin_refresh_time) % miku_monster.refresh_interval);
	//			}
	//		}
	//	}
	//}
}

void BossFamilyManager::OnPreciousMonsterDie(Monster *monster, Role *role)
{
	if (NULL == monster)
	{
		return;
	}

	unsigned short monster_obj_id = monster->GetId();

	this->PreciousBossRewardHelper(role, monster->GetMonsterId());

	int pos_type = -1;
	int task_type = -1;
	std::map<ObjID, MonsterInfo>::iterator monster_iter = m_precious_monster_map.find(monster_obj_id);
	if (monster_iter != m_precious_monster_map.end())
	{
		if (MonsterInitParam::MONSTER_TYPE_NORMAL == monster->GetMonsterType())
		{
			if (monster_iter->second.is_great_monster)
			{
				task_type = PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_GREAT_MONSTER;
				pos_type = PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_GREAT_MONSTER;
			}
			else
			{
				task_type = PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_COMMON_MONSTER;
				pos_type = PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_COMMON_MONSTER;
			}
			this->PreciousBossTaskHelper(role, task_type);
		}
	}
	else
	{
		pos_type = PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_BOSS;
		task_type = PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_BOSS;
		this->PreciousBossTaskHelper(role, task_type);
	}

	int monster_id = monster->GetMonsterId();
	if (m_precious_boss_info_map.find(monster_id) != m_precious_boss_info_map.end())
	{
		//下次刷新时间
		{
			m_precious_boss_info_map[monster_id].boss_status = ENBOSSSTATUS_NONEXIST;
			m_precious_boss_info_map[monster_id].next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time())
				+ m_precious_boss_info_map[monster_id].refresh_interval;
		}		
		
		//boss击杀信息
		std::map<int, BossInfo>::iterator iter = m_precious_boss_info_map.find(monster_id);
		if (m_precious_boss_info_map.end() != iter && ENBOSSSTATUS_NONEXIST == iter->second.boss_status)
		{
			BossInfo & boss_info = iter->second;
			unsigned int min_kill_time = boss_info.killer_info_list[0].killier_time;
			int killer_index = -1;
			for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
			{
				if (0 == boss_info.killer_info_list[i].killer_uid)
				{
					boss_info.killer_info_list[i].killer_uid = role->GetUID();
					boss_info.killer_info_list[i].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
					F_STRNCPY(boss_info.killer_info_list[i].killer_name, role->GetName(), sizeof(GameName));
					killer_index = -1;
					break;
				}
				else
				{
					if (boss_info.killer_info_list[i].killier_time < min_kill_time)
					{
						min_kill_time = boss_info.killer_info_list[i].killier_time;
						killer_index = i;
					}
				}
			}

			if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
			{
				boss_info.killer_info_list[killer_index].killer_uid = role->GetUID();
				boss_info.killer_info_list[killer_index].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				F_STRNCPY(boss_info.killer_info_list[killer_index].killer_name, role->GetName(), sizeof(GameName));
			}

			this->AddPreciousBossPos(pos_type, boss_info.born_pos);
		}

		this->SendPreciousBossInfoToAll();
	}
	else if (m_precious_monster_map.find(monster_obj_id) != m_precious_monster_map.end())
	{
		//下次刷新时间
		MonsterInfo &monster_info = m_precious_monster_map[monster_obj_id];
		if (ENBOSSSTATUS_EXIST == monster_info.monster_status && 0 == monster_info.next_refresh_time)
		{
			monster_info.monster_status = ENBOSSSTATUS_NONEXIST;
			monster_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time())
				+ monster_info.refresh_interval;

			this->AddPreciousBossPos(pos_type, monster_info.born_pos);
			m_refresh_precious_monster_vec.push_back(monster_info);
		}
		m_precious_monster_map.erase(monster_obj_id);
	}
}

void BossFamilyManager::OnAttack(Role *attacker, Monster *monster, int &delta_hp)
{
	if (NULL == attacker || NULL == monster) return;

	int scene_id = monster->GetScene()->GetSceneID();
	CommonDataParam *common_p = attacker->GetCommonDataParam();
	if (NULL == common_p)
	{
		return;
	}

	const BossFamilyOtherCfg &bossfamily_othercfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

	if (attacker->GetScene()->IsBossDongKuScene(scene_id))
	{
		long long temp_scene_id = scene_id;
		ObjID monster_obj_id = monster->GetId();
		long long monster_set_id = (long long)((temp_scene_id << 32) + monster_obj_id);
		if (m_mikuboss_set.end() != m_mikuboss_set.find(monster_set_id))
		{
			if (common_p->miku_boss_weary >= bossfamily_othercfg.weary_upper_limit)
			{
				attacker->NoticeNum(errornum::EN_BOSS_DONGKU_WEARY_LIMIT);
				delta_hp = 0;
			}

			if (delta_hp < 0)
			{
				attacker->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_CAUSE_HARM_ON_BOSS, -delta_hp, COND_MIKU_BOSS);
				attacker->GetRoleGoal()->CheckCond(COND_TYPE_CAUSE_HARM_ON_BOSS, -delta_hp, COND_MIKU_BOSS);
			}
		}
	}
	else if (attacker->GetScene()->IsDabaoBossScene(scene_id))
	{
		if (common_p->dabao_angry_value >= bossfamily_othercfg.max_value)
		{
			delta_hp = 0;
		}

		if (delta_hp < 0)
		{
			attacker->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_CAUSE_HARM_ON_BOSS, -delta_hp, COND_DABAO_BOSS);
			attacker->GetRoleGoal()->CheckCond(COND_TYPE_CAUSE_HARM_ON_BOSS, -delta_hp, COND_DABAO_BOSS);
		}
	}
	else if (attacker->GetScene()->IsActiveBossScene(scene_id))
	{
		this->OnAttackActiveBoss(attacker, monster, delta_hp);
	}
	else if (attacker->GetScene()->IsXianjieBossScene(scene_id))
	{
		if (NULL == attacker || NULL == monster || delta_hp >= 0)
		{
			return;
		}

		if (monster->IsBossMonster())    // 野外boss才加入这个列表，有可能别的boss也会加进去 
		{
			XianjieBossHurtSet &boss_hurt_info = m_xianjie_boss_hurt_user_map[monster->GetMonsterId()];
			boss_hurt_info.insert(attacker->GetUID());
		}
	}
}

bool BossFamilyManager::CanFlyByShoe(Role *role, int target_scene_id)
{
	if (Scene::IsBossFamilyScene(target_scene_id))
	{
		role->NoticeNum(errornum::EN_NOT_FLY_BY_SHOE_BOSS_FAMILY_LIMIT);
		return false;
	}

	if (Scene::IsDabaoBossScene(target_scene_id))
	{
		role->NoticeNum(errornum::EN_NOT_FLY_BY_SHOE_DABAO_LIMIT);
		return false;
	}

	if (Scene::IsActiveBossScene(target_scene_id))
	{
		role->NoticeNum(errornum::EN_NOT_FLY_BY_SHOE_ACTIVE_LIMIT);
		return false;
	}

	if (Scene::IsBossDongKuScene(target_scene_id))
	{
		role->NoticeNum(errornum::EN_NOT_FLY_BY_SHOE_BOSS_DONGKU_LIMIT);
		return false;
	}

	return true;
}

// void BossFamilyManager::CheckDabaoBossTime(Role *role)
// {
// 	const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
// 
// 	if (!role->GetScene()->IsDabaoBossScene(role->GetScene()->GetSceneID()))
// 	{
// 		return;
// 	}
// 
// 	CommonDataParam *common_p = role->GetCommonDataParam();
// 
// 	// 策划需求愤怒值满不退出场景，打怪不扣血
// 	if (common_p->dabao_angry_value >= other_cfg.max_value)
// 	{
// 		World::GetInstWorld()->GetSceneManager()->GoTo(role, other_cfg.leave_scene_id, 0, other_cfg.leave_pos);
// 	}
// }

void BossFamilyManager::OnEnterBossFamily(Role *role, Protocol::CSEnterBossFamily *msg)
{
	if (NULL == role || NULL == msg) return;

	if (Protocol::BOSS_ENTER_TYPE_IVNALID >= msg->enter_type || Protocol::BOSS_ENTER_TYPE_MAX <= msg->enter_type)
		return;

	if (Protocol::BOSS_ENTER_LEAVE_BOSS_SCENE == msg->enter_type)
	{
		if (!Scene::IsBossFamilyScene(role->GetScene()->GetSceneID()) && !Scene::IsDabaoBossScene(role->GetScene()->GetSceneID()) 
			&& !Scene::IsBossDongKuScene(role->GetScene()->GetSceneID()) && !Scene::IsActiveBossScene(role->GetScene()->GetSceneID())
			&& !Scene::IsPerciousBossScene(role->GetScene()->GetSceneID()))
			return;

		const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
		gamelog::g_log_debug.printf(LL_DEBUG, "BOSS_ENTER_LEAVE_BOSS_SCENE: %s[%d] [scene_id:%d]", role->GetName(), UidToInt(role->GetUserId()), other_cfg.leave_scene_id);
		World::GetInstWorld()->GetSceneManager()->GoTo(role, other_cfg.leave_scene_id, 0, other_cfg.leave_pos);
	}

	if (role->GetRoleStatusManager()->IsInFB())
	{
		role->NoticeNum(errornum::EN_CAN_NOT_ENTER_BOSS);
		return;
	}

	const BossFamilyEnterConditionCfg * enter_condition_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetEnterConditionInfo(role, msg->scene_id);
	if (NULL == enter_condition_cfg) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(enter_condition_cfg->scene_id, 0);
	if (NULL == scene) return;

	if (msg->scene_id == role->GetScene()->GetSceneID()) return;

	{
		// 检查双人坐骑的另一半是否足够等级进入目标场景
		MultiMountBindItem *bind_info = role->GetMultiMount()->GetMountOnInfo();
		if (NULL != bind_info && bind_info->follower_uid != role->GetUID())
		{
			Role *follower_role = role->GetScene()->GetRoleByUID(bind_info->follower_uid);
			if (NULL != follower_role && !SceneRegister::Instance().CheckSceneLevelLimit(follower_role, msg->scene_id))
			{
				follower_role->NoticeNum(errornum::EN_SCENE_TRANSPORT_LEVEL_LIMIT);
				role->NoticeNum(errornum::EN_FOLLOWER_LEVEL_NOT_ENOUGH);
				return;
			}
		}
	}

	if (!SceneRegister::Instance().CheckSceneLevelLimit(role, msg->scene_id))
	{
		role->NoticeNum(errornum::EN_SCENE_TRANSPORT_LEVEL_LIMIT);
		return;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	stuff_list[0].item_id = enter_condition_cfg->need_item_id;
	stuff_list[0].num = enter_condition_cfg->need_item_num;
	stuff_list[0].buyable = false;
	int use_gold = 0;

	Knapsack *knapsack = role->GetKnapsack();

	if (enter_condition_cfg->free_vip_level == 0 || role->GetVip()->GetVipLevel() < enter_condition_cfg->free_vip_level)
	{
		if (0 == enter_condition_cfg->need_item_id)
		{
			use_gold = enter_condition_cfg->cost_gold;
			if (use_gold > 0 && !knapsack->GetMoney()->AllGoldMoreThan(use_gold))
			{
				role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}
		else
		{
			if (0 == enter_condition_cfg->need_item_num || NULL == ITEMPOOL->GetItem(enter_condition_cfg->need_item_id))
			{
				role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
				return;
			}
			else
			{
				if (NULL == knapsack || knapsack->IsLock() || !ItemExtern::GetConsumeListByOrder(role, false, 1, stuff_list, &consume_list, true))
				{
					return;
				}
			}
		}
	}

	Posi enter_pos(0, 0);

	switch (msg->enter_type)
	{
	case Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY:
	{
		if (role->GetLevel() < enter_condition_cfg->min_lv || role->GetLevel() > enter_condition_cfg->max_lv) return;

		const BossFamilyBossInfoCfg *boss_info_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyBossInfo(msg->boss_id);
		if (nullptr == boss_info_cfg)
		{
			return;
		}

		enter_pos = boss_info_cfg->born_pos;

		if (Scene::IsBossFamilyScene(msg->scene_id))
		{
			if (use_gold > 0 && !knapsack->GetMoney()->UseAllGold(use_gold, "EnterBossFamily"))
			{
				return;
			}

			if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "EnterBossFamily"))
				return;

			this->SendFamilyBossInfo(role, msg->scene_id);
		}
		else
		{
			return;
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_MIKU:
	{
		if (!Scene::IsBossDongKuScene(msg->scene_id))
			return;

		if (Scene::IsBossDongKuScene(msg->scene_id))
		{
			CommonDataParam *common_p = role->GetCommonDataParam();
			if (NULL == common_p) return;

// 				  const BossFamilyOtherCfg& other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
// 				  if (common_p->miku_boss_weary >= other_cfg.weary_upper_limit)
// 				  {
// 					  role->NoticeNum(errornum::EN_SCENE_TRANSPORT_WEARY_LIMIT);
// 					  return;
// 				  }

			if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "EnterBossFamily"))
				return;

			this->SendMikuBossInfo(role, msg->scene_id);

			const BossFamilyMikuBossInfoCfg *mikong_boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetMikuBossInfo(msg->boss_id);
			if (nullptr != mikong_boss_cfg)
			{
				enter_pos = mikong_boss_cfg->born_pos;
			}
		}
		else
		{
			return;
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_DABAO:
	{
		if (!Scene::IsDabaoBossScene(msg->scene_id))
			return;

		if (Scene::IsDabaoBossScene(msg->scene_id))
		{
			const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

			int cost_gold = 0;

			if (!role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_DABAO_ENTER_COUNT, other_cfg.dabao_free_times))
			{
				if (0 == msg->is_buy_dabao_times)
				{
					role->NoticeNum(errornum::EN_ENTER_DABAO_MAP_COUNT_LIMIT);
					return;
				}

				int today_buy_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_DABAO_BOSS_BUY_COUNT);
				cost_gold = LOGIC_CONFIG->GetBossFaimlyConfig().GetDabaoBossBuyCountCost(today_buy_count);
				if (cost_gold <= 0 || !role->GetKnapsack()->GetMoney()->GoldMoreThan(cost_gold))
				{
					role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
					return;
				}
			}

			if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "EnterBossFamily"))
				return;

			if (cost_gold > 0)
			{
				if (!role->GetKnapsack()->GetMoney()->UseGold(cost_gold, "EnterDabaoBoss"))
					return;

				role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_DABAO_BOSS_BUY_COUNT);

				role->GetRoleActivity()->AddTurntableScore(cost_gold);
			}

			CommonDataParam *common_p = role->GetCommonDataParam();
			if (common_p->dabao_angry_value > 0)
			{
				common_p->dabao_angry_value = 0;
			}

			if (common_p->dabao_kick_time > 0)
			{
				common_p->dabao_kick_time = 0;
			}

			role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_DABAO_ENTER_COUNT);
			this->SendDabaoBossInfo(role);
			this->SendDabaoBossNextFlushInfo(role, msg->scene_id);
		}
		else
		{
			return;
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_ACTIVE:
	{
		if (!Scene::IsActiveBossScene(msg->scene_id))
			return;

		CommonDataParam *common_p = role->GetCommonDataParam();
		if (NULL == common_p) return;

		const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
		if (common_p->active_angry_value >= other_cfg.active_max_weary)
		{
			role->NoticeNum(errornum::EN_SCENE_TRANSPORT_ANGRY_LIMIT);
			return;
		}

		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "EnterActiveBossFamily"))
		{
			role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
			return;
		}

		role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_ACTIVE_ENTER_COUNT);
		this->SendActiveBossInfo(role);
		this->SendActiveBossNextFlushInfo(role, msg->scene_id);

		const ActiveBossInfoCfg *active_boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetActiveBossInfo(msg->boss_id);
		if (nullptr != active_boss_cfg)
		{
			enter_pos = active_boss_cfg->born_pos;
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_PRECIOUS:
	{
		const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
		if (other_cfg.precious_boss_limit_level > role->GetLevel())
		{
			role->NoticeNum(errornum::EN_SCENE_TRANSPORT_LEVEL_LIMIT);
			return;
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_XIANJIE:
	{
		if (!Scene::IsXianjieBossScene(msg->scene_id))
		{
			return;
		}

		LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieRandomPos(msg->boss_id, &enter_pos);
	}
	break;

	default:
		return;
	}

	{
		const int OFF_SET = 6;
		enter_pos.x += (OFF_SET - RandomNum(OFF_SET * 2));
		enter_pos.y += (OFF_SET - RandomNum(OFF_SET * 2));
	}

	World::GetInstWorld()->GetSceneManager()->GoTo(role, enter_condition_cfg->scene_id, 0, enter_pos);
}

void BossFamilyManager::OnGetBossInfoReq(Role *role, int enter_type)
{
	if (NULL == role)
	{
		return;
	}

	switch (enter_type)
	{
	case Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY:
	{
		this->OnFamilyBossInfoReq(role);
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_MIKU:
	{
		this->OnMikuBossInfoReq(role);
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_DABAO:
	{
		this->OnDabaoBossInfoReq(role);
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_ACTIVE:
	{
		this->OnActiveBossInfoReq(role);
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_PRECIOUS:
	{
		this->SendPreciousBossInfo(role);
	}
	break;

	default:
		return;
	}
}

void BossFamilyManager::OnFamilyBossInfoReq(Role *role)
{
	if (NULL == role) return;

	const std::set<int> & family_boss_scene_id_set = LOGIC_CONFIG->GetBossFaimlyConfig().GetFamilyBossSceneIDSet();
	std::set<int>::const_iterator it = family_boss_scene_id_set.begin();
	for (; it != family_boss_scene_id_set.end(); ++it)
	{
		if (role->GetScene()->IsBossFamilyScene(*it))
		{
			this->SendFamilyBossInfo(role, *it);
		}
	}
}

void BossFamilyManager::OnMikuBossInfoReq(Role *role)
{
	if (NULL == role) return;

	const std::set<int> & miku_boss_scene_id_set = LOGIC_CONFIG->GetBossFaimlyConfig().GetMikuBossSceneIDSet();
	std::set<int>::const_iterator it = miku_boss_scene_id_set.begin();
	for (; it != miku_boss_scene_id_set.end(); ++it)
	{
		if (role->GetScene()->IsBossDongKuScene(*it))
		{
			this->SendMikuBossInfo(role, *it);
		}
	}
}

void BossFamilyManager::OnDabaoBossInfoReq(Role *role)
{
	if (NULL == role) return;

	this->SendDabaoBossInfo(role);
	const std::set<int> & dabao_boss_scene_id_set = LOGIC_CONFIG->GetBossFaimlyConfig().GetDaobaoBossSceneIDSet();
	std::set<int>::const_iterator it = dabao_boss_scene_id_set.begin();
	for (; it != dabao_boss_scene_id_set.end(); ++it)
	{
		if (role->GetScene()->IsDabaoBossScene(*it))
		{
			this->SendDabaoBossNextFlushInfo(role, *it);
		}
	}
}

void BossFamilyManager::OnActiveBossInfoReq(Role *role)
{
	if (NULL == role) return;

	this->SendActiveBossInfo(role);
	const std::set<int> &active_boss_scene_id_set = LOGIC_CONFIG->GetBossFaimlyConfig().GetActiveBossSceneIDSet();
	std::set<int>::const_iterator it = active_boss_scene_id_set.begin();
	for (; it != active_boss_scene_id_set.end(); ++it)
	{
		this->SendActiveBossNextFlushInfo(role, *it);
	}
}

void BossFamilyManager::OnXianjieBossInfoReq(Role *role)
{
	if (nullptr == role)
	{
		return;
	}

	int join_limit = LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieBossOtherCfg().role_reward_limit;
	if (role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_XIANJIE_BOSS_JOIN_TIMES) < join_limit)
	{
		this->SendXianjieAllBossInfo(role);
	}
}

void BossFamilyManager::OnGuajiBossInfoReq(Role *role)
{
	if (nullptr == role)
	{
		return;
	}

	const GuajiScenePosCfg *cfg = LOGIC_CONFIG->GetGuajiSceneConfig().GetSuitableGuajiSceneCfg(role->GetLevel());
	if (nullptr != cfg)
	{
		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(cfg->scene_id, 0);
		if (nullptr != scene)
		{
			int max_level = 0;
			unsigned short monster_id = 0;

			SceneMonsterLogic::MonsterGeneraterList &monster_gen_list = scene->GetMonsterLogic()->GetMonsterGenList();
			for (SceneMonsterLogic::MonsterGeneraterListIt it = monster_gen_list.begin(); it != monster_gen_list.end(); ++it)
			{
				MonsterGenerater *monster_generater = *it;
				if (nullptr != monster_generater)
				{
					const MonsterInitParam *monster_p = MONSTERPOOL->GetMonsterParam(monster_generater->GetMonsterID());
					if (nullptr != monster_p && MonsterInitParam::MONSTER_TYPE_BOSS == monster_p->monster_type && !monster_generater->IsInRefreshInterval())
					{
						if (max_level < monster_p->level)
						{
							max_level = monster_p->level;
							monster_id = monster_p->monster_id;
						}
					}
				}
			}

			if (monster_id > 0)
			{
				Protocol::SCGuajiBossRefresh boss_info;
				boss_info.boss_id = monster_id;
				boss_info.scene_id = static_cast<short>(cfg->scene_id);

				EngineAdapter::Instance().NetSend(role->GetNetId(), (char *)&boss_info, sizeof(boss_info));
			}
		}
	}
}

void BossFamilyManager::OnBossKillerInfoReq(Role *role, int boss_type, int boss_id, int scene_id)
{
	if (NULL == role) return;

	if (Protocol::BOSS_ENTER_TYPE_IVNALID >= boss_type || Protocol::BOSS_ENTER_TYPE_MAX <= boss_type)
	{
		return;
	}

	switch (boss_type)
	{
	case Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY:
	{
		if (!Scene::IsBossFamilyScene(scene_id))
			return;

		std::map<int, FamilyBossInfo>::iterator iter = m_familyboss_info_map.find(scene_id);
		if (m_familyboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.find(boss_id);
			if (iter->second.boss_info_map.end() != family_boss)
			{
				this->SendBossKillerList(role, family_boss->second);
			}
		}
		else if (m_familyboss_info_map.end() == iter)
		{
			iter = m_cross_familyboss_info_map.find(scene_id);
			if (iter != m_cross_familyboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.find(boss_id);
				if (iter->second.boss_info_map.end() != family_boss)
				{
					this->SendBossKillerList(role, family_boss->second);
				}
			}
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_MIKU:
	{
		if (!Scene::IsBossDongKuScene(scene_id))
			return;

		std::map<int, MikuBossInfo>::iterator iter = m_mikuboss_info_map.find(scene_id);
		if (m_mikuboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator miku_boss = iter->second.boss_info_map.find(boss_id);
			if (iter->second.boss_info_map.end() != miku_boss)
			{
				this->SendBossKillerList(role, miku_boss->second);
			}
		}
		else if (m_mikuboss_info_map.end() == iter)
		{
			iter = m_cross_mikuboss_info_map.find(scene_id);
			if (iter != m_cross_mikuboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator miku_boss = iter->second.boss_info_map.find(boss_id);
				if (iter->second.boss_info_map.end() != miku_boss)
				{
					this->SendBossKillerList(role, miku_boss->second);
				}
			}
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_DABAO:
	{
		if (!Scene::IsDabaoBossScene(scene_id))
			return;

		std::map<int, DabaoBossInfo>::iterator iter = m_dabaoboss_info_map.find(scene_id);
		if (m_dabaoboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator dabao_boss = iter->second.boss_info_map.find(boss_id);
			if (iter->second.boss_info_map.end() != dabao_boss)
			{
				this->SendBossKillerList(role, dabao_boss->second);
			}
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_ACTIVE:
	{
		if (!Scene::IsActiveBossScene(scene_id))
			return;

		std::map<int, ActiveBossInfo>::iterator iter = m_activeboss_info_map.find(scene_id);
		if (m_activeboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator active_boss = iter->second.boss_info_map.find(boss_id);
			if (iter->second.boss_info_map.end() != active_boss)
			{
				this->SendBossKillerList(role, active_boss->second);
			}
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_PRECIOUS:
	{
		if (!Scene::IsPerciousBossScene(scene_id))
			return;

		std::map<int, BossInfo>::iterator iter = m_precious_boss_info_map.find(boss_id);
		if (iter != m_precious_boss_info_map.end())
		{
			this->SendBossKillerList(role, iter->second);
		}
	}
	break;

	default:
		return;
	}
}

void BossFamilyManager::OnFollowBossReq(Role *role, int boss_type, int boss_id, int scene_id)
{
	if (NULL == role) return;

	if (Protocol::BOSS_ENTER_TYPE_IVNALID >= boss_type || Protocol::BOSS_ENTER_TYPE_MAX <= boss_type)
	{
		return;
	}

	bool is_boss = false;
	switch (boss_type)
	{
	case Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY:
	{
		if (!Scene::IsBossFamilyScene(scene_id))
			return;

		std::map<int, FamilyBossInfo>::iterator iter = m_familyboss_info_map.find(scene_id);
		if (m_familyboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.find(boss_id);
			if (iter->second.boss_info_map.end() != family_boss)
			{
				is_boss = true;
			}
		}
		else if (m_familyboss_info_map.end() == iter)
		{
			iter = m_cross_familyboss_info_map.find(scene_id);
			if (iter != m_cross_familyboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.find(boss_id);
				if (iter->second.boss_info_map.end() != family_boss)
				{
					is_boss = true;
				}
			}
		}
	}
	break;

	case Protocol::BOSS_ENTER_TYPE_BOSS_MIKU:
	{
		if (!Scene::IsBossDongKuScene(scene_id))
			return;

		std::map<int, MikuBossInfo>::iterator iter = m_mikuboss_info_map.find(scene_id);
		if (m_mikuboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator miku_boss = iter->second.boss_info_map.find(boss_id);
			if (iter->second.boss_info_map.end() != miku_boss)
			{
				is_boss = true;
			}
		}
		else if (m_mikuboss_info_map.end() == iter)
		{
			iter = m_cross_mikuboss_info_map.find(scene_id);
			if (iter != m_cross_mikuboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator miku_boss = iter->second.boss_info_map.find(boss_id);
				if (iter->second.boss_info_map.end() != miku_boss)
				{
					is_boss = true;
				}
			}
		}
	}
	break;

	default:
		return;
	}

	if (is_boss)
	{
		role->GetFollowBossManager()->FollowBoss(boss_type, boss_id, scene_id);
	}
}

void BossFamilyManager::OnUnFollowBossReq(Role *role, int boss_type, int boss_id, int scene_id)
{
	if (NULL == role || 0 >= boss_id) return;

	if (Protocol::BOSS_ENTER_TYPE_IVNALID >= boss_type || Protocol::BOSS_ENTER_TYPE_MAX <= boss_type)
	{
		return;
	}

	if (!Scene::IsBossFamilyScene(scene_id) && !Scene::IsBossDongKuScene(scene_id) && !Scene::IsDabaoBossScene(scene_id) && !Scene::IsActiveBossScene(scene_id))
	{
		return;
	}

	role->GetFollowBossManager()->UnFollowBoss(boss_type, boss_id, scene_id);
}

void BossFamilyManager::OnBossFamilyBuyGatherTimes(Role *role)
{
	if (nullptr == role)
	{
		return;
	}

	CommonDataParam *common_p = role->GetCommonDataParam();

	const BossFamilyGatherBuyCfg *buy_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyGatherBuyCfg(common_p->boss_family_buy_gathter_times + 1);
	if (nullptr == buy_cfg)
	{
		role->NoticeNum(errornum::EN_BOSS_FAMILY_BUY_GATHER_TIMES_LIMIT);
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->GoldMoreThan(buy_cfg->need_gold))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->UseGold(buy_cfg->need_gold, "BossFamilyManager::OnBossFamilyBuyGatherTimes"))
	{
		return;
	}

	common_p->boss_family_buy_gathter_times += 1;

	this->SendBossRoleInfo(role);
}

void BossFamilyManager::OnEnterActiveBossScene(Role *role, int scene_id)
{
	if (nullptr == role) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (nullptr == scene)
	{
		return;
	}

	int monster_num = scene->MonsterNum();
	for (int i = 0; i < monster_num; ++i)
	{
		Monster *monster = scene->GetMonsterByIndex(i);
		if (monster != nullptr)
		{
			this->SendBossHurtRankInfo(monster, role);
		}
	}
}

void BossFamilyManager::SendDabaoBossInfo(Role *role)
{
	if (NULL == role) return;

	static Protocol::SCDabaoBossInfo gfi;
	CommonDataParam *common_p = role->GetCommonDataParam();
	gfi.dabao_angry_value = common_p->dabao_angry_value;
	gfi.enter_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_DABAO_ENTER_COUNT);

	const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
	if (common_p->dabao_angry_value >= other_cfg.max_value)
	{
		common_p->dabao_kick_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + m_dabao_kick_delay_time;
	}

	gfi.kick_time = common_p->dabao_kick_time;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sizeof(gfi));
}

void BossFamilyManager::SendXianjieAllBossInfo(Role *role)
{
	if (NULL == role) return;

	static Protocol::SCXianjieBossInfo gfi;
	gfi.count = 0;

	for (std::map<int, XianjieBossInfo>::iterator xianjie_sceneinfo_it = m_xianjie_sceneinfo_map.begin(); xianjie_sceneinfo_it != m_xianjie_sceneinfo_map.end(); xianjie_sceneinfo_it++)
	{
		std::map<int, BossInfo>::iterator xianjie_boss_it = xianjie_sceneinfo_it->second.boss_info_map.begin();
		for (; gfi.count < Protocol::SCXianjieBossInfo::MAX_BOSS_COUNT && xianjie_sceneinfo_it->second.boss_info_map.end() != xianjie_boss_it; xianjie_boss_it++)
		{
			gfi.boss_list[gfi.count].boss_id = xianjie_boss_it->second.boss_id;
			gfi.boss_list[gfi.count].status = xianjie_boss_it->second.boss_status;
			gfi.boss_list[gfi.count].next_refresh_time = xianjie_boss_it->second.next_refresh_time;

			++gfi.count;
		}
	}

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sizeof(gfi));
}

void BossFamilyManager::SendActiveBossInfo(Role *role)
{
	if (NULL == role) return;

	static Protocol::SCActiveBossInfo gfi;
	CommonDataParam *common_p = role->GetCommonDataParam();
	gfi.active_angry_value = common_p->active_angry_value;
	gfi.enter_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_ACTIVE_ENTER_COUNT);

	const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
	if (common_p->active_angry_value >= other_cfg.active_max_weary)
	{
		common_p->active_kick_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + m_active_kick_delay_time;
	}

	gfi.kick_time = common_p->active_kick_time;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sizeof(gfi));
}

void BossFamilyManager::SendFamilyBossInfo(Role *role, int scene_id)
{
	if (NULL == role) return;

	static Protocol::SCFamilyBossInfo gfi;
	gfi.count = 0;

	if (0 == scene_id)
	{
		scene_id = role->GetScene()->GetSceneID();
	}	

	gfi.scene_id = scene_id;

	std::map<int, FamilyBossInfo>::iterator iter = m_familyboss_info_map.find(scene_id);
	if (m_familyboss_info_map.end() != iter)
	{
		std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.begin();
		for (; gfi.count < Protocol::SCFamilyBossInfo::MAX_BOSS_COUNT && iter->second.boss_info_map.end() != family_boss; family_boss++)
		{
			gfi.boss_list[gfi.count].boss_id = family_boss->second.boss_id;
			gfi.boss_list[gfi.count].status = family_boss->second.boss_status;
			gfi.boss_list[gfi.count].next_refresh_time = family_boss->second.next_refresh_time;
			gfi.boss_list[gfi.count].tombstone_left_gather_times = family_boss->second.tombstone_gather_remain_times;
			gfi.boss_list[gfi.count].tombstone_disappear_timestamp = family_boss->second.tombstone_gather_disappear_timestamp;

			++gfi.count;
		}
	}
	else if (m_familyboss_info_map.end() == iter)
	{
		auto cross_iter = m_cross_familyboss_info_map.find(scene_id);
		if (m_cross_familyboss_info_map.end() != cross_iter)
		{
			std::map<int, BossInfo>::iterator family_boss = cross_iter->second.boss_info_map.begin();
			for (; gfi.count < Protocol::SCFamilyBossInfo::MAX_BOSS_COUNT && cross_iter->second.boss_info_map.end() != family_boss; family_boss++)
			{
				gfi.boss_list[gfi.count].boss_id = family_boss->second.boss_id;
				gfi.boss_list[gfi.count].status = family_boss->second.boss_status;
				gfi.boss_list[gfi.count].next_refresh_time = family_boss->second.next_refresh_time;
				gfi.boss_list[gfi.count].tombstone_left_gather_times = family_boss->second.tombstone_gather_remain_times;
				gfi.boss_list[gfi.count].tombstone_disappear_timestamp = family_boss->second.tombstone_gather_disappear_timestamp;

				++gfi.count;
			}
		}
	}

	int sendlen = sizeof(gfi) - sizeof(gfi.boss_list[0]) * (Protocol::SCFamilyBossInfo::MAX_BOSS_COUNT - gfi.count);
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sendlen);

	this->SendBossRoleInfo(role);
}

void BossFamilyManager::SendMikuBossInfo(Role *role, int scene_id)
{
	if (NULL == role) return;

	static Protocol::SCMikuBossInfo gfi;
	CommonDataParam *common_p = role->GetCommonDataParam();
	gfi.miku_boss_weary = common_p->miku_boss_weary;
	gfi.reserve = 0;
	gfi.count = 0;
	gfi.scene_id = role->GetScene()->GetSceneID();
	gfi.miku_monster_num = 0;

	std::map<int, MikuBossInfo>::iterator iter = m_mikuboss_info_map.find(role->GetScene()->GetSceneID());
	if (scene_id != 0)
	{
		iter = m_mikuboss_info_map.find(scene_id);
		gfi.scene_id = scene_id;
	}

	if (m_miku_monster_num.find(gfi.scene_id) != m_miku_monster_num.end())
	{
		gfi.miku_monster_num = m_miku_monster_num[gfi.scene_id];
	}

	if (m_mikuboss_info_map.end() != iter)
	{
		std::map<int, BossInfo>::iterator miku_boss = iter->second.boss_info_map.begin();
		for (; gfi.count < Protocol::SCMikuBossInfo::MAX_BOSS_COUNT && iter->second.boss_info_map.end() != miku_boss; miku_boss++)
		{
			gfi.boss_list[gfi.count].boss_id = miku_boss->second.boss_id;
			gfi.boss_list[gfi.count].status = miku_boss->second.boss_status;
			gfi.boss_list[gfi.count].next_refresh_time = miku_boss->second.next_refresh_time;
			++gfi.count;
		}
	}
	else if (m_mikuboss_info_map.end() == iter)
	{
		auto cross_iter = m_cross_mikuboss_info_map.find(scene_id);
		if (m_cross_mikuboss_info_map.end() != cross_iter)
		{
			std::map<int, BossInfo>::iterator miku_boss_it = cross_iter->second.boss_info_map.begin();
			for (; gfi.count < Protocol::SCMikuBossInfo::MAX_BOSS_COUNT && cross_iter->second.boss_info_map.end() != miku_boss_it; miku_boss_it++)
			{
				gfi.boss_list[gfi.count].boss_id = miku_boss_it->second.boss_id;
				gfi.boss_list[gfi.count].status = miku_boss_it->second.boss_status;
				gfi.boss_list[gfi.count].next_refresh_time = miku_boss_it->second.next_refresh_time;

				++gfi.count;
			}
		}
	}

	int sendlen = sizeof(gfi) - sizeof(gfi.boss_list[0]) * (Protocol::SCMikuBossInfo::MAX_BOSS_COUNT - gfi.count);
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sendlen);
}

void BossFamilyManager::SendMikuMonsterInfo(Role *role, int scene_id)
{
	//if (NULL == role) return;

	//static Protocol::SCMikuMonsterInfo gfi;
	//gfi.miku_monster_num = 0;

	//if (m_miku_monster_num.find(scene_id) != m_miku_monster_num.end())
	//{
	//	gfi.miku_monster_num = m_miku_monster_num[scene_id];
	//}

	//EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sizeof(Protocol::SCMikuMonsterInfo));
}

void BossFamilyManager::SendFamilyBossInfoToAll(int scene_id)
{
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene) return;

	for (int i = 0; i < (int)scene->RoleNum(); ++i)
	{
		Role *temp_role = scene->GetRoleByIndex(i);
		if (NULL == temp_role) continue;
		this->SendFamilyBossInfo(temp_role);
	}
}

void BossFamilyManager::SendMikuBossInfoToAll(int scene_id)
{
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene) return;

	for (int i = 0; i < (int)scene->RoleNum(); ++i)
	{
		Role *temp_role = scene->GetRoleByIndex(i);
		if (NULL == temp_role) continue;
		this->SendMikuBossInfo(temp_role);
	}
}

void BossFamilyManager::SendMikuMonsterInfoToAll(int scene_id)
{
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene) return;

	for (int i = 0; i < (int)scene->RoleNum(); ++i)
	{
		Role *temp_role = scene->GetRoleByIndex(i);
		if (NULL == temp_role) continue;
		this->SendMikuMonsterInfo(temp_role, scene_id);
	}
}

void BossFamilyManager::SendBossRoleInfo(Role *role)
{
	if (NULL == role) return;

	const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

	static Protocol::SCBossRoleInfo gfi;
	CommonDataParam *common_p = role->GetCommonDataParam();

	gfi.miku_boss_weary = common_p->miku_boss_weary;
	gfi.boss_family_left_gather_times = common_p->boss_family_buy_gathter_times + other_cfg .boss_family_daily_free_gather_times - common_p->boss_family_gather_times;
	gfi.boss_family_buy_gather_times = common_p->boss_family_buy_gathter_times;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sizeof(gfi));
}

void BossFamilyManager::SendDabaoBossNextFlushInfo(Role *role, int scene_id)
{
	if (NULL == role)
	{
		return;
	}

	if (!role->GetScene()->IsDabaoBossScene(scene_id))
	{
		return;
	}

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene)
	{
		return;
	}

	Protocol::SCDabaoBossNextFlushInfo gfi;
	gfi.scene_id = scene_id;
	gfi.count = 0;

	std::map<int, DabaoBossInfo>::iterator iter = m_dabaoboss_info_map.find(role->GetScene()->GetSceneID());
	if (scene_id != 0)
	{
		iter = m_dabaoboss_info_map.find(scene_id);
	}

	if (m_dabaoboss_info_map.end() != iter)
	{
		std::map<int, BossInfo>::iterator dabao_boss = iter->second.boss_info_map.begin();
		for (; gfi.count < Protocol::SCDabaoBossNextFlushInfo::MAX_BOSS_COUNT && iter->second.boss_info_map.end() != dabao_boss; dabao_boss++)
		{
			if (ENBOSSSTATUS_NONEXIST == dabao_boss->second.boss_status)
			{
				gfi.boss_list[gfi.count].boss_id = dabao_boss->second.boss_id;
				gfi.boss_list[gfi.count].next_refresh_time = dabao_boss->second.next_refresh_time;
				++gfi.count;
			}
		}
	}

	if (0 < gfi.count)
	{
		int sendlen = sizeof(gfi) - sizeof(gfi.boss_list[0]) * (Protocol::SCDabaoBossNextFlushInfo::MAX_BOSS_COUNT - gfi.count);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sendlen);
	}
}

void BossFamilyManager::SendActiveBossNextFlushInfo(Role *role, int scene_id)
{
	if (NULL == role)
	{
		return;
	}

	if (!role->GetScene()->IsActiveBossScene(scene_id))
	{
		return;
	}

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene)
	{
		return;
	}

	Protocol::SCActiveBossNextFlushInfo gfi;
	gfi.scene_id = scene_id;
	gfi.count = 0;

	std::map<int, ActiveBossInfo>::iterator iter = m_activeboss_info_map.find(role->GetScene()->GetSceneID());
	if (scene_id != 0)
	{
		iter = m_activeboss_info_map.find(scene_id);
	}

	if (m_activeboss_info_map.end() != iter)
	{
		std::map<int, BossInfo>::iterator active_boss = iter->second.boss_info_map.begin();
		for (; gfi.count < Protocol::SCActiveBossNextFlushInfo::MAX_BOSS_COUNT && iter->second.boss_info_map.end() != active_boss; active_boss++)
		{
			if (ENBOSSSTATUS_NONEXIST == active_boss->second.boss_status)
			{
				gfi.boss_list[gfi.count].boss_id = active_boss->second.boss_id;
				gfi.boss_list[gfi.count].next_refresh_time = active_boss->second.next_refresh_time;
				++gfi.count;
			}
		}
	}

	if (0 < gfi.count)
	{
		int sendlen = sizeof(gfi) - sizeof(gfi.boss_list[0]) * (Protocol::SCActiveBossNextFlushInfo::MAX_BOSS_COUNT - gfi.count);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sendlen);
	}
}

void BossFamilyManager::SendBossInfoToAllGateway(BossInfo boss_info, int boss_type, int killer_uid)
{
	static Protocol::SCBossInfoToAll bita;
	if (0 >= boss_info.boss_id)
	{
		return;
	}

	if (Protocol::BOSS_ENTER_TYPE_IVNALID >= boss_type || Protocol::BOSS_ENTER_TYPE_MAX <= boss_type)
	{
		return;
	}

	if (!Scene::IsBossFamilyScene(boss_info.scene_id) && !Scene::IsBossDongKuScene(boss_info.scene_id) && !Scene::IsDabaoBossScene(boss_info.scene_id) && !Scene::IsActiveBossScene(boss_info.scene_id) 
		&& !Scene::IsXianjieBossScene(boss_info.scene_id))
	{
		return;
	}

	bita.boss_type = boss_type;
	bita.boss_id = boss_info.boss_id;
	bita.scene_id = boss_info.scene_id;
	bita.status = boss_info.boss_status;
	bita.next_refresh_time = 0;
	if (ENBOSSSTATUS_NONEXIST == boss_info.boss_status)
	{
		bita.next_refresh_time = boss_info.next_refresh_time;
	}
	bita.killer_uid = killer_uid;

	World::GetInstWorld()->SendToAllGateway((const char *)&bita, sizeof(bita));
}


void BossFamilyManager::SendBossKillerList(Role *role, BossInfo boss_info)
{
	if (NULL == role || 0 >= boss_info.boss_id)
	{
		return;
	}

	if (!Scene::IsBossFamilyScene(boss_info.scene_id) && !Scene::IsBossDongKuScene(boss_info.scene_id) && !Scene::IsDabaoBossScene(boss_info.scene_id) 
		&& !Scene::IsActiveBossScene(boss_info.scene_id) && !Scene::IsPerciousBossScene(boss_info.scene_id))
	{
		return;
	}

	Protocol::SCBossKillerList bkl;
	for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
	{
		bkl.killer_info_list[i].killer_uid = boss_info.killer_info_list[i].killer_uid;
		bkl.killer_info_list[i].killier_time = boss_info.killer_info_list[i].killier_time;
		F_STRNCPY(bkl.killer_info_list[i].killer_name, boss_info.killer_info_list[i].killer_name, sizeof(GameName));
	}
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&bkl, sizeof(bkl));
}

void BossFamilyManager::SendPreciousBossInfoToAll()
{
	const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.precious_boss_scene_id, 0);
	if (NULL == scene) return;

	for (int i = 0; i < (int)scene->RoleNum(); ++i)
	{
		Role *temp_role = scene->GetRoleByIndex(i);
		if (NULL == temp_role) continue;
		this->SendPreciousBossInfo(temp_role);
	}
}

void BossFamilyManager::SendPreciousBossInfo(Role *role)
{
	static Protocol::SCPreciousBossInfo gfi;
	gfi.count = 0;
	std::map<int, BossInfo>::iterator iter = m_precious_boss_info_map.begin();
	for (; gfi.count < Protocol::SCPreciousBossInfo::MAX_BOSS_COUNT && m_precious_boss_info_map.end() != iter; ++iter)
	{
		gfi.boss_list[gfi.count].boss_id = iter->second.boss_id;
		gfi.boss_list[gfi.count].next_refresh_time = iter->second.next_refresh_time;
		++gfi.count;
	}

	if (0 < gfi.count)
	{
		int sendlen = sizeof(gfi) - sizeof(gfi.boss_list[0]) * (Protocol::SCPreciousBossInfo::MAX_BOSS_COUNT - gfi.count);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&gfi, sendlen);
	}
}

void BossFamilyManager::SendPreciousBossPosInfo(Role *role, int param, int param_2)
{
	static Protocol::SCPreciousPosInfo pro;
	Posi pos;
	if (param_2 > 0)
	{
		std::map<int, BossInfo>::iterator it = m_precious_boss_info_map.find(param_2);
		if (it != m_precious_boss_info_map.end())
		{
			pro.param = it->second.boss_id;
			pos = it->second.born_pos;
			pro.pos_x = pos.x;
			pro.pos_y = pos.y;
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pro, sizeof(pro));
		}
	}
	else
	{
		switch (param)
		{
		case PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_BOSS:
		{
			for (std::map<int, BossInfo>::iterator it = m_precious_boss_info_map.begin(); it != m_precious_boss_info_map.end(); it++)
			{
				if (ENBOSSSTATUS_EXIST == it->second.boss_status)
				{
					pro.param = it->second.boss_id;
					pos = it->second.born_pos;
					pro.pos_x = pos.x;
					pro.pos_y = pos.y;
					EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pro, sizeof(pro));
					break;
				}
			}
		}
		break;

		case PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_COMMON_MONSTER:
		{
			bool find = false;
			for (std::map<ObjID, MonsterInfo>::iterator it = m_precious_monster_map.begin(); it != m_precious_monster_map.end(); it++)
			{
				if (!find)
				{
					MonsterInfo &common_monster = it->second;
					if (ENBOSSSTATUS_EXIST == common_monster.monster_status && !common_monster.is_great_monster)
					{
						pro.param = common_monster.monster_id;
						pos = common_monster.born_pos;
						pro.pos_x = pos.x;
						pro.pos_y = pos.y;
						EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pro, sizeof(pro));
						find = true;
						break;
					}
				}
				else
				{
					break;
				}
			}
		}
		break;

		case PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_GATHER:
		{
			for (std::vector<PreciousGatherInfo>::iterator iter = m_precious_gather_vec.begin(); iter != m_precious_gather_vec.end(); ++iter)
			{
				if (iter->is_exist == 1)
				{
					const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
					pos = iter->pos;
					pro.param = other_cfg.gather_id;
					pro.pos_x = pos.x;
					pro.pos_y = pos.y;

					EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pro, sizeof(pro));
					break;
				}
			}
		}
		break;

		case PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_GREAT_MONSTER:
		{
			bool find = false;
			for (std::map<ObjID, MonsterInfo>::iterator it = m_precious_monster_map.begin(); it != m_precious_monster_map.end(); it++)
			{
				if (!find)
				{
					MonsterInfo &common_monster = it->second;
					if (ENBOSSSTATUS_EXIST == common_monster.monster_status && common_monster.is_great_monster)
					{
						pro.param = common_monster.monster_id;
						pos = common_monster.born_pos;
						pro.pos_x = pos.x;
						pro.pos_y = pos.y;
						EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&pro, sizeof(pro));
						find = true;
						break;
					}
				}
				else
				{
					break;
				}
			}
		}
		break;

		default:
			return;
		}
	}
}

void BossFamilyManager::SendXianjieBossPosInfo(Role *role, int boss_id)
{
	
}

void BossFamilyManager::OnBossFamilyOperate(Role *role, int operate_type)
{
	if (NULL == role) return;

	switch (operate_type)
	{
	case Protocol::CSBossFamilyOperate::BOSS_FAMILY_BUY_MIKU_WEARY:
	{
		const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
		static ItemExtern::ItemConsumeList consume_list;
		consume_list.Reset();
		{
			ItemExtern::ItemConsumeConfig stuff;
			stuff.item_id = other_cfg.weary_card_id;
			stuff.num = 1;
			stuff.buyable = false;

			if (!ItemExtern::GetConsumeListByOrder(role, false, 1, &stuff, &consume_list, false))
			{
				CommonDataParam *common_data = role->GetCommonDataParam();
				if (NULL == common_data) return;

				int buy_times = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_BUY_MIKU_WERARY);
				int vip_can_buy_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(role->GetVip()->GetVipLevel(), VAT_FB_MIKU_BOSS_BUY_WEARY);
				if (buy_times >= vip_can_buy_times)
				{
					role->NoticeNum(errornum::EN_NOT_FAMILY_BOSS_BUY_WEARY_TIME_LIMIT);
					return;
				}
				else
				{
					int buy_cost = LOGIC_CONFIG->GetBossFaimlyConfig().GetMikuBuyTimesCost(buy_times);
					if (buy_cost <= 0)
					{
						role->NoticeNum(errornum::EN_NOT_FAMILY_BOSS_BUY_WEARY_TIME_LIMIT);
						return;
					}

					if (role->GetKnapsack()->IsLock())
					{
						role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
						return;
					}

					if (!role->GetKnapsack()->GetMoney()->UseGold(buy_cost, "BuyMikuWeary"))
					{
						role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
						return;
					}

					common_data->miku_boss_weary -= other_cfg.buy_give_weary;
					role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_BUY_MIKU_WERARY);
					role->GetRoleActivity()->AddTurntableScore(buy_cost);
					this->SendBossRoleInfo(role);
				}
			}
			else
			{
				// 消耗
				if (consume_list.count > 0)
				{
					if (!role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "ReAlive"))
					{
						return;
					}
					role->ReduceMikuBossWeary(1);
				}
			}
		}		
	}
	break;

	case Protocol::CSBossFamilyOperate::BOSS_FAMILY_BUY_GATHER_TIMES:
	{
		this->OnBossFamilyBuyGatherTimes(role);
	}
	break;

	default:
		break;
	}
}

void BossFamilyManager::SendPreciousBossTaskInfo(Role *role)
{
	static Protocol::SCPreciousBossTaskInfo task_info;
	 
	int count = 0;
	int task_count = 0;
	PreciousBossParam::TaskParam *task = role->GetRolePreciousBoss()->GetPreciousBossParamTaskList(task_count);
	for (int i = 0; i < task_count && count < Protocol::SCPreciousBossTaskInfo::MAX_TASK_COUNT; i++)
	{
		task_info.task_list[count].task_type = task[i].task_type;
		task_info.task_list[count].is_finish = task[i].is_finish;
		task_info.task_list[count].task_condition = task[i].task_condition;
		++count;
	}

	if (count > 0)
	{
		task_info.count = count;
		int sendlen = sizeof(task_info) - sizeof(task_info.task_list[0]) * (Protocol::SCPreciousBossTaskInfo::MAX_TASK_COUNT - count);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&task_info, sendlen);
	}
}

void BossFamilyManager::OnPreciousBossGather(Role *role, int gather_id, const Posi &gather_pos)
{
	if (NULL == role)
	{
		return;
	}

	const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
	if (other_cfg.gather_id != gather_id)
	{
		return;
	}

	// 是否在场景中
	if(!Scene::IsPerciousBossScene(role->GetScene()->GetSceneID()))
	{
		return;
	}

	for (std::vector<PreciousGatherInfo>::iterator iter = m_precious_gather_vec.begin(); iter != m_precious_gather_vec.end(); ++iter)
	{
		if (iter->pos == gather_pos)
		{
			iter->is_exist = 0;
			iter->next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + other_cfg.gather_refresh_interval;
			break;
		}
	}
	this->PreciousBossTaskHelper(role, PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_GATHER);
	this->PreciousBossRewardHelper(role, gather_id);
	this->AddPreciousBossPos(PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_GATHER, gather_pos);
}


void BossFamilyManager::OnGather(Role *role, ObjID gather_objid, int gather_id, const Posi &gather_pos)
{
	if (NULL == role)
	{
		return;
	}

	int scene_id = role->GetScene()->GetSceneID();
	
	XianjieBossCfg *xianjie_boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieBossCfgBySceneID(scene_id);
	if (NULL != xianjie_boss_cfg)
	{
		if (gather_id == xianjie_boss_cfg->gold_box_gather_id)
		{
			role->GetKnapsack()->PutOrMail(xianjie_boss_cfg->gold_box_reward, PUT_REASON_XIANJIE_BOSS_GATHER);
		}
		else if (gather_id == xianjie_boss_cfg->wood_box_gather_id)
		{
			role->GetKnapsack()->PutOrMail(xianjie_boss_cfg->wood_box_reward, PUT_REASON_XIANJIE_BOSS_GATHER);
		}
	}

	this->OnGatherBossFamilyTombStone(role, gather_objid, gather_id, gather_pos);

	// 统一处理跨服boss场景采集掉落
	{
		//auto gather_map_it = m_cross_gather_info_map.find(scene_id);
		//if (gather_map_it != m_cross_gather_info_map.end())
		//{
		//	auto gather_it = gather_map_it->second.find(gather_id);
		//	if (gather_it != gather_map_it->second.end())
		//	{
		//		CrossGatherInfo &gather_info = gather_it->second;
		//		gather_info.status = 0;

		//		const CrossBossFamilyGatherCfg *gather_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetCrossBossFamilyGatherCfg(gather_id);
		//		if (nullptr != gather_cfg)
		//		{
		//			int drop_index = 0;
		//			for (auto &drop_it : gather_cfg->drop_id_vec)
		//			{
		//				DROPPOOL->DropHelper(drop_it, role->GetScene(), gather_pos, role->GetUserId(), role->GetProf(), 0, true, false, &drop_index);
		//			}
		//		}
		//	}
		//}
	}
}

bool BossFamilyManager::IsInForbidPkArea(Role *role)
{
	const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
	if (!(role->GetPos() - other_cfg.forbid_pk_pos).IsLongerThan(other_cfg.forbid_pk_radius))
	{
		role->NoticeNum(errornum::EN_PRECIOUS_BOSS_IN_SAVE_AREA);
		return true;
	}

	return false;
}

void BossFamilyManager::RefreshAllFamilyBoss()
{
	std::map<int, FamilyBossInfo>::iterator iter = m_familyboss_info_map.begin();
	for (; m_familyboss_info_map.end() != iter; ++iter)
	{
		std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.begin();
		for (; iter->second.boss_info_map.end() != family_boss; family_boss++)
		{
			if (ENBOSSSTATUS_NONEXIST == family_boss->second.boss_status)
			{
				this->RefreshOneFamilyBoss(family_boss->second);
			}
		}
	}

	if (CrossConfig::Instance().IsHiddenServer())
	{
		std::map<int, FamilyBossInfo>::iterator iter = m_cross_familyboss_info_map.begin();
		for (; m_cross_familyboss_info_map.end() != iter; ++iter)
		{
			std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.begin();
			for (; iter->second.boss_info_map.end() != family_boss; family_boss++)
			{
				if (ENBOSSSTATUS_NONEXIST == family_boss->second.boss_status)
				{
					this->RefreshOneFamilyBoss(family_boss->second);
				}
			}
		}
	}
}

void BossFamilyManager::RefreshAllMikuBoss()
{
	std::map<int, MikuBossInfo>::iterator iter = m_mikuboss_info_map.begin();
	for (; m_mikuboss_info_map.end() != iter; ++iter)
	{
		std::map<int, BossInfo>::iterator miku_boss = iter->second.boss_info_map.begin();
		for (; iter->second.boss_info_map.end() != miku_boss; miku_boss++)
		{
			if (ENBOSSSTATUS_NONEXIST == miku_boss->second.boss_status)
			{
				this->RefreshOneMikuBoss(miku_boss->second);
			}
		}
	}

	if (CrossConfig::Instance().IsHiddenServer())
	{
		std::map<int, MikuBossInfo>::iterator iter = m_cross_mikuboss_info_map.begin();
		for (; m_cross_mikuboss_info_map.end() != iter; ++iter)
		{
			std::map<int, BossInfo>::iterator miku_boss_it = iter->second.boss_info_map.begin();
			for (; iter->second.boss_info_map.end() != miku_boss_it; miku_boss_it++)
			{
				if (ENBOSSSTATUS_NONEXIST == miku_boss_it->second.boss_status)
				{
					this->RefreshOneMikuBoss(miku_boss_it->second);
				}
			}
		}
	}
}

void BossFamilyManager::RefreshOneFamilyBoss(BossInfo &family_boss)
{
	if (family_boss.boss_id < 0) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(family_boss.scene_id, 0);
	if (NULL != scene)
	{
		Monster *new_monster = MONSTERPOOL->CreateMonster(family_boss.boss_id, scene, family_boss.born_pos);
		if (NULL != new_monster)
		{
			family_boss.boss_status = ENBOSSSTATUS_EXIST;
			family_boss.tombstone_gather_disappear_timestamp = 0;
			family_boss.tombstone_gather_remain_times = 0;
			long long scene_id = family_boss.scene_id;
			ObjID monster_obj_id = new_monster->GetId();
			long long monster_set_id = ((scene_id << 32) + monster_obj_id);
			m_familyboss_set.insert(monster_set_id);

			this->SendFamilyBossInfoToAll(family_boss.scene_id);
			this->SendBossInfoToAllGateway(family_boss, Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY);

			// 跨服中的boss出生,需要同步到非跨服
			if (CrossConfig::Instance().IsHiddenServer())
			{	
				BossFamilyBossMapIt it = m_cross_familyboss_info_map.find(family_boss.scene_id);
				if (it != m_cross_familyboss_info_map.end())
				{
					crossgameprotocal::CrossGameCrossCommonBossInfoChange ccbsi;

					ccbsi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY;
					ccbsi.reason_type = crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_BORN;
					ccbsi.scene_id = static_cast<unsigned short>(scene_id);
					ccbsi.boss_id = family_boss.boss_id;

					InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_COMMON, 0, (const char *)&ccbsi, sizeof(ccbsi));
				}
			}
		}
	}
}

void BossFamilyManager::RefreshOneMikuBoss(BossInfo &miku_boss)
{
	if (miku_boss.boss_id < 0) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(miku_boss.scene_id, 0);
	if (NULL != scene)
	{
		Monster *new_monster = MONSTERPOOL->CreateMonster(miku_boss.boss_id, scene, miku_boss.born_pos);
		if (NULL != new_monster)
		{
			miku_boss.boss_status = ENBOSSSTATUS_EXIST;
			long long scene_id = miku_boss.scene_id;
			ObjID monster_obj_id = new_monster->GetId();
			long long monster_set_id = ((scene_id << 32) + monster_obj_id);
			m_mikuboss_set.insert(monster_set_id);

			// 跨服中的boss出生,需要同步到common gameworld
			if (CrossConfig::Instance().IsHiddenServer())
			{
				MikuBossMapIt it = m_cross_mikuboss_info_map.find(miku_boss.scene_id);
				if (it != m_cross_mikuboss_info_map.end())
				{
					crossgameprotocal::CrossGameCrossCommonBossInfoChange ccbsi;

					ccbsi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_MIKU;
					ccbsi.reason_type = crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_BORN;
					ccbsi.scene_id = static_cast<unsigned short>(scene_id);
					ccbsi.boss_id = miku_boss.boss_id;

					InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_COMMON, 0, (const char *)&ccbsi, sizeof(ccbsi));
				}
			}

			this->SendMikuBossInfoToAll(miku_boss.scene_id);
			this->SendBossInfoToAllGateway(miku_boss, Protocol::BOSS_ENTER_TYPE_BOSS_MIKU);
		}
	}
}

void BossFamilyManager::RefreshOneDabaoBoss(BossInfo &dabao_boss)
{
	if (dabao_boss.boss_id < 0) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(dabao_boss.scene_id, 0);
	if (NULL != scene)
	{
		Monster *new_monster = MONSTERPOOL->CreateMonster(dabao_boss.boss_id, scene, dabao_boss.born_pos);
		if (NULL != new_monster)
		{
			dabao_boss.boss_status = ENBOSSSTATUS_EXIST;

			this->SendBossInfoToAllGateway(dabao_boss, Protocol::BOSS_ENTER_TYPE_BOSS_DABAO);
		}
	}
}

void BossFamilyManager::RefreshOneXianjieBoss(BossInfo &xianjie_boss)
{
	if (xianjie_boss.boss_id < 0)
	{
		return;
	}

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(xianjie_boss.scene_id, 0);
	if (NULL != scene)
	{
		if (LOGIC_CONFIG->GetBossFaimlyConfig().GetXianjieRandomPos(xianjie_boss.boss_id, &xianjie_boss.born_pos))
		{
			Monster *new_monster = MONSTERPOOL->CreateMonster(xianjie_boss.boss_id, scene, xianjie_boss.born_pos);
			if (NULL != new_monster)
			{
				xianjie_boss.boss_status = ENBOSSSTATUS_EXIST;

				this->SendBossInfoToAllGateway(xianjie_boss, Protocol::BOSS_ENTER_TYPE_BOSS_XIANJIE);
			}
		}
	}
}

void BossFamilyManager::RefreshMikuMonster(MonsterInfo &miku_monster)
{
	//if (miku_monster.monster_id < 0) return;

	//Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(miku_monster.scene_id, 0);
	//if (NULL != scene)
	//{
	//	Monster *new_monster = MONSTERPOOL->CreateMonster(miku_monster.monster_id, scene, miku_monster.born_pos);
	//	if (NULL != new_monster)
	//	{
	//		miku_monster.monster_status = ENBOSSSTATUS_EXIST;
	//		++m_miku_monster_num[miku_monster.scene_id];
	//	}
	//}
}

void BossFamilyManager::RefreshOneActiveBoss(BossInfo &active_boss)
{
	if (active_boss.boss_id < 0) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(active_boss.scene_id, 0);
	if (NULL != scene)
	{
		Monster *new_monster = MONSTERPOOL->CreateMonster(active_boss.boss_id, scene, active_boss.born_pos);
		if (NULL != new_monster)
		{
			active_boss.boss_status = ENBOSSSTATUS_EXIST;

			this->SendBossInfoToAllGateway(active_boss, Protocol::BOSS_ENTER_TYPE_BOSS_XIANJIE);
		}
	}
}

void BossFamilyManager::CheckKickOutDabao(int scene_id, time_t now_second)
{
	if (!Scene::IsDabaoBossScene(scene_id)) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene) return;

	for (int i = 0; i < static_cast<int>(scene->RoleNum()); ++i)
	{
		Role *role = scene->GetRoleByIndex(i);
		if (NULL != role)
		{
			CommonDataParam *common_p = role->GetCommonDataParam();
			if (0 < common_p->dabao_kick_time && now_second >= common_p->dabao_kick_time)
			{
				common_p->dabao_kick_time = 0;

				Posi target_pos(0, 0);
				int target_scene_id = role->GetLastScene(&target_pos);
				ChangeSceneDelayer *timer = new ChangeSceneDelayer(World::GetInstWorld()->GetSceneManager(), scene->GetIndex(), role->GetId(),
					role->GetUserId(), target_scene_id, 0, target_pos, CHANGE_SCENE_REASON_INVALID);

				EngineAdapter::Instance().CreateTimer(1, timer);
				role->NoticeNum(noticenum::NT_KICK_OUT_FROM_DABAO);
			}
		}
	}
}

void BossFamilyManager::CheckKickOutActive(int scene_id, time_t now_second)
{
	if (!Scene::IsActiveBossScene(scene_id)) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene) return;

	for (int i = 0; i < static_cast<int>(scene->RoleNum()); ++i)
	{
		Role *role = scene->GetRoleByIndex(i);
		if (NULL != role)
		{
			CommonDataParam *common_p = role->GetCommonDataParam();
			if (0 < common_p->active_kick_time && now_second >= common_p->active_kick_time)
			{
				common_p->active_kick_time = 0;

				Posi target_pos(0, 0);
				int target_scene_id = role->GetLastScene(&target_pos);
				ChangeSceneDelayer *timer = new ChangeSceneDelayer(World::GetInstWorld()->GetSceneManager(), scene->GetIndex(), role->GetId(),
					role->GetUserId(), target_scene_id, 0, target_pos, CHANGE_SCENE_REASON_INVALID);

				EngineAdapter::Instance().CreateTimer(1, timer);
				role->NoticeNum(noticenum::NT_KICK_OUT_FROM_DABAO);
			}
		}
	}
}

void BossFamilyManager::RecalcMikuFlushTime()
{
	// 开服之前不要重新计算（有可能服务器在开服之前已经搭好了，只是没开放入口）
	int opengame_day_index = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerDayIndex();
	if (opengame_day_index <= 0)
	{
		return;
	}

	int role_level_list[MAX_ROLE_LEVEL + 1] = { 0 };

	unsigned int yesterday_zero_time = (unsigned int)GetZeroTime(EngineAdapter::Instance().Time()) - 24 * 3600;

	const std::map<long long, UserCacheNode> & user_map = UserCacheManager::Instance().GetUserCacheMap();
	for (std::map<long long, UserCacheNode>::const_iterator it_user = user_map.begin(); it_user != user_map.end(); it_user++)
	{
		int level = it_user->second.level;
		if (level > 0 && level <= MAX_ROLE_LEVEL)
		{
			if (it_user->second.last_logout_timestamp >= yesterday_zero_time || UserCacheManager::Instance().IsUserOnlineByUUID(it_user->first))
			{
				role_level_list[level]++;
			}
		}
	}

	int boss_count = 0;
	memset(&m_special_refresh_param, 0, sizeof(m_special_refresh_param));

	const std::map<int, BossSpecialRefreshCfg> &refresh_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossSpecialRefreshCfg();
	for (std::map<int, BossSpecialRefreshCfg>::const_iterator it = refresh_map.begin(); it != refresh_map.end(); it++)
	{
		const BossSpecialRefreshCfg &refresh_cfg = it->second;

		int min_level = refresh_cfg.min_role_level, max_level = refresh_cfg.max_role_level;
		if (min_level <= 0) min_level = 1;
		if (max_level > MAX_ROLE_LEVEL) max_level = MAX_ROLE_LEVEL;
		
		int role_count = 0;
		for (int lv = min_level; lv <= max_level; lv++)
		{
			role_count += role_level_list[lv];
		}

		for (int i = 0; i < refresh_cfg.item_count && i < BossSpecialRefreshParam::REFRESH_ITEM_MAX; i++)
		{
			if (role_count <= refresh_cfg.item_list[i].role_num)
			{
				m_special_refresh_param.refresh_item_list[boss_count].boss_id = refresh_cfg.boss_id;
				m_special_refresh_param.refresh_item_list[boss_count].refresh_interval = refresh_cfg.item_list[i].flush_time_s;
				boss_count++;
				break;
			}
		}

		if (boss_count >= BossSpecialRefreshParam::REFRESH_ITEM_MAX) break;
	}

	this->UpdateMikuBossRefreshInterval();
}

// 原来是每天定时刷新所有boss刷新间隔信息，现在改成每次boss死亡就重新计算单个boss的刷新时间
// 原有的机制尽量不动，所以写得比较多
void BossFamilyManager::RecalcMikuOnBossFlushTime(int boss_id)
{
	// 开服第一天之前不要重新计算
	int opengame_day_index = SHAREDCONFIG->GetOpenServerConfig().GetOpenServerDayIndex();
	if (opengame_day_index <= 0)
	{
		return;
	}

	const std::map<int, BossFamilyMikuBossInfoCfg> &m_mikuboss_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyMikuBossMap();
	std::map<int, BossFamilyMikuBossInfoCfg>::const_iterator miku_cfg_it = m_mikuboss_map.begin();
	if (miku_cfg_it == m_mikuboss_map.end())
	{
		return;
	}

	BossSpecialRefreshParam::RefreshItem *cur_boss_refresh_item = NULL;
	for (int i = 0; i < BossSpecialRefreshParam::REFRESH_ITEM_MAX; ++i)
	{
		// 找到一个已存在的节点或者新节点存放当前boss刷新信息
		if (m_special_refresh_param.refresh_item_list[i].boss_id <= 0 || m_special_refresh_param.refresh_item_list[i].boss_id == boss_id)
		{
			cur_boss_refresh_item = &m_special_refresh_param.refresh_item_list[i];
			cur_boss_refresh_item->boss_id = boss_id;
			cur_boss_refresh_item->refresh_interval = miku_cfg_it->second.refresh_interval; // 初始化用默认刷新间隔
			break;
		}
	}
	if (NULL == cur_boss_refresh_item)
	{
		return;
	}

	int role_level_list[MAX_ROLE_LEVEL + 1] = { 0 };
	unsigned int yesterday_zero_time = (unsigned int)GetZeroTime(EngineAdapter::Instance().Time()) - SECOND_PER_DAY;
	const std::map<long long, UserCacheNode> & user_cache_map = UserCacheManager::Instance().GetUserCacheMap();
	for (std::map<long long, UserCacheNode>::const_iterator it_user = user_cache_map.begin(); it_user != user_cache_map.end(); it_user++)
	{
		int level = it_user->second.level;
		if (level > 0 && level <= MAX_ROLE_LEVEL)
		{
			if (it_user->second.last_logout_timestamp >= yesterday_zero_time ||	UserCacheManager::Instance().IsUserOnlineByUUID(it_user->first))
			{
				role_level_list[level]++;
			}
		}
	}

	const std::map<int, BossSpecialRefreshCfg> &refresh_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossSpecialRefreshCfg();
	std::map<int, BossSpecialRefreshCfg>::const_iterator it = refresh_map.find(boss_id);
	if (it != refresh_map.end())
	{
		const BossSpecialRefreshCfg &refresh_cfg = it->second;

		int min_level = refresh_cfg.min_role_level, max_level = refresh_cfg.max_role_level;
		if (min_level <= 0) min_level = 1;
		if (max_level > MAX_ROLE_LEVEL) max_level = MAX_ROLE_LEVEL;

		int role_count = 0;
		for (int lv = min_level; lv <= max_level; lv++)
		{
			role_count += role_level_list[lv];
		}

		for (int i = 0; i < refresh_cfg.item_count && i < BossSpecialRefreshParam::REFRESH_ITEM_MAX; i++)
		{
			if (role_count <= refresh_cfg.item_list[i].role_num)
			{
				cur_boss_refresh_item->boss_id = refresh_cfg.boss_id;
				cur_boss_refresh_item->refresh_interval = refresh_cfg.item_list[i].flush_time_s;
				break;
			}
		}
	}

	this->UpdateMikuBossRefreshInterval();
}

void BossFamilyManager::UpdateMikuBossRefreshInterval()
{
	for (int i = 0; i < BossSpecialRefreshParam::REFRESH_ITEM_MAX; i++)
	{
		BossSpecialRefreshParam::RefreshItem &info = m_special_refresh_param.refresh_item_list[i];
		if (0 == info.boss_id) break;

		for (MikuBossMapIt it = m_mikuboss_info_map.begin(); it != m_mikuboss_info_map.end(); it++)
		{
			MikuBossInfo &miku_info = it->second;
			std::map<int, BossInfo>::iterator it_miku = miku_info.boss_info_map.find(info.boss_id);
			if (it_miku != miku_info.boss_info_map.end())
			{
				it_miku->second.refresh_interval = info.refresh_interval;
			}
		}
	}
}

void BossFamilyManager::RefreshOnePreciousBoss(BossInfo &precious_boss)
{
	if (precious_boss.boss_id < 0) return;
	if (m_precious_boss_info_map.find(precious_boss.boss_id) == m_precious_boss_info_map.end())
	{
		return;
	}

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(precious_boss.scene_id, 0);
	if (NULL != scene)
	{
		const std::vector<PreciousMonsterCfg> &precious_monster_vec = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousMonsterWorldLevelCfg();
		if (precious_boss.seq < 0 || precious_boss.seq >= static_cast<int>(precious_monster_vec.size()))
		{
			return;
		}

		if (!precious_monster_vec.empty() && static_cast<int>(precious_monster_vec.size()) > precious_boss.seq)
		{
			if (precious_monster_vec[precious_boss.seq].seq == precious_boss.seq)
			{
				precious_boss.boss_id = precious_monster_vec[precious_boss.seq].monster_id;
			}
		}

		Posi pos = this->PreciousBossPosHelper(PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_BOSS);
		if (pos != Posi(0, 0))
		{
			Monster *monster = MONSTERPOOL->CreateMonster(precious_boss.boss_id, scene, pos);
			if (NULL != monster)
			{
				precious_boss.born_pos = pos;

				precious_boss.boss_status = ENBOSSSTATUS_EXIST;
				precious_boss.next_refresh_time = 0;

				this->SendBossInfoToAllGateway(precious_boss, Protocol::BOSS_ENTER_TYPE_BOSS_PRECIOUS);
			}
		}
	}
}

void BossFamilyManager::RefreshPreciousMonster(MonsterInfo &precious_monster)
{
	if (precious_monster.monster_id < 0) return;

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(precious_monster.scene_id, 0);
	int type = precious_monster.is_great_monster ? PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_GREAT_MONSTER : PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_COMMON_MONSTER;
	if (NULL != scene)
	{
		const std::vector<PreciousMonsterCfg> &precious_monster_vec = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousMonsterWorldLevelCfg();
		if (precious_monster.seq < 0 || precious_monster.seq >= static_cast<int>(precious_monster_vec.size()))
		{
			return;
		}

		if (!precious_monster_vec.empty())
		{
			if (precious_monster_vec[precious_monster.seq].seq == precious_monster.seq)
			{
				precious_monster.monster_id = precious_monster_vec[precious_monster.seq].monster_id;
			}
		}

		Posi pos = this->PreciousBossPosHelper(type);
		if (pos != Posi(0, 0))
		{
			Monster *monster = MONSTERPOOL->CreateMonster(precious_monster.monster_id, scene, pos);
			if (NULL != monster)
			{
				precious_monster.born_pos = pos;
				precious_monster.monster_status = ENBOSSSTATUS_EXIST;
				precious_monster.next_refresh_time = 0;
				if (m_precious_monster_map.find(monster->GetId()) == m_precious_monster_map.end())
				{
					m_precious_monster_map[monster->GetId()] = precious_monster;
				}
			}
		}
	}
}

void BossFamilyManager::PreciousBossRefreshGather(PreciousGatherInfo &gather_info)
{
	const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg.precious_boss_scene_id, 0);
	if (NULL != scene)
	{
		Posi pos = this->PreciousBossPosHelper(PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_GATHER);
		if (pos != Posi(0, 0))
		{
			GatherObj *gather_obj = new GatherObj();
			gather_obj->SetPos(pos);
			gather_obj->Init(NULL, other_cfg.gather_id, other_cfg.gather_cost_time, 0, true);
			scene->AddObj(gather_obj);

			gather_info.pos = pos;
			gather_info.is_exist = 1;
			gather_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + other_cfg.gather_refresh_interval;
		}
	}
}

void BossFamilyManager::PreciousBossRewardHelper(Role *role, int reward_param, bool is_skip)
{
	const std::map<int, PreciousBossRewardCfg> &precious_reward_map =
		LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossRewardCfg(role->GetLevel());
	if (!precious_reward_map.empty())
	{
		std::map<int, PreciousBossRewardCfg>::const_iterator iter = precious_reward_map.find(reward_param);
		if (iter != precious_reward_map.end())
		{
			role->GetRoleShop()->AddChestShopPreciousBossScore(iter->second.reward_score, "PreciousBoss");

			if (!is_skip)
			{
				Role *member_list[MAX_TEAM_MEMBER_NUM] = { NULL };
				int team_rolenum = role->GetTeamInfo()->GetOtherMemberInTheSameScene(member_list, sizeof(member_list) / sizeof(member_list[0]));

				for (int i = 0; i < team_rolenum; ++i)
				{
					if (NULL == member_list[i])
					{
						continue;
					}

					this->PreciousBossTeamRewardHelper(member_list[i], reward_param);
				}
			}
		}
	}
}

void BossFamilyManager::OnBabyBossOperate(Role *role, int operate_type, int param_0, int param_1)
{
	switch (operate_type)
	{
	case Protocol::CSBabyBossOperate::TYPE_BOSS_INFO_REQ:
		{
			this->SendAllBabyBossInfo(role);
		}
		break;

	case Protocol::CSBabyBossOperate::TYPE_ROLE_INFO_REQ:
		{
			this->SendBabyBossRoleInfo(role);
		}
		break;

	case Protocol::CSBabyBossOperate::TYPE_ENTER_REQ:
		{
			this->OnEnterBabyBoss(role, param_0, param_1);
		}
		break;

	case Protocol::CSBabyBossOperate::TYPE_LEAVE_REQ:
		{
			this->OnLeaveBabyBossReq(role);
		}
		break;

	default:
		break;
	}
}

void BossFamilyManager::OnEnterBabyBoss(Role *role, int scene_id, unsigned short boss_id)
{
	const BabyBossSceneCfg *scene_cfg = LOGIC_CONFIG->GetBabyBossConfig().GetSceneCfg(scene_id);
	if (nullptr == scene_cfg)
	{
		return;
	}

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (nullptr == role || nullptr == scene || scene->GetSceneType() != Scene::SCENE_TYPE_BABY_BOSS)
	{
		return;
	}

	Posi boss_pos(0, 0);
	SceneMonsterLogic *monster_logic = scene->GetMonsterLogic();
	if (nullptr != monster_logic)
	{
		for (auto monster : monster_logic->GetMonsterGenList())
		{
			if (nullptr != monster && boss_id == monster->GetMonsterID())
			{
				boss_pos = monster->GetPos();
				break;
			}
		}
	}
	if (Posi(0, 0) == boss_pos)
	{
		return;
	}

	Posi result_pos;
	for (int i = 0; i < 100; ++i)
	{
		result_pos = gamecommon::GetDisRandPos(boss_pos, 15);
		if (nullptr != scene->GetMap())
		{
			// 寻找一个可达点
			if (scene->GetMap()->IsValidatePos(Obj::OBJ_TYPE_ROLE, result_pos.x, result_pos.y))
			{
				break;
			}
		}
	}
	if (Posi(0, 0) == result_pos)
	{
		return;
	}

	short &enter_times = role->GetCommonDataParam()->baby_boss_enter_times;
	int enter_limit_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(role->GetVip()->GetVipLevel(), VAT_BABY_BOSS_BUY_ENTER_TIMES);
	if (enter_times >= enter_limit_times)
	{
		return;
	}

	const BabyBossEnterCostCfg *cfg = LOGIC_CONFIG->GetBabyBossConfig().GetEnterCostCfg(enter_times);
	if (nullptr != cfg)
	{
		if (cfg->is_bind)
		{
			if (!role->GetKnapsack()->GetMoney()->UseAllGold(cfg->cost, __FUNCTION__))
			{
				role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}
		else
		{
			if (!role->GetKnapsack()->GetMoney()->UseGold(cfg->cost, __FUNCTION__))
			{
				role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}
	}

	++enter_times;

	this->SendBabyBossRoleInfo(role);

	World::GetInstWorld()->GetSceneManager()->GoTo(role, scene_id, 0, result_pos);
}

void BossFamilyManager::OnLeaveBabyBossReq(Role *role)
{
	if (nullptr != role)
	{
		Scene *scene = role->GetScene();
		if (nullptr != scene)
		{
			const BabyBossSceneCfg *scene_cfg = LOGIC_CONFIG->GetBabyBossConfig().GetSceneCfg(scene->GetSceneID());
			if (nullptr == scene_cfg)
			{
				return;
			}

			if (scene->GetSceneType() != Scene::SCENE_TYPE_BABY_BOSS)
			{
				return;
			}

			Posi pos;
			int scene_id = role->GetLastScene(&pos);
			World::GetInstWorld()->GetSceneManager()->GoTo(role, scene_id, 0, pos);
		}
	}
}

void BossFamilyManager::SendBabyBossRoleInfo(Role *role)
{
	if (nullptr != role)
	{
		Protocol::SCBabyBossRoleInfo pro;
		pro.angry_value = role->GetCommonDataParam()->baby_boss_angry_value;
		pro.enter_times = role->GetCommonDataParam()->baby_boss_enter_times;
		pro.kick_time = role->GetCommonDataParam()->baby_boss_kick_time;

		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, sizeof(pro));
	}
}

void BossFamilyManager::SendAllBabyBossInfo(Role *role)
{
	if (nullptr != role)
	{
		static Protocol::SCAllBabyBossInfo pro;
		pro.boss_count = 0;
		const std::map<int, BabyBossSceneCfg> &scene_map = LOGIC_CONFIG->GetBabyBossConfig().GetAllSceneCfg();
		for (const auto &cfg : scene_map)
		{
			short scene_id = cfg.first;
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
			if (nullptr == scene || scene->GetSceneType() != Scene::SCENE_TYPE_BABY_BOSS)
			{
				continue;
			}

			SceneMonsterLogic *monster_logic = scene->GetMonsterLogic();
			if (nullptr == monster_logic)
			{
				continue;
			}

			SpecialBabyBoss *special = (SpecialBabyBoss *)scene->GetSpecialLogic();
			if (nullptr == special)
			{
				continue;
			}

			Protocol::BabyBossInfo info;
			info.scene_id = scene_id;
			for (auto monster : monster_logic->GetMonsterGenList())
			{
				if (nullptr != monster && monster->IsBabyBoss())
				{
					unsigned short monster_id = monster->GetMonsterID();
					info.next_refresh_time = monster->GetMonsterNextFlushTime();
					info.boss_id = monster_id;
					special->GetKillerInfo(monster_id, info.killer_info_list, KILLER_LIST_MAX_COUNT);
					pro.boss_info_list[pro.boss_count++] = info;
				}
			}
		}

		if (pro.boss_count > 0)
		{
			int send_len = sizeof(pro) - sizeof(Protocol::BabyBossInfo) * (Protocol::SCAllBabyBossInfo::MAX_BABY_BOSS_COUNT - pro.boss_count);

			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&pro, send_len);
		}
	}
}

void BossFamilyManager::OnCrossCommonBossInfoChange(crossgameprotocal::CrossGameCrossCommonBossInfoChange *sccbi)
{
	if (CrossConfig::Instance().IsHiddenServer()) return;

	if (Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY == sccbi->boss_type)
	{
		if (crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_BORN == sccbi->reason_type)
		{
			FamilyBossInfo &family_boss_scene_info = m_cross_familyboss_info_map[sccbi->scene_id];
			BossInfo &family_boss = family_boss_scene_info.boss_info_map[sccbi->boss_id];

			family_boss.scene_id = sccbi->scene_id;
			family_boss.boss_id = sccbi->boss_id;
			family_boss.boss_status = ENBOSSSTATUS_EXIST;
			family_boss.next_refresh_time = 0;
			family_boss.tombstone_gather_disappear_timestamp = 0;
			family_boss.tombstone_gather_remain_times = 0;
		}
		else if (crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_DIE == sccbi->reason_type)
		{
			BossFamilyBossMapIt iter = m_cross_familyboss_info_map.find(sccbi->scene_id);
			if (iter != m_cross_familyboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator boss_it = iter->second.boss_info_map.find(sccbi->boss_id);
				if (boss_it != iter->second.boss_info_map.end())
				{
					BossInfo &boss_info = boss_it->second;
					boss_info.boss_status = ENBOSSSTATUS_NONEXIST;
					boss_info.next_refresh_time = sccbi->next_refresh_timestamp;
					boss_info.tombstone_gather_disappear_timestamp = sccbi->tombstone_disappera_timestamp;
					boss_info.tombstone_gather_remain_times = sccbi->tombstone_gather_remain_times;

					static KillerInfo killer_info;

					killer_info.killer_uid = sccbi->killer.uid;
					killer_info.killier_time = sccbi->killer.kill_timestamp;
					F_STRNCPY(killer_info.killer_name, sccbi->killer.name, sizeof(GameName));

					this->UpdateBossKillerInfo(&boss_info, &killer_info);

					this->SendBossInfoToAllGateway(boss_info, Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY, killer_info.killer_uid);
				}
			}
		}
		else if (crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_TOMBSTONE == sccbi->reason_type)
		{
			BossFamilyBossMapIt iter = m_cross_familyboss_info_map.find(sccbi->scene_id);
			if (iter != m_cross_familyboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator boss_it = iter->second.boss_info_map.find(sccbi->boss_id);
				if (boss_it != iter->second.boss_info_map.end())
				{
					BossInfo &boss_info = boss_it->second;

					boss_info.tombstone_gather_disappear_timestamp = sccbi->tombstone_disappera_timestamp;
					boss_info.tombstone_gather_remain_times = sccbi->tombstone_gather_remain_times;
				}
			}
		}

		this->SendFamilyBossInfoToAll(sccbi->scene_id);
	}
	else if (Protocol::BOSS_ENTER_TYPE_BOSS_MIKU == sccbi->boss_type)
	{
		if (crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_BORN == sccbi->reason_type)
		{
			MikuBossInfo &miku_boss_scene_info = m_cross_mikuboss_info_map[sccbi->scene_id];
			BossInfo &miku = miku_boss_scene_info.boss_info_map[sccbi->boss_id];

			miku.scene_id = sccbi->scene_id;
			miku.boss_id = sccbi->boss_id;
			miku.boss_status = ENBOSSSTATUS_EXIST;
			miku.next_refresh_time = 0;
		}
		else if (crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_DIE == sccbi->reason_type)
		{
			MikuBossMapIt iter = m_cross_mikuboss_info_map.find(sccbi->scene_id);
			if (iter != m_cross_mikuboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator boss_it = iter->second.boss_info_map.find(sccbi->boss_id);
				if (boss_it != iter->second.boss_info_map.end())
				{
					BossInfo &boss_info = boss_it->second;
					boss_info.boss_status = ENBOSSSTATUS_NONEXIST;
					boss_info.next_refresh_time = sccbi->next_refresh_timestamp;

					static KillerInfo killer_info;

					killer_info.killer_uid = sccbi->killer.uid;
					killer_info.killier_time = sccbi->killer.kill_timestamp;
					F_STRNCPY(killer_info.killer_name, sccbi->killer.name, sizeof(GameName));

					this->UpdateBossKillerInfo(&boss_info, &killer_info);

					this->SendBossInfoToAllGateway(boss_info, Protocol::BOSS_ENTER_TYPE_BOSS_MIKU, killer_info.killer_uid);
				}
			}
		}

		this->SendMikuBossInfoToAll(sccbi->scene_id);
	}
}

void BossFamilyManager::UpdateBossKillerInfo(BossInfo *boss_info, KillerInfo *killer_info)
{
	if (nullptr == boss_info || nullptr == killer_info) return;

	unsigned int min_kill_time = boss_info->killer_info_list[0].killier_time;
	int killer_index = -1;
	for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
	{
		if (0 == boss_info->killer_info_list[i].killer_uid)
		{
			boss_info->killer_info_list[i].killer_uid = killer_info->killer_uid;
			boss_info->killer_info_list[i].killier_time = killer_info->killier_time;
			F_STRNCPY(boss_info->killer_info_list[i].killer_name, killer_info->killer_name, sizeof(GameName));
			killer_index = -1;
			break;
		}
		else
		{
			if (boss_info->killer_info_list[i].killier_time < min_kill_time)
			{
				min_kill_time = boss_info->killer_info_list[i].killier_time;
				killer_index = i;
			}
		}
	}

	if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
	{
		boss_info->killer_info_list[killer_index].killer_uid = killer_info->killer_uid;
		boss_info->killer_info_list[killer_index].killier_time = killer_info->killier_time;
		F_STRNCPY(boss_info->killer_info_list[killer_index].killer_name, killer_info->killer_name, sizeof(GameName));
	}
}

void BossFamilyManager::UpdateBossKillerInfo(BossInfo *boss_info, Role *killer)
{
	if (nullptr == boss_info || nullptr == killer) return;

	unsigned int min_kill_time = boss_info->killer_info_list[0].killier_time;
	int killer_index = -1;
	for (int i = 0; i < KILLER_LIST_MAX_COUNT; i++)
	{
		if (0 == boss_info->killer_info_list[i].killer_uid)
		{
			boss_info->killer_info_list[i].killer_uid = killer->GetUID();
			boss_info->killer_info_list[i].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
			killer->GetName(boss_info->killer_info_list[i].killer_name);

			killer_index = -1;
			break;
		}
		else
		{
			if (boss_info->killer_info_list[i].killier_time < min_kill_time)
			{
				min_kill_time = boss_info->killer_info_list[i].killier_time;
				killer_index = i;
			}
		}
	}

	if (0 <= killer_index && killer_index < KILLER_LIST_MAX_COUNT)
	{
		boss_info->killer_info_list[killer_index].killer_uid = killer->GetUID();
		boss_info->killer_info_list[killer_index].killier_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		killer->GetName(boss_info->killer_info_list[killer_index].killer_name);
	}

}

void BossFamilyManager::OnCrossCommonBossInfoSyncReq(NetID net_id)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	// 每种boss分开同步，防止数量多了同步不全
	static crossgameprotocal::CrossGameSyncCrossCommonBossInfo sccbi;
	sccbi.boss_count = 0;

	bool is_full = false;

	{
		sccbi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY;

		for (BossFamilyBossMapIt it = m_cross_familyboss_info_map.begin(); it != m_cross_familyboss_info_map.end(); ++it)
		{
			if (is_full)
			{
				break;
			}

			for (std::map<int, BossInfo>::iterator boss_it = it->second.boss_info_map.begin(); boss_it != it->second.boss_info_map.end(); ++boss_it)
			{
				if (sccbi.boss_count >= crossgameprotocal::CrossGameSyncCrossCommonBossInfo::BOSS_MAX_COUNT)
				{
					is_full = true;
					break;
				}

				crossgameprotocal::CrossGameSyncCrossCommonBossInfo::BossInfo &boss_info = sccbi.boss_info_list[sccbi.boss_count];

				boss_info.scene_id = boss_it->second.scene_id;
				boss_info.boss_id = boss_it->second.boss_id;
				boss_info.boss_status = static_cast<char>(boss_it->second.boss_status);
				boss_info.next_refresh_timestamp = boss_it->second.next_refresh_time;

				for (int i = 0; i < KILLER_LIST_MAX_COUNT && i < crossgameprotocal::CrossGameSyncCrossCommonBossInfo::KILLER_INFO_MAX_COUNT; ++i)
				{
					boss_info.killer_info_list[i].killer_uid = boss_it->second.killer_info_list[i].killer_uid;
					boss_info.killer_info_list[i].kill_timestamp = boss_it->second.killer_info_list[i].killier_time;
					F_STRNCPY(boss_info.killer_info_list[i].killer_name, boss_it->second.killer_info_list[i].killer_name, sizeof(GameName));
				}

				++sccbi.boss_count;
			}

			if (sccbi.boss_count > 0)
			{
				int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameSyncCrossCommonBossInfo, boss_info_list) + sizeof(sccbi.boss_info_list[0]) * sccbi.boss_count;
				InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_BY_GLOBAL_NETID, net_id, (const char *)&sccbi, send_len);
			}
		}
	}

	{
		//重置信息
		sccbi.boss_count = 0;
		is_full = false;

		sccbi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_MIKU;

		for (MikuBossMapIt it = m_cross_mikuboss_info_map.begin(); it != m_cross_mikuboss_info_map.end(); ++it)
		{
			if (is_full)
			{
				break;
			}

			for (std::map<int, BossInfo>::iterator boss_it = it->second.boss_info_map.begin(); boss_it != it->second.boss_info_map.end(); ++boss_it)
			{
				if (sccbi.boss_count >= crossgameprotocal::CrossGameSyncCrossCommonBossInfo::BOSS_MAX_COUNT)
				{
					is_full = true;
					break;
				}

				crossgameprotocal::CrossGameSyncCrossCommonBossInfo::BossInfo &boss_info = sccbi.boss_info_list[sccbi.boss_count];

				boss_info.scene_id = boss_it->second.scene_id;
				boss_info.boss_id = boss_it->second.boss_id;
				boss_info.boss_status = static_cast<char>(boss_it->second.boss_status);
				boss_info.next_refresh_timestamp = boss_it->second.next_refresh_time;

				for (int i = 0; i < KILLER_LIST_MAX_COUNT && i < crossgameprotocal::CrossGameSyncCrossCommonBossInfo::KILLER_INFO_MAX_COUNT; ++i)
				{
					boss_info.killer_info_list[i].killer_uid = boss_it->second.killer_info_list[i].killer_uid;
					boss_info.killer_info_list[i].kill_timestamp = boss_it->second.killer_info_list[i].killier_time;
					F_STRNCPY(boss_info.killer_info_list[i].killer_name, boss_it->second.killer_info_list[i].killer_name, sizeof(GameName));
				}

				++sccbi.boss_count;
			}

			if (sccbi.boss_count > 0)
			{
				int send_len = UNSTD_OFFSETOFF(crossgameprotocal::CrossGameSyncCrossCommonBossInfo, boss_info_list) + sizeof(sccbi.boss_info_list[0]) * sccbi.boss_count;
				InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_BY_GLOBAL_NETID, net_id, (const char *)&sccbi, send_len);
			}
		}
	}
}

void BossFamilyManager::OnSyncCrossCommonBossInfo(crossgameprotocal::CrossGameSyncCrossCommonBossInfo *sccbi)
{
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	for (int i = 0; i < sccbi->boss_count && i < crossgameprotocal::CrossGameSyncCrossCommonBossInfo::BOSS_MAX_COUNT; ++i)
	{
		int scene_id = sccbi->boss_info_list[i].scene_id;
		int boss_id = sccbi->boss_info_list[i].boss_id;

		if (Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY == sccbi->boss_type)
		{
			FamilyBossInfo &family_boss_scene_info = m_cross_familyboss_info_map[scene_id];
			BossInfo &boss_info = family_boss_scene_info.boss_info_map[boss_id];

			boss_info.scene_id = scene_id;
			boss_info.boss_id = boss_id;
			boss_info.boss_status = sccbi->boss_info_list[i].boss_status;
			boss_info.next_refresh_time = sccbi->boss_info_list[i].next_refresh_timestamp;

			for (int j = 0; j < KILLER_LIST_MAX_COUNT && j < crossgameprotocal::CrossGameSyncCrossCommonBossInfo::KILLER_INFO_MAX_COUNT; ++j)
			{
				boss_info.killer_info_list[j].killer_uid = sccbi->boss_info_list[i].killer_info_list[j].killer_uid;
				boss_info.killer_info_list[j].killier_time = sccbi->boss_info_list[i].killer_info_list[j].kill_timestamp;
				F_STRNCPY(boss_info.killer_info_list[j].killer_name, sccbi->boss_info_list[i].killer_info_list[j].killer_name, sizeof(GameName));
			}
		}
		else if(Protocol::BOSS_ENTER_TYPE_BOSS_MIKU == sccbi->boss_type)
		{	
			MikuBossInfo &miku_info = m_cross_mikuboss_info_map[scene_id];
			BossInfo &boss_info = miku_info.boss_info_map[boss_id];

			boss_info.scene_id = scene_id;
			boss_info.boss_id = boss_id;
			boss_info.boss_status = sccbi->boss_info_list[i].boss_status;
			boss_info.next_refresh_time = sccbi->boss_info_list[i].next_refresh_timestamp;

			for (int j = 0; j < KILLER_LIST_MAX_COUNT && j < crossgameprotocal::CrossGameSyncCrossCommonBossInfo::KILLER_INFO_MAX_COUNT; ++j)
			{
				boss_info.killer_info_list[j].killer_uid = sccbi->boss_info_list[i].killer_info_list[j].killer_uid;
				boss_info.killer_info_list[j].killier_time = sccbi->boss_info_list[i].killer_info_list[j].kill_timestamp;
				F_STRNCPY(boss_info.killer_info_list[j].killer_name, sccbi->boss_info_list[i].killer_info_list[j].killer_name, sizeof(GameName));
			}
		}
	}

	// 同步完通知玩家
	if (Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY == sccbi->boss_type)
	{
		for (BossFamilyBossMapIt scene_it = m_cross_familyboss_info_map.begin(); scene_it != m_cross_familyboss_info_map.end(); ++scene_it)
		{
			this->SendFamilyBossInfoToAll(scene_it->first);
		}
	}
	else if (Protocol::BOSS_ENTER_TYPE_BOSS_MIKU == sccbi->boss_type)
	{
		for (MikuBossMapIt scene_it = m_cross_mikuboss_info_map.begin(); scene_it != m_cross_mikuboss_info_map.end(); ++scene_it)
		{
			this->SendMikuBossInfoToAll(scene_it->first);
		}
	}
}

void BossFamilyManager::PreciousBossTeamRewardHelper(Role *role, int reward_param)
{
	if (reward_param >= PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_BOSS && reward_param < PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_MAX)
	{
		return;
	}

	const std::map<int, PreciousBossRewardCfg> &precious_reward_map =
		LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossRewardCfg(role->GetLevel());
	if (!precious_reward_map.empty())
	{
		std::map<int, PreciousBossRewardCfg>::const_iterator iter = precious_reward_map.find(reward_param);
		if (iter != precious_reward_map.end())
		{
			const PreciousBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossOtherCfg();
			role->GetRoleShop()->AddChestShopPreciousBossScore(iter->second.reward_score * other_cfg.team_member_reward_precent / 100, "PreciousBossTeam");
		}
	}
}

void BossFamilyManager::PreciousBossTaskHelper(Role *role, int task_type, bool is_team_task)
{
	const PreciousBossTaskCfg *task_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossTaskCfg(task_type);
	if (NULL != task_cfg)
	{
		bool is_finish = role->GetRolePreciousBoss()->AddPreciousBossTaskCondition(task_type, task_cfg->task_condition);

		if (is_finish)
		{
			this->PreciousBossRewardHelper(role, task_type);
			role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_PRECIOUS_BOSS);
		}

		this->SendPreciousBossTaskInfo(role);
	}

	if (!is_team_task)
	{
		Role *member_list[MAX_TEAM_MEMBER_NUM] = { NULL };
		int team_rolenum = role->GetTeamInfo()->GetOtherMemberInTheSameScene(member_list, sizeof(member_list) / sizeof(member_list[0]));

		for (int i = 0; i < team_rolenum && i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (NULL == member_list[i])
			{
				continue;
			}

			this->PreciousBossTaskHelper(member_list[i], task_type, true);
		}
	}
}

//void BossFamilyManager::PreciousBossTeamTaskHelper(Role *role, int task_type)
//{
//	if (task_type < PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_BOSS && task_type >= PreciousBossParam::PRECIOUS_BOSS_TASK_TYPE_MAX)
//	{
//		return;
//	}
//
//	std::map<int, PreciousBossParam>::iterator iter = m_precious_joiner_map.find(role->GetUID());
//	if (iter != m_precious_joiner_map.end())
//	{
//		const PreciousBossTaskCfg *task_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetPreciousBossTaskCfg(task_type);
//		if (NULL != task_cfg)
//		{
//			PreciousBossTaskInfo &info = iter->second.task_list[task_type];
//			info.task_type = task_type;
//			if (0 == info.is_finish)
//			{
//				++info.task_condition;
//			}
//
//			if (info.task_condition >= task_cfg->task_condition && 0 == info.is_finish)
//			{
//				info.is_finish = 1;
//				this->PreciousBossRewardHelper(role, task_type);
//			}
//
//			this->SendPreciousBossTaskInfo(role);
//		}
//	}
//}

Posi BossFamilyManager::PreciousBossPosHelper(int type)
{
	Posi pos(0, 0);
	if (m_precious_pos_pool.find(type) == m_precious_pos_pool.end())
	{
		return pos;
	}

	std::vector<Posi> &pos_vec = m_precious_pos_pool[type];
	int pos_count = (int)pos_vec.size();
	if (pos_count <= 0)
	{
		return pos;
	}

	int index = rand() % pos_count;

	pos = pos_vec[index];
	pos_vec[index] = pos_vec[pos_count - 1];
	pos_vec.pop_back();

	return pos;
}

void BossFamilyManager::AddPreciousBossPos(int pos_type, const Posi &pos)
{
	std::map<int, std::vector<Posi> >::iterator it = m_precious_pos_pool.find(pos_type);
	if (it == m_precious_pos_pool.end())
	{
		return;
	}

	it->second.push_back(pos);
}

void BossFamilyManager::CheckRefreshWeekendEquipBoss(time_t now_second)
{
	if (now_second > m_weekend_equip_boss_info.next_refresh_time)
	{
		this->UpdateWeekendBossNextRefreshTime(now_second);
		this->RefreshWeekendEquipBoss();
	}
}

void BossFamilyManager::UpdateWeekendBossNextRefreshTime(time_t now_second)
{
	const tm *local_time = EngineAdapter::Instance().LocalTime();
	int begin_time = LOGIC_CONFIG->GetWeekendBossConfig().GetEquipBossRefreshBeginTime();
	int end_time = LOGIC_CONFIG->GetWeekendBossConfig().GetEquipBossRefreshEndTime();

	time_t zero_time = (GetZeroTime(now_second));
	int now_day_time = static_cast<int>(now_second - zero_time);

	if (now_day_time < begin_time)
	{
		m_weekend_equip_boss_info.next_refresh_time = static_cast<int>(zero_time + begin_time);
	}
	else if (now_day_time >= end_time)
	{
		m_weekend_equip_boss_info.next_refresh_time = static_cast<int>(zero_time + SECOND_PER_DAY + begin_time);
	}
	else
	{
		m_weekend_equip_boss_info.next_refresh_time = static_cast<int>(zero_time + (local_time->tm_hour + 1) * SECOND_PER_HOUR);
	}
}

bool BossFamilyManager::IsWeekendEquipBossScene(int scene_id)
{
	if (scene_id == m_weekend_equip_boss_info.scene_id) return true;

	return false;
}

void BossFamilyManager::SendWeekendEquipBossInfo(Role * role)
{
	static Protocol::SCWeekendBossInfo msg;
	msg.boss_type = WEEKEND_BOSS_EQUIP_BOSS;
	msg.next_fresh_time = m_weekend_equip_boss_info.next_refresh_time;
	msg.boss_count = WEEKEND_BOSS_EQUIP_BOSS_NUM;

	memset(msg.boss_info, 0, sizeof(msg.boss_info));

	int vec_size = m_weekend_equip_boss_info.boss_vec.size();
	for (int idx = 0; idx < WEEKEND_BOSS_EQUIP_BOSS_NUM && idx < vec_size; ++idx)
	{
		msg.boss_info[idx].scene_id = m_weekend_equip_boss_info.scene_id;
		msg.boss_info[idx].boss_id = m_weekend_equip_boss_info.boss_vec[idx].boss_id;
		msg.boss_info[idx].boss_status = m_weekend_equip_boss_info.boss_vec[idx].boss_status;
		msg.boss_info[idx].pos_x = m_weekend_equip_boss_info.boss_vec[idx].pos.x;
		msg.boss_info[idx].pos_y = m_weekend_equip_boss_info.boss_vec[idx].pos.y;
	}

	if (nullptr != role)
	{
		SEND_TO_ROLE(role, msg);
	}
	else
	{
		SEND_TO_ALLGATEWAY(msg);
	}
}

void BossFamilyManager::OnWeekendEquipBossDie(Monster *monster, Role *role)
{
	if (nullptr != monster && nullptr != role)
	{
		for (auto &boss_info : m_weekend_equip_boss_info.boss_vec)
		{
			if (nullptr != boss_info.boss_monster && monster->GetId() == boss_info.boss_monster->GetId() && WeekendEquipBossInfo::BossInfo::WEEKENDEQUIPBOSS_EXIT == boss_info.boss_status)
			{
				boss_info.boss_status = WeekendEquipBossInfo::BossInfo::WEEKENDEQUIPBOSS_NOT_EXIT;
			}
		}

		this->SendWeekendEquipBossInfo();
	}
}

void BossFamilyManager::RefreshWeekendEquipBoss()
{
	// 删除上一波怪物
	for (auto &boss_info : m_weekend_equip_boss_info.boss_vec)
	{
		if (nullptr != boss_info.boss_monster && WeekendEquipBossInfo::BossInfo::WEEKENDEQUIPBOSS_EXIT == boss_info.boss_status)
		{
			boss_info.boss_monster->ForceSetDead();
		}
	}
	m_weekend_equip_boss_info.boss_vec.clear();

	// 刷新下一波怪物
	{
		// 在哪张地图刷
		int scene_id = LOGIC_CONFIG->GetWeekendBossConfig().RandomSceneID(WEEKEND_BOSS_EQUIP_BOSS);
		Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
		if (nullptr != scene)
		{
			WeekendBossRefreshConfig *refresh_cfg = LOGIC_CONFIG->GetWeekendBossConfig().GetBossRefreshCfg(WEEKEND_BOSS_EQUIP_BOSS, scene_id);
			if (nullptr != refresh_cfg)
			{
				//刷新点
				std::random_shuffle(refresh_cfg->pos_vector.begin(), refresh_cfg->pos_vector.end());
				int world_level = WorldShadow::Instance().GetWorldLevel();
				WeekendBossBaseConfig *boss_cfg = LOGIC_CONFIG->GetWeekendBossConfig().GetBossBaseConfig(WEEKEND_BOSS_EQUIP_BOSS, EngineAdapter::Instance().LocalTime()->tm_wday, world_level);
				if (nullptr != boss_cfg)
				{
					int vec_size = refresh_cfg->pos_vector.size();
					for (int seq = 0; seq < WEEKEND_BOSS_EQUIP_BOSS_NUM && seq < vec_size; ++seq)
					{
						// 刷boss
						Monster *monster = MONSTERPOOL->CreateMonster(boss_cfg->boss_id[seq], scene, refresh_cfg->pos_vector[seq]);
						{						
							if (nullptr != monster)
							{
								m_weekend_equip_boss_info.boss_vec.emplace_back(monster, boss_cfg->boss_id[seq], 
									WeekendEquipBossInfo::BossInfo::WEEKENDEQUIPBOSS_EXIT, refresh_cfg->pos_vector[seq]);
							}
						}
					}

					m_weekend_equip_boss_info.scene_id = scene_id;

					this->SendWeekendEquipBossInfo();
				}
			}
		}
	}
}

void BossFamilyManager::OnBossFamilyBossDieGenerateGather(Role *killer, Monster *monster)
{
	if (nullptr == killer || nullptr == monster)
	{
		return;
	}

	Scene *scene = monster->GetScene();

	const BossFamilyBossInfoCfg *boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyBossInfo(monster->GetMonsterId());
	if (nullptr != boss_cfg && boss_cfg->tombstone_gather_id > 0)
	{
		const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
		
		long long gather_data = monster->GetMonsterId();

		GatherObj *gather_obj = new GatherObj();

		gather_obj->Init(nullptr, boss_cfg->tombstone_gather_id, other_cfg.boss_family_gather_gather_time * 1000, 0, true, other_cfg.boss_family_gather_exist_time, other_cfg.boss_family_gather_max_times);
		gather_obj->SetPos(monster->GetPos());
		gather_obj->SetData(gather_data);
		gather_obj->SetSpecialGatherType(SPECIAL_GATHER_TYPE_BOSS_TOMBSTONE);

		scene->AddObj(gather_obj);

		// boss记录信息墓碑
		{
			unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());

			std::map<int, FamilyBossInfo>::iterator iter = m_familyboss_info_map.find(scene->GetSceneID());
			if (m_familyboss_info_map.end() != iter)
			{
				std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.find(monster->GetMonsterId());
				if (iter->second.boss_info_map.end() != family_boss)
				{
					family_boss->second.tombstone_gather_remain_times = other_cfg.boss_family_gather_max_times;
					family_boss->second.tombstone_gather_disappear_timestamp = now_second + other_cfg.boss_family_gather_exist_time;
				}
			}
			else if (m_familyboss_info_map.end() == iter)
			{
				iter = m_cross_familyboss_info_map.find(scene->GetSceneID());
				if (iter != m_cross_familyboss_info_map.end())
				{
					std::map<int, BossInfo>::iterator cross_family_boss = iter->second.boss_info_map.find(monster->GetMonsterId());
					if (iter->second.boss_info_map.end() != cross_family_boss)
					{
						cross_family_boss->second.tombstone_gather_remain_times = other_cfg.boss_family_gather_max_times;
						cross_family_boss->second.tombstone_gather_disappear_timestamp = now_second + other_cfg.boss_family_gather_exist_time;
					}
				}
			}
		}
	}
}

void BossFamilyManager::OnGatherBossFamilyTombStone(Role *role, ObjID gather_objid, int gather_id, const Posi &gather_pos)
{
	if (nullptr == role)
	{
		return;
	}

	Scene *scene = role->GetScene();

	if (!Scene::IsBossFamilyScene(scene->GetSceneID()))
	{
		return;
	}
	
	Obj *gather_obj = scene->GetObj(gather_objid);
	if (nullptr == gather_obj || gather_obj->GetObjType() != Obj::OBJ_TYPE_GATHER)
	{
		return;
	}

	GatherObj *gather = static_cast<GatherObj *>(gather_obj);
	int monster_id = static_cast<int>(gather->GetData());

	const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(monster_id);
	if (nullptr == monster_param)
	{
		return;
	}

	const BossFamilyBossInfoCfg *boss_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyBossInfo(monster_id);
	if (nullptr == boss_cfg)
	{
		return;
	}

	const BossFamilyOtherCfg &boss_family_other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

	//检查消耗
	{
		CommonDataParam *common_data = role->GetCommonDataParam();

		if (common_data->boss_family_gather_times >= common_data->boss_family_buy_gathter_times + boss_family_other_cfg.boss_family_daily_free_gather_times)
		{
			return;
		}

		++common_data->boss_family_gather_times;
	}

	// 奖励
	{
		std::vector<ItemConfigData> item_vec;

		for (std::vector<UInt16>::const_iterator it = monster_param->dps_dropid_list.begin(); it != monster_param->dps_dropid_list.end(); ++it)
		{
			DropConfig *drop_cfg = DROPPOOL->GetDropConfig(*it);
			if (nullptr != drop_cfg)
			{
				DropItemCfg item_list[DropConfig::DROP_ITEM_PROB_MAX];

				int item_count = drop_cfg->RandDropItem(role->GetProf(), boss_family_other_cfg.boss_family_gather_drop_prob_ratio, item_list);
				item_count = drop_cfg->GetFixDropItem(item_count, item_list);

				for (int i = 0; i < item_count && i < DropConfig::DROP_ITEM_PROB_MAX; ++i)
				{
					item_vec.emplace_back(item_list[i].item_config_data);
				}
			}
		}

		int need_grid_count = static_cast<int>(item_vec.size());

		if (role->GetKnapsack()->CheckEmptyGridNoLessThan(need_grid_count))
		{
			for (auto &it : item_vec)
			{
				role->GetKnapsack()->Put(it, PUT_REASON_BOSS_FAMILY_GATHER_REWARD);
			}
		}
		else
		{
			static MailContentParam mail_param; mail_param.Reset();

			int length = SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_boss_family_gather_reward_mail_context);

			for (std::vector<ItemConfigData>::iterator it = item_vec.begin(); it != item_vec.end(); ++it)
			{
				mail_param.AddItem(*it);

				// 物品满了就发送一次然后重置
				if (mail_param.item_count >= MAX_ATTACHMENT_ITEM_NUM && length > 0)
				{
					if (role->IsInCross())
					{
						MailRoute::MailToCrossUser(role->GetUniqueUserID(), SYSTEM_MAIL_REASON_INVALID, mail_param);
					}
					else
					{
						MailRoute::MailToRole(role, SYSTEM_MAIL_REASON_INVALID, mail_param);
					}

					mail_param.Reset();
					length = SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_boss_family_gather_reward_mail_context);
				}
			}

			// 剩余的
			if (mail_param.item_count > 0 && length > 0)
			{
				if (role->IsInCross())
				{
					MailRoute::MailToCrossUser(role->GetUniqueUserID(), SYSTEM_MAIL_REASON_INVALID, mail_param);
				}
				else
				{
					MailRoute::MailToRole(role, SYSTEM_MAIL_REASON_INVALID, mail_param);
				}
			}
		}
	}

	// boss记录信息墓碑
	{
		std::map<int, FamilyBossInfo>::iterator iter = m_familyboss_info_map.find(scene->GetSceneID());
		if (m_familyboss_info_map.end() != iter)
		{
			std::map<int, BossInfo>::iterator family_boss = iter->second.boss_info_map.find(monster_id);
			if (iter->second.boss_info_map.end() != family_boss)
			{
				--family_boss->second.tombstone_gather_remain_times;

			}
		}
		else if (m_familyboss_info_map.end() == iter)
		{
			iter = m_cross_familyboss_info_map.find(scene->GetSceneID());
			if (iter != m_cross_familyboss_info_map.end())
			{
				std::map<int, BossInfo>::iterator cross_family_boss = iter->second.boss_info_map.find(monster_id);
				if (iter->second.boss_info_map.end() != cross_family_boss)
				{
					--cross_family_boss->second.tombstone_gather_remain_times;
					
					// 同步到各服
					{
						crossgameprotocal::CrossGameCrossCommonBossInfoChange ccbsi;

						ccbsi.boss_type = Protocol::BOSS_ENTER_TYPE_BOSS_FAMILY;
						ccbsi.reason_type = crossgameprotocal::CROSS_COMMON_BOSS_SYNC_REASON_TYPE_TOMBSTONE;
						ccbsi.scene_id = static_cast<unsigned short>(scene->GetSceneID());
						ccbsi.boss_id = cross_family_boss->second.boss_id;
						ccbsi.tombstone_disappera_timestamp = cross_family_boss->second.tombstone_gather_disappear_timestamp;
						ccbsi.tombstone_gather_remain_times = cross_family_boss->second.tombstone_gather_remain_times;

						InternalComm::Instance().SendToCrossTransferToGame(crossgameprotocal::CROSS_TRANSFER_TYPE_COMMON, 0, (const char *)&ccbsi, sizeof(ccbsi));
					}
				}
			}
		}
	}
}

void BossFamilyManager::OnMikuBossDieCheckGiveJoinReward(Role *killer_role, Monster *monster)
{
	if (NULL == killer_role || NULL == monster) return;

	int scene_id = monster->GetScene()->GetSceneID();
	if (!Scene::IsBossDongKuScene(scene_id))
	{
		return;
	}

	const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

	// 参与奖励
	{
		std::set<UserID> team_uid_set;

		team_uid_set.emplace(killer_role->GetUserId());

		TeamInfo *team_info = killer_role->GetTeamInfo();
		Team *team = team_info->GetMyTeam();

		if (nullptr != team)
		{
			int team_uid_list[MAX_TEAM_MEMBER_NUM] = { 0 };
			int uid_count = team->GetMemberUidList(team_uid_list, MAX_TEAM_MEMBER_NUM);

			for (int i = 0; i < uid_count && i < MAX_TEAM_MEMBER_NUM; ++i)
			{
				Role *temp_role = monster->GetScene()->GetRoleByUID(team_uid_list[i]);
				if (nullptr != temp_role)
				{
					team_uid_set.emplace(temp_role->GetUserId());
				}
			}
		}

		const MonsterInitParam *init_param = MONSTERPOOL->GetMonsterParam(monster->GetMonsterId());
		if (nullptr == init_param)
		{
			return;
		}

		const std::map<UserID, long long> &hurt_map = monster->GetMonsterAI()->GetHurtMap();

		for (std::map<UserID, long long>::const_iterator it = hurt_map.begin(); it != hurt_map.end(); ++it)
		{
			if (team_uid_set.find(it->first) != team_uid_set.end())
			{
				continue;
			}

			Role *temp_role = monster->GetScene()->GetRoleByUID(UidToInt(it->first));
			if (nullptr != temp_role)
			{
				// 检查消耗
				{
					CommonDataParam *common_param = temp_role->GetCommonDataParam();

					if (common_param->miku_boss_weary >= other_cfg.weary_upper_limit)
					{
						continue;
					}

					common_param->miku_boss_weary += other_cfg.kill_add_weary;		// 同等于击杀的疲劳值--策划需求
					this->SendBossRoleInfo(temp_role);
				}

				std::vector<ItemConfigData> item_vec;

				// 一下这段依赖于玩家职业，否则可以抽出来
				for (std::vector<UInt16>::const_iterator it = init_param->dps_dropid_list.begin(); it != init_param->dps_dropid_list.end(); ++it)
				{
					DropConfig *drop_cfg = DROPPOOL->GetDropConfig(*it);
					if (nullptr != drop_cfg)
					{
						DropItemCfg item_list[DropConfig::DROP_ITEM_PROB_MAX];

						int item_count = drop_cfg->RandDropItem(temp_role->GetProf(), other_cfg.boss_family_gather_drop_prob_ratio, item_list);
						item_count = drop_cfg->GetFixDropItem(item_count, item_list);

						for (int i = 0; i < item_count && i < DropConfig::DROP_ITEM_PROB_MAX; ++i)
						{
							item_vec.emplace_back(item_list[i].item_config_data);
						}
					}
				}

				static MailContentParam mail_param; mail_param.Reset();

				int length = SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_miku_boss_join_reward_mail_context,
					monster->GetScene()->GetSceneName());

				for (std::vector<ItemConfigData>::iterator it = item_vec.begin(); it != item_vec.end(); ++it)
				{
					mail_param.AddItem(*it);

					// 物品满了就发送一次然后重置
					if (mail_param.item_count >= MAX_ATTACHMENT_ITEM_NUM && length > 0)
					{
						MailRoute::MailToRole(temp_role, SYSTEM_MAIL_REASON_INVALID, mail_param);

						mail_param.Reset();
						length = SNPRINTF(mail_param.contenttxt, sizeof(mail_param.contenttxt), gamestring::g_miku_boss_join_reward_mail_context,
							monster->GetScene()->GetSceneName());
					}
				}

				// 剩余的
				if (mail_param.item_count > 0 && length > 0)
				{
					MailRoute::MailToRole(temp_role, SYSTEM_MAIL_REASON_INVALID, mail_param);
				}
			}// end if temp_role
		}// end for hurt_map
	}
}

void BossFamilyManager::OnAttackActiveBoss(Role *attacker, Monster *monster, int &delta_hp)
{
	if (nullptr == attacker || nullptr == monster) return;

	CommonDataParam *common_p = attacker->GetCommonDataParam();
	int scene_id = monster->GetScene()->GetSceneID();
	const BossFamilyOtherCfg &other_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

	// 触发boss护盾
	if (common_p->active_angry_value >= other_cfg.active_max_weary)
	{
		delta_hp = 0;
	}
	else if (delta_hp < 0)
	{
		std::map<int, ActiveBossInfo>::iterator iter = m_activeboss_info_map.find(scene_id);
		if (m_activeboss_info_map.end() != iter)
		{
			{
				int attacker_uid = attacker->GetUID();
				std::map<int, BossHurtRankInfo>::iterator hurt_rank_info_it = iter->second.hurt_rank_info_map.find(monster->GetMonsterId());
				if (hurt_rank_info_it != iter->second.hurt_rank_info_map.end())
				{
					bool is_find = false;
					BossHurtRankInfo &rank_info = hurt_rank_info_it->second;
					rank_info.rank_data_dirty_flag = 1;
					for (std::vector<BossHurtInfo>::iterator hurt_info_it = rank_info.hurt_info_list.begin(); hurt_info_it != rank_info.hurt_info_list.end(); ++hurt_info_it)
					{
						if (hurt_info_it->uid == attacker_uid)
						{
							hurt_info_it->hurt += -delta_hp;
							if (hurt_info_it->hurt < 0)
							{
								hurt_info_it->hurt = INT_MAX;
							}

							is_find = true;
							break;
						}
					}

					if (!is_find)
					{
						BossHurtInfo hurt_info;
						hurt_info.uid = attacker_uid;
						attacker->GetName(hurt_info.name);
						hurt_info.hurt = -delta_hp;

						rank_info.hurt_info_list.emplace_back(hurt_info);
					}
				}
			}

			std::map<int, BossInfo>::iterator active_boss_it = iter->second.boss_info_map.find(monster->GetMonsterId());
			if (iter->second.boss_info_map.end() != active_boss_it)
			{
				BossInfo &boss_info = active_boss_it->second;

				long long cur_hp = monster->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
				cur_hp += delta_hp;
				long long max_hp = monster->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
				int left_hp_per = static_cast<int>(cur_hp * 10000 / max_hp);

				if (left_hp_per <= other_cfg.first_trigger_hudun_hp_per && 0 == (boss_info.boss_shield_status & 1))
				{
					boss_info.boss_shield_status |= 1;

					EffectSpecialShield *effect_special_shield = new EffectSpecialShield(monster->GetId(), 1, other_cfg.shield_continue_time * 1000, other_cfg.shield_effective_times, 1);
					effect_special_shield->SetFixHurt(other_cfg.shield_fix_hurt);
					monster->AddEffect(effect_special_shield);
				}
				else if (left_hp_per <= other_cfg.second_trigger_hudun_hp_per && (boss_info.boss_shield_status & 1) != 0 && 0 == (boss_info.boss_shield_status & (1 << 1)))
				{
					boss_info.boss_shield_status |= 1 << 1;

					EffectSpecialShield *effect_special_shield = new EffectSpecialShield(monster->GetId(), 1, other_cfg.shield_continue_time * 1000, other_cfg.shield_effective_times, 1);
					effect_special_shield->SetFixHurt(other_cfg.shield_fix_hurt);
					monster->AddEffect(effect_special_shield);
				}
			}
		}

		{
			attacker->GetRoleGoal()->RoleGoalAddRecordTimes(COND_TYPE_CAUSE_HARM_ON_BOSS, -delta_hp, COND_ACTIVE_BOSS);
			attacker->GetRoleGoal()->CheckCond(COND_TYPE_CAUSE_HARM_ON_BOSS, -delta_hp, COND_ACTIVE_BOSS);
		}
	}
}

void BossFamilyManager::SendBossHurtRankInfo(Monster *monster, Role *role)
{
	if (nullptr == monster) return;

	Scene *scene = monster->GetScene();

	ActiveBossMapIt iter = m_activeboss_info_map.find(scene->GetSceneID());
	if (m_activeboss_info_map.end() == iter)
	{
		return;
	}

	std::map<int, BossHurtRankInfo>::iterator hurt_rank_info_it = iter->second.hurt_rank_info_map.find(monster->GetMonsterId());
	if (iter->second.hurt_rank_info_map.end() == hurt_rank_info_it)
	{
		return;
	}

	static Protocol::SCActiveBossHurtRankInfo abhri;

	abhri.rank_count = 0;
	abhri.my_hurt = 0;
	abhri.my_rank = SHRT_MAX;

	struct UserInfo
	{
		UserInfo() : hurt(0), rank(0) {}

		int hurt;
		int rank;
	};

	static std::map<int, UserInfo> temp_hurt_map; temp_hurt_map.clear();

	for (auto hurt_info_it = hurt_rank_info_it->second.hurt_info_list.begin(); hurt_info_it != hurt_rank_info_it->second.hurt_info_list.end(); ++hurt_info_it)
	{
		if (abhri.rank_count >= Protocol::SCActiveBossHurtRankInfo::MAX_RANK_COUNT) break;

		F_STRNCPY(abhri.rank_info_list[abhri.rank_count].name, hurt_info_it->name, sizeof(hurt_info_it->name));
		abhri.rank_info_list[abhri.rank_count].hurt = hurt_info_it->hurt;
		++abhri.rank_count;

		UserInfo &user_info = temp_hurt_map[hurt_info_it->uid];

		user_info.hurt = hurt_info_it->hurt;
		user_info.rank = abhri.rank_count;
	}

	if (role != nullptr)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&abhri, sizeof(abhri));
	}
	else
	{
		int role_num = scene->RoleNum();
		Role *temp_role = nullptr;
		for (int role_idx = 0; role_idx < role_num; ++role_idx)
		{
			temp_role = scene->GetRoleByIndex(role_idx);
			if (temp_role != nullptr)
			{
				UserInfo &user_info = temp_hurt_map[temp_role->GetUID()];

				abhri.my_hurt = user_info.hurt;
				abhri.my_rank = user_info.rank;

				if (abhri.my_hurt <= 0)
				{
					abhri.my_rank = SHRT_MAX;

				}

				EngineAdapter::Instance().NetSend(temp_role->GetNetId(), (const char *)&abhri, sizeof(abhri));
			}
		}

		//scene->SendToRole((const char *)&abhri, sizeof(abhri));
	}
}