#pragma once
#ifndef __XIANZUNKA_HPP__
#define __XIANZUNKA_HPP__
#include "servercommon/struct/xianzunkadef.hpp"

class Role;

class XianZunKa
{
public:
	XianZunKa();
	~XianZunKa();

	void SetRole(Role *role) { m_role = role; }
	void InitParam(Role *role, const XianZunKaParam &param);
	void GetInitParam(XianZunKaParam *param);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	bool OnUseXianZunKa(int card_type);
	void OnBuyXianZunKa(int card_type);
	void OnFetchDailyReward(int card_type);
	void OnActiveXianZunKa(int card_type);

	const int GetAddExpPer();
	const int GetAddEquipStrengthSuccRate();
	const int GetAddMountGradeAttrsPer();
	const int GetAddWingGradeAttrsPer();

	void SendAllInfo();

private:

	Role *m_role;
	XianZunKaParam m_param;
};

#endif