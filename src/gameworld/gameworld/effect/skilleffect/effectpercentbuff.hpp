#ifndef __EFFECTPERCENTBUFF_HPP__
#define __EFFECTPERCENTBUFF_HPP__

#include <stdlib.h>
#include "effect/effectbase.hpp"
#include "obj/character/attribute.hpp"

// 修改属性百分比,只对role有效
class EffectPercentBuff : public EffectBase
{
public:
	EffectPercentBuff();
	EffectPercentBuff(ObjID deliverer, UInt16 skill, int effect_time, char product_level, char product_method = EffectBase::PRODUCT_METHOD_SKILL);
	virtual ~EffectPercentBuff();

	virtual char GetEffectType() { return EFFECT_TYPE_ATTR_PER; }
	virtual int GetLeftTimeMS() { return m_effect_time; }
	virtual bool IsPositiveEffect() const;
	virtual void GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX]);
	virtual bool Update(unsigned long interval, Character *cha, bool *die);
	virtual void ReEffect(Character *cha, bool *die);
	virtual char GetRecalcReasonOnAddOrDel() { return CharIntAttrs::RECALC_REASON_EFFECT_BUFF; }

	void ReCalcPercent(CharIntAttrs &base_add);
	void AddAttrEffect(char attr_type, short percent);

	virtual void Effect(Character *cha, bool *die);

	void *operator new(size_t c);
	void operator delete(void *m);

	virtual bool Serialize(TLVSerializer &s) const;
	virtual bool Unserialize(TLVUnserializer &s);

protected:

	void Attach(Character *cha);

	bool m_is_effect;
	int m_effect_time;												// 作用时间
	bool m_has_time_limit;											// 是否有时间限制
	static const unsigned int MAX_ATTR_COUNT = 3;

	int m_count;													// 作用属性数量
	CharIntAttrs::AttrPair m_pair_list[MAX_ATTR_COUNT];				// 属性百分比数值列表
};

#endif


