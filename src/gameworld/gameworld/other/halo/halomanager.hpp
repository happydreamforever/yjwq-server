#ifndef __HALO_MANAGER_HPP__
#define __HALO_MANAGER_HPP__

#include "servercommon/halodef.hpp"
#include "obj/character/attribute.hpp"

class Character;
class Role;

class HaloManager
{
public:
	HaloManager();
	~HaloManager();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, const HaloParam &halo_param);
	void GetOtherInitParam(HaloParam *param);
	void GetRoleAppearance(RoleAppearance *appearance);

	void OnLogin() {}
	void OnRoleLevelChange(int level);

	void Update(time_t now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void OnHurtOther(int &injure, int &passive_flag);
	void OnHaloSkillEffect(time_t now_sec);

	int GetHaloAppeID();	

	bool ActiveImage(int imageid, bool recalc = true);
	bool ActiveSpecialImage(int imageid, bool is_notify = true);
	bool UnActiveSpecialImage(int imageid);

	bool UseImage(int imageid);
	bool UnUseImage(int imageid);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	HaloParam * GetHaloParam();

	void SendHaloInfo();

	void PrintHalo(const char *reason, int param1 = 0, int param2 = 0, int param3 = 0, int param4 = 0, int param5 = 0);

	void OnCompleteTask(TaskID task_id);
	void OnRoleUpLevel(int level);

	bool OnUseShuxingdan(int slot_idx, int use_count);

	bool OnUseChengzhangdan(int use_count);

	int RefreshHaloMinEquipLevel();

	int GetHaloEquipSkillLevel(){return m_halo_param.equip_skill_level;}

private:
	const static int SPECIAL_IMG_START_ID = 1000;							// 特殊形象开始ID

	Role *m_role;

	HaloParam m_halo_param;

	CharIntAttrs m_attrs_add;												// 各属性加成数值

	int m_other_capability;
	int m_last_add_fangyu;
};

#endif // __HALO_MANAGER_HPP__


