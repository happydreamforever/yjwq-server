#include "qingyuan.hpp"
#include "obj/character/role.h"
#include "other/qingyuan/qingyuanconfig.hpp"
#include "config/qingyuanshengdicconfig.h"
#include "config/logicconfigmanager.hpp"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"
#include "global/team/team.hpp"
#include "item/itempool.h"
#include "other/route/mailroute.hpp"
#include "world.h"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "servercommon/noticenum.h"
#include "global/offlineregister/offlineregistermanager.hpp"
#include "global/usercache/usercache.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/event/eventhandler.hpp"
#include "scene/speciallogic/worldspecial/specialhunyan.hpp"
#include "engineadapter.h"
#include "globalconfig/globalconfig.h"
#include "npc/transmit/fbmanager.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "protocal/msgchatmsg.h"
#include "chat/chatmanager.h"
#include "item/knapsack.h"
#include "friend/friendmanager.h"
#include "friend/teaminfo.hpp"
#include "other/capability/capability.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/globalrole/qingyuanglobal/qingyuanglobal.hpp"
#include "other/activedegree/activedegree.hpp"
#include "global/worldstatus2/worldstatus2.hpp"
#include "gameworld/config/sharedconfig/sharedconfig.h"

Qingyuan::Qingyuan() : m_role(NULL), m_is_in_couple_halo_effect(false), m_next_check_couple_halo_effect_time(0),
m_marry_type(MARRY_INVALID), m_lover_id(0), m_shici_type(SHICI_INVALID), m_marry_req_id(0), m_is_sure(false), m_yuyue_hunyan_type(0)
{
	memset(m_halo_level_list, 0, sizeof(m_halo_level_list));
}

Qingyuan::~Qingyuan()
{

}

void Qingyuan::Init(Role *role, const QingyuanParam &qy_param)
{
	m_role = role;
	m_param = qy_param;

	// 同步伴侣的购买副本次数
	if (m_role->GetLoverUid() > 0)
	{
		UserCacheNode *lover_target_cache = UserCacheManager::Instance().GetUserNode(m_role->GetLoverUid());
		if (NULL != lover_target_cache)
		{
			if (m_role->GetCommonDataParam()->hunyan_buy_fb_join_times < lover_target_cache->hunyan_buy_fb_join_times)
			{
				m_role->GetCommonDataParam()->hunyan_buy_fb_join_times = lover_target_cache->hunyan_buy_fb_join_times;
			}
		}

		// 有伴侣的重置婚宴进度
		this->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_WEDDING_YUYUE);
	}

	if (0 == m_param.task_info_count)
	{
		this->ResetQingYuanShengDi(true);
	}
}

void Qingyuan::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		m_param.is_fetch_bless_reward = 0;
		m_param.today_yanhui_get_diamonds = 0;
		m_param.today_yanhui_get_hunjie_stuffs = 0;
		m_param.today_yanhui_get_other_stuffs = 0;
		m_param.today_yanhui_get_exps = 0;
		m_param.today_hunyan_gather_day_max_stuff_num = 0;
		m_param.join_fb_times = 0;
		m_param.today_tuodan_times = 0;
		m_param.today_hunyan_open_times = 0;
		m_param.today_hunyan_join_times = 0;
		m_param.today_saxianhua_times = 0;
		m_param.uplevel_day_times = 0;
		m_param.today_hunyan_be_zhufu_max_stuff_num = 0;
		m_param.today_hunyan_zhufu_max_stuff_num = 0;

		m_param.is_today_marry_req_succ = 0;
		m_param.wedding_yuyue_seq = -1;
		m_param.is_have_hunyan_times = 1;

		// 同步伴侣的购买副本次数
		UserCacheNode *lover_target_cache = UserCacheManager::Instance().GetUserNode(m_role->GetLoverUid());
		if (NULL != lover_target_cache)
		{
			if(lover_target_cache->last_buy_hunyan_fb_times_dayid != now_dayid)  // 伴侣最后购买婚宴副本次数的dayid不是今天的，需要清零
			{
				m_role->GetCommonDataParam()->hunyan_buy_fb_join_times = 0;
			}
			else
			{
				// 同步伴侣的购买副本次数
				UserCacheNode *lover_target_cache = UserCacheManager::Instance().GetUserNode(m_role->GetLoverUid());
				if (NULL != lover_target_cache)
				{
					m_role->GetCommonDataParam()->hunyan_buy_fb_join_times = lover_target_cache->hunyan_buy_fb_join_times;
				}
			}

			// 有伴侣的重置婚宴进度
			this->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_WEDDING_YUYUE);
		}

		this->SendBaseFBInfo();

		//限时礼包
		{
			m_param.cur_time_limit_gift_buy_seq = 0;
			this->SendTimeLimitGiftInfo();
		}
	}

	this->SendWeddingRoleInfo();
	this->SendWeddingYuYueFlag();
	this->SendMarryInfo();
	this->ResetQingYuanShengDi();
}

void Qingyuan::OnRoleLogin()
{
	if (0 == m_param.is_have_hunyan_times && m_param.hunyan_type > YUYUE_HUNYAN_INVALUE)
	{
		char seq = WorldStatus2::Instance().GetWeedingYuYueSeqByUID(m_role->GetUID());
		if (seq < 0 || seq >= WEDDING_YUYUE_TIME_MAX)
		{
			m_param.cur_marry_stauts = QINGYUAN_MARRY_STATUS_INVAILD;
			m_param.is_hunyan_fb_already_open = 0;
			m_param.wedding_yuyue_seq = -1;
			return;
		}

		unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		unsigned int zero_time = static_cast<unsigned int>(GetZeroTime(now));

		const WeddingYuYueTimeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTimeBySeq(seq);
		if (NULL != cfg_item)
		{
			if (now <= zero_time + cfg_item->begin_time)
			{
				m_param.cur_marry_stauts = QINGYUAN_MARRY_STATUS_INVITE_GUESTS;
			}
			else if (now <= zero_time + cfg_item->end_time)
			{
				m_param.cur_marry_stauts = QINGYUAN_MARRY_STATUS_WEDDING;
			}
			else
			{
				m_param.cur_marry_stauts = QINGYUAN_MARRY_STATUS_INVAILD;
				m_param.is_hunyan_fb_already_open = 0;
				m_param.wedding_yuyue_seq = -1;
			}
		}
	}

	QingyuanGlobal *qingyuan_global = GlobalRoleManager::Instance().GetQingyuanGlobal(m_role->GetUID());
	if (nullptr != qingyuan_global)
	{
		int openserver_day = 0;
		int buy_seq = 0;

		if (qingyuan_global->GetTimeLimitGiftNeedNotice(&openserver_day, &buy_seq))
		{
			qingyuan_global->SetQingyuanTimeLimitGiftNoticeFlag(0, 0);

			Protocol::SCQingyuanTimeLimitGiftRemindInfo tlgri;

			tlgri.openserver_day = openserver_day;
			tlgri.buy_seq = static_cast<short>(buy_seq);
			tlgri.is_open_panel = 0;

			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&tlgri, sizeof(tlgri));
		}
	}

	this->SendTimeLimitGiftInfo();
}

void Qingyuan::SendMarryInfo()
{
	static Protocol::SCMarryInfo pro;
	pro.today_putong_hunyan_times = m_role->GetCommonDataParam()->today_putong_hunyan_times;
	pro.today_total_open_hunyan_times = m_param.today_hunyan_open_times;
	pro.has_marry_hunli_type_flag = m_param.has_marry_huili_type_flag;

	if (FBManager::Instance().IsHunyanRunning(m_role))
	{
		pro.can_open_hunyan = 0;
	}
	else
	{
		pro.can_open_hunyan = m_param.can_open_hunyan;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&pro, sizeof(pro));
}

void Qingyuan::SendQingYuanShengDiInfo()
{
	Protocol::SCQingYuanShengDiTaskInfo pro;
	pro.is_fetched_task_other_reward = (char)m_param.is_fetched_task_other_reward;
	pro.lover_is_all_task_complete = 0;

	QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetLoverUid());
	if (NULL != qy_blobal)
	{
		pro.lover_is_all_task_complete = (char)qy_blobal->GetIsAllTaskComplete();
	}

	pro.task_count = m_param.task_info_count;
	memcpy(pro.task_info_list, m_param.task_info_list, sizeof(pro.task_info_list));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&pro, sizeof(pro));
}

void Qingyuan::ResetQingYuanShengDi(bool is_init)
{
	m_param.is_fetched_task_other_reward = 0;
	m_param.task_info_count = 0;
	memset(m_param.task_info_list, 0, sizeof(m_param.task_info_list));

	int task_id_list[QING_YUAN_SHENG_DI_TASK_MAX_COUNT] = { 0 };

	int marry_level = 0;
	QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
	if (NULL != qy_blobal)
	{
		qy_blobal->SetIsAllTaskComplete(0);
		marry_level = qy_blobal->GetMarryLevel();
	}

	m_param.task_info_count = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskList(marry_level, task_id_list, QING_YUAN_SHENG_DI_TASK_MAX_COUNT);
	if (m_param.task_info_count > QING_YUAN_SHENG_DI_TASK_MAX_COUNT)
	{
		m_param.task_info_count = QING_YUAN_SHENG_DI_TASK_MAX_COUNT;
	}

	for (int i = 0; i < m_param.task_info_count; i++)
	{
		m_param.task_info_list[i].task_id = (unsigned short)task_id_list[i];
	}

	if (!is_init)
	{
		this->SendQingYuanShengDiInfo();
	}
}

void Qingyuan::OnQingYuanShengDiFecthTaskReward(int task_index)
{
	if (task_index < 0 || task_index >= QING_YUAN_SHENG_DI_TASK_MAX_COUNT)
	{
		return;
	}

	QingYuanShengDiTask &info = m_param.task_info_list[task_index];

	if (0 == info.task_id || 0 != info.is_fetched_reward)
	{
		m_role->NoticeNum(errornum::EN_QING_YUAN_SHENG_DI_TASK_FETCHED);
		return;
	}

	const QYSDTaskCfg *cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskCfg(info.task_id);
	if (NULL == cfg || info.param < cfg->param1)
	{
		m_role->NoticeNum(errornum::EN_QING_YUAN_SHENG_DI_TASK_NOT_COMPLETE);
		return;
	}

	int item_count = 0;
	const ItemConfigData *item_list = NULL;
	if (MALE == m_role->GetSex())
	{
		item_count = cfg->male_item_count;
		item_list = cfg->male_reward_item_list;
	}
	else
	{
		item_count = cfg->female_item_count;
		item_list = cfg->female_reward_item_list;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(item_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	info.is_fetched_reward = 1;

	if (cfg->reward_exp > 0)
	{
		m_role->AddExp(cfg->reward_exp, "");
	}

	if (item_count > 0)
	{
		m_role->GetKnapsack()->PutList(item_count, item_list, PUT_REASON_QING_YUAN_SHENG_DI);
	}

	this->SendQingYuanShengDiInfo();
}

void Qingyuan::OnQingYuanShengDiFecthOtherReward()
{
	if (0 != m_param.is_fetched_task_other_reward)
	{
		m_role->NoticeNum(errornum::EN_QING_YUAN_SHENG_DI_TASK_FETCHED);
		return;
	}

	for (int i = 0; i < m_param.task_info_count && i < QING_YUAN_SHENG_DI_TASK_MAX_COUNT; i++)
	{
		QingYuanShengDiTask &info = m_param.task_info_list[i];
		const QYSDTaskCfg *cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskCfg(info.task_id);
		if (NULL == cfg || info.param < cfg->param1)
		{
			m_role->NoticeNum(errornum::EN_QING_YUAN_SHENG_DI_TASK_NOT_COMPLETE);
			return;
		}
	}

	QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetLoverUid());
	if (NULL == qy_blobal || 0 == qy_blobal->GetIsAllTaskComplete())
	{
		m_role->NoticeNum(errornum::EN_QING_YUAN_SHENG_DI_TASK_NOT_COMPLETE);
		return;
	}

	int item_count = 0;
	const ItemConfigData *item_list = NULL;

	const QYSDOtherCfg *other_cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDOtherCfg();
	if (MALE == m_role->GetSex())
	{
		item_count = other_cfg->male_item_count;
		item_list = other_cfg->male_reward_item_list;
	}
	else
	{
		item_count = other_cfg->female_item_count;
		item_list = other_cfg->female_reward_item_list;
	}

	if (item_count > 0 && NULL != item_list)
	{
		if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(item_count))
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
			return;
		}

		m_param.is_fetched_task_other_reward = 1;

		m_role->GetKnapsack()->PutList(item_count, item_list, PUT_REASON_QING_YUAN_SHENG_DI);

		this->SendQingYuanShengDiInfo();
	}
}

void Qingyuan::OnQingYuanShengDiKillMonster(int task_type, int monster_id)
{
	bool is_change = false;
	int complete_count = 0;

	for (int i = 0; i < m_param.task_info_count; i++)
	{
		QingYuanShengDiTask &info = m_param.task_info_list[i];
		const QYSDTaskCfg *cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskCfg(info.task_id);
		if (NULL == cfg || info.param >= cfg->param1)
		{
			complete_count++;
			continue;
		}

		if (cfg->task_type == task_type || (QYSD_TASK_TYPE_MONSTER_ID == cfg->task_type && cfg->param2 == monster_id))
		{
			info.param++;
			is_change = true;

			if (info.param >= cfg->param1)
			{
				complete_count++;
				m_role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_QINGYUAN_SHENGDI);
			}
				
		}
	}

	if (is_change)
	{
		if (complete_count >= m_param.task_info_count)
		{
			QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
			if (NULL != qy_blobal)
			{
				qy_blobal->SetIsAllTaskComplete(1);
			}

			Role *lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
			if (NULL != lover)
			{
				lover->GetQingyuan()->SendQingYuanShengDiInfo();
			}
		}
		this->SendQingYuanShengDiInfo();
	}
}

void Qingyuan::OnQingYuanShengDiGether(int gather_id)
{
	bool is_change = false;
	int complete_count = 0;

	for (int i = 0; i < m_param.task_info_count; i++)
	{
		QingYuanShengDiTask &info = m_param.task_info_list[i];
		const QYSDTaskCfg *cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskCfg(info.task_id);
		if (NULL == cfg || info.param >= cfg->param1)
		{
			complete_count++;
			continue;
		}

		if (QYSD_TASK_TYPE_GATHER == cfg->task_type || (QYSD_TASK_TYPE_GATHER_ID == cfg->task_type && cfg->param2 == gather_id))
		{
			info.param++;
			is_change = true;

			if (info.param >= cfg->param1) 
			{
				complete_count++;
				m_role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_QINGYUAN_SHENGDI);
			}
			
		}
	}

	if (is_change)
	{
		if (complete_count >= m_param.task_info_count)
		{
			QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
			if (NULL != qy_blobal)
			{
				qy_blobal->SetIsAllTaskComplete(1);
			}

			Role *lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
			if (NULL != lover)
			{
				lover->GetQingyuan()->SendQingYuanShengDiInfo();
			}
		}
		this->SendQingYuanShengDiInfo();
	}
}

void Qingyuan::OnQingYuanShengDiSkipTask()
{
	const QYSDOtherCfg *other_cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDOtherCfg();
	if (NULL != other_cfg)
	{
		if (m_role->GetLevel() < other_cfg->skip_task_limit_level)
		{
			return;
		}

		int complete_count = 0;
		for (int i = 0; i < m_param.task_info_count && i < QING_YUAN_SHENG_DI_TASK_MAX_COUNT; i++)
		{
			QingYuanShengDiTask &info = m_param.task_info_list[i];
			const QYSDTaskCfg *cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskCfg(info.task_id);
			if (NULL != cfg && info.param >= cfg->param1)
			{
				++complete_count;
			}
		}

		if (complete_count >= m_param.task_info_count || complete_count >= QING_YUAN_SHENG_DI_TASK_MAX_COUNT)
		{
			return;
		}

		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(other_cfg->skip_task_consume * (m_param.task_info_count - complete_count), "Skip QingYuanShengDiTask"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		for (int i = 0; i < m_param.task_info_count && i < QING_YUAN_SHENG_DI_TASK_MAX_COUNT; i++)
		{
			QingYuanShengDiTask &info = m_param.task_info_list[i];
			const QYSDTaskCfg *cfg = LOGIC_CONFIG->GetQinYuanShengDiCfg().GetQYSDTaskCfg(info.task_id);
			if (NULL != cfg)
			{
				info.param = cfg->param1;
				this->OnQingYuanShengDiFecthTaskReward(i);
				m_role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_QINGYUAN_SHENGDI);
			}
		}

		QingyuanGlobal *qy_blobal = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
		if (NULL != qy_blobal)
		{
			qy_blobal->SetIsAllTaskComplete(1);
		}

		Role *lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
		if (NULL != lover)
		{
			lover->GetQingyuan()->SendQingYuanShengDiInfo();
		}

		this->SendQingYuanShengDiInfo();
	}
}

void Qingyuan::AddBlessDays()
{
	if (!m_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_CLOSE_BETA_HAS_NOT_MARRY);
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	int my_bless_days = m_role->GetQingyuan()->GetBlessDays();
	int lover_bless_days = 0;
	UserID lover_uid = IntToUid(m_role->GetLoverUid());

	OfflineRegisterManager::Instance().OnGetQingyuanBlessDays(lover_uid, &lover_bless_days);

	int differ_bless_days = 0;
	//int max_bless_days = 0;
	bool is_lover_min = false;

	if(my_bless_days <= lover_bless_days)
	{
		differ_bless_days = lover_bless_days - my_bless_days;
		//max_bless_days = lover_bless_days;
	}
	else
	{
		differ_bless_days = my_bless_days - lover_bless_days;
		is_lover_min = true;
		//max_bless_days = my_bless_days;
	}

	const int bless_price_gold = LOGIC_CONFIG->GetQingyuanCfg().getQingyuanBlessPriceGold();
	int per_day_price = (int)ceil((float)(bless_price_gold / (2*QINGYUAN_ADD_BLESS_DAYS_PER)));

	int need_gold = 0;
	if (0 == my_bless_days && 0 == lover_bless_days)
	{
		my_bless_days = QINGYUAN_ADD_BLESS_DAYS_PER;
		lover_bless_days = QINGYUAN_ADD_BLESS_DAYS_PER;
		need_gold = bless_price_gold;
	}
	else if (my_bless_days == lover_bless_days)
	{
		m_role->NoticeNum(errornum::EN_MARRY_BLESS_DAYS_EQUAL);
		return;
	}
	else
	{
		if (differ_bless_days >= QINGYUAN_ADD_BLESS_DAYS_PER)
		{
			need_gold = per_day_price * QINGYUAN_ADD_BLESS_DAYS_PER;
			if (is_lover_min)
			{
				lover_bless_days += QINGYUAN_ADD_BLESS_DAYS_PER;
			}
			else
			{
				my_bless_days += QINGYUAN_ADD_BLESS_DAYS_PER;
			}
		}
		else
		{
			need_gold = per_day_price * differ_bless_days;
			if (is_lover_min)
			{
				lover_bless_days += differ_bless_days;
			}
			else
			{
				my_bless_days += differ_bless_days;
			}
		}
	}

	if (!knapsack->GetMoney()->AllGoldMoreThan(need_gold))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (knapsack->GetMoney()->UseGold(need_gold, "honeymoonbless"))
	{
		Role *lover_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(lover_uid);
		if (NULL == lover_target_role)
		{
			OfflineRegisterManager::Instance().OnQingyuanBlessDaysChange(lover_uid, lover_bless_days);
		}
		else
		{
			lover_target_role->GetQingyuan()->SetBlessDays(lover_bless_days);
		}

		m_role->GetQingyuan()->SetBlessDays(my_bless_days);
	}

	this->SendBlessInfo();
	m_role->NoticeNum(noticenum::NT_MARRY_HONEYMOON_ADD_DAYS_SUCC);

	// 日志
	GameName lover_name;
	m_role->GetLoverName(lover_name);
	gamelog::g_log_marry.printf(LL_INFO, "AddBlessDays::user[%d, %s], lover user[%d, %s], Gold[%d] Per_day_price_gold[%d],AddBlessDays_Succ",
		m_role->GetUID(), m_role->GetName(),m_role->GetLoverUid(), lover_name, need_gold, per_day_price);
}

void Qingyuan::GetInitParam(QingyuanParam *qy_param)
{
	*qy_param = m_param;
}

void Qingyuan::Update(unsigned int now_second)
{
	this->CheckCoupleHaloEffect(now_second);
}

void Qingyuan::MarryReq(int hunli_type, int target_uid)//求婚
{
	if (0 == target_uid)
	{
		return;
	}

	// 检查钻石
	const QingyuanHunliTypeConfig *hunli_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunliTypeConfig(hunli_type);
	if (NULL != hunli_cfg)
	{
		if (hunli_cfg->need_bind_gold != 0)
		{
			if (!m_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(hunli_cfg->need_bind_gold))
			{
				m_role->NoticeNum(errornum::EN_BIND_GOLD_NOT_ENOUGH);
				return;
			}
		}

		if (hunli_cfg->need_gold != 0)
		{
			if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(hunli_cfg->need_gold))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}
	}

	Role *marry_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(target_uid));
	if (NULL == marry_target_role)
	{
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	if (m_role->GetFriendManager()->GetFriendIntimacy(marry_target_role->GetUserId()) < other_cfg.marry_limit_intimacy)
	{
		m_role->NoticeNum(errornum::EN_MARRY_INTIMACY_NOT_ENOUGH);
		return;
	}

	if (m_role->GetSex() == marry_target_role->GetSex())
	{
		m_role->NoticeNum(errornum::EN_MARRY_MUST_DIFFERENT_SEX_IN_TEAM);
		return;
	}

	if (m_role->IsMarry() || marry_target_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_HAS_BEEN_MARRY);
		return;
	}

	if (m_role->GetLevel() < other_cfg.marry_limit_level || marry_target_role->GetLevel() < other_cfg.marry_limit_level)//等级限制
	{
		m_role->NoticeNum(errornum::EN_MARRY_LEVEL_NOT_ENOUGH);
		return;
	}
	
	if (GetDayIndex(m_role->GetLastDivorceTime(), EngineAdapter::Instance().Time()) < other_cfg.remarry_limit_days)//时间限制
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_REMARRY_DAYS_LIMIT);
		return;
	}

	if (GetDayIndex(marry_target_role->GetLastDivorceTime(), EngineAdapter::Instance().Time()) < other_cfg.remarry_limit_days)//时间限制
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_ANOTHER_REMARRY_LIMIT_DAYS);
		return;
	}

	m_role->NoticeNum(noticenum::NT_MARRY_REQ_SUCC);
	marry_target_role->GetQingyuan()->SetMarrReqUid(m_role->GetUID());

	static Protocol::SCMarryReqRoute mrr;
	mrr.hunli_type = hunli_type;
	mrr.req_uid = UidToInt(m_role->GetUserId());
	m_role->GetName(mrr.req_name);
	EngineAdapter::Instance().NetSend(marry_target_role->GetNetId(), (const char*)&mrr, sizeof(mrr));
}

void Qingyuan::MarryRet(int hunli_type, int req_uid, bool is_accept)
{
	if (hunli_type < 0 || hunli_type >= QINGYUAN_HUNLI_MAX_TYPE) return;

	const QingyuanHunliTypeConfig *hunli_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunliTypeConfig(hunli_type);
	if (NULL == hunli_cfg)
	{
		return;
	}

	Role *marry_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(req_uid));
	if (NULL == marry_target_role)
	{
		this->ResetAllData();
		if (is_accept) m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	if (req_uid != m_param.marry_req_uid)
	{
		return;
	}

	if (m_role->GetSex() == marry_target_role->GetSex())
	{
		m_role->NoticeNum(errornum::EN_MARRY_MUST_DIFFERENT_SEX_IN_TEAM);
		return;
	}

	if (m_role->IsMarry() || marry_target_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_HAS_BEEN_MARRY);
		return;
	}

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	if (m_role->GetLevel() < other_cfg.marry_limit_level || marry_target_role->GetLevel() < other_cfg.marry_limit_level)//检查等级
	{
		m_role->NoticeNum(errornum::EN_MARRY_LEVEL_NOT_ENOUGH);
		return;
	}

	if (m_role->GetFriendManager()->GetFriendIntimacy(marry_target_role->GetUserId()) < other_cfg.marry_limit_intimacy)//结婚的亲密度限制
	{
		m_role->NoticeNum(errornum::EN_MARRY_INTIMACY_NOT_ENOUGH);
		return;
	}

	if (GetDayIndex(m_role->GetLastDivorceTime(), EngineAdapter::Instance().Time()) < other_cfg.remarry_limit_days)//自己再婚间隔
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_REMARRY_DAYS_LIMIT);
		return;
	}

	if (GetDayIndex(marry_target_role->GetLastDivorceTime(), EngineAdapter::Instance().Time()) < other_cfg.remarry_limit_days)//求婚者再婚间隔
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_ANOTHER_REMARRY_LIMIT_DAYS);
		return;
	}

	if (is_accept)
	{
		//暂时记录下对象的id,发起者id，结婚类型
		m_lover_id = req_uid;
		m_marry_req_id = req_uid;
		m_marry_type = hunli_type;
		//设置对方数据
		marry_target_role->GetQingyuan()->SetLoverId(m_role->GetUID());
		marry_target_role->GetQingyuan()->SetMarryReqId(req_uid);
		marry_target_role->GetQingyuan()->SetMarryType(hunli_type);

		Protocol::SCIsAcceptMarry am;
		am.is_accept = 1;
		EngineAdapter::Instance().NetSend(marry_target_role->GetNetId(), (const char*)&am, sizeof(am));

		{
			// 日志
			gamelog::g_log_marry.printf(LL_INFO, "MarryRet::user[%d, %s], target_user[%d, %s], marry_succ",
				m_role->GetUID(), m_role->GetName(), marry_target_role->GetUID(), marry_target_role->GetName());
		}
	}
	else
	{
		//拒绝就清空两个人的所有数据
		this->ResetAllData();
		marry_target_role->GetQingyuan()->ResetAllData();

		Protocol::SCIsAcceptMarry am;
		am.is_accept = 0;
		EngineAdapter::Instance().NetSend(marry_target_role->GetNetId(), (const char*)&am, sizeof(am));
	}
}

void Qingyuan::MarryNotice(Role * marry_target)
{	
	if (NULL == marry_target) return;

	Role * role_male = NULL;
	Role * role_female = NULL;

	if (MALE == marry_target->GetSex())
	{
		role_male = marry_target;
		role_female = m_role;
	}
	else
	{
		role_male = m_role;
		role_female = marry_target;
	}

	if (NULL == role_male || NULL == role_female)
	{
		return;
	}

	static Protocol::SCMarryNotic pro;
	pro.uid1 = role_male->GetUID();
	role_male->GetName(pro.name1);
	pro.avator_timestamp1 = role_male->GetAvatarTimeStamp();
	pro.prof1 = role_male->GetProf();

	pro.uid2 = role_female->GetUID();
	role_female->GetName(pro.name2);
	pro.avator_timestamp2 = role_female->GetAvatarTimeStamp();
	pro.prof2 = role_female->GetProf();

	pro.server_marry_times = WorldStatus::Instance().GetCommonData().marry_all_times;
	
	World::GetInstWorld()->SendToAllGateway((const char*)&pro, sizeof(pro));
}

void Qingyuan::SendMarryZhuhe(int uid, int type)
{
	if (WorldStatus::Instance().GetCommonData().marry_zhufu_count <= 0)
	{
		return;
	}

	WorldStatus::Instance().GetCommonData().marry_zhufu_count --;

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	Role * target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(uid));
	if (NULL == target_role) return;

	Role * target_role_lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(target_role->GetLoverUid()));
	if (NULL == target_role_lover) return;

	static char buff[1024]; memset(buff, 0, sizeof(buff));

	Protocol::CSChannelChat *cc = (Protocol::CSChannelChat *)buff;
	cc->channel_type = chatdef::CHANNEL_TYPE_WORLD;
	
	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	if (Protocol::MARRY_ZHUHE_TYPE0 == type)
	{
		m_role->GetKnapsack()->PutOrMail(other_cfg.marry_zhufu_fetch_item, PUT_REASON_MARRY_ZHUFU_REWARD);
		int rand_str = rand() % 3;
		if (0 == rand_str)
		{
			cc->msg_length = SNPRINTF(buff + sizeof(Protocol::CSChannelChat), sizeof(buff) - sizeof(Protocol::CSChannelChat), gamestring::g_marry_zhufu1);
		}
		else if(1 == rand_str)
		{
			cc->msg_length = SNPRINTF(buff + sizeof(Protocol::CSChannelChat), sizeof(buff) - sizeof(Protocol::CSChannelChat), gamestring::g_marry_zhufu2);
		}
		else if(2 == rand_str)
		{
			cc->msg_length = SNPRINTF(buff + sizeof(Protocol::CSChannelChat), sizeof(buff) - sizeof(Protocol::CSChannelChat), gamestring::g_marry_zhufu3);
		}
	}
	else if(Protocol::MARRY_ZHUHE_TYPE1 == type)
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(other_cfg.marry_songhua_consume_glod, "SendMarryZhuhe_Songhua"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		m_role->GetKnapsack()->Put(other_cfg.marry_songhua_fetch_item, PUT_REASON_MARRY_SONGHUA_REWARD);

		target_role->GetFriendManager()->AddAllCharm(other_cfg.marry_songhua_fetch_meili);
		target_role_lover->GetFriendManager()->AddAllCharm(other_cfg.marry_songhua_fetch_meili);
		
		cc->msg_length = SNPRINTF(buff + sizeof(Protocol::CSChannelChat), sizeof(buff) - sizeof(Protocol::CSChannelChat), gamestring::g_marry_songhua);
	}

	if (0 == cc->msg_length)
	{
		return;
	}

	// 传闻太烦人了，屏蔽
	//ChatManager::Instance().OnChannelChat(m_role, cc, cc->msg_length + sizeof(Protocol::CSChannelChat));
	
	Protocol::SCMarryZhuheShou pro_shou;
	pro_shou.uid = m_role->GetUID();
	m_role->GetName(pro_shou.name);
	pro_shou.type = type;

	EngineAdapter::Instance().NetSend(target_role->GetNetId(), (const char*)&pro_shou, sizeof(pro_shou));
	EngineAdapter::Instance().NetSend(target_role_lover->GetNetId(), (const char*)&pro_shou, sizeof(pro_shou));
}

void Qingyuan::GiveMarryReward(int hunli_type)
{
	if (hunli_type < 0 || hunli_type >= QINGYUAN_HUNLI_MAX_TYPE) return;

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	const QingyuanHunliTypeConfig * hunli_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunliTypeConfig(hunli_type);
	if (NULL == hunli_cfg) return;

	static MailContentParam contentparam; contentparam.Reset();
	int index = 0;

	// 称号
	//m_role->GetTitleManager()->AddTitle(hunli_cfg->title_id, true, true, true, true);

	// 发婚戒
	if (0 == this->GetMarryCount())
	{
		const ItemBase *item_base = ITEMPOOL->GetItem(other_cfg.hunjie_item.item_id);
		if (NULL != item_base)
		{
			contentparam.item_list[index].item_id = other_cfg.hunjie_item.item_id;
			contentparam.item_list[index].num = other_cfg.hunjie_item.num;
			contentparam.item_list[index].is_bind = (other_cfg.hunjie_item.is_bind) ? 1 : 0;
			contentparam.item_list[index].invalid_time = item_base->CalInvalidTime();
			contentparam.item_list[index].has_param = 1;
			contentparam.item_list[index].param_data.star_level = 1; //默认1

			index++;
		}
	}
	
	// 每种婚礼奖励一次
	int old_has_marry_huili_flag = m_param.has_marry_huili_type_flag;

	bool has_marry_hunli_type = ((m_param.has_marry_huili_type_flag & (1 << hunli_type)) != 0);
	if (!has_marry_hunli_type)
	{
		// 奖励物品
		for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; i++)
		{
			if (index >= MAX_ATTACHMENT_ITEM_NUM) break;
			if (0 != hunli_cfg->reward_item_list[i].item_id && 0 != hunli_cfg->reward_item_list[i].num)
			{
				contentparam.item_list[index].item_id = hunli_cfg->reward_item_list[i].item_id;
				contentparam.item_list[index].num = hunli_cfg->reward_item_list[i].num;
				contentparam.item_list[index].is_bind = hunli_cfg->reward_item_list[i].is_bind;

				index++;
			}
		}

		m_param.has_marry_huili_type_flag |= (1 << hunli_type);
	}
	
	this->AddMarryCount();

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_qingyuan_marry_reward_content);	

	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	}

	this->SendMarryInfo();

	gamelog::g_log_qingyuan.printf(LL_INFO, "Qingyuan::GiveMarryReward User[%d %s] old_has_marry_huili_flag[%d] now_has_marry_hunli_flag[%d]",
		m_role->GetUID(), m_role->GetName(), old_has_marry_huili_flag, m_param.has_marry_huili_type_flag);
}

void Qingyuan::DivorceReq(int is_forced_divorce)
{
	if (!m_role->IsMarry())
	{
		m_role->NoticeNum(errornum::EN_MARRY_NOT_MARRIED);
		return;
	}

	if (FBManager::Instance().IsHunyanRunning(m_role))
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_DIVORCE_LIMIT);
		return;
	}

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();

	unsigned int last_marry_time = m_role->GetLastMarryTime();
	//int day_index = GetDayIndex(last_marry_time, EngineAdapter::Instance().Time());
	//if (day_index < other_cfg.divorce_limit_days)
	//{
	//	m_role->NoticeNum(errornum::EN_QINGYUAN_DIVORCE_DAYS_LIMIT);
	//	return;
	//}

	if ((EngineAdapter::Instance().Time() - last_marry_time) < other_cfg.divorce_limit_second)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_DIVORCE_HALF_DAY_LIMIT);
		return;
	}

	if (is_forced_divorce)
	{
		// 强制离婚
		if (m_role->GetKnapsack()->IsLock())
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
			return;
		}

		//判断对方是否在线 如果在线强制离婚扣除元宝...屏蔽，不需要花费元宝
		{
			//UserID target_userid = IntToUid(m_role->GetLoverUid());
			//Role *target = World::GetInstWorld()->GetSceneManager()->GetRole(target_userid);
			//if (nullptr != target)
			//{
			//	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(other_cfg.divorce_coin_cost))
			//	{
			//		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			//		return;
			//	}

			//	m_role->GetKnapsack()->GetMoney()->UseGold(other_cfg.divorce_coin_cost, "Divorce");
			//}
		}
		
		{
			//发离婚的邮件和传闻
			{
				GameName lover_name = {0};
				m_role->GetLoverName(lover_name);
				{
					//邮件发给自己
					static MailContentParam contentparam; contentparam.Reset();

					int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_qingyuan_divorce_mail_subject);
					int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_qingyuan_divorce_mail_content, lover_name);

					if (length1 > 0 && length2 > 0)
					{
						MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}

				{
					// 邮件发给伴侣
					static MailContentParam contentparam; contentparam.Reset();

					int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_qingyuan_divorce_mail_subject);
					int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_qingyuan_divorce_mail_content, m_role->GetName());

					if (length1 > 0 && length2 > 0)
					{
						MailRoute::MailToUser(IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, contentparam);
					}
				}

				{
					// 传闻
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_qingyuan_divorce_notice, m_role->GetName(), lover_name);
					if (length > 0) 
					{
						World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
					}
				}

				//日志
				gamelog::g_log_marry.printf(LL_INFO, "DivorceReq::user[%d, %s] lover_user[%d, %s] divorce_succ", m_role->GetUID(), m_role->GetName(), m_role->GetLoverUid(), lover_name);
			}

			//设置离婚
			{
				Protocol::SCMarryInformation di;
				memset(di.lover_name, 0 ,sizeof(di.lover_name));
				di.lover_uid = 0;	
				EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&di, sizeof(di));

				unsigned int last_divorce_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
				UserID target_userid = IntToUid(m_role->GetLoverUid());
				Role *target = World::GetInstWorld()->GetSceneManager()->GetRole(target_userid);
				if (NULL != target)
				{
					EngineAdapter::Instance().NetSend(target->GetNetId(), (const char*)&di, sizeof(di));
					target->GetQingyuan()->OnDivorce(last_divorce_time);
				}
				else
				{
					OfflineRegisterManager::Instance().OnDivorceReq(target_userid, last_divorce_time);
				}

				this->OnDivorce(last_divorce_time);
			}
		}

		return;
	}

	int lover_uid = m_role->GetLoverUid();
	
	Role *divorce_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_uid));
	if (NULL == divorce_target_role)
	{
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	m_role->NoticeNum(noticenum::NT_DIVORCE_REQ_SUCC);

	static Protocol::SCDivorceReqRoute drr;
	drr.req_uid = UidToInt(m_role->GetUserId());
	m_role->GetName(drr.req_name);

	EngineAdapter::Instance().NetSend(divorce_target_role->GetNetId(), (const char*)&drr, sizeof(drr));

	return;
}

void Qingyuan::DivorceRet(int req_uid, bool is_accept)
{
	int lover_uid = m_role->GetLoverUid();

	if (0 == req_uid || lover_uid != req_uid)
	{
		return;
	}

	Role *divorce_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_uid));
	if (NULL == divorce_target_role)
	{
		if (is_accept) m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	if (is_accept)
	{
		//发离婚的邮件和传闻
		{
			GameName lover_name = {0};
			m_role->GetLoverName(lover_name);
			{
				// 邮件发给自己
				static MailContentParam contentparam; contentparam.Reset();

				int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_qingyuan_divorce_mail_subject);
				int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_qingyuan_divorce_mail_content, lover_name);

				if (length1 > 0 && length2 > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}

			{
				// 邮件发给伴侣
				static MailContentParam contentparam; contentparam.Reset();

				int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_qingyuan_divorce_mail_subject);
				int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_qingyuan_divorce_mail_content, m_role->GetName());

				if (length1 > 0 && length2 > 0)
				{
					MailRoute::MailToUser(IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}

			{
				// 传闻
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_qingyuan_divorce_notice, m_role->GetName(), lover_name);
				if (length > 0) 
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}

			//日志
			gamelog::g_log_marry.printf(LL_INFO, "DivorceReq::user[%d, %s] lover_user[%d, %s] divorce_succ", m_role->GetUID(), m_role->GetName(), m_role->GetLoverUid(), lover_name);
		}

		// 设置离婚
		{
			unsigned int last_divorce_time = static_cast<unsigned int>(EngineAdapter::Instance().Time());
			UserID target_userid = IntToUid(m_role->GetLoverUid());
			Role *target = World::GetInstWorld()->GetSceneManager()->GetRole(target_userid);
			if (NULL != target)
			{
				target->GetQingyuan()->OnDivorce(last_divorce_time);
			}
			else
			{
				OfflineRegisterManager::Instance().OnDivorceReq(target_userid, last_divorce_time);
			}

			Protocol::SCMarryInformation di;
			memset(di.lover_name, 0 ,sizeof(di.lover_name));
			di.lover_uid = 0;
			EngineAdapter::Instance().NetSend(divorce_target_role->GetNetId(), (const char*)&di, sizeof(di));
			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&di, sizeof(di));
			this->OnDivorce(last_divorce_time);
		}
	}
	else
	{
		divorce_target_role->NoticeNum(errornum::EN_DIVORCE_RET_NOT_ACCEPT);
		return;
	}
}

void Qingyuan::OnDivorce(unsigned int divorce_time)
{
	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();

	// 减少情缘值、好友亲密度
	this->AddQingyuanValue(-other_cfg.divorce_qingyuan_dec);
	m_role->GetFriendManager()->IntimacyIncreaseHelper(IntToUid(m_role->GetLoverUid()), -other_cfg.divorce_intimacy_dec, false, "qingyuanDivorce", false);
	this->SetHunyanType(static_cast<char>(-1));
	this->SetWeddingIndex(0);

	m_role->SetDivorce(divorce_time);
	m_param.today_hunyan_open_times = 0;
	m_param.can_open_hunyan = 0;

	this->SyncHaloType(-1);

	//离婚时清空所有缓存数据(申请结婚时有用)
	this->ResetAllData();

	this->SendMarryInfo();
	EventHandler::Instance().OnDivorce(m_role);
}

void Qingyuan::SendBaseFBInfo()
{
	Protocol::SCQingyuanBaseFBInfo qyi;
	qyi.buy_fb_join_times = m_role->GetCommonDataParam()->hunyan_buy_fb_join_times;
	qyi.join_fb_times = m_param.join_fb_times;
	qyi.qingyuan_value = m_param.qingyuan_value;
	qyi.is_hunyan_already_open = m_param.is_hunyan_fb_already_open;
	qyi.yanhui_fb_key = m_param.yanhui_fb_key;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&qyi, sizeof(qyi));
}

void Qingyuan::SetHunyanFBOpenStatue(int is_open)
{
	m_param.is_hunyan_fb_already_open = is_open;

	this->SendBaseFBInfo();
}

bool Qingyuan::CanJoinFB(bool is_leader)
{
	if (!m_role->GetRoleStatusManager()->CanEnterFB(true, false))
	{
		return false;
	}
	
	if (is_leader)
	{
		const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
		if (m_param.join_fb_times >= m_role->GetCommonDataParam()->hunyan_buy_fb_join_times + other_cfg.fb_free_times_limit)
		{
			return false;
		}
	}

	return true;
}

bool Qingyuan::CanJoinHunyanFB()
{	
	if (!m_role->GetRoleStatusManager()->CanEnterFB(true, false))
	{
		return false;
	}

	if (this->IsHunyanFBAlreadyOpen()) // 已经开始过了婚宴
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_ALREADY_START);

		return false;
	}

	return true;
}

void Qingyuan::BuyFBTimesReq()
{
	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();

	if (m_role->GetCommonDataParam()->hunyan_buy_fb_join_times >= other_cfg.fb_buy_times_limit)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_MAX_BUY_COUNT);
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(other_cfg.fb_buy_times_gold_cost))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (m_role->GetKnapsack()->GetMoney()->UseGold(other_cfg.fb_buy_times_gold_cost, "qingyuan_fb"))
	{
		m_role->GetCommonDataParam()->hunyan_buy_fb_join_times++;
		m_role->GetCommonDataParam()->last_buy_hunyan_fb_times_dayid = EngineAdapter::Instance().DayID();
		m_role->UpdateUserCache();
		
		// 同步伴侣的购买副本次数
		UserID lover_userid = IntToUid(m_role->GetLoverUid());
		Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(lover_userid);
		if (NULL != lover_role)
		{
			lover_role->GetCommonDataParam()->hunyan_buy_fb_join_times++;
			lover_role->UpdateUserCache();
			lover_role->GetQingyuan()->SendBaseFBInfo();
		}
	}

	m_role->NoticeNum(noticenum::NT_QINGYUAN_BUY_FB_TIMES_SUCC);

	this->SendBaseFBInfo();

	m_role->GetRoleActivity()->AddTurntableScore(other_cfg.fb_buy_times_gold_cost);
}

void Qingyuan::AddQingyuanValue(int add_value)
{	
	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SHOUYOU_YUXIANG))
	{
		if (add_value > 0)
		{
			add_value *= 2;
		}
	}

	m_param.qingyuan_value += add_value;
	if(m_param.qingyuan_value <= 0)
	{
		m_param.qingyuan_value = 0;
	}

	this->SendBaseFBInfo();
}

void Qingyuan::SetSkipFBWaves(bool is_skip)
{
	if (is_skip)
	{
		m_param.is_skip_fb_waves = 1;
	}
	else
	{
		m_param.is_skip_fb_waves = 0;
	}
}

void Qingyuan::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		{
			const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(m_role->GetCommonDataParam()->hunjie_item_id);
			if (NULL != equip && ItemBase::I_TYPE_EQUIPMENT == equip->GetItemType() && Equipment::E_TYPE_SPECIAL_HUNJIE == equip->GetEquipType()) //是戒指武器
			{
				const EquipUpLevelConfig::EquipStarItemConfig *item_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetEquipStarCfg(m_role->GetCommonDataParam()->hunjie_item_id, m_role->GetCommonDataParam()->hunjie_star_level); //星级
				if (NULL != item_cfg)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += GETPROFVALUE(m_role->GetProf(), CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI, item_cfg->gongji);
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += GETPROFVALUE(m_role->GetProf(), CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU, item_cfg->fangyu);
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += GETPROFVALUE(m_role->GetProf(), CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP, item_cfg->maxhp);
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += GETPROFVALUE(m_role->GetProf(), CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG, item_cfg->mingzhong);
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += GETPROFVALUE(m_role->GetProf(), CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI, item_cfg->shanbi);
				}
			}
		}
		
		// 夫妻光环
		{
			QingyuanGlobal *qy_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
			if (NULL != qy_global)
			{
				int couple_halo_max_type_count = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloMaxType();
				for (int halo_type = 0; halo_type < couple_halo_max_type_count && halo_type < QINGYUAN_COUPLE_HALO_MAX_TYPE; ++halo_type)
				{
					const QingyuanCoupleHaloLevelConfig *couple_halo_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloLevelCfg(halo_type, qy_global->GetCoupleHaloTypeLevel(halo_type));
					if (NULL != couple_halo_level_cfg)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += couple_halo_level_cfg->maxhp;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += couple_halo_level_cfg->gongji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += couple_halo_level_cfg->fangyu;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += couple_halo_level_cfg->mingzhong;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += couple_halo_level_cfg->shanbi;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += couple_halo_level_cfg->baoji;
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += couple_halo_level_cfg->jianren;
					}
				}
			}
		}

		{
			// 对方的光环属性
			QingyuanGlobal *lover_qy_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetLoverUid());
			if (NULL != lover_qy_global)
			{
				auto add_per = QINGYUAN_CFG().GetOtherHaloAddPer() * ROLE_ATTR_PER;
				if(add_per > 0)
				{
					int couple_halo_max_type_count = QINGYUAN_CFG().GetQingyuanCoupleHaloMaxType();
					for (int halo_type = 0; halo_type < couple_halo_max_type_count && halo_type < QINGYUAN_COUPLE_HALO_MAX_TYPE; ++halo_type)
					{
						const QingyuanCoupleHaloLevelConfig *couple_halo_level_cfg = QINGYUAN_CFG().GetQingyuanCoupleHaloLevelCfg(halo_type, lover_qy_global->GetCoupleHaloTypeLevel(halo_type));
						if (NULL != couple_halo_level_cfg)
						{
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<int>(couple_halo_level_cfg->maxhp * add_per);
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<int>(couple_halo_level_cfg->gongji * add_per);
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<int>(couple_halo_level_cfg->fangyu * add_per);
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<int>(couple_halo_level_cfg->mingzhong * add_per);
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<int>(couple_halo_level_cfg->shanbi * add_per);
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<int>(couple_halo_level_cfg->baoji * add_per);
							m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<int>(couple_halo_level_cfg->jianren * add_per);
						}
					}
				}
			}
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_QINGYUAN, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

void Qingyuan::QueryMateQingyuanValue()
{
	if (!m_role->IsMarry())
	{
		return;
	}

	UserID targer_userid = IntToUid(m_role->GetLoverUid());
	Role *targer_role = World::GetInstWorld()->GetSceneManager()->GetRole(targer_userid);
	if (NULL == targer_role)
	{
		return;
	}

	Protocol::SCQingyuanMateQingyuanValue qymqyv;
	qymqyv.mate_qingyuan_value = targer_role->GetQingyuan()->GetQingyuanValue();
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&qymqyv, sizeof(qymqyv));
}

void Qingyuan::GMResetHunyan()
{
	if (0 == m_role->GetLoverUid())
	{
		return;
	}

	if (FBManager::Instance().IsHunyanRunning(m_role))
	{
		int fb_key = FBManager::Instance().GetMyHunyanFBKey(m_role->GetUID());
		if (fb_key > 0)
		{
			Scene *hunyan_scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig().hunyan_scene_id, fb_key);
			if (NULL != hunyan_scene && Scene::SCENE_TYPE_HUN_YAN_FB == hunyan_scene->GetSceneType())
			{
				SpecialHunyan *special_hunyan = (SpecialHunyan *)hunyan_scene->GetSpecialLogic();
				special_hunyan->GMForceStopHunyan();
			}
		}
	}

	this->SetHunyanFBOpenStatue(0);
	
	Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
	if (NULL != target_role)
	{
		target_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
	}
}

int Qingyuan::GetHunjieStarLevel()
{
	const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(m_role->GetCommonDataParam()->hunjie_item_id);
	if (NULL == equip || equip->GetItemType() != ItemBase::I_TYPE_EQUIPMENT || equip->GetEquipType() != Equipment::E_TYPE_SPECIAL_HUNJIE)
	{
		return 0;
	}

	return m_role->GetCommonDataParam()->hunjie_star_level;
}

int Qingyuan::PutOn(const ItemDataWrapper &item_wrapper)
{
	const Equipment *equip = (const Equipment *)ITEMPOOL->GetItem(item_wrapper.item_id);
	if (NULL == equip || ItemBase::I_TYPE_EQUIPMENT != equip->GetItemType()) return -1;

	if (0 == item_wrapper.has_param) return -2;

	if (Equipment::E_TYPE_SPECIAL_HUNJIE != equip->GetEquipType()) return -3;

	EquipmentParam *equip_param = equip->CreateParamFromStruct(&item_wrapper.param_data);
	if (NULL == equip_param) return -6;

	if (equip_param->star_level <= 0)
	{
		equip_param->star_level = 1;
	}
	
	if (0 == m_role->GetCommonDataParam()->hunjie_item_id)
	{
		m_role->GetCommonDataParam()->hunjie_item_id = item_wrapper.item_id;
		m_role->GetCommonDataParam()->hunjie_star_level = equip_param->star_level;
		m_param.exp = equip_param->param1;
		//m_grid_data.num = 1;
		//m_grid_data.invalid_time = item_wrapper.invalid_time;
		//m_grid_data.is_bind = (item_wrapper.is_bind == 1);
	}
	else
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_ALREADY_HAVE);
		return -7;
	}
	
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);

	this->SendHunjieEquipInfo();
	return 0;
}

int Qingyuan::TakeOff()
{
//  	if (m_grid_data.Invalid())
//  	{
//  		return -2;
//  	}
//  
//  	EquipmentParam *equip_param = (EquipmentParam *)m_grid_data.param;
//  	if (NULL == equip_param) return -3;
//  
//  	const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(m_grid_data.item_id);
//  	if (NULL == equip || equip->GetItemType() != ItemBase::I_TYPE_EQUIPMENT || equip->GetEquipType() != Equipment::E_TYPE_SPECIAL_HUNJIE)
//  	{
//  		return -4;
//  	}
//  
//  	Knapsack *knapsack = m_role->GetKnapsack();
//  	if (!knapsack->HaveSpace())
//  	{
//  		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
//  		return -5;
//  	}
//  
//  	ItemDataWrapper item_wrapper(m_grid_data.item_id, 1, (short)m_grid_data.is_bind, 
//  		m_grid_data.param, m_grid_data.invalid_time, 0);
//  
//  	int put_index = -1;
//  	if (!knapsack->Put(item_wrapper, PUT_REASON_NO_NOTICE, &put_index))
//  	{
//  		return -6;
//  	}
//  	
//  	m_grid_data.Reset();
//  	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
// 	this->SendEquipInfo();

	return 0;
}

bool Qingyuan::HunjieEquipUpLevel(ItemID stuff_id, short repeat_times, bool is_auto_buy)
{
	if (stuff_id <= 0 || NULL == ITEMPOOL->GetItem(stuff_id))
	{
		return false;
	}

	const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(m_role->GetCommonDataParam()->hunjie_item_id);
	if (NULL == equip || equip->GetItemType() != ItemBase::I_TYPE_EQUIPMENT || equip->GetEquipType() != Equipment::E_TYPE_SPECIAL_HUNJIE)
	{
		return false;
	}

	if (m_role->GetCommonDataParam()->hunjie_item_id >= LOGIC_CONFIG->GetQingyuanCfg().GetEquipMaxId() && m_role->GetCommonDataParam()->hunjie_star_level >= QINGYUAN_EQUIP_MAX_STAR)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_LEVEL_MAX);
		return false;
	}

	const EquipUpLevelConfig::EquipStarItemConfig *star_item_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetEquipStarCfg(m_role->GetCommonDataParam()->hunjie_item_id, m_role->GetCommonDataParam()->hunjie_star_level);
	if (NULL == star_item_cfg)
	{
		return false;
	}

	const short old_star = m_role->GetCommonDataParam()->hunjie_star_level;
	const ItemID old_equip_id = m_role->GetCommonDataParam()->hunjie_item_id;
	
	//检查是否是升级材料,并计算暴击增加经验数量
	Knapsack *knapsack = m_role->GetKnapsack();
	static ItemExtern::ItemConsumeList consume_list; 
	consume_list.Reset();
	{
		// 进阶符
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = stuff_id;
		stuff_list[0].num = repeat_times;
		stuff_list[0].buyable = is_auto_buy;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, repeat_times, stuff_list, &consume_list, true))
		{
			return false;
		}
	}

	int add_exp = 0;
	int baoji_num = 0;

	for(int i = 1; i <= repeat_times; ++i)
	{
		bool is_baoji =  rand() % 100 <= star_item_cfg->baoji_rate;
		LOGIC_CONFIG->GetQingyuanCfg().GetEquipUpLevelStuffAddExp(stuff_id, &add_exp, is_baoji);

		if (is_baoji)
		{
			baoji_num += 1;
		}
	}

	if (add_exp <= 0)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_EQUIP_STUFF_ERROR);
		return false;
	}

	bool is_success = false;
	
	// 消耗物品
	if (consume_list.count > 0 && knapsack->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "HunjieUpLevel"))
	{
		is_success = true;
	}	

	// 消耗绑定元宝
	if (consume_list.need_bind_gold_num > 0) 
	{	
		if (m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_bind_gold_num, "HunjieUpLevel"))
		{
			is_success = true;
			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, 0, consume_list.need_bind_gold_num);
		}
	}
	
	// 消耗非绑定元宝
	if (!is_success && consume_list.need_gold_num > 0) 
	{	
		if (m_role->GetKnapsack()->GetMoney()->UseGold(consume_list.need_gold_num, "HunjieUpLevel"))
		{
			is_success = true;
			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_list.need_gold_num, 0);
		}
	}

	if (is_success) 
	{
		++ m_param.uplevel_day_times;
		this->AddUpLevelExp(add_exp);

		if (old_star != m_role->GetCommonDataParam()->hunjie_star_level || old_equip_id != m_role->GetCommonDataParam()->hunjie_item_id)
		{
			m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
		}
	}
	else
	{
		return false;
	}

	static Protocol::SCHunjieEquipInfo cmd;
	cmd.consume_num = repeat_times;
	cmd.baoji_num = baoji_num;
	cmd.exp = m_param.exp;
	cmd.star = m_role->GetCommonDataParam()->hunjie_star_level;
	cmd.hunjie_item_id = m_role->GetCommonDataParam()->hunjie_item_id;

	UserCacheNode *lover_target_cache = UserCacheManager::Instance().GetUserNode(m_role->GetLoverUid());
	if (NULL != lover_target_cache)
	{
		cmd.lover_level = lover_target_cache->level;
		cmd.lover_hunjie_item_id = lover_target_cache->hunjie_item_id;
		cmd.lover_hunjie_star_level = lover_target_cache->hunjie_star_level;
		cmd.lover_prof = lover_target_cache->prof;
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));

	// 戒指升级，同步给伴侣
	Role *lover_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));//世界里的
	if (NULL != lover_target_role && old_star != m_role->GetCommonDataParam()->hunjie_star_level)
	{
		static Protocol::SCHunjieEquipUpLevelSendLover cmd;
		cmd.level = m_role->GetLevel();
		cmd.hunjie_item_id = m_role->GetCommonDataParam()->hunjie_item_id;
		cmd.hunjie_star_level = m_role->GetCommonDataParam()->hunjie_star_level;
		EngineAdapter::Instance().NetSend(lover_target_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
	}

	//日志
	gamelog::g_log_marry.printf(LL_INFO, "UpLevel::user[%d, %s], use_stuff_id[%d], use_stuff_num[%d], baoji_num[%d]",
		m_role->GetUID(), m_role->GetName(), stuff_id, repeat_times, baoji_num);

	return true;
}

void Qingyuan::SendHunjieEquipInfo()
{
	static Protocol::SCHunjieEquipInfo cmd;
	cmd.exp = m_param.exp;

	if (0 == m_role->GetCommonDataParam()->hunjie_star_level)
	{
		m_role->GetCommonDataParam()->hunjie_star_level = 1;
	}
	cmd.star = m_role->GetCommonDataParam()->hunjie_star_level;
	cmd.hunjie_item_id = m_role->GetCommonDataParam()->hunjie_item_id;

	if (m_role->GetLoverUid() > 0)
	{
		UserCacheNode *lover_target_cache = UserCacheManager::Instance().GetUserNode(m_role->GetLoverUid());
		if (NULL != lover_target_cache)
		{
			cmd.lover_level = lover_target_cache->level;
			cmd.lover_hunjie_item_id = lover_target_cache->hunjie_item_id;
			cmd.lover_hunjie_star_level = lover_target_cache->hunjie_star_level;
			cmd.lover_prof = lover_target_cache->prof;
		}
		else
		{
			Role *lover_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));//世界里的
			if (NULL != lover_target_role)
			{
				cmd.lover_level = lover_target_role->GetLevel();
				cmd.lover_hunjie_item_id = lover_target_role->GetCommonDataParam()->hunjie_item_id;
				cmd.lover_hunjie_star_level = lover_target_role->GetCommonDataParam()->hunjie_star_level;
			}
		}
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

void Qingyuan::AddUpLevelExp(int add_val)
{
	const Equipment *equip = (const Equipment*)ITEMPOOL->GetItem(m_role->GetCommonDataParam()->hunjie_item_id);
	if (NULL == equip || equip->GetItemType() != ItemBase::I_TYPE_EQUIPMENT || equip->GetEquipType() != Equipment::E_TYPE_SPECIAL_HUNJIE)
	{
		return;
	}

	int round_count = 0; 
	while (add_val > 0 && round_count ++ < 100)
	{
		const EquipUpLevelConfig::EquipStarItemConfig *star_item_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetEquipStarCfg(m_role->GetCommonDataParam()->hunjie_item_id, m_role->GetCommonDataParam()->hunjie_star_level);
		if (NULL == star_item_cfg)
		{
			break;
		}

		if (add_val + m_param.exp >= star_item_cfg->max_exp)
		{
			add_val -= (star_item_cfg->max_exp - m_param.exp);

			const EquipUpLevelConfig::EquipStarItemConfig *next_star_item_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetNextEquipStarCfg(m_role->GetCommonDataParam()->hunjie_item_id, m_role->GetCommonDataParam()->hunjie_star_level);
			if (NULL == next_star_item_cfg)
			{
				m_param.exp = star_item_cfg->max_exp;
				break;
			}
			else
			{
				if (m_role->GetCommonDataParam()->hunjie_star_level >= QINGYUAN_EQUIP_MAX_STAR)
				{
					m_role->GetCommonDataParam()->hunjie_item_id = next_star_item_cfg->equip_id;
					m_role->GetCommonDataParam()->hunjie_star_level = 1;
					m_param.exp = 0;
				}
				else
				{
					m_role->GetCommonDataParam()->hunjie_star_level += 1;
					m_param.exp = 0;
				}
			}
		}
		else
		{
			m_param.exp += add_val;
			add_val = 0;
			break;
		}
	}
}

void Qingyuan::SendBlessInfo()
{
	static Protocol::SCQingyuanBlessInfo bi;
	
	Role *lover_target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
	if (NULL != lover_target_role)
	{
		bi.bless_days = lover_target_role->GetQingyuan()->GetBlessDays();
		bi.is_fetch_bless_reward = lover_target_role->GetQingyuan()->GetQingyuanParam().is_fetch_bless_reward;
		bi.lover_bless_days = m_param.bless_days;
		EngineAdapter::Instance().NetSend(lover_target_role->GetNetId(), (const char *)&bi, sizeof(bi));
	}
	
	bi.bless_days = m_param.bless_days;
	bi.is_fetch_bless_reward = m_param.is_fetch_bless_reward;
	OfflineRegisterManager::Instance().OnGetQingyuanBlessDays(IntToUid(m_role->GetLoverUid()), &bi.lover_bless_days);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&bi, sizeof(bi));

}

void Qingyuan::SendYanhuiFBKey()
{
	if (FBManager::Instance().IsHunyanRunning(m_role))
	{
		this->SendBaseFBInfo();

		if (m_role->IsMarry())
		{
			Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
			if (NULL != lover_role)
			{
				lover_role->GetQingyuan()->SendBaseFBInfo();
			}
		}
	}
}

void Qingyuan::CoupleHaloUse(int halo_type)
{
	if (halo_type < -1 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		return;
	}

	if (-1 == halo_type)
	{
		m_role->NoticeNum(noticenum::NT_QINGYUAN_COUPLE_HALO_EQUIPED_OFF);
	}
	else
	{
		m_role->NoticeNum(noticenum::NT_QINGYUAN_COUPLE_HALO_EQUIPED_ON);
	}

	this->SyncHaloType(halo_type);

	return;
}

void Qingyuan::OnBuyTimeLimitGift()
{
	unsigned int server_start_timestamp = static_cast<unsigned int>(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime());
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	int openserver_day = GetDayIndex(server_start_timestamp, now_sec);

	const QingyuanTimeLimitGiftCfg::GiftCfg *gift_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetTimeLimitGiftCfg(openserver_day, m_param.cur_time_limit_gift_buy_seq + 1);
	if (nullptr == gift_cfg)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_TIME_LIMIT_GIFT_BUY_LIMIT);
		return;
	}

	int need_grid_count = 0;
	if (MALE == m_role->GetSex())
	{
		need_grid_count = gift_cfg->male_item_count;
	}
	else
	{
		need_grid_count = gift_cfg->female_item_count;
	}

	if (need_grid_count <= 0 || !m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_grid_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(gift_cfg->gift_gold_price))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(gift_cfg->gift_gold_price, "Qingyuan::OnBuyTimeLimitGift"))
	{
		return;
	}

	m_param.cur_time_limit_gift_buy_seq = gift_cfg->seq;

	if (MALE == m_role->GetSex())
	{
		m_role->GetKnapsack()->PutList(gift_cfg->male_item_count, gift_cfg->male_item_list, PUT_REASON_QINGYUAN_TIME_LIMIT_GIFT_BUY);
	}
	else
	{
		m_role->GetKnapsack()->PutList(gift_cfg->female_item_count, gift_cfg->female_item_list, PUT_REASON_QINGYUAN_TIME_LIMIT_GIFT_BUY);
	}

	if (m_role->GetLoverUid() > 0)
	{
		static MailContentParam content_param; content_param.Reset();

		int mail_len = SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gift_cfg->client_des.c_str());

		if (MALE == m_role->GetSex())
		{
			for (int item_count = 0; item_count < gift_cfg->female_item_count && item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
			{
				content_param.AddItem(gift_cfg->female_item_list[item_count]);
			}

			if (mail_len > 0)
			{
				MailRoute::MailToUser(IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, content_param);
			}
		}
		else
		{
			for (int item_count = 0; item_count < gift_cfg->male_item_count && item_count < MAX_ATTACHMENT_ITEM_NUM; ++item_count)
			{
				content_param.AddItem(gift_cfg->male_item_list[item_count]);
			}

			if (mail_len > 0)
			{
				MailRoute::MailToUser(IntToUid(m_role->GetLoverUid()), SYSTEM_MAIL_REASON_INVALID, content_param);
			}
		}

		Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
		if (nullptr != lover_role)
		{
			Protocol::SCQingyuanTimeLimitGiftRemindInfo tlgri;

			tlgri.openserver_day = openserver_day;
			tlgri.buy_seq = gift_cfg->seq;
			tlgri.is_open_panel = 1;

			EngineAdapter::Instance().NetSend(lover_role->GetNetId(), (const char*)&tlgri, sizeof(tlgri));
		}
		else
		{
			QingyuanGlobal *qingyuan_global = GlobalRoleManager::Instance().GetQingyuanGlobal(m_role->GetLoverUid());
			if (nullptr != qingyuan_global)
			{
				qingyuan_global->SetQingyuanTimeLimitGiftNoticeFlag(openserver_day, gift_cfg->seq);
			}
		}
	}

	this->SendTimeLimitGiftInfo();
}

void Qingyuan::SendTimeLimitGiftInfo()
{
	Protocol::SCQingyuanTimeLimitInfo tli;

	tli.cur_purchased_seq = m_param.cur_time_limit_gift_buy_seq;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tli, sizeof(tli));
}

void Qingyuan::OnBuyMarryTypeGift(int marry_type)
{
	Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
	if (nullptr == love_role)
	{
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	{
		// 检查 元宝
		const QingyuanHunliTypeConfig *hunli_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunliTypeConfig(marry_type);
		if (nullptr == hunli_cfg)
		{
			return;
		}

		if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(hunli_cfg->need_gold))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		if (!m_role->GetKnapsack()->GetMoney()->UseGold(hunli_cfg->need_gold, "Qingyuan::OnBuyMarryTypeGift"))
		{
			return;
		}
	}

	// 发结婚奖品
	this->GiveMarryReward(marry_type);
	love_role->GetQingyuan()->GiveMarryReward(marry_type);

	m_role->NoticeNum(noticenum::NT_SHOP_BUY_SUCC);

	{
		// 播放特效
		Protocol::SCMarrySpecialEffect mse;
		mse.marry_type = marry_type;
		World::GetInstWorld()->SendToAllGateway((const char *)&mse, sizeof(mse));
	}

	EventHandler::Instance().OnRaProposeSucc(m_role, love_role, marry_type);
}

void Qingyuan::CheckCoupleHaloEffect(unsigned int now_second)
{
	if (m_next_check_couple_halo_effect_time > now_second)
	{
		return;
	}
	m_next_check_couple_halo_effect_time = now_second + 1;

	if (this->IsCoupleHaloTrigger() && !m_is_in_couple_halo_effect)
	{
		QingyuanGlobal *qy_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
		if(NULL != qy_global)
		{
			m_is_in_couple_halo_effect = true;
			this->BroadcastCoupleHaloTrigger(qy_global->GetCoupleHaloType());
		}
	}
	else if(!this->IsCoupleHaloTrigger() && m_is_in_couple_halo_effect)
	{
		m_is_in_couple_halo_effect = false;
		this->BroadcastCoupleHaloTrigger(-1);
	}
}

bool Qingyuan::IsCoupleHaloTrigger()
{
	if (NULL == m_role->GetScene())
	{
		return false;
	}

	if (0 == m_role->GetLoverUid())
	{
		return false;
	}

	Role *lover = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_role->GetLoverUid()));
	if (NULL == lover)
	{
		return false;
	}

	QingyuanGlobal *qy_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
	if (NULL == qy_global)
	{
		return false;
	}

	QingyuanGlobal *lover_qy_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetLoverUid());
	if (NULL == lover_qy_global)
	{
		return false;
	}

	if (-1 == qy_global->GetCoupleHaloType() || qy_global->GetCoupleHaloType() != lover_qy_global->GetCoupleHaloType())
	{
		return false;
	}

	// 测试两者距离
	int trigger = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg().couple_halo_trigger;

	const Posi &p1 = m_role->GetPos();
	const Posi &p2 = lover->GetPos();

	int distance1 = abs(p1.x - p2.x);
	int distance2 = abs(p1.y - p2.y);

	if (distance1 > trigger || distance2 > trigger)
	{
		return false;
	}

	return true;
}

void Qingyuan::BroadcastCoupleHaloTrigger(int halo_type)
{
	static Protocol::SCQingyuanCoupleHaloTrigger cht;
	cht.role1_uid = m_role->GetUID();
	cht.role2_uid = m_role->GetLoverUid();
	cht.halo_type = halo_type;

	Scene *scene = m_role->GetScene();
	if (NULL != scene)
	{
		scene->GetZoneMatrix()->NotifyAreaMsg(m_role->GetObserHandle(), (void *)&cht, sizeof(cht));
	}
}


void Qingyuan::UplevelCoupleHalo(int halo_type, bool is_auto_buy)
{
	if (halo_type < 0 || halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		return;
	}

	QingyuanGlobal *qy_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
	if(NULL == qy_global)
	{
		return;
	}

	int old_level = qy_global->GetCoupleHaloTypeLevel(halo_type);

	const QingyuanCoupleHaloLevelConfig *cur_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloLevelCfg(halo_type, old_level);
	if (NULL == cur_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_HALO_LEVEL_LIMIT);
		return;
	}

	const QingyuanCoupleHaloLevelConfig *next_level_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanCoupleHaloLevelCfg(halo_type, old_level + 1);
	if (NULL == next_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_HALO_LEVEL_LIMIT);
		return;
	}

	if (cur_level_cfg->pre_halo_type < 0 ||cur_level_cfg->pre_halo_type >= QINGYUAN_COUPLE_HALO_MAX_TYPE)
	{
		return;
	}

	int pre_halo_type_level = qy_global->GetCoupleHaloTypeLevel(cur_level_cfg->pre_halo_type);
	if (pre_halo_type_level < cur_level_cfg->pre_halo_level)
	{
		m_role->NoticeNum(errornum::EN_QINGYUAN_PRE_HALO_LEVEL_LIMIT);
		return;
	}

	int need_stuff_num = cur_level_cfg->stuff_count - qy_global->GetCoupleHaloTypeExp(halo_type);
	if (need_stuff_num <= 0)
	{
		return;
	}

	int comsume_item_id = MALE == m_role->GetSex() ? cur_level_cfg->stuff_id_man : cur_level_cfg->stuff_id_woman;
	int cur_has_num = m_role->GetKnapsack()->GetItemNum(comsume_item_id);
	if (!is_auto_buy && cur_has_num < need_stuff_num)
	{
		need_stuff_num = cur_has_num;
	}

	static ItemExtern::ItemConsumeList consume_list; 
	consume_list.Reset();

	//检查材料满足
	{
		short stuff_count = 0;
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];

		stuff_list[stuff_count].item_id = comsume_item_id;
		stuff_list[stuff_count].num = need_stuff_num;
		stuff_list[stuff_count].buyable = is_auto_buy;
		++ stuff_count;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list))
		{
			m_role->NoticeNum(errornum::EN_FUNC_STUFF_NOT_ENOUGH);
			return;
		}
	}

	if (consume_list.need_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->GoldMoreThan(consume_list.need_gold_num))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	//消费材料，铜币和元宝
	{
		// 物品
		if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "UplevelCoupleHalo"))
		{
			return;
		}

		// 元宝
		if (consume_list.need_gold_num > 0)
		{
			Money *money = m_role->GetKnapsack()->GetMoney();
			if (!money->UseGold(consume_list.need_gold_num, "UplevelCoupleHalo"))
			{
				return;
			}
		}
	}

	bool is_levelup = qy_global->CoupleHaloAddExp(halo_type, need_stuff_num);

	this->SyncHaloType(qy_global->GetCoupleHaloType());

	if(is_levelup)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	}

}

void Qingyuan::FetchBlessReward()
{
	if (m_param.bless_days <= 0)
	{
		m_role->NoticeNum(errornum::EN_MARRY_BLESS_DAYS_NOT_ENOUGH);
		return;
	}

	if (0 != m_param.is_fetch_bless_reward)
	{
		m_role->NoticeNum(errornum::EN_MARRY_BLESS_ALREADY_FETCH);
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (NULL == knapsack) return;

	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_param.bless_days--;
	m_param.is_fetch_bless_reward = 1;

	const QingyuanBlessRewardConfig &bless_reward_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetBlessRewardCfg();

	if (knapsack->Put(bless_reward_cfg.reward_item, PUT_REASON_QINGYUAN_BLESS_REWARD))
	{
		m_role->NoticeNum(noticenum::NT_MARRY_HONEYMOON_FETCH_REWARD_SUCC);
	}

	{
		// 日志
		gamelog::g_log_marry.printf(LL_INFO, "FetchBlessReward::user[%d, %s], item_id[%d], item_num[%d], FetchBlessReward_Succ",
			m_role->GetUID(), m_role->GetName(), (int)bless_reward_cfg.reward_item.item_id, bless_reward_cfg.reward_item.num);
	}

	this->SendBlessInfo();
	return;
}

bool Qingyuan::CheckTeamInformationCorrect(int uid)
{
	if (m_role->GetUID() == uid)
	{
		return false;
	}
	
	Team *team = m_role->GetTeamInfo()->GetMyTeam();
	if(NULL == team)
	{
		m_role->NoticeNum(errornum::EN_MARRY_TARGET_MUST_IN_TEAM);
		return false;
	}

	if(team->GetMemberNum() != QINGYUAN_FB_TEAM_MEMBER_COUNT)
	{
		m_role->NoticeNum(errornum::EN_MARRY_TEAM_MEMBER_MUNBER_ERROR);
		return false;
	}

	if (NULL == team->GetTeamMember(IntToUid(uid)))
	{
		m_role->NoticeNum(errornum::EN_HE_IS_NOT_IN_YOUR_TEAM);
		return false;
	}

	if (team->GetMemberSceneId(IntToUid(uid)) != m_role->GetScene()->GetSceneID())
	{
		m_role->NoticeNum(errornum::EN_MARRY_TEAM_MEMBER_MUST_IN_SAME_MAP);
		return false;
	}

	return true;
}

void Qingyuan::OnQingyuanOpe(int ope_type, int param)
{
	switch (ope_type)
	{
		case Protocol::MARRY_CHOSE_SHICI_REQ:
		{
			bool ret = this->ChoseShici(param);
			if (ret)
			{
				this->SendMarryOpeRet(m_role, Protocol::MARRY_CHOSE_SHICI, m_shici_type);
			}
		}
		break;

		case Protocol::MARRY_PRESS_FINGER_REQ:
		{
			this->OnPressFinger();
		}
		break;

		default:
		break;
	}
}

bool Qingyuan::ChoseShici(int shici_type)
{
	if (shici_type < SHICI_ONE || shici_type > SHICI_THREE)
	{
		this->ResetAllData();
		return false;
	}

	if (0 == m_lover_id || m_marry_type < 0 || m_marry_type >= QINGYUAN_HUNLI_MAX_TYPE)
	{
		//清空数据
		this->ResetAllData();
		return false;
	}

	Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_lover_id));
	if (NULL == love_role)
	{
		//清空数据
		this->ResetAllData();
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return false;
	}

	m_shici_type = shici_type;
	love_role->GetQingyuan()->SetShiciType(shici_type);

	love_role->GetQingyuan()->SendMarryOpeRet(love_role, Protocol::MARRY_CHOSE_SHICI, m_shici_type);

	return true;
}

void Qingyuan::OnPressFinger()
{
	// 已结婚重复按手印直接返回
	if (m_role->GetLoverUid() != 0)
	{
		return;
	}

	if (0 == m_lover_id || m_marry_type < 0 || m_marry_type >= QINGYUAN_HUNLI_MAX_TYPE)
	//if (0 == m_lover_id || SHICI_INVALID == m_shici_type || m_marry_type < 0 || m_marry_type >= QINGYUAN_HUNLI_MAX_TYPE)
	{
		this->ResetAllData();
		return;
	}

	Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_lover_id));
	if (NULL == love_role)
	{
		//清空数据
		this->ResetAllData();
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	const QingyuanHunliTypeConfig *hunli_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunliTypeConfig(m_marry_type);
	if (NULL == hunli_cfg)
	{
		return;
	}

	//设置为已同意
	m_is_sure = true;

	//检查对方是否已同意
	if (love_role->GetQingyuan()->IsSureMarry())
	{
		Role *req_role = NULL;			// 发起者
		Role *target_role = NULL;		// 被求婚者

		//判断应该扣谁的钱
		if (m_marry_req_id == m_role->GetUID())
		{
			req_role = m_role;
			target_role = love_role;
		}
		else
		{
			req_role = love_role;
			target_role = m_role;
		}

		if (NULL == req_role)
		{
			return;
		}

		{
			// 检查
			if (love_role->GetKnapsack()->IsLock())
			{
				love_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
				return;
			}

			if (m_role->GetKnapsack()->IsLock())
			{
				m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
				return;
			}

			const QingyuanHunliTypeConfig *hunli_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunliTypeConfig(m_marry_type);
			if (NULL == hunli_cfg)
			{
				return;
			}

			// 扣除元宝
			{
				int real_consume_bind_gold = hunli_cfg->need_bind_gold;
				int real_consume_gold = hunli_cfg->need_gold;

				if (!req_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(real_consume_bind_gold + real_consume_gold))
				{
					req_role->NoticeNum(errornum::EN_BIND_GOLD_NOT_ENOUGH);
					return;
				}

				if (!req_role->GetKnapsack()->GetMoney()->GoldMoreThan(real_consume_gold))
				{
					req_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
					return;
				}

				req_role->GetKnapsack()->GetMoney()->UseGold(real_consume_gold, __FUNCTION__);
				req_role->GetKnapsack()->GetMoney()->UseAllGold(real_consume_bind_gold, __FUNCTION__);
			}

			// 发结婚奖品
			this->GiveMarryReward(m_marry_type);
			love_role->GetQingyuan()->GiveMarryReward(m_marry_type);

			WorldStatus::Instance().GetCommonData().marry_all_times ++;
			WorldStatus::Instance().GetCommonData().marry_zhufu_count = World::GetInstWorld()->GetSceneManager()->GetOnlineRoleNum();
			this->MarryNotice(love_role);

			EventHandler::Instance().OnRaProposeSucc(req_role, target_role, m_marry_type);
		}

		//通知摁手指成功
		//this->SendMarryOpeRet(m_role, Protocol::MARRY_PRESS_FINGER, 2);   //2:表示两个人都已摁过
		love_role->GetQingyuan()->SendMarryOpeRet(love_role, Protocol::MARRY_PRESS_FINGER, 2);

		if (m_marry_type >= 0)
		{
			love_role->GetQingyuan()->SetIsHaveHunYanTimes(1);
			m_param.is_have_hunyan_times = 1;

			love_role->GetQingyuan()->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_WEDDING_YUYUE);
			m_param.cur_marry_stauts = QINGYUAN_MARRY_STATUS_WEDDING_YUYUE;
		}

		{
			// 播放特效
			Protocol::SCMarrySpecialEffect mse;
			mse.marry_type = m_marry_type;
			World::GetInstWorld()->SendToAllGateway((const char *)&mse, sizeof(mse));
		}

		{
			// 设置结婚状态
			GameName role_name = { 0 }, marry_target_name = { 0 };
			m_role->GetName(role_name); love_role->GetName(marry_target_name);

			time_t now_second = EngineAdapter::Instance().Time();
			m_role->SetMarryInfo(UidToInt(love_role->GetUserId()), marry_target_name, now_second);
			love_role->SetMarryInfo(UidToInt(m_role->GetUserId()), role_name, now_second);

			m_role->GetQingyuan()->SetHunyanMarryType(m_marry_type);
			love_role->GetQingyuan()->SetHunyanMarryType(m_marry_type);

			{
				this->SendHunjieEquipInfo();
				love_role->GetQingyuan()->SendHunjieEquipInfo();
			}

			{
				m_role->GetQingyuan()->SetHunyanFlag(0);
				love_role->GetQingyuan()->SetHunyanFlag(0);

				m_role->GetQingyuan()->SetOpenHunyanFB(0);
				love_role->GetQingyuan()->SetOpenHunyanFB(0);

				m_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
				love_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
			}

			//传闻
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_marry_success_notice, 
				UidToInt(love_role->GetUserId()), love_role->GetName(), love_role->GetCamp(), UidToInt(m_role->GetUserId()), m_role->GetName(), m_role->GetCamp(), WorldStatus::Instance().GetCommonData().marry_all_times);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}

			love_role->GetFriendManager()->AddFriend(m_role->GetUserId(), "Marry");
			m_role->GetFriendManager()->AddFriend(love_role->GetUserId(), "Marry");

		}

		EventHandler::Instance().OnMarry(love_role);
		EventHandler::Instance().OnMarry(m_role);

		// 设置全服第几对情侣
		WorldStatus2::Instance().GetWeddingParam().wedding_index++;
		m_param.wedding_index = WorldStatus2::Instance().GetWeddingParam().wedding_index;
		love_role->GetQingyuan()->SetWeddingIndex(m_param.wedding_index);

		// 预约弹窗协议
		{
			this->SendWeddingRoleInfo();
			love_role->GetQingyuan()->SendWeddingRoleInfo();

			static Protocol::SCQingYuanAllInfo qyai;

			qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_YUYUE_POPUP;

			EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
			EngineAdapter::Instance().NetSend(love_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
		}

		Protocol::SCMarryInformation mi;
		mi.lover_uid = m_role->GetUID();
		m_role->GetName(mi.lover_name);
		EngineAdapter::Instance().NetSend(love_role->GetNetId(), (const char*)&mi, sizeof(mi));

		mi.lover_uid = love_role->GetUID();
		love_role->GetName(mi.lover_name);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&mi, sizeof(mi));

		{
			// 获取双方最高等级光环
			QingyuanGlobal *qingyuan_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
			int max_halo_type = 0;
			if (NULL != qingyuan_global)
			{
				int halo_type = qingyuan_global->GetMaxActiveHaloType();
				max_halo_type = halo_type;
			}

			QingyuanGlobal *lover_qingyuan_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetLoverUid());
			if (NULL != lover_qingyuan_global)
			{
				int halo_type = lover_qingyuan_global->GetMaxActiveHaloType();
				max_halo_type = (halo_type > max_halo_type ? halo_type : max_halo_type);
			}

			this->SyncHaloType(max_halo_type);
		}
		this->SendBlessInfo();

		{
			// 日志
			gamelog::g_log_marry.printf(LL_INFO, "MarryRet::user[%d, %s], target_user[%d, %s], marry_succ",
				m_role->GetUID(), m_role->GetName(), love_role->GetUID(), love_role->GetName());
		}

	}
	else
	{
		//this->SendMarryOpeRet(m_role, Protocol::MARRY_PRESS_FINGER, 1);							//1:表示自己摁了 等待对方
		love_role->GetQingyuan()->SendMarryOpeRet(love_role, Protocol::MARRY_PRESS_FINGER, 1);

		m_role->NoticeNum(noticenum::NT_WAIT_PRESS_FIGER);
	}
}

// 同步夫妻光环数据
void Qingyuan::SyncHaloType(int halo_type)
{
	QingyuanGlobal *qingyuan_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetUID());
	QingyuanGlobal *lover_qingyuan_global = GLOBAL_ROLE_MGR.GetQingyuanGlobal(m_role->GetLoverUid());

	// 顺序不能乱，先修改双方 后通知双方
	if (NULL != qingyuan_global)
	{
		qingyuan_global->SetCoupleHaloType(halo_type);
	}
	if (NULL != lover_qingyuan_global)
	{
		lover_qingyuan_global->SetCoupleHaloType(halo_type);
	}

	// 顺序不能乱，先修改双方 后通知双方
	if (NULL != qingyuan_global)
	{
		qingyuan_global->SendCoupleHaloInfo(m_role);
	}
	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
	if (NULL != lover_qingyuan_global)
	{
		int lover_id = m_role->GetLoverUid();
		Role *love_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(lover_id));

		if (NULL != love_role)
		{
			lover_qingyuan_global->SendCoupleHaloInfo(love_role);
			love_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_QINGYUAN);
		}
	}
}

void Qingyuan::SendMarryOpeRet(Role *role, int ret_type, int ret_val)
{
	if (NULL == role)
	{
		return;
	}

	static Protocol::SCMarryRetInfo mri;
	mri.ret_type = ret_type;
	mri.ret_val = ret_val;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&mri, sizeof(mri));
}

void Qingyuan::ResetAllData()
{
	m_marry_type = -1;
	m_lover_id = 0;
	m_marry_req_id = 0;
	m_shici_type = SHICI_INVALID;
	m_is_sure = false;
}

void Qingyuan::QingYuanOperaReq(int opera_type, int param1, int param2)
{
	if (opera_type < Protocol::QINGYUAN_OPERA_TYPE_WEDDING_YUYUE || opera_type > Protocol::QINGYUAN_OPERA_TYPE_MAX)
	{
		return;
	}

	switch (opera_type)
	{
		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_YUYUE:
		{
			this->MakeAnAppointmantMarryTimeReq(param1, param2);
		}
		break;
		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_INVITE_GUEST:
		{
			//this->WeddingInviteGuest(param1);
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_REMOVE_GUEST:
		{
			//this->WeddingRemoveGuest(param1);
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_BUY_GUEST_NUM:
		{
			//this->BuyWeddingInviteGuestNum();
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_GET_YUYUE_INFO:
		{
			this->SendWeddingYuYueInfo();
		}
		break;
		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_GET_ROLE_INFO:
		{
			this->SendWeddingRoleInfo();
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_YUYUE_FLAG:
		{
			this->SendWeddingYuYueFlag();
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_WEDDING_YUYUE_RESULT:
		{
			this->AppointmantMarryTimeRet(param1, param2);
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_LOVER_INFO_REQ:
		{
			this->SendQingyuanLoverInfo();
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_LOVER_TITLE_INFO:
		{
			//this->SendLoverTitleInfo();
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_FETCH_LOVER_TITLE:
		{
			//this->FecthLoverTitle(param1);
		}
		break;

		case Protocol::QINGYUAN_OPERA_TYPE_BUY_AND_PUTON_EQUIP:
		{
			//this->OnBuyAndPutOn(param1);
		}
		break;

		case Protocol::QINGYAN_OPREA_TYPE_BUY_TIME_LIMIT_GIFT:
		{
			this->OnBuyTimeLimitGift();
		}
		break;

		default:
		break;
	}
}


void Qingyuan::MakeAnAppointmantMarryTimeReq(int seq, int hunyan_type)
{
	if (seq < 0 || seq >= WEDDING_YUYUE_TIME_MAX)
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	if (!IsValidYuyueYanhuiType(hunyan_type))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	if (QINGYUAN_MARRY_STATUS_WEDDING_YUYUE != m_param.cur_marry_stauts)
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_NOT_ALLOW);
		return;
	}

	if (0 == m_param.is_have_hunyan_times)
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_TIME_NOT_ENOUGH);
		return;
	}

	if (0 != (WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].role_id))
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_TIME_ALREADY_YUYUE);
		return;
	}

	const WeddingYuYueTimeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTimeBySeq(seq);
	if (nullptr == cfg_item)
	{
		return;
	}

	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int zero_time = static_cast<unsigned int>(GetZeroTime(now));
	if (now >= cfg_item->begin_time + zero_time)
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_TIME_HAS_PASSED);
		return;
	}

	UserID lover_user_id = IntToUid(m_role->GetLoverUid());
	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(lover_user_id);
	if (NULL == lover_role)
	{
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	SetHunyanType(hunyan_type);			// 记录预约婚宴类型

	static Protocol::SCQingYuanAllInfo qyai;

	qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_YUYUE_RET;
	qyai.param_ch1 = (char)seq;
	qyai.param_ch2 = (char)hunyan_type;

	EngineAdapter::Instance().NetSend(lover_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
}

void Qingyuan::AppointmantMarryTimeRet(int seq, int is_agree)
{
	if (seq < 0 || seq >= WEDDING_YUYUE_TIME_MAX)
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	if (QINGYUAN_MARRY_STATUS_WEDDING_YUYUE != m_param.cur_marry_stauts)
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_NOT_ALLOW);
		return;
	}

	if (0 == m_param.is_have_hunyan_times)
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_TIME_NOT_ENOUGH);
		return;
	}

	if (0 != (WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].role_id))
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_TIME_ALREADY_YUYUE);
		return;
	}

	const WeddingYuYueTimeCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTimeBySeq(seq);
	if (nullptr == cfg_item)
	{
		return;
	}

	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int zero_time = static_cast<unsigned int>(GetZeroTime(now));
	if (now >= cfg_item->begin_time + zero_time)
	{
		m_role->NoticeNum(errornum::EN_HUNYAN_YUYUE_TIME_HAS_PASSED);
		return;
	}

	UserID lover_user_id = IntToUid(m_role->GetLoverUid());
	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(lover_user_id);
	if (NULL == lover_role)
	{
		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}
	// 无论成功与否都先清掉双方的预约类型
	int yuyue_type = lover_role->GetQingyuan()->GetHunyanType();
	SetHunyanType(YUYUE_HUNYAN_INVALUE);
	lover_role->GetQingyuan()->SetHunyanType(YUYUE_HUNYAN_INVALUE);

	if (!IsValidYuyueYanhuiType(yuyue_type))
	{
		m_role->NoticeNum(errornum::EN_ILLEGAL_OPERA);
		return;
	}

	if (1 == is_agree)
	{
		{
			// 消耗
			auto hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanCfg(yuyue_type);
			if (lover_role->GetKnapsack()->IsLock())
			{
				lover_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
				return;
			}

			if (!hunyan_cfg)
			{
				return;
			}

			{
				if (YANHUI_TYPE_BIND_DIAMONDS == yuyue_type)
				{
					if (!lover_role->GetKnapsack()->GetMoney()->AllGoldMoreThan(hunyan_cfg->need_coin))
					{
						lover_role->NoticeNum(errornum::EN_BIND_GOLD_NOT_ENOUGH);
						return;
					}

					if (!lover_role->GetKnapsack()->GetMoney()->UseAllGold(hunyan_cfg->need_coin, __FUNCTION__))
					{
						return;
					}

					lover_role->GetQingyuan()->SetYanhuiFBType(YANHUI_TYPE_BIND_DIAMONDS);
					m_role->GetQingyuan()->SetYanhuiFBType(YANHUI_TYPE_BIND_DIAMONDS);
				}

				if (YANHUI_TYPE_NOBIND_DIAMONDS == yuyue_type)
				{
					if (!lover_role->GetKnapsack()->GetMoney()->GoldMoreThan(hunyan_cfg->need_gold))
					{
						lover_role->NoticeNum(errornum::EN_CHONGZHI_WANT_MONEY_HAS_NOT_ENOUGH);
						return;
					}

					if (!lover_role->GetKnapsack()->GetMoney()->UseGold(hunyan_cfg->need_gold, __FUNCTION__))
					{
						return;
					}

					lover_role->GetQingyuan()->SetYanhuiFBType(YANHUI_TYPE_NOBIND_DIAMONDS);
					m_role->GetQingyuan()->SetYanhuiFBType(YANHUI_TYPE_NOBIND_DIAMONDS);
				}
			}
			// 发奖励
			m_role->GetKnapsack()->PutListOrMail(hunyan_cfg->reward_item_list, PUT_REASON_YUYUE_HUNYAN_REWARD);
			lover_role->GetKnapsack()->PutListOrMail(hunyan_cfg->reward_item_list, PUT_REASON_YUYUE_HUNYAN_REWARD);
		}

		//const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
		WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].role_id = m_role->GetUID();
		WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].lover_role_id = m_role->GetCommonDataParam()->lover_uid;
		WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].wedding_type = yuyue_type;
		WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].wedding_yuyue_seq = (char)seq;
		WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].wedding_index = m_param.wedding_index;
		WorldStatus2::Instance().GetWeddingParam().yuyue_info[seq].marry_type = m_role->GetQingyuan()->GetHunyanMarryType();
		WorldStatus2::Instance().GetWeddingParam().wedding_yuyue_flag |= (1 << seq);

		// 成功设置双方预约类型
		m_role->GetQingyuan()->SetHunyanType(yuyue_type);
		lover_role->GetQingyuan()->SetHunyanType(yuyue_type);

		m_role->NoticeNum(noticenum::NT_WEDDING_YUYUE_SUCC);
		lover_role->NoticeNum(noticenum::NT_WEDDING_YUYUE_SUCC);

		m_role->GetCommonDataParam()->today_putong_hunyan_times++;
		lover_role->GetCommonDataParam()->today_putong_hunyan_times++;
		m_role->GetQingyuan()->AddTodayHunyanTimes();
		lover_role->GetQingyuan()->AddTodayHunyanTimes();

		m_role->GetQingyuan()->SendMarryInfo();
		lover_role->GetQingyuan()->SendMarryInfo();

		m_param.cur_marry_stauts = QINGYUAN_MARRY_STATUS_INVITE_GUESTS;
		lover_role->GetQingyuan()->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_INVITE_GUESTS);

		m_param.wedding_yuyue_seq = (char)seq;
		lover_role->GetQingyuan()->SetWeddingYuYueSeq((char)seq);

		m_param.is_have_hunyan_times = 0;
		lover_role->GetQingyuan()->SetIsHaveHunYanTimes(0);

		this->SendWeddingRoleInfo(true);
		lover_role->GetQingyuan()->SendWeddingRoleInfo(true);

		static Protocol::SCQingYuanAllInfo qyai;

		qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_YUYUE_SUCC;

		EngineAdapter::Instance().NetSend(lover_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
		m_role->GetQingyuan()->SendWeddingYuYueFlag();
		lover_role->GetQingyuan()->SendWeddingYuYueFlag();
	}
	else
	{
		lover_role->NoticeNum(errornum::EN_WEDDING_YUYUE_DISAGREE);
	}

	{
		// 日志
		gamelog::g_log_qingyuan.printf(LL_INFO, "AppointmantMarryTimeRet::user[%d, %s], target_user[%d, %s], seq[%d], is_agree[%d]",
			m_role->GetUID(), m_role->GetName(), lover_role->GetUID(), lover_role->GetName(), seq, is_agree);
	}
}

void Qingyuan::SendWeddingYuYueInfo()
{
	static Protocol::SCQingYuanWeddingAllInfo qywai;

	int yuyue_seq = m_param.wedding_yuyue_seq;
	if (yuyue_seq < 0 || yuyue_seq >= WEDDING_YUYUE_TIME_MAX)
	{
		return;
	}

	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[yuyue_seq];

	qywai.role_id = yuyue_info.role_id;
	qywai.lover_role_id = yuyue_info.lover_role_id;
	qywai.can_invite_guest_num = yuyue_info.can_invite_guest_num;
	qywai.wedding_type = yuyue_info.wedding_type;
	qywai.wedding_yuyue_seq = yuyue_info.wedding_yuyue_seq;

	int count = 0;

	//// 遍历宾客列表，发送id给客户端
	//auto activity_wedding = dynamic_cast<ActivityWedding *>(ActivityManager::Instance().GetActivity(ACTIVITY_TYPE_WEDDING));
	//if (!activity_wedding)
	//{
	//	return;
	//}
	//auto guest_list = activity_wedding->GetGuestListByIdx(yuyue_info.wedding_yuyue_seq);
	//for (auto role_id : guest_list)
	//{
	//	UserCacheNode *guest_cache_node = UserCacheManager::Instance().GetUserNode(role_id);
	//	if (NULL != guest_cache_node)
	//	{
	//		qywai.guests_list[count].user_id = role_id;
	//		guest_cache_node->GetName(qywai.guests_list[count].name);

	//		count++;
	//	}
	//}

	//qywai.count = count;
	//qywai.has_invite_guests_num = (char)count;

	int length = sizeof(qywai) - sizeof(qywai.guests_list[0]) * (WEDDING_GUESTS_MAX_NUM - count);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&qywai, length);
}

void Qingyuan::SendWeddingRoleInfo(bool is_popup)
{
	static Protocol::SCQingYuanAllInfo qyai;

	qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_ROLE_INFO;
	qyai.param_ch1 = m_param.hunyan_type;
	qyai.param_ch2 = m_param.is_have_hunyan_times;
	qyai.param_ch3 = m_param.cur_marry_stauts;
	qyai.param_ch4 = m_param.wedding_yuyue_seq;
	qyai.param2 = (int)(is_popup ? 1 : 0);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
}

void Qingyuan::SendWeddingYuYueFlag()
{
	static Protocol::SCQingYuanAllInfo qyai;

	WeddingParam &wedding_param = WorldStatus2::Instance().GetWeddingParam();

	qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_WEDDING_YUYUE_FLAG;
	if (IsValidYuyueSeq(m_param.wedding_yuyue_seq))
	{
		qyai.param_ch1 = wedding_param.yuyue_info[(int)m_param.wedding_yuyue_seq].wedding_type;
	}
	else
	{
		qyai.param_ch1 = -1;
	}
	qyai.param2 = wedding_param.wedding_yuyue_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
}

void Qingyuan::SendQingyuanLoverInfo()
{
	UserCacheNode *lover_node = UserCacheManager::Instance().GetUserNode(m_role->GetLoverUid());
	if (NULL == lover_node)
	{
		return;
	}

	static Protocol::SCQingYuanAllInfo qyai;

	qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_LOVER_INFO;
	qyai.param2 = lover_node->uid;
	qyai.param_ch1 = lover_node->prof;
	lover_node->GetName(qyai.role_name);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
}

bool Qingyuan::IsValidYuyueSeq(char seq)
{
	if (seq > 0 && seq < WEDDING_YUYUE_TIME_MAX)
	{
		return true;
	}
	return false;
}