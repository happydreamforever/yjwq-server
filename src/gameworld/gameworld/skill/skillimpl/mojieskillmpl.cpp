#include "mojieskillmpl.hpp"
#include "obj/character/character.h"
#include "obj/character/monster.h"
#include "effect/effectbase.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "effect/skilleffect/effectmovespeed.hpp"
#include "effect/skilleffect/effecthurtdec.hpp"
#include "effect/skilleffect/effectbianshen.hpp"
#include "gamecommon.h"
#include "scene/scene.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "protocal/msgfight.h"
#include "other/specialappearance/specialappearance.hpp"

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void MojieSkill70::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	if (Obj::OBJ_TYPE_ROLE != target->GetObjType()) return;

	SendAttackMsg(chara, target);

	// 重置目标位置
	target->SkillResetPos(chara->GetPos(),Character::SKILL_RESET_POS_TYPE_CAPTURE, m_skill_id, false, chara->GetId());

	int rand_value = rand() % 10000;
	
	if (rand_value < this->GetParamA(level))
	{
		int buff_continue_time = GetParamB(level);
		EffectSpecialState *effect_dingshen = new EffectSpecialState(chara->GetId(), m_skill_id, buff_continue_time, EBT_DINGSHEN, level, EffectBase::PRODUCT_METHOD_SKILL);
		effect_dingshen->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_1);
		effect_dingshen->SetClientEffectType(EffectBase::ECT_SKILL_DINGSHEN);
		target->AddEffect(effect_dingshen);
	}

	chara->CheckQTEEffect(target);
}

void MojieSkill71::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	if (Obj::OBJ_TYPE_ROLE != target->GetObjType()) return;

	SendAttackMsg(chara, target);

	int buff_continue_time = this->GetParamA(level);
	int buff_dec_speed_per = this->GetParamB(level);

	//目标变身
	EffectBianshen *effect_bianshen = new EffectBianshen(chara->GetId(),m_skill_id, buff_continue_time, 1, EffectBase::PRODUCT_METHOD_SKILL);
	effect_bianshen->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_1);
	effect_bianshen->SetImage(APPEARANCE_MOJIE_GUAIWU);
	effect_bianshen->SetClientEffectType(EffectBase::ECT_SKILL_BIANSHEN);
	target->AddEffect(effect_bianshen);

	// 广播形象
	static Protocol::SCBianShenView cmd;
	cmd.obj_id = target->GetId();
	cmd.bianshen_image = APPEARANCE_MOJIE_GUAIWU;
	target->GetScene()->GetZoneMatrix()->NotifyAreaMsg(target->GetObserHandle(), (void*)&cmd, sizeof(cmd));

	// 目标减速
	EffectMoveSpeed *effect_speed = new EffectMoveSpeed(chara->GetId(), m_skill_id, buff_continue_time, EBT_CHIHUAN, level, EffectBase::PRODUCT_METHOD_SKILL);
	effect_speed->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_3);
	int value = static_cast<int>(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED) * (buff_dec_speed_per * ROLE_ATTR_PER));
	effect_speed->SetMoveSpeed(-value, -buff_dec_speed_per / 100);
	target->AddEffect(effect_speed);

	chara->CheckQTEEffect(target);
}

void MojieSkill72::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAttackMsg(chara, target);

	//使用魔法护盾，减少受到的伤害
	int buff_continue_time = this->GetParamB(level);
	int buff_dec_hurt_per = this->GetParamA(level);
	
	EffectDecHurt *effect_dec_hurt = new EffectDecHurt(chara->GetId(), m_skill_id, buff_continue_time, level ,EffectBase::PRODUCT_METHOD_SKILL, EBT_MOJIESTORE);
	effect_dec_hurt->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_3);
	effect_dec_hurt->SetDecPercent(buff_dec_hurt_per);
	effect_dec_hurt->SetClientEffectType(EffectBase::ECT_SKILL_DEC_ON_HURT);
	chara->AddEffect(effect_dec_hurt);

	chara->CheckQTEEffect(target);
}

void MojieSkill73::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target || chara != target) return;
	
	if (chara->IsAlive()) return;

	SendAttackMsg(chara, target);

	if (Obj::OBJ_TYPE_ROLE != chara->GetObjType()) return;

	Role *role_chara = (Role*)chara;
	
	role_chara->ReAlive(100, 100, pos, true);

	chara->CheckQTEEffect(target);
}



