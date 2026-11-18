#ifndef __CARD_H__
#define __CARD_H__

class Role;

#include "obj/character/attribute.hpp"
#include "servercommon/struct/cardparam.hpp"

class Card
{
public:
	Card();
	~Card();

	void SetRole(Role *role) { m_role = role; }
	void InitParam(const CardParam &param);
	void GetInitParam(CardParam *param);

	void SendCardAllInfo();
	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);
	bool AddCardExp(int add_exp);
	bool PutOnSlot(int card_idx, int slot_idx, short grid_index);
	bool TakeOffSlot(int card_idx, int slot_idx);

	int GetSatisfyMagicalPreciousCount(int color);

private:
	void SendLevelUpInfo();
	void SendCardSlotUpdate(int card_idx, int slot_idx, ItemID item_id);

	Role *m_role;
	CardParam m_param;
	CharIntAttrs m_attrs_add;												// 各属性加成数值
};

#endif  // __CARD_H__

