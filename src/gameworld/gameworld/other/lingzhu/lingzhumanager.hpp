#ifndef __LINGZHU_MANAGER_HPP__
#define __LINGZHU_MANAGER_HPP__

#include "servercommon/struct/lingzhuparam.hpp"
#include "obj/character/attribute.hpp"

class Character;
class Role;

class LingZhuManager
{
public:
	LingZhuManager();
	~LingZhuManager();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const LingZhuParam &lingzhu_param);
	void GetOtherInitParam(LingZhuParam *param);

	void OnRoleLogin();
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void Update(time_t now_second);

	void OnRoleLevelChange(int level);
	void OnHurtOther(Character *target, int skill_id, int &injure, int target_index, int &passive_flag);
	void OnCompleteTask(TaskID task_id);
	void OnRoleUpLevel(int level);

	void GetRoleAppearance(RoleAppearance *appearance);
	int GetLingZhuAppeID();
	int GetLingZhuEquipSkillLevel() { return m_lingzhu_param.equip_skill_level; }

	int RefreshLingZhuMinEquipLevel();
	void CheckActive();

	bool ActiveImage(int imageid, bool recalc = true);
	bool UseImage(int imageid);
	bool UnUseImage(int imageid);

	bool ActiveSpecialImage(int imageid, bool is_notify = true);
	bool UnActiveSpecialImage(int imageid);

	bool OnUseShuxingdan(int slot_idx, int use_count);

	void SendLingZhuInfo();
	void PrintLingZhu(const char *reason, int param1 = 0, int param2 = 0, int param3 = 0, int param4 = 0, int param5 = 0);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	LingZhuParam * GetLingZhuParam();

private:
	const static int SPECIAL_IMG_START_ID = 1000;							// 特殊形象开始ID

	Role *m_role;
	
	LingZhuParam m_lingzhu_param;
	
	CharIntAttrs m_attrs_add;												// 各属性加成数值

	int m_other_capability;

};

#endif // __LINGZHU_MANAGER_HPP__


