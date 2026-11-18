#include "baby.hpp"
#include "friend/teaminfo.hpp"
#include "servercommon/errornum.h"
#include "babyconfig.hpp"
#include "global/team/team.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/joinlimitconfig.hpp"
#include "protocal/msgbaby.h"
#include "world.h"
#include "servercommon/serverconfig/serverconfigpool.h"
#include "servercommon/namefilter.hpp"
#include "servercommon/noticenum.h"
#include "other/event/eventhandler.hpp"
#include "servercommon/string/crossstr.h"
#include "obj/character/role.h"
#include "gamelog.h"
#include "servercommon/string/gameworldstr.h"
#include "global/mail/mailmanager.hpp"
#include "global/usercache/babycache.hpp"
#include "global/usercache/usercache.hpp"
#include "item/itempool.h"
#include "item/knapsack.h"
#include "other/capability/capability.hpp"
#include "other/sublock/sublock.hpp"
#include "other/route/mailroute.hpp"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/globalrole/commondata/commondataglobal.hpp"

Baby::Baby() : m_role(NULL), m_lover_request_create_baby_type(0)
{

}

Baby::~Baby()
{

}

void Baby::InitParam(Role *role, const BabyParam &param)
{
	m_role = role;
	m_param = param;

	// 初始化，身上拥有的宝宝全部跟cahce同步一遍
	for(int index = 0; index < BABY_MAX_COUNT; ++ index)
	{
		BabyInfo &info = m_param.baby_list[index];
		if (0 == info.unique_id)
		{
			continue;
		}

		m_dirty_baby_index_list.insert(index);
	}

	this->CheckSyncCache();

	int level = m_role->GetLevel();
	int has_num = this->GetHasBabyNum();

	this->CheckOpenFunc(level, level, has_num, has_num);

}

void Baby::GetInitParam(BabyParam *param)
{
	*param = m_param;
}

void Baby::OnRoleLogin()
{
	this->CheckActiveSupBabyAwardFlag();
}

void Baby::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		int supbaby_inc_attr_per = 0;
		if (this->CheckHasSupBaby())
		{
			supbaby_inc_attr_per = LOGIC_CONFIG->GetBabyCfg().GetSupBabyIncAttrPer(m_param.sup_baby.grade);
		}

		for (int baby_index = 0; baby_index < BABY_MAX_COUNT; ++ baby_index)
		{
			if (m_param.baby_list[baby_index].baby_id < 0)
			{
				continue;
			}

			// 基础属性 -- 超级宝宝提升百分比
			const BabyInfoCfg *base_info = LOGIC_CONFIG->GetBabyCfg().GetBabyInfo(m_param.baby_list[baby_index].baby_id);
			if (NULL != base_info)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<int>(base_info->maxhp * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<int>(base_info->gongji * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<int>(base_info->fangyu * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<int>(base_info->baoji * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<int>(base_info->jianren * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<int>(base_info->mingzhong * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<int>(base_info->shanbi * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
			}

			// 等级
			const BabyLevelCfg *level_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyLevelCfg(m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].level);
			if (NULL != level_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += level_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += level_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += level_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += level_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += level_cfg->jianren;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += level_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += level_cfg->shanbi;
			}

			// 阶 -- 超级宝宝提升百分比
			const BabyGradeConfig *grade_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyGradeCfg(m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].grade);
			if (NULL != grade_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<int>(grade_cfg->maxhp * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<int>(grade_cfg->gongji * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<int>(grade_cfg->fangyu * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<int>(grade_cfg->baoji * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<int>(grade_cfg->jianren * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<int>(grade_cfg->mingzhong * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<int>(grade_cfg->shanbi * (1 + supbaby_inc_attr_per * ROLE_ATTR_PER));
			}

			// 守护精灵
			for (int spirit_id = 0; spirit_id < BABY_SPIRIT_COUNT; ++ spirit_id)
			{
				const BabySpiritConfig *spirit_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabySpiritCfg(spirit_id, m_param.baby_list[baby_index].baby_spirit_list[spirit_id].spirit_level);
				if (NULL != spirit_cfg)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += spirit_cfg->maxhp;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += spirit_cfg->gongji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += spirit_cfg->fangyu;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += spirit_cfg->baoji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += spirit_cfg->jianren;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += spirit_cfg->mingzhong;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += spirit_cfg->shanbi;
				}
			}
		}
		
		// 超级宝宝
		if (m_param.sup_baby.baby_id >= 0)
		{
			// 基础属性
			const SupBabyInfoCfg *base_info = LOGIC_CONFIG->GetBabyCfg().GetSupBabyInfoCfg();
			if (NULL != base_info)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += base_info->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += base_info->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += base_info->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += base_info->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += base_info->jianren;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += base_info->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += base_info->shanbi;
			}

			// 阶
			const SupBabyGradeConfig *grade_cfg = LOGIC_CONFIG->GetBabyCfg().GetSupBabyGradeCfg(m_param.sup_baby.grade);
			if (NULL != grade_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += grade_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += grade_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += grade_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += grade_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += grade_cfg->jianren;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += grade_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += grade_cfg->shanbi;
			}
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_BABY, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

void Baby::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid)
	{
		return;
	}
}

bool Baby::UpgradeBaby(short baby_index, int is_auto_buy)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return false;
	}

	if (m_param.baby_list[baby_index].baby_id < 0)
	{
		return false;
	}

	if (m_param.baby_list[baby_index].lover_uid != m_role->GetLoverUid())
	{
		m_role->NoticeNum(errornum::EN_BABY_IS_OVERDUE);
		return false;
	}

	int max_grade = LOGIC_CONFIG->GetBabyCfg().GetBabyMaxGrade();
	if (m_param.baby_list[baby_index].grade >= BABY_MAX_GRADE_LIMIT || m_param.baby_list[baby_index].grade >= max_grade)
	{
		m_role->NoticeNum(errornum::EN_BABY_GRADE_LIMIT);
		return false;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	const BabyGradeConfig *grade_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyGradeCfg(m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].grade);
	if (NULL == grade_cfg)
	{
		return false;
	}

	const BabyGradeConfig *next_grade_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyGradeCfg(m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].grade + 1);
	if (NULL == next_grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_BABY_GRADE_LIMIT);
		return false;
	}

	const BabyUpGradeRateConfig *upgrade_rate_cfg = LOGIC_CONFIG->GetBabyCfg().GetSuccRate(m_param.baby_list[baby_index].grade, m_param.baby_list[baby_index].bless);
	if (NULL == upgrade_rate_cfg)
	{
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list; 
	consume_list.Reset();

	{
		// 获取可消耗的背包材料列表

		short stuff_count = 0;

		//材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = grade_cfg->consume_stuff_id;
		stuff_list[stuff_count].num = grade_cfg->consume_stuff_num;
		stuff_list[stuff_count].buyable = (0 == is_auto_buy) ? false : true;

		++ stuff_count;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			m_role->NoticeNum(errornum::EN_BABY_UGRADE_STUFF_NOT_ENOUGHT);
			return false;
		}

		//元宝
		Money *money = knapsack->GetMoney();

		if (consume_list.need_gold_num > 0 && !money->AllGoldMoreThan(consume_list.need_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
	}

	{
		// 消耗

		// 物品
		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "UpgradeBaby")) 
		{
			return false;
		}

		// 元宝
		Money *money = knapsack->GetMoney();
		if (consume_list.need_gold_num > 0) 
		{
			if (!money->UseAllGold(consume_list.need_gold_num, "UpgradeBaby", true)) return false;

			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}
	{
		// 生效
		int rand_val = rand() % 10000;
		if (rand_val < upgrade_rate_cfg->succ_rate)
		{
			//进阶成功
			m_param.baby_list[baby_index].bless = 0;
			++ m_param.baby_list[baby_index].grade;

			m_role->NoticeNum(noticenum::NT_BABY_UPGRADE_SUCC);
			m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);

			
			//传闻
			if (next_grade_cfg->is_broadcast)
			{
				int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_baby_upgrade,
					UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp(), m_param.baby_list[baby_index].grade);

				if (len > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
			{
				//发送邮件
				static MailContentParam contentparam; contentparam.Reset();
				int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_baby_subject_mail);
				int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_baby_upgrade_mail, m_param.baby_list[baby_index].grade);
				if (length1 > 0 && length2 > 0)
				{
					UserMailManager::Instance().MailToUser(MAIL_TYPE_SYSTEM, IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}

			this->CheckActiveSupBabyAwardFlag(false);
		}
		else
		{
			m_param.baby_list[baby_index].bless += upgrade_rate_cfg->GetRandomZhufuOnFail();

			if (m_param.baby_list[baby_index].bless > grade_cfg->max_bless_value)
			{
				m_param.baby_list[baby_index].bless = grade_cfg->max_bless_value;
			}
		}
	}
	// syn
	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_param.baby_list[baby_index].last_modity_time = nowtime;
	m_dirty_baby_index_list.insert(baby_index);

	this->SendBabyInfo(baby_index);

	//日志
	gamelog::g_log_baby.printf(LL_INFO, "Baby::UpgradeBaby user[%d %s] is_auto_buy[%d] cur_grade[%d] cur_bless[%d] baby_index[%d] baby_id[%d] unique_id[%lld] time[%d]",
		m_role->GetUID(), m_role->GetName(), is_auto_buy, m_param.baby_list[baby_index].grade, m_param.baby_list[baby_index].bless, baby_index, m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].unique_id, nowtime);

	return true;
}

void Baby::UplevelBaby(short baby_index)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return;
	}

	if (m_param.baby_list[baby_index].baby_id < 0)
	{
		return;
	}

	if (m_param.baby_list[baby_index].lover_uid != m_role->GetLoverUid())
	{
		m_role->NoticeNum(errornum::EN_BABY_IS_OVERDUE);
		return;
	}

	if (m_param.baby_list[baby_index].level >= m_role->GetLevel() || m_param.baby_list[baby_index].level >= BABY_MAX_LEVEL_LIMIT)
	{
		m_role->NoticeNum(errornum::EN_BABY_LEVEL_LIMIT);
		return;
	}

	if (m_role->GetSublock()->CheckHasLock())
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	const BabyLevelCfg *level_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyLevelCfg(m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].level);
	if (NULL == level_cfg)
	{
		return;
	}

	const BabyLevelCfg *next_level_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyLevelCfg(m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].level + 1);
	if (NULL == next_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_BABY_LEVEL_LIMIT);
		return;
	}
	
	ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

	short stuff_count = 0;
	stuff_list[stuff_count].item_id = level_cfg->stuff_id_1;
	stuff_list[stuff_count].num = level_cfg->stuff_num_1;
	stuff_list[stuff_count].buyable = false;
	++ stuff_count;

	stuff_list[stuff_count].item_id = level_cfg->stuff_id_2;
	stuff_list[stuff_count].num = level_cfg->stuff_num_2;
	stuff_list[stuff_count].buyable = false;
	++ stuff_count;

	stuff_list[stuff_count].item_id = level_cfg->stuff_id_3;
	stuff_list[stuff_count].num = level_cfg->stuff_num_3;
	stuff_list[stuff_count].buyable = false;
	++ stuff_count;

	stuff_list[stuff_count].item_id = level_cfg->stuff_id_4;
	stuff_list[stuff_count].num = level_cfg->stuff_num_4;
	stuff_list[stuff_count].buyable = false;
	++ stuff_count;

	// 检查消耗
	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();
	if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
	{
		return;
	}

	// 消耗
	if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "UplevelBaby"))
	{
		m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
		return;
	}

	// 生效
	++ m_param.baby_list[baby_index].level;

	{
		//发送邮件
		static MailContentParam contentparam; contentparam.Reset();
		int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_baby_subject_mail);
		int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_baby_uplevel_mail, m_param.baby_list[baby_index].level);
		if (length1 > 0 && length2 > 0)
		{
			UserMailManager::Instance().MailToUser(MAIL_TYPE_SYSTEM, IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, contentparam);
		}
	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);

	// sync
	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_param.baby_list[baby_index].last_modity_time = nowtime;
	m_dirty_baby_index_list.insert(baby_index);

	this->SendBabyInfo(baby_index);

	//log
	gamelog::g_log_baby.printf(LL_INFO, "Baby::UplevelBaby user[%d %s] cur_level[%d]  baby_index[%d] baby_id[%d] unique_id[%lld] time[%d]",
		m_role->GetUID(), m_role->GetName(), m_param.baby_list[baby_index].level, baby_index, m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].unique_id, nowtime);
}

void Baby::ChangeBabyName(short baby_index, const GameName new_name)
{
	if (NULL == new_name)
	{
		return;
	}

	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return;
	}

	if (m_param.baby_list[baby_index].baby_id < 0)
	{
		return;
	}

	if (m_param.baby_list[baby_index].lover_uid != m_role->GetLoverUid())
	{
		m_role->NoticeNum(errornum::EN_BABY_IS_OVERDUE);
		return;
	}

	GameName tmp_new_name; memset(tmp_new_name, 0, sizeof(tmp_new_name));

	memcpy(tmp_new_name, new_name, sizeof(tmp_new_name));
	tmp_new_name[sizeof(GameName) - 1] = 0;

	InvalidCharFilte(tmp_new_name);

	bool NAMEFILTER_OPEN_FLAG = ServerConfigPool::Instance().common_config.namefilter_open_flag;
	if (NAMEFILTER_OPEN_FLAG && (NameFilter::Instance().HasSensitiveWord(sizeof(GameName), tmp_new_name)
		|| NameFilter::Instance().HasNumberWord(sizeof(GameName), tmp_new_name)))
	{
		m_role->NoticeNum(errornum::EN_RENAME_NAME_INVALID);
		return;
	} 

	GameName old_name;
	F_STRNCPY(old_name, m_param.baby_list[baby_index].baby_name, sizeof(GameName));

	//消耗
	const BabyOtherCfg &other_cfg = LOGIC_CONFIG->GetBabyCfg().GetOtherCfg();
	if (m_param.baby_list[baby_index].rename_times < other_cfg.free_rename_times)
	{
		++ m_param.baby_list[baby_index].rename_times;
	}
	else
	{
		short stuff_count = 0;
		//材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = other_cfg.rename_card_id;
		stuff_list[stuff_count].num = 1;
		stuff_list[stuff_count].buyable = false;
		++ stuff_count;

		static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();
		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			m_role->NoticeNum(errornum::EN_BABY_RENAME_STUFF_NOT_ENOUGHT);
			return;
		}

		// 消耗改名卡
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "ChangeBabyName"))
		{
			return;
		}
	}

	F_STRNCPY(m_param.baby_list[baby_index].baby_name, tmp_new_name, sizeof(GameName));

	m_role->NoticeNum(noticenum::NT_BABY_RENAME_SUCC);

	// syn
	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_param.baby_list[baby_index].last_modity_time = nowtime;
	m_dirty_baby_index_list.insert(baby_index);

	this->SendBabyInfo(baby_index);
	
	//log
	gamelog::g_log_baby.printf(LL_INFO, "Baby::ChangeBabyName user[%d %s] baby_index[%d] baby_id[%d] oldname[%s] newname[%s] unique_id[%lld] time[%d]",
		m_role->GetUID(), m_role->GetName(), baby_index, m_param.baby_list[baby_index].baby_id, old_name, new_name, m_param.baby_list[baby_index].unique_id, nowtime);

}

void Baby::RequestCreateBaby(int qifu_type)
{
	if (qifu_type <= QIFU_TREE_MIN || qifu_type >= QIFU_TREE_MAX)
	{
		return;
	}

	//TeamInfo *team_info = m_role->GetTeamInfo();
	//if (NULL == team_info)
	//{
	//	return;
	//}

	//if (!team_info->InTeam())
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_HAVE_TO_IN_SAME_TEAM);
	//	return;
	//}

	//Team *team = team_info->GetMyTeam();
	//if (NULL == team)
	//{
	//	return;
	//}

	///*if (!team->IsLeader(m_role->GetUserId()))
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_RESERVE_MUST_BE_TEAM_LEADER);
	//	return;
	//}*/

	//if (BABY_BORN_MEMBER_COUNT != team->GetMemberNum())
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_TEAM_MEMBER_NUM_INVALID);
	//	return;
	//}

	if (!m_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_NOT_MARRIED);
		return;
	}

	int lover_id = m_role->GetLoverUid();
	Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_id));
	if (NULL == target_role)
	{
		m_role->NoticeNum(errornum::EN_BABY_LOVER_NOT_ONLINE);
		return;
	}

	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_BABY, &limit_unit);

	if (is_limit && m_role->GetLevel() < limit_unit.level)
	{
		m_role->NoticeNum(errornum::EN_BABY_LEVEL_NOT_ENOUGH);
		return;
	}

	if (is_limit && target_role->GetLevel() < limit_unit.level)
	{
		m_role->NoticeNum(errornum::EN_BABY_LEVEL_NOT_ENOUGH_OTHER);
		return;
	}

	//if (NULL == team->GetTeamMember(IntToUid(lover_id)))
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_CAN_NOT_LITTLE_THREE);
	//	return;
	//}

	if (!target_role->IsMarry())
	{
		return;
	}

	if (this->CheckBabyListIsFull())
	{
		m_role->NoticeNum(errornum::EN_BABY_COUNT_FULL);
		return;
	}

	if (target_role->GetBaby()->CheckBabyListIsFull())
	{
		m_role->NoticeNum(errornum::EN_BABY_OTHER_COUNT_FULL);
		return;
	}

	const BabyQifuTreeConfig *qifu_cfg = LOGIC_CONFIG->GetBabyCfg().GetQifuCfg(qifu_type);
	if (NULL == qifu_cfg)
	{
		return;
	}

	if (qifu_cfg->qifu_consume_bind_gold > 0 && !m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(qifu_cfg->qifu_consume_bind_gold))
	{
		m_role->NoticeNum(errornum::EN_BIND_GOLD_NOT_ENOUGH);
		return;
	}

	if (qifu_cfg->qifu_consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(qifu_cfg->qifu_consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!this->CheckBabyNeedOtherBabyGrade())
	{
		m_role->NoticeNum(errornum::EN_BABY_NOT_ENOUGH_LEVEL);
		return;
	}

	if (!target_role->GetBaby()->CheckBabyNeedOtherBabyGrade())
	{
		m_role->NoticeNum(errornum::EN_BABY_NOT_ENOUGH_LEVEL);
		return;
	}

	// 发送确认消息
	target_role->GetBaby()->LoverRequestCreateBaby(qifu_type);
	m_role->NoticeNum(errornum::EN_BABY_BIRTH_REQ_SED_SUCCESS);

	gamelog::g_log_baby.printf(LL_INFO, "Baby::RequestCreateBaby user[%d %s] type[%d] lover_id[%d]",
		m_role->GetUID(), m_role->GetName(), qifu_type, lover_id);
}

void Baby::ReplyCreateBabyRequest(int type, bool is_accept)
{
	if (m_lover_request_create_baby_type <= 0)
	{
		return;
	}

	if (type != m_lover_request_create_baby_type)
	{
		m_lover_request_create_baby_type = 0;
		return;
	}

	m_lover_request_create_baby_type = 0;

	if (!m_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_NOT_MARRIED);
		return;
	}

	//TeamInfo *team_info = m_role->GetTeamInfo();
	//if (NULL == team_info)
	//{
	//	return;
	//}

	//if (!team_info->InTeam())
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_HAVE_TO_IN_SAME_TEAM);
	//	return;
	//}

	//Team *team = team_info->GetMyTeam();
	//if (NULL == team)
	//{
	//	return;
	//}

	int lover_id = m_role->GetLoverUid();
	//Team::TeamMember *member = team->GetTeamMember(IntToUid(lover_id));
	//if (NULL == member)
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_CAN_NOT_LITTLE_THREE);
	//	return;
	//}

	//if (BABY_BORN_MEMBER_COUNT != team->GetMemberNum())
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_TEAM_MEMBER_NUM_INVALID);
	//	return;
	//}

	Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_id));
	if (NULL == target_role)
	{
		if (is_accept) m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	if (!is_accept)
	{
		target_role->NoticeNum(errornum::EN_BABY_UN_ACCEPT);
		return;
	}
	
	if (!this->CheckBabyNeedOtherBabyGrade())
	{
		m_role->NoticeNum(errornum::EN_BABY_NOT_ENOUGH_LEVEL);
		return;
	}

	if (!target_role->GetBaby()->CheckBabyNeedOtherBabyGrade())
	{
		m_role->NoticeNum(errornum::EN_BABY_NOT_ENOUGH_LEVEL);
		return;
	}

	const BabyQifuTreeConfig *qifu_cfg = LOGIC_CONFIG->GetBabyCfg().GetQifuCfg(type);
	if (NULL == qifu_cfg)
	{
		return;
	}

	const BabyInfoCfg *baby_info_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabyInfo(qifu_cfg->qifu_reward_baby_id);
	if (NULL == baby_info_cfg)
	{
		return;
	}

	int unused_baby_index = this->GetUnusedBabyIndex();
	int unused_baby_index_lover = target_role->GetBaby()->GetUnusedBabyIndex();

	if (-1 == unused_baby_index || -1 == unused_baby_index_lover)
	{
		return;
	}

	if (is_accept)
	{
		//消耗
		if (qifu_cfg->qifu_consume_bind_gold > 0 && !target_role->GetKnapsack()->GetMoney()->UseAllGold(qifu_cfg->qifu_consume_bind_gold, "Baby::ReplyCreateBabyRequest"))
		{
			target_role->NoticeNum(errornum::EN_COIN_NOT_ENOUGH);
			return;
		}

		if (qifu_cfg->qifu_consume_gold > 0 && !target_role->GetKnapsack()->GetMoney()->UseGold(qifu_cfg->qifu_consume_gold, "Baby::ReplyCreateBabyRequest"))
		{
			target_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		// 给予
		long long unique_id = BabyCacheManager::Instance().GetNewUniqueId(target_role->GetUserId().db_index);

		this->GiveBaby(qifu_cfg->qifu_reward_baby_id, baby_info_cfg->baby_name, unique_id, unused_baby_index);
		target_role->GetBaby()->GiveBaby(qifu_cfg->qifu_reward_baby_id, baby_info_cfg->baby_name, unique_id, unused_baby_index_lover);
		//	
		if (QIFU_TREE_BEST == type)
		{
			// 传闻
			int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_baby_qifu_succ,
			UidToInt(target_role->GetUserId()), target_role->GetName(), target_role->GetCamp(),	UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp());

			if (len > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		m_dirty_baby_index_list.insert(unused_baby_index);

		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);
		m_role->NoticeNum(noticenum::NT_BABY_BORN_SUCC);
		target_role->NoticeNum(noticenum::NT_BABY_BORN_SUCC);

		int level = m_role->GetLevel();
		int has_num = this->GetHasBabyNum();
		this->CheckOpenFunc(level, level, has_num - 1, has_num);

		int lover_level = target_role->GetLevel();
		int lover_has_num = target_role->GetBaby()->GetHasBabyNum();
		target_role->GetBaby()->CheckOpenFunc(lover_level, lover_level, lover_has_num - 1, lover_has_num);

		// log
		gamelog::g_log_baby.printf(LL_INFO, "Baby::ReplyCreateBabyRequest user[%d %s] lover_uid[%d %s] unused_baby_index[%d] lover_unused_baby_index[%d] baby_id[%d] unique_id[%lld]",
				m_role->GetUID(), m_role->GetName(), target_role->GetUID(), target_role->GetName(), unused_baby_index, unused_baby_index_lover, m_param.baby_list[unused_baby_index].baby_id, unique_id);
	}
}

void Baby::RequestChaosheng()
{
	if (!m_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_NOT_MARRIED);
		return;
	}

	int lover_id = m_role->GetLoverUid();
	Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_id));
	if (NULL == target_role)
	{
		m_role->NoticeNum(errornum::EN_BABY_LOVER_NOT_ONLINE);
		return;
	}

	//if (!this->CheckBabyListIsFull())
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_COUNT_NOT_FULL);
	//	return;
	//}

	if (m_param.chaosheng_count >= BABY_MAX_CHAOSHENG_COUNT)
	{
		m_role->NoticeNum(errornum::EN_BABY_CHAOSHENG_LIMIT);
		return;
	}

	int need_gold = LOGIC_CONFIG->GetBabyCfg().GetBabyChaoshengGold(m_param.chaosheng_count + 1);
	if (need_gold <= 0)
	{
		return;
	}

	// 检查
	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 消耗
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "RequestChaosheng"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	// 增加超生名额
	this->AddChaoshengCount();
	target_role->GetBaby()->AddChaoshengCount();

	this->SendAllBabyInfo();
	target_role->GetBaby()->SendAllBabyInfo();
	
	m_role->NoticeNum(noticenum::NT_BABY_CHAOSHENG_SUCC);

	// 日志
	gamelog::g_log_baby.printf(LL_INFO, "Baby::RequestChaosheng user[%d %s] lover_uid[%d %s] user_chaosheng_count[%d] lover_chaosheng_count[%d] need_gold[%d]",
		m_role->GetUID(), m_role->GetName(), target_role->GetUID(), target_role->GetName(), m_param.chaosheng_count, target_role->GetBaby()->GetChaoshengCount(), need_gold);
}

bool Baby::TrainBabySpirit(int baby_index, int spirit_id, bool is_auto_buy)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT || spirit_id < 0 || spirit_id >= BABY_SPIRIT_COUNT)
	{
		return false;
	}

	if (m_param.baby_list[baby_index].baby_id < 0)
	{
		return false;
	}

	if (m_param.baby_list[baby_index].lover_uid != m_role->GetLoverUid())
	{
		m_role->NoticeNum(errornum::EN_BABY_IS_OVERDUE);
		return false;
	}
	
	BabySpiritInfo &baby_spirit_info = m_param.baby_list[baby_index].baby_spirit_list[spirit_id];

	if (baby_spirit_info.spirit_level >= BABY_MAX_SPIRIT_LEVEL_LIMIT)
	{
		m_role->NoticeNum(errornum::EN_BABY_SPIRIT_LEVEL_FULL);
		return false;
	}

	const BabySpiritConfig* spirit_cfg = LOGIC_CONFIG->GetBabyCfg().GetBabySpiritCfg(spirit_id, baby_spirit_info.spirit_level + 1);
	if (NULL == spirit_cfg || NULL == ITEMPOOL->GetItem(spirit_cfg->consume_item) || spirit_cfg->train_val <= 0)
	{
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	{
		// 获取可消耗的背包材料列表
		short stuff_count = 0;

		//材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = spirit_cfg->consume_item;
		stuff_list[stuff_count].num = 1;
		stuff_list[stuff_count].buyable = is_auto_buy;

		++stuff_count;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			m_role->NoticeNum(errornum::EN_BABY_UGRADE_STUFF_NOT_ENOUGHT);
			return false;
		}

		//元宝
		Money *money = m_role->GetKnapsack()->GetMoney();

		if (consume_list.need_gold_num > 0 && !money->AllGoldMoreThan(consume_list.need_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
	}

	{
		// 消耗

		// 物品
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "UpgradeBaby"))
		{
			return false;
		}

		// 元宝
		Money *money = m_role->GetKnapsack()->GetMoney();
		if (consume_list.need_gold_num > 0)
		{
			if (!money->UseAllGold(consume_list.need_gold_num, "UpgradeBaby", true)) return false;

			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}

	// 给予
	baby_spirit_info.spirit_train += 1;
	if (baby_spirit_info.spirit_train >= spirit_cfg->train_val)
	{
		// 升级成功
		++ baby_spirit_info.spirit_level;
		baby_spirit_info.spirit_train = 0;

		m_role->NoticeNum(noticenum::NT_BABY_SPIRIT_UPGRADE_SUCC);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);
	}

	this->SendBabySpiritInfo(baby_index);

	// syn
	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_param.baby_list[baby_index].last_modity_time = nowtime;
	m_dirty_baby_index_list.insert(baby_index);

	// 日志
	gamelog::g_log_baby.printf(LL_INFO, "Baby::TrainBabySpirit user[%d %s] baby_index[%d] baby_id[%d] unique_id[%lld] spirit_id[%d] \
		spirit_level[%d] train_val[%d] consume_item_id[%d] is_auto_upgrade[%d] train_times[%d]", 
		m_role->GetUID(), m_role->GetName(), baby_index, m_param.baby_list[baby_index].baby_id, m_param.baby_list[baby_index].unique_id, spirit_id, 
		baby_spirit_info.spirit_level, baby_spirit_info.spirit_train, spirit_cfg->consume_item, (is_auto_buy ? 1 : 0), 1);

	return true;
}

void Baby::RemoveBaby(int baby_index)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return;
	}

	if (m_param.baby_list[baby_index].baby_id < 0)
	{
		return;
	}

	if (m_param.baby_list[baby_index].lover_uid == m_role->GetLoverUid())
	{
		m_role->NoticeNum(errornum::EN_BABY_CAN_NOT_REMOVE_BABY_WHICH_AND_YOUR_LOVER);
		return;
	}

	BabyInfo &info = m_param.baby_list[baby_index];

	// 日志
	gamelog::g_log_baby.buff_printf("Baby::RemoveBaby user[%d %s] baby_index[%d] baby_id[%d] unique_id[%lld] lover_uid[%d] grade[%d] level[%d] bless[%d] name[%s] sprites[", 
		m_role->GetUID(), m_role->GetName(), baby_index, info.baby_id, info.unique_id, info.lover_uid, info.grade, info.level, info.bless, info.baby_name);

	for (int sp_index = 0; sp_index < BABY_SPIRIT_COUNT; ++ sp_index)
	{
		gamelog::g_log_baby.buff_printf("(level %d, train %d), ", (int)info.baby_spirit_list[sp_index].spirit_level, (int)info.baby_spirit_list[sp_index].spirit_train);
	}

	gamelog::g_log_baby.commit_buff(LL_INFO);

	info.Reset(); // 输出完日志再清理宝宝数据

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);
	this->SendBabyInfo(baby_index);
}

bool Baby::CheckBabyNeedOtherBabyGrade()
{
	const BabyOtherCfg &other_cfg = LOGIC_CONFIG->GetBabyCfg().GetOtherCfg();

	for (int i = 0; i < BABY_MAX_COUNT; ++ i)
	{
		if (m_param.baby_list[i].baby_id >= 0)
		{
			if (m_param.baby_list[i].lover_uid == m_role->GetLoverUid() && m_param.baby_list[i].grade < other_cfg.born_need_grade)
			{
				return false;
			}
		}
	}

	return true;
}

bool Baby::CheckBabyListIsFull()
{
	int baby_count = BABY_MAX_COUNT - BABY_MAX_CHAOSHENG_COUNT + m_param.chaosheng_count;
	if (baby_count <= 0)
	{
		return false;
	}

	for (int i = 0;i < baby_count; ++ i)
	{
		if (m_param.baby_list[i].baby_id < 0)
		{
			return false;
		}
	}
	return true;
}

int Baby::GetUnusedBabyIndex()
{
	for (int i = 0; i < BABY_MAX_COUNT; ++ i)
	{
		if (m_param.baby_list[i].baby_id < 0)
		{
			return i;
		}
	}

	return -1;
}

void Baby::AddChaoshengCount() 
{
	if (m_param.chaosheng_count < BABY_MAX_CHAOSHENG_COUNT)
	{
		++ m_param.chaosheng_count; 
	}
}

void Baby::SendBabyInfo(short baby_index)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return;
	}

	BabyInfo &babyinfo = m_param.baby_list[baby_index];

	static Protocol::SCBabyInfo bi;
	bi.baby_send.baby_index = baby_index;
	bi.baby_send.baby_id = babyinfo.baby_id;
	bi.baby_send.bless = babyinfo.bless;

	UserCacheNode *lover = UserCacheManager::Instance().GetUserNode(babyinfo.lover_uid);
	if (nullptr != lover)
	{
		lover->GetName(bi.baby_send.lover_name);
	}
	else
	{
		memset(bi.baby_send.lover_name, 0, sizeof(bi.baby_send.lover_name));
	}

	bi.baby_send.grade = babyinfo.grade;
	bi.baby_send.level = babyinfo.level;
	bi.baby_send.rename_times = babyinfo.rename_times;

	memcpy(bi.baby_send.baby_spirit_list, babyinfo.baby_spirit_list, sizeof(bi.baby_send.baby_spirit_list));

	F_STRNCPY(bi.baby_send.baby_name, babyinfo.baby_name, sizeof(GameName));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&bi, sizeof(bi));
}

void Baby::SendAllBabyInfo()
{
	Protocol::SCBabyAllInfo bai;
	for (int baby_index = 0; baby_index < BABY_MAX_COUNT; ++ baby_index)
	{
		BabyInfo &babyinfo = m_param.baby_list[baby_index];
		Protocol::BabySendInfo &scinfo = bai.baby_list[baby_index];

		scinfo.baby_index = baby_index;
		scinfo.baby_id = babyinfo.baby_id;
		scinfo.rename_times = babyinfo.rename_times;

		scinfo.grade = babyinfo.grade;
		scinfo.level = babyinfo.level;
		scinfo.bless = babyinfo.bless;

		memcpy(scinfo.baby_spirit_list, babyinfo.baby_spirit_list, sizeof(scinfo.baby_spirit_list));

		UserCacheNode *lover = UserCacheManager::Instance().GetUserNode(babyinfo.lover_uid);
		if (nullptr != lover)
		{
			lover->GetName(scinfo.lover_name);
		}
		else
		{
			memset(scinfo.lover_name, 0, sizeof(scinfo.lover_name));
		}

		F_STRNCPY(scinfo.baby_name, babyinfo.baby_name, sizeof(GameName));
	}

	bai.baby_chaosheng_count = m_param.chaosheng_count;

	bai.sup_baby_info.baby_id = m_param.sup_baby.baby_id;
	bai.sup_baby_info.grade = m_param.sup_baby.grade;
	bai.sup_baby_info.fight_flag = m_param.sup_baby.fight_flag;
	F_STRNCPY(bai.sup_baby_info.baby_name, m_param.sup_baby.baby_name, sizeof(bai.sup_baby_info.baby_name));

	CommonDataGlobal *role_common_global_data = GLOBAL_ROLE_MGR.GetCommonDataGlobal(m_role->GetUID());
	if (nullptr != role_common_global_data)
	{
		bai.func_open_timestamp = role_common_global_data->GetBabyFunOpenTimeStamp();
	}
	else
	{
		bai.func_open_timestamp = 0;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&bai, sizeof(bai));
}

void Baby::SendBabySpiritInfo(int baby_index)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return;
	}

	Protocol::SCBabySpiritInfo bsi;

	bsi.baby_index = baby_index;

	memcpy(bsi.baby_spirit_list, m_param.baby_list[baby_index].baby_spirit_list, sizeof(bsi.baby_spirit_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&bsi, sizeof(bsi));
}

short Baby::GetBabyGrade(short baby_index)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
	{
		return 0;
	}

	return m_param.baby_list[baby_index].grade;
}

short Baby::GetSpiritLevel(short baby_index, short spirit_id)
{
	if (baby_index < 0 || baby_index >= BABY_MAX_COUNT || spirit_id < 0 || spirit_id >= BABY_SPIRIT_COUNT)
	{
		return 0;
	}

	return m_param.baby_list[baby_index].baby_spirit_list[spirit_id].spirit_level;
}

void Baby::LoverRequestCreateBaby(int type)
{
	m_lover_request_create_baby_type = type;

	static Protocol::SCRequestCreateBaby rcb;
	rcb.type = type;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rcb, sizeof(rcb));
}

void Baby::CheckSyncCache()
{
	for (std::set<int>::iterator it = m_dirty_baby_index_list.begin(); it != m_dirty_baby_index_list.end(); ++ it)
	{
		int baby_index = *it;
		if (baby_index < 0 || baby_index >= BABY_MAX_COUNT)
		{
			continue;
		}

		BabyInfo &info = m_param.baby_list[baby_index];
		if (info.baby_id < 0)
		{
			continue;
		}

		if (BabyCacheManager::Instance().SyncBabyCache(info))
		{
			Role *lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(info.lover_uid));
			if (NULL != lover)
			{
				lover->GetBaby()->SyncBabyCacheInfo(info.unique_id);
			}
		}
	}

	m_dirty_baby_index_list.clear();
}

void Baby::SyncBabyCacheInfo(long long unique_id)
{
	int index = -1;
	for (int i = 0; i < BABY_MAX_COUNT; ++ i)
	{
		if (m_param.baby_list[i].unique_id == unique_id)
		{
			index = i;
			break;
		}
	}

	if (-1 == index)
	{
		return;
	}

	BabyCacheManager::Instance().SyncBabyCache(m_param.baby_list[index]);
	
	this->SendBabyInfo(index);

	this->CheckActiveSupBabyAwardFlag(true);

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);
}
	
void Baby::GiveBaby(short baby_id, const GameName name, long long unique_id, int index)
{
	m_param.baby_list[index].unique_id = unique_id;
	m_param.baby_list[index].baby_id = baby_id;
	/*m_param.baby_list[index].level = 1;*/
	F_STRNCPY(m_param.baby_list[index].baby_name, name, sizeof(GameName));
	m_param.baby_list[index].lover_uid = m_role->GetLoverUid();

	unsigned int nowtime = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	m_param.baby_list[index].last_modity_time = nowtime;

	this->SendAllBabyInfo();		// 方便客户端更新 发所有信息
}

void Baby::SupBabyCreate()
{
	if (!m_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_NOT_MARRIED);
		return;
	}

	if (m_param.sup_baby_award_flag != Protocol::SCSupBabyAwardFlag::CANNOT_GET)
	{
		m_role->NoticeNum(errornum::EN_SUP_BABY_ALREADY_BUY);
		return;
	}

	//int lover_id = m_role->GetLoverUid();
	//Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_id));
	//if (nullptr == target_role)
	//{
	//	m_role->NoticeNum(errornum::EN_BABY_LOVER_NOT_ONLINE);
	//	return;
	//}

	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_BABY, &limit_unit);

	if (is_limit && m_role->GetLevel() < limit_unit.level)
	{
		m_role->NoticeNum(errornum::EN_BABY_LEVEL_NOT_ENOUGH);
		return;
	}

	if (this->CheckHasSupBaby())
	{
		m_role->NoticeNum(errornum::EN_BABY_COUNT_FULL);
		return;
	}

	int need_consume_gold = LOGIC_CONFIG->GetBabyCfg().GetSupBabyNeedGold();
	if (need_consume_gold <= 0)
	{
		return;
	}

	if (need_consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	const SupBabyInfoCfg *baby_info_cfg = LOGIC_CONFIG->GetBabyCfg().GetSupBabyInfoCfg();
	if (nullptr == baby_info_cfg)
	{
		return;
	}

	int sup_baby_index = SUP_BABY_INDEX_BEGIN;

	{
		//消耗
		if (need_consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(need_consume_gold, "Baby::RequestCreateSupBaby"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		this->SetSupBabyAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
		this->SendSupBabyAwardFlag();

		//if (target_role->GetBaby()->GetSupBabyAwardFlag() == Protocol::SCSupBabyAwardFlag::CANNOT_GET)
		//{
		//	target_role->GetBaby()->SetSupBabyAwardFlag(Protocol::SCSupBabyAwardFlag::ALREADY_GET);
		//	target_role->GetBaby()->MailSupBaby();
		//	target_role->GetBaby()->SendSupBabyAwardFlag();
		//}

		// log
		gamelog::g_log_baby.printf(LL_INFO, "Baby::RequestCreateSupBaby user[%d %s] unused_baby_index[%d] baby_id[%d]",
			m_role->GetUID(), m_role->GetName(), sup_baby_index, m_param.sup_baby.baby_id);
	}
}

bool Baby::SupBabyUpgrade()
 {
	int max_grade = LOGIC_CONFIG->GetBabyCfg().GetSupBabyMaxGrade();
	if (m_param.sup_baby.grade >= SUP_BABY_MAX_GRADE_LIMIT || m_param.sup_baby.grade >= max_grade)
	{
		m_role->NoticeNum(errornum::EN_BABY_GRADE_LIMIT);
		return false;
	}

	const SupBabyGradeConfig *next_grade_cfg = LOGIC_CONFIG->GetBabyCfg().GetSupBabyGradeCfg(m_param.sup_baby.grade + 1);
	if (nullptr == next_grade_cfg)
	{
		m_role->NoticeNum(errornum::EN_BABY_GRADE_LIMIT);
		return false;
	}

	const SupBabyInfoCfg *baby_info_cfg = LOGIC_CONFIG->GetBabyCfg().GetSupBabyInfoCfg();
	if (nullptr == baby_info_cfg)
	{
		return false;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return false;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	{
		// 获取可消耗的背包材料列表

		short stuff_count = 0;

		//材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = LOGIC_CONFIG->GetBabyCfg().GetSupBabyCardItem();
		stuff_list[stuff_count].num = 1;
		stuff_list[stuff_count].buyable = false;

		++stuff_count;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			m_role->NoticeNum(errornum::EN_BABY_UGRADE_STUFF_NOT_ENOUGHT);
			return false;
		}

		//元宝
		Money *money = knapsack->GetMoney();
		if (consume_list.need_gold_num > 0 && !money->AllGoldMoreThan(consume_list.need_gold_num))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}
	}

	{
		// 消耗
		// 物品
		if (consume_list.count > 0 && !knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "SupBabyUpgrade"))
		{
			return false;
		}

		// 元宝
		if (consume_list.need_gold_num > 0)
		{
			if (!knapsack->GetMoney()->UseAllGold(consume_list.need_gold_num, "SupBabyUpgrade", true))
			{
				return false;
			}

			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}

	{
		// 生效
		if(m_param.sup_baby.baby_id < 0)  // 激活
		{
			m_param.sup_baby.baby_id = 0;
			m_param.sup_baby.grade = 0;
			F_STRNCPY(m_param.sup_baby.baby_name, baby_info_cfg->baby_name, sizeof(GameName));

			// 特殊处理 
			{
				// 激活就当完成了小目标
				if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == m_param.little_target_award_flag)
				{
					this->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::ALREADY_GET);
					this->GiveLittltTargetTitle();
					this->SendSupBabyAwardFlag();
				}

				// 激活就出战
				{
					this->SupBabyFight(SUP_BABY_FIGHT);
				}
			}
		}
		else // 进阶
		{
			++m_param.sup_baby.grade;
		}

		m_role->NoticeNum(noticenum::NT_BABY_UPGRADE_SUCC);
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_BABY);

		//传闻
		if (next_grade_cfg->is_broadcast)
		{
			int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_baby_upgrade,
				UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp(), m_param.sup_baby.grade);

			if (len > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}

		if (m_param.sup_baby.grade > 0)
		{
			//发送邮件
			static MailContentParam contentparam; contentparam.Reset();
			int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_baby_subject_mail);
			int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_baby_upgrade_mail, m_param.sup_baby.grade);
			if (length1 > 0 && length2 > 0)
			{
				UserMailManager::Instance().MailToUser(MAIL_TYPE_SYSTEM, IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, contentparam);
			}
		}

	}

	this->SendSupBabyInfo();

	//日志
	gamelog::g_log_baby.printf(LL_INFO, "Baby::SupBabyUpgrade user[%d %s] cur_grade[%d] baby_id[%d]",
		m_role->GetUID(), m_role->GetName(), m_param.sup_baby.grade, m_param.sup_baby.baby_id);

	return true;
}

void Baby::LittleTargetBuy()
{
	if (m_param.little_target_award_flag != Protocol::SCSupBabyAwardFlag::CANNOT_GET)
	{
		return;
	}

	int need_consume_gold = LOGIC_CONFIG->GetBabyCfg().GetLittleTargetItemNeedGold();
	if (need_consume_gold <= 0)
	{
		m_role->NoticeNum(errornum::EN_CONFIG_ERROR);
		return;
	}

	if (need_consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(need_consume_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	{
		//消耗
		if (need_consume_gold > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(need_consume_gold, "Baby::LittleTargetBuy"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		this->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::ALREADY_GET);
		this->GiveLittltTargetTitle();
		this->SendSupBabyAwardFlag();

		// log
		gamelog::g_log_baby.printf(LL_INFO, "Baby::LittleTargetBuy user[%d %s]", m_role->GetUID(), m_role->GetName());
	}

}

void Baby::SupBabyAward(short award_type)
{
	switch (award_type)
	{
		case Protocol::AWARD_TYPE_LITTLE_TARGET:
			{
				if (Protocol::SCSupBabyAwardFlag::CAN_GET == m_param.little_target_award_flag)
				{
					this->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::ALREADY_GET);
					this->GiveLittltTargetTitle();
					this->SendSupBabyAwardFlag();
				}
			}
			break;

		case Protocol::AWARD_TYPE_BIG_TARGET:
			{
				if (Protocol::SCSupBabyAwardFlag::CAN_GET == m_param.sup_baby_award_flag)
				{
					this->SetSupBabyAwardFlag(Protocol::SCSupBabyAwardFlag::ALREADY_GET);
					this->GiveSupBaby();
					this->SendSupBabyAwardFlag();
				}
			}
			break;

		default:
			break;
	}
}

void Baby::SupBabyChangeName(const GameName new_name)
{
	if (nullptr == new_name)
	{
		return;
	}

	if (m_param.sup_baby.baby_id < 0)
	{
		return;
	}

	GameName tmp_new_name; memset(tmp_new_name, 0, sizeof(tmp_new_name));

	memcpy(tmp_new_name, new_name, sizeof(tmp_new_name));
	tmp_new_name[sizeof(GameName) - 1] = 0;

	InvalidCharFilte(tmp_new_name);

	bool NAMEFILTER_OPEN_FLAG = ServerConfigPool::Instance().common_config.namefilter_open_flag;
	if (NAMEFILTER_OPEN_FLAG && (NameFilter::Instance().HasSensitiveWord(sizeof(GameName), tmp_new_name)
		|| NameFilter::Instance().HasNumberWord(sizeof(GameName), tmp_new_name)))
	{
		m_role->NoticeNum(errornum::EN_RENAME_NAME_INVALID);
		return;
	}

	GameName old_name;
	F_STRNCPY(old_name, m_param.sup_baby.baby_name, sizeof(GameName));

	//消耗
	const BabyOtherCfg &other_cfg = LOGIC_CONFIG->GetBabyCfg().GetOtherCfg();
	if (m_param.sup_baby.rename_times < other_cfg.free_rename_times)
	{
		++m_param.sup_baby.rename_times;
	}
	else
	{
		short stuff_count = 0;
		//材料
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = other_cfg.rename_card_id;
		stuff_list[stuff_count].num = 1;
		stuff_list[stuff_count].buyable = false;
		++stuff_count;

		static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();
		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			m_role->NoticeNum(errornum::EN_BABY_RENAME_STUFF_NOT_ENOUGHT);
			return;
		}

		// 消耗改名卡
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "SupBabyChangeName"))
		{
			return;
		}
	}

	F_STRNCPY(m_param.sup_baby.baby_name, tmp_new_name, sizeof(GameName));

	m_role->NoticeNum(noticenum::NT_BABY_RENAME_SUCC);

	this->SendSupBabyInfo();

	this->BroadcastSupBaby();

	//log
	gamelog::g_log_baby.printf(LL_INFO, "Baby::SupBabyChangeName user[%d %s] baby_id[%d] oldname[%s] newname[%s]",
		m_role->GetUID(), m_role->GetName(), m_param.sup_baby.baby_id, old_name, new_name);

}

void Baby::SupBabyFight(int fight_type)
{
	if (m_param.sup_baby.baby_id < 0)
	{
		return;
	}

	if (SUP_BABY_REST == fight_type)
	{
		m_param.sup_baby.fight_flag = SUP_BABY_REST;
	}
	else
	{
		m_param.sup_baby.fight_flag = SUP_BABY_FIGHT;
	}

	this->SendSupBabyInfo();

	this->BroadcastSupBaby();

}

void Baby::BroadcastSupBaby()
{
	static Protocol::SCSupBabyViewBroadcast msg;
	msg.role_obj_id = m_role->GetId();
	msg.baby_send.baby_id = m_param.sup_baby.baby_id;
	msg.baby_send.grade = m_param.sup_baby.grade;
	msg.baby_send.fight_flag = m_param.sup_baby.fight_flag;
	F_STRNCPY(msg.baby_send.baby_name, m_param.sup_baby.baby_name, sizeof(msg.baby_send.baby_name));

	m_role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void*)&msg, sizeof(msg));
}

bool Baby::CheckHasSupBaby()
{
	if (m_param.sup_baby.baby_id < 0)
	{
		return false;
	}

	return true;
}

void Baby::CheckActiveSupBabyAwardFlag(bool is_self)
{
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	//int lover_id = m_role->GetLoverUid();

	int sup_baby_active_has_num = 0, little_target_active_has_num = 0;

	const TargetActiveNeed & sup_baby_active_need_cfg = LOGIC_CONFIG->GetBabyCfg().GetSupBabyActiveNeed();
	const TargetActiveNeed & little_target_active_need_cfg = LOGIC_CONFIG->GetBabyCfg().GetLittleTargetActiveNeed();

	CommonDataGlobal *role_common_global_data = GLOBAL_ROLE_MGR.GetCommonDataGlobal(m_role->GetUID());
	//CommonDataGlobal *lover_common_global_data = GLOBAL_ROLE_MGR.GetCommonDataGlobal(m_role->GetLoverUid());
	if (nullptr == role_common_global_data)
	{
		return;
	}

	// 获取GetBabyFunOpenTimeStamp为0的 是不在线的 功能更新出去之后 才共同培育过宝宝的 玩家一定在线过 时间有记录
	// 获取GetBabyFunOpenTimeStamp为1的 是老玩家 之前共同培育过的算老玩家
	if (now < (role_common_global_data->GetBabyFunOpenTimeStamp() + LOGIC_CONFIG->GetBabyCfg().GetAwardSupBabyLimitTime()))
	{
		for (int baby_index = 0; baby_index < BABY_MAX_COUNT; ++baby_index)
		{
			if (m_param.baby_list[baby_index].baby_id < 0)
			{
				continue;
			}

			//// 共同培育
			//if (m_param.baby_list[baby_index].lover_uid != lover_id)
			//{
			//	continue;
			//}

			if (m_param.baby_list[baby_index].baby_id >= sup_baby_active_need_cfg.need_baby_id
				&& m_param.baby_list[baby_index].grade >= sup_baby_active_need_cfg.need_grade)
			{
				++sup_baby_active_has_num;
			}

			if (m_param.baby_list[baby_index].baby_id >= little_target_active_need_cfg.need_baby_id
				&& m_param.baby_list[baby_index].grade >= little_target_active_need_cfg.need_grade)
			{
				++little_target_active_has_num;
			}
		}

		// 大目标完成 小目标也算完成
		if (sup_baby_active_has_num >= sup_baby_active_need_cfg.need_num)
		{
			if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == m_param.sup_baby_award_flag)
			{
				this->SetSupBabyAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
			}

			if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == m_param.little_target_award_flag)
			{
				this->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
			}
		}

		// 小目标
		if (little_target_active_has_num >= little_target_active_need_cfg.need_num)
		{
			if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == m_param.little_target_award_flag)
			{
				this->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
			}
		}

	}

	this->SendSupBabyAwardFlag();

	//// 是否需要通知伴侣
	//if (!is_self)
	//{
	//	Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_id));
	//	if (nullptr != target_role)
	//	{
	//		// 大目标完成 小目标也算完成
	//		if (sup_baby_active_has_num >= sup_baby_active_need_cfg.need_num)
	//		{
	//			if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == target_role->GetBaby()->GetSupBabyAwardFlag())
	//			{
	//				target_role->GetBaby()->SetSupBabyAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
	//			}

	//			if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == target_role->GetBaby()->GetLittleTargetAwardFlag())
	//			{
	//				target_role->GetBaby()->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
	//			}
	//		}

	//		// 小目标
	//		if (little_target_active_has_num >= little_target_active_need_cfg.need_num)
	//		{
	//			if (Protocol::SCSupBabyAwardFlag::CANNOT_GET == target_role->GetBaby()->GetLittleTargetAwardFlag())
	//			{
	//				target_role->GetBaby()->SetLittleTargetAwardFlag(Protocol::SCSupBabyAwardFlag::CAN_GET);
	//			}
	//		}

	//		target_role->GetBaby()->SendSupBabyAwardFlag();
	//	}
	//}
}

void Baby::GiveSupBaby()
{
	// 给予
	ItemConfigData award_item(LOGIC_CONFIG->GetBabyCfg().GetSupBabyCardItem(), true, 1);
	m_role->GetKnapsack()->PutOrMail(award_item, PUT_REASON_SUP_BABY_AWARD);
}

void Baby::MailSupBaby()
{
	// 给予
	static MailContentParam reward_mail;
	reward_mail.Reset();

	const ItemBase *itembase = ITEMPOOL->GetItem(LOGIC_CONFIG->GetBabyCfg().GetSupBabyCardItem());
	int mail_reward_index = 0;
	if (nullptr != itembase)
	{
		reward_mail.item_list[mail_reward_index].item_id = LOGIC_CONFIG->GetBabyCfg().GetSupBabyCardItem();
		reward_mail.item_list[mail_reward_index].num = 1;
		reward_mail.item_list[mail_reward_index].is_bind = true;

		++mail_reward_index;
	}

	int length = SNPRINTF(reward_mail.contenttxt, sizeof(reward_mail.contenttxt), gamestring::g_sup_baby_create_succ);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, reward_mail);
	}
}

void Baby::GiveLittltTargetTitle()
{
	ItemConfigData award_item(LOGIC_CONFIG->GetBabyCfg().GetAwardTitleItem(), true, 1);
	m_role->GetKnapsack()->PutOrMail(award_item, PUT_REASON_LITTLE_TARGET_AWARD);
}

void Baby::SendSupBabyInfo()
{
	static Protocol::SCSupBabyInfo msg;

	msg.sup_baby_info.baby_id = m_param.sup_baby.baby_id;
	msg.sup_baby_info.grade = m_param.sup_baby.grade;
	msg.sup_baby_info.fight_flag = m_param.sup_baby.fight_flag;
	F_STRNCPY(msg.sup_baby_info.baby_name, m_param.sup_baby.baby_name, sizeof(msg.sup_baby_info.baby_name));

	SEND_TO_ROLE(m_role, msg);
}

void Baby::SendSupBabyAwardFlag()
{
	static Protocol::SCSupBabyAwardFlag msg;

	msg.little_target_award_flag = m_param.little_target_award_flag;
	msg.award_flag = m_param.sup_baby_award_flag;

	SEND_TO_ROLE(m_role, msg);
}

void Baby::GetSupBabyCurName(GameName &name)
{
	if (m_param.sup_baby.baby_id < 0)
	{
		memset(name, 0, sizeof(GameName));
		return;
	}

	F_STRNCPY(name, m_param.sup_baby.baby_name, sizeof(GameName));
}

int Baby::GetSupBabyID()
{
	return m_param.sup_baby.baby_id;
}

void Baby::SetSupBabyAwardFlag(short flag)
{
	m_param.sup_baby_award_flag = flag;
	return;
}

short Baby::GetSupBabyAwardFlag()
{
	return m_param.sup_baby_award_flag;
}

void Baby::SetLittleTargetAwardFlag(short flag)
{
	m_param.little_target_award_flag = flag;
	return;
}

short Baby::GetLittleTargetAwardFlag()
{
	return m_param.little_target_award_flag;
}

void Baby::CheckOpenFunc(int old_level, int new_level, int old_has_num, int new_has_num)
{
	CommonDataGlobal *role_common_global_data = GLOBAL_ROLE_MGR.GetCommonDataGlobal(m_role->GetUID());
	if (nullptr == role_common_global_data)
	{
		return;
	}

	if (role_common_global_data->GetBabyFunOpenTimeStamp() != 0)
	{
		return;
	}

	const FunOpenUnit *fun_open_cfg = LOGIC_CONFIG->GetJoinLimitConfig().GetFunOpenCfg(FUN_OPEN_TYPE_BABY);
	if (nullptr == fun_open_cfg)
	{
		return;
	}

	// 达到开启的限制的玩家
	if (new_level >= fun_open_cfg->role_level || new_has_num > 0)
	{
		if (old_level >= fun_open_cfg->role_level || old_has_num > 0) // 老玩家 时间戳1 
		{
			role_common_global_data->SetBabyFunOpenTimeStamp(1);
		}
		else  
		{
			role_common_global_data->SetBabyFunOpenTimeStamp(static_cast<unsigned int>(EngineAdapter::Instance().Time()));
		}
	}
}

int Baby::GetHasBabyNum()
{
	int has_baby_num = 0;

	for (int baby_index = 0; baby_index < BABY_MAX_COUNT; ++baby_index)
	{
		if (m_param.baby_list[baby_index].baby_id < 0)
		{
			continue;
		}

		++has_baby_num;
	}

	return has_baby_num;
}

void Baby::OnDivorce()
{
	if (m_param.sup_baby.baby_id >= 0)
	{
		this->BroadcastSupBaby();
	}
}

void Baby::OnRoleUpLevel(int old_level, int new_level)
{
	int has_num = this->GetHasBabyNum();
	this->CheckOpenFunc(old_level, new_level, has_num, has_num);
}