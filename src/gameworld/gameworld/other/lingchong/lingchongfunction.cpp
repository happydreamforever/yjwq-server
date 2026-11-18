#include "lingchongfunction.hpp"
#include "lingchongmanager.hpp"
#include "lingchongconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "other/rolegoal/rolegoalconfig.hpp"
#include "other/upgradeskill/upgradeskillconfig.hpp"
#include "obj/character/role.h"
#include "other/event/eventhandler.hpp"
#include "servercommon/errornum.h"
#include "servercommon/struct/lingchongparam.hpp"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/commondata.hpp"
#include "world.h"
#include "item/itempool.h"
#include "item/knapsack.h"
#include "other/sublock/sublock.hpp"
#include "other/rolegoal/rolegoal.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"

static const int CLEAR_BLESS_VAL_TIME_HOUR = 6;

bool LingChongFunction::Upgrade(Role *role, bool is_auto_buy, int *new_grade)
{
	if (nullptr == role)
	{
		return false;
	}

	Knapsack *knapsack = role->GetKnapsack();
	if (nullptr == knapsack)
	{
		return false;
	}

	if (knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	LingChongManager *lingchogn_mgr = role->GetLingChongManager();
	if(nullptr == lingchogn_mgr)
	{
		return false;
	}

	LingChongParam *lingchong_param = lingchogn_mgr->GetParam();
	if (nullptr == lingchong_param)
	{
		return false;
	}

	if (!lingchong_param->IsActived())
	{
		role->NoticeNum(errornum::EN_LINGCHONG_NOT_EXIST);
		return false;
	}

	short old_grade = lingchong_param->grade;
	short old_bless_val = lingchong_param->grade_bless_val;

	const LingChongGradeConfig *curr_grade_cfg = LOGIC_CONFIG->GetLingChongConfig().GetGradeConfig(old_grade);
	if (nullptr == curr_grade_cfg)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_CANNOT_UPGRADE);
		return false;
	}

	const LingChongGradeConfig *target_grade_cfg = LOGIC_CONFIG->GetLingChongConfig().GetGradeConfig(old_grade + 1);
	if (nullptr == target_grade_cfg)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_CANNOT_UPGRADE);
		return false;
	}

	const LingChongUpGradeProbConfig *upgrade_prob_cfg = LOGIC_CONFIG->GetLingChongConfig().GetUpGradeProbConfig(old_grade, old_bless_val);
	if (nullptr == upgrade_prob_cfg)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_CANNOT_UPGRADE);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; 
	consume_list.Reset();

	{
		// 进阶符
		int stuff_count = 0;
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

		short upgrade_stuff_num = role->GetKnapsack()->Count(curr_grade_cfg->upgrade_stuff2_id);
		// 如果有限时进阶丹, 则优先使用
		if (upgrade_stuff_num > 0)
		{
			stuff_list[stuff_count].item_id = curr_grade_cfg->upgrade_stuff2_id;
			stuff_list[stuff_count].num = upgrade_stuff_num >= curr_grade_cfg->upgrade_stuff_count ? curr_grade_cfg->upgrade_stuff_count : upgrade_stuff_num;
			stuff_list[stuff_count].buyable = is_auto_buy ? true : false;

			++stuff_count;
		}

		// 如果限时进阶丹用完了，还不够一次批量使用，就使用普通进阶丹
		if (upgrade_stuff_num < curr_grade_cfg->upgrade_stuff_count && stuff_count < ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM)
		{
			stuff_list[stuff_count].item_id = curr_grade_cfg->upgrade_stuff_id;
			stuff_list[stuff_count].num = curr_grade_cfg->upgrade_stuff_count - upgrade_stuff_num;
			stuff_list[stuff_count].buyable = is_auto_buy ? true : false;

			++stuff_count;
		}

		if (!ItemExtern::GetConsumeListByOrder(role, false, stuff_count, stuff_list, &consume_list, false))
		{
			return false;
		}
	}

	if (consume_list.count <= 0 && consume_list.need_gold_num <= 0 && consume_list.need_bind_gold_num <= 0)
	{
		return false;
	}

	{
		// 消耗
		bool is_use_bind_gold = false;

		if (consume_list.need_bind_gold_num > 0)
		{
			is_use_bind_gold = true;
		}
		if (is_use_bind_gold && !role->GetKnapsack()->GetMoney()->AllGoldMoreThan(consume_list.need_bind_gold_num))
		{
			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}

		if (!is_use_bind_gold && consume_list.need_gold_num > 0 && !role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_list.need_gold_num))
		{
			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}

		// 道具扣除
		if (consume_list.count > 0 && !role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "LingChongUpgrade"))
		{
			return false;
		}

		// 绑元和非绑只消耗其中一种, 绑元优先
		if (is_use_bind_gold && !role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_bind_gold_num, "LingChongUpgrade"))
		{
			return false;
		}
		if (!is_use_bind_gold && consume_list.need_gold_num > 0 && !role->GetKnapsack()->GetMoney()->UseGold(consume_list.need_gold_num, "LingChongUpgrade"))
		{
			return false;
		}
	}

	{
		// 生效
		int rand_val = RandomNum(10000);
		bool succeeded = false;
		if (rand_val < upgrade_prob_cfg->succ_rate || lingchong_param->grade_bless_val >= curr_grade_cfg->bless_val_limit)
		{
			succeeded = true;
		}

		if (!succeeded)
		{
 			// 记录进阶第一次增加祝福值的时间，用于判断清0祝福值,大于5阶时使用
 			if (1 == curr_grade_cfg->is_clear_bless && 0 == lingchong_param->clear_upgrade_timestamp)
 			{
				unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				lingchong_param->clear_upgrade_timestamp = now_sec + EngineAdapter::Instance().NextDayInterval(CLEAR_BLESS_VAL_TIME_HOUR, 0, 0);
 			}

			lingchong_param->grade_bless_val += upgrade_prob_cfg->RandAddBlessVal();

			if (lingchong_param->grade_bless_val > curr_grade_cfg->bless_val_limit)
			{
				lingchong_param->grade_bless_val = curr_grade_cfg->bless_val_limit;
			}
		}
		else
		{
			lingchong_param->grade++;
			lingchong_param->grade_bless_val = 0;
 			lingchong_param->clear_upgrade_timestamp = 0;

			role->GetLingChongManager()->ActiveImage(target_grade_cfg->active_image_id, false);
			role->GetLingChongManager()->UseImage(target_grade_cfg->active_image_id);

			role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LINGCHONG);

			if (target_grade_cfg->is_broadcast)
			{
				int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_lingchong_upgrade_content, 
										UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), target_grade_cfg->client_grade, target_grade_cfg->grade);
				if (sendlen > 0) 
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	role->GetLingChongManager()->SendInfo();
	role->GetLingChongManager()->PrintLog(__FUNCTION__, old_grade, old_bless_val);

	EventHandler::Instance().OnLingChongUpgrade(role, old_grade, lingchong_param->grade);

	if (nullptr != new_grade)
	{
		*new_grade = lingchong_param->grade;
	}

	return true;
}

bool LingChongFunction::UpOneGrade(Role *role, int valid_min_grade, int valid_max_grade, int return_item_id, int return_item_num)
{
	if (nullptr == role)
	{
		return false;
	}

	LingChongManager *Lingchong_mng = role->GetLingChongManager();
	if (nullptr == Lingchong_mng)
	{
		return false;
	}

	LingChongParam *Lingchong = Lingchong_mng->GetParam();
	if (nullptr == Lingchong)
	{
		return false;
	}

	if (!Lingchong->IsActived())
	{
		role->NoticeNum(errornum::EN_LINGCHONG_NOT_EXIST);
		return false;
	}

	if (Lingchong->grade < valid_min_grade)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_CANNOT_UPGRADE);
		return false;
	}
	else if (Lingchong->grade > valid_max_grade)
	{
		const ItemBase *item_base = ITEMPOOL->GetItem(return_item_id);
		if (nullptr != item_base)
		{
			for (int loop_time = 0; return_item_num > 0 && loop_time < 1000; ++loop_time)
			{
				int put_num = return_item_num > item_base->GetPileLimit() ? item_base->GetPileLimit() : return_item_num;
				return_item_num -= put_num;

				ItemConfigData return_item(return_item_id, true, put_num);
				role->GetKnapsack()->PutOrMail(return_item, PUT_REASON_LINGCHONG_UPGRADE_ONE_RETURN);
			}

			return true;
		}

		return false;
	}

	int old_grade = Lingchong->grade;
	int old_bless_val = Lingchong->grade_bless_val;

	const LingChongGradeConfig *curr_grade_cfg = LOGIC_CONFIG->GetLingChongConfig().GetGradeConfig(old_grade);
	if (nullptr == curr_grade_cfg)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_CANNOT_UPGRADE);
		return false;
	}

	const LingChongGradeConfig * target_grade_cfg = LOGIC_CONFIG->GetLingChongConfig().GetGradeConfig(old_grade + 1);
	if (nullptr == target_grade_cfg)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_CANNOT_UPGRADE);
		return false;
	}

	{
		Lingchong->grade++;
		Lingchong->grade_bless_val = 0;
		Lingchong->clear_upgrade_timestamp = 0;

		role->GetLingChongManager()->ActiveImage(target_grade_cfg->active_image_id, false);
		role->GetLingChongManager()->UseImage(target_grade_cfg->active_image_id);

		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LINGCHONG);

		if (target_grade_cfg->is_broadcast)
		{
			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_lingchong_upgrade_content, 
				UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), target_grade_cfg->client_grade, target_grade_cfg->grade);
			if (sendlen > 0) 
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	role->GetLingChongManager()->SendInfo();
	role->GetLingChongManager()->PrintLog(__FUNCTION__, old_grade, old_bless_val);

	EventHandler::Instance().OnLingChongUpgrade(role, old_grade, Lingchong->grade);

	return true;
}

bool LingChongFunction::GMResetGrade(Role *role)
{
	if (nullptr == role) return false;

	LingChongParam *Lingchong = role->GetLingChongManager()->GetParam();
	if (nullptr == Lingchong)
	{
		return false;
	}

	Lingchong->grade = 1;
	Lingchong->grade_bless_val = 0;

	role->GetLingChongManager()->SendInfo();

	return true;
}

bool LingChongFunction::Active(Role *role, bool is_recal)
{
	if (nullptr == role) return false;

	if (CrossConfig::Instance().IsHiddenServer())
	{
		return false;
	}

	// 检查等级
	LingChongManager *Lingchong_mng = role->GetLingChongManager();

	LingChongParam *Lingchong = Lingchong_mng->GetParam();
	if (nullptr == Lingchong)
	{
		return false;
	}
	if (!Lingchong->IsActived())
	{
		Lingchong->level = role->GetLevel();
		Lingchong->grade = 1;
		Lingchong->grade_bless_val = 0;
		Lingchong->star_level = 0;

		const LingChongGradeConfig *grade_cfg = LOGIC_CONFIG->GetLingChongConfig().GetGradeConfig(1);
		if (nullptr != grade_cfg)
		{
			Lingchong_mng->ActiveImage(grade_cfg->active_image_id, false);
			Lingchong_mng->UseImage(grade_cfg->active_image_id);
		}
		
		if (is_recal)
		{
			role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LINGCHONG);
		}

		Lingchong_mng->SendInfo();

		Lingchong_mng->PrintLog("ActiveLingchong");

		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_Lingchong, 0, 0);
	}

	return true;
}

bool LingChongFunction::SpecialImgUpgrade(Role *role, short special_img_id)
{
	if (nullptr == role)
	{
		return false;
	}

	if (special_img_id <= 0 || special_img_id > LingChongParam::MAX_SPECIAL_IMAGE_ID)
	{
		return false;
	}

	Knapsack *knapsack = role->GetKnapsack();
	if (nullptr == knapsack)
	{
		return false;
	}
	if (knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	LingChongManager *Lingchong_mng = role->GetLingChongManager();
	if (nullptr == Lingchong_mng)
	{
		return false;
	}

	LingChongParam *Lingchong = Lingchong_mng->GetParam();
	if (nullptr == Lingchong)
	{
		return false;
	}

	if (!Lingchong->IsSpecialImageActive(special_img_id))
	{
		role->NoticeNum(errornum::EN_LINGCHONG_IMG_NOT_ACTIVE);
		return false;
	}

	const int old_grade = Lingchong->special_img_grade_list[special_img_id];
	if (old_grade >= LingChongParam::MAX_UPGRADE_LIMIT)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_SPECIAL_IMG_GRADE_LIMIT);
		return false;
	}

	const LingChongSpecialImgUpgradeCfg *upgrade_cfg = LOGIC_CONFIG->GetLingChongConfig().GetSpecialImgUpgradeCfg(special_img_id, old_grade + 1);
	if (nullptr == upgrade_cfg)
	{
		role->NoticeNum(errornum::EN_LINGCHONG_SPECIAL_IMG_GRADE_LIMIT);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();

	{
		// 进阶符
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = upgrade_cfg->stuff_id;
		stuff_list[0].num = upgrade_cfg->stuff_num;
		stuff_list[0].buyable = false;

		if (!ItemExtern::GetConsumeListByOrder(role, false, 1, stuff_list, &consume_list, true))
		{
			role->NoticeNum(errornum::EN_ITEM_FUNC_ITEM_COMPOSE_NOT_ENOUGH);
			return false;
		}
	}

	{
		// 消耗
		// 物品
		if (consume_list.count > 0 && 
			!knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__)) 
		{
			return false;
		}
	}

	// 生效
	++ Lingchong->special_img_grade_list[special_img_id];

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LINGCHONG);

	role->GetLingChongManager()->SendInfo();

	role->GetLingChongManager()->PrintLog("LingchongSpecialImgUpgrade", old_grade, Lingchong->special_img_grade_list[special_img_id]);

	return true;
}

bool LingChongFunction::UplevelEquip(Role *role, int equip_idx)
{
	//if (nullptr == role || equip_idx < 0 || equip_idx >= LingchongParam::EQUIP_COUNT)
	//{
	//	return false;
	//}

	//if (role->GetSublock()->CheckHasLock())
	//{
	//	return false;
	//}

	//if (role->GetKnapsack()->IsLock())
	//{
	//	role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
	//	return false;
	//}

	//LingchongManager *Lingchong_mng = role->GetLingchongManager();
	//if (nullptr == Lingchong_mng)
	//{
	//	return false;
	//}

	//LingchongParam *Lingchong = Lingchong_mng->GetParam();
	//if (nullptr == Lingchong)
	//{
	//	return false;
	//}

	//if (!Lingchong->IsActived())
	//{
	//	role->NoticeNum(errornum::EN_LINGCHONG_NOT_ACTIVE);
	//	return false;
	//}

	//const LingchongEquipConifg *equip_cfg = LOGIC_CONFIG->GetLingChongConfig().GetEquipCfg(equip_idx);
	//if (nullptr == equip_cfg)
	//{
	//	return false;
	//}

	//short level = Lingchong->equip_level_list[equip_idx];
	//if (level >= equip_cfg->max_level - 1)
	//{
	//	role->NoticeNum(errornum::EN_EQUIP_LEVEL_MAX);
	//	return false;
	//}

	//if (level < 0)
	//{
	//	return false;
	//}

	//if (Lingchong->grade < LOGIC_CONFIG->GetLingChongConfig().GetActiveEquipGrade())
	//{
	//	return false;
	//}

	//short old_level = level;

	//// 消耗
	//if (!role->GetKnapsack()->ConsumeItem(equip_cfg->level_cfg[level].item.item_id, equip_cfg->level_cfg[level].item.num, __FUNCTION__))
	//{
	//	return false;
	//}

	//// 结算

	//Lingchong->equip_level_list[equip_idx]++;

	//bool is_active_upgrade_skill = false;
	//int min_equip_level = Lingchong_mng->RefreshLingchongMinEquipLevel();
	//if (LOGIC_CONFIG->GetLingChongConfig().GetActiveEquipSkillLevel() <= min_equip_level)
	//{
	//	int equip_skill_level = LOGIC_CONFIG->GetLingChongConfig().GetEquipSkillLevel(min_equip_level);
	//	if (equip_skill_level > 0 && equip_skill_level > Lingchong->equip_skill_level)
	//	{
	//		Lingchong->equip_skill_level = equip_skill_level;
	//		is_active_upgrade_skill = true;
	//	}
	//}

	//role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LINGCHONG);
	//role->GetLingchongManager()->SendInfo();

	//if (is_active_upgrade_skill)
	//{
	//	CommonDataParam *common_data = role->GetCommonDataParam();
	//	if (nullptr != common_data)
	//	{
	//		//if (0 == (common_data->upgrade_skill_skill_active_flag & (1 << UpGradeSkillConfig::SKILL_TYPE_Lingchong)))
	//		//{
	//		//	common_data->upgrade_skill_skill_active_flag |= (1 << UpGradeSkillConfig::SKILL_TYPE_Lingchong);
	//		//	if (-1 == common_data->upgrade_skill_next_skill_index)
	//		//	{
	//		//		common_data->upgrade_skill_next_skill_index = UpGradeSkillConfig::SKILL_TYPE_Lingchong;
	//		//	}
	//		//	
	//		//	role->SendGradeSkillInfo(role);
	//		//}
	//	}
	//}

	//Lingchong_mng->PrintLog("UplevelEquip", old_level);

	//return true;

	return false;
}

bool LingChongFunction::UplevelSkill(Role *role, int skill_idx, bool is_auto_buy)
{
	//if (nullptr == role || skill_idx < 0 || skill_idx >= LingchongParam::SKILL_COUNT)
	//{
	//	return false;
	//}

	//if (role->GetSublock()->CheckHasLock())
	//{
	//	return false;
	//}

	//if (role->GetKnapsack()->IsLock())
	//{
	//	role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
	//	return false;
	//}

	//LingchongManager *Lingchong_mng = role->GetLingchongManager();
	//if (nullptr == Lingchong_mng)
	//{
	//	return false;
	//}

	//LingchongParam *Lingchong = Lingchong_mng->GetParam();
	//if (nullptr == Lingchong)
	//{
	//	return false;
	//}

	//if (!Lingchong->IsActived())
	//{
	//	role->NoticeNum(errornum::EN_LINGCHONG_NOT_EXIST);
	//	return false;
	//}

	//const LingchongSkillConifg *target_skill_cfg = LOGIC_CONFIG->GetLingChongConfig().GetSkillCfg(skill_idx, Lingchong->skill_level_list[skill_idx] + 1);
	//if (nullptr == target_skill_cfg)
	//{
	//	return false;
	//}

	//if (0 == target_skill_cfg->skill_type)
	//{
	//	return false;
	//}

	//if (target_skill_cfg->Lingchong_grade > Lingchong->grade)
	//{
	//	return false;
	//}

	//static ItemExtern::ItemConsumeList consume_list; 
	//consume_list.Reset();
	//
	//{
	//	// 升级材料
	//	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	//	stuff_list[0].item_id = target_skill_cfg->uplevel_stuff_id;
	//	stuff_list[0].num = target_skill_cfg->uplevel_stuff_num;
	//	stuff_list[0].buyable = is_auto_buy ? true : false;

	//	if (!ItemExtern::GetConsumeListByOrder(role, false, 1, stuff_list, &consume_list, true))
	//	{
	//		return false;
	//	}
	//}

	//{
	//	// 消耗
	//	// 物品
	//	if (consume_list.count > 0 && !role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, __FUNCTION__))
	//	{
	//		return false;
	//	}

	//	// 元宝
	//	if (consume_list.need_gold_num > 0) 
	//	{
	//		if (!role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_gold_num, __FUNCTION__))
	//		{
	//			return false;
	//		}

	//		EventHandler::Instance().OnShopBuyItem(role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
	//	}
	//}

 //	short skill_level = Lingchong->skill_level_list[skill_idx];
	//Lingchong->skill_level_list[skill_idx]++;

	//role->ReCalcAttr(CharIntAttrs::RECALC_REASON_LINGCHONG);
	//role->GetLingchongManager()->SendInfo();

	//Lingchong_mng->PrintLog("UplevelSkill", skill_idx, skill_level);

	//return true;

	return false;
}

