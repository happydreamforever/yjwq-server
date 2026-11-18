#include "commonskill.hpp"
#include "obj/character/character.h"
#include "effect/skilleffect/effectonce.hpp"
#include "protocal/msgscene.h"
#include "scene/scene.h"
#include "obj/character/monster.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "config/logicconfigmanager.hpp"
#include "global/challengefield/challengefieldconfig.hpp"

#define PERFORM_NORMAL_SKILL(SKILL_ID)\
void NormalSkill##SKILL_ID::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const\
{\
	if (NULL == chara || NULL == target) return;\
	SendAttackMsg(chara, target);\
	const bool is_baoji = IsBaoji(chara, target);\
	if (!is_baoji && IsShanbi(chara, target)) return;\
	int fight_type = EffectBase::FIGHT_TYPE_NORMAL;\
	int injure = CalcInjureAndType(chara, target, level, fight_type, is_baoji);\
	int passive_flag = this->HurtTrigger(chara, target, injure, fight_type, 0);\
	EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);\
	effect->SetPassiveFlag(passive_flag);\
	target->AddEffect(effect);\
}\

//////////////////////////////////////////////////////////////////////////
PERFORM_NORMAL_SKILL(1)
PERFORM_NORMAL_SKILL(2)
PERFORM_NORMAL_SKILL(3)
PERFORM_NORMAL_SKILL(4)

//////////////////////////////////////////////////////////////////////////
void NuqiSkill::Perform(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	bool is_role = (Obj::OBJ_TYPE_ROLE == chara->GetObjType()) || (Obj::OBJ_TYPE_ROLE_SHADOW == chara->GetObjType());
	if (!is_role)
	{
		return;
	}

	// 特殊处理 竞技场里面 怒气技能 必须给目标 
	{
		const ChallengeFieldOtherConfig &other_cfg = LOGIC_CONFIG->GetChallengeFieldCfg().GetOtherCfg();
		Scene *scene = chara->GetScene();
		if (nullptr != scene)
		{
			if (scene->GetSceneID() == other_cfg.scene_id)
			{
				// 竞技场只有两个obj，不是自己就是敌人
				ObjID target_obj_id = INVALID_OBJ_ID;
				if (0 == chara->GetId())
				{
					target_obj_id = 1;
				}
				else if (1 == chara->GetId())
				{
					target_obj_id = 0;
				}

				Obj *target_obj = scene->GetObj(target_obj_id);
				if (nullptr != target_obj && (target_obj->GetObjType() == Obj::OBJ_TYPE_ROLE || target_obj->GetObjType() == Obj::OBJ_TYPE_ROLE_SHADOW))
				{
					target = static_cast<Character *>(target_obj);
				}
			}
		}
	}

	PerformAOESkill(chara, level, target, pos, special_param);

// 	Scene *scene = chara->GetScene();
// 	if (NULL == scene) return;
// 
// 	SendAOEAttackMsg(chara, target, pos);
// 
// 	{
// 		EffectBuff *effect_buff = new EffectBuff(chara->GetId(), m_skill_id, 5 * 1000, level);
// 		effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
// 
// 		int add_gongji = (int)(chara->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI) * GetParamA(level) / 100.0f) + 200;
// 		effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI, add_gongji, GetParamA(level));
// 
// 		chara->AddEffect(effect_buff);
// 	}
// 
// 	{
// 		EffectSpecialState *effect_nuqibaofa = new EffectSpecialState(chara->GetId(), m_skill_id, 5 * 1000, EBT_NUQI_BAOFA, level);
// 		effect_nuqibaofa->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
// 		chara->AddEffect(effect_nuqibaofa);
// 	}
// 
// 	{
// 		int range = this->GetAttackRange(level);
// 		int range2 = this->GetAttackRange2(level);
// 		int skill_target_count = GetAttackRangeEnemyNum(level);
// 
// 		static ObjID target_objid_list[32] = {INVALID_OBJ_ID};
// 		int max_target_count = sizeof(target_objid_list) / sizeof(target_objid_list[0]);
// 
// 		if (skill_target_count > max_target_count)
// 		{
// 			skill_target_count = max_target_count;
// 		}
// 
// 		int obj_count = SkillBase::GetTargetList(scene, chara, chara->GetPos(), range, range2, target_objid_list, skill_target_count, m_skill_range_type, SKILL_ATTACH_EFFECT_TARGET_ALL_MONSTER);
// 
// 		for (int i = 0; i < obj_count; ++i)
// 		{
// 			Character *tmp_target = (Character*)scene->GetObj(target_objid_list[i]);
// 			if (NULL == tmp_target || Obj::OBJ_TYPE_MONSTER != tmp_target->GetObjType()) continue;
// 
// 			Monster *tmp_monster = (Monster *)tmp_target;
// 			if (tmp_monster->IsWorldBossMonster()) continue;
// 
// 			if (!chara->IsEnemy(tmp_target)) continue;
// 
// 			int fight_type = EffectBase::FIGHT_TYPE_NORMAL;
// 			int injure = CalcInjureAndType(chara, tmp_monster, level, fight_type, IsBaoji(chara, tmp_monster));
// 
// 			if (injure <= 0) continue;
// 
// 			if (scene->InStaticScene())
// 			{
// 				const static int STATIC_SCENE_INJURE_TIMES = 20;
// 				injure *= STATIC_SCENE_INJURE_TIMES;
// 			}
// 
// 			EffectOnce *effect_first = new EffectOnce(chara->GetId(), m_skill_id, -injure, EffectBase::FIGHT_TYPE_NORMAL);
// 			tmp_target->AddEffect(effect_first);
// 		}
// 	}
}

int NuqiSkill::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	int injure = CalcInjureAndType(chara, target, level, fight_type, true, add_hurt_percent);
	if (is_main_target && NULL != target && Obj::OBJ_TYPE_ROLE == target->GetObjType())
	{
		int min_injure = (int)(chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * (GetParamA(level) * ROLE_ATTR_PER));
		if (injure < min_injure)
		{
			double rate = 0.0;

			int param_b = GetParamB(level);
			if (param_b > 0)
			{
				rate = (rand() % (2 * param_b + 1) - param_b) * ROLE_ATTR_PER;
			}

			injure = min_injure + (int)(min_injure * rate);

			if (injure <= 0)
			{
				injure = 1;
			}
		}
	}

	// 普通场景打小怪直接秒杀
	if (Scene::IsStaticScene(chara->GetScene()->GetSceneType()) && NULL != target && Obj::OBJ_TYPE_MONSTER == target->GetObjType())
	{
		Monster *monster = (Monster *)target;
		if (!monster->IsBossMonster())
		{
			injure = (std::max)(injure, target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP));
		}
	}

	return injure;
}