#ifndef __ADD_ATTR_ITEM_CONFIG_HPP__
#define __ADD_ATTR_ITEM_CONFIG_HPP__

#include "servercommon/configbase.h"
#include "servercommon/serverdef.h"
#include <vector>

class TiXmlElement;

struct AddAttrItemAttrCfg
{
	AddAttrItemAttrCfg() : index(0), item_id(0), gongji(0), fangyu(0), maxhp(0), mingzhong(0), shanbi(0), baoji(0), jianren(0) {}

	int index;
	ItemID item_id;

	int gongji;													
	int fangyu;													
	int maxhp;													
	int mingzhong;												
	int shanbi;													
	int baoji;													
	int jianren;	
};

class AddAttrItemConfig : public ConfigBase
{
public:
	AddAttrItemConfig();
	~AddAttrItemConfig();

	bool Init(std::string path, std::string *err);

	int GetAttrCfgCount() { return static_cast<int>(m_add_attr_item_cfg_vec.size()); }
	const AddAttrItemAttrCfg * GetAttrCfgByItemId(ItemID item_id);
	const AddAttrItemAttrCfg * GetAttrCfgByIndex(int index);

private:
	int InitAttrCfg(TiXmlElement *RootElement);

	std::vector<AddAttrItemAttrCfg> m_add_attr_item_cfg_vec;
};


#endif //__ADD_ATTR_ITEM_CONFIG_HPP__