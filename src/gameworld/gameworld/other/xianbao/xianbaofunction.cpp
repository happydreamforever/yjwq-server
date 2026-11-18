#include "xianbaofunction.hpp"
#include "xianbaomanager.hpp"
#include "xianbaoconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "other/rolegoal/rolegoalconfig.hpp"
#include "other/upgradeskill/upgradeskillconfig.hpp"
#include "obj/character/role.h"
#include "other/event/eventhandler.hpp"
#include "servercommon/errornum.h"
#include "servercommon/struct/xianbaoparam.hpp"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/commondata.hpp"
#include "protocal/msgxianbao.hpp"
#include "world.h"
#include "item/itempool.h"
#include "item/knapsack.h"
#include "other/sublock/sublock.hpp"
#include "other/rolegoal/rolegoal.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"

static const int CLEAR_BLESS_VAL_TIME_HOUR = 6;

bool XianBaoFunction::Upgrade(Role *role, bool is_auto_buy, int *old_level)
{
	if (nullptr == role || nullptr == old_level)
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

	XianBaoManager *xianbao_mng = role->GetXianBaoManager();
	if(nullptr == xianbao_mng)
	{
		return false;
	}

	XianBaoParam *xianbao = xianbao_mng->GetXianBaoParam();
	if (nullptr == xianbao)
	{
		return false;
	}

	if (!xianbao->IsXianBaoActived())
	{
		role->NoticeNum(errornum::EN_XIANBAO_NOT_EXIST);
		return false;
	}

	short old_grade = xianbao->grade;
	short old_bless_val = xianbao->grade_bless_val;

	const XianBaoGradeConfig *curr_grade_cfg = XIANBAO_CFG().GetGradeConfig(old_grade);
	if (nullptr == curr_grade_cfg)
	{
		role->NoticeNum(errornum::EN_XIANBAO_CANNOT_UPGRADE);
		return false;
	}

	const XianBaoGradeConfig *target_grade_cfg = XIANBAO_CFG().GetGradeConfig(old_grade + 1);
	if (nullptr == target_grade_cfg)
	{
		role->NoticeNum(errornum::EN_XIANBAO_CANNOT_UPGRADE);
		return false;
	}

	const XianBaoUpGradeProbConfig *upgrade_prob_cfg = XIANBAO_CFG().GetUpGradeProbConfig(old_grade, old_bless_val);
	if (nullptr == upgrade_prob_cfg)
	{
		role->NoticeNum(errornum::EN_XIANBAO_CANNOT_UPGRADE);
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
		if (consume_list.count > 0 && !role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "XianBaoUpgrade"))
		{
			return false;
		}

		// 绑元和非绑只消耗其中一种, 绑元优先
		if (is_use_bind_gold && !role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_bind_gold_num, "XianBaoUpgrade"))
		{
			return false;
		}
		if (!is_use_bind_gold && consume_list.need_gold_num > 0 && !role->GetKnapsack()->GetMoney()->UseGold(consume_list.need_gold_num, "XianBaoUpgrade"))
		{
			return false;
		}
	}

	{
		// 生效
		int rand_val = RandomNum(10000);
		bool succeeded = false;
		if (rand_val < upgrade_prob_cfg->succ_rate || xianbao->grade_bless_val >= curr_grade_cfg->bless_val_limit)
		{
			succeeded = true;
		}

		if (!succeeded)
		{
 			// 记录进阶第一次增加祝福值的时间，用于判断清0祝福值,大于5阶时使用
 			if (1 == curr_grade_cfg->is_clear_bless && 0 == xianbao->clear_upgrade_timestamp)
 			{
				unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				xianbao->clear_upgrade_timestamp = now_sec + EngineAdapter::Instance().NextDayInterval(CLEAR_BLESS_VAL_TIME_HOUR, 0, 0);
 			}

			xianbao->grade_bless_val += upgrade_prob_cfg->RandAddBlessVal();

			if (xianbao->grade_bless_val > curr_grade_cfg->bless_val_limit)
			{
				xianbao->grade_bless_val = curr_grade_cfg->bless_val_limit;
			}
		}
		else
		{
			xianbao->grade++;
			xianbao->grade_bless_val = 0;
 			xianbao->clear_upgrade_timestamp = 0;

			//const XianBaoSkillConifg *skill_cfg = XIANBAO_CFG().GetSkillCfg(0, xianbao->skill_level_list[0] + 1);
			//if (nullptr != skill_cfg && xianbao->grade >= skill_cfg->xianbao_grade)
			//{
			//	xianbao->skill_level_list[0]++;
			//}

			role->GetXianBaoManager()->ActiveImage(target_grade_cfg->active_image_id, false);
			role->GetXianBaoManager()->UseImage(target_grade_cfg->active_image_id);

			role->ReCalcAttr(CharIntAttrs::RECALC_REASON_XIANBAO);

			if (target_grade_cfg->is_broadcast)
			{
				int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_xianbao_upgrade, 
										UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), target_grade_cfg->client_grade, target_grade_cfg->grade);
				if (sendlen > 0) 
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	role->GetXianBaoManager()->SendXianBaoInfo();
	role->GetXianBaoManager()->PrintXianBao(__FUNCTION__, old_grade, old_bless_val);

	EventHandler::Instance().OnXianBaoUpgrade(role, old_grade, xianbao->grade);

	return true;
}

bool XianBaoFunction::UpOneGrade(Role *role, int valid_min_grade, int valid_max_grade, int return_item_id, int return_item_num)
{
	if (nullptr == role)
	{
		return false;
	}

	XianBaoManager *xianbao_mng = role->GetXianBaoManager();
	if (nullptr == xianbao_mng)
	{
		return false;
	}

	XianBaoParam *xianbao = xianbao_mng->GetXianBaoParam();
	if (nullptr == xianbao)
	{
		return false;
	}

	if (!xianbao->IsXianBaoActived())
	{
		role->NoticeNum(errornum::EN_XIANBAO_NOT_EXIST);
		return false;
	}

	if (xianbao->grade < valid_min_grade)
	{
		role->NoticeNum(errornum::EN_XIANBAO_UP_ONE_GRADE_LIMIT);
		return false;
	}
	else if (xianbao->grade > valid_max_grade)
	{
		const ItemBase *item_base = ITEMPOOL->GetItem(return_item_id);
		if (nullptr != item_base)
		{
			for (int loop_time = 0; return_item_num > 0 && loop_time < 1000; ++loop_time)
			{
				int put_num = return_item_num > item_base->GetPileLimit() ? item_base->GetPileLimit() : return_item_num;
				return_item_num -= put_num;

				ItemConfigData return_item(return_item_id, true, put_num);
				role->GetKnapsack()->PutOrMail(return_item, PUT_REASON_XIANBAO_UPGRADE_ONE_RETURN);
			}

			return true;
		}

		return false;
	}

	int old_grade = xianbao->grade;
	int old_bless_val = xianbao->grade_bless_val;

	const XianBaoGradeConfig *curr_grade_cfg = XIANBAO_CFG().GetGradeConfig(old_grade);
	if (nullptr == curr_grade_cfg)
	{
		role->NoticeNum(errornum::EN_XIANBAO_CANNOT_UPGRADE);
		return false;
	}

	const XianBaoGradeConfig * target_grade_cfg = XIANBAO_CFG().GetGradeConfig(old_grade + 1);
	if (nullptr == target_grade_cfg)
	{
		role->NoticeNum(errornum::EN_XIANBAO_CANNOT_UPGRADE);
		return false;
	}

	{
		xianbao->grade++;
		xianbao->grade_bless_val = 0;
		xianbao->clear_upgrade_timestamp = 0;

		//const XianBaoSkillConifg *skill_cfg = XIANBAO_CFG().GetSkillCfg(0, xianbao->skill_level_list[0] + 1);
		//if (nullptr != skill_cfg && xianbao->grade >= skill_cfg->xianbao_grade)
		//{
		//	xianbao->skill_level_list[0]++;
		//}

		role->GetXianBaoManager()->ActiveImage(target_grade_cfg->active_image_id, false);
		role->GetXianBaoManager()->UseImage(target_grade_cfg->active_image_id);

		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_XIANBAO);

		if (target_grade_cfg->is_broadcast)
		{
			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_xianbao_upgrade, 
				UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), target_grade_cfg->client_grade, target_grade_cfg->grade);
			if (sendlen > 0) 
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	role->GetXianBaoManager()->SendXianBaoInfo();
	role->GetXianBaoManager()->PrintXianBao(__FUNCTION__, old_grade, old_bless_val);

	EventHandler::Instance().OnXianBaoUpgrade(role, old_grade, xianbao->grade);

	return true;
}

bool XianBaoFunction::GMResetGrade(Role *role)
{
	if (nullptr == role) return false;

	XianBaoParam *xianbao = role->GetXianBaoManager()->GetXianBaoParam();
	if (nullptr == xianbao)
	{
		return false;
	}

	xianbao->grade = 1;
	xianbao->grade_bless_val = 0;

	role->GetXianBaoManager()->SendXianBaoInfo();

	return true;
}

bool XianBaoFunction::ActiveXianBao(Role *role, bool is_recal)
{
	if (nullptr == role) return false;

	if (CrossConfig::Instance().IsHiddenServer())
	{
		return false;
	}

	// 检查等级
	XianBaoManager *xianbao_mng = role->GetXianBaoManager();

	XianBaoParam *xianbao = xianbao_mng->GetXianBaoParam();
	if (nullptr == xianbao)
	{
		return false;
	}
	if (!xianbao->IsXianBaoActived())
	{
		xianbao->level = role->GetLevel();
		xianbao->grade = 1;
		xianbao->grade_bless_val = 0;
		xianbao->star_level = 0;

		const XianBaoGradeConfig *grade_cfg = XIANBAO_CFG().GetGradeConfig(1);
		if (nullptr != grade_cfg)
		{
			xianbao_mng->ActiveImage(grade_cfg->active_image_id, false);
			xianbao_mng->UseImage(grade_cfg->active_image_id);
		}

		//const XianBaoSkillConifg *skill_cfg = XIANBAO_CFG().GetSkillCfg(0, 1);
		//if (nullptr != skill_cfg && xianbao->grade >= skill_cfg->xianbao_grade && (0 == xianbao->skill_level_list[0]))
		//{
		//	xianbao->skill_level_list[0] = 1;
		//}
		
		if (is_recal)
		{
			role->ReCalcAttr(CharIntAttrs::RECALC_REASON_XIANBAO);
		}

		xianbao_mng->SendXianBaoInfo();

		xianbao_mng->PrintXianBao("ActiveXianBao");

		//role->GetRoleGoal()->CheckCond(COND_TYPE_UPGRADE_XIANBAO, 0, 0);
	}

	return true;
}

bool XianBaoFunction::XianBaoSpecialImgUpgrade(Role *role, short special_img_id)
{
	if (nullptr == role)
	{
		return false;
	}

	if (special_img_id <= 0 || special_img_id > XianBaoParam::MAX_SPECIAL_IMAGE_ID)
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

	XianBaoManager *xianbao_mng = role->GetXianBaoManager();
	if (nullptr == xianbao_mng)
	{
		return false;
	}

	XianBaoParam *xianbao = xianbao_mng->GetXianBaoParam();
	if (nullptr == xianbao)
	{
		return false;
	}

	if (!xianbao->IsSpecialImageActive(special_img_id))
	{
		role->NoticeNum(errornum::EN_XIANBAO_IMG_NOT_ACTIVE);
		return false;
	}

	const int old_grade = xianbao->special_img_grade_list[special_img_id];
	if (old_grade >= XianBaoParam::MAX_UPGRADE_LIMIT)
	{
		role->NoticeNum(errornum::EN_XIANBAO_SPECIAL_IMG_GRADE_LIMIT);
		return false;
	}

	const XianBaoSpecialImgUpgradeCfg *upgrade_cfg = XIANBAO_CFG().GetSpecialImgUpgradeCfg(special_img_id, old_grade + 1);
	if (nullptr == upgrade_cfg)
	{
		role->NoticeNum(errornum::EN_XIANBAO_SPECIAL_IMG_GRADE_LIMIT);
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
	++ xianbao->special_img_grade_list[special_img_id];

	role->ReCalcAttr(CharIntAttrs::RECALC_REASON_XIANBAO);

	role->GetXianBaoManager()->SendXianBaoInfo();

	role->GetXianBaoManager()->PrintXianBao("XianBaoSpecialImgUpgrade", old_grade, xianbao->special_img_grade_list[special_img_id]);

	return true;
}

bool XianBaoFunction::UplevelEquip(Role *role, int equip_idx)
{
	//if (nullptr == role || equip_idx < 0 || equip_idx >= XianBaoParam::EQUIP_COUNT)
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

	//XianBaoManager *xianbao_mng = role->GetXianBaoManager();
	//if (nullptr == xianbao_mng)
	//{
	//	return false;
	//}

	//XianBaoParam *xianbao = xianbao_mng->GetXianBaoParam();
	//if (nullptr == xianbao)
	//{
	//	return false;
	//}

	//if (!xianbao->IsXianBaoActived())
	//{
	//	role->NoticeNum(errornum::EN_XIANBAO_NOT_ACTIVE);
	//	return false;
	//}

	//const XianBaoEquipConifg *equip_cfg = XIANBAO_CFG().GetEquipCfg(equip_idx);
	//if (nullptr == equip_cfg)
	//{
	//	return false;
	//}

	//short level = xianbao->equip_level_list[equip_idx];
	//if (level >= equip_cfg->max_level - 1)
	//{
	//	role->NoticeNum(errornum::EN_EQUIP_LEVEL_MAX);
	//	return false;
	//}

	//if (level < 0)
	//{
	//	return false;
	//}

	//if (xianbao->grade < XIANBAO_CFG().GetActiveEquipGrade())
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

	//xianbao->equip_level_list[equip_idx]++;

	//bool is_active_upgrade_skill = false;
	//int min_equip_level = xianbao_mng->RefreshXianBaoMinEquipLevel();
	//if (XIANBAO_CFG().GetActiveEquipSkillLevel() <= min_equip_level)
	//{
	//	int equip_skill_level = XIANBAO_CFG().GetEquipSkillLevel(min_equip_level);
	//	if (equip_skill_level > 0 && equip_skill_level > xianbao->equip_skill_level)
	//	{
	//		xianbao->equip_skill_level = equip_skill_level;
	//		is_active_upgrade_skill = true;
	//	}
	//}

	//role->ReCalcAttr(CharIntAttrs::RECALC_REASON_XIANBAO);
	//role->GetXianBaoManager()->SendXianBaoInfo();

	//if (is_active_upgrade_skill)
	//{
	//	CommonDataParam *common_data = role->GetCommonDataParam();
	//	if (nullptr != common_data)
	//	{
	//		//if (0 == (common_data->upgrade_skill_skill_active_flag & (1 << UpGradeSkillConfig::SKILL_TYPE_XIANBAO)))
	//		//{
	//		//	common_data->upgrade_skill_skill_active_flag |= (1 << UpGradeSkillConfig::SKILL_TYPE_XIANBAO);
	//		//	if (-1 == common_data->upgrade_skill_next_skill_index)
	//		//	{
	//		//		common_data->upgrade_skill_next_skill_index = UpGradeSkillConfig::SKILL_TYPE_XIANBAO;
	//		//	}
	//		//	
	//		//	role->SendGradeSkillInfo(role);
	//		//}
	//	}
	//}

	//xianbao_mng->PrintXianBao("UplevelEquip", old_level);

	//return true;

	return false;
}

bool XianBaoFunction::UplevelSkill(Role *role, int skill_idx, bool is_auto_buy)
{
	//if (nullptr == role || skill_idx < 0 || skill_idx >= XianBaoParam::SKILL_COUNT)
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

	//XianBaoManager *xianbao_mng = role->GetXianBaoManager();
	//if (nullptr == xianbao_mng)
	//{
	//	return false;
	//}

	//XianBaoParam *xianbao = xianbao_mng->GetXianBaoParam();
	//if (nullptr == xianbao)
	//{
	//	return false;
	//}

	//if (!xianbao->IsXianBaoActived())
	//{
	//	role->NoticeNum(errornum::EN_XIANBAO_NOT_EXIST);
	//	return false;
	//}

	//const XianBaoSkillConifg *target_skill_cfg = XIANBAO_CFG().GetSkillCfg(skill_idx, xianbao->skill_level_list[skill_idx] + 1);
	//if (nullptr == target_skill_cfg)
	//{
	//	return false;
	//}

	//if (0 == target_skill_cfg->skill_type)
	//{
	//	return false;
	//}

	//if (target_skill_cfg->xianbao_grade > xianbao->grade)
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

 //	short skill_level = xianbao->skill_level_list[skill_idx];
	//xianbao->skill_level_list[skill_idx]++;

	//role->ReCalcAttr(CharIntAttrs::RECALC_REASON_XIANBAO);
	//role->GetXianBaoManager()->SendXianBaoInfo();

	//xianbao_mng->PrintXianBao("UplevelSkill", skill_idx, skill_level);

	//return true;

	return false;
}

