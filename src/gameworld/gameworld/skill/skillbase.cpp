#include <cmath>
#include "skillbase.hpp"
#include "skillpool.hpp"
#include "obj/character/character.h"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "scene/scene.h"
#include "scene/map.h"
#include "protocal/msgfight.h"
#include "effect/skilleffect/effectonce.hpp"
#include "scene/speciallogic/speciallogic.hpp"
#include "engineadapter.h"
#include "gamecommon.h"
#include "servercommon/struct/xunzhangparam.hpp"
#include "equipment/equipmentmanager.h"
#include "other/jingling/jinglingmanager.h"
#include "other/capability/capability.hpp"
#include "other/rolegoal/rolegoal.hpp"
#include "other/xunzhang/xunzhangmanager.hpp"
#include "other/shenbing/shenbingmanager.hpp"
#include "other/chinesezodiac/chinesezodiac.hpp"
#include "other/footprint/footprint.hpp"
#include "other/cloak/cloakmanager.hpp"
#include "other/shenshou/shenshou.hpp"
#include "other/molong/molong.h"
#include "effect/skilleffect/effectotherbuff.hpp"
#include "other/talent/talent.hpp"
#include "other/tianshenhuti/tianshenhuti.hpp"

SkillBase::SkillBase(SkillType type, bool is_attack_character, bool is_target_enemy)
	: m_skill_type(type), m_skill_id(0), m_max_level(0), m_attack_dis(0), m_skill_range_type(0), m_is_attack_character(is_attack_character), m_attack_enemy(is_target_enemy),
	m_cost_mp(0), m_prof_limit(0), m_is_repel(false), m_reading_s(0), m_continue_perform_s(0), m_trigger_qte(0), m_valid_in_save_area(0), m_fight_status_policy(0),
	m_tips_way(TIPS_WAY_NONE), m_check_shanbi(1)
{
	memset(m_attack_range_list, 0, sizeof(m_attack_range_list));
	memset(m_attack_range2_list, 0, sizeof(m_attack_range2_list));
	memset(m_attack_range_enemy_num_list, 0, sizeof(m_attack_range_enemy_num_list));

	memset(m_cooldown_time_list, 0, sizeof(m_cooldown_time_list));

	memset(m_hurt_percent_list, 0, sizeof(m_hurt_percent_list));
	memset(m_fix_hurt_list, 0, sizeof(m_fix_hurt_list));

	memset(m_param_a, 0, sizeof(m_param_a));
	memset(m_param_b, 0, sizeof(m_param_b));
	memset(m_param_c, 0, sizeof(m_param_c));
	memset(m_param_d, 0, sizeof(m_param_d));
	memset(m_param_e, 0, sizeof(m_param_e));
	memset(m_param_f, 0, sizeof(m_param_f));
	memset(m_param_g, 0, sizeof(m_param_g));

	memset(m_zhenqi_cost_list, 0, sizeof(m_zhenqi_cost_list));
	memset(m_item_cost_id_list, 0, sizeof(m_item_cost_id_list));
	memset(m_item_cost_list, 0, sizeof(m_item_cost_list));
	memset(m_coin_cost_list, 0, sizeof(m_coin_cost_list));
	memset(m_capability_list, 0, sizeof(m_capability_list));

	memset(m_calc_hurt_by_hp_per, 0, sizeof(m_calc_hurt_by_hp_per));
	memset(m_effect_to_other_target, 0, sizeof(m_effect_to_other_target));

	memset(m_prob, 0, sizeof(m_prob));

	memset(m_learn_level_limit, 0, sizeof(m_learn_level_limit));
}

SkillBase::~SkillBase()
{

}


bool SkillBase::CheckTarget(Character *chara, Character *target) const
{
	if (!m_is_attack_character) return true;

	if (target->IsAlive())
	{
		return m_attack_enemy ^ (!chara->IsEnemy(target));
	}

	return false;
}

// 通知客户端发生普通攻击
void SkillBase::SendAttackMsg(Character *chara, Character *target, bool is_force_broadcast) const
{
	if (NULL == chara || NULL == target)
	{
		return;
	}

	if (is_force_broadcast || Obj::OBJ_TYPE_ROLE == chara->GetObjType())
	{
		Protocol::SCPerformSkill ps;
		ps.character = chara->GetId();
		ps.skill = m_skill_id;
		ps.target = target->GetId();
		ps.skill_data = chara->GetSkillManager()->GetNextSkillData();
		
		if (is_force_broadcast)
		{
			if (NULL != chara->GetScene()) chara->GetScene()->GetZoneMatrix()->NotifyAreaMsg(chara->GetObserHandle(), &ps, sizeof(Protocol::SCPerformSkill));
		}
		else if (Obj::OBJ_TYPE_ROLE == chara->GetObjType())
		{
			Role *role = (Role *)chara;
			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&ps, sizeof(Protocol::SCPerformSkill));
		}
	}
}

void SkillBase::SendAOEAttackMsgHelper(Character *chara, ObjID target_id, UInt16 skill_id, const Posi &pos, short aoe_reason)
{
	if (NULL == chara) return;

	Protocol::SCPerformAOESkill psaoe;
	psaoe.character = chara->GetId();
	psaoe.skill = skill_id;
	psaoe.pos_x = pos.x;
	psaoe.pos_y = pos.y;
	psaoe.aoe_reason = aoe_reason;
	psaoe.target = target_id;
	psaoe.skill_data = chara->GetSkillManager()->GetNextSkillData();
	if (NULL != chara->GetScene()) chara->GetScene()->GetZoneMatrix()->NotifyAreaMsg(chara->GetObserHandle(), &psaoe, sizeof(Protocol::SCPerformAOESkill));
}

void SkillBase::SendAOEAttackMsgHelper(Scene *scene, ObjID deliver_id, ObjID target_id, UInt32 obser_handle, UInt16 skill_id, const Posi &pos, short aoe_reason)
{
	if (NULL == scene) return;

	Protocol::SCPerformAOESkill psaoe;
	psaoe.character = deliver_id;
	psaoe.skill = skill_id;
	psaoe.pos_x = pos.x;
	psaoe.pos_y = pos.y;
	psaoe.aoe_reason = aoe_reason;
	psaoe.target = target_id;
	psaoe.skill_data = 0;

	scene->GetZoneMatrix()->NotifyAreaMsg(obser_handle, &psaoe, sizeof(Protocol::SCPerformAOESkill));
}

// 发送AOE群攻消息
void SkillBase::SendAOEAttackMsg(Character *chara, Character *target, const Posi &pos, short aoe_reason) const
{
	if (NULL == chara) return;

	Protocol::SCPerformAOESkill psaoe;
	psaoe.character = chara->GetId();
	psaoe.skill = m_skill_id;
	psaoe.pos_x = pos.x;
	psaoe.pos_y = pos.y;
	psaoe.aoe_reason = aoe_reason;
	psaoe.target = INVALID_OBJ_ID;
	if (NULL != target)
	{
		psaoe.target = target->GetId();
	}
	psaoe.skill_data = chara->GetSkillManager()->GetNextSkillData();
	if (NULL != chara->GetScene()) chara->GetScene()->GetZoneMatrix()->NotifyAreaMsg(chara->GetObserHandle(), &psaoe, sizeof(Protocol::SCPerformAOESkill));
}

// 发送技能段（怪物技能使用）
void SkillBase::SendSkillPhase(Character *cha, UInt16 skill_id, int skill_phase) const
{
	Protocol::SCSkillPhase sp;
	sp.character = cha->GetId();
	sp.skill = skill_id;
	sp.phase = skill_phase;
	
	if (NULL != cha->GetScene()) cha->GetScene()->GetZoneMatrix()->NotifyAreaMsg(cha->GetObserHandle(), &sp, sizeof(Protocol::SCSkillPhase));
}

// 发送技能提示
void SkillBase::SendSkillTip(Character *cha) const
{
	if (NULL != cha)
	{
		Protocol::SCSkillTip sp;
		sp.character = cha->GetId();
		sp.skill = m_skill_id;

		if (NULL != cha->GetScene()) cha->GetScene()->GetZoneMatrix()->NotifyAreaMsg(cha->GetObserHandle(), &sp, sizeof(Protocol::SCSkillTip));
	}
}

// 根据范围获取场景所有目标
int SkillBase::GetSceneObjByArea(Scene *scene, const Posi &point, Axis range, ObjID *target_list, int max_num)
{
	static ObjID obj_list[256] = {0};

	int count = scene->GetZoneMatrix()->GetObjByArea(point, range, range, obj_list, 256);

	int num = 0;
	for (int i = 0; num < max_num && i < count; ++i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::IsCharactor(obj->GetObjType()))
		{
			target_list[num++] = obj_list[i];
		}
	}

	return num;
}

int SkillBase::GetTargetList(Scene *scene, Character *chara, const Posi &point, Axis range, Axis range2, ObjID *target_list, int max_num, int range_type, int effect_target_type)
{
	if (NULL == scene) return 0;

	int count = 0;

	switch (range_type)
	{
	case AOE_RANGE_TYPE_SELF_CENTERED_QUADRATE:
		if (NULL != chara)
		{
			count = SkillBase::GetTargetByQuadrate(scene, chara->GetPos(), range, target_list, max_num);
		}
		break;
	case AOE_RANGE_TYPE_SELF_CENTERED_CIRCLE:
		if (NULL != chara)
		{
			count = SkillBase::GetTargetByCircle(scene, chara->GetPos(), range, target_list, max_num);
		}
		break;
	case AOE_RANGE_TYPE_TARGET_CENTERED_CIRCLE:
		count = SkillBase::GetTargetByCircle(scene, point, range, target_list, max_num);
		break;
	case AOE_RANGE_TYPE_SELF_BEGINNING_RECT:
		if (NULL != chara)
		{
			count = SkillBase::GetTargetByRect(scene, chara->GetPos(), point, range, range2, target_list, max_num);
		}
		break;
	case AOE_RANGE_TYPE_SELF_BEGINNING_SECTOR:
		if (NULL != chara)
		{
			count = SkillBase::GetTargetBySector(scene, chara->GetPos(), point, range, range2, target_list, max_num);
		}
		break;

	default:
		count = SkillBase::GetTargetByQuadrate(scene, point, range, target_list, max_num);
		break;
	}

	for (int i = count - 1; i >= 0 && i < max_num && count > 0; i--)
	{
		Obj *obj = scene->GetObj(target_list[i]);
		if (NULL == obj)
		{
			target_list[i] = target_list[--count];
			continue;
		}

		if (SKILL_ATTACH_EFFECT_TARGET_BOSS == effect_target_type)
		{
			if (Obj::OBJ_TYPE_MONSTER != obj->GetObjType() || !((Monster *)obj)->IsBossMonster())
			{
				target_list[i] = target_list[--count];
			}
		}
		else if (SKILL_ATTACH_EFFECT_TARGET_MONSTER == effect_target_type)
		{
			if (Obj::OBJ_TYPE_MONSTER != obj->GetObjType() || ((Monster *)obj)->IsBossMonster())
			{
				target_list[i] = target_list[--count];
			}
		}
		else if (SKILL_ATTACH_EFFECT_TARGET_ALL_MONSTER == effect_target_type)
		{
			if (Obj::OBJ_TYPE_MONSTER != obj->GetObjType())
			{
				target_list[i] = target_list[--count];
			}
		}
		else if (SKILL_ATTACH_EFFECT_TARGET_ROLE_PET == effect_target_type)
		{
			if (Obj::OBJ_TYPE_ROLE != obj->GetObjType())
			{
				target_list[i] = target_list[--count];
			}
		}
		else if (SKILL_ATTACH_EFFECT_TARGET_ALL_CHARACTER == effect_target_type)
		{
			if (!Obj::IsFightCharactor(obj->GetObjType()))
			{
				target_list[i] = target_list[--count];
			}
		}
		else if (SKILL_ATTACH_EFFECT_TARGET_ENEMY == effect_target_type)
		{
			if (NULL == chara || !chara->IsEnemy(obj))
			{
				target_list[i] = target_list[--count];
			}
		}
	}

	return count;
}

// 根据范围获取目标
int SkillBase::GetTargetByArea(Character *chara, Character *target, Axis range, ObjID *target_list, int max_num, bool check_enemy)
{
	return GetTargetByArea(chara, target->GetPos(), range, target_list, max_num, check_enemy);
}

// 根据范围获取目标
int SkillBase::GetTargetByArea(Character *chara, const Posi &point, Axis range, ObjID *target_list, int max_num, bool check_enemy)
{
	if (NULL == chara) return 0;

	Scene *scene = chara->GetScene();
	int count = GetTargetByQuadrate(scene, point, range, target_list, max_num);

	if (check_enemy)
	{
		for (int i = count - 1; i >= 0 && i < max_num && count > 0; i--)
		{
			Obj *obj = scene->GetObj(target_list[i]);
			if (NULL == obj || !chara->IsEnemy(obj))
			{
				target_list[i] = target_list[--count];
			}
		}
	}

	return count;
}

// 根据范围获取友方目标
int SkillBase::GetFriendByArea(Character *chara, const Posi &point, Axis range, ObjID *friend_list, int max_num, bool check_alive)
{
	static ObjID obj_list[256] = {0};
	Scene *scene = chara->GetScene();
	int count = scene->GetZoneMatrix()->GetObjByArea(point, range, range, obj_list, 256);

	int num = 0;
	for (int i = 0; num < max_num && i < count; ++i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::IsCharactor(obj->GetObjType()) && chara->IsFriend(obj, check_alive))
		{
			Character *target_cha = (Character *)obj;
			if (target_cha->GetEffectList()->IsInvisibleCannotHurt() || target_cha->GetEffectList()->IsInvisibleButCanHurt()) continue;

			friend_list[num++] = obj_list[i];
		}
	}

	return num;
}

struct ObjDis
{
	ObjDis() { obj_id = INVALID_OBJ_ID; dis = 0; }

	ObjID obj_id;
	short dis;
};

int SortFunc(const void *arg1, const void *arg2)
{
	ObjDis *item_1 = (ObjDis*)arg1;
	ObjDis *item_2 = (ObjDis*)arg2;

	return item_1->dis - item_2->dis;
}

// 是否暴击
bool SkillBase::IsBaoji(Character *chara, Character *target) const
{
	if (NULL == chara || NULL == target)
	{
		return false;
	}

	//暴击率=0.1+0.4*暴击/(暴击+抗暴*0.8)
	int baoji = chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI);
	int jianren = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN);
	double baoji_rate = 0;
	double add_baoji_rate = 0;

	if (Obj::OBJ_TYPE_ROLE == chara->GetObjType())
	{
		Role *role = (Role *)chara;
		role->GetTalent()->GetAddBaojiRate(&add_baoji_rate);
	}

	if (0 != baoji + jianren)
	{
		baoji_rate = (0.1 + 0.4 * baoji / (baoji + jianren * 0.8) + add_baoji_rate);
	}

	if (rand() % 100 <= (int)(baoji_rate * 100)) 
	{
		return true;
	}

	if (Obj::OBJ_TYPE_ROLE == chara->GetObjType())
	{
		Role *role = (Role *)chara;
		return role->GetJingLingMgr()->IsBaoJi();
	}

	return false;
}

// 是否闪避
bool SkillBase::IsShanbi(Character *chara, Character *target, int target_add_shanbi_percent ) const
{
	if (NULL == chara || NULL == target || SKILL_TYPE_NUQI == this->GetSkillType())
	{
		return false;
	}

	//命中率=0.7+0.3*1.6*命中/(1.6*命中+闪避)
	double mingzhong = chara->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG) * ROLE_ATTR_PER * 1.6;
	double shanbi = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI) * ROLE_ATTR_PER;
	double minzhong_rate = 1;
	double effect_add_shanbi_rate = 0;

	if (Obj::OBJ_TYPE_ROLE == target->GetObjType())
	{
		Role *role = (Role *)target;
		role->GetTalent()->GetAddShanbiRate(&effect_add_shanbi_rate);
	}

	if (0 != mingzhong + shanbi)
	{
		minzhong_rate = (0.7 + 0.3 * mingzhong / (mingzhong + shanbi) - effect_add_shanbi_rate);
	}

	if (rand() % 100 <= (int)(minzhong_rate * 100)) 
	{
		return false;
	}

	EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, 0, EffectBase::FIGHT_TYPE_SHANBI);
	target->AddEffect(effect);

	// 披风技能
	if (Obj::OBJ_TYPE_ROLE == target->GetObjType())
	{
		Role *target_role = (Role *)target;
		target_role->GetCloakManager()->CalcShanbiExtraEffect();
	}

	return true;
}

int SkillBase::GetTotalHurtPercent(Character *cha, int level) const
{
	int hurt_per = GetHurtPercent(level);

	if (cha != NULL && Obj::OBJ_TYPE_ROLE == cha->GetObjType())
	{
		Role *role = (Role*)cha;

		if (m_skill_id == 5 || 
			m_skill_id == 111 || 
			m_skill_id == 121 || 
			m_skill_id == 131 || 
			m_skill_id == 141 || 
			m_skill_id == 211 || 
			m_skill_id == 221 || 
			m_skill_id == 231 || 
			m_skill_id == 241 || 
			m_skill_id == 311 || 
			m_skill_id == 321 || 
			m_skill_id == 331 || 
			m_skill_id == 341)
		{
			// 星座秘籍加成
			hurt_per += role->GetChineseZodiac()->GetSkillXishuUp();
		}

		// 神兽加成
		if (m_skill_id == 121 || m_skill_id == 221 || m_skill_id == 321)
		{
			hurt_per += role->GetShenshou()->GetSkill10HurtPercent();
		}

		if (m_skill_id == 131 || m_skill_id == 231 || m_skill_id == 331)
		{
			hurt_per += role->GetShenshou()->GetSkill12HurtPercent();
		}
	}

	return hurt_per;
}

int SkillBase::CalcInjureAndType(Character *cha, Character *target, int level, int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	if (NULL == cha || NULL == target)
	{
		return 0;
	}
	
	fight_type = is_baoji? EffectBase::FIGHT_TYPE_BAOJI : EffectBase::FIGHT_TYPE_NORMAL;

	// 固定伤害
	if (target->IsFixHurtOnAttack()) return target->GetFixHurtOnAttack();

	double gongji = (double)cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI);
	double skill_per = (double)(this->GetTotalHurtPercent(cha, level) * SKILL_ATTR_PER);

	double pojia_per = (double)(cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_JINGZHUN) * ROLE_ATTR_PER);
	bool is_pojia = (rand() % 100 <= (int)(pojia_per * 100));
	double target_fangyu = (double)target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU);

	double baoji_per = (double)(cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_BAOJI) * ROLE_ATTR_PER);

	double pofang_per = cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_POFANG) * ROLE_ATTR_PER;
	double mianshang_per = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_MIANSHANG) * ROLE_ATTR_PER;

	if (Obj::OBJ_TYPE_ROLE == cha->GetObjType() && Obj::OBJ_TYPE_MONSTER == target->GetObjType())
	{
		Role *role = (Role*)cha;
		Monster *monster = (Monster *)target;

		double monster_capability = static_cast<double>(monster->GetCapability());
		double role_capability = static_cast<double>(role->GetCapability()->GetTotalCapability());
		if (monster_capability > 0 && role_capability > 0 && monster_capability > role_capability)
		{
			gongji = gongji * (monster_capability / role_capability);
		}
	}

	// 会心一击：必须在暴击的基础上，如果触发会心一击，则用会心一击伤害率代替暴击伤害率
	bool is_huixinyiji = false;
	Attribute huixinyiji_hurt_per = static_cast<Attribute>(cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HUIXINYIJI_HURT_PER) * ROLE_ATTR_PER);

	if (is_baoji)
	{
		Attribute huixinyiji = cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HUIXINYIJI);

		if (RandomNum(10000) < huixinyiji)
		{
			is_huixinyiji = true;
			fight_type = EffectBase::FIGHT_TYPE_HUIXINYIJI;
		}
	}

	// (攻击*技能比例+技能固定伤害)*0.9*攻击/(攻击+2*防御*if(破防,0,1))*if(暴击,暴击伤害率+1.25,1)*(1+破防比-免伤比+伤害加成-伤害减免)
	int injure = static_cast<int>((gongji * skill_per + GetFixHurt(level)) * 0.9
		* (is_pojia ? 1.0 : (std::max)(gongji / (gongji + 2.0 * target_fangyu), 0.25)) 
		* (is_baoji ? (is_huixinyiji ? huixinyiji_hurt_per + 1.5 : baoji_per + 1.25) : 1.0));

	// 女神攻击
	injure += static_cast<int>(cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FUJIA_SHANGHAI) * 0.5);

	// 伤害加成
	double total_add_hurt_per = add_hurt_percent + pofang_per;
	total_add_hurt_per += cha->GetSkillManager()->GetHurtIncPercent() * SKILL_ATTR_PER;
	total_add_hurt_per += cha->GetEffectList()->GetHurtIncPercent(target) * SKILL_ATTR_PER;
	total_add_hurt_per += cha->GetHurtIncPercent(target) * SKILL_ATTR_PER;

	// 伤害减免
	total_add_hurt_per -= mianshang_per;
	total_add_hurt_per -= target->GetSkillManager()->GetHurtDecPercent()  * SKILL_ATTR_PER;
	total_add_hurt_per -= target->GetEffectList()->GetHurtDecPercent(cha) * SKILL_ATTR_PER;
	total_add_hurt_per -= target->GetHurtDecPercent(cha) * SKILL_ATTR_PER;

	
	// 玩家打怪
	if (Obj::OBJ_TYPE_ROLE == cha->GetObjType() && Obj::OBJ_TYPE_MONSTER == target->GetObjType())
	{
		Role *role = (Role*)cha;
		Monster *monster = (Monster *)target;

		// 装备仙品属性伤害加成/减免
		total_add_hurt_per += role->GetEquipmentManager()->EquipXianPinGetValue(Equipment::E_XIANPIN_ADD_HURT_TO_MONSTER_PER) * SKILL_ATTR_PER;
		
		// 勋章伤害加成
		if (monster->IsBossMonster())
		{
			total_add_hurt_per += role->GetXunZhangManager()->XunZhangGetAttributeValue(XUNZHANG_ADD_HURT_TO_BOSS_PER) * SKILL_ATTR_PER;

			//神兵伤害加成
			total_add_hurt_per += role->GetShenBingManager()->OnHurtBoss() * SKILL_ATTR_PER;
		}
		else
		{
			total_add_hurt_per += role->GetXunZhangManager()->XunZhangGetAttributeValue(XUNZHANG_ADD_HURT_TO_MONSTER_PER) * SKILL_ATTR_PER;
		}

		// 个人目标加成
		total_add_hurt_per += role->GetRoleGoal()->GetHurtMonsterAdd() * SKILL_ATTR_PER;
	}
	// 怪打玩家
	else if (Obj::OBJ_TYPE_MONSTER == cha->GetObjType() && Obj::OBJ_TYPE_ROLE == target->GetObjType())
	{
		Role *role = (Role*)target;
		total_add_hurt_per -= role->GetEquipmentManager()->EquipXianPinGetValue(Equipment::E_XIANPIN_DEC_HURT_FROM_MONSTER_PER) * SKILL_ATTR_PER;
	}
	// 玩家打玩家
	else if (Obj::OBJ_TYPE_ROLE == cha->GetObjType() && Obj::OBJ_TYPE_ROLE == target->GetObjType())
	{
		Role *role_target = (Role*)target;
		total_add_hurt_per -= role_target->GetEquipmentManager()->EquipXianPinGetValue(Equipment::E_XIANPIN_DEC_HURT_FROM_ROLE_PER) * SKILL_ATTR_PER;

		// 足迹伤害减免
		total_add_hurt_per -= role_target->GetFootPrint()->GetHurtDecPercent() * SKILL_ATTR_PER;

		Role *role_attack = (Role*)cha;
		total_add_hurt_per += role_attack->GetEquipmentManager()->EquipXianPinGetValue(Equipment::E_XIANPIN_ADD_HURT_TO_ROLE_PER) * SKILL_ATTR_PER;

		// 披风伤害
		if (is_baoji)
		{
			injure += role_attack->GetCloakManager()->CalcBaojiExtraHurt(target);
		}

		//魔龙头衔伤害
		if (role_attack->GetMolong()->OnJudgeRankGrade(role_target))
		{
			injure = injure + (injure * role_attack->GetMolong()->GetRankValuePercent() / 100);
		}
	}

	if (Obj::OBJ_TYPE_ROLE == cha->GetObjType())
	{
		Role *role = (Role *)cha;

		//神兽
		{
			injure += static_cast<int>(role->GetShenshou()->RecalcExtraInjureById(target, injure, m_skill_id));
		}
	}

	// 在计算结果的基础上做10%的上下浮动
	double rand_per = ((rand() % 201) / 1000.0) - 0.1;

	injure = static_cast<int>(injure * (1.0 + total_add_hurt_per) * (1.0 + rand_per));

	injure += cha->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG);
	injure -= target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_CONSTANT_MIANSHANG);

	if (injure < 5)
	{
		injure = 5 + rand() % 6 ;
	}

	injure = cha->GetScene()->GetSpecialLogic()->SpecialRecalcInjure(cha, target, injure);

	float hp_fix_hurt_per = cha->GetEffectList()->GetFixHurtPercent(target);
	if (hp_fix_hurt_per > 0)
	{
		injure = static_cast<int>(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * (hp_fix_hurt_per * SKILL_ATTR_PER));
	}

	return injure;
}

// 闪避
bool SkillBase::CheckShanbi() const
{
	return 1 == m_check_shanbi;
}

int SkillBase::HurtTrigger(Character *cha, Character *target, int &injure, int fight_type, int target_index) const
{
	if (NULL == cha || NULL == target)
	{
		return 0;
	}

	return cha->OnHurtOther(target, m_skill_id, injure, fight_type, target_index);
}

// 计算AOE的攻击目标
int SkillBase::GetAOESkillTarget(Character *chara, int level, Character *target, const Posi &pos, ObjID *target_list, int max_num) const
{
	const int enemy_num = GetAttackRangeEnemyNum(level);	// 受击最大数量
	if (max_num > enemy_num) max_num = enemy_num;

	const int range = GetAttackRange(level);				// 攻击距离
	const int range2 = GetAttackRange2(level);				// 矩形高度、扇形角度

	int count = SkillBase::GetTargetList(chara->GetScene(), chara, pos, range, range2, target_list, max_num, m_skill_range_type, SKILL_ATTACH_EFFECT_TARGET_ENEMY);
	if (NULL != target && chara->IsEnemy(target))
	{
		// 第1个一定是主目标

		if (count <= 0)  // 如果一个目标都没有 攻城战会出现count = 0 的情况 
		{
			count = 1;
			target_list[0] = target->GetId();
		}
		else  // 如果有目标，替换或者换位置
		{
			for (int i = 0; i < count; ++i)
			{
				if (target->GetId() == target_list[i] || i == count - 1)
				{
					target_list[i] = target_list[0];
					target_list[0] = target->GetId();
					break;
				}
			}
		}
	}

	return count;
}

int SkillBase::PerformSpecial(Character *chara, int level, Character *target, bool is_main_target,int &fight_type, bool is_baoji, double add_hurt_percent) const
{
	return 0;
}

// 技能单体攻击
void SkillBase::PerformSingleSkill(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
{
	if (NULL == chara) return;

	SendAttackMsg(chara, target);

	if (NULL == target) return;

	int fight_type = EffectBase::FIGHT_TYPE_NORMAL;

	const bool is_baoji = IsBaoji(chara, target);
	if (!is_baoji && IsShanbi(chara, target)) return;

	int injure = PerformSpecial(chara, level, target, true, fight_type, is_baoji, 0.0);
	if (0 == injure)
	{
		injure = CalcInjureAndType(chara, target, level, fight_type, is_baoji);
	}

	// 目标伤害
	int passive_flag = this->HurtTrigger(chara, target, injure, fight_type, 0);
	EffectOnce *effect = new EffectOnce(chara->GetId(), m_skill_id, -injure, fight_type);
	effect->SetPassiveFlag(passive_flag);
	effect->SetMainTarget(true);
	target->AddEffect(effect);

	if (m_is_repel && Obj::OBJ_TYPE_ROLE != target->GetObjType() && Obj::OBJ_TYPE_ROLE_SHADOW != target->GetObjType())
	{
		Posi deltaP = chara->GetPos() - target->GetPos();
		Scalar distance = (Scalar)GetParamG(level);
		Dir dir = gamecommon::GetMoveDir(deltaP, NULL);
		if (dir != Dir_S)
		{
			Posi diff_pos((Axis)(distance * cos(dir)), (Axis)(distance * sin(dir)));
			Posi dest_pos = target->GetPos() + diff_pos;
			target->SkillResetPos(dest_pos, Character::SKILL_RESET_POS_TYPE_JITUI, m_skill_id, true, chara->GetId());
		}
	}
}

// 技能群体攻击
void SkillBase::PerformAOESkill(Character *chara, int level, Character *target, const Posi &pos, int special_param) const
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
		const bool is_baoji = IsBaoji(chara, target_cha);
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

int SkillBase::GetTargetByQuadrate(Scene *scene, const Posi &point, Axis range, ObjID *target_list, int max_num)
{
	static ObjID obj_list[256] = {0};
	int count = scene->GetZoneMatrix()->GetObjByArea(point, range, range, obj_list, sizeof(obj_list) / sizeof(obj_list[0]));

	int num = 0;
	for (int i = 0; num < max_num && i < count; ++i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::IsCharactor(obj->GetObjType()))
		{
			Character *target_cha = (Character *)obj;
			if (target_cha->GetEffectList()->IsInvisibleCannotHurt() || target_cha->GetEffectList()->IsInvisibleButCanHurt()) continue;

			if (!scene->GetMap()->SaveArea(obj->GetPos().x, obj->GetPos().y))
			{
				target_list[num++] = obj_list[i];
			}
		}
	}

	return num;
}

// 根据长宽获取矩形（有斜率）范围目标，center 为矩形的中心点
int SkillBase::GetTargetByRect(Scene *scene, const Posi &pos_self, const Posi &pos_target, Axis width, Axis height, ObjID *target_list, int max_num)
{
	int cx = pos_self.x;
	int cy = pos_self.y;

	// U = V - C
	float ux = static_cast<float>(pos_target.x - cx);
	float uy = static_cast<float>(pos_target.y - cy);
	float lenght_u = std::sqrt(ux*ux + uy*uy);
	float qx = (lenght_u == 0.0f) ? 0.0f : ((ux * width) / lenght_u);
	float qy = (lenght_u == 0.0f) ? 0.0f : ((uy * width) / lenght_u);

	// 矩形中心点
	float ctx = cx + qx;
	float cty = cy + qy;
	Posi center(static_cast<int>(ctx), static_cast<int>(cty));

	static ObjID obj_list[64] = {0};
	int count = scene->GetZoneMatrix()->GetObjByArea(center, width+height, width+height, obj_list, sizeof(obj_list) / sizeof(obj_list[0]));

	int num = 0;
	for (int i = 0; i < count && num < max_num; ++ i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::IsCharactor(obj->GetObjType()))
		{
			Character *target_cha = (Character *)obj;
			if (target_cha->GetEffectList()->IsInvisibleCannotHurt() || target_cha->GetEffectList()->IsInvisibleButCanHurt()) continue;  // 隐身
			if (scene->GetMap()->SaveArea(obj->GetPos().x, obj->GetPos().y)) continue; // 在安全区

			int px = obj->GetPos().x;
			int py = obj->GetPos().y;
			// D = P - C
			float dx = static_cast<float>(px - cx);
			float dy = static_cast<float>(py - cy);

			// sin(α) = sin(|A - B|) = |sin(A)cos(B) - cos(A)sin(B)|
			float dis_y = (lenght_u == 0.0f) ? 0.0f : (std::abs(dy * ux - dx * uy) / lenght_u);

			// T = P - Center
			float tx = px - ctx;
			float ty = py - cty;
			float dis_x = std::sqrt(tx*tx + ty*ty - dis_y*dis_y);

			// 在矩形范围
			if (dis_y <= height && dis_x <= width)
			{
				target_list[num++] = obj_list[i];
			}
		}
	}
	return num;
}

// 根据半径获取扇形范围目标
int SkillBase::GetTargetBySector(Scene *scene, const Posi &pos_self, const Posi &pos_target, Axis radius, int angle, ObjID *target_list, int max_num)
{
	static ObjID obj_list[256] = {0};
	int count = scene->GetZoneMatrix()->GetObjByArea(pos_self, radius, radius, obj_list, sizeof(obj_list) / sizeof(obj_list[0]));

	const float pi = std::acos(-1.0f);
	float square_r = static_cast<float>(radius * radius);
	float theta = ((angle / 2.0f) / 180.0f ) * pi;
	float cos_theta = std::cos(theta);
	int num = 0;
	for (int i = 0; num < max_num && i < count; ++i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::IsCharactor(obj->GetObjType()))
		{
			Character *target_cha = (Character *)obj;
			if (target_cha->GetEffectList()->IsInvisibleCannotHurt() || target_cha->GetEffectList()->IsInvisibleButCanHurt()) continue;
			if (scene->GetMap()->SaveArea(obj->GetPos().x, obj->GetPos().y)) continue;

			// D = P - C
			float dx = static_cast<float>(obj->GetPos().x - pos_self.x);
			float dy = static_cast<float>(obj->GetPos().y - pos_self.y);
			// U = V - C
			float ux = static_cast<float>(pos_target.x - pos_self.x);
			float uy = static_cast<float>(pos_target.y - pos_self.y);
			float square_len = dx*dx + dy*dy;

			// 在圆形区域内
			// |D|^2 > |U|^2
			if (square_len > square_r) continue;

			// 在扇形区域内
			float length_d = std::sqrt(square_len);
			float length_u = std::sqrt(ux*ux + uy*uy);
			float dot = (dx*ux + dy*uy);

			// D dot U > |D||U| cos(theta)
			if (dot > length_d * length_u * cos_theta)
			{
				target_list[num++] = obj_list[i];
			}
		}
	}
	return num;
}

// 根据半径获取圆形范围目标
int SkillBase::GetTargetByCircle(Scene *scene, const Posi &point, Axis radius, ObjID *target_list, int max_num)
{
	static ObjID obj_list[256] = {0};
	int count = scene->GetZoneMatrix()->GetObjByArea(point, radius, radius, obj_list, sizeof(obj_list) / sizeof(obj_list[0]));

	int num = 0;
	float square_r = static_cast<float>(radius * radius);
	for (int i = 0; num < max_num && i < count; ++i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::IsCharactor(obj->GetObjType()))
		{
			Character *target_cha = (Character *)obj;
			if (target_cha->GetEffectList()->IsInvisibleCannotHurt() || target_cha->GetEffectList()->IsInvisibleButCanHurt()) continue;
			if (scene->GetMap()->SaveArea(obj->GetPos().x, obj->GetPos().y)) continue;

			float dx = static_cast<float>(obj->GetPos().x - point.x);
			float dy = static_cast<float>(obj->GetPos().y - point.y);
			float square_len = dx*dx + dy*dy;

			// |D|^2 > |U|^2
			if (square_len > square_r) continue;

			// 在圆内区域内
			target_list[num++] = obj_list[i];
		}
	}
	return num;
}
