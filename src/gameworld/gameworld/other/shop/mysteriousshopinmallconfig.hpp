#ifndef __MYSTRIOUS_SHOP_IN_MALL_CONFIG_HPP__
#define __MYSTRIOUS_SHOP_IN_MALL_CONFIG_HPP__

#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"
#include "servercommon/mysteriousshopdef.hpp"
#include <vector>

class TiXmlElement;
class Role;

static const int MAX_REFRESH_COUNT = 5;

struct MysteriousShopInMallOtherCfg
{
	MysteriousShopInMallOtherCfg() : item_count(0), consume_diamond(0)
	{
		memset(refresh_time, 0, sizeof(refresh_time));
	}

	int item_count;
	int consume_diamond;
	unsigned int refresh_time[MAX_REFRESH_COUNT];
};

struct MysteriousShopItem
{
	MysteriousShopItem() : seq(0), price(0), buy_limit(0), refresh_weight(0), dicount(0), level(0), is_broadcast(false), can_broadcast(true)
	{}

	int seq;
	int price;
	int buy_limit;
	int refresh_weight;
	int dicount;
	int level;

	bool is_broadcast;
	bool can_broadcast;

	ItemConfigData item;
};

struct MysteriousShopItemConfig
{
	MysteriousShopItemConfig()
	{}

	std::vector<MysteriousShopItem> mysterious_shop_item_vec;
};

class MysteriousShopInMallConfig : public ConfigBase
{
public:
	MysteriousShopInMallConfig();
	~MysteriousShopInMallConfig();

	bool Init(const std::string &configname, std::string *err);
	const MysteriousShopInMallOtherCfg * GetMysteriousShopInMallOtherCfg(){ return &m_other_cfg; }
	const MysteriousShopItem * GetMysteriousShopItemCfg(int seq);

	void GetRandSeqList(Role *role, int seq_list[], int count);

private:
	int InitOtherConfig(TiXmlElement *RootElement);
	int InitMysteriousShopItemConfig(TiXmlElement *RootElement);

	MysteriousShopInMallOtherCfg m_other_cfg;
	MysteriousShopItemConfig m_mysterious_shop_item_cfg;
};

#endif // __MYSTRIOUS_SHOP_IN_MALL_CONFIG_HPP__

