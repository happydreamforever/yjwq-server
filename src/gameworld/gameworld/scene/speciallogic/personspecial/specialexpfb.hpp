#ifndef __SPECIAL_EXPFB_HPP__
#define __SPECIAL_EXPFB_HPP__

#include "scene/speciallogic/speciallogic.hpp"

class SpecialExpFB : public SpecialLogic
{
public:

	// 队员
	struct MemberItem
	{
		MemberItem () 
		{
			this->Reset();
		}

		void Reset()
		{
			uid = 0;
			exp = 0;
			buff_times = 0;
			kill_monster_add_exp = 0;
			memset(reserve_ch, 0, sizeof(reserve_ch));
		}
		int uid;
		long long exp;
		char buff_times;
		char reserve_ch[3];
		long long kill_monster_add_exp;
	};

	SpecialExpFB(Scene *scene);
	virtual ~SpecialExpFB();

	virtual void Update(unsigned long interval, time_t now_second);
	virtual void OnRoleEnterScene(Role *role);
	virtual void OnRoleLeaveScene(Role *role, bool is_logout);
	virtual void OnCharacterDie(Character *dead, ObjID killer_id);
	virtual bool OnTimeout();
	virtual bool SpecialRelive(Role *role, int realive_type);
	virtual bool SpecialCanMountOn(Role *role) { return false; }
	virtual bool SpecialIsEnemy(Role *role, Obj *obj);
	virtual void OnAddExp(Role *role, long long add_exp, int reason);
	
	void CreateWaveMonsters();
	void OnPayBuff(Role *role);
	void AddBuff(Role *role);
	SpecialExpFB::MemberItem *GetMemberItem(int uid);

protected:

	void OnExpFBFinish();					// 副本结束
	void SyncFBSceneLogicInfo(int uid, bool is_leave = false);		// 副本信息
	void SyncFBSceneLogicInfoAll();

	bool m_is_finish;						// 是否结束
	bool m_is_pass;							// 是否通关

	time_t m_timeout_time;
	time_t m_start_time;
	int m_total_allmonster_num;
	int m_kill_allmonster_num;
	int m_wave;
	int m_wave_refresh_count;				// 每波刷新次数
	int m_team_member_top_level;			// 队伍最高等级
	int m_member_num;
	unsigned long m_next_refresh_monster_time;
	int m_is_first_enter_enter;

	std::map<int, MemberItem *> m_member_map;
};

#endif // __SPECIAL_EXPFB_HPP__


