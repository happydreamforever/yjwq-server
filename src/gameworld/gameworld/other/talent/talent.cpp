#include "talent.hpp"
#include "talentconfig.hpp"

#include "obj/character/roleshadow.hpp"
#include "obj/character/role.h"
#include "obj/character/roleclone.hpp"
#include "servercommon/errornum.h"

#include "config/logicconfigmanager.hpp"
#include "servercommon/configcommon.h"
#include "other/capability/capability.hpp"
#include "other/mount/mountmanager.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/halo/halomanager.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "other/shengong/shengongmanager.hpp"
#include "other/footprint/footprint.hpp"
#include "other/shenyi/shenyimanager.hpp"
#include "other/mount/mountopconfig.hpp"
#include "other/wing/wingconfig.hpp"
#include "other/halo/haloconfig.hpp"
#include "other/footprint/footprintconfig.hpp"
#include "other/shengong/shengongconfig.hpp"
#include "other/fightmount/fightmountconfig.hpp"
#include "other/shenyi/shenyiconfig.hpp"
#include "other/event/eventhandler.hpp"
#include "skill/skillbase.hpp"

#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectbianshen.hpp"
#include "effect/skilleffect/effectreboundhurt.hpp"
#include "other/specialappearance/specialappearance.hpp"

#include "gameworld/item/itemextern.hpp"
#include "scene/scene.h"
#include "protocal/msgfight.h"

#include "item/knapsack.h"

#include "protocal/msgtalent.hpp"

#include "engineadapter.h"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "scene/map.h"
#include "effect/skilleffect/effecthurtdec.hpp"
#include "gamecommon.h"
#include "other/greatesoldier/greatesoldierconfig.hpp"
#include "other/greatesoldier/greatesoldier.hpp"
#include "friend/teaminfo.hpp"
#include "effect/skilleffect/effectinterval.hpp"
#include "effect/skilleffect/effectfire.hpp"
#include "effect/skilleffect/effectotherbuff.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "item/itempool.h"

Talent::Talent()
	: m_role(NULL), m_capability(0)
{
}

Talent::~Talent()
{
}

void Talent::InitParam(Role * role, const TalentParam & talent_param)
{
	m_role = role;
	m_param = talent_param;
	for (int tl_type = 0; tl_type < TALENT_TYPE_MAX; ++tl_type)
	{
		int grade = GetTalentGrade(tl_type);
		OnCheckOpenTalentGrid(tl_type, grade);
		//初始化终极技能
		const SCTalentGrid& grid_skill = m_param.skill_info_list[tl_type].grid_array[TALENT_SKILL_GRID_MAX_NUM - 1];
		if (grid_skill.skill_id > 0)
		{
			m_skill_map[grid_skill.skill_id] = SkillParam(0, grid_skill.skill_star);
		}
	}
}

void Talent::GetInitParam(TalentParam * talent_param)
{
	*talent_param = m_param;
}

void Talent::OnRoleLogin()
{
	this->SendAttentionSkillList();
}


void Talent::OndayChange(int olddayid, int nowdayid)
{
	if (nowdayid != olddayid)
	{
		m_param.free_chou_count = 0;
		this->SendTalentChoujiangPage();
	}
}

void Talent::ReCalcAttr(CharIntAttrs & base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_capability = 0;
		m_attrs_add.Reset();
		AttrConfig telent_attr_array[TALENT_TYPE_MAX];
		TelentExtendAttrMp extend_attr;
		for (int tl_type = 0; tl_type < TALENT_TYPE_MAX; ++tl_type)
		{
			std::vector<TelentExtendAttr> extend_attr_vec;
			for (int grid_id = 0; grid_id < TALENT_SKILL_GRID_MAX_NUM; grid_id++)
			{
				const SCTalentGrid& grid_skill = m_param.skill_info_list[tl_type].grid_array[grid_id];
				if (0 == grid_skill.skill_id)
				{
					continue;
				}
				const TalenSkillParamCfg* skill_cfg = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(grid_skill.skill_id, grid_skill.skill_star);
				if (NULL == skill_cfg)
				{
					continue;
				}
				m_capability += skill_cfg->capability;
				switch (skill_cfg->skill_type)
				{
				case TALENT_SKILL_TYPE_0:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += skill_cfg->value;
					telent_attr_array[tl_type].maxhp += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_1:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += skill_cfg->value;
					telent_attr_array[tl_type].gongji += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_2:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += skill_cfg->value;
					telent_attr_array[tl_type].fangyu += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_3:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += skill_cfg->value;
					telent_attr_array[tl_type].mingzhong += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_4:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += skill_cfg->value;
					telent_attr_array[tl_type].shanbi += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_5:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += skill_cfg->value;
					telent_attr_array[tl_type].baoji += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_6:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += skill_cfg->value;
					telent_attr_array[tl_type].jianren += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_7:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG] += skill_cfg->value;
					telent_attr_array[tl_type].constant_zengshang += skill_cfg->value;
				}
				break;
				case TALENT_SKILL_TYPE_8:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_MIANSHANG] += skill_cfg->value;
					telent_attr_array[tl_type].constant_mianshang += skill_cfg->value;
				}
				break;
				//case TALENT_SKILL_TYPE_9:
				//{} 废弃
				case TALENT_SKILL_TYPE_10:
				case TALENT_SKILL_TYPE_11:
				case TALENT_SKILL_TYPE_12:
				case TALENT_SKILL_TYPE_13:
				case TALENT_SKILL_TYPE_14:
				case TALENT_SKILL_TYPE_15:
				case TALENT_SKILL_TYPE_16:
				case TALENT_SKILL_TYPE_17:
				case TALENT_SKILL_TYPE_18:
				{
					extend_attr_vec.push_back(TelentExtendAttr(skill_cfg->skill_type, skill_cfg->value, skill_cfg->per));
				}
				break;
				default:
					break;
				}
			}
			extend_attr[tl_type] = extend_attr_vec;
		}

		for (TelentExtendAttrMp::iterator it = extend_attr.begin(); it != extend_attr.end(); it++)
		{
			for (std::vector<TelentExtendAttr>::iterator itt = it->second.begin(); itt != it->second.end(); itt++)
			{
				switch (itt->skill_type)
				{
				case TALENT_SKILL_TYPE_10:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].maxhp + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_11:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].gongji + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_12:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].fangyu + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_13:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].mingzhong + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_14:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].shanbi + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_15:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].baoji + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_16:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].jianren + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_17:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].constant_zengshang + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				case TALENT_SKILL_TYPE_18:
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_MIANSHANG] += itt->value + static_cast<Attribute>((telent_attr_array[it->first].constant_mianshang + itt->value) * (itt->per * SKILL_ATTR_PER));
				}
				break;
				default:
					break;
				}
			}
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_TALENT, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_TALENT, m_capability);
	base_add.Add(m_attrs_add.m_attrs);
}

void Talent::OnAttack(ObjID attacker, UInt16 skill_id, Attribute delta_hp, bool from_skill)
{
	Obj* obj = m_role->GetScene()->GetObj(attacker);
	if (NULL == obj || Obj::OBJ_TYPE_ROLE != obj->GetObjType())
	{
		return;
	}
	Role *attacker_role = (Role*)obj;

	unsigned int now_second = (unsigned int)EngineAdapter::Instance().Time();
	for (std::map<int, SkillParam>::iterator it = m_skill_map.begin(); it != m_skill_map.end(); it++)
	{
		const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(it->first, it->second.star);
		if (NULL == skill_param)
		{
			continue;
		}
		if (now_second - it->second.last_time <= (unsigned int)skill_param->cd) // CD时间未到
		{
			continue;
		}

		if (TALENT_SKILL_TYPE_19 == skill_param->skill_type)
		{
			if (RandomNum(10000) < skill_param->param1) // N% 的概率触发
			{
				it->second.last_time = now_second;

				EffectDecHurt *effect_dec_hurt = new EffectDecHurt(m_role->GetId(), it->first, skill_param->param3, it->second.star, EffectBase::PRODUCT_METHOD_SKILL, EBT_TALENT_GREATE_SOLDIER_SKILL);
				effect_dec_hurt->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_3);
				effect_dec_hurt->SetDecPercent(skill_param->param2); // 注意，这个参数最终被当做万份比来用
				effect_dec_hurt->SetClientEffectType(EffectBase::ECT_OTHER_CALL_MONSTER_DEC_HURT);
				m_role->AddEffect(effect_dec_hurt);
			}
		}
		else if (TALENT_SKILL_TYPE_21 == skill_param->skill_type)
		{
			Attribute cur_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
			Attribute max_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
			if (cur_hp < max_hp * (skill_param->param2 * SKILL_ATTR_PER) && RandomNum(10000) < skill_param->param1) // 血量低于 N %（万份比），有 M %几率触发
			{
				Posi deltaP = attacker_role->GetPos() - m_role->GetPos();
				Scalar distance = (Scalar)skill_param->param3;
				Dir dir = gamecommon::GetMoveDir(deltaP, NULL);
				if (dir == Dir_S)
				{
					continue;
				}

				Posi diff_pos((Axis)(distance * cos(dir)), (Axis)(distance * sin(dir)));
				Posi dest_pos = attacker_role->GetPos() + diff_pos;

				Map *map = m_role->GetScene()->GetMap();
				if (NULL != map)
				{
					if (map->Validate(Obj::OBJ_TYPE_ROLE, dest_pos.x, dest_pos.y))
					{
						it->second.last_time = now_second;
						attacker_role->SkillResetPos(dest_pos, Character::SKILL_RESET_POS_TYPE_CAPTURE, it->first, true);
					}
				}
			}
		}
		else if (TALENT_SKILL_TYPE_24 == skill_param->skill_type)
		{
			//受到攻击时有概率将自身变为敌方形象，反弹受到的伤害的50%，持续xx秒。Cdxx秒。 param2百分比 param3持续时间
			if (RandomNum(10000) < skill_param->param1) // N% 的概率触发
			{
				it->second.last_time = now_second;
				//目标变身
				EffectBianshen *effect_bianshen = new EffectBianshen(m_role->GetId(), it->first, skill_param->param3, 1, EffectBase::PRODUCT_METHOD_SKILL);
				effect_bianshen->SetMergeRule(EffectBase::MERGE_RULE_IGNORE);
				effect_bianshen->SetImage(APPEARANCE_ROLE);
				effect_bianshen->SetObjIdDes(attacker);
				effect_bianshen->SetClientEffectType(EffectBase::ECT_SKILL_BIANSHEN);
				m_role->AddEffect(effect_bianshen);

				// 广播形象
				static Protocol::SCBianShenView cmd;
				cmd.obj_id = m_role->GetId();
				cmd.bianshen_image = APPEARANCE_ROLE;
				cmd.obj_id_des = attacker;
				m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void*)&cmd, sizeof(cmd));

				EffectReboundHurt *effect_rebound = new EffectReboundHurt(obj->GetId(), it->first, skill_param->param3, skill_param->param2, 1, 0);
				m_role->AddEffect(effect_rebound);
			}
		}
	}
}

void Talent::OnHurtOther(Character * target, long long injure)
{
	if (NULL == target || target->GetObjType() != Obj::OBJ_TYPE_ROLE)
	{
		return;
	}
	unsigned int now_second = (unsigned int)EngineAdapter::Instance().Time();
	for (std::map<int, SkillParam>::iterator it = m_skill_map.begin(); it != m_skill_map.end(); it++)
	{
		const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(it->first, it->second.star);
		if (NULL == skill_param)
		{
			continue;
		}
		if (now_second - it->second.last_time <= (unsigned int)skill_param->cd) // CD时间未到
		{
			continue;
		}
		if (TALENT_SKILL_TYPE_20 == skill_param->skill_type) // 攻击时有xx%概率发出冲击波，对目标玩家造成混乱，类似恐惧效果，乱跑。持续xx秒。Cdxx秒
		{
			if (RandomNum(10000) < skill_param->param1) // N% 的概率触发
			{
				it->second.last_time = now_second;

				EffectSpecialState *effect = new EffectSpecialState(m_role->GetId(), it->first, skill_param->param3, EBT_TALENT_GREATE_SOLDIER_SKILL, 1);
				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_1);
				target->AddEffect(effect);
			}
		}
		else if (TALENT_SKILL_TYPE_22 == skill_param->skill_type) //攻击时有概率去掉敌方所有特效，形象变为最初始的状态，防御降低xx%。持续xx秒，cdxx秒 param1:概率 param2:百分比 param3:持续时间
		{
			if (RandomNum(10000) < skill_param->param1) // N% 的概率触发
			{
				it->second.last_time = now_second;
				target->ClearAllDeBuffEffect();
				// 减防御
				EffectBuff *effect_buff = new EffectBuff(target->GetId(), it->first, skill_param->param3, 1);
				effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				int value = (int)(target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU) * (skill_param->param2 * ROLE_ATTR_PER));
				effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU, -value, -skill_param->param2);
				effect_buff->SetClientEffectType(EffectBase::ECT_SKILL_DEC_FANGYU);
				target->AddEffect(effect_buff);

				//目标变身
				EffectBianshen *effect_bianshen = new EffectBianshen(target->GetId(), it->first, skill_param->param3, 1, EffectBase::PRODUCT_METHOD_SKILL);
				effect_bianshen->SetMergeRule(EffectBase::MERGE_RULE_IGNORE);
				effect_bianshen->SetImage(APPEARANCE_INITAL_STATUS);
				effect_bianshen->SetClientEffectType(EffectBase::ECT_SKILL_BIANSHEN);
				target->AddEffect(effect_bianshen);

				// 广播形象
				static Protocol::SCBianShenView cmd;
				cmd.obj_id = target->GetId();
				cmd.bianshen_image = APPEARANCE_INITAL_STATUS;
				target->GetScene()->GetZoneMatrix()->NotifyAreaMsg(target->GetObserHandle(), (void*)&cmd, sizeof(cmd));
			}
		}
		else if (TALENT_SKILL_TYPE_23 == skill_param->skill_type) //攻击时有30%概率把敌人打下坐骑和战斗坐骑。Cdx秒 param1:概率
		{
			if (RandomNum(10000) < skill_param->param1) // N% 的概率触发
			{
				it->second.last_time = now_second;
				Role* role = dynamic_cast<Role*>(target);
				role->GetMountManager()->GoonMount(false);
				role->GetFightMountManager()->GoonFightMount(false);
			}
		}
		else if (TALENT_SKILL_TYPE_25 == skill_param->skill_type) //攻击时有概率召唤一个分身，继承自己50%的属性，协同作战。持续xx秒。Cdxx秒。
		{
			if (RandomNum(10000) < skill_param->param1) // N% 的概率触发
			{
				it->second.last_time = now_second;
				RoleClone *role_clone = new RoleClone(ROLE_SHADOW_TYPE_CLONE_ROLE);
				role_clone->Init(m_role, static_cast<float>(skill_param->param2 * ROLE_ATTR_PER), skill_param->param3, target->GetId());
				role_clone->SetPos(m_role->GetPos());
				m_role->GetScene()->AddObj(role_clone);
			}
		}
	}
}

void Talent::OnCheckOpenTalentGrid(int tl_type, int grade)
{
	if(!TALENT_CFG().IsValidTalentType(tl_type))
	{
		return;
	}

	SCTalentSingle& single_talent = m_param.skill_info_list[tl_type];
	for (int i = 0; i < TALENT_SKILL_GRID_MAX_NUM; i++)
	{
		char is_open = single_talent.grid_array[i].is_open;
		if (1 == is_open)
		{
			continue;
		}
		const ActivateTalentGridCondCfg* activate_cfg = LOGIC_CONFIG->GetTalentConfig().GetActivateGridCondCfg(i);
		if (NULL == activate_cfg || activate_cfg->need_grade > grade)
		{
			continue;
		}
		if (-1 == activate_cfg->pre_index1 && -1 == activate_cfg->pre_index2 && -1 == activate_cfg->pre_index3)
		{
			is_open = 1;
		}
		else if (-1 != activate_cfg->pre_index1 && -1 == activate_cfg->pre_index2 && -1 == activate_cfg->pre_index3)
		{
			if (!TALENT_CFG().IsValidTalentGridIdx(activate_cfg->pre_index1) || 0 == single_talent.grid_array[activate_cfg->pre_index1].is_open)
			{
				continue;
			}
			if (activate_cfg->per_gird_quality > 0)
			{
				SCTalentGrid& talent_grid = single_talent.grid_array[activate_cfg->pre_index1];
				if (talent_grid.skill_id == 0)
				{
					continue;
				}
				const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(talent_grid.skill_id, talent_grid.skill_star);
				if (NULL == skill_param)
				{
					continue;
				}
				if (activate_cfg->per_gird_quality <= skill_param->skill_quality)
				{
					is_open = 1;
				}
			}
			else
			{
				is_open = 1;
			}
		}
		else if (-1 != activate_cfg->pre_index1 && -1 != activate_cfg->pre_index2 && -1 == activate_cfg->pre_index3)
		{
			if (!TALENT_CFG().IsValidTalentGridIdx(activate_cfg->pre_index1) || 0 == single_talent.grid_array[activate_cfg->pre_index1].is_open ||
				!TALENT_CFG().IsValidTalentGridIdx(activate_cfg->pre_index2) || 0 == single_talent.grid_array[activate_cfg->pre_index2].is_open)
			{
				continue;
			}
			if (activate_cfg->per_gird_quality > 0)
			{
				SCTalentGrid& talent_grid1 = single_talent.grid_array[activate_cfg->pre_index1];
				SCTalentGrid& talent_grid2 = single_talent.grid_array[activate_cfg->pre_index2];
				if (0 == talent_grid1.skill_id || 0 == talent_grid2.skill_id)
				{
					continue;
				}
				const TalenSkillParamCfg* skill_param1 = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(talent_grid1.skill_id, talent_grid1.skill_star);
				const TalenSkillParamCfg* skill_param2 = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(talent_grid2.skill_id, talent_grid2.skill_star);
				if (NULL == skill_param1 || NULL == skill_param2)
				{
					continue;
				}
				if (activate_cfg->per_gird_quality <= skill_param1->skill_quality && activate_cfg->per_gird_quality <= skill_param2->skill_quality)
				{
					is_open = 1;
				}
			}
			else
			{
				is_open = 1;
			}
		}
		else
		{
			if (!TALENT_CFG().IsValidTalentGridIdx(activate_cfg->pre_index1) || !TALENT_CFG().IsValidTalentGridIdx(activate_cfg->pre_index2) || !TALENT_CFG().IsValidTalentGridIdx(activate_cfg->pre_index3))
			{
				continue;
			}

			if (0 == single_talent.grid_array[activate_cfg->pre_index1].is_open || single_talent.grid_array[activate_cfg->pre_index2].is_open || single_talent.grid_array[activate_cfg->pre_index3].is_open)
			{
				if (activate_cfg->per_gird_quality > 0)
				{
					SCTalentGrid& talent_grid1 = single_talent.grid_array[activate_cfg->pre_index1];
					SCTalentGrid& talent_grid2 = single_talent.grid_array[activate_cfg->pre_index2];
					SCTalentGrid& talent_grid3 = single_talent.grid_array[activate_cfg->pre_index3];
					if (0 == talent_grid1.skill_id || 0 == talent_grid2.skill_id || 0 == talent_grid3.skill_id)
					{
						continue;
					}
					const TalenSkillParamCfg* skill_param1 = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(talent_grid1.skill_id, talent_grid1.skill_star);
					const TalenSkillParamCfg* skill_param2 = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(talent_grid2.skill_id, talent_grid2.skill_star);
					const TalenSkillParamCfg* skill_param3 = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(talent_grid3.skill_id, talent_grid3.skill_star);
					if (NULL == skill_param1 || NULL == skill_param2|| NULL == skill_param3)
					{
						continue;
					}
					if (activate_cfg->per_gird_quality <= skill_param1->skill_quality && activate_cfg->per_gird_quality <= skill_param2->skill_quality && activate_cfg->per_gird_quality <= skill_param3->skill_quality)
					{
						is_open = 1;
					}
				}
				else
				{
					is_open = 1;
				}
			}
		}
		if (is_open != single_talent.grid_array[i].is_open)
		{
			single_talent.grid_array[i].is_open = 1;
			UpdateTalentSingleGrid(tl_type, i);
		}
	}
}

void Talent::OnPutOn(int tl_type, int grid_index, int knapsack_index)
{
	if (!TALENT_CFG().IsValidTalentType(tl_type))
	{
		m_role->NoticeNum(errornum::EN_TALENT_NOT_FOUNT_TALENT);
		return;
	}
	if (!TALENT_CFG().IsValidTalentGridIdx(grid_index))
	{
		m_role->NoticeNum(errornum::EN_TALENT_TALENT_GRID_ERROR);
		return;
	}
	SCTalentGrid& grid_skill = m_param.skill_info_list[tl_type].grid_array[grid_index];
	if (0 == grid_skill.is_open)
	{
		m_role->NoticeNum(errornum::EN_TALENT_GRID_NOT_ACTIVATE);
		return;
	}
	if (0 < grid_skill.skill_id)
	{
		m_role->NoticeNum(errornum::EN_TALENT_GRID_SKILL_EXISTS);
		return;
	}
	const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(grid_skill.skill_id, grid_skill.skill_star);
	if (skill_param && skill_param->capability > 0)
	{
		m_role->NoticeNum(errornum::EN_TALENT_NEED_LEARN_JUNIOR_SKILL);
		return;
	}

	ItemGridData grid_data;
	if (!m_role->GetKnapsack()->GetItemGridData(knapsack_index, &grid_data) || grid_data.Invalid())
	{
		m_role->NoticeNum(errornum::EN_TALENT_SKILL_ITEM_NOT_ENOUTH);
		return;
	}
	int skill_id = LOGIC_CONFIG->GetTalentConfig().GetSkillByBookId(grid_data.item_id);
	skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(skill_id, 0);
	if (NULL == skill_param)
	{
		m_role->NoticeNum(errornum::EN_TALENT_NOT_SKILL_BOOK);
		return;
	}
	if (LOGIC_CONFIG->GetTalentConfig().IsFinalSkill(skill_param->skill_type))
	{
		std::pair<int, int> final_skill = LOGIC_CONFIG->GetTalentConfig().GetTalentFinalSkill(tl_type);
		if (skill_param->skill_type != final_skill.first)
		{
			m_role->NoticeNum(errornum::EN_TALENT_FINAL_SKILL_TYPE_ERROR);
			return;
		}
		if (grid_index != final_skill.second)
		{
			m_role->NoticeNum(errornum::EN_TALENT_FINAL_SKILL_GRID_ERROR);
			return;
		}
	}
	for (int i = 0; i < TALENT_SKILL_GRID_MAX_NUM; i++)
	{
		SCTalentGrid& grid_skill_t = m_param.skill_info_list[tl_type].grid_array[i];
		if (grid_skill_t.skill_id > 0)
		{
			const TalenSkillParamCfg* skill_param_t = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(grid_skill_t.skill_id, grid_skill_t.skill_star);
			if(NULL == skill_param_t)
			{
				return;
			}
			if (skill_param_t->skill_type == skill_param->skill_type)
			{
				m_role->NoticeNum(errornum::EN_TALENT_GRID_SKILL_TYPE_EXISTS);
				return;
			}
		}
	}
	if (!m_role->GetKnapsack()->ConsumeItemByIndex(knapsack_index, 1, "TalentPutOn"))
	{
		m_role->NoticeNum(errornum::EN_TALENT_SKILL_ITEM_NOT_ENOUTH);
		return;
	}
	grid_skill.skill_id = skill_id;
	grid_skill.skill_star = 0;
	UpdateTalentSingleGrid(tl_type, grid_index);
	//技能品质有更新 需要检测激活
	int grade = GetTalentGrade(tl_type);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TALENT);
	OnCheckOpenTalentGrid(tl_type, grade);
	if (TALENT_SKILL_GRID_MAX_NUM - 1 == grid_index)
	{
		m_skill_map[grid_skill.skill_id] = SkillParam(0, grid_skill.skill_star);
	}
	// 日志
	gamelog::g_log_huashen.printf(LL_INFO, "Talent::OnPutOn user[%d, %s], talent_type[%d], grid_index[%d], item_id[%d],item_num[%d], star[%d]",
		m_role->GetUID(), m_role->GetName(), tl_type, grid_index, grid_data.item_id, 1, 0);
}

void Talent::OnPutOff(int tl_type, int grid_index)
{
	if (!TALENT_CFG().IsValidTalentType(tl_type))
	{
		m_role->NoticeNum(errornum::EN_TALENT_NOT_FOUNT_TALENT);
		return;
	}
	if (!TALENT_CFG().IsValidTalentGridIdx(grid_index))
	{
		m_role->NoticeNum(errornum::EN_TALENT_TALENT_GRID_ERROR);
		return;
	}
	SCTalentGrid& grid_skill = m_param.skill_info_list[tl_type].grid_array[grid_index];
	if (0 == grid_skill.is_open)
	{
		m_role->NoticeNum(errornum::EN_TALENT_GRID_NOT_ACTIVATE);
		return;
	}
	if (0 == grid_skill.skill_id)
	{
		m_role->NoticeNum(errornum::EN_TALENT_GRID_SKILL_NOT_EXISTS);
		return;
	}

	const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(grid_skill.skill_id, 0);	//返回0星时候的材料
	if(NULL == skill_param)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return;
	}

	ItemConfigData item_data;
	item_data.item_id = skill_param->book_id;
	item_data.num = 1;
	item_data.is_bind = true;
	Money* money = m_role->GetKnapsack()->GetMoney();
	if (NULL == money)
	{
		return;
	}
	if (!money->GoldMoreThan(skill_param->forget_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}
	if (!m_role->GetKnapsack()->Put(item_data, PUT_REASON_TALENT_GIRD_PUTOFF))
	{
		m_role->NoticeNum(errornum::EN_TALENT_KNAPSACK_GRID_NO_LESS);
		return;
	}
	money->UseGold(skill_param->forget_gold, "ForgetTalentSkill");
	short tmp_skill_id = grid_skill.skill_id;
	grid_skill.is_open = true;
	grid_skill.skill_id = 0;
	grid_skill.skill_star = 0;
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TALENT);
	UpdateTalentSingleGrid(tl_type, grid_index);
	if (TALENT_SKILL_GRID_MAX_NUM - 1 == grid_index)
	{
		std::map<int, SkillParam>::iterator it = m_skill_map.find(tmp_skill_id);
		if (it != m_skill_map.end())
		{
			m_skill_map.erase(it);
		}
	}
	// 日志
	gamelog::g_log_huashen.printf(LL_INFO, "Talent::OnPutOff user[%d, %s], talent_type[%d], grid_index[%d], item_id[%d], star[%d]",
		m_role->GetUID(), m_role->GetName(), tl_type, grid_index, item_data.item_id, 0);
}

void Talent::OnChoujiangFlush(int count)
{
	count = count ? 9 : 1;
	int gold = LOGIC_CONFIG->GetTalentConfig().GetFlushGold(count);
	if (gold <= 0)
	{
		m_role->NoticeNum(errornum::EN_TALENT_FLUSH_NOT_CONFIG);
		return;
	}
	const TalentOtherCfg *other_cfg = LOGIC_CONFIG->GetTalentConfig().GetOtherCfg();
	if (NULL == other_cfg)
	{
		return;
	}
	bool is_free_chou = false;
	if (1 == count && m_param.free_chou_count < other_cfg->free_count)
	{
		is_free_chou = true;
	}
	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_TALENT_KNAPSACK_GRID_NO_LESS);
		return;
	}
	Money* money = m_role->GetKnapsack()->GetMoney();
	if (NULL == money)
	{
		return;
	}
	if (!is_free_chou)
	{
		if (!money->GoldMoreThan(gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
		if (!money->UseGold(gold, "FlushTalentChoujiang"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}
	else
	{
		++ m_param.free_chou_count;
	}

	int stage = LOGIC_CONFIG->GetTalentConfig().GetStage(m_param.flush_count);
	std::vector<int> skill_array = LOGIC_CONFIG->GetTalentConfig().RandomSkill(stage, count);
	
	for (size_t i = 0; i < skill_array.size(); i++)
	{
		m_param.choujiang_grid_skill[i] = skill_array.at(i);
	}
	m_param.flush_count += count;
	SendTalentChoujiangPage();
}

void Talent::OnAwakeSkill(int grid_index)
{
	if (grid_index < 0 || grid_index >= TALENT_SKILL_GRID_MAX_NUM)
	{
		m_role->NoticeNum(errornum::EN_TALENT_TALENT_GRID_ERROR);
		return;
	}
	if (grid_index >= TALENT_CHOUJIANG_GRID_MAX_NUM)
	{
		m_role->NoticeNum(errornum::EN_TALENT_NOT_CHOUJIANG_GRID);
		return;
	}
	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(1))
	{
		m_role->NoticeNum(errornum::EN_TALENT_KNAPSACK_GRID_NO_LESS);
		return;
	}
	if (0 == m_param.choujiang_grid_skill[grid_index] || NULL == ITEMPOOL->GetItem(m_param.choujiang_grid_skill[grid_index]))
	{
		m_role->NoticeNum(errornum::EN_TALENT_NOT_CHOUJIANG_SKILL);
		return;
	}
	// 改成直接用道具ID
	//const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(m_param.choujiang_grid_skill[grid_index], 0);	//返回0星时候的材料
	ItemConfigData item_data;
	item_data.item_id = m_param.choujiang_grid_skill[grid_index];
	item_data.num = 1;
	item_data.is_bind = true;
	if (!m_role->GetKnapsack()->Put(item_data, PUT_REASON_TALENT_GIRD_PUTOFF))
	{
		return;
	}
	m_param.ResetChoujiang();
	SendTalentChoujiangPage();
	// 日志
	gamelog::g_log_huashen.printf(LL_INFO, "Talent::AwakeSkill user[%d, %s], grid_index[%d], item_id[%d], star[%d]",
		m_role->GetUID(), m_role->GetName(),grid_index, item_data.item_id, 0);
}

void Talent::OnUpgrageSkillLevel(int tl_type, int grid_index, bool auto_buy)
{
	if (!TALENT_CFG().IsValidTalentType(tl_type))
	{
		m_role->NoticeNum(errornum::EN_TALENT_NOT_FOUNT_TALENT);
		return;
	}
	if (!TALENT_CFG().IsValidTalentGridIdx(grid_index))
	{
		m_role->NoticeNum(errornum::EN_TALENT_TALENT_GRID_ERROR);
		return;
	}
	SCTalentGrid& grid_skill = m_param.skill_info_list[tl_type].grid_array[grid_index];
	if (grid_skill.skill_id == 0)
	{
		m_role->NoticeNum(errornum::EN_TALENT_GRID_SKILL_NOT_EXISTS);
		return;
	}
	const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(grid_skill.skill_id, grid_skill.skill_star);
	if(NULL == skill_param)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return;
	}

	if (skill_param->skill_quality >= 3 && skill_param->skill_star >= 3)
	{
		m_role->NoticeNum(errornum::EN_TALENT_FINAL_NOT_CAN_UPGRADE);
		return;
	}
	ItemConfigData item_data;
	item_data.item_id = skill_param->need_item_id;
	item_data.num = skill_param->need_item_count;

	int skill_type = skill_param->skill_type;
	int skill_star = skill_param->skill_star;
	int skill_quality = skill_param->skill_quality;

	if (skill_param->skill_star == 3)
	{
		if (skill_param->skill_quality == 3)
		{
			m_role->NoticeNum(errornum::EN_TALENT_FINAL_NOT_CAN_UPGRADE);
			return;
		}
		else
		{
			skill_star = 0;
			skill_quality += 1;
		}
	}
	else
	{
		if (LOGIC_CONFIG->GetTalentConfig().IsFinalSkill(skill_param->skill_type))	//终极技能没有星 直接升品质
		{
			skill_quality += 1;
		}
		else
		{
			skill_star += 1;
		}
	}
	int skill_id = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillId(skill_type, skill_quality, skill_star);
	if (0 == skill_id)
	{
		m_role->NoticeNum(errornum::EN_TALENT_FINAL_NOT_CAN_UPGRADE);
		return;
	}
	short stuff_count = 0;
	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	stuff_list[stuff_count].item_id = skill_param->need_item_id;
	stuff_list[stuff_count].num = skill_param->need_item_count;
	stuff_list[stuff_count].buyable = auto_buy;
	++stuff_count;

	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();

	if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
	{
		return;
	}
	if (consume_list.need_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(consume_list.need_gold_num))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}
	if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
	{
		return;
	}
	// 元宝
	if (consume_list.need_gold_num > 0)
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_gold_num, "TalentSkillUpgrade")) return;
		EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
	}
	if (TALENT_SKILL_GRID_MAX_NUM - 1 == grid_index)
	{
		std::map<int, SkillParam>::iterator it = m_skill_map.find(grid_skill.skill_id);
		if (it != m_skill_map.end())
		{
			if ((grid_skill.skill_id != skill_id))
			{
				m_skill_map.erase(it);
				m_skill_map[skill_id] = SkillParam(0, skill_star);
			}
			else
			{
				it->second.star = skill_star;
			}
		}
		else
		{
			m_skill_map[skill_id] = SkillParam(0, skill_star);
		}
	}
	grid_skill.skill_id = skill_id;
	grid_skill.skill_star = skill_star;
	UpdateTalentSingleGrid(tl_type, grid_index);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_TALENT);
	//技能品质有更新 需要检测激活
	int grade = GetTalentGrade(tl_type);
	OnCheckOpenTalentGrid(tl_type, grade);
}

void Talent::OnTestOpenAllGrid()
{
	for (int i = 0; i < TALENT_TYPE_MAX; i++)
	{
		for (int grid_id = 0; grid_id < TALENT_SKILL_GRID_MAX_NUM; grid_id++)
		{
			m_param.skill_info_list[i].grid_array[grid_id].is_open = 1;
			UpdateTalentSingleGrid(i, grid_id);
		}
	}
}

void Talent::SendTalentAllInfo()
{
	static Protocol::SCTalentAllInfo tl_all_info;
	tl_all_info.count = GREATE_SOLDIER_CFG().GetCurrentMaxSeq() + 1;
	memcpy(tl_all_info.talent_array, m_param.skill_info_list, sizeof(m_param.skill_info_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&tl_all_info, sizeof(tl_all_info));
}

void Talent::UpdateTalentSingleGrid(int tl_type, int number)
{
	static Protocol::SCTalentUpdateSingleGrid single_grid;
	memcpy(&single_grid.single_info, &m_param.skill_info_list[tl_type].grid_array[number], sizeof(single_grid.single_info));
	single_grid.talent_type = tl_type;
	single_grid.talent_index = number;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&single_grid, sizeof(single_grid));
}

void Talent::SendTalentChoujiangPage()
{
	static Protocol::SCTalentChoujiangPage choujiang_page;
	choujiang_page.free_chou_count = m_param.free_chou_count;
	choujiang_page.cur_count = m_param.flush_count;
	memcpy(choujiang_page.choujiang_grid_skill_array, m_param.choujiang_grid_skill, sizeof(m_param.choujiang_grid_skill));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&choujiang_page, sizeof(choujiang_page));
}

int Talent::GetTalentGrade(int tl_type)
{
	if(!TALENT_CFG().IsValidTalentType(tl_type))
	{
		return 0;
	}

	return m_role->GetGreateSoldier()->GetGreateSoldierGrade(tl_type);
}

void Talent::CheckActiveSkill()
{
	if (m_role->GetGreateSoldier()->IsBianshenStatus())
	{
		Role *member_list[MAX_TEAM_MEMBER_NUM] = { 0 };
		int member_count = m_role->GetTeamInfo()->GetOtherMemberInTeam(member_list, sizeof(member_list) / sizeof(member_list[0]));

		ObjID nearby_obj_list[256] = { 0 };
		Scene *scene = m_role->GetScene();
		if (!scene)
		{
			return;
		}

		auto bianshen_remain_time = m_role->GetGreateSoldier()->GetBianshenRemainingTime();

		for (std::map<int, SkillParam>::iterator it = m_skill_map.begin(); it != m_skill_map.end(); it++)
		{
			const TalenSkillParamCfg* skill_param = LOGIC_CONFIG->GetTalentConfig().GetTalenSkillInfoCfg(it->first, it->second.star);
			if (NULL == skill_param)
			{
				continue;
			}
			
			auto delever = m_role->GetId();
			auto product_method = 0;
			auto product_level = it->second.star;

			// 每p1秒间隔给队友恢复p2%%生命 作用范围p3 
			if (TALENT_SKILL_TYPE_26 == skill_param->skill_type)
			{
				auto buff_type = EBT_ADD_BLOOD;
				auto count = bianshen_remain_time / skill_param->param1;

				// 给队友加
				for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
				{
					if (member_list[i])
					{
						Posi delta_p = member_list[i]->GetPos() - m_role->GetPos();
						if(!delta_p.IsLongerThan(skill_param->param3))
						{
							auto add_hp = (skill_param->param2 * ROLE_ATTR_PER) * member_list[i]->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
							EffectInterval *effect = new EffectInterval(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL26, buff_type, it->second.star, product_method);
							effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
							effect->SetParam(skill_param->param1 * 1000, count, (int)add_hp, delever);
							effect->SetAddPercent(skill_param->param2 / 100);
							effect->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_HUIXUE);
							member_list[i]->AddEffect(effect);
						}
					}
				}
			
				{
					// 给自己加
					auto add_hp = (skill_param->param2 * ROLE_ATTR_PER) * m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
					EffectInterval *effect = new EffectInterval(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL26, buff_type, product_level, product_method);
					effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
					effect->SetParam(skill_param->param1 * 1000, count, (int)add_hp, delever);
					effect->SetAddPercent(skill_param->param2 / 100);
					effect->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_HUIXUE);
					m_role->AddEffect(effect);
				}
			}

			// 自身闪避几率增加p1%%
			if (TALENT_SKILL_TYPE_27 == skill_param->skill_type)
			{
				EffectOtherBuff *effect = new EffectOtherBuff(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL27, bianshen_remain_time * 1000, product_level, product_method);
				effect->SetRoleShanbiRate(skill_param->param1);
				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_SHANBI_RATE);
				m_role->AddEffect(effect);
			}

			// 自身暴击几率增加p1%% 暴击伤害增加p2%%
			if (TALENT_SKILL_TYPE_28 == skill_param->skill_type)
			{
				EffectOtherBuff *effect = new EffectOtherBuff(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL28, bianshen_remain_time * 1000, product_level, product_method);
				effect->SetRoleBaojiRate(skill_param->param1);
				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_BAOJI_RATE);
				m_role->AddEffect(effect);

				// 避免两个buff被相互replace
				EffectOtherBuff *effect2 = new EffectOtherBuff(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL28_2, bianshen_remain_time * 1000, product_level, product_method);
				effect2->SetRoleBaseAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_BAOJI, skill_param->param2);
				effect2->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect2->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_BAOJI_HURT_RATE);
				m_role->AddEffect(effect2);
			}

			//每p1秒对周围玩家造成p2%%伤害 伤害范围p3 伤害人数p4
			if (TALENT_SKILL_TYPE_29 == skill_param->skill_type)
			{
				auto count = bianshen_remain_time / skill_param->param1;
				Attribute delta_hp = (Attribute)(m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI) * (skill_param->param2 * ROLE_ATTR_PER));

				EffectFire *effect = new EffectFire(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL29, product_level, product_method);
				effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect->SetFireParam(skill_param->param1 * 1000, count, 0, delta_hp);
				effect->SetIntervalTime(skill_param->param1 * 1000);
				effect->SetHurPercent(skill_param->param2 / 100);  // 展示百分比
				effect->SetHurtRange(skill_param->param3);
				effect->SetHurtNum(skill_param->param4);
				effect->SetIntervalTimeSecond(skill_param->param1);
				effect->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_FIRE);
				m_role->AddEffect(effect);
			}

			// 反伤p1%%伤害
			if (TALENT_SKILL_TYPE_30 == skill_param->skill_type)
			{
				EffectReboundHurt* effect_rebound = new EffectReboundHurt(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL30, bianshen_remain_time * 1000, skill_param->param1, product_level, product_method);
				effect_rebound->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_REBOUNDHURT);
				effect_rebound->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				m_role->AddEffect(effect_rebound);
			}

			// 减伤p1%%伤害
			if (TALENT_SKILL_TYPE_31 == skill_param->skill_type)
			{
				EffectDecHurt *effect_dec_hurt = new EffectDecHurt(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL31, bianshen_remain_time * 1000, product_level, product_method, EBT_TALENT_GREATE_SOLDIER_SKILL);
				effect_dec_hurt->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect_dec_hurt->SetDecPercent(skill_param->param1);
				effect_dec_hurt->SetShowDecPercent(skill_param->param1 / 100);
				effect_dec_hurt->SetClientEffectType(EffectBase::ECT_SKILL_TALENT_DEC_ON_HURT);
				m_role->AddEffect(effect_dec_hurt);
			}

			// 冲向目标(最长距离p1)，对周围目标(p2范围)造成p3%%伤害和p4秒眩晕 最大伤害人数p5
			if (TALENT_SKILL_TYPE_32 == skill_param->skill_type)
			{

				//{
				//	Posi delta_p(0,0);
				//	Character *target = NULL;
				//	for (int i = 0; i < nearby_obj_count; ++i)
				//	{
				//		auto chara = dynamic_cast<Character*>(scene->GetObj(nearby_obj_list[i]));
				//		if (chara && m_role->IsEnemy(chara))
				//		{
				//			delta_p = chara->GetPos() - m_role->GetPos();
				//			if (!delta_p.IsLongerThan(skill_param->param1))
				//			{
				//				target = chara;
				//				break;
				//			}
				//		}
				//	}

				//	if(NULL != target)
				//	{
				//		Scalar distance = 0;
				//		Dir dir = gamecommon::GetMoveDir(delta_p, &distance);

				//		m_role->SetDir(dir, distance);
				//		m_role->ResetPos(target->GetPos().x, target->GetPos().y);
				//	}
				//}

				int nearby_obj_count = 0;
				nearby_obj_count = SkillBase::GetSceneObjByArea(scene, m_role->GetPos(), skill_param->param2, nearby_obj_list, ARRAY_ITEM_COUNT(nearby_obj_list));

				int injure = static_cast<int>(m_role->GetCharaIntAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI) * (skill_param->param3 * SKILL_ATTR_PER));

				for (int i = 0; i < nearby_obj_count && i < skill_param->param5; ++i)
				{
					auto chara = dynamic_cast<Character*>(scene->GetObj(nearby_obj_list[i]));
					if (chara && m_role->IsEnemy(chara))
					{
						EffectOnce *effect = new EffectOnce(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL32, -injure, EffectBase::FIGHT_TYPE_NORMAL);
						effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
						chara->AddEffect(effect);

						auto special_effect = new EffectSpecialState(delever, EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL32, skill_param->param4 * 1000, EBT_XUANYUN, product_level);
						special_effect->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
						special_effect->SetClientEffectType(EffectBase::ECT_SKILL_XUANYUN);
						chara->AddEffect(special_effect);
					}
				}
			}

		}
	}
}

void Talent::GetAddShanbiRate(double *add_shanbi_rate)
{
	if(NULL == add_shanbi_rate)
	{
		return;
	}

	double effect_add_shanbi_rate = 0;
	EffectOtherBuff *buff = m_role->GetEffectList()->FindOtherEffectBuff(EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL27);
	if (NULL != buff)
	{
		effect_add_shanbi_rate = buff->GetRoleShanbiRate() * SKILL_ATTR_PER;
	}
	*add_shanbi_rate = effect_add_shanbi_rate;
}

void Talent::GetAddBaojiRate(double *add_baoji_rate)
{
	if (NULL == add_baoji_rate)
	{
		return;
	}

	double effect_add_baiji_rate = 0;
	EffectOtherBuff *buff = m_role->GetEffectList()->FindOtherEffectBuff(EffectBase::PRODUCT_ID_TALENT_FINALE_SKILL28);
	if (NULL != buff)
	{
		effect_add_baiji_rate = buff->GetRoleBaojiRate() * SKILL_ATTR_PER;
	}
	*add_baoji_rate = effect_add_baiji_rate;
}

void Talent::OnSaveAttentionSkill(short skill_id)
{
	if (skill_id <= 0)
	{
		return;
	}

	for (int idx = 0; idx < TALENT_ATTENTION_SKILL_MAX_SAVE_NUM; ++idx)
	{
		if (skill_id == m_param.attention_skill_id[idx])
		{
			m_role->NoticeNum(errornum::EN_TALENT_SKILL_ALREADY_ATTENTION);
			return;
		}
	}

	int empty_idx = -1;
	for(int idx = 0; idx < TALENT_ATTENTION_SKILL_MAX_SAVE_NUM; ++idx)
	{
		if (0 == m_param.attention_skill_id[idx])
		{
			empty_idx = idx;
			break;
		}
	}

	if(!IsValidAttentionSkillIdx(empty_idx))
	{
		m_role->NoticeNum(errornum::EN_TALENT_SKILL_ATTENTION_TOO_MUCH);
		return;
	}
	m_param.attention_skill_id[empty_idx] = skill_id;

	this->SendAttentionSkillList();
	return;
}

void Talent::OnCancelAttentionSkill(short skill_id)
{
	if (skill_id <= 0)
	{
		return;
	}

	for (int idx = 0; idx < TALENT_ATTENTION_SKILL_MAX_SAVE_NUM; ++idx)
	{
		if (skill_id == m_param.attention_skill_id[idx])
		{
			m_param.attention_skill_id[idx] = 0;

			this->SendAttentionSkillList();
			return;
		}
	}

	m_role->NoticeNum(errornum::EN_TALENT_SKILL_NOT_ATTENTION);
	return;

}

void Talent::SendAttentionSkillList()
{
	static Protocol::SCTalentAttentionSkillID msg;
	msg.count = 0;
	memset(msg.save_skill_id, 0, sizeof(msg.save_skill_id));
	for(auto skill_id : m_param.attention_skill_id)
	{
		if(skill_id > 0)
		{
			msg.save_skill_id[msg.count++] = skill_id;
		}
	}
	SEND_TO_ROLE(m_role, msg);
}

bool Talent::IsValidAttentionSkillIdx(int idx)
{
	return idx >= 0 && idx < TALENT_ATTENTION_SKILL_MAX_SAVE_NUM;
}
