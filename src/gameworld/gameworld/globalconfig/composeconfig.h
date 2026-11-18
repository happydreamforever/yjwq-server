#ifndef COMPOSECONFIG_H
#define COMPOSECONFIG_H

#include <map>
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"
#include "item/itembase.h"

class TiXmlElement;

static const int MAX_COMPOSE_STUFF_TYPE = 4;						// 合成材料种类限制

struct ProductConfig
{
	ProductConfig() : m_product_seq(0), m_product_id(0), m_coin(0), m_nv_wa_shi(0)
	{
		memset(m_stuff_id_list, 0, sizeof(m_stuff_id_list));
		memset(m_stuff_count_list, 0, sizeof(m_stuff_count_list));
	}

	int m_product_seq;
	ItemID m_product_id;											// 产物ID
	int m_coin;														// 消耗铜钱
	int m_nv_wa_shi;												// 女娲石
	ItemID m_stuff_id_list[MAX_COMPOSE_STUFF_TYPE];					// 材料
	int m_stuff_count_list[MAX_COMPOSE_STUFF_TYPE];					// 数量
	int visible_open_day;											// 开服多少天可见
};

class ComposeConfig : public ConfigBase
{
public:
	ComposeConfig();
	~ComposeConfig();

	bool Init(const std::string &configname, std::string *err);
	const ProductConfig * GetProductCfg(int produect_seq) const;

private:
	int InitProductCfg(TiXmlElement *RootElement);
	std::map<int, ProductConfig> m_product_map;
};


#endif
