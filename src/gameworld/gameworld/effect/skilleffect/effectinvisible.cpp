#include "effectinvisible.hpp"
#include "obj/character/character.h"
#include "protocal/msgfight.h"

EffectInvisible::EffectInvisible() : m_effect_time(0)
{

}

EffectInvisible::EffectInvisible(ObjID deliverer, UInt16 skill, int effect_time, int buff_type, char product_level, char product_method)
	: EffectBase(deliverer, skill, product_method, product_level),
	m_effect_time(effect_time), m_buff_type(buff_type)
{
	m_merge_rule = EffectBase::MERGE_RULE_NOMERGE_1;
}

EffectInvisible::~EffectInvisible()
{

}

bool EffectInvisible::Update(unsigned long interval, Character *cha, bool *die)
{
	m_effect_time -= (int)interval;
	if (m_effect_time < 0)
	{
		static Protocol::SCInvisibleView cmd;
		cmd.obj_id = cha->GetId();
		cmd.is_invisible = INVISIBLE_SATTUS_CAN_SEE;
		cha->GetScene()->GetZoneMatrix()->NotifyAreaMsg(cha->GetObserHandle(), (void*)&cmd, sizeof(cmd));
		return false;
	}

	return true;
}

void EffectInvisible::GetEffectParam(short *count, int param[EFFECT_INFO_PARAM_MAX])
{
	UNSTD_STATIC_CHECK(EFFECT_INFO_PARAM_MAX >= 1);

	param[0] = m_effect_time;

	*count = 1;
}

bool EffectInvisible::Serialize(TLVSerializer &s) const
{
	return SerializeBase(s) && s.Push(m_effect_time) && s.Push(m_buff_type);
}

bool EffectInvisible::Unserialize(TLVUnserializer &s)
{
	return UnserializeBase(s) && s.Pop(&m_effect_time) && s.Pop(&m_buff_type);
}
