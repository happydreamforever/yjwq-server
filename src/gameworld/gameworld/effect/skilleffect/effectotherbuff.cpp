#include "effectotherbuff.hpp"
#include "obj/character/character.h"
#include "obj/character/role.h"

EffectOtherBuff::EffectOtherBuff() 
	: m_is_effect(false), m_effect_time(0), m_interval(0), m_param1(0), m_param2(0)
{
	m_merge_rule = MERGE_RULE_NOMERGE_1;
}

EffectOtherBuff::EffectOtherBuff(ObjID deliverer, UInt16 product_id, int effect_time, char product_level, char product_method) 
	: EffectBase(deliverer, product_id, product_method, product_level), m_is_effect(false),
	m_effect_time(effect_time), m_interval(0),m_param1(0), m_param2(0)
{
	m_merge_rule = MERGE_RULE_NOMERGE_1;
}

EffectOtherBuff::~EffectOtherBuff()
{

}

void EffectOtherBuff::Effect(Character *cha, bool *die)
{
	if (m_product_id <= PRODUCT_ID_BASE_ATTR_BEGIN && m_product_id >= PRODUCT_ID_BASE_ATTR_END)
	{
		m_is_effect = true;
	}

	if (!m_is_effect)
	{
		this->Attach(cha);
		m_is_effect = true;
	}
}

bool EffectOtherBuff::Update(unsigned long interval, Character *cha, bool *die)
{
	if (m_effect_time > 0)
	{
		m_effect_time -= (int)interval;

		m_interval += interval;
		if (m_interval > m_param1)
		{
			this->IntervalEffect(cha);
			m_interval = 0;
		}
	}

	return m_effect_time > 0;
}

// 回血回蓝
void EffectOtherBuff::IntervalEffect(Character *cha)
{
	if (NULL == cha) return;

	if (PRODUCT_ID_HP_CONTINUE == m_product_id)
	{
		Attribute hp = Attribute(m_param2);
		cha->ChangeHp(&hp, true);
	}
	else if (PRODUCT_ID_MP_CONTINUE == m_product_id)
	{
		Attribute mp = Attribute(m_param2);
		cha->ChangeMp(&mp, true);
	}
}

void EffectOtherBuff::Attach(Character *cha)
{
	if(NULL != cha && Obj::OBJ_TYPE_ROLE == cha->GetObjType() && m_product_id > PRODUCT_ID_BASE_ATTR_BEGIN && m_product_id < PRODUCT_ID_BASE_ATTR_END)
	{
		Role *role = (Role *)cha;
		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EFFECT_BUFF);
	}
}

//计算基础属性
void EffectOtherBuff::ReCalcBaseAttr(CharIntAttrs &base_add)
{
	if (m_product_id > PRODUCT_ID_BASE_ATTR_BEGIN && m_product_id < PRODUCT_ID_BASE_ATTR_END)
	{
		if (CharIntAttrs::IsRoleBaseAttr(m_param1) && m_param2 != 0)
		{
			base_add.m_attrs[m_param1] += m_param2;
		}
	}

	m_is_effect = true;
}

void EffectOtherBuff::GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX])
{
	param[0] = m_effect_time; 
	param[1] = m_interval;
	param[2] = m_param1;
	param[3] = m_param2;
	
	*count = 4;
}

bool EffectOtherBuff::Serialize(TLVSerializer &s) const
{
	return SerializeBase(s) && s.Push(m_effect_time) && s.Push(m_interval) &&
			s.Push(m_param1) && s.Push(m_param2);
}

bool EffectOtherBuff::Unserialize(TLVUnserializer &s)
{
	bool succ = UnserializeBase(s) && s.Pop(&m_effect_time) && s.Pop(&m_interval) &&
			s.Pop(&m_param1) && s.Pop(&m_param2);

	return succ;
}

void EffectOtherBuff::ReEffect(Character *cha, bool *die)
{
	m_is_effect = true;
}

