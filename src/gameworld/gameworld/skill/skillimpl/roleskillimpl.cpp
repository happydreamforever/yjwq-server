#include "roleskillimpl.hpp"
#include "obj/character/character.h"
#include "ai/monsterai/monsteraibase.hpp"
#include "global/team/team.hpp"
#include "world.h"
#include "effect/effectbase.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectinterval.hpp"
#include "effect/skilleffect/effecthurtinc.hpp"
#include "effect/skilleffect/effecthurtdec.hpp"
#include "effect/skilleffect/effectfire.hpp"
#include "skill/skillpool.hpp"
#include "scene/scene.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "gamecommon.h"
#include "other/tianshenhuti/tianshenhuti.hpp"

// 普通单体技能
#define PERFORM_SINGLE_SKILL(SKILL_ID)\
void RoleSkill##SKILL_ID::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const\
{\
	PerformSingleSkill(chara, level, target, pos, special_param);\
}\
int RoleSkill##SKILL_ID::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const\
{\
	return 0;\
}\

// 普通AOE技能
#define PERFORM_AOE_SKILL(SKILL_ID)\
void RoleSkill##SKILL_ID::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const\
{\
	PerformAOESkill(chara, level, target, pos, special_param);\
}\
int RoleSkill##SKILL_ID::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const\
{\
	return 0;\
}\

// 特殊AOE技能
#define PERFORM_SPECIAL_AOE_SKILL(SKILL_ID)\
void RoleSkill##SKILL_ID::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const\
{\
	PerformAOESkill(chara, level, target, pos, special_param);\
}\

//////////////////////////////////////////////////////////////////////////
// 剑斗士

// 普攻
PERFORM_AOE_SKILL(111)

// 技能1，持续伤害周围敌人
void RoleSkill121::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara) return;

	SendAOEAttackMsg(chara, target, pos);

	int interval = GetParamB(level);
	if (interval <= 0) interval = 1000;

	int count = GetParamA(level) / interval;

	if (count > 0)
	{
		Attribute delta_hp = (Attribute)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (GetHurtPercent(level) * ROLE_ATTR_PER));
		delta_hp += GetFixHurt(level);
		if (delta_hp <= 0) delta_hp = 1;

		EffectFire *effect = new EffectFire(chara->GetId(), m_skill_id, level);
		effect->SetFireParam(interval, count, 0, delta_hp);
		effect->SetIntervalTime(interval);
		effect->SetRandPercent(10);
		chara->AddEffect(effect);
	}

	PerformAOESkill(chara, level, target, pos, special_param);
}

int RoleSkill121::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	return 0;
}

// 技能2，主目标持续掉血
PERFORM_SPECIAL_AOE_SKILL(131)
int RoleSkill131::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (is_main_target)
	{
		int interval = GetParamB(level);
		if (interval <= 0) interval = 1000;

		int count = GetParamA(level) / interval;
		if (count <= 0) count = 1;

		Attribute delta_hp = (Attribute)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (GetParamC(level) * ROLE_ATTR_PER));
		delta_hp = chara->GetScene()->GetSpecialLogic()->SpecialRecalcInjure(chara, target, delta_hp);
		if (delta_hp <= 0) delta_hp = 1;

		EffectInterval *effect = new EffectInterval(chara->GetId(), m_skill_id, EBT_DROP_BLOOD, level);
		effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_4);
		effect->SetParam(interval, count, -delta_hp, ((Role *)chara)->GetUID());
		effect->SetSave(false);
		effect->SetClientEffectType(EffectBase::ECT_SKILL_DROP_BLOOD);
		target->AddEffect(effect);
	}
	return 0;
}

// 技能3，对主目标伤害加深
PERFORM_SPECIAL_AOE_SKILL(141)
int RoleSkill141::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (is_main_target)
	{
		EffectDecHurt *effect = new EffectDecHurt(chara->GetId(), m_skill_id, GetParamA(level), level, EffectBase::PRODUCT_METHOD_SKILL, EBT_BE_HURT_ADD);
		effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
		effect->SetDecPercent(-GetParamB(level));
		target->AddEffect(effect);
	}
	return 0;
}

// 魔导士
// 普攻
PERFORM_AOE_SKILL(211)

// 技能1
PERFORM_AOE_SKILL(221)

// 技能2，无视主目标百分比防御
PERFORM_SPECIAL_AOE_SKILL(231)
int RoleSkill231::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (is_main_target)
	{
		Attribute target_fangyu = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU);

		Attribute temp_fangyu = (Attribute)(target_fangyu * (1.0 - GetParamA(level) * ROLE_ATTR_PER));
		if (temp_fangyu < 0) temp_fangyu = 0;
		target->SetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU, temp_fangyu);

		int injure = CalcInjureAndType(chara, target, level, fight_type, is_baoji, add_hurt_percent);

		target->SetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU, target_fangyu);
		return injure;
	}
	return 0;
}

// 技能3，对主目标额外百分比攻击的伤害
PERFORM_SPECIAL_AOE_SKILL(241)
int RoleSkill241::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (is_main_target)
	{
		int injure = CalcInjureAndType(chara, target, level, fight_type, is_baoji, add_hurt_percent);
		injure += (int)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (GetParamA(level) * ROLE_ATTR_PER));
		injure = chara->GetScene()->GetSpecialLogic()->SpecialRecalcInjure(chara, target, injure);
		return injure;
	}
	return 0;
}

// 猎魔人
// 普攻
PERFORM_AOE_SKILL(311)

// 技能1
PERFORM_AOE_SKILL(321)

// 技能2，对主目标暴击提高
void RoleSkill331::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara) return;

	SendAOEAttackMsg(chara, target, pos);

	int fight_type = EffectBase::FIGHT_TYPE_NORMAL;
	double add_hurt_percent = 0.0f;
	int add_hurt_static = 0;

	static ObjID target_list[32] = {INVALID_OBJ_ID};
	const int count = GetAOESkillTarget(chara, level, target, pos, target_list, sizeof(target_list) / sizeof(target_list[0]));
	Scene *scene = chara->GetScene();

	for (int i = 0; i < count; ++i)
	{
		Character *target_cha = (Character*)scene->GetObj(target_list[i]);
		if (NULL == target_cha) continue;

		// 暴击和闪避计算
		bool is_baoji = false;
		if (target_cha == target)
		{
			Attribute baoji = chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI);

			Attribute temp_baoji = baoji + (Attribute)(baoji * (GetParamA(level) * ROLE_ATTR_PER));
			if (temp_baoji < 0) temp_baoji = 0;
			chara->SetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI, temp_baoji);

			is_baoji = IsBaoji(chara, target_cha);

			chara->SetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI, baoji);
		}
		else
		{
			is_baoji = IsBaoji(chara, target_cha);
		}
		if (!is_baoji && IsShanbi(chara, target_cha)) continue;

		if (target_cha == target)
		{
			add_hurt_percent = 0.0f;
		}
		else if (Obj::OBJ_TYPE_ROLE == target_cha->GetObjType())
		{
			add_hurt_percent = GetParamE(level) * ROLE_ATTR_PER - 1.0;
		}
		else
		{
			add_hurt_percent = GetParamF(level) * ROLE_ATTR_PER - 1.0;
		}

		// 套装加成伤害
		if (Obj::OBJ_TYPE_ROLE == chara->GetObjType() && SkillManager::IsRoleSkill(this->GetSkillId()))
		{
			Role *role = static_cast<Role *>(chara);
			int skill_index = (this->GetSkillId() / 10) % 10;  // 第几个技能
			role->GetTianshenhuti()->GetTaozhuangInjureAdd(skill_index, &add_hurt_percent, &add_hurt_static);
		}

		// 计算伤害
		int injure = PerformSpecial(chara, level, target_cha, target_cha == target, fight_type, is_baoji, add_hurt_percent);
		if (0 == injure)
		{
			injure = CalcInjureAndType(chara, target_cha, level, fight_type, is_baoji, add_hurt_percent);
		}

		injure += add_hurt_static;

		int passive_flag = this->HurtTrigger(chara, target_cha, injure, fight_type, i);
		EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);
		effect->SetMainTarget(target_cha == target);
		effect->SetPassiveFlag(passive_flag);
		target_cha->AddEffect(effect);

		if (m_is_repel && Obj::OBJ_TYPE_ROLE != target_cha->GetObjType() && Obj::OBJ_TYPE_ROLE_SHADOW != target_cha->GetObjType())
		{
			Posi deltaP = chara->GetPos() - target_cha->GetPos();
			Scalar distance = (Scalar)GetParamG(level);
			Dir dir = gamecommon::GetMoveDir(deltaP, NULL);
			if (dir != Dir_S)
			{
				Posi diff_pos((Axis)(distance * cos(dir)), (Axis)(distance * sin(dir)));
				Posi dest_pos = target_cha->GetPos() + diff_pos;
				target_cha->SkillResetPos(dest_pos, Character::SKILL_RESET_POS_TYPE_JITUI, m_skill_id, true, chara->GetId());
			}
		}
	}
}

int RoleSkill331::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	return 0;
}

// 技能3，有概率对主目标伤害加深
PERFORM_SPECIAL_AOE_SKILL(341)
int RoleSkill341::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (is_main_target)
	{
		int percent = (int)(GetParamA(level) * ROLE_ATTR_PER * 100.0);
		if (rand() % 100 < percent)
		{
			add_hurt_percent += GetParamB(level) * ROLE_ATTR_PER;
		}
	}
	return CalcInjureAndType(chara, target, level, fight_type, is_baoji, add_hurt_percent);
}

// W2女琴
// 普攻
PERFORM_AOE_SKILL(411)

// 技能1,增加自身攻击
PERFORM_SPECIAL_AOE_SKILL(421)
int RoleSkill421::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target, int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	EffectBuff *effect_buff = new EffectBuff(chara->GetId(), m_skill_id, GetParamB(level), level);
	effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
	int value = (int)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (GetParamA(level) * ROLE_ATTR_PER));
	effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI, value, GetParamA(level));
	effect_buff->SetClientEffectType(EffectBase::ECT_SKILL_ADD_GONGJI);
	chara->AddEffect(effect_buff);

	return 0;
}

// 技能2,持续伤害周围敌人
void RoleSkill431::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara) return;

	SendAOEAttackMsg(chara, target, pos);

	int interval = GetParamB(level);
	if (interval <= 0) interval = 1000;

	int count = GetParamA(level) / interval;

	if (count > 0)
	{
		Attribute delta_hp = (Attribute)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (GetHurtPercent(level) * ROLE_ATTR_PER));
		delta_hp += GetFixHurt(level);
		if (delta_hp <= 0) delta_hp = 1;

		EffectFire *effect = new EffectFire(chara->GetId(), m_skill_id, level);
		effect->SetFireParam(interval, count, 0, delta_hp);
		effect->SetIntervalTime(interval);
		effect->SetRandPercent(10);
		chara->AddEffect(effect);
	}

	PerformAOESkill(chara, level, target, pos, special_param);
}

int RoleSkill431::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target, int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	return 0;
}

// 技能3,主目标持续掉血
PERFORM_SPECIAL_AOE_SKILL(441)
int RoleSkill441::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target, int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (is_main_target)
	{
		int interval = GetParamB(level);
		if (interval <= 0) interval = 1000;

		int count = GetParamA(level) / interval;
		if (count <= 0) count = 1;

		Attribute delta_hp = (Attribute)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (GetParamC(level) * ROLE_ATTR_PER));
		delta_hp = chara->GetScene()->GetSpecialLogic()->SpecialRecalcInjure(chara, target, delta_hp);
		if (delta_hp <= 0) delta_hp = 1;

		EffectInterval *effect = new EffectInterval(chara->GetId(), m_skill_id, EBT_DROP_BLOOD, level);
		effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_4);
		effect->SetParam(interval, count, -delta_hp, ((Role *)chara)->GetUID());
		effect->SetSave(false);
		effect->SetClientEffectType(EffectBase::ECT_SKILL_DROP_BLOOD);
		target->AddEffect(effect);
	}
	return 0;
}

//////////////////////////////////////////////////////////////////////////
void RoleSkill41::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += GetParamA(skill_level);
}

void RoleSkill42::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += GetParamA(skill_level);
}

void RoleSkill43::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += GetParamA(skill_level);
}

void RoleSkill44::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += GetParamA(skill_level);
}

void RoleSkill45::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += GetParamA(skill_level);
}

void RoleSkill46::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += GetParamA(skill_level);
}

void RoleSkill47::ReCalcAttr(Character *chara, int skill_level, CharIntAttrs &base_add) const
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += GetParamA(skill_level);
}
