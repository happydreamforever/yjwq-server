#ifndef __EFFECTSHENBING_HPP__
#define __EFFECTSHENBING_HPP__

#include <stdlib.h>
#include "effect/effectbase.hpp"
#include "obj/character/attribute.hpp"

// 神兵
class EffectShenbing : public EffectBase
{
public:
	EffectShenbing();
	EffectShenbing(ObjID deliverer, UInt16 skill, int effect_time, char product_level, char product_method = EffectBase::PRODUCT_METHOD_SKILL);
	virtual ~EffectShenbing();

	virtual char GetEffectType() { return EFFECT_TYPE_SHENBING; }
	virtual void Effect(Character *cha, bool *die);
	virtual void ReEffect(Character *cha, bool *die);
	virtual bool Update(unsigned long interval, Character *cha, bool *die);
	virtual void ClearEffect(Character *cha);

	virtual int GetLeftTimeMS() { return m_effect_time; }

	virtual void Merge(EffectBase *new_effect, Character *cha);

	virtual bool IsPositiveEffect() const;

	void AddMaxHPEffect(int maxhp);
	void AddGongJiEffect(int gongji);
	void AddFangYuEffect(int fangyu);
	void AddMingZhongEffect(int mingzhong);
	void AddShanBiEffect(int shanbi);
	void AddBaojiEffect(int baoji);
	void AddJianRenEffect(int jianren);

	virtual void GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX]);

	void *operator new(size_t c);
	void operator delete(void *m);

	virtual bool Serialize(TLVSerializer &s) const;
	virtual bool Unserialize(TLVUnserializer &s);

protected:
	void Attach(Character *cha, bool is_attach);

	int m_effect_time;												// 作用时间

	int m_maxhp;
	int m_gongji;
	int m_fangyu;
	int m_mingzhong;
	int m_shanbi;
	int m_baoji;
	int m_jianren;
};

#endif


