

#include "greatesoldierskillimpl.hpp"
#include "gamecommon.h"
#include "effect/skilleffect/effectonce.hpp"

void GreateSoldierSkill600::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAOEAttackMsg(chara, target, pos);

	int fight_type = EffectBase::FIGHT_TYPE_NORMAL;
	static ObjID target_list[64];
	int count = GetAOESkillTarget(chara, level, target, pos, target_list, sizeof(target_list) / sizeof(target_list[0]));
	if (count > this->GetAttackRangeEnemyNum(level))
	{
		count = this->GetAttackRangeEnemyNum(level);
	}

	Scene *scene = chara->GetScene();
	if (NULL == scene)
	{
		return;
	}

	for (int i = 0; i < count; ++i)
	{
		Character *target_cha = (Character*)scene->GetObj(target_list[i]);
		if (NULL == target_cha)
		{
			continue;
		}

		const bool is_baoji = IsBaoji(chara, target);
		if (!is_baoji && IsShanbi(chara, target))
		{
			return;
		}

		int injure = CalcInjureAndType(chara, target, level, fight_type, is_baoji);

		// 增强伤害：对方玩家生命上限的%A
		if (target->GetObjType() == Obj::OBJ_TYPE_ROLE)
		{
			int add_hurt_per = static_cast<int>(GetParamA(level) * SKILL_ATTR_PER);
			injure += static_cast<int>(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * add_hurt_per);
		}

		EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);
		target->AddEffect(effect);
	}
}

void GreateSoldierSkill601::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAOEAttackMsg(chara, target, pos);

	int max_injure = 0;
	{
		int fight_type = EffectBase::FIGHT_TYPE_NORMAL;
		static ObjID target_list[64];
		int count = GetAOESkillTarget(chara, level, target, pos, target_list, sizeof(target_list) / sizeof(target_list[0]));
		if (count > this->GetAttackRangeEnemyNum(level))
		{
			count = this->GetAttackRangeEnemyNum(level);
		}

		Scene *scene = chara->GetScene();
		if(NULL == scene)
		{
			return;
		}

		for (int i = 0; i < count; ++i)
		{
			Character *target_cha = (Character*)scene->GetObj(target_list[i]);
			if (NULL == target_cha)
			{
				continue;
			}

			const bool is_baoji = IsBaoji(chara, target_cha);
			if (!is_baoji && IsShanbi(chara, target_cha))
			{
				continue;
			}

			int injure = CalcInjureAndType(chara, target_cha, level, fight_type, is_baoji);
			// 增强伤害：对方玩家生命上限的%A
			if (target->GetObjType() == Obj::OBJ_TYPE_ROLE)
			{
				int add_hurt_per = static_cast<int>(GetParamA(level) * SKILL_ATTR_PER);
				injure += static_cast<int>(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * add_hurt_per);
			}

			EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);
			target_cha->AddEffect(effect);

			if (max_injure < injure)
			{
				max_injure = injure;
			}
		}
	}

	// 回血
	if (max_injure > 0)
	{
		EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, max_injure, EffectBase::FIGHT_TYPE_NORMAL);
		chara->AddEffect(effect);
	}
}

void GreateSoldierSkill602::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	SendAOEAttackMsg(chara, target, pos);

	int fight_type = EffectBase::FIGHT_TYPE_NORMAL;
	static ObjID target_list[64];
	int count = GetAOESkillTarget(chara, level, target, pos, target_list, sizeof(target_list) / sizeof(target_list[0]));
	if (count > this->GetAttackRangeEnemyNum(level))
	{
		count = this->GetAttackRangeEnemyNum(level);
	}

	Scene *scene = chara->GetScene();
	if (NULL == scene)
	{
		return;
	}

	for (int i = 0; i < count; ++i)
	{
		Character *target_cha = (Character*)scene->GetObj(target_list[i]);
		if (NULL == target_cha)
		{
			continue;
		}

		const bool is_baoji = true;
		int injure = CalcInjureAndType(chara, target_cha, level, fight_type, is_baoji);
		// 增强伤害：对方玩家生命上限的%A
		if (target->GetObjType() == Obj::OBJ_TYPE_ROLE)
		{
			int add_hurt_per = static_cast<int>(GetParamA(level) * SKILL_ATTR_PER);
			injure += static_cast<int>(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * add_hurt_per);
		}

		EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);
		target_cha->AddEffect(effect);
	}
}