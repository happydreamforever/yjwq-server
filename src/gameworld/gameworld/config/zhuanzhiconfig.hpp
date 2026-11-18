#ifndef __ZHUANZHI_CONFIG_HPP__
#define __ZHUANZHI_CONFIG_HPP__

#include <map>
#include <string.h>
#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configbase.h"

class ZhuanzhiConfig : public ConfigBase
{
public:
	ZhuanzhiConfig();
	~ZhuanzhiConfig();

	bool Init(const std::string &path, std::string *err);

	bool GetChangeItemID(ItemID old_itemid, int to_prof, ItemID *new_itemid);
	ItemID GetZhuanzhiStuffID() { return m_zhuanzhi_stuff_id; }

private:
	int InitItemChangeCfg(TiXmlElement *RootElement);
	int InitOtherCfg(TiXmlElement *RootElement);

	const static int CHANGE_ITEM_CFG_MAX_COUNT = 128;

	struct ProfChangeItemCfg
	{
		ProfChangeItemCfg()
		{
			memset(item_list, 0, sizeof(item_list));
		}

		ItemID item_list[PROF_TYPE_MAX];
	};

	int m_change_item_cfgcount;
	ProfChangeItemCfg m_change_item_cfglist[CHANGE_ITEM_CFG_MAX_COUNT];
	std::map<ItemID, int> m_itemid_cfgindex_map;

	ItemID m_zhuanzhi_stuff_id;
};

#endif