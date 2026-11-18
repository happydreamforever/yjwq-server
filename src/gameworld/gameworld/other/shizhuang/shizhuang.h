#ifndef __SHIZHUANG_H__
#define __SHIZHUANG_H__

#include "obj/character/attribute.hpp"
#include "servercommon/struct/shizhuangparam.hpp"
#include "servercommon/struct/shizhuangextendparam.hpp"

class Role;
struct RoleAppearance;

enum SHIZHUANG_CHECK_ACTIVE_TYPE
{
	SHIZHUANG_CHECK_ACTIVE_TYPE_ALL,
	SHIZHUANG_CHECK_ACTIVE_TYPE_EQUIP,
	SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ,
	SHIZHUANG_CHECK_ACTIVE_TYPE_1V1,
};

class Shizhuang
{
public:
	Shizhuang();
	~Shizhuang();

	void SetRole(Role *role) { m_role = role; }
	void InitParam(Role *role, const ShizhuangParam &param);
	void GetInitParam(ShizhuangParam *param);
	void InitParam2(Role *role, const ShizhuangExtendParam &param);
	void GetInitParam2(ShizhuangExtendParam *param);
	void OnWeekChange();
	void OnLogin() { this->CheckActiveByCondition(); }
	void Update(unsigned int now_second);

	void SendInfo();
	void GetRoleAppearance(RoleAppearance *appearance);
	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	void OnUpGrade(int part_type, int index);
	bool OnUse(int part, int index);
	void UnUse(int part, int index);

	bool IsActive(int part, int index);
	bool OnActive(int part, int index, bool is_notify = true);
	bool UnActive(int part, int index);
	void CheckActiveByCondition(int check_active_type = SHIZHUANG_CHECK_ACTIVE_TYPE_ALL);

	int	GetHasActiveShizhuang(int part);

private:
	Role *m_role;
	ShizhuangParam m_param;
	ShizhuangExtendParam m_extend_param;

	CharIntAttrs m_attrs_add;												// 各属性加成数值
};

#endif

