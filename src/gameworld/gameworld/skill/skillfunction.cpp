#include "skillmanager.hpp"
#include "skillbase.hpp"
#include "skillpool.hpp"
#include "skilldef.hpp"
#include "obj/character/character.h"
#include "obj/character/role.h"
#include "engineadapter.h"
#include "globalconfig/globalconfig.h"
#include "skillfunction.hpp"
#include "servercommon/errornum.h"
#include "other/event/eventhandler.hpp"
#include "item/itemextern.hpp"
#include "gamelog.h"

bool SkillFunction::LearnSkill(Role *role, short skill_id, bool one_key_learn)
{
	if (NULL == role) return false;

	Knapsack *knapsack = role->GetKnapsack();
	if (knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	const SkillBase * skill_base = SKILLPOOL->GetSkill(skill_id);
	if (NULL == skill_base)
	{
		return false;
	}

	if (SkillBase::SKILL_TYPE_PASSIVE != skill_base->GetSkillType())
	{
		return false;
	}

	if (!role->IsProfSuitable(skill_base->GetProfLimit())) 
	{
		role->NoticeNum(errornum::EN_ROLE_PROF_NOT_SUITABLE);

		return false;
	}
	int old_skill_level = 0;

	SkillManager::SkillItem skill_item;
	bool ret = role->GetSkillManager()->GetSkillByID(skill_id, &skill_item);
	if (ret)
	{
		old_skill_level = skill_item.level;
	}

	if (old_skill_level >= skill_base->GetMaxLevel())
	{
		role->NoticeNum(errornum::EN_SKILL_MAX_LEVEL_LIMIT);
		return false;
	}

	int target_skill_level = old_skill_level + 1;

	if (role->GetLevel() < skill_base->GetLearnLevelLimit(target_skill_level))
	{
		role->NoticeNum(errornum::EN_ROLE_LEVEL_NOT_ENOUGH);
		return false;
	}

	int cost_coin = skill_base->GetLearnCoin(target_skill_level);
	if (!knapsack->GetMoney()->AllCoinMoreThan(cost_coin))
	{
		role->NoticeNum(errornum::EN_COIN_NOT_ENOUGH);
		return false;
	}

	ItemID cost_item_id = skill_base->GetLearnItemCostId(target_skill_level);
	int cost_item = skill_base->GetLearnItemCost(target_skill_level);
	int own_item_count = role->GetKnapsack()->Count(cost_item_id);

	if (one_key_learn)
	{
		for (int try_count = 0; try_count < 256; ++ try_count)
		{
			if (target_skill_level >= skill_base->GetMaxLevel())
			{
				break;
			}

			if (role->GetLevel() < skill_base->GetLearnLevelLimit(target_skill_level + 1))
			{
				break;
			}

			if (skill_base->GetLearnItemCostId(target_skill_level + 1) != cost_item_id)
			{
				break;
			}
			
			int next_level_cost_item = skill_base->GetLearnItemCost(target_skill_level + 1);
			if (own_item_count < cost_item + next_level_cost_item)
			{
				break;
			}

			int next_level_cost_icon = skill_base->GetLearnCoin(target_skill_level + 1);
			if(!knapsack->GetMoney()->AllCoinMoreThan(cost_coin + next_level_cost_icon))
			{
				break;
			}

			target_skill_level += 1;
			cost_item += next_level_cost_item;
			cost_coin += next_level_cost_icon;
		}
	}

	if (target_skill_level <= old_skill_level || (cost_item <= 0 && cost_coin <= 0))
	{
		return false;
	}

	if (cost_item > 0)
	{
		static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();
		ItemExtern::ItemConsumeConfig stuff;
		stuff.item_id = cost_item_id;
		stuff.num = cost_item;
		stuff.buyable = false;

		if (!ItemExtern::GetConsumeListByOrder(role, false, 1, &stuff, &consume_list))
		{
			return false;
		}

		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "LearnSkill"))
		{
			return false;
		}
	}

	Int64 bindcoin_cost = 0, nobindcoin_cost = 0;
	if(cost_coin > 0 && !knapsack->GetMoney()->UseAllCoin(cost_coin, "LearnSkill", true, &nobindcoin_cost, &bindcoin_cost)) return false;

	ret = role->GetSkillManager()->AddSkill(skill_id, target_skill_level);

	gamelog::g_log_debug.printf(LL_INFO, "LearnSkill role(%d,%s) skill(%d,%d) cost_bind_coin[%d] cost_coin[%d] cost_item[%d] is_onekey[%d] got %d",
		role->GetUID(), role->GetName(), skill_id, target_skill_level, (int)bindcoin_cost, (int)nobindcoin_cost, cost_item, (one_key_learn ? 1 : 0), ret);

	int total_skill_level = role->GetSkillManager()->GetSkillTotalLevel();
	EventHandler::Instance().OnUpSkillLevel(role, skill_id, old_skill_level, target_skill_level, total_skill_level);

	return true;
}
