#include "effectpercentbuff.hpp"
#include "obj/character/character.h"
#include "obj/character/role.h"

EffectPercentBuff::EffectPercentBuff() 
	: m_is_effect(false), m_effect_time(0), m_count(0)
{
	m_has_time_limit = m_effect_time > 0;
	m_merge_rule = MERGE_RULE_MERGE;
}

EffectPercentBuff::EffectPercentBuff(ObjID deliverer, UInt16 skill, int effect_time, char product_level, char product_method) 
	: EffectBase(deliverer, skill, product_method, product_level), m_is_effect(false),
	m_effect_time(effect_time), m_count(0)
{
	m_has_time_limit = effect_time > 0;
	m_merge_rule = MERGE_RULE_MERGE;
}

EffectPercentBuff::~EffectPercentBuff()
{

}

void EffectPercentBuff::Effect(Character *cha, bool *die)
{
	if (!m_is_effect)
	{
		this->Attach(cha);
		m_is_effect = true;
	}
}

bool EffectPercentBuff::Update(unsigned long interval, Character *cha, bool *die)
{
	if (!m_has_time_limit)
	{
		return true;
	}

	m_effect_time -= (int)interval;
	if (m_effect_time > 0)
	{
		return true;
	}

	return false;
}

void EffectPercentBuff::ReEffect(Character *cha, bool *die)
{
	m_is_effect = true;
}

bool EffectPercentBuff::IsPositiveEffect() const
{
	for (int i = 0; i < m_count; ++i)
	{
		if (m_pair_list[i].attr_value < 0) return false;
	}

	return true;
}

void EffectPercentBuff::AddAttrEffect(char attr_type, short percent)
{
	if (!CharIntAttrs::IsRoleBaseAttr(attr_type))
	{
		return;
	}

	if (m_count >= static_cast<int>(sizeof(m_pair_list) / sizeof(m_pair_list[0])))
	{
		return;
	}

	m_pair_list[m_count].attr_type = attr_type;
	m_pair_list[m_count].attr_value = percent;

	++m_count;
}

void EffectPercentBuff::Attach(Character *cha)
{
	if(NULL != cha && Obj::OBJ_TYPE_ROLE == cha->GetObjType())
	{
		Role *role = (Role *)cha;
		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EFFECT_BUFF);
	}
}

void EffectPercentBuff::GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX])
{
	UNSTD_STATIC_CHECK(EFFECT_INFO_PARAM_MAX >= 10);
	UNSTD_STATIC_CHECK(sizeof(m_pair_list) / sizeof(m_pair_list[0]) >= MAX_ATTR_COUNT);

	param[0] = m_effect_time; 
	param[1] = m_pair_list[0].attr_type;
	param[2] = m_pair_list[0].attr_value;
	param[3] = m_pair_list[1].attr_type;
	param[4] = m_pair_list[1].attr_value;
	param[5] = m_pair_list[2].attr_type;
	param[6] = m_pair_list[2].attr_value;
	
	*count = 7;
}

bool EffectPercentBuff::Serialize(TLVSerializer &s) const
{
	UNSTD_STATIC_CHECK(sizeof(m_pair_list) / sizeof(m_pair_list[0]) >= MAX_ATTR_COUNT);

	return SerializeBase(s) && s.Push(m_effect_time) && s.Push(m_count) &&
			s.Push(m_pair_list[0].attr_type) && s.Push(m_pair_list[0].attr_value) &&
			s.Push(m_pair_list[1].attr_type) && s.Push(m_pair_list[1].attr_value) &&
			s.Push(m_pair_list[2].attr_type) && s.Push(m_pair_list[2].attr_value);
}

bool EffectPercentBuff::Unserialize(TLVUnserializer &s)
{
	bool succ = UnserializeBase(s) && s.Pop(&m_effect_time) && s.Pop(&m_count) &&
			s.Pop(&m_pair_list[0].attr_type) && s.Pop(&m_pair_list[0].attr_value) &&
			s.Pop(&m_pair_list[1].attr_type) && s.Pop(&m_pair_list[1].attr_value) &&
			s.Pop(&m_pair_list[2].attr_type) && s.Pop(&m_pair_list[2].attr_value);

	m_has_time_limit = m_effect_time > 0;

	return succ;
}

void EffectPercentBuff::ReCalcPercent(CharIntAttrs &base_add)
{
	for (int i = 0; i < m_count; ++i)
 	{
 		if (0 != m_pair_list[i].attr_value)
 		{
 			Attribute base_attr_type = m_pair_list[i].attr_type;
			if (CharIntAttrs::IsRoleBaseAttr(base_attr_type))
 			{
 				base_add.m_percent_attrs[base_attr_type] += m_pair_list[i].attr_value * 0.01f;
 			}
 		}
 	}

	m_is_effect = true;
}
