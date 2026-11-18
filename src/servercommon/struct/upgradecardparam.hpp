#ifndef __UPGRADE_CARD_BUY_DEF_HPP__
#define __UPGRADE_CARD_BUY_DEF_HPP__

static const int UPGRADE_CARD_BUY_MAX_SYSTEM_COUNT = 20;

struct UpgradeCardBuyParam
{
	UpgradeCardBuyParam() { this->Reset(); }

	void Reset()
	{
		upgrade_card_buy_flag = 0;
		last_reset_time = 0;
		memset(today_upgrade_system_grade, 0, sizeof(today_upgrade_system_grade));
	}

	long long upgrade_card_buy_flag;					// 直升丹购买flag
	long long last_reset_time;							// 上次更新时间

	short today_upgrade_system_grade[UPGRADE_CARD_BUY_MAX_SYSTEM_COUNT];

	UNSTD_STATIC_CHECK(UPGRADE_CARD_BUY_MAX_SYSTEM_COUNT < 64); // long long
};

using UpgradeCardBuyParamHex = char[sizeof(UpgradeCardBuyParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(UpgradeCardBuyParamHex) < 256);

#endif  // __UPGRADE_CARD_BUY_DEF_HPP__