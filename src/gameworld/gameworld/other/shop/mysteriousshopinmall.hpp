#ifndef __MYSTRIOUS_SHOP_IN_MALL_HPP__
#define __MYSTRIOUS_SHOP_IN_MALL_HPP__

#include "servercommon/mysteriousshopinmalldef.hpp"
#include "other/shop/mysteriousshopinmallconfig.hpp"

class Role;

class MysteriousShopInMall
{
public:
	MysteriousShopInMall();
	~MysteriousShopInMall();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const MysteriousShopInMallParam &param);
	void GetInitParam(MysteriousShopInMallParam *param);

	void Update(unsigned int now_second);
	void OnRoleLogin();

	void MysteriousshopinmallOp(int type, int seq);

private:
	void OnBuyMoneyShopItemReq(int seq);
	void OnRefreshMoneyShopItemReq();

	void CheckRefreshTime();
	int GetIndexBySeq(int seq);
	void RefreshMoneyShopItem();
	void SendMoneyShopItemSeq();

	MysteriousShopInMallParam m_param;

	Role *m_role;
};

#endif // __MYSTRIOUS_SHOP_IN_MALL_HPP__

