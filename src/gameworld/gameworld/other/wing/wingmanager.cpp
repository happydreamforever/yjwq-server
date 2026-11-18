#include "wingmanager.hpp"
#include "gamelog.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "servercommon/errornum.h"
#include "protocal/msgwing.hpp"
#include "wingconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/joinlimitconfig.hpp"
#include "config/shuxingdanconfig.hpp"
#include "other/event/eventhandler.hpp"
#include "servercommon/vipdef.hpp"
#include "other/wing/wingfunction.hpp"
#include "globalconfig/globalconfig.h"
#include "other/camp/campconfig.hpp"
#include "serverlogic.h"
#include "effect/skilleffect/effectbuff.hpp"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "task/taskrecorder.h"
#include "other/capability/capability.hpp"
#include "other/xunzhang/xunzhangmanager.hpp"
#include "other/zhibao/zhibaomanager.hpp"
#include "other/chinesezodiac/chinesezodiac.hpp"
#include "other/imgfuling/imgfuling.hpp"
#include "servercommon/imgfulingdef.hpp"
#include "global/challengefield/challengefieldconfig.hpp"
#include "global/challengefield/challengefield.hpp"
#include "gameworld/config/sharedconfig/sharedconfig.h"
#include "gameworld/task/newtaskmanager.h"
#include "other/dressingroom/dressingroomconfig.hpp"
#include "other/dressingroom/dressingroommgr.hpp"
#include "other/xianzunka/xianzunka.hpp"
#include "other/jinjiesys/jinjiesysfunchelper.hpp"
#include "other/jinjiesysreward/jinjiesysrewardmgr.hpp"

WingManager::WingManager()
: m_role(NULL), m_other_capability(0), m_skill_shouhu_loss_effect_time(0), m_skill_shouhu_count(0)
{

}

WingManager::~WingManager()
{

}

void WingManager::Init(Role *role, const WingParam &wing_param)
{
	m_role = role;
	m_wing_param = wing_param;

	if (!m_wing_param.IsWingActived())
	{
		unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
		unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
		int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

		const FunOpenUnit *wing_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_WING);

		if (nullptr != wing_open_cfg && opengame_day >= wing_open_cfg->opengame_day)
		{
			if (m_role->GetTaskRecorder()->IsFinished(wing_open_cfg->task_id) || m_role->GetLevel() >= wing_open_cfg->role_level)
			{
				WingFunction::ActiveWing(m_role, false);
			}
		}
	}

	if (wing_param.old_grade_bless_val != 0)
	{
		m_wing_param.grade_bless_val = wing_param.old_grade_bless_val;
		m_wing_param.old_grade_bless_val = 0;
	}

	//修正等级，等级不可能为负的
	for (int i = 0; i <= WingParam::MAX_SPECIAL_IMAGE_ID; ++i)
	{
		if (m_wing_param.special_img_grade_list[i] < 0)
		{
			m_wing_param.special_img_grade_list[i] = 0;
		}
	}
}

void WingManager::OnLogin()
{
	this->OnChallengeFieldRankInfo(ChallengeField::Instance().GetRoleRewardRankPos(m_role->GetUID()));
}

void WingManager::GetOtherInitParam(WingParam *param)
{
	*param = m_wing_param;
}

void WingManager::GetRoleAppearance(RoleAppearance *appearance)
{
	if (NULL != appearance)
	{
		appearance->wing_used_imageid = m_wing_param.temporary_imageid > 0 ? m_wing_param.temporary_imageid : m_wing_param.used_imageid;
	}
}

void WingManager::OnRoleLevelChange(int level)
{
	m_wing_param.level = level;

	if (m_wing_param.IsWingActived())
	{
		this->SendWingInfo();
	}
}

void WingManager::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		if (!m_wing_param.IsWingActived())
		{
			unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
			unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
			int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

			const FunOpenUnit *wing_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_WING);

			if (nullptr != wing_open_cfg && opengame_day >= wing_open_cfg->opengame_day)
			{
				if (m_role->GetLevel() >= wing_open_cfg->role_level || m_role->GetTaskRecorder()->IsFinished(wing_open_cfg->task_id))
				{
					WingFunction::ActiveWing(m_role);
				}
			}
		}
	}
}

void WingManager::Update(time_t now_second)
{
	if (0 != m_wing_param.clear_upgrade_timestamp && now_second > m_wing_param.clear_upgrade_timestamp)
	{
		m_wing_param.grade_bless_val = 0;
		m_wing_param.clear_upgrade_timestamp = 0;
		this->SendWingInfo();
	}

	if (0 != m_wing_param.temporary_imageid_invalid_time && static_cast<unsigned int>(now_second) > m_wing_param.temporary_imageid_invalid_time)
	{
		if (0 != m_wing_param.temporary_imageid_has_select)
		{
			m_wing_param.temporary_imageid = 0;
			m_wing_param.temporary_imageid_has_select = 0;
			m_role->RefreshApperance(true);
			this->SendWingInfo();
		}
	}
}

// 受击技能特效
void WingManager::OnAttack(ObjID attacker, UInt16 skill_id, Attribute &delta_hp, bool from_skill)
{
	if (!m_role->IsAlive())
	{
		return;
	}

	unsigned long long now_time_ms = ServerLogic::GetInstServerLogic()->GetLocalTimeMs();

	// 守护
	static const int SKILL_ID0 = 0;
	UNSTD_STATIC_CHECK(WingParam::SKILL_COUNT > SKILL_ID0);
	if (m_wing_param.skill_level_list[SKILL_ID0] > 0)
	{
		const WingSkillConifg *skill_cfg = LOGIC_CONFIG->GetWingConfig().GetSkillCfg(SKILL_ID0, m_wing_param.skill_level_list[SKILL_ID0]);
		if (NULL != skill_cfg)
		{
			if (m_skill_shouhu_count > 0 && now_time_ms < m_skill_shouhu_loss_effect_time)
			{
				delta_hp -= (int)(delta_hp * (skill_cfg->param_c * ROLE_ATTR_PER));
				--m_skill_shouhu_count;
			}
			else if (now_time_ms > m_wing_param.skill_last_colddown_time[SKILL_ID0])
			{
				m_skill_shouhu_count = 0;
				m_skill_shouhu_loss_effect_time = 0;

				int current_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
				int max_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);

				if(current_hp < max_hp * (skill_cfg->param_a * ROLE_ATTR_PER))
				{
					m_wing_param.skill_last_colddown_time[SKILL_ID0] = now_time_ms + skill_cfg->param_d;
					m_skill_shouhu_loss_effect_time = now_time_ms + 30000;
					m_skill_shouhu_count = skill_cfg->param_b;

					delta_hp -= (int)(delta_hp * (skill_cfg->param_c * ROLE_ATTR_PER));

					EffectSpecialState *effect_state = new EffectSpecialState(m_role->GetId(), 0, 2000, EBT_WING_SHOUHU, 1);
					effect_state->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
					m_role->AddEffect(effect_state);

					--m_skill_shouhu_count;
				}
			}
		}
	}
	
	// 风盾
	static const int SKILL_ID2 = 2;
	UNSTD_STATIC_CHECK(WingParam::SKILL_COUNT > SKILL_ID2);
	if (m_wing_param.skill_level_list[SKILL_ID2] > 0 && now_time_ms > m_wing_param.skill_last_colddown_time[SKILL_ID2])
	{
		const WingSkillConifg *skill_cfg = LOGIC_CONFIG->GetWingConfig().GetSkillCfg(SKILL_ID2, m_wing_param.skill_level_list[SKILL_ID2]);
		if (NULL != skill_cfg)
		{
			if (-delta_hp > m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP) * (skill_cfg->param_a * ROLE_ATTR_PER))
			{
				m_wing_param.skill_last_colddown_time[SKILL_ID2] = now_time_ms + skill_cfg->param_d;
				// 自身加防
				EffectBuff *effect_buff = new EffectBuff(m_role->GetId(), SKILL_ID2, skill_cfg->param_c, 1);
				effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect_buff->AddFangYuEffect(skill_cfg->param_b);
				effect_buff->SetClientEffectType(EffectBase::ECT_UPGRADE_WING_FENGDUN);
				m_role->AddEffect(effect_buff);

				EffectSpecialState *effect_state = new EffectSpecialState(m_role->GetId(), SKILL_ID2 , skill_cfg->param_c, EBT_WING_FENGDUN, 1);
				effect_state->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				m_role->AddEffect(effect_state);
			}
		}
	}

	// 结界
	static const int SKILL_ID3 = 3;
	UNSTD_STATIC_CHECK(WingParam::SKILL_COUNT > SKILL_ID3);
	if (m_wing_param.skill_level_list[SKILL_ID3] > 0 && now_time_ms > m_wing_param.skill_last_colddown_time[SKILL_ID3])
	{
		const WingSkillConifg *skill_cfg = LOGIC_CONFIG->GetWingConfig().GetSkillCfg(SKILL_ID3,m_wing_param.skill_level_list[SKILL_ID3]);
		if (NULL != skill_cfg)
		{
			if (rand() % 10000 < skill_cfg->param_a)
			{
				m_wing_param.skill_last_colddown_time[SKILL_ID3] = now_time_ms + skill_cfg->param_d;

				// 自身伤害减免
				EffectBuff *effect_buff = new EffectBuff(m_role->GetId(), SKILL_ID3, skill_cfg->param_c, 1);
				effect_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				effect_buff->AddAttrEffect(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_MIANSHANG, skill_cfg->param_b , skill_cfg->param_b);
				effect_buff->SetClientEffectType(EffectBase::ECT_UPGRADE_WING_JIEJIE);
				m_role->AddEffect(effect_buff);

				EffectSpecialState *effect_state = new EffectSpecialState(m_role->GetId(), SKILL_ID3 , skill_cfg->param_c, EBT_WING_JIEJIE, 1);
				effect_state->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
				m_role->AddEffect(effect_state);
			}
		}
	}
}

void WingManager::SendWingInfo()
{
	Protocol::SCWingInfo mi;
	mi.wing_level = m_wing_param.level;
	mi.grade = m_wing_param.grade;
	mi.grade_bless_val = m_wing_param.grade_bless_val;
	mi.clear_upgrade_time = m_wing_param.clear_upgrade_timestamp;
	mi.used_imageid = m_wing_param.used_imageid;
	mi.active_image_flag = m_wing_param.active_image_flag;
	mi.shuxingdan_count = m_wing_param.shuxingdan_count;
	mi.chengzhangdan_count = m_wing_param.chengzhangdan_count;
	mi.active_special_image_flag = m_wing_param.active_special_image_flag;
	mi.temporary_imageid = m_wing_param.temporary_imageid;
	mi.temporary_imageid_has_select = m_wing_param.temporary_imageid_has_select;
	mi.temporary_imageid_invalid_time = m_wing_param.temporary_imageid_invalid_time;
	mi.star_level = m_wing_param.star_level;
	mi.equip_skill_level = m_wing_param.equip_skill_level;
	memcpy(mi.equip_level_list, m_wing_param.equip_level_list, sizeof(mi.equip_level_list));
	memcpy(mi.skill_level_list, m_wing_param.skill_level_list, sizeof(mi.skill_level_list));
	memcpy(mi.special_img_grade_list, m_wing_param.special_img_grade_list, sizeof(mi.special_img_grade_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&mi, sizeof(mi));
}

int WingManager::GetWingAppeID()
{
	return m_wing_param.temporary_imageid > 0 ? m_wing_param.temporary_imageid : m_wing_param.used_imageid;
}

bool WingManager::ActiveImage(int imageid, bool recalc)
{
	if (imageid <= 0 || imageid >= WingParam::MAX_IMAGE_ID) return false;

	m_wing_param.ActiveImage(imageid);

	if (recalc)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
	}

	return true;
}

bool WingManager::UseImage(int imageid)
{
	if (imageid < SPECIAL_IMG_START_ID)
	{
		if (!m_wing_param.IsImageActive(imageid))
		{
			m_role->NoticeNum(errornum::EN_WING_IMG_NOT_ACTIVE);
			return false;
		}
	}
	else
	{
		if (!m_wing_param.IsSpecialImageActive(imageid - SPECIAL_IMG_START_ID))
		{
			m_role->NoticeNum(errornum::EN_WING_IMG_NOT_ACTIVE);
			return false;
		}
	}

	m_wing_param.used_imageid = imageid;

	if (0 != m_wing_param.temporary_imageid)
	{
		m_wing_param.temporary_imageid = 0;
	}

	m_role->RefreshApperance(true);

	this->SendWingInfo();

	return true;
}

bool WingManager::UnUseImage(int imageid)
{
	if (imageid != m_wing_param.used_imageid)
	{
		return false;
	}

	m_wing_param.used_imageid = 0;

	m_role->RefreshApperance(true);

	this->SendWingInfo();

	return true;
}

bool WingManager::ActiveSpecialImage(int imageid, bool is_notify)
{
	if (0 != (m_wing_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SPECIAL_IMG_ALREADY_ACTIVE);
		}

		return false;
	}

	const WingSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetWingConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	m_wing_param.active_special_image_flag |= (LL_ONE_BIT << imageid);
	m_role->GetImgFuling()->OnPutOnImg(JINGJIE_TYPE_WING, imageid);
	++m_wing_param.special_img_grade_list[imageid];
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_WING, imageid, true);
	JinjiesysFuncHelper::Instance().OnActiveSpecialImg(m_role, JINJIE_TYPE_WING, imageid);

	this->UseImage(SPECIAL_IMG_START_ID + imageid);

	return true;
}

bool WingManager::UnActiveSpecialImage(int imageid)
{
	if (0 == (m_wing_param.active_special_image_flag & (LL_ONE_BIT << imageid)))
	{
		return false;
	}

	const WingSpecialImgCfg *cfg_item = LOGIC_CONFIG->GetWingConfig().GetSpecialImgCfg(imageid);
	if (NULL == cfg_item)
	{
		return false;
	}

	int temp_flag = ~(1 << imageid);
	m_wing_param.active_special_image_flag &= temp_flag;

	if (imageid >= 0 && imageid <= WingParam::MAX_SPECIAL_IMAGE_ID)
	{
		m_wing_param.special_img_grade_list[imageid] = 0;
	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
	m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_WING, imageid, false);

	if (this->UnUseImage(SPECIAL_IMG_START_ID + imageid))
	{
		this->UseImage(1); //默认再给一个
	}

	return true;
}

void WingManager::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		double rate = 0.0;						// 属性加成万分比

		CharIntAttrs other_per_add_attr;

		{
			// 等级加成
			const WingLevelConfig *level_cfg = LOGIC_CONFIG->GetWingConfig().GetLevelConfig(m_wing_param.level);
			if (NULL != level_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += level_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += level_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += level_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += level_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += level_cfg->shanbi;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += level_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += level_cfg->jianren;
			}
		}

		{
			CharIntAttrs grade_attrs;

			// 阶数加成  
			const WingGradeConfig * grade_config = LOGIC_CONFIG->GetWingConfig().GetGradeConfig(m_wing_param.grade);
			if (NULL != grade_config)
			{
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += grade_config->maxhp;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += grade_config->gongji;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += grade_config->fangyu;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += grade_config->mingzhong;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += grade_config->shanbi;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += grade_config->baoji;
				grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += grade_config->jianren;

				// 祝福值加成
				if (m_wing_param.grade_bless_val > 0)
				{
					const WingGradeConfig * next_grade_config = LOGIC_CONFIG->GetWingConfig().GetGradeConfig(m_wing_param.grade + 1);
					const WingGradeConfig * curr_grade_config = LOGIC_CONFIG->GetWingConfig().GetGradeConfig(m_wing_param.grade);
					if (NULL != next_grade_config && NULL != curr_grade_config && curr_grade_config->bless_val_limit > 0)
					{
						double rate = (((double)m_wing_param.grade_bless_val) / curr_grade_config->bless_val_limit) * (next_grade_config->bless_addition * ROLE_ATTR_PER);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)((next_grade_config->maxhp - grade_config->maxhp) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)((next_grade_config->gongji - grade_config->gongji) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)((next_grade_config->fangyu - grade_config->fangyu) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)((next_grade_config->mingzhong - grade_config->mingzhong) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)((next_grade_config->shanbi - grade_config->shanbi) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)((next_grade_config->baoji - grade_config->baoji) * rate);
						grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)((next_grade_config->jianren - grade_config->jianren) * rate);
					}
				}
			}

			// 特殊形象万分比
			int special_img_per_add = JinjieSysRewardMgr::Instance().GetJinjieSpecialImgExtraAddPer(m_role, JINJIE_TYPE_WING);
			if (special_img_per_add > 0)
			{
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * ROLE_ATTR_PER * special_img_per_add);
				other_per_add_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)(grade_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * ROLE_ATTR_PER * special_img_per_add);
			}

			// 仙尊卡加成
			{
				const int add_grade_attrs_per = m_role->GetXianZunKa()->GetAddWingGradeAttrsPer();
				for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_BEGIN; i < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAX; ++i)
				{
					if (CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED == i) continue;

					grade_attrs.m_attrs[i] += static_cast<Attribute>(grade_attrs.m_attrs[i] * ROLE_ATTR_PER * add_grade_attrs_per);
				}
			}

			m_attrs_add.Add(grade_attrs.m_attrs);
		}

		//{
		//	// 星级加成  
		//	const WingUpStarExpCfg * star_level_config = LOGIC_CONFIG->GetWingConfig().GetUpStarExpCfg(m_wing_param.star_level);
		//	if (NULL != star_level_config) 
		//	{
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += star_level_config->maxhp;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += star_level_config->gongji;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += star_level_config->fangyu;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += star_level_config->mingzhong;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += star_level_config->shanbi;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += star_level_config->baoji;
		//		m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += star_level_config->jianren;
		//	}
		//}

		{
			// 羽翼装备
			int active_equip_grade = LOGIC_CONFIG->GetWingConfig().GetActiveEquipGrade();
			if (active_equip_grade <= m_wing_param.grade)
			{
				for (int i = 0; i < WingParam::EQUIP_COUNT; ++i)
				{
					const WingEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetWingConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_wing_param.old_equip_level_list[i];
						if (level > 0 && level < old_equip_cfg->max_level)
						{
							rate += old_equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
				for (int i = 0; i < WingParam::EQUIP_COUNT; ++i)
				{
					const WingEquipConifg *equip_cfg = LOGIC_CONFIG->GetWingConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_wing_param.equip_level_list[i];
						if (level > 0 && level < equip_cfg->max_level)
						{
							rate += equip_cfg->level_cfg[level].add_percent;
						}
					}
				}
			}

			{
				// 至宝加成
				rate += m_role->GetZhiBaoManager()->GetWingAddPer();

				// 勋章加成
				rate += m_role->GetXunZhangManager()->GetWingAddPer();

				// 星座星魂加成
				int xinhun_add_per = 0;
				m_role->GetChineseZodiac()->GetXingHunTotalAddPer(NULL, &xinhun_add_per, NULL, NULL, NULL, NULL, NULL);
				rate += xinhun_add_per;

				// 成长丹加成，只对阶数和等级属性有效
				// 			if (m_wing_param.chengzhangdan_count > 0)
				// 			{
				// 				int percent = LOGIC_CONFIG->GetWingConfig().GetChengZhangDanPercent() * m_wing_param.chengzhangdan_count;
				// 				if (percent > 0)
				// 				{
				// 					rate += percent;
				// 				}
				// 			}
			}

			rate *= ROLE_ATTR_PER;
			if (rate > 0)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * rate);
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (Attribute)(m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * rate);
			}

			if (active_equip_grade <= m_wing_param.grade)
			{
				for (int i = 0; i < WingParam::EQUIP_COUNT; ++i)
				{
					const WingEquipConifg *old_equip_cfg = LOGIC_CONFIG->GetWingConfig().GetOldEquipCfg(i);
					if (NULL != old_equip_cfg)
					{
						int level = m_wing_param.old_equip_level_list[i];
						if (level > 0 && level < old_equip_cfg->max_level)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += old_equip_cfg->level_cfg[level].maxhp;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += old_equip_cfg->level_cfg[level].gongji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += old_equip_cfg->level_cfg[level].fangyu;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += old_equip_cfg->level_cfg[level].mingzhong;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += old_equip_cfg->level_cfg[level].shanbi;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += old_equip_cfg->level_cfg[level].baoji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += old_equip_cfg->level_cfg[level].jianren;
						}
					}
				}

				for (int i = 0; i < WingParam::EQUIP_COUNT; ++i)
				{
					const WingEquipConifg *equip_cfg = LOGIC_CONFIG->GetWingConfig().GetEquipCfg(i);
					if (NULL != equip_cfg)
					{
						int level = m_wing_param.equip_level_list[i];
						if (level > 0 && level < equip_cfg->max_level)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += equip_cfg->level_cfg[level].maxhp;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += equip_cfg->level_cfg[level].gongji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += equip_cfg->level_cfg[level].fangyu;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += equip_cfg->level_cfg[level].mingzhong;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += equip_cfg->level_cfg[level].shanbi;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += equip_cfg->level_cfg[level].baoji;
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += equip_cfg->level_cfg[level].jianren;
						}
					}
				}
			}
		}

		{
			// 特殊形象
			for (int i = 0; i <= WingParam::MAX_SPECIAL_IMAGE_ID; ++i)
			{
				if (0 != (m_wing_param.active_special_image_flag & (LL_ONE_BIT << i)))
				{
					// 特殊形象进阶
					const int grade = m_wing_param.special_img_grade_list[i];

					const WingSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetWingConfig().GetSpecialImgUpgradeCfg(i, grade);
					if (NULL != upgrade_cfg)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += upgrade_cfg->maxhp;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += upgrade_cfg->gongji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += upgrade_cfg->fangyu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += upgrade_cfg->mingzhong;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += upgrade_cfg->shanbi;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += upgrade_cfg->baoji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += upgrade_cfg->jianren;
					}
				}
			}
		}

		{
			// 属性丹
			if (m_wing_param.shuxingdan_count > 0)
			{
				const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_WING, 0);
				if (NULL != cfg_item)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * m_wing_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * m_wing_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * m_wing_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * m_wing_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * m_wing_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * m_wing_param.shuxingdan_count;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * m_wing_param.shuxingdan_count;
				}
			}
		}

		{
			// 技能属性
			for (int i = 0; i < WingParam::SKILL_COUNT; i++)
			{
				if (m_wing_param.skill_level_list[i] > 0)
				{
					const WingSkillConifg *skill_cfg = LOGIC_CONFIG->GetWingConfig().GetSkillCfg(i, m_wing_param.skill_level_list[i]);
					if (NULL != skill_cfg)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += skill_cfg->maxhp;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += skill_cfg->gongji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += skill_cfg->fangyu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += skill_cfg->mingzhong;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += skill_cfg->shanbi;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += skill_cfg->baoji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += skill_cfg->jianren;
						m_other_capability += skill_cfg->capability;
					}
				}
			}
		}

		// 阶数百分比加成
		{
			const WingOtherConfig &other_cfg = LOGIC_CONFIG->GetWingConfig().GetOtherCfg();

			if (m_wing_param.grade >= other_cfg.extra_attrs_per_grade && other_cfg.extra_attrs_per > 0)
			{
				for (int i = CharIntAttrs::BASE_CHARINTATTR_TYPE_BEGIN; i < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAX; ++i)
				{
					m_attrs_add.m_attrs[i] += static_cast<Attribute>(m_attrs_add.m_attrs[i] * ROLE_ATTR_PER * other_cfg.extra_attrs_per);
				}
			}
		}

		// 其他百分比属性加成，与上面的全属性加成加算
		{
			m_attrs_add.AddAttrs(&other_per_add_attr);
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_WING, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_WING, m_other_capability);

	m_wing_param.capability = m_role->GetCapability()->GetRoleCapability(CAPABILITY_TYPE_WING);

	base_add.Add(m_attrs_add.m_attrs);
}

WingParam * WingManager::GetWingParam()
{
	return &m_wing_param;
}

void WingManager::PrintWing(const char *reason, int param1, int param2, int param3, int param4, int param5)
{
	UNSTD_STATIC_CHECK(4 == WingParam::EQUIP_COUNT);
	UNSTD_STATIC_CHECK(4 == WingParam::SKILL_COUNT);

	gamelog::g_log_wing.printf(LL_INFO, "Wing role(%d,%s) %s(%d,%d,%d,%d,%d) "
		"level:%d, grade:%d,%d, used_imageid:%d shuxingdan_count:%d chengzhangdan_count:%d, image_flag:%d, special_image_flag:%d"
		"equip_level_list:%d, %d, %d, %d"
		"skill_level_list:%d, %d, %d, %d",
		m_role->GetUID(), m_role->GetName(),
		reason, param1, param2, param3, param4, param5,
		(int)m_wing_param.level,
		(int)m_wing_param.grade, (int)m_wing_param.grade_bless_val,
		(int)m_wing_param.used_imageid,
		(int)m_wing_param.shuxingdan_count, (int)m_wing_param.chengzhangdan_count,
		(int)m_wing_param.active_image_flag, (int)m_wing_param.active_special_image_flag,
		(int)m_wing_param.equip_level_list[0], (int)m_wing_param.equip_level_list[1], (int)m_wing_param.equip_level_list[2], (int)m_wing_param.equip_level_list[3],
		(int)m_wing_param.skill_level_list[0], (int)m_wing_param.skill_level_list[1], (int)m_wing_param.skill_level_list[2], (int)m_wing_param.skill_level_list[3]);
}

void WingManager::OnCompleteTask(TaskID task_id)
{
	if (m_wing_param.IsWingActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *wing_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_WING);

	if (nullptr != wing_open_cfg && opengame_day >= wing_open_cfg->opengame_day && wing_open_cfg->task_id == task_id)
	{
		WingFunction::ActiveWing(m_role);
	}
}

void WingManager::OnRoleUpLevel(int level)
{
	if (m_wing_param.IsWingActived()) return;

	unsigned int now = (unsigned int)EngineAdapter::Instance().Time();
	unsigned int opengame_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	int opengame_day = GetDayIndex(opengame_timestamp, now) + 1;

	const FunOpenUnit *wing_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_WING);

	if (nullptr != wing_open_cfg && opengame_day >= wing_open_cfg->opengame_day && level >= wing_open_cfg->role_level)
	{
		WingFunction::ActiveWing(m_role);
	}
}

bool WingManager::OnUseShuxingdan(int slot_idx, int use_count)
{
	const WingGradeConfig *grade_cfg = LOGIC_CONFIG->GetWingConfig().GetGradeConfig(m_wing_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_WING_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= WingParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_wing_param.IsSpecialImageActive(i))
			continue;

		const WingSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetWingConfig().GetSpecialImgUpgradeCfg(i,m_wing_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->shuxingdan_count;
		}
	}

	if (m_wing_param.shuxingdan_count + use_count > grade_cfg->shuxingdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_WING_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_WING, 0);
	if (NULL == cfg_item)
	{
		return false;
	}

	if (m_wing_param.shuxingdan_count + use_count > cfg_item->use_limit_num)
	{
		m_role->NoticeNum(errornum::EN_WING_SHUXINGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_wing_param.shuxingdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
	this->SendWingInfo();

	return true;
}

bool WingManager::OnUseChengzhangdan(int use_count)
{
	const WingGradeConfig *grade_cfg = LOGIC_CONFIG->GetWingConfig().GetGradeConfig(m_wing_param.grade);
	if (NULL == grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	int special_img_add_count = 0;
	for (int i = 0;i <= WingParam::MAX_SPECIAL_IMAGE_ID; i++)
	{
		if (!m_wing_param.IsSpecialImageActive(i))
			continue;

		const WingSpecialImgUpgradeCfg *special_img_grade_cfg = LOGIC_CONFIG->GetWingConfig().GetSpecialImgUpgradeCfg(i,m_wing_param.special_img_grade_list[i]);
		if (NULL != special_img_grade_cfg)
		{
			special_img_add_count += special_img_grade_cfg->chengzhangdan_count;
		}
	}

	if (m_wing_param.chengzhangdan_count + use_count > grade_cfg->chengzhangdan_limit + special_img_add_count)
	{
		m_role->NoticeNum(errornum::EN_CHENGZHANGDAN_USE_LIMIT_NUM);
		return false;
	}

	m_wing_param.chengzhangdan_count += use_count;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_WING);
	this->SendWingInfo();

	return true;
}

bool WingManager::UseTemporaryImage(int imageid)
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (0 != m_wing_param.temporary_imageid_invalid_time && now_sec > m_wing_param.temporary_imageid_invalid_time)
	{
		m_role->NoticeNum(errornum::EN_WING_TEMPORARY_IMAGE_TIME_LIMIT);
		return false;
	}

	if(0 != imageid && 0 != m_wing_param.temporary_imageid_has_select && imageid != m_wing_param.temporary_imageid_has_select)
	{
		return false;
	}

	m_wing_param.temporary_imageid = imageid;

	if (0 != imageid && 0 == m_wing_param.temporary_imageid_has_select)
	{
		m_wing_param.temporary_imageid_has_select = imageid;
	}

	if (0 != imageid && 0 == m_wing_param.temporary_imageid_invalid_time)
	{
		m_wing_param.temporary_imageid_invalid_time = now_sec + LOGIC_CONFIG->GetWingConfig().GetTemporaryImageValidTime();
	}

	m_role->RefreshApperance(true);

	this->SendWingInfo();

	return true;
}

int WingManager::RefreshWingMinEquipLevel()
{
	int min = m_wing_param.equip_level_list[0];

	for (int i = 1; i < WingParam::EQUIP_COUNT; ++i)
	{
		min = m_wing_param.equip_level_list[i] < min ? m_wing_param.equip_level_list[i] : min;
	}

	return min;
}


void WingManager::OnChallengeFieldRankInfo(int rank_pos)
{
	int image_id = LOGIC_CONFIG->GetChallengeFieldCfg().GetRankTopRewardWingID();

	if(image_id < 0)
	{
		return;
	}

	//第一名，没激活的才激活，非第一名则去掉
	if(0 == rank_pos && !m_wing_param.IsSpecialImageActive(image_id))
	{
		this->ActiveSpecialImage(image_id);
	}
	else if (0 != rank_pos)
	{
		this->UnActiveSpecialImage(image_id);
	}
}

