#ifndef _SPECIAL_CROSS_TIANJIANG_BOSS_HPP_
#define _SPECIAL_CROSS_TIANJIANG_BOSS_HPP_

#include "scene/speciallogic/speciallogic.hpp"
#include "protocal/msgactivity.hpp"
#include <map>

class Role;
class FallingItem;

class SpecialCrossTianjiangBoss : public SpecialLogic
{
	// 更新愤怒值间隔
	static const int UPDATE_ANGRY_VAL_INTERVAL = 5;

	struct UserInfo
	{
		UserInfo() : uuid(0), kick_out_timestamp(0), update_angry_interval(0) {}

		long long uuid;
		unsigned int kick_out_timestamp;
		int update_angry_interval;
	};

public:
	SpecialCrossTianjiangBoss(Scene *scene);
	virtual ~SpecialCrossTianjiangBoss();

	virtual void Update(unsigned long interval, time_t now_second) override;
	virtual void OnAddObj(Obj *obj);
	virtual void OnRoleEnterScene(Role *role) override;
	virtual void OnRoleLeaveScene(Role *role, bool is_logout) override;
	virtual void OnAttackCalcHurt(Character *cha, ObjID enemy_id, int &delta_hp) override;
	virtual void OnCharacterDie(Character *dead_cha, ObjID killer_objid) override;
	virtual bool CanDestroy() override { return false; }			// 一直开放

	void SyncMonsterInfo(unsigned int global_netid = -1);
	void SendUserInfo(Role *role);

private:
	void UpdateSceneUserAngryVal(unsigned int now_sec);

	bool m_is_sync_monster_info;

	unsigned int m_next_update_angry_val_timestamp;			// 更新愤怒值时间戳
	std::map<long long, UserInfo> m_user_info_map;
};


#endif // _SPECIAL_CROSS_TIANJIANG_BOSS_HPP_

