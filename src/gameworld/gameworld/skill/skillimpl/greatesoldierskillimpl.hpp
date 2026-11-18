//-------------------------------------------------------------------------------------------

// 名将主动技能

//-------------------------------------------------------------------------------------------

#ifndef __GREATE_SOLDIER_SKILL_IMPL_HPP__
#define __GREATE_SOLDIER_SKILL_IMPL_HPP__

#include "skill/skillbase.hpp"

// 名将普攻
class GreateSoldierSkill600 : public SkillBase
{
public:
	GreateSoldierSkill600() : SkillBase(SKILL_TYPE_ACTIVE, true, true) {}
	virtual ~GreateSoldierSkill600() {}

	virtual bool LoadConfig(const char *dir, std::string *err) { return true; }
	virtual void Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param = 0) const;
	virtual const char * GetSkillName() { return "s600"; }
};

// 名将群攻1，100%回血
class GreateSoldierSkill601 : public SkillBase
{
public:
	GreateSoldierSkill601() : SkillBase(SKILL_TYPE_ACTIVE, false, false) {}
	virtual ~GreateSoldierSkill601() {}

	virtual bool LoadConfig(const char *dir, std::string *err) { return true; }
	virtual void Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param = 0) const;
	virtual const char * GetSkillName() { return "s601"; }
};

// 名将群攻2,100%暴击
class GreateSoldierSkill602 : public SkillBase
{
public:
	GreateSoldierSkill602() : SkillBase(SKILL_TYPE_ACTIVE, false, false) {}
	virtual ~GreateSoldierSkill602() {}

	virtual bool LoadConfig(const char *dir, std::string *err) { return true; }
	virtual void Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param = 0) const;
	virtual const char * GetSkillName() { return "s602"; }
};

#endif // __GREATE_SOLDIER_SKILL_IMPL_HPP__