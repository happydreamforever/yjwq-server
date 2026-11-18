#ifndef _SPECIAL_CROSS_BOSS_HPP_
#define _SPECIAL_CROSS_BOSS_HPP_

#include "scene/speciallogic/speciallogic.hpp"
#include "protocal/msgactivity.hpp"
#include "servercommon/crossdef.hpp"
#include "servercommon/serverdef.h"

class Role;

static const int CROSS_BOSS_GATHER_REFLESH_HOUR_BEGIN = 9;					// 采集物刷新的开始时间
static const int CROSS_BOSS_GATHER_REFLESH_HOUR_END = 23;					// 采集物刷新的结束时间

class SpecialCrossBoss : public SpecialLogic
{
public:
	struct RoleCrossInfo
	{
		RoleCrossInfo() : obj_id(0), today_left_gather_times(0), today_kill_normal_monster_count(0), today_kill_elite_monster_count(0), today_total_score(0), cur_score(0), today_total_honor(0), cur_honor(0), today_total_elite_honor(0), 
			cur_elite_honor(0) {}

		ObjID obj_id;

		int today_left_gather_times;										// 今日剩余采集次数

		int today_kill_normal_monster_count;								// 今日击杀普通小怪数量
		int today_kill_elite_monster_count;									// 今日击杀精英小怪数量

		int today_total_score;												// 今日获得的积分
		int cur_score;														// 当前次登录跨服获得的积分
		
		int today_total_honor;												// 今日获得的荣耀
		int cur_honor;														// 当前次登录跨服获得的荣耀

		int today_total_elite_honor;										// 今日获得的精英荣耀
		int cur_elite_honor;												// 当前次登录跨服获得的精英荣耀
		
//		int today_left_boss_value;										    // 今日剩余BOSS值

		std::map<ObjID, unsigned int> hurt_boss_map;						// 对每个BOSS的伤害值
	};

	struct HurtBossRank
	{
		struct RankItem
		{
			RankItem() : uuid(0), total_hurt(0) {}

			long long uuid;
			unsigned int total_hurt;
		};

		HurtBossRank() : rank_num(0) {}

		int rank_num;
		RankItem rank_list[CROSS_BOSS_MAX_RANK_NUM];
	};

	struct CrossBossInfo
	{
		CrossBossInfo() : boss_id(0), is_exist(0), x(0), y(0), next_flush_time(0){}
		
		int boss_id;
		int is_exist;
		int x;
		int y;
		unsigned int next_flush_time;
	};

public:
	SpecialCrossBoss(Scene *scene);
	virtual ~SpecialCrossBoss();

	virtual void Update(unsigned long interval, time_t now_second);

	virtual void OnCharacterDie(Character *dead_cha, ObjID killer_objid);

	virtual void OnAddObj(Obj *obj);

	virtual bool SpecialRelive(Role *role, int realive_type);
	virtual void OnRoleLeaveScene(Role *role, bool is_logout);
	virtual bool SpecialIsEnemy(Role *role, Obj *obj);

	virtual bool SpecialCanMountOn(Role *role) { return false; }
	virtual bool CanDestroy() { return false; }

	void OnActivityOpen();
	void OnActivityClose();

	int GetBossCount() { return m_boss_count; }
	bool GetCrossBossInfo(int index, int *boss_id, unsigned int *next_flush_time);

protected:
	void SyncSceneInfo(Role *role = NULL);
	void SyncResultToCross(Role *role);
	void RefreshCrossBoss(int index);

	bool m_first;
	int m_boss_count;

	CrossBossInfo m_boss_list[MAX_CROSS_BOSS_PER_SCENE];
};


#endif // _SPECIAL_CROSS_1V1_HPP_

