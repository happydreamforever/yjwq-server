#ifndef __ROLE_SHOP_HPP__
#define __ROLE_SHOP_HPP__

#include "servercommon/roleshopdef.hpp"

class Role;

class RoleShop
{
public:
	RoleShop();
	~RoleShop();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, const RoleShopParam &param);
	void GetInitParam(RoleShopParam *param);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void OnRoleLevelUp(int old_level, int role_level);

	unsigned int GetChestShopNextFreeTime(int mode);
	void SetChestShopNextFreeTime(int mode ,unsigned int next_time);

	bool AddChestShopMojing(int score, const char *type);
	int GetChestShopMojing() { return m_param.chest_shop_mojing;}

	bool AddChestShopShengwang(int score, const char *type);
	int GetChestShopShengwang() { return m_param.chest_shop_shengwang;}

	bool AddChestShopGongXun(int score, const char *type);
	int GetChestShopGongXun() { return m_param.chest_shop_gongxun;}

	bool AddChestShopWeiWang(int score, const char *type);
	int GetChestShopWeiWang() { return m_param.chest_shop_weiwang;}

	bool AddChestShopTreasureCredit(int score, const char *type);
	int GetChestShopTreasureCredit() { return m_param.chest_shop_treasure_credit;}

	bool AddChestShopJingLingCredit(int score, const char *type);
	int GetChestShopJingLingCredit() { return m_param.chest_shop_jingling_credit;}

	bool AddChestShopHappyTreeGrow(int score, const char *type);
	int GetChestShopHappyTreeGrow() { return m_param.chest_shop_happytree_grow;}

	bool AddChestShopMysteriousShopCredit(int score, const char *type);
	int GetChestShopMysteriousShopCredit() { return m_param.chest_shop_mysterious_credit;}

	bool AddChestShopHunyinLingzhi(int blue_lingzhi, int purple_lingzhi, int orange_lingzhi, const char *type);
	int GetChestShopBuleLingzhi() { return m_param.chest_shop_bule_lingzhi; }
	int GetChestShopPurpleLingzhi() { return m_param.chest_shop_purple_linzhi; }
	int GetChestShopOrangeLingzhi() { return m_param.chest_shop_orange_linzhi; }

	bool AddChestShopGuanghui(int score, const char *type);
	int GetChestShopGuanghui() { return m_param.chest_shop_guanghui; }

	bool AddChestShopPreciousBossScore(int score, const char *type);
	int GetChestShopPreciousBossScore() { return m_param.chest_shop_precious_score; }

	bool IsFirstEquipBeHited() { return m_param.first_equip_is_behited != 0; }
	void SetFirstEquipBeHited() { m_param.first_equip_is_behited = 1; }

	bool IsFirstJingLingBeHited() { return m_param.first_jingling_is_behited != 0; }
	void SetFirstJingLingBeHited() { m_param.first_jingling_is_behited = 1; }

	const int GetEquipChestShopBuyTimes() { return m_param.equip_chest_shop_buy_times; }
	void AddEquipChestShopBuyTimes(const int add_times) { m_param.equip_chest_shop_buy_times += add_times; }

	const int GetJLChestShopBuyTimes() { return m_param.jl_chest_shop_buy_times; }
	void AddJLChestShopBuyTimes(const int add_times) { m_param.jl_chest_shop_buy_times += add_times; }
	bool AddChestShopDailyScore(int score, const char *type);
	int GetChestShopDailyScore() { return m_param.chest_shop_dailyscore; }
private:
	Role *m_role;

	RoleShopParam m_param;
};

#endif // __ROLE_SHOP_HPP__

