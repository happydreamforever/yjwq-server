#ifndef __COMMONSKILL_HPP__
#define __COMMONSKILL_HPP__

#include "skill/skillbase.hpp"

#define ROLE_NORMAL_SKILL_CLASS(SKILL_ID) \
class NormalSkill##SKILL_ID : public SkillBase\
{\
public:\
	NormalSkill##SKILL_ID() : SkillBase(SKILL_TYPE_ACTIVE, true, true) { m_fight_status_policy = FIGHT_STATUS_POLICY_PERFORM; }\
	virtual ~NormalSkill##SKILL_ID() {}\
	virtual bool LoadConfig(const char *dir, std::string *err) { return true; };\
	virtual void Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param = 0) const;\
	virtual const char* GetSkillName() { return "s"#SKILL_ID; }\
};

ROLE_NORMAL_SKILL_CLASS(1)
ROLE_NORMAL_SKILL_CLASS(2)
ROLE_NORMAL_SKILL_CLASS(3)
ROLE_NORMAL_SKILL_CLASS(4)

class NuqiSkill : public SkillBase
{
public:
	NuqiSkill() : SkillBase(SKILL_TYPE_NUQI, false, true) {}
	virtual ~NuqiSkill() {}

	virtual bool LoadConfig(const char *dir, std::string *err) { return true; }
	virtual void Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param = 0) const;
	virtual int PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const;
	virtual const char *GetSkillName() { return "s5"; }
};

#endif

