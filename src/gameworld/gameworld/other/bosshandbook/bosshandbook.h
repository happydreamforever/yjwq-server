#ifndef __BOSS_HANDBOOK_H__
#define __BOSS_HANDBOOK_H__

#include "obj/character/attribute.hpp"
#include "servercommon/struct/bosshandbookparam.hpp"

class Role;

class BossHandBook
{
public:
	BossHandBook();
	~BossHandBook();

	void SetRole(Role *role) { m_role = role; }
	void InitParam(const BossHandBookParam &param);
	void GetInitParam(BossHandBookParam *param);

	void SendBossHandBookAllInfo();
	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	bool LevelUp(int card_idx);

private:
	void SendBossHandBookCardInfo(int card_idx);

	//bool IsLevelup(int card_idx);

	Role *m_role;
	BossHandBookParam m_param;
	CharIntAttrs m_attrs_add;												// 各属性加成数值
};

#endif  // __BOSS_HANDBOOK_H__

