#include "xiannvskillimpl.hpp"
#include "obj/character/character.h"
#include "obj/character/monster.h"
#include "effect/effectbase.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "effect/skilleffect/effectmovespeed.hpp"
#include "effect/skilleffect/effecthurtinc.hpp"
#include "effect/skilleffect/effecthurtdec.hpp"
#include "scene/scene.h"
#include "scene/speciallogic/speciallogic.hpp"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void XiannvSkill80::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara)
	{
		return;
	}

	SendAttackMsg(chara, target);

	// 伤害减少
	int durations = this->GetParamB(level);
	int dec_hurt_per = this->GetParamA(level);

	EffectDecHurt *dec_hurt_effect = new EffectDecHurt(chara->GetId(), m_skill_id, durations, level);
	dec_hurt_effect->SetDecPercent(dec_hurt_per, dec_hurt_per);
	dec_hurt_effect->SetClientEffectType(EffectBase::ECT_SKILL_XIANNV_DEC_HURT);
	chara->AddEffect(dec_hurt_effect);

	chara->CheckQTEEffect(target);	
}

void XiannvSkill81::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAttackMsg(chara, target);

	// 对三名玩家 造成 x% * 攻击
	int hurt_ratio = this->GetParamA(level);
	int range = this->GetParamB(level);
	int fight_type = EffectBase::FIGHT_TYPE_NORMAL;
	Scene *cur_scene = chara->GetScene();

	int injure = static_cast<int>(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * ROLE_ATTR_PER * hurt_ratio);
	if (injure > 0)
	{
		const int MAX_HURT_COUNT = 3;
		ObjID obj_id_list[MAX_HURT_COUNT] = { 0 };

		int obj_count = SkillBase::GetTargetByArea(chara, target, range, obj_id_list, MAX_HURT_COUNT);

		for (int i = 0; i < obj_count && i < MAX_HURT_COUNT; ++i)
		{
			Obj *temp_obj = cur_scene->GetObj(obj_id_list[i]);
			if (nullptr != temp_obj && Obj::IsCharactor(temp_obj->GetObjType()))
			{
				Character *target_chara = (Character *)temp_obj;

				EffectOnce *effect_once = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);
				target_chara->AddEffect(effect_once);

				this->HurtTrigger(chara, target_chara, injure, fight_type, i);
			}
		}
	}

	chara->CheckQTEEffect(target);	
}

void XiannvSkill82::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAttackMsg(chara, target);

	// 沉默
	int durations = this->GetParamB(level);

	EffectSpecialState *effect_special = new EffectSpecialState(chara->GetId(), m_skill_id, durations, EBT_CHENMO, level);
	effect_special->SetSave(false);
	effect_special->SetClearOnDie(true);
	effect_special->SetClientEffectType(EffectBase::ECT_SKILL_XIANNV_CHENMO);
	target->AddEffect(effect_special);

	chara->CheckQTEEffect(target);
}

void XiannvSkill83::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAttackMsg(chara, target);

	//禁疗
	int durations = this->GetParamB(level);

	EffectSpecialState *effect_special = new EffectSpecialState(chara->GetId(), m_skill_id, durations, EBT_FORBID_RECOVERY, level);
	effect_special->SetSave(false);
	effect_special->SetClearOnDie(true);
	effect_special->SetClientEffectType(EffectBase::ECT_SKILL_XIANNV_FORBID_RECOVER);
	target->AddEffect(effect_special);

	chara->CheckQTEEffect(target);	
}

void XiannvSkill84::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAttackMsg(chara, target);

	// 定身
	int durations = this->GetParamB(level);

	EffectSpecialState *effect_special = new EffectSpecialState(chara->GetId(), m_skill_id, durations, EBT_DINGSHEN, level);
	effect_special->SetSave(false);
	effect_special->SetClearOnDie(true);
	effect_special->SetClientEffectType(EffectBase::ECT_SKILL_XIANNV_DINGSHEN);
	target->AddEffect(effect_special);

	chara->CheckQTEEffect(target);
}

void XiannvSkill85::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAttackMsg(chara, target);

	//眩晕
	int durations = this->GetParamB(level);

	EffectSpecialState *effect_special = new EffectSpecialState(chara->GetId(), m_skill_id, durations, EBT_XUANYUN, level);
	effect_special->SetSave(false);
	effect_special->SetClearOnDie(true);
	effect_special->SetClientEffectType(EffectBase::ECT_SKILL_XUANYUN);
	target->AddEffect(effect_special);

	chara->CheckQTEEffect(target);
}

void XiannvSkill86::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara)
	{
		return;
	}

	SendAttackMsg(chara, target);

	// 净化
	chara->ClearAllDeBuffEffect();

	int durations = this->GetParamB(level);

	EffectSpecialState *purge_effect = new EffectSpecialState(chara->GetId(), m_skill_id, durations, EBT_SUPER_MIANYI, level);
	purge_effect->SetSave(false);
	purge_effect->SetClearOnDie(true);
	purge_effect->SetClientEffectType(EffectBase::ECT_SKILL_XIANNV_PURGE);
	chara->AddEffect(purge_effect);

	chara->CheckQTEEffect(target);	
}


