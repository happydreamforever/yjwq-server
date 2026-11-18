#include "mojiemanager.hpp"
#include "servercommon/configcommon.h"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "other/mojie/mojieconfig.hpp"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "other/event/eventhandler.hpp"
#include "gameworld/scene/scenemanager.h"
#include "servercommon/string/gameworldstr.h"
#include "gameworld/world.h"
#include "protocal/msgother.h"
#include "servercommon/struct/mojieparam.hpp"
#include "protocal/msgmojie.hpp"
#include "skill/skillpool.hpp"
#include "skill/skillbase.hpp"
#include "item/knapsack.h"
#include "other/capability/capability.hpp"

MojieManager::MojieManager() : m_role(NULL)
{
	m_mojie_param.Reset();
}

MojieManager::~MojieManager()
{
}

void MojieManager::Init(Role *role, const MojieParam &mojie_param)
{
	m_role = role;
	m_mojie_param = mojie_param;
}

void MojieManager::GetInitParam(MojieParam *mojie_param)
{
	*mojie_param = m_mojie_param;
}

void MojieManager::Update(time_t now_second)
{
	if (!m_role->IsAlive())
	{
		unsigned short mojie_skill_id = m_mojie_param.mojie_list[MOJIE_REALIVE_TYPE].mojie_skill_id;

		const SkillBase *mojie_skill_4 = SKILLPOOL->GetSkill(mojie_skill_id);
		if (NULL == mojie_skill_4) return;

		unsigned short mojie_skill_level = m_mojie_param.mojie_list[MOJIE_REALIVE_TYPE].mojie_skill_level;
		unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		if (now_sec > m_mojie_param.last_colddown_time)
		{
			mojie_skill_4->Perform(m_role, mojie_skill_level, m_role, m_role->GetPos());
			m_mojie_param.last_colddown_time =  now_sec + static_cast<unsigned int>(mojie_skill_4->GetCoolDown(mojie_skill_level));
		}
	}
	
}

void MojieManager::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		for (int mojie_type = 0; mojie_type < MojieParam::MOJIE_MAX_TYPE; mojie_type++)
		{
			const MojieUplevelCfg *level_cfg = LOGIC_CONFIG->GetMoJieConfig().GetMojieLevelCfg(mojie_type, m_mojie_param.mojie_list[mojie_type].mojie_level);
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
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_MOJIE, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

void MojieManager::SendMojieInfo()
{
	static Protocol::SCMojieInfo pro;

	for(int i = 0; i < MojieParam::MOJIE_MAX_TYPE; i++)
	{
		pro.mojie_list[i].mojie_skill_type = m_mojie_param.mojie_list[i].mojie_skill_type;
		pro.mojie_list[i].mojie_level = m_mojie_param.mojie_list[i].mojie_level;
		pro.mojie_list[i].mojie_skill_id = m_mojie_param.mojie_list[i].mojie_skill_id;
		pro.mojie_list[i].mojie_skill_level = m_mojie_param.mojie_list[i].mojie_skill_level;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&pro, sizeof(pro));
}

bool MojieManager::OnUpMojielevel(Role *role, int mojie_type, bool is_auto_buy)
{
	if (NULL == role) return false;

	if (mojie_type <= INVALID_MOJIE_TYPE || mojie_type >= MOJIE_TYPE_MAX) return false;

	Knapsack *knapsack = role->GetKnapsack();
	if (knapsack->IsLock())
	{
		role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	int next_level = m_mojie_param.mojie_list[mojie_type].mojie_level + 1; 
	const MojieUplevelCfg *next_level_cfg = LOGIC_CONFIG->GetMoJieConfig().GetMojieLevelCfg(mojie_type, next_level);
	if (NULL == next_level_cfg)
	{
		role->NoticeNum(errornum::EN_MOJIE_LEVEL_LIMIT);
		return false;
	}

	int curr_level = m_mojie_param.mojie_list[mojie_type].mojie_level; 
	const MojieUplevelCfg *curr_level_cfg = LOGIC_CONFIG->GetMoJieConfig().GetMojieLevelCfg(mojie_type, curr_level);
	if (NULL == curr_level_cfg)
	{
		role->NoticeNum(errornum::EN_MOJIE_LEVEL_LIMIT);
		return false;
	}

	if (role->GetLevel() < curr_level_cfg->up_level_limit)
	{
		role->NoticeNum(errornum::EN_MOJIE_ROLE_LEVEL_LIMIT);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; 
	consume_list.Reset();

	{
		// 进阶符
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = curr_level_cfg->up_level_stuff_id;
		stuff_list[0].num = curr_level_cfg->up_level_stuff_num;
		stuff_list[0].buyable = is_auto_buy ? true : false;

		if (!ItemExtern::GetConsumeListByOrder(role, false, 1, stuff_list, &consume_list, true))
		{
			return false;
		}
	}

	if (consume_list.count <= 0 && consume_list.need_gold_num <= 0 && consume_list.need_bind_gold_num <= 0) return false;

	Money *money = knapsack->GetMoney();
	if (consume_list.need_gold_num > 0 && !money->GoldMoreThan(consume_list.need_gold_num))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return false;
	}

	{
		// 消耗

		// 物品
		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "MountUpgrade")) 
		{
			role->NoticeNum(errornum::EN_MOJIE_UP_LEVEL_STUFF_NOT_ENOUGH);
			return false;
		}

		if (consume_list.need_gold_num > 0) 
		{
			long long consume_gold = consume_list.need_gold_num, consume_gold_bind = 0;
			if (!knapsack->GetMoney()->UseGold(consume_list.need_gold_num, "FightMountUpgrade")) return false;

			EventHandler::Instance().OnShopBuyItem(role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
		}
	}

	{
		// 生效

		m_mojie_param.mojie_list[mojie_type].mojie_level++;

		if (0 != next_level_cfg->has_skill)
		{
			m_mojie_param.mojie_list[mojie_type].mojie_skill_id = next_level_cfg->skill_id;
			m_mojie_param.mojie_list[mojie_type].mojie_skill_level = next_level_cfg->skill_level;

			// 第一个技能，要帮他加到技能列表，让主界面显示出来 （复活技能不算）
			if (0 == m_mojie_param.is_first_active_mojie && MOJIE_REALIVE_TYPE != mojie_type)
			{
				if (NULL != SKILLPOOL->GetSkill(next_level_cfg->skill_id) && next_level_cfg->skill_level > 0)
				{
					m_role->GetSkillManager()->AddMojieSkill(next_level_cfg->skill_id, next_level_cfg->skill_level, mojie_type);
					m_mojie_param.is_first_active_mojie = 1;
				}
			}
		}
		else
		{
			m_mojie_param.mojie_list[mojie_type].mojie_skill_id = 0;
			m_mojie_param.mojie_list[mojie_type].mojie_skill_level = 0;
		}

		role->ReCalcAttr(CharIntAttrs::RECALC_REASON_MOJIE);

		if (1 == m_mojie_param.mojie_list[mojie_type].mojie_level)
		{
			role->NoticeNum(noticenum::NT_MOJIE_ACTIVE_SUCC);
		}
		else
		{
			role->NoticeNum(noticenum::NT_MOJIE_UP_LEVEL_SUCC);
		}

		if (0 != next_level_cfg->is_broadcast)
		{
			int sendlen = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_mojie_uplevel, 
				UidToInt(role->GetUserId()), role->GetName(), role->GetCamp(), mojie_type, curr_level, next_level);
			if (sendlen > 0) 
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, sendlen, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	this->SendMojieInfo();

	EventHandler::Instance().OnActiveMoJie(role, curr_level_cfg->up_level_stuff_id);

	return true;
}
