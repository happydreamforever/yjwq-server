#include "petskillmpl.hpp"
#include "obj/character/character.h"
#include "effect/effectbase.hpp"
#include "obj/character/attribute.hpp"
#include "skill/skillbase.hpp"

void PetSkill146::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	//增加气血
	if (NULL != chara)
	{
		int add_value = (GetParamA(skill_level) * chara->GetLevel()) / PRCENT_OF_PET_SKILL;
		base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += add_value;
	}
}

void PetSkill147::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	//增加攻击
	if (NULL != chara)
	{
		int add_value = (GetParamA(skill_level) * chara->GetLevel()) / PRCENT_OF_PET_SKILL;
		base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += add_value;
	}	
}

void PetSkill148::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	//增加防御
	if (NULL != chara)
	{
		int add_value = (GetParamA(skill_level) * chara->GetLevel()) / PRCENT_OF_PET_SKILL;
		base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += add_value;
	}	
}

void PetSkill149::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	//增加命中
	if (NULL != chara)
	{
		int add_value = (GetParamA(skill_level) * chara->GetLevel()) / PRCENT_OF_PET_SKILL;
		base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += add_value;
	}	
}


void PetSkill150::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	//增加闪避
	if (NULL != chara)
	{
		int add_value = (GetParamA(skill_level) * chara->GetLevel()) / PRCENT_OF_PET_SKILL;
		base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += add_value;
	}
}

