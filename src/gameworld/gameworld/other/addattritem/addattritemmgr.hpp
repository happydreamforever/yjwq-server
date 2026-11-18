#ifndef __ADD_ATTR_ITEM_MGR_HPP__
#define __ADD_ATTR_ITEM_MGR_HPP__

#include "servercommon/addattritemdef.hpp"
#include "obj/character/attribute.hpp"

class Role;

class AddAttrItemMgr
{
public:
	AddAttrItemMgr();
	~AddAttrItemMgr() = default;

	void Init(Role *role, const AddAttrItemParam &param);
	void GetInitParam(AddAttrItemParam *param);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	bool OnUseItem(ItemID item_id, int num = 1);

private:
	Role *m_role;
	CharIntAttrs m_attrs_add;												// 各属性加成数值

	AddAttrItemParam m_param;
};

#endif //__ADD_ATTR_ITEM_MGR_HPP__