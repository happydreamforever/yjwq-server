#ifndef __GREATE_SOLDIER_SKILL_H__
#define __GREATE_SOLDIER_SKILL_H__

#include "servercommon/basedef.h"

class Role;
class GreateSoldier;

class GreateSoldierSkill
{
public:
	void Init(Role *role, GreateSoldier *greate_soldier);

	void CheckActiveSkill();					// 检查激活技能

private:
	void OnChangeSpecialSkill();				// 当改变特殊技能（变身or结束变身时触发）

private:
	Role *m_role = nullptr;
	GreateSoldier *m_greate_soldier = nullptr;

	UInt32 m_special_skill_flag = 0;			// 特殊技能激活标记
	UInt32 m_old_special_skill_flag = 0;		// 旧的特殊技能激活标记
};

#endif // __GREATE_SOLDIER_SKILL_H__