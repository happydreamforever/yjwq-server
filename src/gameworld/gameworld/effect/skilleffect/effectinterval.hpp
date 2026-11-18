#ifndef __EFFICTINTERVAL_HPP__
#define __EFFICTINTERVAL_HPP__

#include <stdlib.h>
#include "effect/effectbase.hpp"

class Character;
class Scene;

// 定时修改HP
class EffectInterval : public EffectBase
{
public:
	EffectInterval();
	EffectInterval(ObjID deliverer, UInt16 skill, unsigned char buff_type, char product_level, char product_method = EffectBase::PRODUCT_METHOD_SKILL);
	virtual ~EffectInterval();

	void SetParam(int interval, int count, Attribute delta_hp, int deliver_roleid = 0);
	int GetRemainDropBlood() { return m_count * m_merge_layer * m_delta_hp; }

	virtual char GetEffectType() { return EFFECT_TYPE_INTERVAL_HP; }

	virtual void Effect(Character *cha, bool *die) {}
	virtual void ReEffect(Character *cha, bool *die) {}
	virtual bool Update(unsigned long interval, Character *cha, bool *die);

	virtual unsigned char GetBuffType() const { return m_buff_type; }
	virtual int GetLeftTimeMS() { return m_count * m_interval; }
	virtual void GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX]);

	virtual void Merge(EffectBase *new_effect, Character *cha);

	virtual bool IsPositiveEffect() const { return m_delta_hp > 0; }

	virtual void SetAddPercent(int add_percent) { m_add_percent = add_percent; }

	void *operator new(size_t c);
	void operator delete(void *m);

	virtual bool Serialize(TLVSerializer &s) const;
	virtual bool Unserialize(TLVUnserializer &s);

protected:
	int			m_interval_time;					// 在两跳之间经过的时间

	unsigned char m_buff_type;

	Attribute	m_delta_hp;
	int			m_interval;							// 单位：毫秒
	int			m_count;							// 次数
	int			m_deliver_roleid;

	int			m_add_percent;						// 百分比
};

#endif

