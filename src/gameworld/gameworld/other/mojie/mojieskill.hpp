#ifndef __MOJIE_SKILL_HPP__
#define __MOJIE_SKILL_HPP__

#include "mojieskillconfig.hpp"

class EffectBase;
class Character;
class Role;

// 这个系统和类MojieManager没有任何关系
// 和MojieSkillImpl也没有任何关系
class MojieSkill
{
public:
	MojieSkill();
	~MojieSkill();

	void SetRole(Role *role) { m_role = role; }

	void CheckActiveSkill(int pata_layer);

	void Update(unsigned int now_sec, unsigned int interval);

	void OnHurtOther(Character *target, int &injure);

	void OnHurtBoss(Character *target, int &injure);
	void OnAttackCalcHurt(ObjID attacker, int &delta_hp, int fight_type);

	void CheckAddDecControlBuffTimeBuff(EffectBase *effect);
	void CheckDecControlBuffTime(EffectBase *effect);

	void GmResetActiveFlag(int skill_id);

private:
	bool CanPerfromSkill(unsigned int now_sec, int skill_id);
	bool IsActiveSkill(int skill_id);

	Role *m_role;

	unsigned int m_next_perfrom_skill_time[MojieSkillConfig::MOJIE_SKILL_COUNT];
	unsigned int m_next_update_time;
};

#endif // __MOJIE_SKILL_HPP__
