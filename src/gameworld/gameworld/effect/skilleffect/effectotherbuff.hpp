#ifndef __EFFECTMULTIFUNBUFF_HPP__
#define __EFFECTMULTIFUNBUFF_HPP__

#include <stdlib.h>
#include "effect/effectbase.hpp"
#include "obj/character/attribute.hpp"

class EffectOtherBuff : public EffectBase
{
public:
	EffectOtherBuff();
	EffectOtherBuff(ObjID deliverer, UInt16 product_id, int effect_time, char product_level, char product_method = EffectBase::PRODUCT_METHOD_SKILL);
	virtual ~EffectOtherBuff();

	virtual char GetEffectType() { return EFEECT_TYPE_OTHER; }
	virtual void SetLeftTimeMS(int effect_time) { if (effect_time >= 0) m_effect_time = effect_time; }
	virtual int GetLeftTimeMS() { return m_effect_time; }

	// 采集速度
	void IncGatherSpeedPer(short per) { m_param1 = per; }
	short GetIncGatherSpeedPer() { return m_param1; }

	// 对建筑物伤害
	void IncToBuildingHurtPer(short per) { m_param1 = per; }
	short GetIncToBuildingHurtPer() { return m_param1; }

	// 增加穿戴等级
	void IncPutOnLevel(short level) { m_param1 = level; }
	short GetIncPutOnLevel() { return m_param1; }

	// 经验额外加成百分比
	void IncExtraExpPer(short per) { m_param1 = per; }
	short GetIncExtraExpPer() { return m_param1; }

	// 攻击别人时提升伤害
	void IncHurtOnAtk(unsigned short per) { m_param1 = per; }
	unsigned short GetIncHurtOnAtk() { return m_param1; }

	// 设置气血间隔改变值
	void SetContinueHp(int interval, unsigned short hp) { m_param1 = interval; m_param2 = hp; }

	// 设置mp间隔改变值
	void SetContinueMp(int interval, unsigned short mp) { m_param1 = interval; m_param2 = mp; }

	// 增加人物基础属性
	void SetRoleBaseAttr(Attribute attr_type, int value) { m_param1 = attr_type; m_param2 = value; }

	// 增加人物闪避率
	void SetRoleShanbiRate(short rate) { m_param1 = rate; }
	short GetRoleShanbiRate() {	return m_param1;}

	// 增加人物暴击率
	void SetRoleBaojiRate(short rate) { m_param1 = rate; }
	short GetRoleBaojiRate() { return m_param1; }

	void IntervalEffect(Character *cha);

	virtual bool Update(unsigned long interval, Character *cha, bool *die);
	virtual void GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX]);
	void ReCalcBaseAttr(CharIntAttrs &base_add);
	virtual void ReEffect(Character *cha, bool *die);
	virtual void Effect(Character *cha, bool *die);
	virtual char GetRecalcReasonOnAddOrDel() { return CharIntAttrs::RECALC_REASON_EFFECT_BUFF; }

	void *operator new(size_t c);
	void operator delete(void *m);

	virtual bool Serialize(TLVSerializer &s) const;
	virtual bool Unserialize(TLVUnserializer &s);

protected:
	void Attach(Character *cha);

	bool m_is_effect;
	int m_effect_time;												// BUFF作用时间
	int m_interval;													// 处理回血间隔时间

	unsigned short m_param1;
	unsigned short m_param2;
};

#endif


