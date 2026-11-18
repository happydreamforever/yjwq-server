#ifndef __XIANBAO_MANAGER_HPP__
#define __XIANBAO_MANAGER_HPP__

#include "servercommon/struct/xianbaoparam.hpp"
#include "obj/character/attribute.hpp"

class Character;
class Role;

class XianBaoManager
{
public:
	XianBaoManager();
	~XianBaoManager();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const XianBaoParam &xianbao_param);
	void GetOtherInitParam(XianBaoParam *param);

	void OnRoleLogin();
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void Update(time_t now_second);

	void OnRoleLevelChange(int level);
	void OnHurtOther(Character *target, int skill_id, int &injure, int target_index, int &passive_flag);
	void OnCompleteTask(TaskID task_id);
	void OnRoleUpLevel(int level);

	void GetRoleAppearance(RoleAppearance *appearance);
	int GetXianBaoAppeID();
	int GetXianBaoEquipSkillLevel() { return m_xianbao_param.equip_skill_level; }

	int RefreshXianBaoMinEquipLevel();
	void CheckActive();

	bool ActiveImage(int imageid, bool recalc = true);
	bool UseImage(int imageid);
	bool UnUseImage(int imageid);

	bool ActiveSpecialImage(int imageid, bool is_notify = true);
	bool UnActiveSpecialImage(int imageid);

	bool OnUseShuxingdan(int slot_idx, int use_count);

	void SendXianBaoInfo();
	void PrintXianBao(const char *reason, int param1 = 0, int param2 = 0, int param3 = 0, int param4 = 0, int param5 = 0);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	XianBaoParam * GetXianBaoParam();

private:
	const static int SPECIAL_IMG_START_ID = 1000;							// 特殊形象开始ID

	Role *m_role;
	
	XianBaoParam m_xianbao_param;
	
	CharIntAttrs m_attrs_add;												// 各属性加成数值

	int m_other_capability;

};

#endif // __XIANBAO_MANAGER_HPP__


