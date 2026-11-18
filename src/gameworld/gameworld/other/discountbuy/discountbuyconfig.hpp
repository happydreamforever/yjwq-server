#ifndef __DISCOUNT_BUY_CONFIG_HPP__
#define __DISCOUNT_BUY_CONFIG_HPP__

#include "servercommon/struct/discountbuyparam.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"

struct DiscountBuyPhaseConfig
{
	struct ConfigItem
	{
		ConfigItem() : phase(0), active_level(0), last_time_s(0) {}

		int phase; 
		int active_level;
		long long last_time_s;
		ItemConfigData notice_mail_item;
	};

	DiscountBuyPhaseConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[DISCOUNT_BUY_PHASE_MAX_COUNT];
};

struct DiscountBuyItemConfig
{
	const static int CONFIG_ITEM_MAX_COUNT = 512;
	UNSTD_STATIC_CHECK(CONFIG_ITEM_MAX_COUNT >= DISCOUNT_BUY_PHASE_MAX_COUNT * DISCOUNT_BUY_ITEM_PER_PHASE);

	struct ConfigItem
	{
		ConfigItem() : seq(0), phase(0), item_seq(0), price(0), buy_limit_count(0) {}

		int seq;
		int phase;
		int item_seq;
		int price;
		int buy_limit_count;
		ItemConfigData item;
	};

	DiscountBuyItemConfig() : cfg_count(0) {}

	int cfg_count;
	ConfigItem cfg_list[CONFIG_ITEM_MAX_COUNT];
};

class DiscountBuyConfig : public ConfigBase
{
public:
	DiscountBuyConfig();
	~DiscountBuyConfig();

	bool Init(std::string path, std::string *err);

	int GetPhaseCfgCount() { return m_pahse_cfg.cfg_count; }
	const DiscountBuyPhaseConfig::ConfigItem * GetPhaseCfg(int phase);
	const DiscountBuyItemConfig::ConfigItem * GetItemCfg(int seq);

private:
	int InitPhaseCfg(TiXmlElement *RootElement);
	int InitItemCfg(TiXmlElement *RootElement);

	DiscountBuyPhaseConfig m_pahse_cfg;
	DiscountBuyItemConfig m_item_cfg;
};

#endif // __DISCOUNT_BUY_CONFIG_HPP__

