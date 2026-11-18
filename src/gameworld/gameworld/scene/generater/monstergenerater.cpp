#include "monstergenerater.h"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "engineadapter.h"
#include "scene/scene.h"
#include "world.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/guajiactivityconfig.hpp"
#include "protocal/msgactivity.hpp"
#include "config/guajisceneconfig.hpp"
#include "other/daycounter/daycounter.hpp"
#include "servercommon/activedegreedef.hpp"
#include "other/activedegree/activedegree.hpp"
#include "protocal/msgfb.h"
#include "config/activityconfig/babybossconfig.hpp"
#include "scene/speciallogic/worldspecial/specialbabyboss.hpp"

MonsterGenerater::MonsterGenerater(Scene *scene)
	: m_is_create(true), m_cur_total_monster(0), m_max_total_monster(-1), m_max_monster_count(0), m_cur_monster_count(0), m_create_interval(0), 
	m_cur_time(0), m_scene(scene), m_pos(0, 0), m_monster_id(0), m_is_pause(false), m_add_maxhp(0), m_add_gongji(0), m_add_fangyu(0),
	m_had_update(false), m_need_adjust(false), m_is_baby_boss(false)
{

}

MonsterGenerater::~MonsterGenerater()
{

}

bool MonsterGenerater::Init(int max_total_monster, int max, unsigned long interval, const Posi &pos, UInt16 monster_id)
{
	m_max_total_monster = max_total_monster;
	m_max_monster_count = max;
	m_create_interval = interval;
	m_cur_time = interval;
	m_pos = pos;
	m_monster_id = monster_id;
	return true;
}

void MonsterGenerater::Update(unsigned long interval)
{
	if (!m_had_update)
	{
		if (nullptr != m_scene)
		{
			m_refresh_adjust_obj.refresh_id = m_monster_id;
			m_refresh_adjust_obj.scene_id = m_scene->GetSceneID();
			m_refresh_adjust_obj.refresh_type = RefreshAdjustKeyObj::REFRESH_OBJ_TYPE_COMMON_MONSTER;

			m_need_adjust = LOGIC_CONFIG->GetDynamicAdjustConfig().IsAdjustRefreshTime(m_refresh_adjust_obj);

			const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(m_monster_id);
			if (nullptr != monster_param && MonsterInitParam::MONSTER_TYPE_BOSS == monster_param->monster_type)
			{
				m_is_baby_boss = LOGIC_CONFIG->GetBabyBossConfig().IsBabyBoss(m_scene->GetSceneID(), m_scene->GetSceneType(), m_monster_id);
			}
			else
			{
				m_is_baby_boss = false;
			}
		}

		m_had_update = true;
	}

	if (!m_is_create || m_is_pause) return;

	if (m_cur_monster_count < m_max_monster_count)
	{
		if (m_cur_time < m_create_interval)
		{
			m_cur_time += interval;
		}
		else
		{
			//挂机boss在一定时间段内刷新
			if (!CanRefreshGuajiBoss())
			{
				return;
			}

			int add_maxhp = 0, add_gongji = 0; int fangyu = 0;
			this->CalcMonsterAddAttrs(&add_maxhp, &add_gongji, &fangyu);

			Monster *monster = MONSTERPOOL->CreateMonster(m_monster_id, m_scene, m_pos, add_maxhp, add_gongji, fangyu);
			if (nullptr == monster)
			{
				m_is_create = false;
				return;
			}

			monster->SetGenerater(this);

			m_cur_time = 0;
			++m_cur_monster_count; ++m_cur_total_monster;

			if (m_max_total_monster != 0 && m_cur_total_monster >= m_max_total_monster)
			{
				m_is_create = false;
			}

			//挂机地图boss信息
			if (this->IsGuajiBoss())
			{
				m_scene->BroadcastGuajiBossInfo();

				static Protocol::SCGuajiBossRefresh guaji_boss_refresh_pro;
				guaji_boss_refresh_pro.scene_id = m_scene->GetSceneID();
				guaji_boss_refresh_pro.boss_id = m_monster_id;

				World::GetInstWorld()->SendToAllGateway((char *)&guaji_boss_refresh_pro, sizeof(guaji_boss_refresh_pro));
			}

			if (m_is_baby_boss)
			{
				static Protocol::SCSingleBabyBossInfo pro;
				pro.boss_info.boss_id = monster->GetMonsterId();
				pro.boss_info.next_refresh_time = 0;
				pro.boss_info.scene_id = m_scene->GetSceneID();
				SpecialBabyBoss *special = (SpecialBabyBoss *)m_scene->GetSpecialLogic();
				memset(pro.boss_info.killer_info_list, 0, sizeof(pro.boss_info.killer_info_list));
				if (nullptr != special)
				{
					special->GetKillerInfo(m_monster_id, pro.boss_info.killer_info_list, Protocol::BabyBossInfo::KILLER_LIST_MAX_COUNT);
				}

				World::GetInstWorld()->SendToAllGateway((char *)&pro, sizeof(pro));
			}

			if (NULL != monster && monster->IsWorldBossMonster() && LOGIC_CONFIG->GetGuajiActivityConfig().IsGuaJiSceneID(m_scene->GetSceneID()))
			{
				Protocol::SCGuajiBossBornNotice gjbbn;
				gjbbn.boss_id = monster->GetMonsterId();
				gjbbn.scene_id = m_scene->GetSceneID();
				gjbbn.pos_x = monster->GetPos().x;
				gjbbn.pos_y = monster->GetPos().y;
				World::GetInstWorld()->SendToAllGateway((const char*)&gjbbn, sizeof(gjbbn));
			}
		}
	}
}

void MonsterGenerater::MonsterDie(Monster *monster, ObjID killer_id)
{
	--m_cur_monster_count;
	if (m_cur_monster_count < 0) m_cur_monster_count = 0;

	//挂机地图boss信息
	if (this->IsGuajiBoss())
	{
		m_scene->BroadcastGuajiBossInfo();

		Obj *killer_obj = m_scene->GetObj(killer_id);
		if (nullptr != killer_obj && Obj::OBJ_TYPE_ROLE == killer_obj->GetObjType())
		{
			Role *killer_role = static_cast<Role *>(killer_obj);
			if (nullptr != killer_role)
			{
				killer_role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_KILL_GUAJI_BOSS_COUNT, 1);
				killer_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_GUAJI_BOSS_KILL_COUNT);
			}

			//不需要限制击杀数量了,如果要改回来记得把相关代码加到里面来
			//if (killer_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_GUAJI_BOSS_KILL_COUNT) < LOGIC_CONFIG->GetGuajiSceneConfig().GetOtherCfg().kill_limit)
			//{
			//	
			//}
		}
	}

	if (m_is_baby_boss)
	{
		static Protocol::SCSingleBabyBossInfo pro;
		pro.boss_info.boss_id = monster->GetMonsterId();
		pro.boss_info.next_refresh_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + m_create_interval / 1000;
		pro.boss_info.scene_id = m_scene->GetSceneID();
		SpecialBabyBoss *special = (SpecialBabyBoss *)m_scene->GetSpecialLogic();
		memset(pro.boss_info.killer_info_list, 0, sizeof(pro.boss_info.killer_info_list));
		if (nullptr != special)
		{
			special->GetKillerInfo(m_monster_id, pro.boss_info.killer_info_list, Protocol::BabyBossInfo::KILLER_LIST_MAX_COUNT);
		}

		World::GetInstWorld()->SendToAllGateway((char *)&pro, sizeof(pro));
	}

	// 调整刷新时间
	if (m_need_adjust)
	{
		int adjust_interval = LOGIC_CONFIG->GetDynamicAdjustConfig().GetRefreshAdjustInterval(m_refresh_adjust_obj, m_scene->RoleNum());
		if (adjust_interval > 0)
		{
			m_create_interval = adjust_interval;
		}
	}
}

void MonsterGenerater::Reset()
{	
	m_cur_total_monster = 0, m_cur_monster_count = 0;
	m_is_create = true;
}

void MonsterGenerater::CalcMonsterAddAttrs(int *add_maxhp, int *add_gongji, int *add_fangyu)
{
	if (NULL == add_maxhp || NULL == add_gongji || NULL == add_fangyu || NULL == m_scene) return;

	*add_maxhp = m_add_maxhp; *add_gongji = m_add_gongji; *add_fangyu = m_add_fangyu;
}

void MonsterGenerater::CrossGuildBattleSetAddAttrs(int level)
{
	const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(m_monster_id);
	if (NULL != monster_param)
	{
		m_add_maxhp = (int)(monster_param->hp * (0.00009f * level * level - 0.06f * level + 9.975f));
	}
}

void MonsterGenerater::RefreshNow()
{
	m_cur_time = m_create_interval;
}

unsigned int MonsterGenerater::GetMonsterNextFlushTime()
{
	unsigned int next_flush_interval_s = 0;				//到下次刷新时间的间隔

	//挂机boss，如果不在刷新时间内，特殊处理
	if (this->IsGuajiBoss())
	{
		//boss活着
		if (m_cur_monster_count >= m_max_monster_count)
		{
			return 0;
		}

		const GuajiSceneOtherCfg &other_cfg = LOGIC_CONFIG->GetGuajiSceneConfig().GetOtherCfg();

		int now_hour = EngineAdapter::Instance().LocalTime()->tm_hour;
		if (now_hour < other_cfg.boss_refresh_begin_hour)
		{
			//到下个整点的时间
			unsigned int hour_interval = static_cast<unsigned int>(EngineAdapter::Instance().NextHourInterval(0, 0));

			next_flush_interval_s = hour_interval + (other_cfg.boss_refresh_begin_hour - now_hour - 1) * SECOND_PER_HOUR;

			return static_cast<unsigned int>(EngineAdapter::Instance().Time()) + next_flush_interval_s;
				
		}
		else if (now_hour >= other_cfg.boss_refresh_end_hour)
		{
			//到下一天刷新的开始时间
			next_flush_interval_s = static_cast<unsigned int>(EngineAdapter::Instance().NextDayInterval(other_cfg.boss_refresh_begin_hour, 0, 0));

			return static_cast<unsigned int>(EngineAdapter::Instance().Time()) + next_flush_interval_s;
		}
	}

	if ((m_cur_time <= 0 && m_cur_monster_count >= m_max_monster_count) || m_cur_time >= m_create_interval)
	{
		return 0;
	}

	int next_flush_interval_ms = m_create_interval - m_cur_time;
	return static_cast<unsigned int>(EngineAdapter::Instance().Time() + next_flush_interval_ms / 1000);
}

void MonsterGenerater::SetPause(bool is_pause)
{
	m_is_pause = is_pause;
}

bool MonsterGenerater::IsGuajiBoss()
{
	if (Scene::IsGuajiScene(m_scene->GetSceneID()))
	{
		const MonsterInitParam *param = MONSTERPOOL->GetMonsterParam(m_monster_id);
		if (nullptr != param && MonsterInitParam::MONSTER_TYPE_BOSS == param->monster_type)
		{
			return true;
		}
	}

	return false;
}

void MonsterGenerater::OnAttack(Role *attacker_role, int &hurt)
{
	//挂机地图boss,现在不需要限制击杀数量了
	//if (this->IsGuajiBoss())
	//{
	//	if (attacker_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_GUAJI_BOSS_KILL_COUNT) >= LOGIC_CONFIG->GetGuajiSceneConfig().GetOtherCfg().kill_limit)
	//	{
	//		attacker_role->NoticeNum(errornum::EN_GUAJI_BOSS_KILL_COUNT_LIMIT);
	//		hurt = 0;
	//	}
	//}
}

bool MonsterGenerater::CanRefreshGuajiBoss()
{
	if (this->IsGuajiBoss())
	{
		// 挂机boss只在一线刷新
		if (0 != m_scene->GetSceneKey())
		{
			return false;
		}

		const GuajiSceneOtherCfg &other_cfg = LOGIC_CONFIG->GetGuajiSceneConfig().GetOtherCfg();

		int now_hour = EngineAdapter::Instance().LocalTime()->tm_hour;
		if (now_hour < other_cfg.boss_refresh_begin_hour || now_hour >= other_cfg.boss_refresh_end_hour)
		{
			return false;
		}
	}

	return true;
}

