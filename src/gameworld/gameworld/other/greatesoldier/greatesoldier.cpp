
#include "greatesoldier.hpp"
#include "greatesoldierconfig.hpp"
#include "gamecommon.h"
#include "protocal/msggreatesoldier.h"
#include "effect/skilleffect/effectbianshen.hpp"
#include "config/logicconfigmanager.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "gameworld/other/event/eventhandler.hpp"
#include "other/chinesezodiac/chinesezodiacconfig.hpp"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"
#include "other/capability/capability.hpp"
#include "task/taskrecorder.h"
#include "item/knapsack.h"
#include "world.h"
#include "other/specialappearance/specialappearance.hpp"
#include "config/shuxingdanconfig.hpp"
#include "other/talent/talent.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "config/joinlimitconfig.hpp"

void GreateSoldier::InitParam(const GreateSoldierParam &param)
{
	m_param = param;

	m_skill.Init(m_role, this);

	this->CheckSystemOpenTimestamp();
}


void GreateSoldier::OnRoleLogin(unsigned int last_logout_time)
{
	unsigned int now_second = (unsigned int)EngineAdapter::Instance().Time();

	// 检查变身结束时间
	{
		auto &bianshen_end_time = m_param.other_param.bianshen_end_timestamp;
		if (bianshen_end_time > 0 && now_second >= bianshen_end_time)
		{
			bianshen_end_time = 0;
			m_param.other_param.cur_used_seq = -1;
			// 变身结束后设置变身冷却时间
			m_param.other_param.bianshen_cd = GREATE_SOLDIER_CFG().GetOtherCfg().bianshen_cd_s * 1000;

			this->CheckActiveSkill();
		}
	}

	// 检查变身CD
	{
		auto offline_time_s = now_second - last_logout_time;

		unsigned int cd = m_param.other_param.bianshen_cd;
		if (cd < offline_time_s * 1000)
		{
			cd = 0;
		}
		else
		{
			cd -= offline_time_s * 1000;
		}

		m_param.other_param.bianshen_cd = (int)cd;
	}
}


void GreateSoldier::OnRoleLogout()
{
}

void GreateSoldier::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		// 各个名将属性
		for (int i = 0; i < ARRAY_ITEM_COUNT(m_param.item_param.item_list); ++i)
		{
			auto item_info = &m_param.item_param.item_list[i];

			if (!item_info->HasActive())
			{
				continue;
			}

			{
				// grade
				auto greate_soldier_cfg = GREATE_SOLDIER_CFG().GetGreateSoldierCfg(i);
				if (nullptr != greate_soldier_cfg)
				{
					auto grade_per = GREATE_SOLDIER_CFG().GetGradeRate(item_info->grade) * ROLE_ATTR_PER;
					if (grade_per > 0)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<int>(greate_soldier_cfg->maxhp * grade_per);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<int>(greate_soldier_cfg->gongji * grade_per);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<int>(greate_soldier_cfg->fangyu * grade_per);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<int>(greate_soldier_cfg->mingzhong * grade_per);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<int>(greate_soldier_cfg->shanbi * grade_per);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<int>(greate_soldier_cfg->baoji * grade_per);
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<int>(greate_soldier_cfg->jianren * grade_per);
					}
				}
			}

			{
				// 等级
				auto greate_soldier_color = GREATE_SOLDIER_CFG().GetGreateSoldierColor(i);
				auto level_cfg = GREATE_SOLDIER_CFG().GetLevelCfg(greate_soldier_color, item_info->level);
				if (nullptr != level_cfg)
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
				// 属性丹
				if (item_info->guangwu > 0)
				{
					const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_GREATE_SOLDIER_GUANGWU, 0);
					if (NULL != cfg_item)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * item_info->guangwu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * item_info->guangwu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * item_info->guangwu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * item_info->guangwu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * item_info->guangwu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * item_info->guangwu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * item_info->guangwu;
					}
				}

				if (item_info->fazhen > 0)
				{
					const ShuxingdanItemConfig *cfg_item = LOGIC_CONFIG->GetShuxingdanCfg().GetShuxingdanItem(SHUXINGDAN_TYPE_GREATE_SOLDIER_FAZHEN, 0);
					if (NULL != cfg_item)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg_item->maxhp * item_info->fazhen;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg_item->gongji * item_info->fazhen;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg_item->fangyu * item_info->fazhen;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg_item->mingzhong * item_info->fazhen;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg_item->shanbi * item_info->fazhen;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg_item->baoji * item_info->fazhen;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg_item->jianren * item_info->fazhen;
					}
				}
			}
		}
	}

	base_add.Add(m_attrs_add.m_attrs);

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_GREATE_SOLDIER, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_GREATE_SOLDIER, m_other_capability);
}

void GreateSoldier::Update(time_t now_second, unsigned long interval)
{
	// 检查变身CD
	auto &bianshen_cd = m_param.other_param.bianshen_cd;
	if (bianshen_cd > 0)
	{
		bianshen_cd -= (int)interval;
		if (bianshen_cd < 0)
		{
			bianshen_cd = 0;
		}
	}

	// 检查变身结束时间
	auto &bianshen_end_time = m_param.other_param.bianshen_end_timestamp;
	if (bianshen_end_time > 0 && now_second >= bianshen_end_time)
	{
		bianshen_end_time = 0;
		m_param.other_param.cur_used_seq = -1;
		m_param.other_param.bianshen_cd = GREATE_SOLDIER_CFG().GetOtherCfg().bianshen_cd_s * 1000;

		this->CheckActiveSkill();
		this->SendOtherInfo();
	}

}

void GreateSoldier::OnDayChange(UInt32 old_dayid, UInt32 now_dayid)
{
	if (old_dayid == now_dayid)
	{
		return;
	}

	m_param.other_param.has_dailyfirst_draw_ten = 0;
}

bool GreateSoldier::IsActive(int seq)
{
	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		return false;
	}

	auto item_info = &m_param.item_param.item_list[seq];

	return item_info->HasActive();
}

void GreateSoldier::UnActive(int seq)
{
	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		return;
	}

	auto item_info = &m_param.item_param.item_list[seq];
	item_info->grade = 0;

	this->SendItemInfo(seq);

	return;
}

void GreateSoldier::GmClearBianshenCD()
{
	m_param.other_param.bianshen_cd = 0;
	this->SendOtherInfo();
}

void GreateSoldier::OnSetMainSlot(int seq)
{
	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	auto item_info = &m_param.item_param.item_list[seq];
	if (!item_info->HasActive())
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
		return;
	}

	m_param.other_param.main_slot_seq = seq;

	this->SendOtherInfo();
}

bool GreateSoldier::OnGradeUp(int seq)
{
	/*
	 * 升级请求
	 * 从0 -> 1即为激活
	 */

	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return false;
	}

	auto item_info = &m_param.item_param.item_list[seq];

	if (item_info->grade >= GREATE_SOLDIER_GRADE_MAX_COUNT || !GREATE_SOLDIER_CFG().IsValidGreateSoldierGrade(item_info->grade + 1))
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_MAX_GRADE);
		return false;
	}

	auto greate_soldier_cfg = GREATE_SOLDIER_CFG().GetGreateSoldierCfg(seq);
	if (nullptr == greate_soldier_cfg)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return false;
	}

	// 消耗
	if (!m_role->GetKnapsack()->ConsumeItem(greate_soldier_cfg->item_id, 1, __FUNCTION__))
	{
		m_role->NoticeItemLack(greate_soldier_cfg->item_id, 1);
		return false;
	}

	// 升级
	auto old_grade = item_info->grade;
	++item_info->grade;

	if (0 == old_grade)
	{
		if (greate_soldier_cfg->is_broadcast)
		{
			int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_convershop_guild_notice,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), greate_soldier_cfg->name);

			if (len > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_ROLL);
			}
		}

		this->CheckSpecialImgCanActive();
	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GREATE_SOLDIER);

	item_info->unactive_timestamp = 0;

	this->SendItemInfo(seq);

	EventHandler::Instance().OnGreteSoldierUpGrade(m_role, seq, item_info->grade);

	gamelog::g_log_greate_soldier.printf(LL_INFO, "%s, role_id: %d, role_name: %s, grade: %d -> %d", __FUNCTION__, m_role->GetUID(), m_role->GetName(),
		old_grade, item_info->grade);

	return true;
}

bool GreateSoldier::OnLevelUp(int seq, short is_auto_buy)
{
	/*
	* 升级请求
	* 从0 -> 1即为激活
	*/

	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return false;
	}

	auto item_info = &m_param.item_param.item_list[seq];
	if(!item_info->HasActive())
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
		return false;
	}

	if (item_info->level >= GREATE_SOLDIER_LEVEL_MAX_COUNT || !GREATE_SOLDIER_CFG().IsValidGreateSoldierLevel(item_info->level + 1))
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_MAX_LEVEL);
		return false;
	}

	auto color = GREATE_SOLDIER_CFG().GetGreateSoldierColor(seq);
	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierColor(color))
	{
		return false;
	}

	auto level_cfg = GREATE_SOLDIER_CFG().GetLevelCfg(color, item_info->level);
	if (nullptr == level_cfg)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();
	{
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = level_cfg->item_id;
		stuff_list[0].num = level_cfg->item_num;
		stuff_list[0].buyable = (0 != is_auto_buy) ? true : false;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
		{
			return false;
		}

		// 绑元和非绑只消耗其中一种, 绑元优先
		bool is_use_bind_gold = false;

		if (consume_list.need_bind_gold_num > 0)
		{
			is_use_bind_gold = true;
		}
		if (is_use_bind_gold && !m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(consume_list.need_bind_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}

		if (!is_use_bind_gold && consume_list.need_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_list.need_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
		{
			return false;
		}

		if (is_use_bind_gold && !m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_bind_gold_num, __FUNCTION__))
		{
			return false;
		}
		if (!is_use_bind_gold && consume_list.need_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_list.need_gold_num, __FUNCTION__))
		{
			return false;
		}
	}

	// 升级
	auto old_level = item_info->level;
	auto old_cur_level_exp = item_info->cur_level_exp;

	item_info->cur_level_exp += level_cfg->add_exp;
	if(item_info->cur_level_exp >= level_cfg->need_exp)
	{
		item_info->cur_level_exp -= level_cfg->need_exp;
		++item_info->level;
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GREATE_SOLDIER);

		this->CheckSmallGoalActive();
	}

	this->SendItemInfo(seq);

	gamelog::g_log_greate_soldier.printf(LL_INFO, "%s, role_id: %d, role_name: %s, level: %d %d -> %d %d", __FUNCTION__, m_role->GetUID(), m_role->GetName(),
		old_level, old_cur_level_exp, item_info->level, item_info->cur_level_exp);

	return true;
}

bool GreateSoldier::OnGuangwuLevelUp(int seq)
{
	/*
	* 升级请求
	*/

	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return false;
	}

	auto item_info = &m_param.item_param.item_list[seq];
	if (!item_info->HasActive())
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
		return false;
	}

	if (item_info->guangwu >= GREATE_SOLDIER_GUANGWU_MAX_COUNT)
	{
		m_role->NoticeNum(errornum::EN_LEVEL_LIMIT);
		return false;
	}

	auto color = GREATE_SOLDIER_CFG().GetGreateSoldierColor(seq);
	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierColor(color))
	{
		return false;
	}

	ItemID item_id = GREATE_SOLDIER_CFG().GetGuangwuShuxingdanID();
	if(NULL == ITEMPOOL->GetItem(item_id))
	{
		return false;
	}

	// 消耗
	if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, __FUNCTION__))
	{
		m_role->NoticeItemLack(item_id, 1);
		return false;
	}

	// 升级
	auto old_guangwu = item_info->guangwu;

	++item_info->guangwu;
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GREATE_SOLDIER);
	this->SendItemInfo(seq);

	gamelog::g_log_greate_soldier.printf(LL_INFO, "%s, role_id: %d, role_name: %s, guangwu : %d -> %d", __FUNCTION__, m_role->GetUID(), m_role->GetName(),
		old_guangwu, item_info->guangwu);

	return true;
}


bool GreateSoldier::OnFazhenLevelUp(int seq)
{
	/*
	* 升级请求
	*/

	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return false;
	}

	auto item_info = &m_param.item_param.item_list[seq];
	if (!item_info->HasActive())
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
		return false;
	}

	if (item_info->fazhen >= GREATE_SOLDIER_FAZHEN_MAX_COUNT)
	{
		m_role->NoticeNum(errornum::EN_LEVEL_LIMIT);
		return false;
	}

	auto color = GREATE_SOLDIER_CFG().GetGreateSoldierColor(seq);
	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierColor(color))
	{
		return false;
	}

	ItemID item_id = GREATE_SOLDIER_CFG().GetFazhenShuxingdanID();
	if (NULL == ITEMPOOL->GetItem(item_id))
	{
		return false;
	}

	// 消耗
	if (!m_role->GetKnapsack()->ConsumeItem(item_id, 1, __FUNCTION__))
	{
		m_role->NoticeItemLack(item_id, 1);
		return false;
	}

	// 升级
	auto old_fazhen = item_info->fazhen;

	++item_info->fazhen;
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GREATE_SOLDIER);

	this->SendItemInfo(seq);

	gamelog::g_log_greate_soldier.printf(LL_INFO, "%s, role_id: %d, role_name: %s, fazhen: %d -> %d", __FUNCTION__, m_role->GetUID(), m_role->GetName(),
		old_fazhen, item_info->fazhen);

	return true;
}



void GreateSoldier::OnBianshen()
{
	/*
	 * 变身
	 * 当前正在变身，无法变身
	 * 变身有cd，cd未到不能变身
	 * 变身有时间限制
	 * 在变身时间内，拥有名将的形象，可使用名将的主动技能，能触发名将的被动技能
	 */

	const char *func_name = "GreateSoldier::OnBianshen";

	int seq = m_param.other_param.main_slot_seq;

	if (!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	auto greate_soldier_cfg = GREATE_SOLDIER_CFG().GetGreateSoldierCfg(seq);
	if (nullptr == greate_soldier_cfg)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return;
	}

	auto item_info = &m_param.item_param.item_list[seq];
	if (!item_info->HasActive())
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
		return;
	}

	if (this->IsBianshenStatus() || m_role->GetEffectList()->GetBianshenEffect())
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_OPERA_ILLEGAL_IN_BIANSHEN);
		return;
	}

	auto real_cd = m_param.other_param.bianshen_cd - m_bianshen_cd_reduce_s * 1000;
	if (real_cd < 0)
	{
		real_cd = 0;
	}

	if (real_cd > 0)
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_BIANSHEN_CD);
		return;
	}

	// 变身
	m_param.other_param.cur_used_seq = seq;

	m_param.other_param.bianshen_end_timestamp = (unsigned int)EngineAdapter::Instance().Time() + GREATE_SOLDIER_CFG().GetOtherCfg().bianshen_duration_s;

	auto old_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
	this->CheckActiveSkill();
	auto new_hp = m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);

	// 加上加成的血量
	if (new_hp > old_hp && m_role->IsAlive())
	{
		int change_val = new_hp - old_hp;
		m_role->ChangeHp(&change_val, true);
	}

	{
		auto image_id = greate_soldier_cfg->image_id;

		const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(m_param.cur_used_special_img_id);
		if (special_img_cfg != nullptr)
		{
			image_id = special_img_cfg->special_img_res_id;
		}

		auto end_time = m_param.other_param.bianshen_end_timestamp;
		auto is_broadcast = true;
		m_role->GetSpecialAppearance()->SetGreateSoldierAppearance(image_id, end_time, is_broadcast);
	}


	this->SendOtherInfo();

	gamelog::g_log_greate_soldier.printf(LL_INFO, "%s, role_id: %d, role_name: %s, seq: %d", func_name, m_role->GetUID(), m_role->GetName(), seq);
}

void GreateSoldier::CheckSystemOpenTimestamp()
{
	if (m_param.system_open_timestamp != 0)
	{
		return;
	}

	bool is_active = false;

	for (int i = 0; i < GREATE_SOLDIER_MAX_COUNT; ++i)
	{
		if (m_param.item_param.item_list[i].grade > 0)
		{
			is_active = true;
			break;
		}
	}

	// 如果激活过的，则设置开启时间
	if (is_active)
	{
		unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		int max_day_interval = 0;

		for (int i = 0; i < GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX; ++i)
		{
			const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(i);
			if (special_img_cfg != NULL)
			{
				if (special_img_cfg->system_open_day > max_day_interval)
				{
					max_day_interval = special_img_cfg->system_open_day;
				}
			}
		}

		if (now_second - SECOND_PER_DAY * max_day_interval > 0)
		{
			m_param.system_open_timestamp = now_second - (SECOND_PER_DAY * max_day_interval);
		}
	}
}

void GreateSoldier::CheckOpenSystem()
{
	if (0 != m_param.system_open_timestamp)
	{
		return;
	}

	int openserver_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_GREATE_SOLDIER);
	if (nullptr != fun_open_cfg && openserver_day >= fun_open_cfg->opengame_day)
	{
		if (m_role->GetLevel() >= fun_open_cfg->role_level || m_role->GetTaskRecorder()->IsFinished(fun_open_cfg->task_id))
		{
			m_param.system_open_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

			this->SendOtherInfo();
		}
	}
}

bool GreateSoldier::IsActiveSpecialImg(int special_img_id)
{
	if (special_img_id < 0 || special_img_id >= GREATE_SOLDIER_MAX_COUNT)
	{
		return false;
	}

	return 0 != (m_param.special_img_active_flag & (1 << special_img_id));
}

void GreateSoldier::OnActiveSpecialImg(int special_img_id)
{
	if (special_img_id <= 0 || special_img_id >= GREATE_SOLDIER_MAX_COUNT)
	{
		return;
	}

	const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(special_img_id);
	if (NULL == special_img_cfg)
	{
		return;
	}

	const unsigned int old_active_flag = m_param.special_img_active_flag;

	if ((m_param.special_img_active_flag & (1 << special_img_cfg->special_img_id)) != 0)
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_SPECIAL_HAS_ACTIVE);
		return;
	}

	if (m_role->GetKnapsack()->Count(special_img_cfg->active_item.item_id) < 1)
	{
		m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->ConsumeItem(special_img_cfg->active_item.item_id, 1, "GreateSoldier::OnActiveSpecialImg"))
	{
		return;
	}

	m_param.special_img_active_flag |= (1 << special_img_cfg->special_img_id);
	m_param.special_img_level_list[special_img_cfg->special_img_id] = 1;			// 激活等级为1

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GREATE_SOLDIER);

	this->SendOtherInfo();

	gamelog::g_log_greate_soldier.printf(LL_INFO, "GreateSoldier::OnActiveSpecialImg user:%d %s old_active_flag:%d now_active_flag:%d level:%d",
		m_role->GetUID(), m_role->GetName(), old_active_flag, m_param.special_img_active_flag, m_param.special_img_level_list[special_img_cfg->special_img_id]);
}

void GreateSoldier::OnFetchSpecialImgReward(int special_img_id)
{
	if (0 == (m_param.func_open_special_img_can_fetch_flag & (1 << special_img_id)))
	{
		m_role->NoticeNum(errornum::EN_REWARD_NOT_SATISFY);
		return;
	}

	if (0 != (m_param.func_open_special_img_fetch_flag & (1 << special_img_id)))
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(special_img_id);
	if (NULL == special_img_cfg)
	{
		return;
	}

	m_param.func_open_special_img_fetch_flag |= (1 << special_img_cfg->special_img_id);

	m_role->GetKnapsack()->Put(special_img_cfg->active_item, PUT_REASON_BUY_SPECIAL_GREATE_SOLDIER);

	this->SendOtherInfo();

	gamelog::g_log_greate_soldier.printf(LL_INFO, "GreateSoldier::OnFetchSpecialImgReward user:%d %s fetch_seq:%d",
		m_role->GetUID(), m_role->GetName(), special_img_id);
}

void GreateSoldier::OnBuySpecialImg(int special_img_id)
{
	if (special_img_id < 0 || special_img_id >= GREATE_SOLDIER_MAX_COUNT)
	{
		return;
	}

	const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(special_img_id);
	if (NULL == special_img_cfg)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(special_img_cfg->gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(special_img_cfg->gold_price, "GreateSoldier::OnBuySpecialGreateSoldier"))
	{
		return;
	}

	m_param.func_open_special_img_can_fetch_flag |= (1 << special_img_id);
	m_param.func_open_special_img_fetch_flag |= (1 << special_img_id);

	m_role->GetKnapsack()->Put(special_img_cfg->active_item, PUT_REASON_BUY_SPECIAL_GREATE_SOLDIER);

	this->SendOtherInfo();

	gamelog::g_log_greate_soldier.printf(LL_INFO, "GreateSoldier::OnBuySpecialGreateSoldier user:%d %s buy_seq:%d",
		m_role->GetUID(), m_role->GetName(), special_img_id);
}

void GreateSoldier::OnUplevelSpecialImg(int special_img_id)
{
	if (special_img_id < 0 || special_img_id >= GREATE_SOLDIER_MAX_COUNT)
	{
		return;
	}

	if (0 == (m_param.special_img_active_flag & (1 << special_img_id)))
	{
		m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
		return;
	}

	const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(special_img_id);
	if (NULL == special_img_cfg)
	{
		return;
	}

	if (m_role->GetKnapsack()->Count(special_img_cfg->active_item.item_id) < 1)
	{
		m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->ConsumeItem(special_img_cfg->active_item.item_id, 1, "GreateSoldier::OnSpecialImgUplevel"))
	{
		return;
	}

	++m_param.special_img_level_list[special_img_id];
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_GREATE_SOLDIER);

	this->SendOtherInfo();

	gamelog::g_log_greate_soldier.printf(LL_INFO, "GreateSoldier::OnSpecialImgUplevel user:%d %s to_level:%d",
		m_role->GetUID(), m_role->GetName(), m_param.special_img_level_list[special_img_id]);
}

void GreateSoldier::UseSpecialImg(int special_img_id)
{
	if (special_img_id > 0 && special_img_id < GREATE_SOLDIER_MAX_COUNT)
	{
		if (0 == (m_param.special_img_active_flag & (1 << special_img_id)))
		{
			m_role->NoticeNum(errornum::EN_GREATE_SOLDIER_NOT_AVTIVE);
			return;
		}

		m_param.cur_used_special_img_id = special_img_id;
	}
	else
	{
		m_param.cur_used_special_img_id = 0;
	}

	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (now_second < m_param.other_param.bianshen_end_timestamp)
	{
		int bianshen_res_id = 0;
		const GreateSoldierInfoConfig::CfgItem *soldier_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetGreateSoldierCfg(m_param.other_param.cur_used_seq);
		if (soldier_cfg != nullptr)
		{
			bianshen_res_id = soldier_cfg->image_id;
		}

		const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(m_param.cur_used_special_img_id);
		if (special_img_cfg != nullptr)
		{
			bianshen_res_id = special_img_cfg->special_img_res_id;
		}

		m_role->GetSpecialAppearance()->SetGreateSoldierAppearance(bianshen_res_id, m_param.other_param.bianshen_end_timestamp, true);
	}

	this->SendOtherInfo();
}

void GreateSoldier::OnBuySmallGoal()
{
	if (m_param.small_goal_active_flag > 0)
	{
		return;
	}

	if (m_param.small_goal_fetch_flag > 0)
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	const GreateSoldierOtherConfig &other_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetOtherCfg();
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(other_cfg.small_goal_gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(other_cfg.small_goal_gold_price, " GreateSoldier::OnBuySmallGoal"))
	{
		return;
	}

	m_param.small_goal_active_flag = 1;
	m_param.small_goal_fetch_flag = 1;
	m_role->GetKnapsack()->Put(other_cfg.small_goal_reward_item, PUT_REASON_GREATE_SOLDIER_SMALL_GOAL);

	this->SendOtherInfo();

	gamelog::g_log_greate_soldier.printf(LL_INFO, "GreateSoldier::OnBuySmallGoal user:%d %s active_flag:%d",
		m_role->GetUID(), m_role->GetName(), m_param.small_goal_active_flag);
}

void GreateSoldier::OnFetchSmallGoalReward()
{
	if (m_param.small_goal_active_flag <= 0)
	{
		m_role->NoticeNum(errornum::EN_REWARD_NOT_SATISFY);
		return;
	}

	if (m_param.small_goal_fetch_flag > 0)
	{
		m_role->NoticeNum(errornum::EN_HAS_FETCH_THIS_REWARD);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_param.small_goal_fetch_flag = 1;
	this->SendOtherInfo();

	const GreateSoldierOtherConfig &other_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetOtherCfg();
	m_role->GetKnapsack()->Put(other_cfg.small_goal_reward_item, PUT_REASON_GREATE_SOLDIER_SMALL_GOAL);

	gamelog::g_log_greate_soldier.printf(LL_INFO, "GreateSoldier::OnFetchSmallGoalReward user:%d %s reward_flag:%d item:%s",
		m_role->GetUID(), m_role->GetName(), m_param.small_goal_fetch_flag, ItemConfigDataLog(&other_cfg.small_goal_reward_item, NULL));
}

void GreateSoldier::CheckSpecialImgCanActive()
{
	// 检查特殊名将是否能够获取
	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (0 == m_param.system_open_timestamp)
	{
		m_param.system_open_timestamp = now_second;
	}

	for (int i = 0; i < GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX; ++i)
	{
		const GreateSoldierSpecialImgCfg *special_img_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetSpecialImgCfg(i);
		if (special_img_cfg != NULL)
		{
			int require_active_seq = special_img_cfg->need_active_soldier_seq;
			if (now_second < m_param.system_open_timestamp + special_img_cfg->system_open_day * SECOND_PER_DAY
				&& require_active_seq > 0 && require_active_seq < GREATE_SOLDIER_MAX_COUNT
				&& m_param.item_param.item_list[require_active_seq].HasActive())
			{
				m_param.func_open_special_img_can_fetch_flag |= (1 << special_img_cfg->special_img_id);
				m_param.small_goal_active_flag = 1;		//大目标激活小目标也激活
			}
		}
	}

	this->SendOtherInfo();
}

void GreateSoldier::CheckSmallGoalActive()
{
	// 小目标激活检查
	const GreateSoldierOtherConfig &other_cfg = LOGIC_CONFIG->GetGreateSoldierConfig().GetOtherCfg();
	unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (now_second >= m_param.system_open_timestamp + other_cfg.small_goal_valid_day * SECOND_PER_DAY || m_param.small_goal_active_flag != 0) return;

	for (int i = 0; i < GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX; ++i)
	{
		// 任意名将升级到指定等级则激活
		if (m_param.item_param.item_list[i].level >= other_cfg.small_goal_need_grade)
		{
			m_param.small_goal_active_flag = 1;
			this->SendOtherInfo();
			break;
		}
	}
}

void GreateSoldier::SendAllInfo()
{
	this->SendItemInfo();
	this->SendOtherInfo();
}

void GreateSoldier::AddBianshenCDReduce(int reduce_s, UInt16 skill_id)
{
	if (reduce_s > 0 && m_bianshen_cd_reduce_skillid.find(skill_id) == m_bianshen_cd_reduce_skillid.end())
	{
		m_bianshen_cd_reduce_s += reduce_s;
		m_bianshen_cd_reduce_skillid.insert({ skill_id, reduce_s });
	}
}

void GreateSoldier::ClearBianshenCDReduce(UInt16 skill_id)
{
	auto it = m_bianshen_cd_reduce_skillid.find(skill_id);
	if (it != m_bianshen_cd_reduce_skillid.end())
	{
		m_bianshen_cd_reduce_s -= it->second;
		if (m_bianshen_cd_reduce_s < 0)
		{
			m_bianshen_cd_reduce_s = 0;
		}

		m_bianshen_cd_reduce_skillid.erase(it);
	}
}

void GreateSoldier::SendItemInfo(int seq)
{
	using namespace Protocol;
	static SCGreateSoldierItemInfo msg;

	if (-1 == seq)
	{
		for (int i = 0; i < GREATE_SOLDIER_MAX_COUNT; ++i)
		{
			if (GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(i))
			{
				msg.seq = i;
				msg.item_info = m_param.item_param.item_list[i];
				SEND_TO_ROLE(m_role, msg);
			}
		}
	}
	else
	{
		if (GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
		{
			msg.seq = seq;
			msg.item_info = m_param.item_param.item_list[seq];
			SEND_TO_ROLE(m_role, msg);
		}
	}
}

void GreateSoldier::SendOtherInfo()
{
	using namespace Protocol;
	static SCGreateSoldierOtherInfo msg;
	msg.other_param = m_param.other_param;
	msg.bianshen_cd_reduce_s = m_bianshen_cd_reduce_s;
	msg.small_goal_active_flag = m_param.small_goal_active_flag;
	msg.small_goal_fetch_flag = m_param.small_goal_fetch_flag;
	msg.cur_used_special_img_id = m_param.cur_used_special_img_id;
	msg.bianshen_cd_reduce_s = m_bianshen_cd_reduce_s;
	msg.system_open_timestamp = m_param.system_open_timestamp;
	msg.special_img_active_flag = m_param.special_img_active_flag;
	msg.special_img_can_fetch_flag = m_param.func_open_special_img_can_fetch_flag;
	msg.special_img_fetch_flag = m_param.func_open_special_img_fetch_flag;
	ARRAYCPY(msg.special_img_level_list, m_param.special_img_level_list);
	SEND_TO_ROLE(m_role, msg);
}

int GreateSoldier::GetGreateSoldierGrade(int seq)
{
	if(!GREATE_SOLDIER_CFG().IsValidGreateSoldierSeq(seq))
	{
		return 0;
	}

	return m_param.item_param.item_list[seq].grade;
}

void GreateSoldier::CheckActiveSkill()
{
	m_skill.CheckActiveSkill();
	m_role->GetTalent()->CheckActiveSkill();
}

const int GreateSoldier::GetActiveGreateSoldierCount()
{
	int active_count = 0;

	for (int i = 0; i < GREATE_SOLDIER_MAX_COUNT; ++i)
	{
		if (m_param.item_param.item_list[i].grade > 0)
		{
			++active_count;
		}
	}

	return active_count;
}
