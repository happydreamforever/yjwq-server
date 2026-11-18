#pragma once
#ifndef __WEEK_PAOHUAN_TASK_HPP__
#define __WEEK_PAOHUAN_TASK_HPP__
#include <set>
#include "gamedef.h"
#include "servercommon/taskdef.hpp"
#include "protocal/msgnpc.h"
#include "task/taskpool.h"

class Role;

class WeekPaoHuanTask
{
public:
	WeekPaoHuanTask();
	~WeekPaoHuanTask();

	void SetRole(Role *role) { m_role = role; }
	void InitParam(Role *role, const WeekPaoHuanParam &param);
	void GetInitParam(WeekPaoHuanParam *param);
	void OnRoleLogin();
	void OnWeekChange();
	void CheckAndAcceptTask(int to_level);

	bool CanAcceptTask(bool is_notify = false);
	void OnRemoveTask(TaskID task_id, bool is_complete);
	bool DoReward(const TaskCfg *task_cfg);
	void AddRandomTask(TaskID except_task_id);
	void SendWeekPaoHuanInfo(int notify_reason = Protocol::WEEK_PAOHUAN_NOTIFY_REASON_DEFALUT);

private:

	Role *m_role;
	WeekPaoHuanParam m_param;
	std::set<TaskID> m_complete_task_id_set;
};

#endif