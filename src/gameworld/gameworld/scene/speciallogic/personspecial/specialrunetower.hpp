#ifndef __SPECIAL_RUNETOWER_HPP__
#define __SPECIAL_RUNETOWER_HPP__

#include "scene/speciallogic/speciallogic.hpp"

struct RuneTowerLayerCfg;

class SpecialRuneTower : public SpecialLogic
{
public:
	SpecialRuneTower(Scene *scene);
	virtual ~SpecialRuneTower();

	virtual void OnRoleEnterScene(Role *role);
	virtual void OnRoleLeaveScene(Role *role, bool is_logout);
	virtual void OnCharacterDie(Character *dead, ObjID killer_id);
	virtual bool SpecialCanMountOn(Role *role) { return false; }
	virtual bool SpecialRelive(Role *role, int realive_type);
	virtual bool OnTimeout();
	virtual void Update(unsigned long interval, time_t now_second);

	void OnReqNextLevel();

protected:
	Role * GetOwnerRole();

	void OnFinish(bool is_pass);
	void RefreshMonster();
	void SyncFBSceneLogicInfo();

	ObjID m_owner_objid; 
	UserID m_owner_user_id;

	bool m_is_finish;
	bool m_is_pass;
	bool m_is_first;

	int m_fb_layer;
	int m_total_monster_count;
	int m_kill_monster_count;

	unsigned int m_die_timestamp;
};

#endif // __SPECIAL_RUNETOWER_HPP__


