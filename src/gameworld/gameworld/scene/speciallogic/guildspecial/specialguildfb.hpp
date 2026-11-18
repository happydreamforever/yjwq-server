#ifndef __GUILD_FB_HPP__
#define __GUILD_FB_HPP__

#include "scene/speciallogic/speciallogic.hpp"
#include "config/guildactivityconfig.hpp"
#include "servercommon/serverdef.h"
#include "servercommon/internalprotocal/gglobalprotocal.h"

class SpecialGuildFb : public SpecialLogic
{
public:
	SpecialGuildFb(Scene *scene);
	virtual ~SpecialGuildFb();

	virtual bool CanDestroy() { return !m_is_open; }

	virtual void OnRoleEnterScene(Role *role);
	virtual void Update(unsigned long interval, time_t now_second);
	virtual void OnCharacterDie(Character *dead, ObjID killer_id);
	virtual bool OnTimeout();

	virtual bool SpecialIsEnemy(Role *role, Obj *obj);
	virtual bool SpecialIsFriend(Role *role, Obj *obj, bool check_alive = true);

	virtual bool SpecialRelive(Role *role, int realive_type);
	virtual bool SpecialCanMountOn(Role *role) {return false;}

	bool IsFbOpen() { return m_is_open; } 

	void OnGuildFbOpen();
	void OnGuildFbClose();

	bool GetCurrWaveFirstPos(Posi *get_pos);
	bool GetGuardBossPos(Posi *get_pos);

private:
	void OnWaveStart();
	void OnGuardBossDead();
	void OnEnemyDead();
	void UpdateGuardBossAI();

	void SyncInfoToRole(Role *role, int reason);

	void OnFbFinish(bool is_pass);

	bool m_is_open;
	bool m_is_pass;
	bool m_is_finish;

	ObjID m_guard_boss_objid;

	int m_wave_index;
	int m_wave_enemy_count;
	int m_wave_enemy_max;
	time_t m_next_wave_time;

	int m_guard_boss_pos_idx;

	time_t m_last_sync_time;
	
	unsigned int m_kick_role_time;
};

#endif // __GUILD_FB_HPP__



