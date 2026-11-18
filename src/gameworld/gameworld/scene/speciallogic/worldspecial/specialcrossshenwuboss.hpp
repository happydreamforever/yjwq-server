#ifndef _SPECIAL_CROSS_SHENWU_BOSS_HPP_
#define _SPECIAL_CROSS_SHENWU_BOSS_HPP_

#include "scene/speciallogic/speciallogic.hpp"
#include "protocal/msgactivity.hpp"

class Role;
class FallingItem;

class SpecialCrossShenwuBoss : public SpecialLogic
{
public:
	SpecialCrossShenwuBoss(Scene *scene);
	virtual ~SpecialCrossShenwuBoss();

	virtual void Update(unsigned long interval, time_t now_second) override;
	virtual void OnDayChange(unsigned int old_dayid, unsigned int now_dayid) override;
	virtual void OnAddObj(Obj *obj) override;
	virtual void OnRoleEnterScene(Role *role) override;
	virtual void OnRoleLeaveScene(Role *role, bool is_logout) override;
	virtual void OnCharacterDie(Character *dead_cha, ObjID killer_objid) override;
	virtual void OnAttackCalcHurt(Character *cha, ObjID enemy_id, int &delta_hp) override;
	virtual bool CanDestroy() override { return false; }			// 一直开放
	void SyncMonsterInfo(unsigned int global_netid = -1);

private:
	void RecalcKickOutTimestamp();

	bool m_is_first;										// 是否第一次
	unsigned int m_close_act_kickout_timestamp;				// 关闭活动踢人时间戳		
};


#endif // _SPECIAL_CROSS_SHENWU_BOSS_HPP_

