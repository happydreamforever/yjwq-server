#include "tumotask.hpp"
#include "task/taskpool.h"
#include "task/taskrecorder.h"
#include "engineadapter.h"
#include "servercommon/errornum.h"
#include "config/logicconfigmanager.hpp"
#include "other/vip/vipconfig.hpp"
#include "config/joinlimitconfig.hpp"
#include "other/event/eventhandler.hpp"
#include "obj/character/role.h"
#include "other/route/mailroute.hpp"
#include "item/itempool.h"
#include "gamelog.h"
#include "item/knapsack.h"
#include "task/newtaskmanager.h"
#include "other/vip/vip.hpp"
#include "other/daycounter/daycounter.hpp"
#include "other/sublock/sublock.hpp"
#include "protocal/msgnpc.h"

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

DailyTask::DailyTask()
	: m_role(NULL), m_check_task_timestamp(0), m_last_dailytask_fb_scene_id(0)
{

}

DailyTask::~DailyTask()
{

}

void DailyTask::Update(time_t now_second)
{
	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_DAILY_TASK, &limit_unit);

	if (!is_limit || m_role->GetLevel() >= limit_unit.level)
	{
		time_t now = EngineAdapter::Instance().Time();
		if (now >= m_check_task_timestamp + 3)
		{
			m_check_task_timestamp = now;

			this->ResetDailyTask();
		}
	}
}

void DailyTask::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		int task_id = 0;
		if (m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_DAILY, &task_id))
		{
			m_role->GetTaskManager()->GiveupTask(task_id, true);

			ROLE_LOG_QUICK6(LOG_TYPE_GIVEUP_TASK, m_role, TASK_TYPE_DAILY, task_id, NULL, NULL);
		}

		this->ResetDailyTask(true);
	}
}

void DailyTask::SendTuMoTaskInfo(short notify_reason)
{
	Protocol::SCTuMoTaskInfo tmti;
	tmti.notify_reason = notify_reason;
	tmti.commit_times = m_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT);
	
	int task_id = 0;
	tmti.is_accept = (m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_DAILY, &task_id) ? 1 : 0);
	tmti.has_fetch_complete_all_reward = (char)m_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES);
	tmti.task_id = static_cast<TaskID>(task_id);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&tmti, sizeof(tmti));
}

void DailyTask::OnCommitTask(bool is_commit_all, TaskID task_id)
{
	if (is_commit_all)
	{
		this->OnOneKeyFinishAllTumoTask();
	}
	else
	{
		this->OnCommitOneTask(task_id);
	}
}

bool DailyTask::SetCount(int count, bool only_reduce)
{
	if (count < 0 || count > DAILY_ONEDAY_COMMIT_MAX) return false;

	if (only_reduce && count >= m_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT)) return false;

	m_role->GetDayCounter()->DayCountSet(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT, count);
	this->SendTuMoTaskInfo();

	return true;
}

void DailyTask::ResetDailyTask(bool is_silent, TaskID remove_task_id)
{
	if (!this->CanAcceptTask())
	{
		return;
	}
	
	int task_id = 0;
	if (!m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_DAILY, &task_id))
	{
		if (m_role->GetLevel() <= TASKPOOL->GetFixDailyTaskLevel())
		{
			int fix_first_daily_task = TASKPOOL->GetFixFirstDailyTask();
			if (0 == remove_task_id)
			{
				task_id = fix_first_daily_task;
			}
			else
			{
				task_id = ++remove_task_id;

				if (task_id - DAILY_ONEDAY_COMMIT_MAX >= fix_first_daily_task)
				{
					task_id = fix_first_daily_task;
				}
			}
		}
		else
		{
			if (!TASKPOOL->RandDailyTaskByRoleLevel(m_role->GetLevel(), &task_id, m_last_dailytask_fb_scene_id)) 
			{
				return;
			}
		}
		
		const TaskCfg *tumo_task = TASKPOOL->GetCfgByTaskID(task_id);
		if (NULL != tumo_task && TASK_TYPE_DAILY == tumo_task->task_type) 
		{
			if (!m_role->GetTaskManager()->AcceptTask(task_id, true, is_silent))
			{
				// donothing
			}
			this->SendTuMoTaskInfo();
		}
		else
		{
			gamelog::g_log_daily_task.printf(LL_INFO, "ResetDailyTask no taskid:%d error", task_id);
		}
	}
}

bool DailyTask::HasLeftCount()
{
	return m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT, DAILY_ONEDAY_COMMIT_MAX);
}

void DailyTask::OnAddTask(TaskID task_id, bool is_init)
{
	if (is_init)
	{
		return;
	}

	const TaskCfg *task_cfg = TASKPOOL->GetCfgByTaskID(task_id);
	if (NULL != task_cfg && TASK_TYPE_DAILY == task_cfg->task_type)
	{
		this->SendTuMoTaskInfo(Protocol::TUMO_NOTIFY_REASON_ADD_TASK);

		EventHandler::Instance().OnAcceptDailyTask(m_role);
	}
}

void DailyTask::OnRemoveTask(TaskID task_id, bool is_complete)
{
	int trial_trunk_task_id = TASKPOOL->GetDailyPreTask();
	if (trial_trunk_task_id == task_id)
	{
		this->ResetDailyTask();
		this->SendTuMoTaskInfo();
	}

	const TaskCfg *task_cfg = TASKPOOL->GetCfgByTaskID(task_id);
	if (NULL != task_cfg && TASK_TYPE_DAILY == task_cfg->task_type)
	{
		if (is_complete)
		{
			m_last_dailytask_fb_scene_id = task_cfg->c_param1;
			EventHandler::Instance().OnCompleteDailyTask(m_role, 1);

			if (!this->HasLeftCount())
			{
				if (this->SendFinishRewardToUser())
				{
					m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES);
				}
			}

			this->ResetDailyTask(false, task_id);
		}
		else
		{
			this->SendTuMoTaskInfo(Protocol::TUMO_NOTIFY_REASON_REMOVE_TASK);
		}
	}
}

bool DailyTask::CanAcceptTask(bool notify)
{
	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_DAILY_TASK, &limit_unit);

	if (is_limit && m_role->GetLevel() < limit_unit.level)
	{
		if (notify) m_role->NoticeNum(errornum::EN_TASK_ACCEPT_LEVEL);
		return false;
	}

	if (!m_role->GetTaskRecorder()->IsFinished(TASKPOOL->GetDailyPreTask())) 
	{
		if (notify) m_role->NoticeNum(errornum::EN_TUMO_PRETASK_UNCOMPLETE);
		return false;
	}

	if (!this->HasLeftCount())
	{
		if (notify) m_role->NoticeNum(errornum::EN_TUMO_TASK_ACCEPT_NO_COUNT);
		return false;
	}

	int task_id = 0;
	if (m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_DAILY, &task_id))
	{
		if (notify) m_role->NoticeNum(errornum::EN_TUMO_ALREADY_HAS_TASK);
		return false;
	}

	return true;
}

bool DailyTask::DoReward(const TaskCfg *task_cfg) 
{
	if (NULL == task_cfg || TASK_TYPE_DAILY != task_cfg->task_type)
	{
		return false;
	}

	const DailyTaskReward *task_reward = TASKPOOL->GetDailyReward(m_role->GetLevel());
	if (NULL == task_reward)
	{
		return false;
	}
	
	if (task_reward->exp > 0)
	{
		m_role->AddExp(task_reward->exp, "DailyTaskReward");
	}
	if (task_reward->bind_coin > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddCoinBind(task_reward->bind_coin, "DailyTaskReward");
	}

	ROLE_LOG_QUICK10(LOG_TYPE_DAILY_TASK_COMPLETE, m_role, m_role->GetLevel(), task_cfg->task_id, "CommonReward", NULL, 1, task_reward->exp, task_reward->bind_coin, 0);
	return true;
}

void DailyTask::FetchCompleteAllTaskReward()
{
	if (this->HasLeftCount())
	{
		m_role->NoticeNum(errornum::EN_TUMO_COMPLETE_ALL_TASK_FIRST);
		return;
	}

	if (!m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES, 1))
	{
		m_role->NoticeNum(errornum::EN_TUMO_HAS_FETCH_COMPLETE_ALL_REWARD);
		return;
	}

	const DailyTaskReward *reward_cfg = TASKPOOL->GetDailyReward(m_role->GetLevel());
	if (NULL == reward_cfg)
	{
		return;
	}

	m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES);

	m_role->GetKnapsack()->PutListOrMail(reward_cfg->complete_all_daily_reward_itemlist, PUT_REASON_DAILY_TASK_REWARD);

	if (reward_cfg->complete_all_daily_reward_coin > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddCoinBind(reward_cfg->complete_all_daily_reward_coin, "CompleteAllDailyReward");
	}

	this->SendTuMoTaskInfo();
}

void DailyTask::OnOneKeyFinishAllTumoTask()
{
	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_DAILY_TASK, &limit_unit);

	if (is_limit && m_role->GetLevel() < limit_unit.level) 
	{
		return;
	}

	int vip_level = m_role->GetVip()->GetVipLevel();
	int can_do = LOGIC_CONFIG->GetVipConfig().GetAuthParam(vip_level, VAT_FINISH_ALL_DAILY_TASK);
	if (0 == can_do)
	{
		m_role->NoticeNum(errornum::EN_VIP_LEVEL_NOT_ENOUGH);
		return;
	}

	if (!m_role->GetTaskRecorder()->IsFinished(TASKPOOL->GetDailyPreTask())) 
	{
		m_role->NoticeNum(errornum::EN_TUMO_PRETASK_UNCOMPLETE);
		return;
	}

	const DailyTaskReward *task_reward = TASKPOOL->GetDailyReward(m_role->GetLevel());
	if (NULL == task_reward)
	{
		return;
	}

	int task_committimes = m_role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_COMMIT_DAILY_TASK_COUNT);

	int left_times = DAILY_ONEDAY_COMMIT_MAX - task_committimes;
	if (left_times <= 0)
	{
		m_role->NoticeNum(errornum::EN_TUMO_TASK_NO_TASK);
		return;
	}

	if (left_times > DAILY_ONEDAY_COMMIT_MAX)
	{
		left_times = DAILY_ONEDAY_COMMIT_MAX;
	}

	int need_gold = left_times * TASKPOOL->GetDailyFinishDoubleGold();

	if (m_role->GetSublock()->CheckHasLock()) 
	{
		return;
	}
	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "OneKeyFinishTumo"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int task_id = 0;
	if (m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_DAILY, &task_id))
	{
		m_role->GetTaskManager()->GiveupTask(task_id);

		// 实际上当作完成了任务
		ROLE_LOG_QUICK6(LOG_TYPE_COMMIT_TASK, m_role, TASK_TYPE_DAILY, task_id, NULL, NULL);

		m_role->GetTaskManager()->taskCommitRandomReward(TASK_TYPE_DAILY, left_times, 1);
	}

	long long reward_exp = task_reward->exp * DAILY_GOLD_COMMIT_REWARD_TIMES * left_times;
	if (reward_exp > 0)
	{
		m_role->AddExp(reward_exp, "OneKeyDailyTaskReward");
	}

	int reward_bind_coin = task_reward->bind_coin * DAILY_GOLD_COMMIT_REWARD_TIMES * left_times;
	if (reward_bind_coin > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddCoinBind(reward_bind_coin, "OneKeyDailyTaskReward");
	}

	EventHandler::Instance().OnCompleteDailyTask(m_role, left_times);

	for (int i = 0; i < left_times; ++ i)
	{
		int tmp_task_id = 0;
		if (TASKPOOL->RandDailyTaskByRoleLevel(m_role->GetLevel(), &tmp_task_id, m_last_dailytask_fb_scene_id)) 
		{
			m_role->GetTaskManager()->OnCommitOneTask(static_cast<TaskID>(tmp_task_id));
		}
	}

	if (!this->HasLeftCount())
	{
		if (this->SendFinishRewardToUser())
		{
			m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES);
		}
	}

	this->SendTuMoTaskInfo();

	{
		gamelog::g_log_daily_task.printf(LL_INFO, "DailyTask::OnOneKeyFinishAllTumoTask user[%d, %s], complete_times[%d], use_all_gold[%d], reward_exp[%lld]",
			m_role->GetUID(), m_role->GetName(), left_times, need_gold, reward_exp);

		ROLE_LOG_QUICK10(LOG_TYPE_DAILY_TASK_COMPLETE, m_role, m_role->GetLevel(), task_id, "OneKeyComplete", NULL, left_times, reward_exp, reward_bind_coin, 0);
	}
}

void DailyTask::OnCommitOneTask(TaskID task_id)
{
	const TaskCfg *task_cfg = TASKPOOL->GetCfgByTaskID(task_id);
	if (NULL == task_cfg)
	{
		return;
	}

	if (NULL == task_cfg || TASK_TYPE_DAILY != task_cfg->task_type)
	{
		return;
	}

	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_DAILY_TASK, &limit_unit);

	if (is_limit && m_role->GetLevel() < limit_unit.level) 
	{
		return;
	}

	bool task_isfinish = false;
	if (!m_role->GetTaskManager()->HasTask(task_id, &task_isfinish))
	{
		m_role->NoticeNum(errornum::EN_TUMO_TASK_NO_TASK);
		return;
	}
	if (!task_isfinish)
	{
		m_role->NoticeNum(errornum::EN_TUMO_TASK_NO_COMPLETE);
		return;
	}

	const DailyTaskReward *task_reward = TASKPOOL->GetDailyReward(m_role->GetLevel());
	if (NULL == task_reward)
	{
		return;
	}

	if (m_role->GetSublock()->CheckHasLock()) 
	{
		return;
	}

	int need_gold = TASKPOOL->GetDailyFinishDoubleGold();

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "OneTaskCommitTumo"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_role->GetTaskManager()->GiveupTask(task_id);
	
	m_role->GetTaskManager()->taskCommitRandomReward(TASK_TYPE_DAILY, 1, 1);
	// 实际上是完成了任务
	ROLE_LOG_QUICK6(LOG_TYPE_COMMIT_TASK, m_role, TASK_TYPE_DAILY, task_id, NULL, NULL);

	long long reward_exp = task_reward->exp * DAILY_GOLD_COMMIT_REWARD_TIMES;
	if (reward_exp > 0)
	{
		m_role->AddExp(reward_exp, "OneTaskDailyTaskReward");
	}

	int reward_bind_coin = task_reward->bind_coin * DAILY_GOLD_COMMIT_REWARD_TIMES;
	if (reward_bind_coin > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddCoinBind(reward_bind_coin, "OneTaskDailyTaskReward");
	}

	m_role->GetTaskManager()->OnCommitOneTask(static_cast<TaskID>(task_cfg->task_id));

	EventHandler::Instance().OnCompleteDailyTask(m_role, 1);

	if (!this->HasLeftCount())
	{	
		if (this->SendFinishRewardToUser())
		{
			m_role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES);
		}
	}

	this->ResetDailyTask(false, task_id);

	{
		gamelog::g_log_daily_task.printf(LL_INFO, "DailyTask::OnCommitOneTask user[%d, %s], use_all_gold[%d], reward_exp[%lld] reward_bind_coin[%d]",
			m_role->GetUID(), m_role->GetName(), need_gold, reward_exp, reward_bind_coin);

		ROLE_LOG_QUICK10(LOG_TYPE_DAILY_TASK_COMPLETE, m_role, m_role->GetLevel(), task_cfg->task_id, "DoubleReward", NULL, 1, reward_exp, reward_bind_coin, 0);
	}
}


bool DailyTask::SendFinishRewardToUser()
{
	if (!m_role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_FETCH_DAILY_COMPLETE_TASK_REWARD_TIMES, 1))
	{
		return false;
	}

	const DailyTaskReward *task_reward = TASKPOOL->GetDailyReward(m_role->GetLevel());
	if (NULL == task_reward)
	{
		return false;
	}

	static MailContentParam contentparam; contentparam.Reset();
	contentparam.coin_bind = task_reward->complete_all_daily_reward_coin;

	m_role->GetKnapsack()->PutListOrMail(task_reward->complete_all_daily_reward_itemlist, PUT_REASON_DAILY_TASK_REWARD);

	return true;
}