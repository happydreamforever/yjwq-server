#include "runesystem.hpp"
#include <algorithm>
#include "servercommon/string/gameworldstr.h"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "obj/character/role.h"
#include "obj/otherobj/fallingitem.h"
#include "world.h"
#include "engineadapter.h"
#include "config/logicconfigmanager.hpp"
#include "monster/monsterpool.h"
#include "monster/drop/dropconfig.hpp"
#include "other/runesystem/runetowerconfig.hpp"
#include "other/runesystem/runesystemconfig.hpp"
#include "protocal/msgitem.h"
#include "item/knapsack.h"
#include "item/itempool.h"
#include "item/itembase.h"
#include "other/event/eventhandler.hpp"
#include "other/shop/roleshop.hpp"
#include "other/capability/capability.hpp"
#include "other/sublock/sublock.hpp"
#include <algorithm>
#include "config/joinlimitconfig.hpp"
#include "other/route/mailroute.hpp"

RuneSystem::RuneSystem(): m_role(NULL), m_empty_grids(0), m_other_capability(0)
{
}

RuneSystem::~RuneSystem()
{
}

void RuneSystem::InitParam(Role *role, const RuneSystemParam &param)
{
	m_role = role;
	m_param = param;

	if (0 == m_param.reset_rune_level_flag)
	{
		for (int i = 0; i < RUNE_SYSTEM_SLOT_MAX_NUM; ++i)
		{
			this->ResetRuneLevel(m_param.rune_grid[i]);
		}

		for (int j = 0; j < RUNE_SYSTEM_BAG_MAX_GRIDS; ++j)
		{
			this->ResetRuneLevel(m_param.virtual_bag_list[j]);
		}

		// 设置等级重置标记
		m_param.reset_rune_level_flag = 1;

		// 转移符文精华字段数据
		if (m_param.old_rune_jinghua > 0)
		{
			m_param.rune_jinghua = m_param.old_rune_jinghua;
			m_param.old_rune_jinghua = 0;
		}
	}

	int level = m_role->GetLevel();

	this->CheckOpenRuneSlotAndId();
	this->ReCalRuneEffct();
	this->SendVirtualBagAllInfo();
	this->CheckActivateBestRuneFun(level, level);
	this->CheckActivateCondition();
}

void RuneSystem::GetInitParam(RuneSystemParam *param) const
{
	*param = m_param;
}

void RuneSystem::OnRoleLogin(unsigned int last_save_time)
{
//	this->OnRuneTowerOfflineTime(last_save_time);
}

void RuneSystem::Update(unsigned int now_second)
{
	if (0 == m_param.next_free_xunbao_timestamp && 0 == m_param.free_xunbao_times)
	{
		m_param.free_xunbao_times = 1;
		this->SendOtherInfo();
	}

	if (0 == m_param.free_xunbao_times && now_second > m_param.next_free_xunbao_timestamp)
	{
		m_param.free_xunbao_times = 1;

		this->SendOtherInfo();
	}
}

void RuneSystem::OnDayChange(int old_dayid, int now_dayid)
{
	m_param.fb_fetch_time_count = 0;
	m_param.fb_today_layer = 0;
	m_param.fb_add_exp = 0;
	m_param.fb_add_jinghua = 0;
	m_param.fb_add_equip_blue = 0;
	m_param.fb_add_equip_purple = 0;
	m_param.fb_add_equip_orange = 0;
	m_param.rune_gold_awaken_times = 0;
	m_param.rune_common_awaken_times = 0;
	this->SendOtherInfo();
	this->SendRuneTowerInfo();
}

void RuneSystem::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		m_other_capability = 0;

		const RuneSystemOtherCfg &best_rune_other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
		const SpecialRuneAttrConfig * const best_rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(best_rune_other_cfg.best_rune_item);

		// 符文基础属性加成
		for (int grid_index = 0; grid_index < RUNE_SYSTEM_SLOT_MAX_NUM && grid_index < LOGIC_CONFIG->GetRuneSystemCfg().GetRuneSlotNum(); ++grid_index)
		{
			RuneAwakenParm &rune_awaken = m_param.rune_grid_awaken[grid_index];
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += rune_awaken.gongji;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += rune_awaken.fangyu;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += rune_awaken.maxhp;

			const RuneZhulingGradeConfig *grade_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingGradeCfg(grid_index, m_param.run_zhuling_list[grid_index].grade);
			if (NULL != grade_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += grade_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += grade_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += grade_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += grade_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += grade_cfg->jianren;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += grade_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += grade_cfg->shanbi;
			}

			RuneParam &rune = m_param.rune_grid[grid_index];
			if (rune.IsEmpty())
			{
				continue;
			}

			const RuneSystemAttrCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, rune.level);
			const RuneSystemAttrCfg *rune_min_level_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, RUNE_SYSTEM_RUNE_MIN_LEVEL);

			if (NULL == rune_cfg)
			{
				continue;
			}

			if (nullptr != grade_cfg)
			{
				int real_type_0 = 0;
				if (this->TransformAttrType(rune_cfg->attr_type_0, real_type_0) && CharIntAttrs::IsRoleBaseAttr(real_type_0))
				{
					m_attrs_add.m_attrs[real_type_0] += static_cast<Attribute>(rune_cfg->add_attributes_0 * (1 + (rune_awaken.add_per * ROLE_ATTR_PER)));
					m_attrs_add.m_attrs[real_type_0] += static_cast<Attribute>(rune_cfg->add_attributes_0 * (grade_cfg->special_add * ROLE_ATTR_PER));

					// 终极符文属性加成
					if (m_param.best_rune_is_activated && best_rune_cfg != nullptr && nullptr != rune_min_level_cfg)
					{
						m_attrs_add.m_attrs[real_type_0] += static_cast<Attribute>(rune_min_level_cfg->add_attributes_0 * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
					}

				}

				int real_type_1 = 0;
				if (this->TransformAttrType(rune_cfg->attr_type_1, real_type_1) && CharIntAttrs::IsRoleBaseAttr(real_type_1))
				{
					m_attrs_add.m_attrs[real_type_1] += static_cast<Attribute>(rune_cfg->add_attributes_1 * (1 + (rune_awaken.add_per * ROLE_ATTR_PER)));
					m_attrs_add.m_attrs[real_type_1] += static_cast<Attribute>(rune_cfg->add_attributes_1 * (grade_cfg->special_add * ROLE_ATTR_PER));

					// 终极符文属性加成
					if (m_param.best_rune_is_activated && best_rune_cfg != nullptr && nullptr != rune_min_level_cfg)
					{
						m_attrs_add.m_attrs[real_type_1] += static_cast<Attribute>(rune_min_level_cfg->add_attributes_1 * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
					}
				}
			}

			m_other_capability += rune_cfg->other_capability;
		}

		// 终极符文属性加成
		if (m_param.best_rune_is_activated && (best_rune_cfg != nullptr))
		{			
			// 0:攻击 1:生命 2:防御
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(best_rune_cfg->add_attributes_0 * (1 + (best_rune_cfg->attr_percent * ROLE_ATTR_PER)));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(best_rune_cfg->add_attributes_1 * (1 + (best_rune_cfg->attr_percent * ROLE_ATTR_PER)));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(best_rune_cfg->add_attributes_2 * (1 + (best_rune_cfg->attr_percent * ROLE_ATTR_PER)));		
		}
	}

	base_add.Add(m_attrs_add.m_attrs);
	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_RUNE_SYSTEM, m_attrs_add);
	m_role->GetCapability()->AddCap(CAPABILITY_TYPE_RUNE_SYSTEM, m_other_capability);
}

void RuneSystem::ReCalRuneEffct()
{
	m_special_buff_list.clear();

	// 符文基础效果加成
	for (int grid_index = 0; grid_index < RUNE_SYSTEM_SLOT_MAX_NUM && grid_index < LOGIC_CONFIG->GetRuneSystemCfg().GetRuneSlotNum(); ++grid_index)
	{
		RuneParam &rune = m_param.rune_grid[grid_index];
		RuneAwakenParm &rune_awaken = m_param.rune_grid_awaken[grid_index];
		if (rune.IsEmpty())
		{
			continue;
		}

		const RuneSystemAttrCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, rune.level);
		if (NULL == rune_cfg)
		{
			continue;
		}

		this->ActiveSpecialEffectByRuneType(rune_cfg->attr_type_0, rune_cfg->add_attributes_0, rune_awaken.add_per, grid_index);
		this->ActiveSpecialEffectByRuneType(rune_cfg->attr_type_1, rune_cfg->add_attributes_1, rune_awaken.add_per, grid_index);
	}
}

void RuneSystem::OperaationReq(const Protocol::CSRuneSystemReq *req)
{
	switch (req->req_type)
	{
	case Protocol::RUNE_SYSTEM_REQ_TYPE_ALL_INFO:
		{
			this->SendAllInfo();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_BAG_ALL_INFO:
		{
			this->SendVirtualBagAllInfo();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_RUNE_GRID_ALL_INFO:
		{
			this->SendRuneGridAllInfo();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_DISPOSE_ONE:
		{
			this->DisposeOne(req->param1);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_COMPOSE:
		{
			bool is_bag_index1 = (0 != req->param2) ? true : false;
			bool is_bag_index2 = (0 != req->param4) ? true : false;
			this->ReqComposeRune(req->param1, is_bag_index1, req->param3, is_bag_index2);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_SET_RUAN:
		{
			this->ReqSetRune(req->param1, req->param2);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_XUNBAO_ONE:
		{
			bool is_auto_buy = (0 != req->param1);
			this->ReqXunBaoOneTimes(is_auto_buy);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_XUNBAO_TEN:
		{
			bool is_auto_buy = (0 != req->param1);
			this->ReqXunBaoTenTimes(is_auto_buy);
		}
		break;


	case Protocol::RUNE_SYSTEM_REQ_TYPE_UPLEVEL:
		{
			this->ReqUpRuneLevel(req->param1);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_CONVERT:
		{
			this->ReqConvert(req->param1);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_OTHER_INFO:
		{
			this->SendOtherInfo();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_AWAKEN:
		{
			this->ReqAwaken(req->param1, req->param2, req->param3);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_AWAKEN_CALC_REQ:
		{
			this->ReqRecaleAwaken();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_RAND_ZHILING_SLOT:
		{
			this->RandZhulingSlot();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_ZHULING:
		{
			this->Zhuling(req->param1);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_ACTIVATE_BEST_RUNE:
		{
			//this->ReqActivateBestRune();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_BUY_BEST_RUNE_ACTIVATE_CARD:
		{
			this->ReqBuyBestRune();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_GET_BEST_RUNE_ACTIVATE_CARD:
		{
			this->ReqGetBestRune();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_BUY_RUNE_SMALL_TARGET_TITLE_CARD:
		{
			this->ReqBuyRuneSmallTargetTitleCard();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_GET_RUNE_SMALL_TARGET_TITLE_CARD:
		{
			this->ReqGetRuneSmallTargetTitleCard();
		}
		break;

	default:
		break;
	}
}

double RuneSystem::GetSpecialEffectValuPercentByType(int effect_type)
{
	std::map<short, double>::iterator it_map = m_special_buff_list.find(effect_type);
	if (it_map != m_special_buff_list.end())
	{
		return it_map->second;
	}

	return 0;
}

void RuneSystem::ReqUpRuneLevel(int grid_index)
{
	if (this->IsInvalidGridIndex(grid_index))
	{
		return;
	}

	RuneParam &rune = m_param.rune_grid[grid_index];
	if (!this->IsCanUpLevelRune(rune))
	{
		return;
	}

	this->SendOtherInfo();
	this->SendRuneGridAllInfo();
}

bool RuneSystem::IsCanUpLevelRune(RuneParam &rune)
{
	const RuneLevelOpenCfg *rune_level_open_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneLevelOpenCfg(rune.level);
	if (rune_level_open_cfg != nullptr)
	{
		if (m_param.fb_pass_layer < rune_level_open_cfg->need_rune_tower_layer)
		{
			return false;
		}
	}

	const RuneSystemAttrCfg *level_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, rune.level);
	if (NULL == level_cfg)
	{
		return false;
	}
	const RuneSystemAttrCfg *next_level_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, rune.level + 1);
	if (NULL == next_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_MAX_LEVEL);
		return false;
	}

	//检查
	if (level_cfg->uplevel_need_jinghua <= 0 || level_cfg->uplevel_need_jinghua > m_param.rune_jinghua)
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_NOR_ENOUGH_SCORE);
		return false;
	}

	//消耗
	m_param.rune_jinghua -= level_cfg->uplevel_need_jinghua;

	//给予
	++rune.level;

	this->ReCalRuneEffct();
	m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);
	m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_RUNE_UP_LEVEL_SUCC);

	//传闻
	if (next_level_cfg->broadcast)
	{
		ItemID rune_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune.quality, rune.type);
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_runesystem_up_level_send_to_world,
			m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), rune_id, rune.level);

		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	EventHandler::Instance().OnRuneUplevel(m_role, rune.level);

	gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::ReqUpRuneLevel user[%d %s],  rune[quality:%d, type:%d, level:%d], dec_jinghua[%lld], now_jinghua[%lld]",
		m_role->GetUID(), m_role->GetName(), rune.quality, rune.type, rune.level, level_cfg->uplevel_need_jinghua, m_param.rune_jinghua);

	return true;
}

void RuneSystem::ReqConvert(ItemID rune_id)
{
	if (!this->CheckHasSpace())
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
		return;
	}

	m_rune_id_set.clear();
	// 检查开放的符文id
	LOGIC_CONFIG->GetRuneSystemCfg().GetOpenRuneId(m_param.fb_pass_layer, m_rune_id_set);

	std::set<ItemID>::iterator it = m_rune_id_set.find(rune_id);
	if (it == m_rune_id_set.end())
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_RUNE_NOT_OPEN);
		return;
	}

	const RuneSystemRuneFetchCfg *convert_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(rune_id);
	if (NULL == convert_cfg)
	{
		return;
	}

	if (m_param.rune_suipian < convert_cfg->convert_consume_rune_suipian)
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_SUIPIAN_NOT_ENOUGH);
		return;
	}

	const RuneSystemRealIdCfg *id_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(rune_id);
	if (NULL == id_cfg)
	{
		return;
	}

	// 消耗
	m_param.rune_suipian -= convert_cfg->convert_consume_rune_suipian;

	// 给予
	RuneParam rune;
	rune.quality = id_cfg->quality;
	rune.type = id_cfg->type;
	rune.level = 1;

	this->SendOtherInfo();
	this->PutRuneToVirtualBag(rune, 0, Protocol::RUNE_SYSTEM_INFO_TYPE_CONVERT_INFO, "RuneSystem::ReqConvert");
	m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_CONVERT_SUCC);

	gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::ReqConvert Succ user[%d %s], consume_suipian[%d], role_suipian[%d], rune_id[%d], rune[quality:%d, type:%d, level:%d]",
		m_role->GetUID(), m_role->GetName(), convert_cfg->convert_consume_rune_suipian, m_param.rune_suipian, rune_id, rune.quality, rune.type, rune.level);
}

void RuneSystem::ReqComposeRune(int index1, bool index1_is_bag, int index2, bool index2_is_bag)
{
	if (m_param.fb_pass_layer < LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().rune_compose_need_layer)
	{
		return;
	}

	// 两个索引都是符文格子索引
	if (!index1_is_bag && !index2_is_bag)
	{
		if (IsInvalidGridIndex(index1) || IsInvalidGridIndex(index2))
		{
			return;
		}

		RuneParam &rune1 = m_param.rune_grid[index1];
		RuneParam &rune2 = m_param.rune_grid[index2];
		if (rune1.IsEmpty() || rune2.IsEmpty())
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_RUNE_COMPOSE_NUM_LESS);
			return;
		}

		if (rune1.quality != rune2.quality)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_CAN_NOR_COMPOSE_DIFF_QUALITY);
			return;
		}

		ItemID rune1_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune1.quality, rune1.type);
		ItemID rune2_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune2.quality, rune2.type);
		if (rune1_id <= 0 || rune2_id <= 0)
		{
			return;
		}

		const RuneSystemComposeCfg *compose_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetComposeCfg(rune1_id, rune2_id);
		if (NULL == compose_cfg)
		{
			return;
		}

		if (m_param.magic_crystal < compose_cfg->magic_crystal_num)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_MAGIC_CRYSTAL_ENOUGH);
			return;
		}

		const RuneSystemRealIdCfg *id_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(compose_cfg->get_rune_id);
		if (NULL == id_cfg)
		{
			return;
		}

		const RuneSystemAttrCfg *attr_cfg1 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune1.quality, rune1.type, rune1.level);
		const RuneSystemAttrCfg *attr_cfg2 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune2.quality, rune2.type, rune2.level);
		if (NULL == attr_cfg1 || NULL == attr_cfg2)
		{
			return;
		}

		// 记录精华
		long long rune_jinghua = attr_cfg1->dispose_fetch_jinghua + attr_cfg2->dispose_fetch_jinghua;

		// 消耗
		rune1.Reset();
		rune2.Reset();
		m_param.magic_crystal -= compose_cfg->magic_crystal_num;

		// 给予
		rune1.quality = id_cfg->quality;
		rune1.type = id_cfg->type;
		rune1.level = this->GetRuneLevelByJingHua(id_cfg->quality, id_cfg->type, rune_jinghua);//计算等级

		this->SendOtherInfo();
		this->SendRuneGridAllInfo();
		this->ReCalRuneEffct();
		m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);
		m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_COMPOSE_SUCC);
		this->SendComposeInfo();
	}

	// 两个索引都是背包里的索引
	else if (index1_is_bag && index2_is_bag)
	{
		if (IsInvalidVirtualIndex(index1) || IsInvalidVirtualIndex(index2))
		{
			return;
		}

		RuneParam &rune1 = m_param.virtual_bag_list[index1];
		RuneParam &rune2 = m_param.virtual_bag_list[index2];
		if (rune1.IsEmpty() || rune2.IsEmpty())
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_RUNE_COMPOSE_NUM_LESS);
			return;
		}

		if (rune1.quality != rune2.quality)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_CAN_NOR_COMPOSE_DIFF_QUALITY);
			return;
		}

		ItemID rune1_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune1.quality, rune1.type);
		ItemID rune2_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune2.quality, rune2.type);
		if (rune1_id <= 0 || rune2_id <= 0)
		{
			return;
		}

		const RuneSystemComposeCfg *compose_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetComposeCfg(rune1_id, rune2_id);
		if (NULL == compose_cfg)
		{
			return;
		}

		if (m_param.magic_crystal < compose_cfg->magic_crystal_num)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_MAGIC_CRYSTAL_ENOUGH);
			return;
		}

		const RuneSystemRealIdCfg *id_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(compose_cfg->get_rune_id);
		if (NULL == id_cfg)
		{
			return;
		}

		const RuneSystemAttrCfg *attr_cfg1 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune1.quality, rune1.type, rune1.level);
		const RuneSystemAttrCfg *attr_cfg2 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune2.quality, rune2.type, rune2.level);
		if (NULL == attr_cfg1 || NULL == attr_cfg2)
		{
			return;
		}

		// 记录精华
		long long rune_jinghua = attr_cfg1->dispose_fetch_jinghua + attr_cfg2->dispose_fetch_jinghua;

		// 消耗
		rune1.Reset();
		rune2.Reset();
		m_param.magic_crystal -= compose_cfg->magic_crystal_num;

		// 给予
		rune1.quality = id_cfg->quality;
		rune1.type = id_cfg->type;
		rune1.level = this->GetRuneLevelByJingHua(id_cfg->quality, id_cfg->type, rune_jinghua);//计算等级

		this->SendOtherInfo();
		this->SendVirtualBagAllInfo();
		m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_COMPOSE_SUCC);
		this->SendComposeInfo();
	}

	// 1为符文格子，2为背包
	else if (!index1_is_bag && index2_is_bag)
	{
		if (IsInvalidGridIndex(index1) || IsInvalidVirtualIndex(index2))
		{
			return;
		}

		RuneParam &rune1 = m_param.rune_grid[index1];
		RuneParam &rune2 = m_param.virtual_bag_list[index2];
		if (rune1.IsEmpty() || rune2.IsEmpty())
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_RUNE_COMPOSE_NUM_LESS);
			return;
		}

		if (rune1.quality != rune2.quality)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_CAN_NOR_COMPOSE_DIFF_QUALITY);
			return;
		}

		ItemID rune1_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune1.quality, rune1.type);
		ItemID rune2_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune2.quality, rune2.type);
		if (rune1_id <= 0 || rune2_id <= 0)
		{
			return;
		}

		const RuneSystemComposeCfg *compose_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetComposeCfg(rune1_id, rune2_id);
		if (NULL == compose_cfg)
		{
			return;
		}

		if (m_param.magic_crystal < compose_cfg->magic_crystal_num)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_MAGIC_CRYSTAL_ENOUGH);
			return;
		}

		const RuneSystemRealIdCfg *id_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(compose_cfg->get_rune_id);
		if (NULL == id_cfg)
		{
			return;
		}

		const RuneSystemAttrCfg *attr_cfg1 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune1.quality, rune1.type, rune1.level);
		const RuneSystemAttrCfg *attr_cfg2 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune2.quality, rune2.type, rune2.level);
		if (NULL == attr_cfg1 || NULL == attr_cfg2)
		{
			return;
		}

		// 记录精华
		long long rune_jinghua = attr_cfg1->dispose_fetch_jinghua + attr_cfg2->dispose_fetch_jinghua;

		// 消耗
		rune1.Reset();
		rune2.Reset();
		m_param.magic_crystal -= compose_cfg->magic_crystal_num;

		// 给予
		rune1.quality = id_cfg->quality;
		rune1.type = id_cfg->type;
		rune1.level = this->GetRuneLevelByJingHua(id_cfg->quality, id_cfg->type, rune_jinghua);//计算等级

		this->SendOtherInfo();
		this->SendRuneGridAllInfo();
		this->SendVirtualBagAllInfo();
		this->ReCalRuneEffct();
		m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);
		m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_COMPOSE_SUCC);
		this->SendComposeInfo();
	}

	// 1为背包，2为符文格子
	else if (index1_is_bag && !index2_is_bag)
	{
		if (IsInvalidGridIndex(index2) || IsInvalidVirtualIndex(index1))
		{
			return;
		}

		RuneParam &rune1 = m_param.virtual_bag_list[index1];
		RuneParam &rune2 = m_param.rune_grid[index2];
		if (rune1.IsEmpty() || rune2.IsEmpty())
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_RUNE_COMPOSE_NUM_LESS);
			return;
		}

		if (rune1.quality != rune2.quality)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_CAN_NOR_COMPOSE_DIFF_QUALITY);
			return;
		}

		ItemID rune1_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune1.quality, rune1.type);
		ItemID rune2_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune2.quality, rune2.type);
		if (rune1_id <= 0 || rune2_id <= 0)
		{
			return;
		}

		const RuneSystemComposeCfg *compose_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetComposeCfg(rune1_id, rune2_id);
		if (NULL == compose_cfg)
		{
			return;
		}

		if (m_param.magic_crystal < compose_cfg->magic_crystal_num)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_MAGIC_CRYSTAL_ENOUGH);
			return;
		}

		const RuneSystemRealIdCfg *id_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(compose_cfg->get_rune_id);
		if (NULL == id_cfg)
		{
			return;
		}

		const RuneSystemAttrCfg *attr_cfg1 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune1.quality, rune1.type, rune1.level);
		const RuneSystemAttrCfg *attr_cfg2 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune2.quality, rune2.type, rune2.level);
		if (NULL == attr_cfg1 || NULL == attr_cfg2)
		{
			return;
		}

		// 记录精华
		long long rune_jinghua = attr_cfg1->dispose_fetch_jinghua + attr_cfg2->dispose_fetch_jinghua;

		// 消耗
		rune1.Reset();
		rune2.Reset();
		m_param.magic_crystal -= compose_cfg->magic_crystal_num;

		// 给予
		rune2.quality = id_cfg->quality;
		rune2.type = id_cfg->type;
		rune2.level = this->GetRuneLevelByJingHua(id_cfg->quality, id_cfg->type, rune_jinghua);//计算等级

		this->SendOtherInfo();
		this->SendVirtualBagAllInfo();
		this->SendRuneGridAllInfo();

		this->ReCalRuneEffct();
		m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);
		m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_COMPOSE_SUCC);
		this->SendComposeInfo();
	}
}

void RuneSystem::ReqAwaken(int grid_index, int awaken_type, int roll_times)
{
	if (grid_index < 0 || grid_index >= RUNE_SYSTEM_SLOT_MAX_NUM) return;

	if (awaken_type != RUEN_AWAKEN_TYPE_COMMON && awaken_type != RUEN_AWAKEN_TYPE_DIAMOND) return;

	if (0 == roll_times)
	{
		roll_times = 1;
	}
	else if (1 == roll_times)
	{
		roll_times = 10;
	}
	else
	{
		return;
	}

	if (m_role->GetKnapsack()->IsLock() || m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	// 检查符文槽是否开启
	if (0 == (m_param.rune_slot_open_flag & (1 << grid_index)))
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_SLOT_NOT_OPEN);
		return;
	}

	// 计算消耗...策划需求，无论多少，道具直接消耗完；金钱先判断，不够直接返回
	int temp_role_roll_times = m_param.rune_gold_awaken_times;
	int consume_gold = 0;

	if (RUEN_AWAKEN_TYPE_DIAMOND == awaken_type)
	{
		for (int i = 0; i < roll_times; ++i)
		{
			RuneAwakenCost *cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAwakenCostByTimes(temp_role_roll_times);
			if (nullptr == cfg)		//表示后面没有配置了，直接退出循环...正常情况下是有的
			{
				break;
			}

			consume_gold += cfg->gold_cost;
			++temp_role_roll_times;
		}
	}
	else if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)			//道具仅判断第一次是否够
	{
		RuneAwakenCost *cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAwakenCostByTimes(m_param.rune_common_awaken_times);
		if (nullptr != cfg)
		{
			int knaspack_num = m_role->GetKnapsack()->GetItemNum(cfg->common_awaken_item.item_id);
			if (knaspack_num < cfg->common_awaken_item.num)
			{
				Protocol::SCLackItem li;
				li.item_id = cfg->common_awaken_item.item_id;
				li.item_count = cfg->common_awaken_item.num - knaspack_num;
				EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&li, sizeof(li));
				return;
			}
		}
	}

	if (consume_gold > 0)
	{
		if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	RuneSystemAwakenLimitCfg * limit_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAwakenLimitByLevel(m_param.fb_pass_layer);
	if (NULL == limit_cfg) return;

	const RuneSystemOtherCfg &other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();

	int awaken_seq = RUEN_AWAKEN_REWARD_TYPE_INVALID;
	short is_need_recal = 0;

	for (int i = 0; i < roll_times; ++i)
	{
		// 判断消耗
		RuneAwakenCost *cost_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAwakenCostByTimes(m_param.rune_common_awaken_times);
		if (NULL == cost_cfg) break;

		if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
		{
			int knaspack_num = m_role->GetKnapsack()->GetItemNum(cost_cfg->common_awaken_item.item_id);
			if (knaspack_num < cost_cfg->common_awaken_item.num)
			{
				//Protocol::SCLackItem li;
				//li.item_id = cost_cfg->common_awaken_item.item_id;
				//li.item_count = cost_cfg->common_awaken_item.num - knaspack_num;
				//EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&li, sizeof(li));
				break;
			}
		}

		std::map<int, RuneSystemAwakenCfg> &awaken_map = LOGIC_CONFIG->GetRuneSystemCfg().GetAwakenCfgMap();
		if (static_cast<unsigned int>(awaken_map.size()) <= 0) break;

		RuneAwakenParm &rune_grid_awaken = m_param.rune_grid_awaken[grid_index];

		//计算权重
		int awaken_common_total_pro = 0;
		int awaken_baodi_total_pro = 0;
		int awaken_diamond_total_pro = 0;
		std::map<int, RuneSystemAwakenCfg> temp_awaken_map;
		std::map<int, RuneSystemAwakenCfg>::iterator begin_iter = awaken_map.begin();
		for (; begin_iter != awaken_map.end(); begin_iter++)
		{
			switch (begin_iter->second.awaken_type)
			{
			case RUEN_AWAKEN_REWARD_TYPE_GONGJI:
			{
				if (rune_grid_awaken.gongji >= limit_cfg->gongji_limit)
					continue;
			}
			break;

			case RUEN_AWAKEN_REWARD_TYPE_FANGYU:
			{
				if (rune_grid_awaken.fangyu >= limit_cfg->fangyu_limit)
					continue;
			}
			break;

			case RUEN_AWAKEN_REWARD_TYPE_MAXHP:
			{
				if (rune_grid_awaken.maxhp >= limit_cfg->maxhp_limit)
					continue;
			}
			break;

			case RUEN_AWAKEN_REWARD_TYPE_ADD_PER:
			{
				if (rune_grid_awaken.add_per >= limit_cfg->addper_limit)
					continue;
			}
			break;

			default:
				break;
			}

			if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
			{
				if (begin_iter->second.common_pro <= 0)
				{
					continue;
				}

				awaken_common_total_pro += begin_iter->second.common_pro;

				if (RUEN_AWAKEN_REWARD_TYPE_GONGJI <= begin_iter->second.awaken_type && RUEN_AWAKEN_REWARD_TYPE_ADD_PER >= begin_iter->second.awaken_type)
				{
					awaken_baodi_total_pro += begin_iter->second.common_pro;
				}
			}
			else if (RUEN_AWAKEN_TYPE_DIAMOND == awaken_type)
			{
				if (begin_iter->second.diamond_pro <= 0)
				{
					continue;
				}

				awaken_diamond_total_pro += begin_iter->second.diamond_pro;
			}

			temp_awaken_map[begin_iter->second.awaken_seq] = begin_iter->second;
		}

		int awaken_total_pro = 0;
		bool is_baodi = false;
		if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
		{
			awaken_total_pro = awaken_common_total_pro;

			if (m_param.baodi >= other_cfg.awaken_baodi)
			{
				if (awaken_baodi_total_pro > 0)
				{
					is_baodi = true;
					awaken_total_pro = awaken_baodi_total_pro;
				}
			}
		}
		else if (RUEN_AWAKEN_TYPE_DIAMOND == awaken_type)
		{
			awaken_total_pro = awaken_diamond_total_pro;
		}

		if (awaken_total_pro <= 0 || static_cast<unsigned int>(temp_awaken_map.size()) <= 0)
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_AWAKEN_LIMIT);
			return;
		}

		// 开始抽奖
		int awaken_rand_value = rand() % awaken_total_pro;
		std::map<int, RuneSystemAwakenCfg>::iterator temp_begin_iter = temp_awaken_map.begin();
		for (; temp_begin_iter != temp_awaken_map.end(); temp_begin_iter++)
		{
			int temp_pro = 0;
			if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
			{
				temp_pro = temp_begin_iter->second.common_pro;

				if (is_baodi && temp_begin_iter->second.awaken_type >= RUEN_AWAKEN_REWARD_TYPE_JINGHUA)
				{
					temp_pro = 0;
				}
			}
			else
			{
				temp_pro = temp_begin_iter->second.diamond_pro;
			}

			if (awaken_rand_value < temp_pro)
			{
				awaken_seq = temp_begin_iter->second.awaken_seq;
				break;
			}
			else
			{
				awaken_rand_value -= temp_pro;
			}
		}

		std::map<int, RuneSystemAwakenCfg>::iterator awaken_item = awaken_map.find(awaken_seq);
		if (awaken_item == awaken_map.end()) return;

		switch (awaken_item->second.awaken_type)
		{
		case RUEN_AWAKEN_REWARD_TYPE_GONGJI:
		{
			rune_grid_awaken.gongji += awaken_item->second.add_value;
			if (rune_grid_awaken.gongji > limit_cfg->gongji_limit)
			{
				rune_grid_awaken.gongji = limit_cfg->gongji_limit;
			}

			is_need_recal = 1;
			m_param.is_need_recalc_awaken = 1;

			if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
			{
				m_param.baodi = 0;
			}
		}
		break;

		case RUEN_AWAKEN_REWARD_TYPE_FANGYU:
		{
			rune_grid_awaken.fangyu += awaken_item->second.add_value;
			if (rune_grid_awaken.fangyu > limit_cfg->fangyu_limit)
			{
				rune_grid_awaken.fangyu = limit_cfg->fangyu_limit;
			}

			is_need_recal = 1;
			m_param.is_need_recalc_awaken = 1;

			if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
			{
				m_param.baodi = 0;
			}
		}
		break;

		case RUEN_AWAKEN_REWARD_TYPE_MAXHP:
		{
			rune_grid_awaken.maxhp += awaken_item->second.add_value;
			if (rune_grid_awaken.maxhp > limit_cfg->maxhp_limit)
			{
				rune_grid_awaken.maxhp = limit_cfg->maxhp_limit;
			}

			is_need_recal = 1;
			m_param.is_need_recalc_awaken = 1;

			if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
			{
				m_param.baodi = 0;
			}
		}
		break;

		case RUEN_AWAKEN_REWARD_TYPE_ADD_PER:
		{
			rune_grid_awaken.add_per += awaken_item->second.add_value;
			if (rune_grid_awaken.add_per > limit_cfg->addper_limit)
			{
				rune_grid_awaken.add_per = limit_cfg->addper_limit;
			}

			is_need_recal = 1;
			m_param.is_need_recalc_awaken = 1;

			if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
			{
				m_param.baodi = 0;
			}
		}
		break;

		case RUEN_AWAKEN_REWARD_TYPE_JINGHUA:
		{
			this->AddRuneJingHua(awaken_item->second.add_value);
			m_param.baodi++;
		}
		break;

		case RUEN_AWAKEN_REWARD_TYPE_MOJING:
		{
			m_role->GetRoleShop()->AddChestShopMojing(awaken_item->second.add_value, "RuneGrideAwaken");
			m_param.baodi++;
		}
		break;

		case RUEN_AWAKEN_REWARD_TYPE_EXP:
		{
			m_role->AddExp(m_role->RecalcExp(awaken_item->second.add_value), "RuneGrideAwaken");
			m_param.baodi++;
		}
		break;

		default:
			break;
		}

		//消耗物品
		if (RUEN_AWAKEN_TYPE_COMMON == awaken_type)
		{
			m_param.rune_common_awaken_times++;
			m_role->GetKnapsack()->ConsumeItem(cost_cfg->common_awaken_item.item_id, cost_cfg->common_awaken_item.num, "RuneGrideAwaken");
		}
	}

	// 消耗金钱
	if (consume_gold > 0 && RUEN_AWAKEN_TYPE_DIAMOND == awaken_type)
	{
		m_param.rune_gold_awaken_times += roll_times;
		m_role->GetKnapsack()->GetMoney()->UseGold(consume_gold, "RuneGrideAwaken");
	}
	
	this->SendOtherInfo();
	this->SendAwakenInfo(awaken_seq, is_need_recal);
}

void RuneSystem::ReqRecaleAwaken()
{
	if (1 != m_param.is_need_recalc_awaken) return;

	this->ReCalRuneEffct();
	m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);
	this->SendRuneGridAllInfo();;
	m_param.is_need_recalc_awaken = 0;
}


int RuneSystem::GetRuneLevelByJingHua(int quality, int type, long long jinghua)
{
	for (int i = RUNE_SYSTEM_RUNE_MAX_LEVEL; i > 0; --i)
	{
		if (jinghua >= LOGIC_CONFIG->GetRuneSystemCfg().GetLevelConsumeTotalJinghua(quality, type, i))
		{
			return i;
		}
	}

	return 1;
}

void RuneSystem::ReqXunBaoOneTimes(bool is_auto_buy)
{
	if (!this->CheckHasSpace())
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ItemID item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_consume_itemid;
	int need_num = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_one_consume_num;

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	// 优先使用免费次数
	bool is_free = false;
	if (m_param.free_xunbao_times > 0)
	{
		is_free = true;
	}
	else
	{
		// 获取可消耗的背包材料列表
		short stuff_count = 0;

		//材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = item_id;
		stuff_list[stuff_count].num = need_num;
		stuff_list[stuff_count].buyable = (0 == is_auto_buy) ? false : true;

		++stuff_count;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			return;
		}

		//元宝
		Money *money = knapsack->GetMoney();
		if (consume_list.need_gold_num > 0 && !money->GoldMoreThan(consume_list.need_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	m_rune_id_set.clear();
	// 检查开放的符文id
	LOGIC_CONFIG->GetRuneSystemCfg().GetOpenRuneId(m_param.fb_pass_layer, m_rune_id_set);

	int total_weight = 0;
	for (std::set<ItemID>::const_iterator it = m_rune_id_set.begin(); it != m_rune_id_set.end(); ++it)
	{
		const RuneSystemRuneFetchCfg *fetch_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(*it);
		if (NULL != fetch_cfg)
		{
			total_weight += fetch_cfg->one_weight;
		}
	}

	if (total_weight <= 0) return;
	int rand_val = rand() % total_weight;

	ItemConfigData reward_item;

	if (0 == m_param.next_free_xunbao_timestamp)
	{
		reward_item.item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetFirstXunbaoRuneId();
		reward_item.num = 1;
	}
	else
	{
		for (std::set<ItemID>::const_iterator it = m_rune_id_set.begin(); it != m_rune_id_set.end(); ++it)
		{
			const RuneSystemRuneFetchCfg *fetch_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(*it);
			if (NULL == fetch_cfg) continue;

			if (rand_val < fetch_cfg->one_weight)
			{
				reward_item.item_id = fetch_cfg->rune_id;
				reward_item.num = fetch_cfg->reward_num;
				break;
			}

			rand_val -= fetch_cfg->one_weight;
		}
	}

	// 可以获得符文或者物品
	const RuneSystemRuneFetchCfg *reward_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(reward_item.item_id);
	if (NULL == reward_cfg)
	{
		return;
	}

	// 消耗
	if (is_free)
	{
		unsigned int now_second = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		unsigned int free_cd_s = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().free_cd;

		m_param.free_xunbao_times = 0;
		m_param.next_free_xunbao_timestamp = now_second + free_cd_s;
	}
	else
	{
		// 物品
		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "RuneSystem::ReqXunBaoOneTimes"))
		{
			return;
		}

		// 元宝
		Money *money = knapsack->GetMoney();
		if (consume_list.need_gold_num > 0)
		{
			if (!money->UseGold(consume_list.need_gold_num, "RuneXunBao", true)) return;

			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}

	// 给予
	int suipian_low = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().rune_suipian_num_low;
	int suipian_high = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().rune_suipian_num_high;
	int role_get_suipian = suipian_low;
	if (suipian_high > suipian_low)
	{
		role_get_suipian = (rand() % (suipian_high - suipian_low + 1)) + suipian_low;
	}

	// 碎片
	m_param.rune_suipian += role_get_suipian;

	int magic_crystal = 0;
	// 魔晶
	if (0 != (m_param.rune_slot_open_flag & (1 << 15)))
	{
		m_param.magic_crystal += LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_one_magic_crystal;
		magic_crystal = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_one_magic_crystal;
	}

	gamelog::g_log_rune_system.buff_printf("RuneSystem::ReqXunBaoOneTimes user[%d %s], item_id[%d], item_num[%d], get_suipian[%d], role_suipian[%d],  magic_crystal[%d] ",
		m_role->GetUID(), m_role->GetName(), item_id, 1, role_get_suipian, m_param.rune_suipian, m_param.magic_crystal);

	// 如果不是符文就直接给物品
	const RuneSystemRealIdCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(reward_item.item_id);
	if (NULL != rune_cfg)
	{
		RuneParam rune;
		rune.Reset();
		rune.quality = static_cast<char>(rune_cfg->quality);
		rune.type = static_cast<char>(rune_cfg->type);
		rune.level = 1;

		this->PutRuneToVirtualBag(rune, magic_crystal, Protocol::RUNE_SYSTEM_INFO_TYPE_RUNE_XUNBAO_INFO, "RuneSystem::ReqXunBaoOneTimes");

		// 传闻
		ItemID rune_id = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneIdByQualityAndTypeCfg(rune.quality, rune.type);
		if (rune_cfg->is_notice && rune_id > 0)
		{
			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_runesystem_one_xunbao_notice,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), rune_id);
			if (sendlen > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		gamelog::g_log_rune_system.buff_printf( "rune[quality:%d, type:%d, level:%d]", rune.quality, rune.type, rune.level);
	}
	else
	{
		m_role->GetKnapsack()->PutOrMail(ItemConfigData(reward_item.item_id, false, reward_item.num), PUT_REASON_RUNE_SYSTEM_XUNBAO);
	}

	gamelog::g_log_rune_system.commit_buff(LL_INFO);

	{
		// 其他信息
		Protocol::SCRuneSystemOtherInfo otio;
		memset(otio.suipian, 0, sizeof(otio.suipian));

		otio.pass_layer = m_param.fb_pass_layer;
		otio.rune_jinghua = m_param.rune_jinghua;
		otio.rune_suipian = m_param.rune_suipian;
		otio.magic_crystal = m_param.magic_crystal;
		otio.suipian[0] = static_cast<char>(role_get_suipian);
		otio.reserve_sh = m_param.rune_jilian_slot_open_flag;

		otio.next_free_xunbao_timestamp = m_param.next_free_xunbao_timestamp;
		otio.rune_slot_open_flag = m_param.rune_slot_open_flag;
		otio.free_xunbao_times = m_param.free_xunbao_times;
		otio.is_new_player = m_param.is_new_player;
		otio.rune_awaken_times = m_param.rune_gold_awaken_times;
		otio.best_rune_open_timestamp = m_param.best_rune_open_timestamp;

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&otio, sizeof(otio));

		// 寻宝结果
		this->SendXunbaoResult(magic_crystal, &reward_item, 1);
	}
}

void RuneSystem::ReqXunBaoTenTimes(bool is_auto_buy)
{
	const int TEN = 10;
	if (!this->CheckHasSpace(TEN))
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ItemID item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_consume_itemid;
	int need_num = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_ten_consume_num;

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	{
		// 获取可消耗的背包材料列表
		short stuff_count = 0;
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = item_id;
		stuff_list[stuff_count].num = need_num;
		stuff_list[stuff_count].buyable = (0 == is_auto_buy) ? false : true;
		++stuff_count;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			return;
		}

		//元宝
		Money *money = knapsack->GetMoney();

		if (consume_list.need_gold_num > 0 && !money->GoldMoreThan(consume_list.need_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	int get_item_count = 0;
	ItemConfigData get_item_list[TEN];

	m_rune_id_set.clear();
	// 检查开放的符文id
	LOGIC_CONFIG->GetRuneSystemCfg().GetOpenRuneId(m_param.fb_pass_layer, m_rune_id_set);

	//// 得到一个红色符文
	//int red_rune_total_weight = 0;
	//for (std::set<ItemID>::const_iterator it = m_rune_id_set.begin(); it != m_rune_id_set.end(); ++it)
	//{
	//	const RuneSystemRuneFetchCfg *fetch_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(*it);
	//	if (NULL != fetch_cfg && 1 == fetch_cfg->is_red_rune)
	//	{
	//		red_rune_total_weight += fetch_cfg->red_rune_weight;
	//	}
	//}

	//if (red_rune_total_weight <= 0) return;
	//int rand_red_val = rand() % red_rune_total_weight;
	//for (std::set<ItemID>::const_iterator it = m_rune_id_set.begin(); it != m_rune_id_set.end() && get_item_count < TEN; ++it)
	//{
	//	const RuneSystemRuneFetchCfg *fetch_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(*it);
	//	if (NULL != fetch_cfg && 1 == fetch_cfg->is_red_rune)
	//	{
	//		if (rand_red_val < fetch_cfg->red_rune_weight)
	//		{
	//			get_item_list[get_item_count].item_id = fetch_cfg->rune_id;
	//			get_item_list[get_item_count].num = fetch_cfg->reward_num;
	//			++get_item_count;
	//			break;
	//		}

	//		rand_red_val -= fetch_cfg->red_rune_weight;
	//	}
	//}

	// 剩余十次，必出被策划干掉了
	int total_weight = 0;
	for (std::set<ItemID>::const_iterator it = m_rune_id_set.begin(); it != m_rune_id_set.end(); ++it)
	{
		const RuneSystemRuneFetchCfg *fetch_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(*it);
		if (NULL != fetch_cfg)
		{
			total_weight += fetch_cfg->ten_weight;
		}
	}

	if (total_weight <= 0) return;

	for (int i = 0; i < TEN; ++i)
	{
		int rand_val = rand() % total_weight;

		for (std::set<ItemID>::const_iterator it = m_rune_id_set.begin(); it != m_rune_id_set.end() && get_item_count < TEN; ++it)
		{
			const RuneSystemRuneFetchCfg *fetch_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRuneFetchCfg(*it);
			if (NULL == fetch_cfg) continue;

			if (rand_val < fetch_cfg->ten_weight)
			{
				get_item_list[get_item_count].item_id = fetch_cfg->rune_id;
				get_item_list[get_item_count].num = fetch_cfg->reward_num;
				++get_item_count;
				break;
			}

			rand_val -= fetch_cfg->ten_weight;
		}
	}

	// 消耗
	{
		// 物品
		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
		{
			return;
		}

		// 元宝
		Money *money = knapsack->GetMoney();
		if (consume_list.need_gold_num > 0)
		{
			if (!money->UseGold(consume_list.need_gold_num, __FUNCTION__, true)) return;

			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}

	// 给予
	int suipian_low = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().rune_suipian_num_low;
	int suipian_high = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().rune_suipian_num_high;

	int role_get_suipian = 0;
	char suipian[RUNE_SYSTEM_XUNBAO_RUNE_MAX_COUNT]; memset(suipian, 0, sizeof(suipian));
	for (int i = 0; i < TEN; ++i)
	{
		suipian[i] = suipian_low;
		if (suipian_high > suipian_low)
		{
			suipian[i] = (rand() % (suipian_high - suipian_low + 1)) + suipian_low;
		}
		role_get_suipian += static_cast<int>(suipian[i]);
	}

	// 碎片
	m_param.rune_suipian += role_get_suipian;

	// 魔晶
	int magic_crystal = 0;
	if (0 != (m_param.rune_slot_open_flag & (1 << 15)))
	{
		magic_crystal = (TEN * (LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().xunbao_one_magic_crystal));
		m_param.magic_crystal += magic_crystal;
	}

	// 符文或物品
	int rune_count = 0;
	RuneParam rune_list[TEN];
	bool is_notice_list[TEN] = { false };

	for (int i = 0; i < get_item_count && i < TEN; ++i)
	{
		const RuneSystemRealIdCfg *id_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(get_item_list[i].item_id);
		if (NULL != id_cfg)
		{
			rune_list[rune_count].quality = static_cast<char>(id_cfg->quality);
			rune_list[rune_count].type = static_cast<char>(id_cfg->type);
			rune_list[rune_count].level = 1;
			++rune_count;

			if (id_cfg->is_notice)
			{
				is_notice_list[i] = true;
			}
		}
		else
		{
			m_role->GetKnapsack()->PutOrMail(get_item_list[i], PUT_REASON_RUNE_SYSTEM_XUNBAO);
		}
	}

	this->PutRuneListToVirtualBag(rune_list, rune_count, magic_crystal, Protocol::RUNE_SYSTEM_INFO_TYPE_RUNE_XUNBAO_INFO, __FUNCTION__);

	{
		Protocol::SCRuneSystemOtherInfo otio;

		UNSTD_STATIC_CHECK(sizeof(suipian) == sizeof(otio.suipian));
		memset(otio.suipian, 0, sizeof(otio.suipian));

		otio.pass_layer = m_param.fb_pass_layer;
		otio.rune_jinghua = m_param.rune_jinghua;
		otio.rune_suipian = m_param.rune_suipian;
		otio.magic_crystal = m_param.magic_crystal;
		memcpy(otio.suipian, suipian, sizeof(otio.suipian));
		otio.reserve_sh = m_param.rune_jilian_slot_open_flag;

		otio.next_free_xunbao_timestamp = m_param.next_free_xunbao_timestamp;
		otio.rune_slot_open_flag = m_param.rune_slot_open_flag;
		otio.free_xunbao_times = m_param.free_xunbao_times;
		otio.is_new_player = m_param.is_new_player;
		otio.rune_awaken_times = m_param.rune_gold_awaken_times;
		otio.best_rune_open_timestamp = m_param.best_rune_open_timestamp;

		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&otio, sizeof(otio));

		//抽奖结果
		this->SendXunbaoResult(magic_crystal, get_item_list, get_item_count);
	}

	// 传闻
	for (int i = 0; i < TEN && i < get_item_count; ++i)
	{
		if (is_notice_list[i] && get_item_list[i].item_id > 0)
		{
			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_runesystem_ten_xunbao_notice,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), get_item_list[i].item_id);
			if (sendlen > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::ReqXunBaoTenTimes user[%d %s], item_id[%d], item_num[%d], get_suipian[%d], role_suipian[%d], magic_crystal[%d]",
		m_role->GetUID(), m_role->GetName(), item_id, need_num, role_get_suipian, m_param.rune_suipian, m_param.magic_crystal);
}

void RuneSystem::SendXunbaoResult(int magic_crystal, ItemConfigData *item_list, int item_num)
{
	Protocol::SCRuneSystemXunBaoResult rsxr;

	rsxr.jinghua_box_magic_crystal = magic_crystal;
	rsxr.item_count = 0;

	for (; NULL != item_list && rsxr.item_count < item_num && rsxr.item_count < RUNE_SYSTEM_XUNBAO_TIMES_MAX;)
	{
		rsxr.item_list[rsxr.item_count].item_id = item_list[rsxr.item_count].item_id;
		rsxr.item_list[rsxr.item_count].num = item_list[rsxr.item_count].num;
		++rsxr.item_count;
	}

	int send_len = UNSTD_OFFSETOFF(Protocol::SCRuneSystemXunBaoResult, item_list) + sizeof(rsxr.item_list[0]) * rsxr.item_count;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&rsxr, send_len);
}

void RuneSystem::DisposeOne(int virtual_index)
{
	if (this->IsInvalidVirtualIndex(virtual_index))
	{
		return;
	}

	RuneParam &rune = m_param.virtual_bag_list[virtual_index];
	if (rune.IsEmpty())
	{
		return;
	}

	const RuneSystemAttrCfg *attr_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, rune.level);
	if (NULL == attr_cfg)
	{
		return;
	}

	int quality = rune.quality;
	int type = rune.type;
	int level = rune.level;

	// 消耗
	rune.Reset();

	// 给予
	++ m_empty_grids;
	m_param.rune_jinghua += attr_cfg->dispose_fetch_jinghua;

	m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_DECOMPOSE_SUCC);

	this->SendOtherInfo();
	this->SendVirtualBagAllInfo();

	gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::DisposeOne user[%d %s], dismpose_rune[quality:%d, type:%d, level:%d], fetch_jinghua[%lld], jinghua[%lld]",
		m_role->GetUID(), m_role->GetName(), quality, type, level, attr_cfg->dispose_fetch_jinghua, m_param.rune_jinghua);
}

void RuneSystem::DisposeOneKey(Protocol::CSRuneSystemDisposeOneKey *req)
{
	bool is_need_notice_client = false;
	for(int i = 0; i < req->list_count && i < RUNE_SYSTEM_BAG_MAX_GRIDS; i++)
	{
		if (this->IsInvalidVirtualIndex(req->dispose_list[i]))
		{
			continue;
		}

		RuneParam &rune = m_param.virtual_bag_list[req->dispose_list[i]];
		if (rune.IsEmpty())
		{
			continue;
		}

		const RuneSystemAttrCfg *attr_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(rune.quality, rune.type, rune.level);
		if (NULL == attr_cfg)
		{
			continue;
		}

		int quality = rune.quality;
		int type = rune.type;
		int level = rune.level;

		// 消耗
		rune.Reset();

		// 给予
		++ m_empty_grids;
		m_param.rune_jinghua += attr_cfg->dispose_fetch_jinghua;
		is_need_notice_client = true;

		gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::OneKeyDispose user[%d %s], dismpose_rune[quality:%d, type:%d, level:%d], fetch_jinghua[%lld], jinghua[%lld]",
			m_role->GetUID(), m_role->GetName(), quality, type, level, attr_cfg->dispose_fetch_jinghua, m_param.rune_jinghua);
	}

	if (is_need_notice_client)
	{
		this->SendOtherInfo();
		this->SendVirtualBagAllInfo();
		m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_DECOMPOSE_SUCC);
	}
}

bool RuneSystem::AddRuneByItemId(ItemID item_id)
{
	if (!this->CheckHasSpace())
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
		return false;
	}

	const RuneSystemRealIdCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(item_id);
	if (NULL == rune_cfg)
	{
		return false;
	}

	RuneParam rune;
	rune.Reset();
	rune.quality = static_cast<char>(rune_cfg->quality);
	rune.type = static_cast<char>(rune_cfg->type);
	rune.level = 1;

	this->PutRuneToVirtualBag(rune, 0, Protocol::RUNE_SYSTEM_INFO_TYPE_INVAILD, "RuneSystem::AddRuneByItemId");
	return true;
}

bool RuneSystem::UseRuneBox(int box_type, int level_limit, short &use_num)
{
	if (box_type <= RUNE_BOX_TYPE_INVALID || box_type > RUNE_BOX_TYPE_MAX || level_limit < 0)
	{
		return false;
	}

	const RuneSystemOtherCfg &other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
	int max_get_num_once = 0;
	if(RUNE_BOX_TYPE_JINGHUA == box_type)
	{
		max_get_num_once = other_cfg.jinghua_box_max;
	}
	else if(RUNE_BOX_TYPE_RUNE_AND_JINGHUA == box_type)
	{
		max_get_num_once = other_cfg.rune_box_max;
	}

	if (max_get_num_once <= 0)
	{
		return false;
	}

	if(m_empty_grids < max_get_num_once)
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
		return false;
	}

	const int max_use_num = m_empty_grids / max_get_num_once;
	use_num = use_num > max_use_num ? max_use_num : use_num;
	// 至少需要使用个数个空格子
	int need_grid_num = use_num;

	int get_rune_num = 0;
	static RuneParam get_rune_list[RUNE_SYSTEM_BAG_MAX_GRIDS];

	for (int i = 0; i < RUNE_SYSTEM_BAG_MAX_GRIDS; ++i)
	{
		get_rune_list[i].Reset();
	}
	
	switch (box_type)
	{
	case RUNE_BOX_TYPE_JINGHUA:
	{
		need_grid_num *= other_cfg.jinghua_box_max;

		if (!this->CheckHasSpace(need_grid_num))
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
			return false;
		}

		for (int i = 0; i < use_num && i < max_use_num && get_rune_num < RUNE_SYSTEM_BAG_MAX_GRIDS; ++i)
		{
			int item_num = 0;

			if (other_cfg.jinghua_box_max > other_cfg.jinghua_box_min)
			{
				item_num = rand() % (other_cfg.jinghua_box_max - other_cfg.jinghua_box_min + 1) + other_cfg.jinghua_box_min;
			}
			else
			{
				item_num = other_cfg.jinghua_box_min;
			}

			for (int j = 0; j < item_num && j < RUNE_SYSTEM_BOX_REWAED_MAX_ITEM; ++j)
			{
				ItemID item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOpenBoxGetItemId(box_type, level_limit);
				if (item_id <= 0)
				{
					continue;
				}

				const RuneSystemRealIdCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(item_id);
				if (NULL != rune_cfg)
				{
					get_rune_list[get_rune_num].Reset();
					get_rune_list[get_rune_num].quality = static_cast<char>(rune_cfg->quality);
					get_rune_list[get_rune_num].type = static_cast<char>(rune_cfg->type);
					get_rune_list[get_rune_num].level = 1;
					get_rune_num++;
				}
			}
		}

		if (get_rune_num > 0)
		{
			int add_magic_crystal = 0;

			if (level_limit >= other_cfg.rune_compose_need_layer)
			{
				m_param.magic_crystal += other_cfg.jinghua_box_magic_crystal;
				add_magic_crystal = other_cfg.jinghua_box_magic_crystal;
				this->SendOtherInfo();
			}

			this->PutRuneListToVirtualBag(get_rune_list, get_rune_num, add_magic_crystal, Protocol::RUNE_SYSTEM_INFO_TYPE_OPEN_BOX_INFO, "UseRuneBox::RuneBox");
		}
		else
		{
			return false;
		}
	}
	break;
	
	case RUNE_BOX_TYPE_RUNE_AND_JINGHUA:
	{
		need_grid_num *= other_cfg.rune_box_max;

		if (!this->CheckHasSpace(need_grid_num))
		{
			m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_BAG_NO_ENOUGH_SPACE);
			return false;
		}

		for (int i = 0; i < use_num && i < max_use_num && get_rune_num < RUNE_SYSTEM_BAG_MAX_GRIDS; ++i)
		{
			int item_num = 0;
			if (other_cfg.rune_box_max > other_cfg.rune_box_min)
			{
				item_num = rand() % (other_cfg.rune_box_max - other_cfg.rune_box_min + 1) + other_cfg.rune_box_min;
			}
			else
			{
				item_num = other_cfg.rune_box_min;
			}

			for (int j = 0; j < item_num && j < RUNE_SYSTEM_BOX_REWAED_MAX_ITEM; ++j)
			{
				ItemID item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOpenBoxGetItemId(box_type, level_limit);
				if (item_id <= 0)
				{
					continue;
				}

				const RuneSystemRealIdCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(item_id);
				if (NULL != rune_cfg)
				{
					get_rune_list[get_rune_num].Reset();
					get_rune_list[get_rune_num].quality = static_cast<char>(rune_cfg->quality);
					get_rune_list[get_rune_num].type = static_cast<char>(rune_cfg->type);
					get_rune_list[get_rune_num].level = 1;
					get_rune_num++;
				}
			}
		}

		if (get_rune_num > 0)
		{
			int add_magic_crystal = 0;

			if (level_limit >= other_cfg.rune_compose_need_layer)
			{
				m_param.magic_crystal += other_cfg.jinghua_box_magic_crystal;
				add_magic_crystal = other_cfg.jinghua_box_magic_crystal;
				this->SendOtherInfo();
			}

			this->PutRuneListToVirtualBag(get_rune_list, get_rune_num, add_magic_crystal, Protocol::RUNE_SYSTEM_INFO_TYPE_OPEN_BOX_INFO, "UseRuneBox::JingHuaBox");
		}
		else
		{
			return false;
		}
	}
	break;

	default:
		break;
	}

	return true;
}

void RuneSystem::AddRuneJingHua(long long jinghua)
{
	if (jinghua <= 0)
	{
		return;
	}

	m_param.rune_jinghua += jinghua;

	this->SendOtherInfo();
}

void RuneSystem::PutRuneTowerRewardByItemId(ItemID item_id)
{
	const RuneSystemRealIdCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(item_id);
	if (NULL == rune_cfg)
	{
		return;
	}

	RuneParam rune; rune.Reset();
	rune.quality = static_cast<char>(rune_cfg->quality);
	rune.type = static_cast<char>(rune_cfg->type);
	rune.level = 1;

	for (int index = 0; index < RUNE_SYSTEM_BAG_MAX_GRIDS; ++index)
	{
		RuneParam &bag_rune = m_param.virtual_bag_list[index];
		if (bag_rune.IsEmpty())
		{
			bag_rune = rune;
			--m_empty_grids;

			gamelog::g_log_rune_system.buff_printf("[quality:%d, type:%d, level:%d],", bag_rune.quality, bag_rune.type, bag_rune.level);
			break;
		}
	}

	gamelog::g_log_rune_system.buff_printf("),  RuneTowerReward[%d]", item_id);
	gamelog::g_log_rune_system.commit_buff(LL_INFO);
}

void RuneSystem::OnRuneTowerFetchTime()
{
	const RuneTowerOtherCfg &cfg = LOGIC_CONFIG->GetRuneTowerCfg().GetOtherCfg();
	if (m_param.fb_offline_time >= cfg.offline_time_max)
	{
		m_role->NoticeNum(errornum::EN_RUNE_TOWER_OFFLINE_TIME_MAX);
		return;
	}

	if (m_param.fb_fetch_time_count >= cfg.offline_time_free_count)
	{
		m_role->NoticeNum(errornum::EN_RUNE_TOWER_OFFLINE_TIME_FETCHED);
		return;
	}

	m_param.fb_fetch_time_count++;
	this->AddRuneTowerOfflineTime(cfg.offline_time_free, 1);
}

void RuneSystem::OnRuneTowerAutoFb()
{
	if (m_param.fb_today_layer >= m_param.fb_pass_layer)
	{
		return;
	}

	int reward_jinghua = 0;

	int index_count = 0;
	static const int MAX_INDEX_COUNT = MAX_ATTACHMENT_ITEM_NUM * 20;
	ItemConfigData item_cfg_list[MAX_INDEX_COUNT];

	for (int i = m_param.fb_today_layer + 1; i <= m_param.fb_pass_layer; i++)
	{
		const RuneTowerLayerCfg *cfg = LOGIC_CONFIG->GetRuneTowerCfg().GetRuneTowerLayerCfg(i);
		if (NULL == cfg)
		{
			return;
		}

		reward_jinghua += cfg->normal_reward_rune_exp;

		for (int k = 0; k < MAX_ATTACHMENT_ITEM_NUM; k++)
		{
			const ItemConfigData &item_data = cfg->normal_reward_item_list[k];
			if (item_data.item_id > 0)
			{
				ItemExtern::PutInItemConfigList(MAX_INDEX_COUNT, item_cfg_list, &index_count, item_data.item_id, item_data.num, item_data.is_bind);
			}
		}

		EventHandler::Instance().OnPassRuneTowerFB(m_role, i);
	}

	m_param.fb_today_layer = m_param.fb_pass_layer;

	this->AddRuneJingHua(reward_jinghua);

	for (int i = 0; i < index_count && i <= MAX_INDEX_COUNT - MAX_ATTACHMENT_ITEM_NUM; i += MAX_ATTACHMENT_ITEM_NUM)
	{
		m_role->GetKnapsack()->PutListOrMail(item_cfg_list + i, PUT_REASON_RUNE_TOWER);
	}

	{
		Protocol::SCRuneTowerAutoReward pro;
		pro.reward_jinghua = reward_jinghua;
		pro.item_count = 0;

		for (int i = 0; i < index_count && i < MAX_INDEX_COUNT && i < Protocol::SCRuneTowerAutoReward::MAX_REWARD_COUNT; i++)
		{
			pro.item_list[i].item_id = item_cfg_list[i].item_id;
			pro.item_list[i].num = item_cfg_list[i].num;
			pro.item_count++;
		}

		int length = sizeof(pro) - (Protocol::SCRuneTowerAutoReward::MAX_REWARD_COUNT - pro.item_count) * sizeof(pro.item_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, length);
	}

	this->SendRuneTowerInfo();
}

void RuneSystem::OnRuneTowerPassLayer(int pass_layer)
{
	if (pass_layer > m_param.fb_pass_layer)
	{
		m_param.fb_pass_layer = pass_layer;

		this->CheckOpenRuneSlotAndId();
	}

	if (pass_layer > m_param.fb_today_layer)
	{
		m_param.fb_today_layer = pass_layer;
	}

	this->SendRuneTowerInfo();
	this->SendOtherInfo();
}
short RuneSystem::AddRuneTowerOfflineTime(int offline_time, short max_count)
{
	int offline_time_max = LOGIC_CONFIG->GetRuneTowerCfg().GetOtherCfg().offline_time_max;

	short add_count = 0;
	for (int i = 0; i < max_count; i++)
	{
		if (m_param.fb_offline_time >= offline_time_max)
		{
			break;
		}

		add_count++;
		m_param.fb_offline_time += offline_time;
	}

	if (add_count > 0)
	{
		this->SendRuneTowerInfo();
	}

	return add_count;
}

void RuneSystem::SendRuneTowerInfo()
{
	Protocol::SCRuneTowerInfo pro;
	pro.pass_layer = m_param.fb_pass_layer;
	pro.fb_today_layer = m_param.fb_today_layer;
	pro.offline_time = m_param.fb_offline_time;
	pro.add_exp = m_param.fb_add_exp;
	pro.add_jinghua = m_param.fb_add_jinghua;
	pro.add_equip_blue = m_param.fb_add_equip_blue;
	pro.add_equip_purple = m_param.fb_add_equip_purple;
	pro.add_equip_orange = m_param.fb_add_equip_orange;
	pro.fetch_time_count = m_param.fb_fetch_time_count;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
}

void RuneSystem::OnRuneTowerOfflineTime(unsigned int last_save_time)
{
	if (m_param.fb_offline_time <= 0 || last_save_time <= 0)
	{
		return;
	}

	int offline_time = (int)(EngineAdapter::Instance().Time() - last_save_time);
	if (offline_time < 120)
	{
		return;
	}

	if (offline_time > m_param.fb_offline_time)
	{
		offline_time = m_param.fb_offline_time;
	}

	const RuneTowerLayerCfg *cfg = LOGIC_CONFIG->GetRuneTowerCfg().GetRuneTowerLayerCfg(m_param.fb_pass_layer);
	if (NULL == cfg)
	{
		return;
	}

	int monster_num = (int)(offline_time * cfg->kill_monster_speed);
	if (monster_num <= 0)
	{
		return;
	}

	m_param.fb_offline_time -= offline_time;

	long long reward_exp = 0;
	int reward_jinghua = 0;
	int reward_equip_blue = 0;
	int reward_equip_purple = 0;
	int reward_equip_orange = 0;
	int reward_mojing = 0;

	int recycl_equip_blue = 0;
	int recycl_equip_purple = 0;
	int recycl_equip_orange = 0;

	int index_count = 0;
	static const int MAX_INDEX_COUNT = MAX_ATTACHMENT_ITEM_NUM * 20;
	ItemConfigData item_cfg_list[MAX_INDEX_COUNT];

	// 通关奖励
	if (cfg->monster_num > 0)
	{
		int layer_count = monster_num / cfg->monster_num;

		for (int i = 0; i < layer_count; i++)
		{
			reward_jinghua += cfg->normal_reward_rune_exp;

			for (int k = 0; k < MAX_ATTACHMENT_ITEM_NUM; k++)
			{
				const ItemConfigData &item_data = cfg->normal_reward_item_list[k];
				if (item_data.item_id > 0)
				{
					ItemExtern::PutInItemConfigList(MAX_INDEX_COUNT, item_cfg_list, &index_count, item_data.item_id, item_data.num, item_data.is_bind);
				}
			}
		}
	}

	// 杀怪奖励
	for (int i = 0; i < monster_num; i++)
	{
		// 符文精华
		if (rand() % 10000 < cfg->monster_rune_exp_rate)
		{
			int add_rune_exp = cfg->monster_rune_exp_min;
			if (cfg->monster_rune_exp_max > 0 && cfg->monster_rune_exp_max >= cfg->monster_rune_exp_min)
			{
				add_rune_exp = cfg->monster_rune_exp_min + rand() % (cfg->monster_rune_exp_max - cfg->monster_rune_exp_min + 1);
			}
			reward_jinghua += add_rune_exp;
		}

		int temp_item_count = 0;
		static ItemConfigData temp_item_list[DropConfig::DROP_ITEM_PROB_MAX];

		int temp_reward_exp = 0;
		MONSTERPOOL->GetMonsterDrop(cfg->monster_id, temp_item_list, &temp_item_count, &temp_reward_exp, NULL, NULL);

		reward_exp += static_cast<long long>(temp_reward_exp);

		// 物品
		for (int k = 0; k < temp_item_count; k++)
		{
			ItemConfigData &item_data = temp_item_list[k];

			const ItemBase *item_base = ITEMPOOL->GetItem(item_data.item_id);
			if (NULL != item_base && ItemBase::I_TYPE_EQUIPMENT == item_base->GetItemType())
			{
				short item_color = item_base->GetColor();
				if (ItemBase::I_COLOR_BLUE == item_color) reward_equip_blue += item_data.num;
				else if (ItemBase::I_COLOR_PURPLE == item_color) reward_equip_purple += item_data.num;
				else if (ItemBase::I_COLOR_ORANGE == item_color) reward_equip_orange += item_data.num;

				// 回收
				if (item_base->GetColor() <= ItemBase::I_COLOR_BLUE 
					|| !m_role->IsProfSuitable((char)item_base->GetLimitProf())
					|| !m_role->GetKnapsack()->HaveSpace())
				{
					if (RECYCL_MOJING == item_base->GetRecyclType(NULL))
					{
						reward_mojing += item_base->GetRecyclGet(NULL) * item_data.num;

						if (ItemBase::I_COLOR_BLUE == item_color) recycl_equip_blue += item_data.num;
						else if (ItemBase::I_COLOR_PURPLE == item_color) recycl_equip_purple += item_data.num;
						else if (ItemBase::I_COLOR_ORANGE == item_color) recycl_equip_orange += item_data.num;
						continue;
					}
				}

				ItemDataWrapper item_wrapper;
				if (FallingItem::GetPickItem(cfg->monster_id, item_data.item_id, item_data.num, item_data.is_bind, item_wrapper, NULL))
				{
					m_role->GetKnapsack()->Put(item_wrapper, PUT_REASON_RUNE_TOWER);
				}
			}
			else
			{
				ItemExtern::PutInItemConfigList(MAX_INDEX_COUNT, item_cfg_list, &index_count, item_data.item_id, item_data.num, item_data.is_bind);
			}
		}
	}

	for (int i = 0; i < index_count && i <= MAX_INDEX_COUNT - MAX_ATTACHMENT_ITEM_NUM; i += MAX_ATTACHMENT_ITEM_NUM)
	{
		m_role->GetKnapsack()->PutListOrMail(item_cfg_list + i, PUT_REASON_RUNE_TOWER);
	}

	Protocol::SCRuneTowerOfflineInfo pro;
	pro.old_level = m_role->GetLevel();

	m_role->AddExp(reward_exp, "RuneTower");
	this->AddRuneJingHua(reward_jinghua);
	m_role->GetRoleShop()->AddChestShopMojing(reward_mojing, "RuneTower");

	m_param.fb_add_exp += reward_exp;
	m_param.fb_add_jinghua += reward_jinghua;
	m_param.fb_add_equip_blue += reward_equip_blue;
	m_param.fb_add_equip_purple += reward_equip_purple;
	m_param.fb_add_equip_orange += reward_equip_orange;

	pro.fb_offline_time = m_param.fb_offline_time;
	pro.guaji_time = offline_time;
	pro.kill_monster_num = monster_num;
	pro.new_level = m_role->GetLevel();
	pro.add_exp = reward_exp;
	pro.add_jinghua = reward_jinghua;
	pro.add_equip_blue = reward_equip_blue;
	pro.add_equip_purple = reward_equip_purple;
	pro.add_equip_orange = reward_equip_orange;
	pro.add_mojing = reward_mojing;
	pro.recycl_equip_blue = recycl_equip_blue;
	pro.recycl_equip_purple = recycl_equip_purple;
	pro.recycl_equip_orange = recycl_equip_orange;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&pro, sizeof(pro));
}

void RuneSystem::GMSetRuneTower(int pass_layer, int today_layer)
{
	this->OnRuneTowerPassLayer(pass_layer);
	this->SendOtherInfo();
}

void RuneSystem::SendComposeInfo()
{
	Protocol::SCRuneSystemComposeInfo cmd;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

int RuneSystem::GetRuneQualityByItemId(ItemID item_id)
{
	const RuneSystemRealIdCfg *rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetRealIdCfg(item_id);
	if (NULL == rune_cfg)
	{
		return 0;
	}

	return (int)rune_cfg->quality;
}

void RuneSystem::SendAllInfo()
{
	this->SendOtherInfo();
	this->CheckOpenRuneSlotAndId();
	this->SendVirtualBagAllInfo();
	this->SendRuneGridAllInfo();
	this->SendZhulingAllInfo();
	this->SendBestRuneInfo();
}

void RuneSystem::GmOpera(int type, int p1, int p2, int p3, int p4)
{
	switch (type)
	{
	case Protocol::RUNE_SYSTEM_REQ_TYPE_ALL_INFO:
		{
			this->SendAllInfo();
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_DISPOSE_ONE:
		{
			this->DisposeOne(p1);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_COMPOSE:
		{
			bool is_bag_index1 = (0 != p2) ? true : false;
			bool is_bag_index2 = (0 != p4) ? true : false;
			this->ReqComposeRune(p1, is_bag_index1, p3, is_bag_index2);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_SET_RUAN:
		{
			this->ReqSetRune(p1, p2);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_XUNBAO_ONE:
		{
			this->ReqXunBaoOneTimes(true);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_XUNBAO_TEN:
		{
			this->ReqXunBaoTenTimes(true);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_UPLEVEL:
		{
			this->ReqUpRuneLevel(p1);
		}
		break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_RAND_ZHILING_SLOT:
		{
			this->RandZhulingSlot();
		}
	break;

	case Protocol::RUNE_SYSTEM_REQ_TYPE_ZHULING:
		{
			this->Zhuling(p1);
		}
	break;

	case 11:
		{
			m_param.magic_crystal = p1;
			m_param.rune_jinghua = p2;
			m_param.rune_suipian = p3;
		}
		break;

	default:
		break;
	}
}

int RuneSystem::RecalcFangJuAddFangyu(int fangju_fangyu)
{
	Attribute fangju_fangyu_ret = static_cast<Attribute>(fangju_fangyu * this->GetSpecialEffectValuPercentByType(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_FANGYU));

	const RuneSystemOtherCfg &best_rune_other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
	const SpecialRuneAttrConfig * const best_rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(best_rune_other_cfg.best_rune_item);
	// 终极符文属性加成
	if (m_param.best_rune_is_activated && best_rune_cfg != nullptr)
	{
		fangju_fangyu_ret += static_cast<Attribute>(fangju_fangyu_ret * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
	}

	return fangju_fangyu_ret;
}

int RuneSystem::RecalcFangJuAddMaxHp(int fangju_maxhp)
{
	Attribute fangju_maxhp_ret = static_cast<Attribute>(fangju_maxhp * this->GetSpecialEffectValuPercentByType(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_HP));

	const RuneSystemOtherCfg &best_rune_other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
	const SpecialRuneAttrConfig * const best_rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(best_rune_other_cfg.best_rune_item);
	// 终极符文属性加成
	if (m_param.best_rune_is_activated && best_rune_cfg != nullptr)
	{
		fangju_maxhp_ret += static_cast<Attribute>(fangju_maxhp_ret * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
	}

	return fangju_maxhp_ret;
}

int RuneSystem::RecalcFangJuAddShanbi(int wuqi_shanbi)
{
	Attribute wuqi_shanbi_ret = static_cast<Attribute>(wuqi_shanbi * this->GetSpecialEffectValuPercentByType(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_SHANBI));

	const RuneSystemOtherCfg &best_rune_other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
	const SpecialRuneAttrConfig * const best_rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(best_rune_other_cfg.best_rune_item);
	// 终极符文属性加成
	if (m_param.best_rune_is_activated && best_rune_cfg != nullptr)
	{
		wuqi_shanbi_ret += static_cast<Attribute>(wuqi_shanbi_ret * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
	}

	return wuqi_shanbi_ret;
}

int RuneSystem::RecalcFangJuAddJianren(int wuqi_jianren)
{
	Attribute wuqi_jianren_ret = static_cast<Attribute>(wuqi_jianren * this->GetSpecialEffectValuPercentByType(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_JIANREN));

	const RuneSystemOtherCfg &best_rune_other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
	const SpecialRuneAttrConfig * const best_rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(best_rune_other_cfg.best_rune_item);
	// 终极符文属性加成
	if (m_param.best_rune_is_activated && best_rune_cfg != nullptr)
	{
		wuqi_jianren_ret += static_cast<Attribute>(wuqi_jianren_ret * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
	}

	return wuqi_jianren_ret;
}

int RuneSystem::RecalcWuQiAddGongJi(int wuqi_gongji)
{
	Attribute wuqi_gongji_ret =  static_cast<Attribute>(wuqi_gongji * this->GetSpecialEffectValuPercentByType(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_WUQI_GONGJI));

	const RuneSystemOtherCfg &best_rune_other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();
	const SpecialRuneAttrConfig * const best_rune_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(best_rune_other_cfg.best_rune_item);
	// 终极符文属性加成
	if (m_param.best_rune_is_activated && best_rune_cfg != nullptr)
	{
		wuqi_gongji_ret += static_cast<Attribute>(wuqi_gongji_ret * (best_rune_cfg->attr_percent * ROLE_ATTR_PER));
	}

	return wuqi_gongji_ret;
}

void RuneSystem::ReqSetRune(int virtual_index, int grid_index)
{
	if (this->IsInvalidVirtualIndex(virtual_index) || this->IsInvalidGridIndex(grid_index))
	{
		return;
	}

	// 检查符文槽是否开启
	if (0 == (m_param.rune_slot_open_flag & (1 << grid_index)))
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_SLOT_NOT_OPEN);
		return;
	}

	RuneParam &bag_rune = m_param.virtual_bag_list[virtual_index];
	RuneParam &grid_rune = m_param.rune_grid[grid_index];

	if (bag_rune.IsEmpty())
	{
		return;
	}

	// 符文精华不能装备
	if (RUNE_TYPE_RUNEJINGHUA == bag_rune.type)
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_RUNE_JINGHUA_NOT_PUTON);
		return;
	}

	// 除了要装备的槽外，不能装备属性有一样的符文
	std::set<int> rune_type_set; rune_type_set.clear();

	for (int i = 0; i < LOGIC_CONFIG->GetRuneSystemCfg().GetRuneSlotNum() && i < RUNE_SYSTEM_SLOT_MAX_NUM; ++i)
	{
		if (i == grid_index)
		{
			continue;
		}

		RuneParam &temp_grid_rune = m_param.rune_grid[i];
		if (temp_grid_rune.IsEmpty())
		{
			continue;
		}

		const RuneSystemAttrCfg *attr_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(temp_grid_rune.quality, temp_grid_rune.type, temp_grid_rune.level);
		if (NULL == attr_cfg)
		{
			continue;
		}
		
		if (rune_type_set.end() == rune_type_set.find(attr_cfg->types))
		{
			rune_type_set.insert(attr_cfg->types);
		}
	}

	const RuneSystemAttrCfg *attr_cfg1 = LOGIC_CONFIG->GetRuneSystemCfg().GetAttrCfg(bag_rune.quality, bag_rune.type, bag_rune.level);
	if (NULL == attr_cfg1)
	{
		return;
	}

	if (rune_type_set.find(attr_cfg1->types) != rune_type_set.end())
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_ATTR_IS_SAME);
		return;
	}

	static RuneParam tmp_rune;
	tmp_rune.Reset();
	tmp_rune = grid_rune;
	grid_rune = bag_rune;
	bag_rune = tmp_rune;

	if (bag_rune.IsEmpty())
	{
		++m_empty_grids;
	}

	this->SendVirtualBagAllInfo();
	this->SendRuneGridAllInfo();
	this->ReCalRuneEffct();
	this->CheckActivateCondition();

	m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);
	m_role->NoticeNum(noticenum::NT_RUNE_SYSTEM_SET_RUNE_SUCC);

	gamelog::g_log_rune_system.printf(LL_INFO, " RuneSystem::ReqSetRune user[%d %s],  bag_rune[quality:%d, type:%d, level:%d]  , grid_rune[quality:%d, type:%d, level:%d]",
	                                   m_role->GetUID(), m_role->GetName(), bag_rune.quality, bag_rune.type, bag_rune.level, grid_rune.quality, grid_rune.type, grid_rune.level);
}

void RuneSystem::PutRuneListToVirtualBag(const RuneParam rune[], int size, int magic_crystal, int info_type, const char *reason)
{
	if (NULL == rune)
	{
		return;
	}

	gamelog::g_log_rune_system.buff_printf("reason[%s] user[%d %s] rune_list(", reason, m_role->GetUID(), m_role->GetName());

	static Protocol::SCRuneSystemBagInfo rsbi;
	rsbi.info_type = info_type;
	rsbi.jinghua_box_magic_crystal = magic_crystal;
	rsbi.count = 0;

	int list_count = 0;
	for (int index = 0; index < RUNE_SYSTEM_BAG_MAX_GRIDS && list_count < size; ++ index)
	{
		RuneParam &bag_rune = m_param.virtual_bag_list[index];
		if (bag_rune.IsEmpty())
		{
			bag_rune = rune[list_count];
			++list_count;
			--m_empty_grids;

			rsbi.bag_list[rsbi.count].quanlity = bag_rune.quality;
			rsbi.bag_list[rsbi.count].type = bag_rune.type;
			rsbi.bag_list[rsbi.count].level = static_cast<char>(bag_rune.level);
			rsbi.bag_list[rsbi.count].index = index;
			++rsbi.count;

			gamelog::g_log_rune_system.buff_printf("[quality:%d, type:%d, level:%d],", bag_rune.quality, bag_rune.type, bag_rune.level);
		}
	}

	gamelog::g_log_rune_system.buff_printf("),  chou_count[%d]", list_count);
	gamelog::g_log_rune_system.commit_buff(LL_INFO);

	int length = sizeof(rsbi) - sizeof(rsbi.bag_list[0]) * (RUNE_SYSTEM_BAG_MAX_GRIDS - rsbi.count);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rsbi, length);
}

void RuneSystem::PutRuneToVirtualBag(const RuneParam &rune, int magic_crystal, int info_type, const char *reason)
{
	this->PutRuneListToVirtualBag(&rune, 1, magic_crystal, info_type, reason);
}

bool RuneSystem::IsInvalidGridIndex(int grid_index) 
{ return grid_index < 0 || grid_index >= RUNE_SYSTEM_SLOT_MAX_NUM || grid_index >= LOGIC_CONFIG->GetRuneSystemCfg().GetRuneSlotNum(); }

int CompareRuneStruc(const void *arg1, const void *arg2)
{
	RuneParam *s1 = (RuneParam*)arg1;
	RuneParam *s2 = (RuneParam*)arg2;

	if (s1->quality > s2->quality)
	{
		return -1;
	}
	else if (s1->quality < s2->quality)
	{
		return 1;
	}
	else if (s1->type < s2->type)
	{
		return -1;
	}
	else if (s1->type > s2->type)
	{
		return 1;
	}
	return s1->level > s2->level;
}

static bool JHSortFunc(const RuneParam &rune1, const RuneParam &rune2)
{
	return rune1.quality > rune2.quality; // 这里请不要用 >= 不然标准库会断言 
}

void RuneSystem::SortVirtrulBag()
{
	std::vector<RuneParam> rune_jinghua_vec; // 将符文精华找出来
	rune_jinghua_vec.clear();

	for (int i = 0; i < RUNE_SYSTEM_BAG_MAX_GRIDS; ++i)
	{
		RuneParam &bag_rune = m_param.virtual_bag_list[i];

		if (bag_rune.IsEmpty()) continue;

		if (RUNE_TYPE_RUNEJINGHUA == bag_rune.type)
		{
			rune_jinghua_vec.push_back(bag_rune);
			bag_rune.Reset();
		}
	}

	if (!rune_jinghua_vec.empty())
	{
		std::sort(rune_jinghua_vec.begin(), rune_jinghua_vec.end(), &JHSortFunc);
	}

	m_empty_grids = 0;
	qsort(m_param.virtual_bag_list, RUNE_SYSTEM_BAG_MAX_GRIDS, sizeof(RuneParam), CompareRuneStruc);

	for (int index = RUNE_SYSTEM_BAG_MAX_GRIDS - 1; index >= 0; --index)
	{
		RuneParam &rune = m_param.virtual_bag_list[index];
		if (!rune.IsEmpty())
		{
			break;
		}

		++m_empty_grids;
	}

	// 再将符文精华加到最后面
	int empty_index = RUNE_SYSTEM_BAG_MAX_GRIDS - m_empty_grids;
	for (int i = 0; i < (int)rune_jinghua_vec.size(); ++i)
	{
		m_param.virtual_bag_list[empty_index] = rune_jinghua_vec[i];
		++ empty_index;
		-- m_empty_grids;
	}
}

bool RuneSystem::TransformAttrType(int type, int &real_type)
{
	switch (type)
	{
	case RUNE_ATTR_TYPE_GONGJI:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI;
		}
		break;

	case RUNE_ATTR_TYPE_MAXHP:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP;
		}
		break;

	case RUNE_ATTR_TYPE_BAOJI:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI;
		}
		break;

	case RUNE_ATTR_TYPE_SHANBI:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI;
		}
		break;

	case RUNE_ATTR_TYPE_MINGZHONG:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG;
		}
		break;

	case RUNE_ATTR_TYPE_JIANREN:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN;
		}
		break;

	case RUNE_ATTR_TYPE_FANGYU:
		{
			real_type = CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU;
		}
		break;

	default:
		return false;
	}

	return true;
}

bool RuneSystem::CheckIsActiveSpecialEffect(int effect_type)
{
	std::map<short, double>::iterator it_map = m_special_buff_list.find(effect_type);
	return it_map != m_special_buff_list.end();
}

void RuneSystem::ActiveSpecialEffectByRuneType(int type, double value, int add_per, int fuwen_index)
{
	switch (type)
	{
	case RUNE_ATTR_TYPE_WUQI_GONGJI:
		{
			this->ActiveSpecialEffect(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_WUQI_GONGJI, value, add_per, fuwen_index);
		}
		break;

	case RUNE_ATTR_TYPE_FANGJU_HP:
		{
			this->ActiveSpecialEffect(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_HP, value, add_per, fuwen_index);
		}
		break;

	case RUNE_ATTR_TYPE_FANGJU_SHANBI:
		{
			this->ActiveSpecialEffect(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_SHANBI, value, add_per, fuwen_index);
		}
		break;

	case RUNE_ATTR_TYPE_FANGJU_JIANREN:
		{
			this->ActiveSpecialEffect(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_JIANREN, value, add_per, fuwen_index);
		}
		break;

	case RUNE_ATTR_TYPE_FANGJU_FANGYU:
		{
			this->ActiveSpecialEffect(RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_FANGJU_FANGYU, value, add_per, fuwen_index);
		}
		break;

	case RUNE_ATTR_TYPE_EXP_FETCH:
		{
			this->ActiveSpecialEffect(RUNE_SPECIAL_EFFECT_TYPE_ADD_KILL_MONSTER_EXP, value, add_per, fuwen_index);
		}
		break;

	default:
		break;
	}
}

void RuneSystem::ActiveSpecialEffect(int effect_type, double value, int add_per, int fuwen_index)
{
	if (effect_type <= RUNE_SPECIAL_EFFECT_TYPE_ADD_PER_INVALID || effect_type >= RUNE_SPECIAL_EFFECT_TYPE_COUNT || value <= 0)
	{
		return;
	}

	if (fuwen_index < 0 || fuwen_index >= RUNE_SYSTEM_SLOT_MAX_NUM) return;

	m_special_buff_list[static_cast<short>(effect_type)] += (value * ROLE_ATTR_PER) * (1 + add_per * ROLE_ATTR_PER);

	const RuneZhulingGradeConfig *cur_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingGradeCfg(fuwen_index, m_param.run_zhuling_list[fuwen_index].grade);
	if (NULL != cur_cfg)
	{
		m_special_buff_list[static_cast<short>(effect_type)] += ((value * ROLE_ATTR_PER) * (cur_cfg->special_add * ROLE_ATTR_PER));
	}
}

void RuneSystem::NotActiveSpecialEffect(int effect_type)
{
	std::map<short, double>::iterator it_map = m_special_buff_list.find(effect_type);
	if (it_map != m_special_buff_list.end())
	{
		m_special_buff_list.erase(it_map);
	}
}

void RuneSystem::SendVirtualBagAllInfo()
{
	this->SortVirtrulBag();

	static Protocol::SCRuneSystemBagInfo rsbi;
	rsbi.info_type = Protocol::RUNE_SYSTEM_INFO_TYPE_ALL_BAG_INFO;
	rsbi.jinghua_box_magic_crystal = 0;
	rsbi.count = 0;

	for (int index = 0; index < RUNE_SYSTEM_BAG_MAX_GRIDS; ++ index)
	{
		RuneParam &rune = m_param.virtual_bag_list[index];
		rsbi.bag_list[rsbi.count].quanlity = rune.quality;
		rsbi.bag_list[rsbi.count].type = rune.type;
		rsbi.bag_list[rsbi.count].level = rune.level;
		rsbi.bag_list[rsbi.count].index = index;
		++rsbi.count;
	}

	int length = sizeof(rsbi) - sizeof(rsbi.bag_list[0]) * (RUNE_SYSTEM_BAG_MAX_GRIDS - rsbi.count);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rsbi, length);
}

void RuneSystem::SendRuneGridAllInfo()
{
	static Protocol::SCRuneSystemRuneGridInfo rsgi;

	UNSTD_STATIC_CHECK(sizeof(rsgi.rune_grid) == sizeof(m_param.rune_grid));
	memcpy(rsgi.rune_grid, m_param.rune_grid, sizeof(rsgi.rune_grid));

	UNSTD_STATIC_CHECK(sizeof(rsgi.rune_grid_awaken) == sizeof(m_param.rune_grid_awaken));
	memcpy(rsgi.rune_grid_awaken, m_param.rune_grid_awaken, sizeof(rsgi.rune_grid_awaken));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rsgi, sizeof(rsgi));
}

void RuneSystem::SendOtherInfo()
{
	static Protocol::SCRuneSystemOtherInfo otio;
	memset(otio.suipian, 0, sizeof(otio.suipian));

	otio.pass_layer = m_param.fb_pass_layer;
	otio.rune_jinghua = m_param.rune_jinghua;
	otio.rune_suipian = m_param.rune_suipian;
	otio.magic_crystal = m_param.magic_crystal;

	otio.next_free_xunbao_timestamp = m_param.next_free_xunbao_timestamp;
	otio.rune_slot_open_flag = m_param.rune_slot_open_flag;
	otio.free_xunbao_times = m_param.free_xunbao_times;
	otio.reserve_sh = m_param.rune_jilian_slot_open_flag;
	otio.is_new_player = m_param.is_new_player;
	otio.rune_awaken_times = m_param.rune_gold_awaken_times;

	otio.best_rune_open_timestamp = m_param.best_rune_open_timestamp;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&otio, sizeof(otio));
}

void RuneSystem::SendAwakenInfo(short seq, short is_need_recalc)
{
	static Protocol::SCRuneSystemRuneGridAwakenInfo otio;
	otio.awaken_seq = seq;
	otio.is_need_recalc = is_need_recalc;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&otio, sizeof(otio));
}

void RuneSystem::ResetRuneLevel(RuneParam &rune)
{
	switch (rune.type)
	{
	case RUNE_TYPE_EXP:
	case RUNE_TYPE_FENGMANG:
	case RUNE_TYPE_SUIJIA:
	case RUNE_TYPE_XIANYOU:
	case RUNE_TYPE_LINGQIAO:
	case RUNE_TYPE_FENSUI:
		break;

	case RUNE_TYPE_GONGJI:
	case RUNE_TYPE_MAXHP:
	case RUNE_TYPE_BAOJI:
	case RUNE_TYPE_SHANBI:
	case RUNE_TYPE_MINGZHONG:
	case RUNE_TYPE_FANGYU:
	case RUNE_TYPE_SHIELD:
	{
		if (RUNE_QUALITY_KIND_WHITE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 4.0f));
		}
		else if (RUNE_QUALITY_KIND_BLUE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 8.0f));
		}
		else if (RUNE_QUALITY_KIND_PURPLE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 6.0f));
		}
		else if (RUNE_QUALITY_KIND_ORANGE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 5.0f));
		}
		else if (RUNE_QUALITY_KIND_RED == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 2.5f));
		}
		// RUNE_QUALITY_KIND_RED 之后的是后面加添的 不改
	}
	break;

	case RUNE_TYPE_PROTECT:
	case RUNE_TYPE_XIEJIA:
	case RUNE_TYPE_XIANGONG:
	case RUNE_TYPE_CHANGSHENG:
	case RUNE_TYPE_JIANGANG:
	case RUNE_TYPE_SHALU:
	{
		if (RUNE_QUALITY_KIND_WHITE == rune.quality)
		{
			//rune.level = rune.level;
		}
		else if (RUNE_QUALITY_KIND_BLUE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 2.0f));
		}
		else if (RUNE_QUALITY_KIND_PURPLE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 1.9f));
		}
		else if (RUNE_QUALITY_KIND_ORANGE == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 1.6f));
		}
		else if (RUNE_QUALITY_KIND_RED == rune.quality)
		{
			rune.level = static_cast<short>(ceil(rune.level / 1.7f));
		}
		// RUNE_QUALITY_KIND_RED 之后的是后面加添的 不改
	}
	break;
	} // end switch
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////
void RuneSystem::CheckOpenRuneSlotAndId()
{
	int pass_layer = m_param.fb_pass_layer;
	if (pass_layer < 0)
	{
		return;
	}

	// 符文槽开启
	const RuneSystemSlotOpenCfg *open_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSlotOpenCfg(pass_layer);
	if (NULL == open_cfg)
	{
		return;
	}

	// 检查符文槽是否开启
	int open_slot_index = open_cfg->open_rune_slot;
	int role_level = m_role->GetLevel();
	for (int i = 0; i <= open_slot_index && i < RUNE_SYSTEM_SLOT_MAX_NUM; ++i)
	{
		if (0 == (m_param.rune_slot_open_flag & (1 << i)))
		{
			m_param.rune_slot_open_flag |= (1 << i);

			gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::OpenRuneSlot Succ user[%d %s], open_slot_index[%d], pass_layer[%d], open_flag[%d]",
				m_role->GetUID(), m_role->GetName(), i, pass_layer, m_param.rune_slot_open_flag);

		}


		// 祭炼符文槽开启
		const RuneSystemJiLianSlotOpenCfg *jilian_open_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetJiLianSlotOpenCfg(i);
		if (NULL == jilian_open_cfg)
		{
			continue;
		}

		if ((0 == (m_param.rune_jilian_slot_open_flag & (1 << i))) && (role_level >= jilian_open_cfg->open_level))
		{
			m_param.rune_jilian_slot_open_flag |= (1 << i);

			gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::OpenRuneJiLianSlot Succ user[%d %s], open_slot_index[%d], pass_layer[%d], open_flag[%d]",
				m_role->GetUID(), m_role->GetName(), i, pass_layer, m_param.rune_slot_open_flag);
		}
	}

	// 检查符文合成是否开启
	int compose_open_need_layer = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().rune_compose_need_layer;
	if (pass_layer >= compose_open_need_layer && 0 == (m_param.rune_slot_open_flag & (1 << 15)))
	{
		m_param.rune_slot_open_flag |= (1 << 15);

		gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::RuneComposeOpenSucc user[%d %s], pass_layer[%d], open_flag[%d]",
			m_role->GetUID(), m_role->GetName(), pass_layer, m_param.rune_slot_open_flag);
	}
}

void RuneSystem::RandZhulingSlot()
{
	const RuneSystemOtherCfg &other_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg();

	if (m_param.zhuling_slot_bless >= other_cfg.zhuling_slot_max_value)
	{
		return;
	}


	bool is_use_item = false;

	{
		// 计算消耗
		ItemID item_id = other_cfg.jilian_consume_itemid;
		int need_num = other_cfg.jilian_one_consume_num;

		static ItemExtern::ItemConsumeList consume_list;
		consume_list.Reset();

		//优先材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = item_id;
		stuff_list[0].num = need_num;
		stuff_list[0].buyable = false;

		// 检查物品
		if (ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, false))
		{
			// 消耗物品
			if (consume_list.count > 0 && m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
			{
				is_use_item = true;
			}
		}
	}

	if (!is_use_item)
	{
		// 检查元宝
		if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(other_cfg.zhuling_cost))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		// 消耗元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(other_cfg.zhuling_cost, "RuneSystem::RandZhulingSlot"))
		{
			return;
		}
	}

	int total_weight = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingSlotCfgTotalWeight();
	int max_index = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingSlotCfgCount();
	int rand_weight = RandomNum(total_weight);
	for (int index = 0; index < max_index; ++ index)
	{
		const RuneZhulingSlotConfig *cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingSlotCfg(index);
		if (NULL == cfg)
		{
			continue;
		}

		if (rand_weight < cfg->weight)
		{
			int value = 0;
			if (cfg->type == RuneZhulingSlotConfig::TYPE_FIX)
			{
				value = cfg->param1;
			}
			else if (cfg->type == RuneZhulingSlotConfig::TYPE_PERCENT)
			{
				value = static_cast<int>(m_param.zhuling_slot_bless * (cfg->param1 / 100.0f));
			}

			if ((long long)m_param.zhuling_slot_bless + value > other_cfg.zhuling_slot_max_value)
			{
				m_param.zhuling_slot_bless = other_cfg.zhuling_slot_max_value;
			}
			else if (m_param.zhuling_slot_bless + value <= 0)
			{
				m_param.zhuling_slot_bless = 0;
			}
			else
			{
				m_param.zhuling_slot_bless += value;
			}

			this->SendZhulingResultInfo(index);
			break;
		}

		rand_weight -= cfg->weight;
	}
}

void RuneSystem::Zhuling(int rune_index)
{
	if (rune_index < 0 || rune_index >= RUNE_SYSTEM_SLOT_MAX_NUM)
	{
		return;
	}

	// 检查符文槽是否开启
	if (0 == (m_param.rune_slot_open_flag & (1 << rune_index)))
	{
		m_role->NoticeNum(errornum::EN_RUNE_SYSTEM_SLOT_NOT_OPEN);
		return;
	}

	RuneZhuLingParam &zhuling_info = m_param.run_zhuling_list[rune_index];

	const RuneZhulingGradeConfig *cur_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingGradeCfg(rune_index, zhuling_info.grade);
	const RuneZhulingGradeConfig *next_cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetZhulingGradeCfg(rune_index, zhuling_info.grade + 1);
	if (NULL == cur_cfg || NULL == next_cfg)
	{
		return;
	}

	if (0 == m_param.zhuling_slot_bless)
	{
		return;
	}

	if (zhuling_info.zhuling_bless + m_param.zhuling_slot_bless > INT_MAX)
	{
		; zhuling_info.zhuling_bless = INT_MAX;
	}
	else
	{
		zhuling_info.zhuling_bless += m_param.zhuling_slot_bless;
	}
	m_param.zhuling_slot_bless = 0;

	if (zhuling_info.zhuling_bless >= cur_cfg->up_grade_need_bless)
	{
		m_param.zhuling_slot_bless = zhuling_info.zhuling_bless - cur_cfg->up_grade_need_bless;
		zhuling_info.zhuling_bless = 0;
		++ zhuling_info.grade;
		m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);

		if (0 != next_cfg->is_broadcast)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_runesystem_zhuling,
				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), rune_index, zhuling_info.grade);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	this->SendZhulingAllInfo();
}

void RuneSystem::SendZhulingResultInfo(int index)
{
	if (index < 0) return;

	static Protocol::SCRuneSystemZhulingRandResultInfo rszrri;
	rszrri.index = index;
	rszrri.zhuling_slot_bless = m_param.zhuling_slot_bless;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rszrri, sizeof(rszrri));
}

void RuneSystem::SendZhulingAllInfo()
{
	static Protocol::SCRuneSystemZhulingAllInfo rszai;

	rszai.zhuling_slot_bless = m_param.zhuling_slot_bless;

	for (int i = 0; i < RUNE_SYSTEM_SLOT_MAX_NUM; ++ i)
	{
		rszai.run_zhuling_list[i].grade = m_param.run_zhuling_list[i].grade;
		rszai.run_zhuling_list[i].zhuling_bless = m_param.run_zhuling_list[i].zhuling_bless;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rszai, sizeof(rszai));
}

void RuneSystem::OnRoleUpLevel(int old_level, int level)
{
	this->CheckOpenRuneSlotAndId();
	this->CheckActivateBestRuneFun(old_level, level);
	this->SendOtherInfo();
}

// 激活终极符文功能
void RuneSystem::CheckActivateBestRuneFun(int old_level, int level)
{
	if (old_level > level || level <= 0)
		return;
	
	if (!m_param.best_rune_open_flag)			// 终极符文未开启，检查条件
	{
		const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_BEST_RUNE);
		if (nullptr != fun_open_cfg)
		{	
			// 达到开启的限制的玩家
			if (level >= fun_open_cfg->role_level)
			{
				m_param.best_rune_open_flag = 1;
				m_param.best_rune_open_timestamp = (unsigned int)EngineAdapter::Instance().Time();
				
				// 记录新玩家的功能开启标记
				if (old_level < fun_open_cfg->role_level)
				{
					m_param.is_new_player = 1;
				}
			}
		}
	}

	this->SendBestRuneInfo();
}

// 检查激活
void RuneSystem::CheckActivateCondition()
{
	// 未开启或不是新玩家或已达到条件
	if ( (!m_param.best_rune_open_flag) || (!m_param.is_new_player) || (m_param.is_reached_reward_best_rune_flag) )
		return;

	const int need_red_rune_num = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().need_red_rune_num;
	const int small_target_need_rune_quality_kind = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_need_rune_quality_kind;
	const int small_target_need_rune_num = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_need_rune_num;
	const unsigned int free_time_limit = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().best_rune_open_continue_time * SECOND_PER_HOUR;
	const unsigned int now_time = (unsigned int)EngineAdapter::Instance().Time();

	// 达标条件
	int red_rune_count = 0, small_target_rune_num_count = 0;	
	for (int grid_index = 0; grid_index < RUNE_SYSTEM_SLOT_MAX_NUM && grid_index < LOGIC_CONFIG->GetRuneSystemCfg().GetRuneSlotNum(); ++grid_index)	
	{
		if (!m_param.rune_grid[grid_index].IsEmpty())
		{
			if (RUNE_QUALITY_KIND_RED == m_param.rune_grid[grid_index].quality)
			{
				++red_rune_count;
			}

			if (small_target_need_rune_quality_kind < RUNE_QUALITY_KIND_MAX && m_param.rune_grid[grid_index].quality >= small_target_need_rune_quality_kind)
			{
				++small_target_rune_num_count;
			}
		}
	}
	
	// 免费时间内
	if(now_time <= (m_param.best_rune_open_timestamp + free_time_limit))
	{		
		if ((need_red_rune_num > 0) && (red_rune_count >= need_red_rune_num))
		{
			// 可以领取称号卡
			m_param.rune_small_target_title_card_can_get = 1;

			// 可以领取激活卡
			m_param.is_reached_reward_best_rune_flag = 1;
		}
		else if ((!m_param.rune_small_target_title_card_can_get) && (small_target_need_rune_num > 0) && (small_target_rune_num_count >= small_target_need_rune_num))
		{
			// 可以领取称号卡
			m_param.rune_small_target_title_card_can_get = 1;
		}
	}

	// 下发协议
	this->SendBestRuneInfo();
}

// 直接激活不做条件判断，只在请求激活处理参数检查，避免出现消耗物品不激活的问题
void RuneSystem::ActivateBestRune(int parm)
{	
	// 激活
	m_param.best_rune_is_activated = 1;
	m_role->NoticeNum(noticenum::NT_BEST_RUNE_ACTIVE_SUCC);

	// 未领取称号卡
	if (!m_param.rune_small_target_title_card_is_got)
	{
		// 如果直接激活了大目标，小目标奖励直接放背包
		this->GetRuneSmallTargetTitleCard(true, true);	
	}

	// 属性加成
	m_role->ReCalcAttr(CharIntAttrs::RECALC_RESON_RUNE_SYSTEM);
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_EQUIPMENT);

	// 下发协议
	this->SendBestRuneInfo();	

	// 激活传闻
	int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_runesystem_best_rune_activate, 
						m_role->GetUID(), m_role->GetName(), m_role->GetCamp(), parm);
	if (len > 0)
	{
		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
	}

	gamelog::g_log_rune_system.printf(LL_INFO, "RuneSystem::ReqActivateBestRune User[%d %s] ,active_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_param.best_rune_is_activated);
}

// 购买终极符文
void RuneSystem::ReqBuyBestRune()
{
	// 功能未开启
	if (!m_param.best_rune_open_flag)
	{
		m_role->NoticeNum(errornum::EN_BEST_RUNE_FUN_NO_OPEN);
		return;
	}

	// 已经领取激活卡
	if (m_param.best_rune_activate_card_is_got)
	{
		m_role->NoticeNum(errornum::EN_HAS_GOT_BEST_RUNE_ACTIVATE_CARD);
		return;
	}	

	const int buy_best_rune_cost = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().buy_best_rune_cost;
	if (buy_best_rune_cost <= 0)
	{
		m_role->NoticeNum(errornum::EN_BUY_BEST_RUNE_ACTIVATE_CARD_FAIL);
		return;
	}

	// 元宝购买
	this->GetBestRunActivateCard(false);
}

// 免费获取终极符文
void RuneSystem::ReqGetBestRune()
{
	// 功能未开启
	if (!m_param.best_rune_open_flag)
	{
		m_role->NoticeNum(errornum::EN_BEST_RUNE_FUN_NO_OPEN);
		return;
	}

	// 已经领取激活卡
	if (m_param.best_rune_activate_card_is_got)
	{
		m_role->NoticeNum(errornum::EN_HAS_GOT_BEST_RUNE_ACTIVATE_CARD);
		return;
	}

	// 没有满足领取条件
	if (!m_param.is_reached_reward_best_rune_flag)
	{
		m_role->NoticeNum(errornum::EN_UNREACH_ACTIVATE_BEST_RUNE);
		return;
	}

	// 免费获取
	this->GetBestRunActivateCard(true);
}

// 获取终极符文激活卡
void RuneSystem::GetBestRunActivateCard(bool is_free)
{
	// 检查背包空间
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	// 奖励
	const int return_item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().best_rune_item;
	const int buy_best_rune_cost = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().buy_best_rune_cost;
	const SpecialRuneAttrConfig* cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(return_item_id);
	if (cfg == nullptr || cfg->special_rune_id != return_item_id)
	{
		m_role->NoticeNum(errornum::EN_GOT_BEST_RUNE_ACTIVATE_CARD_FAIL);
		return;
	}

	// 元宝购买
	if (!is_free)
	{
		// 消耗元宝
		if (!m_role->GetKnapsack()->GetMoney()->UseGold(buy_best_rune_cost, "ReqBuyBestRune"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}
	
	ItemConfigData item_config_data;
	item_config_data.item_id = return_item_id;
	item_config_data.is_bind = 1;
	item_config_data.num = 1;
	m_role->GetKnapsack()->Put(item_config_data, PUT_REASON_BEST_RUNE_ACTIVATE_CARD);

	// 无论是购买领取，还是免费领取的。 都算已领取
	m_param.best_rune_activate_card_is_got = 1;
	m_param.is_reached_reward_best_rune_flag = 0;
	this->SendBestRuneInfo();
}

// 使用激活卡
bool RuneSystem::UseBestRuneActivateCard(int item_id, int num)
{
	// 功能未开启
	if (!m_param.best_rune_open_flag)
	{
		m_role->NoticeNum(errornum::EN_BEST_RUNE_FUN_NO_OPEN);
		return false;
	}

	// 已经激活
	if (m_param.best_rune_is_activated)
	{
		m_role->NoticeNum(errornum::EN_HAS_ACTIVATE_BEST_RUNE);
		return false;
	}

	// 是否已锁定
	if (m_role->GetSublock()->CheckHasLock())
	{
		return false;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}
		
	const int return_item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().best_rune_item;
	const SpecialRuneAttrConfig* cfg = LOGIC_CONFIG->GetRuneSystemCfg().GetSpecialRuneAttrCfg(return_item_id);
	if (cfg == nullptr || cfg->special_rune_id != return_item_id)
	{
		m_role->NoticeNum(errornum::EN_ACTIVATE_BEST_RUNE_FAIL);
		return false;
	}
	
	// 检查消耗	
	if (num < 0 || item_id != return_item_id)
	{
		return false;
	}	

	// 消耗,激活终极符文	
	this->ActivateBestRune(cfg->attr_percent / 100);
	return true;
}

// 购买伙伴小目标称号卡
void RuneSystem::ReqBuyRuneSmallTargetTitleCard()
{
	// 已经领取激活卡
	if (m_param.rune_small_target_title_card_is_got)
	{
		m_role->NoticeNum(errornum::EN_HAS_GOT_SMALL_TARGET_TITLE_CARD);
		return;
	}

	const int small_target_buy_reward_item_cost = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_buy_reward_item_cost;
	if (small_target_buy_reward_item_cost <= 0)
	{
		m_role->NoticeNum(errornum::EN_BUY_SMALL_TARGET_TITLE_CARD_FAIL);
		return;
	}

	// 领取奖励
	this->GetRuneSmallTargetTitleCard(false, false);
}

// 免费获取伙伴小目标称号卡
void RuneSystem::ReqGetRuneSmallTargetTitleCard()
{
	// 已经领取激活卡
	if (m_param.rune_small_target_title_card_is_got)
	{
		m_role->NoticeNum(errornum::EN_HAS_GOT_BEST_RUNE_ACTIVATE_CARD);
		return;
	}

	// 没有满足领取条件
	if (!m_param.rune_small_target_title_card_can_get)
	{
		m_role->NoticeNum(errornum::EN_UNREACH_ACTIVATE_SMALL_TARGET);
		return;
	}

	// 领取奖励
	this->GetRuneSmallTargetTitleCard(true, false);
}

void RuneSystem::GetRuneSmallTargetTitleCard(bool is_free, bool is_special_get)
{
	do 
	{
		// 检查背包空间,背包空间满,直接发邮件
		if (!m_role->GetKnapsack()->HaveSpace())
		{
			if (is_special_get)
			{
				// 奖励
				const int return_item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_reward_item;
				static MailContentParam contentparam;
				contentparam.Reset();
				const int item_count = 0;

				contentparam.item_list[item_count].item_id = return_item_id;
				contentparam.item_list[item_count].num = 1;
				contentparam.item_list[item_count].is_bind = 1;

				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_runesystem_rune_small_target);

				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}

				break;
			}
			else
			{
				m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			}

			return;
		}


		// 是否免费领取
		if (!is_free)
		{
			const int small_target_buy_reward_item_cost = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_buy_reward_item_cost;
			// 消耗元宝
			if (!m_role->GetKnapsack()->GetMoney()->UseGold(small_target_buy_reward_item_cost, "ReqBuyRuneSmallTargetTitleCard"))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}

		// 奖励
		const int return_item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_reward_item;
		ItemConfigData item_config_data;
		item_config_data.item_id = return_item_id;
		item_config_data.is_bind = 1;
		item_config_data.num = 1;
		m_role->GetKnapsack()->Put(item_config_data, PUT_REASON_RUNE_SMALL_TARGET_TITLE_CARD);

	} while (0);
	
	// 无论是购买领取，还是免费领取的。 都算已领取
	m_param.rune_small_target_title_card_is_got = 1;
	m_param.rune_small_target_title_card_can_get = 0;
	this->SendBestRuneInfo();
}

// 使用激活卡
void RuneSystem::UseRuneSmallTargetTitleCard(int item_id, int num)
{
	// 已激活
	if (m_param.rune_small_target_title_card_is_activated)
	{
		return;
	}

	const int return_item_id = LOGIC_CONFIG->GetRuneSystemCfg().GetOterCfg().small_target_reward_item;
	// 检查消耗	
	if (num > 0 && item_id == return_item_id)
	{
		m_param.rune_small_target_title_card_is_activated = 1;
		this->SendBestRuneInfo();
	}	
}

// 下发终极符文功能信息
void RuneSystem::SendBestRuneInfo()
{
	Protocol::SCRuneSystemBestRuneInfo scrsbri;
	scrsbri.best_rune_can_activated = m_param.is_reached_reward_best_rune_flag;
	scrsbri.best_rune_is_activated = m_param.best_rune_is_activated;
	scrsbri.best_rune_activate_card_is_got = m_param.best_rune_activate_card_is_got;

	scrsbri.rune_small_target_title_card_is_activated = m_param.rune_small_target_title_card_is_activated;
	scrsbri.rune_small_target_title_card_can_get = m_param.rune_small_target_title_card_can_get;
	scrsbri.rune_small_target_title_card_is_got = m_param.rune_small_target_title_card_is_got;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&scrsbri, sizeof(scrsbri));
}