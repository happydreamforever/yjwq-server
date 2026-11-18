#ifndef _IMP_GUARD_HPP_
#define _IMP_GUARD_HPP_

#include "item/itemgriddata.h"
#include "obj/character/attribute.hpp"
#include "servercommon/struct/impguardparam.hpp"

class Role;

// 小恶魔 小天使
class ImpGuard
{
public:
	ImpGuard();
	~ImpGuard();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const ImpGuardParam &impguard_param);
	void GetOtherInitParam(ImpGuardParam *param);

	void Update( unsigned int now_second);
	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);
	void OnRoleLogin();
	void OnAttackCalcHurt(ObjID attacker, int &delta_hp);

	void OnImpGuardOperaReq(int opera_type, int param1, int param2);
	int PutOn(const ItemDataWrapper &item_wrapper);						// 穿戴
	int RenewImpGuardPutOn(int imp_type);								// 为穿上的续费
	int RenewImpGuardKnapsack(int index);								// 为背包的续费
	int TakeOff(int imp_type, bool is_out_date = false);				// 脱卸
	void SendImpGuardAllInfo(int out_date_imp = 0,int pack_index = 0);	// 发送信息

	int GetAddPerExp();
	unsigned int GetUseImpGuardLetfTime(int imp_type);

private:

	Role *m_role;
	CharIntAttrs m_attrs_add;
	ImpGuardParam m_param;

	ItemGridData m_grid_angel_data;	// 小天使装备格信息
	ItemGridData m_grid_devil_data;	// 小恶魔装备格信息
};

#endif//_IMP_GUARD_HPP_