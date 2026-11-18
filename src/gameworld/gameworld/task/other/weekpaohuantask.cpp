#include "weekpaohuantask.hpp"
#include "servercommon/string/gameworldstr.h"
#include "obj/character/role.h"
#include "task/taskpool.h"
#include "item/knapsack.h"
#include "other/route/mailroute.hpp"
#include "task/newtaskmanager.h"
#include "protocal/msgnpc.h"

WeekPaoHuanTask::WeekPaoHuanTask() : m_role(nullptr)
{
}

WeekPaoHuanTask::~WeekPaoHuanTask()
{

}

void WeekPaoHuanTask::InitParam(Role *role, const WeekPaoHuanParam &param)
{
	m_role = role;
	m_param = param;
}

void WeekPaoHuanTask::GetInitParam(WeekPaoHuanParam *param)
{
	*param = m_param;
}

void WeekPaoHuanTask::OnRoleLogin()
{
	this->SendWeekPaoHuanInfo();
	this->CheckAndAcceptTask(m_role->GetLevel());
}

void WeekPaoHuanTask::OnWeekChange()
{
	m_param.complete_count = 0;

	int task_id = 0;
	if (m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_WEEK_PAOHUAN, &task_id))
	{
		m_role->GetTaskManager()->GiveupTask(task_id, true);

		ROLE_LOG_QUICK6(LOG_TYPE_GIVEUP_TASK, m_role, TASK_TYPE_WEEK_PAOHUAN, task_id, NULL, NULL);
	}

	if (this->CanAcceptTask())
	{
		this->AddRandomTask(task_id);
	}
}

void WeekPaoHuanTask::CheckAndAcceptTask(int to_level)
{
	int task_id = 0;
	if (!m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_WEEK_PAOHUAN, &task_id))
	{
		if (this->CanAcceptTask())
		{
			task_id = TASKPOOL->GetWeekPaoHuanFirstTaskID(to_level);
			m_role->GetTaskManager()->AcceptTask(task_id);
			this->SendWeekPaoHuanInfo(Protocol::WEEK_PAOHUAN_NOTIFY_REASON_ADD_TASK);
		}
	}
}

bool WeekPaoHuanTask::CanAcceptTask(bool is_notify)
{
	if (m_param.complete_count >= TASKPOOL->GetWeekPaoHuanMaxCompleteCount())
	{
		return false;
	}

	return true;
}

void WeekPaoHuanTask::OnRemoveTask(TaskID task_id, bool is_complete)
{
	const TaskCfg *task_cfg = TASKPOOL->GetCfgByTaskID(task_id);
	if (NULL != task_cfg && TASK_TYPE_WEEK_PAOHUAN == task_cfg->task_type)
	{
		if (is_complete)
		{
			if (m_param.complete_count < TASKPOOL->GetWeekPaoHuanMaxCompleteCount())
			{
				++m_param.complete_count;
				this->AddRandomTask(task_id);
			}
		}
	}
}

bool WeekPaoHuanTask::DoReward(const TaskCfg *task_cfg)
{
	if (nullptr == task_cfg || task_cfg->task_type != TASK_TYPE_WEEK_PAOHUAN) return false;

	const WeekPaoHuanTaskRewardCfg *reward_cfg = TASKPOOL->GetWeekPaoHuanTaskRewardCfg(m_param.complete_count);
	if (nullptr == reward_cfg)
	{
		return false;
	}
	
	const WeekPaoHuanTaskFixCfg *fix_cfg = TASKPOOL->GetWeekPaoHuanTaskFixCfg(m_role->GetLevel());
	if (nullptr == fix_cfg)
	{
		return false;
	}

	long long reward_exp = reward_cfg->reward_exp;
	reward_exp *= fix_cfg->exp_ratio;

	m_role->AddExp(reward_exp, "WeekPaoHuanTask::OnCompleteTask");

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(reward_cfg->item_count))
	{
		static MailContentParam content_param; content_param.Reset();

		for (int i = 0; i < reward_cfg->item_count && i < MAX_ATTACHMENT_ITEM_NUM; ++i)
		{
			content_param.item_list[i].item_id = reward_cfg->item_list[i].item_id;
			content_param.item_list[i].num = reward_cfg->item_list[i].num * fix_cfg->item_num_ratio;
			content_param.item_list[i].is_bind = reward_cfg->item_list[i].is_bind;
			++content_param.item_count;
		}

		int length = SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_week_paohuan_task_finish_mail_content);
		if (length > 0)
		{
			MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, content_param);
		}
	}
	else
	{
		m_role->GetKnapsack()->PutList(reward_cfg->item_count, reward_cfg->item_list, PUT_REASON_WEEK_PAOHUAN_REWARD);
	}

	if (reward_cfg->extra_item_count > 0)
	{
		if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(reward_cfg->extra_item_count))
		{
			static MailContentParam content_param; content_param.Reset();

			for (int i = 0; i < reward_cfg->extra_item_count && i < MAX_ATTACHMENT_ITEM_NUM; ++i)
			{
				content_param.item_list[i].item_id = reward_cfg->extra_item_list[i].item_id;
				content_param.item_list[i].num = reward_cfg->extra_item_list[i].num * fix_cfg->item_num_ratio;
				content_param.item_list[i].is_bind = reward_cfg->extra_item_list[i].is_bind;
				++content_param.item_count;
			}

			int length = SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_week_paohuan_task_extra_reward_mail_content);
			if (length > 0)
			{
				MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, content_param);
			}
		}
		else
		{
			m_role->GetKnapsack()->PutList(reward_cfg->extra_item_count, reward_cfg->extra_item_list, PUT_REASON_WEEK_PAOHUAN_EXTRA_REWARD);
		}
	}

	return true;
}

void WeekPaoHuanTask::AddRandomTask(TaskID except_task_id)
{
	if (m_param.complete_count >= TASKPOOL->GetWeekPaoHuanMaxCompleteCount())
	{
		return;
	}

	const TaskID accept_task_id = TASKPOOL->GetWeekPaoHuanRandomTaskID(m_role->GetLevel(), except_task_id);

	const TaskCfg *task_cfg = TASKPOOL->GetCfgByTaskID(accept_task_id);
	if (nullptr == task_cfg || task_cfg->task_type != TASK_TYPE_WEEK_PAOHUAN)
	{
		return;
	}

	if (accept_task_id != 0)
	{
		m_role->GetTaskManager()->AcceptTask(accept_task_id, false, true, true);
	}
	else
	{
		gamelog::g_log_task.printf(LL_INFO, "WeekPaoHuanTask::AddRandomTask user:%d %s failed, last_task_id:%d",
			m_role->GetUID(), m_role->GetName(), except_task_id);
	}

	this->SendWeekPaoHuanInfo();
}

void WeekPaoHuanTask::SendWeekPaoHuanInfo(int notify_reason)
{
	static Protocol::SCWeekPaohuanTaskInfo wphti;

	wphti.notify_reason = notify_reason;
	wphti.complete_times = m_param.complete_count;

	int task_id = 0;
	bool is_accpet = m_role->GetTaskManager()->GetTaskIdByType(TASK_TYPE_WEEK_PAOHUAN, &task_id);

	wphti.is_accept = is_accpet ? 1 : 0;
	wphti.task_id = static_cast<TaskID>(task_id);

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&wphti, sizeof(wphti));
}
