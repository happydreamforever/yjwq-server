#ifndef __UPGRADE_CARD_BUY_HPP__
#define __UPGRADE_CARD_BUY_HPP__

#include "servercommon/greatesoldierdef.hpp"
#include "engineadapter.h"
#include "obj/character/attribute.hpp"
#include "servercommon/struct/upgradecardparam.hpp"
#include <map>

#define UPGRADE_CARD_BUY(role) role->GetUpgradeCardBuy()

// 设置、判断、清除标记位，bit取值范围：[0, 64)
#define SET_BIT(flag, bit) ((flag) |= (UInt64)1 << (bit))
#define IS_BIT_SET(flag, bit) (((flag) & ((UInt64)1 << (bit))) != 0)
#define CLEAR_BIT(flag, bit) ((flag) &= ~((UInt64)1 << (bit)))

class Role;

class UpgradeCardBuy
{
public:
	UpgradeCardBuy() : m_role(nullptr) {}
	~UpgradeCardBuy() {}

	void SetRole(Role *role) { m_role = role; }

	void InitParam(const UpgradeCardBuyParam &param) { m_param = param; }
	void GetInitParam(UpgradeCardBuyParam *param) { *param = m_param; }

	void OnRoleLogin();
	void OnDayChange(UInt32 old_dayid, UInt32 now_dayid);

	void SendUpgradeCardBuyInfo(int activity_id);

	void OnUpgradeCardBuyReq(int activity_id, ItemID item_id);

private:

	void SendAllInfo();

	void UpdateTodayGrade();

	int GetGrade(int activity_id);

	static int GetIndexByActiityID(int activity_id);

private:

	Role *m_role;

	UpgradeCardBuyParam m_param;

	static std::map<int, int> m_activity_bitflag_related_map;
};

#endif // __UPGRADE_CARD_BUY_HPP__