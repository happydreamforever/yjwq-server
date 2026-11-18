#ifndef __QINGYUAN_GLOBAL_HPP__
#define __QINGYUAN_GLOBAL_HPP__

#include "obj/character/attribute.hpp"
#include "global/globalrole/globalrole.hpp"

class Role;

class QingyuanGlobal : public IGlobalRoleItem
{
public:
	QingyuanGlobal(GlobalRole *g_role);
	~QingyuanGlobal();

	virtual void Init(const QingyuanGlobalParam &attr_data);
	virtual void GetAttr(QingyuanGlobalParam &attr_data);

	void Update(unsigned int now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void OnRoleLogin(Role *role);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc, Role *role);
	void GetTotalAttr(CharIntAttrs &tmp_attr, bool is_self);

	void SetLoverId(int lover_id, bool is_calc = true);
	int GetLoverId();

	void QingyuanEquipOperate(Role *role, int operate_type, int param_1, int param_2, int param_3);

	void SendQingyuanGlobalInfo(Role *role, bool is_self);
	bool AddMarryLevelExp(Role *role, int exp);
	int PutOnQingyuanEquip(Role *role, const ItemDataWrapper &item_wrapper);

	int GetMarryLevel() { return m_param.marry_level; }
	void SetIsAllTaskComplete(short is_all_task_complete);
	short GetIsAllTaskComplete() { return m_param.is_all_task_complete; }

	int GetSatisfyMagicalPreciousEquipCount(int order, int color);

	void SendCoupleHaloInfo(Role *role);
	int GetCoupleHaloTypeLevel(int halo_type);
	int GetCoupleHaloTypeExp(int halo_type);
	int GetMaxActiveHaloType();

	int GetCoupleHaloType() { return m_param.equiped_couple_halo_type; }
	void SetCoupleHaloType(int halo_type) { m_param.equiped_couple_halo_type = halo_type; }

	bool CoupleHaloAddExp(int halo_type, int add_exp);

	int GetAnswerRankRewardTimes() { return m_param.hunyan_answer_question_rank_reward_times; };
	void AddAnswerRankRewardTimes() { ++m_param.hunyan_answer_question_rank_reward_times; }

	void SetQingyuanTimeLimitGiftNoticeFlag(short openserver_day, short buy_seq);
	bool GetTimeLimitGiftNeedNotice(int *openserver_day, int *buy_seq);

private:

	int TakeOffQingyuanEquip(Role *role, int equip_index);
	int GetEquipIndexByType(int equip_type);
	void ActiveQingyuanSuitSlot(Role *role, int type, int slot, int knapack_index);
	bool CheckSuitCondition(Role *role, int type, int slot);

	CharIntAttrs m_attrs_add;
	QingyuanGlobalParam m_param;
};


#endif // __QINGYUAN_GLOBAL_HPP__
