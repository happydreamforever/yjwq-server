#include "shizhuang.h"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "other/shizhuang/shizhuangconfig.h"
#include "config/activityconfig/gongchengzhanconfig.hpp"
#include "item/itemextern.hpp"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "item/knapsack.h"
#include "other/capability/capability.hpp"
#include "other/achieve/title/titlemanager.hpp"
#include "other/cross/rolecross.h"
#include "protocal/msgother.h"
#include "other/achieve/title/titleconfig.hpp"
#include "servercommon/serverconfig/crossguildbattleconfig.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "global/guild/guildmanager.hpp"
#include "global/guild/guild.hpp"
#include "other/rank/crosspersonrankshadow.hpp"
#include "other/shenqi/shenqi.hpp"
#include "global/usercache/usercache.hpp"
#include "global/combineserveractivity/combineserveractivitymanager.hpp"
#include "global/combineserveractivity/combineserveractivityconfig.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "other/dressingroom/dressingroomconfig.hpp"
#include "other/dressingroom/dressingroommgr.hpp"

Shizhuang::Shizhuang() : m_role(NULL)
{

}

Shizhuang::~Shizhuang()
{

}

void Shizhuang::InitParam(Role *role, const ShizhuangParam &param)
{
	m_role = role;
	m_param = param;
}

void Shizhuang::GetInitParam(ShizhuangParam *param)
{
	*param = m_param;
}

void Shizhuang::InitParam2(Role * role, const ShizhuangExtendParam & param)
{
	m_role = role;
	m_extend_param = param;
}

void Shizhuang::GetInitParam2(ShizhuangExtendParam * param)
{
	*param = m_extend_param;
}

void Shizhuang::OnWeekChange()
{
	bool need_notify = false;

	for (int shizhuan_type = 0; shizhuan_type < SHIZHUANG_TYPE_MAX; ++ shizhuan_type)
	{
		if (m_param.item_list[shizhuan_type].active_flag & (1 << SHIZHUANG_CROSS_RANK_REWARD_INDEX))
		{
			m_param.item_list[shizhuan_type].active_flag ^= (1 << SHIZHUANG_CROSS_RANK_REWARD_INDEX);
			if (SHIZHUANG_CROSS_RANK_REWARD_INDEX == m_param.item_list[shizhuan_type].use_idx)
			{
				m_param.item_list[shizhuan_type].use_idx = 0;
			}

			need_notify = true;
		}
	}

	if (need_notify)
	{
		this->SendInfo();
		m_role->RefreshApperance(true);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHIZHUANG);
	}
}

void Shizhuang::Update(unsigned int now_second)
{
	for (int i = 0; i < SHIZHUANG_TYPE_MAX; ++ i)
	{
		for (int j = 1; j <= SHIZHUANG_MAX_INDEX && j <= NEW_SHIZHUANG_MAX_INDEX; ++ j)
		{
			if (m_extend_param.item_list[i].valid_timestamp_list[j] > 0 && now_second >= m_extend_param.item_list[i].valid_timestamp_list[j])
			{
				this->UnActive(i, j);
			}
		}
	}

	if (!m_role->IsInCross())
	{
		int cross_guildbattle_index = -1;
		Guild *guild = GuildManager::Instance().GetGuild(m_role->GetGuildID());
		if (NULL != guild)
		{
			CrossGuildBattleGuildItem old_cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
			WorldStatus::Instance().GetCrossGuildBattleInfo(old_cross_guildbattle_list);
			for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
			{
				if (old_cross_guildbattle_list[i].plat_type != m_role->GetRoleCross()->GetCrossOriginalUniqueUserID().plat_type)
				{
					continue;
				}

				if (old_cross_guildbattle_list[i].guild_id <= 0)
				{
					continue;
				}

				if (m_role->GetGuildID() == old_cross_guildbattle_list[i].guild_id && m_role->GetUID() == guild->GetGuildMemberManager().GetTuanZhangUid())
				{
					cross_guildbattle_index = i;
					break;
				}
			}
		}

		const CrossGuildBattleOwnRewardCfg *rewrd_cfg = CrossGuildBattleConfig::Instance().GetOwnServerRewardCfg(cross_guildbattle_index);
		if (NULL != rewrd_cfg)
		{
			this->OnActive(rewrd_cfg->part_0, rewrd_cfg->index_0, false);
			this->OnActive(rewrd_cfg->part_1, rewrd_cfg->index_1, false);
		}

		if (ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_CROSS_GUILDBATTLE))
		{
			for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
			{
				const CrossGuildBattleOwnRewardCfg *rewrd_cfg = CrossGuildBattleConfig::Instance().GetOwnServerRewardCfg(i);
				if (NULL != rewrd_cfg)
				{
					this->UnActive(rewrd_cfg->part_0, rewrd_cfg->index_0);
					this->UnActive(rewrd_cfg->part_1, rewrd_cfg->index_1);
				}
			}
		}
	}
}

void Shizhuang::SendInfo()
{
	static Protocol::SCShizhuangInfo szi;
	for (int i = 0; i < SHIZHUANG_TYPE_MAX; ++ i)
	{
		szi.item_list[i].use_idx = m_param.item_list[i].use_idx;
		szi.item_list[i].active_flag= m_param.item_list[i].active_flag;
		memcpy(szi.item_list2[i].grade_list, m_param.item_list2[i].grade_list, sizeof(szi.item_list2[i].grade_list));
		memcpy(szi.item_valid_timestamp_list[i].valid_timestamp_list, m_extend_param.item_list[i].valid_timestamp_list, sizeof(m_extend_param.item_list[i].valid_timestamp_list));
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&szi, sizeof(szi));
}

void Shizhuang::GetRoleAppearance(RoleAppearance *appearance)
{
	if (NULL != appearance)
	{
		appearance->shizhuang_wuqi = m_param.item_list[SHIZHUANG_TYPE_WUQI].use_idx;
		appearance->shizhuang_body = m_param.item_list[SHIZHUANG_TYPE_BODY].use_idx;
	}
}


void Shizhuang::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		for (int i = 0; i < SHIZHUANG_TYPE_MAX; ++ i)
		{
			for (int j = 1; j <= SHIZHUANG_MAX_INDEX; ++ j)
			{
				if (0 == (m_param.item_list[i].active_flag & (LL_ONE_BIT << j)))
				{
					continue;
				}

				ShizhuangItemConfig *item_cfg = LOGIC_CONFIG->GetShizhuangConfig().GetItemCfg(i, j);
				if (NULL == item_cfg)
				{
					continue;
				}

// 				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += item_cfg->maxhp;
// 				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += item_cfg->gongji;
// 				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += item_cfg->fangyu;

				const ShizhaungUpgradeConfig *upgrade_cfg = LOGIC_CONFIG->GetShizhuangConfig().GetUpgradeCfg(i, j, m_param.item_list2[i].grade_list[j]);
				if (NULL != upgrade_cfg)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += upgrade_cfg->max_hp;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += upgrade_cfg->gongji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += upgrade_cfg->fangyu;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += upgrade_cfg->mingzhong;
				}
			}
		}

		// 检查合服首次攻城战城主特权
		int yf_part_type = 0, yf_part_index = 0, wq_part_type = 0, wq_part_index = 0;
		bool succ = LOGIC_CONFIG->GetGongChengZhanConfig().GetChengZhuShizhuang(&yf_part_type, &yf_part_index, &wq_part_type, &wq_part_index);
		if (succ)
		{
			ShizhuangItem &shizhuang_item = m_param.item_list[yf_part_type];
			if ((0 != (shizhuang_item.active_flag & (LL_ONE_BIT << yf_part_index))))
			{
				int win_times = m_role->GetRoleActivity()->GetParam()->csa_gongchengzhan_win_times;
				if (win_times > 0)
				{
					const CSAOtherConfig &other = LOGIC_CONFIG->GetCombineServerActivityConfig().GetOtherCfg();
					m_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += other.gcz_sepcial_attr_add * SKILL_ATTR_PER * win_times;
					if (m_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] >= other.gcz_sepcial_attr_add_limit * SKILL_ATTR_PER)
					{
						m_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] = other.gcz_sepcial_attr_add_limit * SKILL_ATTR_PER;
					}
				}
			}
		}

		m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_SHIZHUANG, m_attrs_add);
	}

	base_add.Add(m_attrs_add.m_attrs);
	base_add.AddPercent(m_attrs_add.m_percent_attrs);
}


bool Shizhuang::OnUse(int part, int index)
{
	if (part < 0 || part >= SHIZHUANG_TYPE_MAX || index < 0 || index > SHIZHUANG_MAX_INDEX)
	{
		return false;
	}

	ShizhuangItem &shizhuang_item = m_param.item_list[part];

	if (0 != index && (0 == (shizhuang_item.active_flag & (LL_ONE_BIT << index))))
	{
		m_role->NoticeNum(errornum::EN_SHIZHUANG_NOT_ACTIVE);
		return false;
	}
	
	m_param.item_list[part].use_idx = index;
	{
		if (SHIZHUANG_TYPE_WUQI == part)
		{
			m_role->GetShenqi()->UseShenbingImage(0);
			m_role->RefreshApperance(true, APPEARANCE_WUQI_USE_TYPE_SHIZHUANG);
		}
		else
		{
			m_role->GetShenqi()->UseBaojiaImage(0);
			m_role->RefreshApperance(true, APPEARANCE_WUQI_USE_TYPE_INVALID, APPEARANCE_BODY_USE_TYPE_SHIZHUANG);
		}
	}
	//m_role->RefreshApperance(true);
	this->SendInfo();

	return true;
}

void Shizhuang::UnUse(int part, int index)
{
	if (part < 0 || part >= SHIZHUANG_TYPE_MAX || index < 0 || index > SHIZHUANG_MAX_INDEX)
	{
		return;
	}

	m_param.item_list[part].use_idx = 0;
	m_role->RefreshApperance(true);
	this->SendInfo();
}

void Shizhuang::OnUpGrade(int part_type, int index)
{
	if (part_type < SHIZHUANG_TYPE_WUQI || part_type >= SHIZHUANG_TYPE_MAX || index < 0 || index > SHIZHUANG_MAX_INDEX)
	{
		return;
	}

	if (0 != index && (0 == (m_param.item_list[part_type].active_flag & (LL_ONE_BIT << index))))
	{
		m_role->NoticeNum(errornum::EN_SHIZHUANG_NOT_ACTIVE);
		return;
	}

	if (m_param.item_list2[part_type].grade_list[index] >= SHIZHUANG_MAX_LEVEL)
	{
		m_role->NoticeNum(errornum::EN_SHIZHUANG_GRADE_LIMIT);
		return;
	}

	if (m_extend_param.item_list[part_type].valid_timestamp_list[index] > 0)
	{
		return;
	}

	const int grade = m_param.item_list2[part_type].grade_list[index];

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

	const ShizhaungUpgradeConfig *upgrade_cfg = LOGIC_CONFIG->GetShizhuangConfig().GetUpgradeCfg(part_type, index, grade + 1);
	if (NULL == upgrade_cfg)
	{
		return;
	}

	stuff_list[0].item_id = upgrade_cfg->stuff_id;
	stuff_list[0].num = upgrade_cfg->stuff_num;
	stuff_list[0].buyable = false;

	if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list))
	{
		m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
		return;
	}

	if (consume_list.count <= 0 && consume_list.need_gold_num <= 0) 
	{
		return;
	}

	{
		Knapsack *knapsack = m_role->GetKnapsack();
		if (knapsack->IsLock())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
			return;
		}

		// 消耗
		if (!knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "ShizhuangOnUpGradeComsume")) 
		{
			m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
			return;
		}

		//生效
		++ m_param.item_list2[part_type].grade_list[index];
		m_role->NoticeNum(noticenum::NT_SZ_STRENGTH_SUCC);

	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHIZHUANG);
	this->SendInfo();

	gamelog::g_log_other.printf(LL_INFO, "Shizhuang::OnUpgrade user[%d, %s], level[%d], part[%d], index[%d], new_flag[%lld], current_level[%d]", 
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), part_type, index, m_param.item_list[part_type].active_flag, m_param.item_list2[part_type].grade_list[index]);
}

bool Shizhuang::IsActive(int part, int index)
{
	if (part < 0 || part >= SHIZHUANG_TYPE_MAX || index <= 0 || index > SHIZHUANG_MAX_INDEX || index > NEW_SHIZHUANG_MAX_INDEX)
	{
		return false;
	}

	ShizhuangItem &shizhuang_item = m_param.item_list[part];
	//ShizhuangItemTimestamp &shizhuang_item_timestamp = m_extend_param.item_list[part];

	return 0 != (shizhuang_item.active_flag & (LL_ONE_BIT << index));
}

bool Shizhuang::OnActive(int part, int index, bool is_notify)
{
	if (part < 0 || part >= SHIZHUANG_TYPE_MAX || index <= 0 || index > SHIZHUANG_MAX_INDEX || index > NEW_SHIZHUANG_MAX_INDEX)
	{
		return false;
	}

	ShizhuangItem &shizhuang_item = m_param.item_list[part];
	ShizhuangItemTimestamp &shizhuang_item_timestamp = m_extend_param.item_list[part];

	if ((0 != (shizhuang_item.active_flag & (LL_ONE_BIT << index))))
	{
		if (is_notify)
		{
			m_role->NoticeNum(errornum::EN_SHIZHUANG_HAS_ACTIVE);
		}
		return false;
	}

	ShizhuangItemConfig *item_cfg = LOGIC_CONFIG->GetShizhuangConfig().GetItemCfg(part, index);
	if (NULL == item_cfg)
	{
		return false;
	}

	if (item_cfg->valid_timestamp > 0)
	{
		shizhuang_item_timestamp.valid_timestamp_list[index] = (unsigned int)EngineAdapter::Instance().Time() + item_cfg->valid_timestamp;
	}

	unsigned long long old_active_flag = m_param.item_list[part].active_flag; 

	m_param.item_list[part].active_flag |= (LL_ONE_BIT << index);
	m_param.item_list2[part].grade_list[index] = 1;
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHIZHUANG);
	if (SHIZHUANG_TYPE_WUQI == part)
	{
		m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_SHIZHUANG_PART_0, index, true);
	}
	else if (SHIZHUANG_TYPE_BODY == part)
	{
		m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_SHIZHUANG_PART_1, index, true);
	}

	//第一次激活自动使用
	if (0 == (old_active_flag & (LL_ONE_BIT << index)))
	{
		this->OnUse(part, index);
	}

	if (SHIZHUANG_TYPE_BODY == part)
	{
		m_role->GetTitleManager()->CheckAllTitleCondition(TITLE_TYPE_SHIZHUANG);
	}
	if (SHIZHUANG_TYPE_WUQI == part)
	{
		m_role->GetTitleManager()->CheckAllTitleCondition(TITLE_TYPE_WEAPON);
	}
	
	gamelog::g_log_other.printf(LL_INFO, "Shizhuang::OnUse user[%d, %s], level[%d],"
		"part[%d], index[%d], old_flag[%lld], new_flag[%lld]", 
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), 
		part, index, old_active_flag, m_param.item_list[part].active_flag);

	return true;
}

bool Shizhuang::UnActive(int part, int index)
{
	if (part < 0 || part >= SHIZHUANG_TYPE_MAX || index <= 0 || index > SHIZHUANG_MAX_INDEX || index > NEW_SHIZHUANG_MAX_INDEX)
	{
		return false;
	}

	ShizhuangItem &shizhuang_item = m_param.item_list[part];

	if ((0 == (shizhuang_item.active_flag & (LL_ONE_BIT << index))))
	{
		return false;
	}

	int temp_flag = ~(1 << index);
	m_param.item_list[part].active_flag &= temp_flag;
	m_param.item_list2[part].grade_list[index] = 0;
	m_extend_param.item_list[part].valid_timestamp_list[index] = 0;
	this->UnUse(part, index);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHIZHUANG);
	if (SHIZHUANG_TYPE_WUQI == part)
	{
		m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_SHIZHUANG_PART_0, index, false);
	}
	else if (SHIZHUANG_TYPE_BODY == part)
	{
		m_role->GetDressingRoomMgr()->CheckSuitChange(DressingRoomConfig::SPECIAL_IMG_TYPE_SHIZHUANG_PART_1, index, false);
	}

	return true;
}

void Shizhuang::CheckActiveByCondition(int check_active_type)
{
	if (NULL == m_role || m_role->IsInCross()) return;

	// 检查城主时装
	if (SHIZHUANG_CHECK_ACTIVE_TYPE_ALL == check_active_type || SHIZHUANG_CHECK_ACTIVE_TYPE_GCZ == check_active_type)
	{
		int yf_part_type = 0, yf_part_index = 0, wq_part_type = 0, wq_part_index = 0;
		bool succ = LOGIC_CONFIG->GetGongChengZhanConfig().GetChengZhuShizhuang(&yf_part_type, &yf_part_index, &wq_part_type, &wq_part_index);

		if (succ)
		{
			if (WorldStatus::Instance().GetGCZChengzhuID() == m_role->GetUID())
			{
				this->OnActive(yf_part_type, yf_part_index, false);
				//this->OnActive(wq_part_type, wq_part_index, false);
			}
			else
			{
				this->UnActive(yf_part_type, yf_part_index);

				//检查城主伴侣时装
				succ = LOGIC_CONFIG->GetGongChengZhanConfig().GetChengZhuShizhuang(&yf_part_type, &yf_part_index, &wq_part_type, &wq_part_index, true);
				if (succ)
				{
					int chengzhu_id = WorldStatus::Instance().GetGCZChengzhuID();
					UserCacheNode *user_cache = UserCacheManager::Instance().GetUserNode(chengzhu_id);
					if (nullptr != user_cache)
					{
						if (m_role->GetLoverUid() == user_cache->uid)
						{
							this->OnActive(yf_part_type, yf_part_index, false);
							//this->OnActive(wq_part_type, wq_part_index, false);
						}
						else
						{
							this->UnActive(yf_part_type, yf_part_index);
							//this->UnActive(wq_part_type, wq_part_index);
						}
					}
				}
			}
		}
	}

	// 检查装备激活时装
//	if (SHIZHUANG_CHECK_ACTIVE_TYPE_ALL == check_active_type || SHIZHUANG_CHECK_ACTIVE_TYPE_EQUIP == check_active_type)
// 	{
// 		int is_act_shengbin = 0, is_act_fushi = 0;
// 		m_role->GetEquipmentManager()->IsCanActShiZhuang(&is_act_shengbin, &is_act_fushi);
// 
// 		if (1 == is_act_shengbin)
// 		{
// 			this->OnActive(SZXY_SHENBIN_PART, SZXY_SHENBIN_INDEX, false);
// 		}
// 		else
// 		{
// 			this->UnActive(SZXY_SHENBIN_PART, SZXY_SHENBIN_INDEX);
// 		}
// 
// 		if (1 == is_act_fushi)
// 		{
// 			this->OnActive(SZXY_FUSHI_PART, SZXY_FUSHI_INDEX, false);
// 		}
// 		else
// 		{
// 			this->UnActive(SZXY_FUSHI_PART, SZXY_FUSHI_INDEX);
// 		}
// 	}

	//  检查1v1激活时装
	if (SHIZHUANG_CHECK_ACTIVE_TYPE_ALL == check_active_type || SHIZHUANG_CHECK_ACTIVE_TYPE_1V1 == check_active_type)
	{
		CrossPersonRankInfo cross_personrank_info;
		CrossPersonRankShadow::Instance().GetTopRankInfo(m_role->GetUID(), &cross_personrank_info);

		int shizhuang_index = 0, weapon_index = 0;
		Cross1V1CommonConfig::Instance().GetRankShizhuangReward(&shizhuang_index, &weapon_index);
		const Cross1V1RankRewardCfg *rank_cfg = Cross1V1CommonConfig::Instance().GetRankRewardCfg(cross_personrank_info.rank_list[CROSS_RANK_TOP_TYPE_1V1]);
		if (nullptr != rank_cfg)
		{
			if (rank_cfg->is_reward_shizhuang > 0)
			{
				this->OnActive(SHIZHUANG_TYPE_BODY, shizhuang_index, false);
			}
			else
			{
				this->UnActive(SHIZHUANG_TYPE_BODY, shizhuang_index);
			}

			if (rank_cfg->is_reward_weapon > 0)
			{
				this->OnActive(SHIZHUANG_TYPE_WUQI, weapon_index, false);
			}
			else
			{
				this->UnActive(SHIZHUANG_TYPE_WUQI, weapon_index);
			}
		}
		else
		{
			this->UnActive(SHIZHUANG_TYPE_BODY, shizhuang_index);
			this->UnActive(SHIZHUANG_TYPE_WUQI, weapon_index);
		}
	}
}

int Shizhuang::GetHasActiveShizhuang(int part)
{
	if (part < SHIZHUANG_TYPE_WUQI || part >= SHIZHUANG_TYPE_MAX)
	{
		return 0;
	}

	int count = 0;

	ShizhuangItem &shizhuang_item = m_param.item_list[part];

	for (int i = 0; i <= SHIZHUANG_MAX_INDEX; ++ i)
	{
		if ((0 != (shizhuang_item.active_flag & (LL_ONE_BIT << i))))
		{
			++ count;
		}
	}

	return count;
}