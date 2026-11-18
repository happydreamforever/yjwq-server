#include "gamecommon.h"
#include "monster.h"
#include "scene/generater/monstergenerater.h"
#include "scene/scene.h"
#include "scene/map.h"
#include "globalconfig/globalconfig.h"
#include "obj/character/role.h"
#include "servercommon/string/gameworldstr.h"
#include "scene/scenemanager.h"
#include "gamelog.h"
#include "engineadapter.h"
#include "world.h"
#include "internalcomm.h"
#include "monster/monsterpool.h"
#include "monster/monsterinitparam.h"
#include "ai/monsterai/monsteraifool.hpp"
#include "ai/monsterai/monsteraistatic.hpp"
#include "ai/monsterai/monsteraipassive.hpp"
#include "ai/monsterai/monsteraiinitiative.hpp"
#include "ai/monsterai/monsteraistaticinitiative.hpp"
#include "ai/monsterai/monsteraijustrun.hpp"
#include "ai/monsterai/monsteraijustflee.hpp"
#include "ai/monsterai/monsteraiaddmianshangbuff.hpp"
#include "ai/monsterai/monsteraiaddrecoverbuff.hpp"
#include "ai/monsterai/specialai/monsterailingshanxianqi.hpp"
#include "ai/monsterai/specialai/monsteraibattlefield.hpp"
#include "ai/monsterai/specialai/monsteraitowerdefendteam.hpp"
#include "ai/monsterai/specialai/monsteraixianmengzhanareaboss.hpp"
#include "ai/monsterai/specialai/monsteraixianmengzhanguardboss.hpp"
#include "ai/monsterai/specialai/monsteraixianmengzhandanyaoboss.hpp"
#include "ai/monsterai/specialai/monsteraiguildtowerdefendattack.hpp"
#include "ai/monsterai/specialai/monsteraiguildtowerdefendmt.hpp"
#include "ai/monsterai/specialai/monsteraiguildtowerdefendshouhu.hpp"
#include "ai/monsterai/specialai/monsteraigongchengzhan.hpp"
#include "ai/monsterai/specialai/monsteraicishacamp1.hpp"
#include "ai/monsterai/specialai/monsteraicishacamp2.hpp"
#include "ai/monsterai/specialai/monsteraicishacamp3.hpp"
#include "ai/monsterai/specialai/monsteraigterritorywartower.hpp"
#include "ai/monsterai/specialai/monsteraiguildfbguard.hpp"
#include "ai/monsterai/specialai/monsteraiguildfbenemy.hpp"
#include "ai/monsterai/specialai/monsteraicoin.hpp"
#include "ai/monsterai/specialai/monsteraicrosspastureanimal.hpp"
#include "other/event/eventhandler.hpp"
#include "monster/drop/droppool.hpp"
#include "skill/bossskillconditionconfig.hpp"
#include "skill/bossskillconditionpool.hpp"
#include "config/monsterlogicconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/guildconfig.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "config/dropextendconfig.hpp"
#include "global/bossfamily/bossfamilyconfig.hpp"
#include "other/worldboss/worldbossshadow.hpp"
#include "global/bossfamily/bossfamilymanager.hpp"
#include "protocal/msgscene.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "scene/sceneregister/sceneregister.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "scene/speciallogic/worldspecial/huangchenghuizhanmgr.hpp"
#include "friend/teaminfo.hpp"
#include "friend/friendmanager.h"
#include "other/roleactivity/roleactivity.hpp"
#include "other/shengesystem/shengesystem.hpp"
#include "other/magicalprecious/magicalpreciouscfg.hpp"
#include "other/magicalprecious/magicalprecious.hpp"
#include "other/daycounter/daycounter.hpp"
#include "gameworld/other/fb/towerdefendteamconfig.hpp"
#include "gameworld/other/fb/fbequipconfig.hpp"
#include "config/guajisceneconfig.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "servercommon/serverconfig/crossguildbattleconfig.hpp"
#include "other/cross/rolecross.h"
#include "other/jinglingadvantage/jinglingadvantageconfig.hpp"
#include "servercommon/errornum.h"
#include "servercommon/serverconfig/crossshenwubossconfig.hpp"
#include "servercommon/serverconfig/crosstianjiangbossconfig.hpp"
#include "gameworld/config/activityconfig/babybossconfig.hpp"

Monster::Monster(const GameName _name)
: Character(OBJ_TYPE_MONSTER, _name), m_monster_type(MonsterInitParam::MONSTER_TYPE_NORMAL), m_boss_type(0), m_monster_id(0), m_monster_level(0), m_monster_capability(0), m_generater(NULL), m_owner_user_id(INVALID_USER_ID),
m_owner_monster_objid(INVALID_OBJ_ID), m_owner_monster_key(0), m_drop_index(0), m_drop_money_count(0), m_drop_money_prob(0), m_exp_reward(0), m_yuanli_reward(0), m_create_time(0), m_disappear_time(0), 
m_die_notice(false), m_forbid_capture_by_skill(false), m_is_fix_hurt_on_attack(false), m_is_forbid_recover(false), m_auto_reover_per(0), m_auto_reover_time_gap(0),
m_ai(NULL), m_monster_key(0), m_special_param(0)
{
}

Monster::~Monster()
{
	if (NULL != m_ai)
	{
		delete m_ai; m_ai = NULL;
	}
}

void Monster::Init(const MonsterInitParam &param, int monster_key)
{
	m_monster_type = param.monster_type;
	m_boss_type = param.boss_type;
	m_monster_id = param.monster_id;
	m_monster_level = param.level;
	m_monster_capability = param.capability;
	m_dropid_list = param.dropid_list;
	m_firsthit_dropid_list = param.firsthit_dropid_list;
	m_dps_dropid_list = param.dps_dropid_list;
	m_rand_dropid_list = param.rand_dropid_list;

	m_drop_money_count = param.drop_money_count;
	m_drop_money_prob = param.drop_money_prob;

	m_exp_reward = param.exp_reward;
	m_yuanli_reward = param.yuanli_reward;

	CharIntAttrs int_attribute;

	{
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GLOBAL_COOLDOWN, param.cold_down);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP, param.hp);

		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP, param.hp);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI, param.gongji);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU, param.fangyu);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG, param.mingzhong);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI, param.shanbi);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI, param.baoji);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN, param.jianren);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED, param.move_speed);

		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_JINGZHUN, param.per_jingzhun);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_BAOJI, param.per_baoji);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_KANGBAO, param.per_kangbao);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_POFANG, param.per_pofang);
		int_attribute.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_MIANSHANG, param.per_mianshang);

		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP, param.hp);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI, param.gongji);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU, param.fangyu);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG, param.mingzhong);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI, param.shanbi);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI, param.baoji);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN, param.jianren);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED, param.move_speed);

		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_JINGZHUN, param.per_jingzhun);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_BAOJI, param.per_baoji);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_KANGBAO, param.per_kangbao);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_POFANG, param.per_pofang);
		int_attribute.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_MIANSHANG, param.per_mianshang);
	}

	SkillListParam skill_param; skill_param.count = 1;
	skill_param.skill_list[0].index = 0;
	skill_param.skill_list[0].skill_id = param.skillid;
	skill_param.skill_list[0].level = 1;
	skill_param.skill_list[0].last_perform_time = 0;
	skill_param.skill_list[0].exp = 0;

	{
		const BossSkillConditionConfig *boss_skill_cond_cfg = LOGIC_CONFIG->GetBossSkillConditionPool().GetBossSkillConditionConfig(param.boss_skill_cond_id);
		if (NULL != boss_skill_cond_cfg)
		{
			for (int i = 0; i < boss_skill_cond_cfg->m_skill_count; i++)
			{
				skill_param.skill_list[skill_param.count].index = i + 1;	// 人为约束顺序 提高效率
				skill_param.skill_list[skill_param.count].skill_id = boss_skill_cond_cfg->m_skill_list[i];
				skill_param.skill_list[skill_param.count].level = 1;
				skill_param.skill_list[skill_param.count].last_perform_time = 0;
				skill_param.skill_list[skill_param.count].exp = 0;

				++ skill_param.count;
				if (skill_param.count >= SkillListParam::MAX_SKILL_NUM)
				{
					break;
				}
			}
		}
	}

	Character::Init(int_attribute, skill_param); 

	switch (param.ai_type)
	{
	case MonsterInitParam::AITYPE_FOOL:
		m_ai = new MonsterAIFool(this);
		break;
	case MonsterInitParam::AITYPE_STATIC:
		m_ai = new MonsterAIStatic(this);
		break;
	case MonsterInitParam::AITYPE_PASSIVE:
		m_ai = new MonsterAIPassive(this);
		break;
	case MonsterInitParam::AITYPE_INITIATIVE:
		m_ai = new MonsterAIInitiative(this);
		break;
	case MonsterInitParam::AITYPE_STAT_INITIAT:
		m_ai = new MonsterAIStaticInitiative(this);
		break;
	case MonsterInitParam::AITYPE_JUST_RUN:
		m_ai = new MonsterAIJustRun(this);
		break;
	case MonsterInitParam::AITYPE_JUST_FLEE:
		m_ai = new MonsterAIJustFlee(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_LINGSHANXIANQI:
		m_ai = new MonsterAILingShanXianQi(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_BATTLEFIELD:
		m_ai = new MonsterAIBattleField(this);
		break;
	case MonsterInitParam::AITYPE_CISHA_CAMP1:
		m_ai = new MonsterAiCishaCamp1(this);
		break;
	case MonsterInitParam::AITYPE_CISHA_CAMP2:
		m_ai = new MonsterAiCishaCamp2(this);
		break;
	case MonsterInitParam::AITYPE_CISHA_CAMP3:
		m_ai = new MonsterAiCishaCamp3(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_GONGCHENGZHAN:
		m_ai = new MonsterAIGongchengzhan(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_TOWERDEFEND_TEAM_ATTACK:
		m_ai = new MonsterAITowerDefendTeam(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_XIANMENGZHAN_AREABOSS:
		m_ai = new MonsterAIXianMengZhanAreaBoss(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_XIANMENGZHAN_GUARDBOSS:
		m_ai = new MonsterAIXianMengZhanGuardBoss(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_XIANMENGZHAN_DANYAOBOSS:
		m_ai = new MonsterAIXianMengZhanDanYaoBoss(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_GUILD_TOWERDEFEND_ATTACK:
		m_ai = new MonsterAIGuildTowerDefendAttack(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_GUILD_TOWERDEFEND_SHOUHU:
		m_ai = new MonsterAIGuildTowerDefendShouHu(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_GUILD_TOWERDEFEND_MT:
		m_ai = new MonsterAIGuildTowerDefendMT(this);
		break;
	case MonsterInitParam::AITYPE_GUILDFB_GUARD:
		m_ai = new MonsterAIGuildFbGuard(this);
		break;
	case MonsterInitParam::AITYPE_GUILDFB_ENEMY:
		m_ai = new MonsterAIGuildFbEnemy(this);
		break;
	case MonsterInitParam::AITYPE_COIN:
		m_ai = new MonsterAICoin(this);
		break;
	case MonsterInitParam::AITYPE_CROSS_PASTURE_ANIMAL:
		m_ai = new MonsterAICrossPastureAnimal(this);
		break;
	case MonsterInitParam::AITYPE_SPECIALAI_TERRITORYWAR_TOWER:
		m_ai = new MonsterAITerritoryWarTower(this);
		break;
	case MonsterInitParam::AITYPE_STATIC_ADD_MIANSHANG_BUFF:
		m_ai = new MonsterAIAddMianshanBuff(this);
		break;
	case MonsterInitParam::AITYPE_STATCI_ADD_RECOVER_BUFF:
		m_ai = new MonsterAIAddRecoverBuff(this);
		break;

	default:
		m_ai = new MonsterAIStatic(this);
		break;
	}

	m_ai->Init(MonsterAIParam(param.run_range, param.aoi_range, param.boss_skill_cond_id, param.walk_point_num, param.walk_range));
	if (!m_dps_dropid_list.empty())
	{
		m_ai->SetHasDpsDrop(true);
	}

	int dir = (Dir_Max > 1 ? int(rand() % static_cast<int>(2 * Dir_Max * 100) - Dir_Max * 100) : 0);
	m_dir = static_cast<float>(dir / 100.0f);
	m_create_time = EngineAdapter::Instance().Time();

	if (0 != param.disappear_time)
	{
		m_disappear_time = m_create_time + param.disappear_time;
	}

	m_die_notice = param.die_notice;
	m_forbid_capture_by_skill = param.forbid_capture_by_skill;
	m_is_fix_hurt_on_attack = param.is_fix_hurt_on_attack;
	m_is_forbid_recover = param.is_forbid_recover;
	m_auto_reover_per = param.auto_reover_per;
	m_auto_reover_time_gap = param.auto_reover_time_gap;

	m_monster_key = monster_key;

	MonsterSpecialParam *special_param = LOGIC_CONFIG->GetMonsterLogicConfig().GetMonsterSpecialParam(m_monster_id);
	if (NULL != special_param)
	{
	}
}

// 获取AI类型
int Monster::GetAIType()
{
	if (NULL != m_ai) return m_ai->GetAIType();
	return MonsterInitParam::AITYPE_INVALID;
}

// 进入场景
void Monster::OnEnterScene()
{
	Character::OnEnterScene();
	if (NULL != m_ai) m_ai->OnEnterScene();

	this->SetBossMonsterBuff();
}

// 离开场景
void Monster::OnLeaveScene()
{
	if (NULL != m_ai) m_ai->OnLeaveScene();

	Character::OnLeaveScene();
}

// 进入视野
void Monster::OnAOIEnter(ObjID obj_id)
{
	if (NULL != m_ai) m_ai->OnAOIEnter(obj_id);
}

// 离开视野
void Monster::OnAOILeave(ObjID obj_id)
{
	if (NULL != m_ai) m_ai->OnAOILeave(obj_id);
}

// 附近角色复活
void Monster::OnNearRoleRealive(ObjID obj_id, const Posi &pos)
{
	const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(m_monster_id);
	if (NULL != monster_param)
	{
		if (!(pos - this->GetBirthPosi()).IsLongerThan(monster_param->aoi_range - 2))
		{
			if (NULL != m_ai)
			{
				m_ai->OnAOILeave(obj_id); m_ai->OnAOIEnter(obj_id);
			}
		}
	}
}

// 附近角色死亡
void Monster::OnNearRoleDie(ObjID obj_id, const Posi &pos)
{
	const MonsterInitParam *monster_param = MONSTERPOOL->GetMonsterParam(m_monster_id);
	if (NULL != monster_param)
	{
		if (!(pos - this->GetBirthPosi()).IsLongerThan(monster_param->aoi_range - 2))
		{
			if (NULL != m_ai)
			{
				m_ai->OnRoleDie(obj_id);
			}
		}
	}
}

void Monster::Update(unsigned long interval, time_t now_second, unsigned int now_dayid)
{
	if (NULL == m_scene) return;

	Character::Update(interval, now_second, now_dayid);

	this->CheckOwnerAlive();

	if (IsAlive())
	{
		if (NULL != m_ai) 
		{
			if (!m_ai->IsStatic())
			{
				m_ai->AI(interval);
			}
			
			m_ai->Update(interval, static_cast<unsigned int>(now_second));
		}

		if (0 != m_disappear_time && m_disappear_time < now_second)
		{
			EventHandler::Instance().OnMonsterDisapper(this);

			m_scene->DeleteObj(m_obj_id);
			if (NULL != m_generater)
			{
				m_generater->MonsterDie(this);
			}

			if (!m_scene->InStaticScene()) m_scene->OnTrigger(TRIGGER_COND_TYPE_MONSTER_DIE, NULL, m_monster_id);

			this->SyncDeadInfo();

			// 消失的boss也要通知事件
			if (SceneRegister::Instance().IsWorldBossScene(m_scene->GetSceneID()))
			{
				int killer_uid = 0;
				GameName killer_name; memset(killer_name, 0, sizeof(killer_name));

				WorldBossShadow::Instance().OnMonsterDie(m_monster_id, killer_uid, killer_name);
			}
		}
	}
	else
	{
		const int dead_delay = (int)GLOBALCONFIG->GetOtherConfig_Monster_Dead_Delay();
		if (m_dead_time > dead_delay)
		{
			m_scene->DeleteObj(m_obj_id);

			this->SyncDeadInfo();
		}
	}
}

bool Monster::SetOwnerUserId(const UserID &user_id, bool chk_boss)
{	
	if (NULL == m_scene || !m_scene->InStaticScene()) return false;		// 只有野外普通怪 才能设置owner
	if (chk_boss && this->IsBossMonster()) return false;

	m_owner_user_id = user_id;

	return true;
}

// 强制设置为敌方
void Monster::ForceSetEnemy(ObjID obj_id)
{
	if (obj_id != m_obj_id)
	{
		if (NULL != m_ai) m_ai->ForceSetEnemy(obj_id);
	}
}

bool Monster::IsEnemy(Obj *obj)
{
	if (NULL != m_ai) return m_ai->IsEnemy(obj);
	return false;
}

bool Monster::IsFriend(Obj *obj, bool check_alive)
{
	if (NULL != m_ai) return m_ai->IsFriend(obj, check_alive);
	return false;
}

// 固定伤害
int Monster::GetFixHurtOnAttack()
{
	return 1000;
}

void Monster::OnAttackCalcHurt(ObjID attacker, UInt16 skill_id, Attribute &delta_hp, bool from_skill, int fight_type)
{
	Character::OnAttackCalcHurt(attacker, skill_id, delta_hp, from_skill, fight_type);

	Role *attacker_role = m_scene->GetPrincipal(attacker);
	if (NULL != attacker_role)
	{
		EventHandler::Instance().OnRoleHurtMonster(attacker_role, this, delta_hp);

		if (nullptr != m_generater)
		{
			m_generater->OnAttack(attacker_role, delta_hp);
		}

		if (delta_hp < 0)
		{
			m_monster_hurter_map[attacker_role->GetId()] = attacker_role->GetUserId();
		}
	}
}

// 受击
void Monster::OnAttack(ObjID attacker, UInt16 skill_id, Attribute delta_hp, bool from_skill)
{
	Character::OnAttack(attacker, skill_id, delta_hp, from_skill);

	if (RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GOLDEN_PIG))
	{
		int boss_id = m_monster_id;
		int summon_type = LOGIC_CONFIG->GetRandActivityCfg().IsGoldenPigBoss(boss_id);
		if (summon_type >= 0)
		{
			this->OnAttackCalcHurt(attacker, skill_id, delta_hp, from_skill, EffectBase::FIGHT_TYPE_NORMAL);

			int current_hp = this->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
			int max_hp = this->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);

			int joiner_reward_flag = LOGIC_CONFIG->GetRandActivityCfg().GetGoldenPigJoinerRewardFlag(boss_id);
			joiner_reward_flag++;

			const RandActivityGoldenPigOtherCfg *golden_pig_other_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigOtherCfg();

			if (NULL == golden_pig_other_cfg || golden_pig_other_cfg->per_hp_reward <= 0)
			{
				return;
			}

			if (joiner_reward_flag > 0 && joiner_reward_flag <= (10000 / golden_pig_other_cfg->per_hp_reward) &&
				(max_hp - current_hp) * (10000 / golden_pig_other_cfg->per_hp_reward) >= max_hp * joiner_reward_flag)
			{
				for (MonsterHurterMap::iterator iter = m_monster_hurter_map.begin(); iter != m_monster_hurter_map.end(); ++iter)
				{
					Role *role = m_scene->GetRoleByUID(UidToInt(iter->second));
					if (NULL != role)
					{
						ItemConfigData *item = LOGIC_CONFIG->GetRandActivityCfg().GetRAGoldenPigRewardCfg(summon_type, RandActivityGoldenPigRewardCfg::GOLDEN_PIG_REWARD_TYPE_JOINER, boss_id);
						if (NULL != item)
						{
							role->GetKnapsack()->PutOrMail(*item, PUT_REASON_GOLDEN_PIG_RANDOM_REWARD);
						}
					}
				}

				//int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_hurt_golden_pig,
				//	m_monster_id, 100 - golden_pig_other_cfg->per_hp_reward * joiner_reward_flag / 100);

				//World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE);

				LOGIC_CONFIG->GetRandActivityCfg().SetGoldenPigJoinerRewardFlag(joiner_reward_flag, boss_id);
			}
		}
	}

	if (ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_WEEKEND_BOSS) 
		&& ActivityShadow::Instance().GetWeekendBossBossID() == m_monster_id)
	{
		Role *attacker_role = m_scene->GetPrincipal(attacker);
		if (nullptr != attacker_role)
		{
			ActivityShadow::Instance().OnRoleRealHurtMonster(attacker_role, this, delta_hp);
		}
	}

	if (LOGIC_CONFIG->GetJinglingAdvantageCfg().IsJingLingAdvantageBoss(m_monster_id))
	{
		Obj *attack_obj = m_scene->GetObj(attacker);
		if (nullptr != attack_obj && Obj::OBJ_TYPE_ROLE == attack_obj->GetObjType())
		{
			Role *attack_role = static_cast<Role *>(attack_obj);
			const JinglingAdvantageOtherCfg *cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();
			if (nullptr != cfg)
			{
				if (attack_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGLING_ADVANTAGE_BOSS_KILL_COUNT) >= cfg->boss_max_drop_times)
				{
					attack_role->NoticeNum(errornum::EN_JINGLING_ADVANTAGE_BOSS_LIMIT);
				}
			}
		}
	}

	if (NULL != m_ai) m_ai->OnAttack(attacker, skill_id, delta_hp);
}

// 死亡
void Monster::OnDie(ObjID killer)
{
	Character::OnDie(killer);

	if (NULL != m_ai) m_ai->OnDie(killer);

	if (NULL != m_generater) m_generater->MonsterDie(this, killer);

	Role *killer_role = m_scene->GetPrincipal(killer);
	if (this->HasOwner())
	{
		killer_role = World::GetInstWorld()->GetSceneManager()->GetRole(m_owner_user_id);
	}
	else if (this->IsBossMonster())
	{
		if (NULL == killer_role && NULL != m_ai)
		{
			killer_role = m_ai->RandGetHurtRole();
		}
	}

	if (NULL != killer_role)
	{
		killer_role->GetRoleActivity()->OnKillAnyMonster(m_monster_id);

		int member_count = 0;
		Role *member_list[MAX_TEAM_MEMBER_NUM] = {NULL};

		if (!this->HasOwner())
		{
			TeamInfo *team_info = killer_role->GetTeamInfo();
			if (team_info->InTeam())
			{
				// 组队装备副本 精英须臾全队掉落
				if (m_scene->InStaticScene() || Scene::SCENE_TYPE_TEAM_EQUIPFB == m_scene->GetSceneType())
				{
					member_count = team_info->GetOtherMemberInTeam(member_list, sizeof(member_list) / sizeof(member_list[0]));
				}
				else 
				{
					if (Scene::SCENE_TYPE_WUXINGGUAJI != m_scene->GetSceneType()) // 五行挂机的掉落规则, 只掉落给自己，队伍成员不给
					{
						member_count = team_info->GetOtherMemberInTheSameScene(member_list, sizeof(member_list) / sizeof(member_list[0]));
					}
				}
			}
		}

		{
			int temp_member_count = 0;
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL};
			TeamInfo *team_info = killer_role->GetTeamInfo();
			if (team_info->InTeam())
			{
				temp_member_count = team_info->GetOtherMemberInTheSameScene(temp_member_list, sizeof(temp_member_list) / sizeof(temp_member_list[0]));
			}
			this->RewardExpOnDead(killer_role, temp_member_count, temp_member_list);
		}

		{
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL}; memcpy(temp_member_list, member_list, sizeof(temp_member_list));
			this->RewardYuanliOnDead(killer_role, member_count, temp_member_list);
		}

		if (member_count > 0)
		{
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL}; memcpy(temp_member_list, member_list, sizeof(temp_member_list));
			this->RewardIntimacyOnDead(killer_role, member_count, temp_member_list);
		}

		{
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL}; memcpy(temp_member_list, member_list, sizeof(temp_member_list));
			this->DropOnDead(killer_role, member_count, temp_member_list);

			// 三倍挂机活动，对小怪执行额外掉落
			if (ActivityShadow::Instance().IsOnTripleGuaji(killer_role) && MonsterInitParam::MONSTER_TYPE_NORMAL == m_monster_type)
			{
				const GuajiSceneOtherCfg &other_cfg = LOGIC_CONFIG->GetGuajiSceneConfig().GetOtherCfg();
				for (int i = 0; i < other_cfg.activity_add_drop_times; ++i)
				{
					this->DropOnDead(killer_role, member_count, temp_member_list);
				}
			}

			// 跨服六界占领城之后，boss额外掉落
			if (MonsterInitParam::MONSTER_TYPE_BOSS == m_monster_type)
			{
				bool can_extra_drop = false;
				int scene_id_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM] = { 0 };
				CrossGuildBattleConfig::Instance().GetGuildBattleSceneIdList(scene_id_list);
				for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
				{
					if (this->GetScene()->GetSceneID() == scene_id_list[i])
					{
						static CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
						memset(cross_guildbattle_list, 0, sizeof(cross_guildbattle_list));
						WorldStatus::Instance().GetCrossGuildBattleInfo(cross_guildbattle_list);
						if (cross_guildbattle_list[i].guild_id == killer_role->GetGuildID() &&
							cross_guildbattle_list[i].plat_type == killer_role->GetRoleCross()->GetCrossOriginalUniqueUserID().plat_type)
						{
							can_extra_drop = true;
							break;
						}
					}
				}

				if (can_extra_drop)
				{
					int extra_drop_times = CrossGuildBattleConfig::Instance().GetOtherCfg().extra_drop_times;
					for (int i = 0; i < extra_drop_times; ++i)
					{
						this->DropOnDead(killer_role, member_count, temp_member_list);
					}
				}
			}
		}

		{
			if (Scene::IsBossFamilyScene(m_scene->GetSceneID()))
			{
				BossFamilyManager::Instance().MonsterDie(killer_role, this);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "Family", NULL);
			}

			if (Scene::IsBossDongKuScene(m_scene->GetSceneID()))
			{
				// 重算一下boss的刷新间隔
				BossFamilyManager::Instance().RecalcMikuOnBossFlushTime(m_monster_id);

				BossFamilyManager::Instance().MonsterDie(killer_role, this);
				BossFamilyManager::Instance().OnMikuMonsterDie(this, killer_role);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "DongKu", NULL);
			}

			if (Scene::IsDabaoBossScene(m_scene->GetSceneID()))
			{
				BossFamilyManager::Instance().OnDabaoMonsterDie(this, killer_role);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "Dabao", NULL);
			}

			if (Scene::IsXianjieBossScene(m_scene->GetSceneID()))
			{
				BossFamilyManager::Instance().OnXianjieMonsterDie(this, killer_role);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "Xianjie", NULL);
			}

			if (Scene::IsActiveBossScene(m_scene->GetSceneID()))
			{
				BossFamilyManager::Instance().OnActiveMonsterDie(this, killer_role);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "Active", NULL);
			}

			if (Scene::IsPerciousBossScene(m_scene->GetSceneID()))
			{
				BossFamilyManager::Instance().OnPreciousMonsterDie(this, killer_role);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "Percious", NULL);
			}

			// 周末积分boss
			if (ActivityShadow::Instance().GetWeekendBossBossID() == this->GetMonsterId())
			{
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "weekend_score", NULL);
			}

			// 周末装备boss
			if (BossFamilyManager::Instance().IsWeekendEquipBossScene(m_scene->GetSceneID()))
			{
				BossFamilyManager::Instance().OnWeekendEquipBossDie(this, killer_role);
				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "weekend_equip", NULL);
			}
		}

		{
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL}; memcpy(temp_member_list, member_list, sizeof(temp_member_list));
			this->DropMoneyOnDead(killer_role, member_count, temp_member_list);
		}

		{
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL}; memcpy(temp_member_list, member_list, sizeof(temp_member_list));
			this->EventOnDead(killer_role, member_count, temp_member_list);
		}

		if (m_die_notice && this->IsBossMonster())
		{
			Role *temp_member_list[MAX_TEAM_MEMBER_NUM] = {NULL}; memcpy(temp_member_list, member_list, sizeof(temp_member_list));
			this->NoticeOnDead(killer_role, member_count, temp_member_list);
		}

		if (RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GOLDEN_PIG))
		{
			int summon_type = LOGIC_CONFIG->GetRandActivityCfg().IsGoldenPigBoss(m_monster_id);
			if (summon_type >= 0)
			{
				killer_role->GetRoleActivity()->OnKillGoldenPigBoss(summon_type);

				LOGIC_CONFIG->GetRandActivityCfg().SetGoldenPigJoinerRewardFlag(0, m_monster_id);

				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_rand_activity_kill_golden_pig,
					killer_role->GetUID(), killer_role->GetName(), killer_role->GetCamp(), m_monster_id);

				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}

		{
			//魔龙秘宝(极限挑战)
			killer_role->GetMagicalPreciousManager()->AddConditionTimes(CONDITION_TYPE_KILL_MONSTER_NUM, 1);
		}
	}

	if (this->IsWorldBossMonster())
	{
		if (SceneRegister::Instance().IsWorldBossScene(m_scene->GetSceneID()))
		{
			int killer_uid = 0;
			GameName killer_name; memset(killer_name, 0, sizeof(killer_name));
			if (NULL != killer_role)
			{
				killer_uid = UidToInt(killer_role->GetUserId());
				killer_role->GetName(killer_name);
			}

			WorldBossShadow::Instance().OnMonsterDie(m_monster_id, killer_uid, killer_name);

			if (NULL != killer_role)
			{
				EventHandler::Instance().OnKillWorldBoss(killer_role);
				killer_role->GetRoleActivity()->OnCombineServerKillBossActivity(m_monster_level);

				// 传闻
				int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_kill_world_boss, 
					(int)UidToInt(killer_role->GetUserId()), killer_role->GetName(), (int)killer_role->GetCamp(), m_monster_id);
				if (len > 0) 
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}

				// 日志
				gamelog::g_log_worldboss.printf(LL_INFO, "WorldBossDead::Killer monster_id[%d], scene_id[%d], pos[%d, %d], killer_role[%d, %s]",
					m_monster_id, m_scene->GetSceneID(), m_posi.x, m_posi.y, killer_role->GetUID(), killer_role->GetName());

				ROLE_LOG_QUICK6(LOG_TYPE_KILL_BOSS, killer_role, killer_role->GetLevel(), m_monster_id, "World", NULL);
			}

			Role *top_hurt_role = m_ai->GetTopHurtRole();
			if (NULL != top_hurt_role)
			{
				gamelog::g_log_worldboss.printf(LL_INFO, "WorldBossDead::TopHurt monster_id[%d], scene_id[%d], pos[%d, %d], top_hurt[%d, %s]",
					m_monster_id, m_scene->GetSceneID(), m_posi.x, m_posi.y, top_hurt_role->GetUID(), top_hurt_role->GetName());
			}
		}
	}

	HuangchenghuizhanMgr::Instance().OnMonsterDie(this, killer_role);

	if (!m_scene->InStaticScene()) m_scene->OnTrigger(TRIGGER_COND_TYPE_MONSTER_DIE, killer_role, m_monster_id);
}

int Monster::GetHurtIncPercent(Character *target)
{
	int add_hurt_per = 0;

	const int cur_scene_id = m_scene->GetSceneID();

	if (Scene::IsBossFamilyScene(cur_scene_id) || Scene::IsActiveBossScene(cur_scene_id) || Scene::IsBossDongKuScene(cur_scene_id))
	{
		if (MonsterInitParam::MONSTER_TYPE_BOSS == this->GetMonsterType() && Obj::OBJ_TYPE_ROLE == target->GetObjType())
		{
			Role *target_role = static_cast<Role *>(target);
			int delta_level = this->GetLevel() - target_role->GetLevel();
			add_hurt_per = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossLevelSuppressionHurtIncPer(delta_level);
		}
	}

	return add_hurt_per;
}

bool Monster::IsWorldBossMonster()
{
	if (this->IsBossMonster() && MonsterInitParam::BOSS_TYPE_WORLD == m_boss_type)
	{
		return true;
	}

	return false;
}

// 强制死亡
void Monster::ForceSetDead(Role *role)
{
	if (this->IsAlive())
	{
		this->ActionStop();

		m_int_attrs.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP, 0);

		m_dead_time = 0;

		if (NULL != role)
		{
			this->OnDie(role->GetId());
		}

		if (NULL != m_generater) m_generater->MonsterDie(this);

		if (!m_scene->InStaticScene()) m_scene->OnTrigger(TRIGGER_COND_TYPE_MONSTER_DIE, NULL, m_monster_id);
	}
}

// 复活
void Monster::ReAlive()
{
	if (!this->IsAlive())
	{
		Attribute blood = m_int_attrs.GetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
		ChangeHp(&blood, true);
	}
}

bool Monster::ResetPos(Axis x, Axis y)
{
	if (this->MoveBySkill(x, y, m_dir, 0, false))
	{
		return true;
	}

	return false;
}

bool Monster::MoveBySkill(Axis _x, Axis _y, Dir _dir, Scalar distance, bool check_special_state)
{
	if (!this->CanBeCaptureBySkill())
	{
		return false;
	}

	return Character::MoveBySkill(_x, _y, _dir, distance, check_special_state);
}

// 设置怪物Buff
void Monster::SetBossMonsterBuff()
{
	if (this->IsWorldBossMonster())
	{
		m_effect_list.AddSpecialBuff(EBT_MIANYI_XUANYUN);
		m_effect_list.AddSpecialBuff(EBT_MIANYI_DINGSHEN);
		m_effect_list.AddSpecialBuff(EBT_MIANYI_CHENMO);
		m_effect_list.AddSpecialBuff(EBT_MIANYI_CHIHUAN);
	}
}

// 设置怪物初始方向相关参数
void Monster::SetMonsterInitDir(Dir dir, Scalar dis)
{
	m_dir = dir;
	m_dir_distance = dis;
	m_action_status = Character::ACTION_RUN;
}

// 出生点
const Posi & Monster::GetBirthPosi()
{
	if (NULL != m_ai) return m_ai->GetBirthPosi();
	return m_posi;
}

void Monster::RewardExpOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	if (0 != m_exp_reward)
	{
		int add_exp = m_exp_reward;
		int add_percent = 0;
		if (1 == member_count)
		{
			add_percent = 30;
		}
		else if (2 == member_count)
		{
			add_percent = 60;
		}
		else if (3 == member_count)
		{
			add_percent = 100;
		}

		//float level_factor = GLOBALCONFIG->GetMonsterRewardLevelFactor(killer_role->GetLevel() - m_monster_level);

		if (NULL != m_scene->GetSpecialLogic())
		{
			add_exp = m_scene->GetSpecialLogic()->SpecialRecalcMonsterExp(killer_role, this, add_exp);
		}

		killer_role->AddExp(add_exp, "KillMonster", Role::EXP_ADD_REASON_KILL_MONSTER, NULL, add_percent);
	}
}

void Monster::RewardYuanliOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	if (m_yuanli_reward > 0)
	{
		if (m_scene->InStaticScene())
		{
			if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)
			{
				member_list[member_count ++] = killer_role; 

				for (int i = 0; i < member_count; i++)
				{
					if (NULL != member_list[i]) 
					{
						member_list[i]->AddYuanli(m_yuanli_reward, "KillMonster");
					}
				}
			}
		}
		else
		{
			if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)
			{
				member_list[member_count ++] = killer_role; 

				for (int i = 0; i < member_count; i++)
				{
					if (NULL != member_list[i]) 
					{
						int tmp_yuanli_rwd = m_yuanli_reward;

						if (NULL != m_scene->GetSpecialLogic())
						{
							tmp_yuanli_rwd = m_scene->GetSpecialLogic()->SpecialRecalcMonsterYuanli(member_list[i], this, tmp_yuanli_rwd);
						}

						member_list[i]->AddYuanli(tmp_yuanli_rwd, "KillMonster");
					}
				}
			}
		}
	}
}

void Monster::RewardIntimacyOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	const int INTIMACY_REWARD_MONSTER_LEVEL = GLOBALCONFIG->GetIntimacyRewardMonsterLevel();
	const int TEAM_INTIMACY_REWARD = GLOBALCONFIG->GetTeamIntimacyReward();
	int intimacy_reward = this->IsBossMonster() ? TEAM_INTIMACY_REWARD * 2 : TEAM_INTIMACY_REWARD;

	if (m_monster_level >= INTIMACY_REWARD_MONSTER_LEVEL && member_count > 0 && member_count < MAX_TEAM_MEMBER_NUM)
	{
		member_list[member_count ++] = killer_role;
		for (int i = 0; i < member_count - 1; i++)
		{
			for (int j = i + 1; j < member_count; j++)
			{
				if (NULL != member_list[i] && NULL != member_list[j])
				{
					FriendManager::IntimacyIncrease(member_list[i], member_list[j], intimacy_reward, "Team Kill Monster Add", true);
				}
			}
		}
	}
}

// 死亡掉落
void Monster::DropOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	if (NULL == killer_role)
	{
		return;
	}

	// 额外掉落，有时间间隔，且一定是谁杀给谁
	{
		if (m_scene->InStaticScene())
		{
			CommonDataParam *common_data = killer_role->GetCommonDataParam();
			if (static_cast<unsigned int>(EngineAdapter::Instance().Time()) >= common_data->next_extra_drop_timestamp)
			{
				UInt16 drop_id = LOGIC_CONFIG->GetDropExtendCfg().GetRandomExtraDropId(this->GetLevel());
				DROPPOOL->DropHelper(drop_id, m_scene, m_posi, killer_role->GetUserId(), killer_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);

				// 集字活动掉落
				if (RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ITEM_COLLECTION))
				{
					int drop_per = LOGIC_CONFIG->GetDropExtendCfg().GetRandomCollectCutPer(common_data->collect_drop_num);
					if (rand() % 10000 < drop_per)
					{
						drop_id = LOGIC_CONFIG->GetDropExtendCfg().GetRandomCollectExtraDropId(this->GetLevel());
						DROPPOOL->DropHelper(drop_id, m_scene, m_posi, killer_role->GetUserId(), killer_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
					}
				}

				// 集月饼掉落
				//if (RandActivityManager::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ITEM_COLLECTION_2))
				//{
				//	int drop_per = LOGIC_CONFIG->GetDropExtendCfg().GetRandomCollectSecondCutPer(common_data->collect_2_drop_num);
				//	if (rand() % 10000 < drop_per)
				//	{
				//		drop_id = LOGIC_CONFIG->GetDropExtendCfg().GetRandomCollectSecondExtraDropId(this->GetLevel());
				//		DROPPOOL->DropHelper(drop_id, m_scene, m_posi, killer_role->GetUserId(), killer_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
				//	}
				//}

				common_data->next_extra_drop_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + LOGIC_CONFIG->GetDropExtendCfg().GetOtherCfg()->extradrop_time_gap;
			}
		}
	}

	if (Scene::SCENE_TYPE_TEAM_EQUIPFB == m_scene->GetSceneType() ||
		Scene::SCENE_TYPE_TEAM_TOWERDEFEND == m_scene->GetSceneType())
	{
		int daycount_id = 0;
		int max_times = 0;

		if (Scene::SCENE_TYPE_TEAM_EQUIPFB == m_scene->GetSceneType())
		{
			daycount_id = DayCounter::DAYCOUNT_ID_TEAM_EQUIP_FB_JOIN_TIMES;
			max_times = LOGIC_CONFIG->GetTeamTowerDefendConfig().GetOtherCfg().free_join_times;
		}
		else if (Scene::SCENE_TYPE_TEAM_TOWERDEFEND == m_scene->GetSceneType())
		{
			daycount_id = DayCounter::DAYCOUNT_ID_TEAM_TOWERDEFEND_JOIN_TIMES;
			max_times = LOGIC_CONFIG->GetTeamTowerDefendConfig().GetOtherCfg().free_join_times;
		}

		if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)								// 组队副本里面只按最后一刀掉落 每人一份
		{
			// 外面传进来的是除自己外的队友
			member_list[member_count++] = killer_role;

			for (int i = 0; i < member_count; i++)
			{
				if (NULL != member_list[i])
				{
					// 判断要用大于，因为一进去就扣除次数
					if (member_list[i]->GetDayCounter()->GetDayCount(daycount_id) > max_times) continue;

					for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
					{
						DROPPOOL->DropHelper(*it, m_scene, m_posi, member_list[i]->GetUserId(), member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
					}
				}
			}
		}
	}
	else if (Scene::SCENE_TYPE_CROSS_SHENWU_BOSS == m_scene->GetSceneType() && !m_dropid_list.empty())
	{
		if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)
		{
			member_list[member_count++] = killer_role;
		}

		for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (nullptr == member_list[i]) continue;

			const CrossShenwuBossOtherCfg &other_cfg = CrossShenwuBossConfig::Instance().GetOtherCfg();

			const int cur_weary_val = member_list[i]->GetRoleCross()->GetCrossShenwuBossWearyVal();
			const int buy_weary_val_limit = member_list[i]->GetRoleCross()->GetCrossShenwuBossBuyWearyValLimit();

			if (cur_weary_val >= buy_weary_val_limit + other_cfg.free_weary_val_limit) continue;

			// 消耗
			member_list[i]->GetRoleCross()->AddCrossShenwuBossWearyVal(1);

			// 给予
			for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
			{
				DROPPOOL->DropHelper(*it, m_scene, m_posi, member_list[i]->GetUserId(), member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
			}
		}
	}
	else  if (Scene::SCENE_TYPE_CROSS_TIANJIANG_BOSS == m_scene->GetSceneType() && !m_dropid_list.empty())
	{
		if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)
		{
			member_list[member_count++] = killer_role;
		}

		for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (nullptr == member_list[i]) continue;

			const CrossTianjiangBossLayerConfig *layer_cfg = CrossTianjiangBossConfig::Instance().GetLayerCfg(m_scene->GetSceneID());
			if (nullptr != layer_cfg && layer_cfg->angry_val_limit > 0)
			{
				const int angry_val = member_list[i]->GetRoleCross()->GetCrossTianjiangBossAngryVal();
				if (angry_val >= layer_cfg->angry_val_limit)
				{
					continue;
				}
			}

			// 必须有消耗
			const CrossTianjiangMonsterConfig *monster_cfg = CrossTianjiangBossConfig::Instance().GetMonsterCfg(m_monster_id);
			if (nullptr == monster_cfg) continue;

			killer_role->GetRoleCross()->AddCrossTianjiangBossAngryVal(monster_cfg->add_angry_val);

			// 给予
			for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
			{
				DROPPOOL->DropHelper(*it, m_scene, m_posi, member_list[i]->GetUserId(), member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
			}
		}
	}
	else if (Scene::SCENE_TYPE_BABY_BOSS == m_scene->GetSceneType() && !m_dropid_list.empty())
	{
		if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)
		{
			member_list[member_count++] = killer_role;
		}

		for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
		{
			if (nullptr == member_list[i]) continue;

			CommonDataParam *common_p = member_list[i]->GetCommonDataParam();

			const BabyBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBabyBossConfig().GetOtherCfg();
			if (common_p->baby_boss_angry_value >= other_cfg.angry_value_limit)
			{
				continue;
			}

			// 消耗
			int add_value = LOGIC_CONFIG->GetBabyBossConfig().GetKillAngryValue(m_monster_id);
			if (add_value > 0)
			{
				common_p->baby_boss_angry_value += add_value;

				if (common_p->baby_boss_angry_value >= other_cfg.angry_value_limit)
				{
					common_p->baby_boss_kick_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + other_cfg.delay_kick_out_time;
				}

				BossFamilyManager::Instance().SendBabyBossRoleInfo(member_list[i]);
			}

			// 给予
			for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
			{
				DROPPOOL->DropHelper(*it, m_scene, m_posi, member_list[i]->GetUserId(), member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
			}
		}
	}
	else
	{
		int team_assign_mode = killer_role->GetTeamInfo()->GetMyTeamAssignMode();

		// 最后一刀，按队伍算，从每个掉落ID里掉落给随机某个人，可能有些人随机不到就得不到
		if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)								
		{
			member_list[member_count ++] = killer_role; 
		}

		//if (Scene::IsBossDongKuScene(m_scene->GetSceneID()))
		//{
		//	const std::map<int, MikuMonsterInfoCfg> &miku_monster_map = LOGIC_CONFIG->GetBossFaimlyConfig().GetMikuMonsterMap();
		//	if (miku_monster_map.find(m_monster_id) != miku_monster_map.end())
		//	{
		//		int temp_member_count = 0;
		//		for (int i = 0; i < member_count && member_count < MAX_TEAM_MEMBER_NUM && temp_member_count < MAX_TEAM_MEMBER_NUM; i++)
		//		{
		//			Role *temp_role = member_list[i];
		//			if (NULL != temp_role && temp_role->GetLevel() - this->GetLevel() < 200)
		//			{
		//				if (temp_member_count != i)
		//				{
		//					member_list[temp_member_count] = member_list[i];
		//				}

		//				++temp_member_count;
		//			}
		//		}

		//		member_count = temp_member_count;
		//	}
		//}

		for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
		{
			if (TEAM_ASSIGN_MODE_RANDOM == team_assign_mode || Scene::SCENE_TYPE_LOVERS_FB == m_scene->GetSceneType())
			{
				this->DropToRandRole(*it, member_count, member_list);
			}
			else
			{
				if (member_count > 0)
				{
					DROPPOOL->DropHelper(*it, m_scene, m_posi, killer_role->GetUserId(), killer_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
				}
			}
		}

		// 神格增加掉落概率
		{
			if (rand() % 100 <= killer_role->GetShengeSystem()->GetAddItemDropPercent())
			{
				if (m_dropid_list.size() > 0)
				{
					UInt16 drop_id = m_dropid_list[rand() % m_dropid_list.size()];

					if (TEAM_ASSIGN_MODE_RANDOM == team_assign_mode || Scene::SCENE_TYPE_LOVERS_FB == m_scene->GetSceneType())
					{
						this->DropToRandRole(drop_id, member_count, member_list);
					}
					else
					{
						DROPPOOL->DropHelper(drop_id, m_scene, m_posi, killer_role->GetUserId(), killer_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
					}
				}
			}
		}

		// 挂机活动多倍掉落 只给最后的击杀者 [因为里面只有小怪] [不能放底层函数调用 DropToRandRole]
		{
			this->GuaJiActivityExtraDrop(killer_role);
		}
	}

	if (this->IsBossMonster())
	{
		std::set<int> drop_role_set;
		drop_role_set.clear();

		// 伤害列表，按队伍算，从每个掉落ID里掉落给随机某个人，可能有些人随机不到就得不到
		if (!m_dps_dropid_list.empty() || !m_rand_dropid_list.empty())
		{
			RewarderUnit top_unit;
			RewarderUnit rand_unit_list[BOSS_RAND_REWARD_RAND_COUNT];

			UNSTD_STATIC_CHECK(MAX_TEAM_MEMBER_NUM == static_cast<int>(sizeof(top_unit.objid_list) / sizeof(top_unit.objid_list[0])));

			m_ai->GetTopHurtRewarder(&top_unit, rand_unit_list);

			{
				// dps第一名
				if (!m_dps_dropid_list.empty())
				{
					int top_member_count = 0;
					Role *top_member_list[MAX_TEAM_MEMBER_NUM] = {NULL};
					Role *top_role = NULL;

					int temp_top_member_count = 0;
					Role *temp_top_member_list[MAX_TEAM_MEMBER_NUM] = { NULL };

					Obj *top_obj = m_scene->GetObj(top_unit.objid_list[0]);
					if (NULL != top_obj && Obj::OBJ_TYPE_ROLE == top_obj->GetObjType())
					{
						top_role = (Role *)top_obj;

						TeamInfo *top_team_info = top_role->GetTeamInfo();
						if (top_team_info->InTeam())
						{
							temp_top_member_count = top_team_info->GetOtherMemberInTeam(temp_top_member_list, sizeof(temp_top_member_list) / sizeof(temp_top_member_list[0]));
						}

						if (temp_top_member_count >= 0 && temp_top_member_count < MAX_TEAM_MEMBER_NUM)
						{
							temp_top_member_list[temp_top_member_count++] = top_role;
						}

						for (int i = 0; i < temp_top_member_count && i < MAX_TEAM_MEMBER_NUM; i++)
						{
							Role *temp_role = temp_top_member_list[i];
							if (NULL != temp_role)
							{
								// 策划需求，击杀打宝、活跃、洞窟boss比自身低200级不会掉落道具 --独钓
								//if (Scene::IsDabaoBossScene(m_scene->GetSceneID()) || Scene::IsActiveBossScene(m_scene->GetSceneID()) || Scene::IsBossDongKuScene(m_scene->GetSceneID()))
								//{
								//	if (temp_role->GetLevel() - this->GetLevel() > 200) continue;
								//}

								if (Scene::IsBossDongKuScene(m_scene->GetSceneID()))
								{
									CommonDataParam *common_p = temp_role->GetCommonDataParam();
									const BossFamilyOtherCfg &bossfamily_othercfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();

									if (common_p->miku_boss_weary >= bossfamily_othercfg.weary_upper_limit)
									{
										continue;
									}
								}

								// 奇遇boss限制次数
								if (LOGIC_CONFIG->GetJinglingAdvantageCfg().IsJingLingAdvantageBoss(m_monster_id))
								{
									const JinglingAdvantageOtherCfg *cfg = LOGIC_CONFIG->GetJinglingAdvantageCfg().GetJinglingAdvantageOtherCfg();
									if (nullptr != cfg)
									{
										if (temp_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGLING_ADVANTAGE_BOSS_KILL_COUNT) >= cfg->boss_max_drop_times)
										{
											temp_role->NoticeNum(errornum::EN_JINGLING_ADVANTAGE_BOSS_LIMIT);
											continue;
										}
										else
										{
											temp_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_JINGLING_ADVANTAGE_BOSS_KILL_COUNT);
										}
									}
								}

								if (top_member_count >= 0 && top_member_count < MAX_TEAM_MEMBER_NUM)
								{
									top_member_list[top_member_count++] = temp_role;
								}
							}
						}
					}

					if (NULL != top_role)
					{
						if (Scene::SCENE_TYPE_CROSS_SHENWU_BOSS == m_scene->GetSceneType())
						{
							for (int i = 0; i < temp_top_member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
							{
								if (nullptr == temp_top_member_list[i]) continue;

								const CrossShenwuBossOtherCfg &other_cfg = CrossShenwuBossConfig::Instance().GetOtherCfg();

								const int cur_weary_val = temp_top_member_list[i]->GetRoleCross()->GetCrossShenwuBossWearyVal();
								const int buy_weary_val_limit = temp_top_member_list[i]->GetRoleCross()->GetCrossShenwuBossBuyWearyValLimit();

								if (cur_weary_val >= buy_weary_val_limit + other_cfg.free_weary_val_limit) continue;

								// 消耗
								temp_top_member_list[i]->GetRoleCross()->AddCrossShenwuBossWearyVal(1);

								// 给予
								for (std::vector<UInt16>::iterator it = m_dps_dropid_list.begin(); it != m_dps_dropid_list.end(); ++it)
								{
									DROPPOOL->DropHelper(*it, m_scene, m_posi, temp_top_member_list[i]->GetUserId(), temp_top_member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
								}
							}
						}
						else  if (Scene::SCENE_TYPE_CROSS_TIANJIANG_BOSS == m_scene->GetSceneType())
						{
							for (int i = 0; i < temp_top_member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
							{
								if (nullptr == temp_top_member_list[i]) continue;

								const CrossTianjiangBossLayerConfig *layer_cfg = CrossTianjiangBossConfig::Instance().GetLayerCfg(m_scene->GetSceneID());
								if (nullptr != layer_cfg && layer_cfg->angry_val_limit > 0)
								{
									const int angry_val = temp_top_member_list[i]->GetRoleCross()->GetCrossTianjiangBossAngryVal();
									if (angry_val >= layer_cfg->angry_val_limit)
									{
										continue;
									}
								}

								// 必须有消耗
								const CrossTianjiangMonsterConfig *monster_cfg = CrossTianjiangBossConfig::Instance().GetMonsterCfg(m_monster_id);
								if (nullptr == monster_cfg) continue;

								temp_top_member_list[i]->GetRoleCross()->AddCrossTianjiangBossAngryVal(monster_cfg->add_angry_val);

								// 给予
								for (std::vector<UInt16>::iterator it = m_dps_dropid_list.begin(); it != m_dps_dropid_list.end(); ++it)
								{
									DROPPOOL->DropHelper(*it, m_scene, m_posi, temp_top_member_list[i]->GetUserId(), temp_top_member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
								}
							}
						}
						else if (Scene::SCENE_TYPE_BABY_BOSS == m_scene->GetSceneType())
						{
							for (int i = 0; i < temp_top_member_count && i < MAX_TEAM_MEMBER_NUM; ++i)
							{
								if (nullptr == temp_top_member_list[i]) continue;

								CommonDataParam *common_p = temp_top_member_list[i]->GetCommonDataParam();

								const BabyBossOtherCfg &other_cfg = LOGIC_CONFIG->GetBabyBossConfig().GetOtherCfg();
								if (common_p->baby_boss_angry_value >= other_cfg.angry_value_limit)
								{
									continue;
								}

								// 消耗
								int add_value = LOGIC_CONFIG->GetBabyBossConfig().GetKillAngryValue(m_monster_id);
								if (add_value > 0)
								{
									common_p->baby_boss_angry_value += add_value;

									if (common_p->baby_boss_angry_value >= other_cfg.angry_value_limit)
									{
										common_p->baby_boss_kick_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + other_cfg.delay_kick_out_time;
									}

									BossFamilyManager::Instance().SendBabyBossRoleInfo(temp_top_member_list[i]);
								}

								// 给予
								for (std::vector<UInt16>::iterator it = m_dps_dropid_list.begin(); it != m_dps_dropid_list.end(); ++it)
								{
									DROPPOOL->DropHelper(*it, m_scene, m_posi, temp_top_member_list[i]->GetUserId(), temp_top_member_list[i]->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
								}
							}
						}
						else
						{
							int team_assign_mode = top_role->GetTeamInfo()->GetMyTeamAssignMode();

							for (std::vector<UInt16>::iterator it = m_dps_dropid_list.begin(); it != m_dps_dropid_list.end(); ++it)
							{
								if (TEAM_ASSIGN_MODE_RANDOM == team_assign_mode)
								{
									int drop_role_uid = this->DropToRandRole(*it, top_member_count, top_member_list);
									if (0 != drop_role_uid)
									{
										drop_role_set.insert(drop_role_uid);
									}
								}
								else
								{
									if (top_member_count > 0)
									{
										DROPPOOL->DropHelper(*it, m_scene, m_posi, top_role->GetUserId(), top_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
										drop_role_set.insert(top_role->GetUID());
									}
								}
							}

							for (int i = 0; i < top_member_count && i < MAX_TEAM_MEMBER_NUM; i++)
							{
								Role *temp_role = top_member_list[i];
								if (NULL != temp_role)
								{
									if (drop_role_set.find(temp_role->GetUID()) == drop_role_set.end()) continue;

									CommonDataParam *common_p = temp_role->GetCommonDataParam();
									if (NULL == common_p) break;

									if (m_scene->IsBossDongKuScene(m_scene->GetSceneID()))
									{
										const BossFamilyOtherCfg &bossfamily_othercfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
										common_p->miku_boss_weary += bossfamily_othercfg.kill_add_weary;

										BossFamilyManager::Instance().SendMikuBossInfo(temp_role);
										BossFamilyManager::Instance().SendBossRoleInfo(temp_role);
									}
									else if (m_scene->IsDabaoBossScene(m_scene->GetSceneID()))
									{
										const BossFamilyOtherCfg &cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetBossFamilyOtherCfg();
										common_p->dabao_angry_value += cfg.kill_boss_value;
										BossFamilyManager::Instance().SendDabaoBossInfo(temp_role);
									}
									else if (m_scene->IsXianjieBossScene(m_scene->GetSceneID()))
									{

									}
									//else if (m_scene->IsActiveBossScene(m_scene->GetSceneID()))
									//{
									//	const ActiveBossInfoCfg * active_boss_info_cfg = LOGIC_CONFIG->GetBossFaimlyConfig().GetActiveBossInfo(this->GetMonsterId());
									//	if (NULL != active_boss_info_cfg)
									//	{
									//		common_p->active_angry_value += active_boss_info_cfg->add_weary;
									//		BossFamilyManager::Instance().SendActiveBossInfo(temp_role);
									//	}
									//}
								}
							}
						}				
					}
				}
			}

			{
				// 随机名次
				if (!m_rand_dropid_list.empty())
				{
					for (int rand_unit_idx = 0; rand_unit_idx < BOSS_RAND_REWARD_RAND_COUNT; ++ rand_unit_idx)
					{
						int rand_member_count = 0;
						Role *rand_member_list[MAX_TEAM_MEMBER_NUM] = {NULL};

						Obj *tmp_obj = m_scene->GetObj(rand_unit_list[rand_unit_idx].objid_list[0]);
						if (NULL != tmp_obj && Obj::OBJ_TYPE_ROLE == tmp_obj->GetObjType())
						{
							Role *tmp_role = (Role *)tmp_obj;

							TeamInfo *rand_team_info = tmp_role->GetTeamInfo();
							if (rand_team_info->InTeam())
							{
								rand_member_count = rand_team_info->GetOtherMemberInTeam(rand_member_list, sizeof(rand_member_list) / sizeof(rand_member_list[0]));
							}

							if (rand_member_count >= 0 && rand_member_count < MAX_TEAM_MEMBER_NUM)								
							{
								rand_member_list[rand_member_count ++] = tmp_role; 
							}

							int team_assign_mode = tmp_role->GetTeamInfo()->GetMyTeamAssignMode();

							for (std::vector<UInt16>::iterator it = m_rand_dropid_list.begin(); it != m_rand_dropid_list.end(); ++it)
							{
								if (TEAM_ASSIGN_MODE_RANDOM == team_assign_mode)
								{
								 	this->DropToRandRole(*it, rand_member_count, rand_member_list);
								}
								else
								{
									DROPPOOL->DropHelper(*it, m_scene, m_posi, tmp_role->GetUserId(), tmp_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
								}
							}
						}
					}
				}						
			}
		}
	}
}

// 死亡铜币掉落
void Monster::DropMoneyOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	if (m_drop_money_count <= 0) 
	{
		return;
	}

	int rand_val = rand() % 100;
	if (rand_val >= m_drop_money_prob)
	{
		return;
	}

	if (m_drop_money_count >= 10000)
	{
		if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM)								
		{
			member_list[member_count ++] = killer_role; 
		}

		int piles = 4 + (rand() % 2);
		int base_money = m_drop_money_count / piles;

		for (int i = 0; i < piles; ++i)
		{
			int min_money = (int)(base_money * 0.8);
			int max_money = (int)(base_money * 1.2);

			int money = base_money;

			if (max_money - min_money + 1 > 0)
			{
				money = min_money + rand() % (max_money - min_money + 1);
			}

			if (member_count > 0 && member_count <= MAX_TEAM_MEMBER_NUM && money > 0)
			{
				int rand_val = rand() % member_count;

				Role *role = member_list[rand_val];
				if (NULL != role)
				{
					DROPPOOL->DropToHelper(m_scene, COIN_ITEM_ID, 1, true, money, m_posi, role->GetUserId(), m_monster_id, this->IsLogDrop(), false, false, &m_drop_index);
				}
			}
		}
	}
	else
	{
		if (NULL != killer_role)
		{
			int min_money = (int)(m_drop_money_count * 0.8);
			int max_money = (int)(m_drop_money_count * 1.2);

			int money = m_drop_money_count;

			if (max_money - min_money + 1 > 0)
			{
				money = min_money + rand() % (max_money - min_money + 1);
			}

			DROPPOOL->DropToHelper(m_scene, COIN_ITEM_ID, 1, true, money, m_posi, killer_role->GetUserId(), m_monster_id, this->IsLogDrop(), false, false, &m_drop_index);
		}
	}
}

// 死亡事件
void Monster::EventOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	EventHandler::Instance().OnKillerRoleKillMonster(killer_role, this);
	EventHandler::Instance().OnKillerTeamKillMonster(killer_role, this);

	{
		for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; i++) 
		{
			if (NULL != member_list[i])
			{
				EventHandler::Instance().OnKillMonster(member_list[i], m_scene->GetSceneID(), m_posi, m_monster_id, m_monster_level);
				EventHandler::Instance().OnKillerTeamKillMonster(killer_role, this);

				m_monster_hurter_map.erase(member_list[i]->GetId());
			}
		}
	}

	{
		for (MonsterHurterMapIt it = m_monster_hurter_map.begin(), end = m_monster_hurter_map.end(); it != end; ++ it)
		{
			Obj *attacker_obj = m_scene->GetObj(it->first);
			if (NULL != attacker_obj && Obj::OBJ_TYPE_ROLE == attacker_obj->GetObjType())
			{
				Role *attacker_role = (Role*)attacker_obj;
				if (attacker_role->GetUserId() == it->second)
				{
					EventHandler::Instance().OnKillMonster(attacker_role, m_scene->GetSceneID(), m_posi, m_monster_id, m_monster_level);
				}
			}
		}
	}

	m_monster_hurter_map.clear();
}

// 死亡通知
void Monster::NoticeOnDead(Role *killer_role, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	if (m_die_notice && this->IsBossMonster())
	{
		if (m_scene->InStaticScene())
		{
			int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_kill_common_scene_boss, 
				(int)UidToInt(killer_role->GetUserId()), killer_role->GetName(), (int)killer_role->GetCamp(), m_name);
			if (len > 0) 
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
		else 
		{
			int all_name_len = 0; static char all_name_str[256] = {0};
			{
				char member_name_str[64] = {0};

				if (member_count >= 0 && member_count < MAX_TEAM_MEMBER_NUM) member_list[member_count++] = killer_role;
				for (int i = 0; i < member_count && i < MAX_TEAM_MEMBER_NUM; i++)
				{
					if (NULL != member_list[i])
					{
						int namelen = SNPRINTF(member_name_str, sizeof(member_name_str), "{r;%d;%s;%d} ", 
							(int)UidToInt(member_list[i]->GetUserId()), member_list[i]->GetName(), (int)member_list[i]->GetCamp());
						if (namelen > 0 && all_name_len < (int)sizeof(all_name_str) - 1)
						{
							STRNCPY(all_name_str + all_name_len, member_name_str, sizeof(all_name_str) - all_name_len);
							all_name_len += namelen;
						}
					}
				}
			}
			all_name_str[sizeof(all_name_str) - 1] = 0;

			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_kill_fb_boss, all_name_str, m_name);
			if (sendlen > 0) 
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}
}

// 是否特殊掉落
bool Monster::IsDropSpecial()
{
	bool is_drop = false;

	return is_drop;
}

// 同步死亡信息
void Monster::SyncDeadInfo()
{
	UNSTD_STATIC_CHECK(73 == Scene::SCENE_TYPE_COUNT);

	if (Scene::IsPersonalScene(m_scene->GetSceneType(), m_scene->GetSceneID()) || 
		Scene::IsTeamScene(m_scene->GetSceneType(), m_scene->GetSceneID()) || 
		Scene::IsGuildScene(m_scene->GetSceneType(), m_scene->GetSceneID()))
	{
		static Protocol::SCSceneMonsterDie smd;
		smd.obj_id = m_obj_id;
		smd.monster_id = m_monster_id;
		smd.monster_key = m_monster_key;
		m_scene->SendToRole((const char*)&smd, sizeof(smd));
	}
}

// 掉落到随机玩家上
int Monster::DropToRandRole(UInt16 dropid, int member_count, Role *member_list[MAX_TEAM_MEMBER_NUM])
{
	if (member_count > 0 && member_count <= MAX_TEAM_MEMBER_NUM)
	{
		int rand_val = rand() % member_count;

		Role *role = member_list[rand_val];
		if (NULL != role)
		{
			DROPPOOL->DropHelper(dropid, m_scene, m_posi, role->GetUserId(), role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);

			// 无论是击杀、dps、随机 只要是获得掉落，那么在有仙盟幸运的情况下，都检查是否再掉落
			// 仅仅针对仙盟副本 防止出错
			if (Scene::SCENE_TYPE_GUILD_FB == m_scene->GetSceneType())
			{
				this->GuildFbLuckyExtraDrop(role, dropid);
			}

			return role->GetUID();
		}
	}

	return 0;
}

// 非杀死的掉落
void Monster::DropNoKiller()
{
	for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
	{
		DROPPOOL->DropHelper(*it, m_scene, m_posi, INVALID_USER_ID, 0, m_monster_id, this->IsLogDrop(), false, &m_drop_index);
	}
}

// 检查拥有者是否还活着
void Monster::CheckOwnerAlive()
{
	if (NULL != m_scene && INVALID_OBJ_ID != m_owner_monster_objid)
	{
		Obj *owner_obj = m_scene->GetObj(m_owner_monster_objid);
		if (NULL != owner_obj && Obj::OBJ_TYPE_MONSTER == owner_obj->GetObjType())
		{
			Monster *owner_monster = (Monster *)owner_obj;
			if (owner_monster->GetMonsterKey() == m_owner_monster_key && owner_monster->IsAlive() &&
				NULL != owner_monster->GetMonsterAI() && owner_monster->GetMonsterAI()->IsFighting())
			{
				return;
			}
		}

		this->ForceSetDead();
	}
}

// 挂机活动的额外掉落
void Monster::GuaJiActivityExtraDrop(Role *drop_role)
{
	if (NULL == drop_role)
	{
		return;
	}

	int reward_extra_times = 0;
	if (ActivityShadow::Instance().IsGuaJiActivityExtraReward(drop_role, &reward_extra_times))
	{
		for (int i = 0; i < reward_extra_times && i < 5; i++) // 容错 担心策划配置异常 最多给它5次
		{
			for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
			{
				DROPPOOL->DropHelper(*it, m_scene, m_posi, drop_role->GetUserId(), drop_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
			}
		}
	}
}

// 公会Boss额外掉落
void Monster::GuildBossLuckyExtraDrop(Role *drop_role)
{
	if (NULL == drop_role)
	{
		return;
	}

	for (std::vector<UInt16>::iterator it = m_dropid_list.begin(); it != m_dropid_list.end(); ++it)
	{
		DROPPOOL->DropHelper(*it, m_scene, m_posi, drop_role->GetUserId(), drop_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
	}
}

// 公会副本额外掉落
void Monster::GuildFbLuckyExtraDrop(Role *drop_role, int dropid)
{
	if (NULL == drop_role || dropid <= 0)
	{
		return;
	}

	int guildfb_lucky_dropfactor = LOGIC_CONFIG->GetGuildConfig().GetGuildLuckyFactor(drop_role->GetGuildLuckyColor(), GUILD_LUCKY_FACTOR_TYPE_FBDROP);
	if (rand() % 100 < guildfb_lucky_dropfactor)
	{
		DROPPOOL->DropHelper(dropid, m_scene, m_posi, drop_role->GetUserId(), drop_role->GetProf(), m_monster_id, this->IsLogDrop(), false, &m_drop_index);
	}
}


