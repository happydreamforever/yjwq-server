#ifndef __TUMO_TASK_HPP__
#define __TUMO_TASK_HPP__

#include "task/taskpool.h"

class Role;

class DailyTask
{
public:
	DailyTask();
	~DailyTask();

	void SetRole(Role *role) { m_role = role; }

	void Update(time_t now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void SendTuMoTaskInfo(short notify_reason = 0);
	void OnCommitTask(bool is_commit_all, TaskID task_id);

	void OnAddTask(TaskID task_id, bool is_init);
	void OnRemoveTask(TaskID task_id, bool is_complete);
	bool CanAcceptTask(bool notify = false);
	bool DoReward(const TaskCfg *task_cfg);

	void FetchCompleteAllTaskReward();

	bool SetCount(int count, bool only_reduce);

	bool AllTaskComplete() { return !this->HasLeftCount(); }

private:
	void ResetDailyTask(bool is_silent = false, TaskID remove_task_id = 0);
	bool HasLeftCount();
	void OnOneKeyFinishAllTumoTask();
	void OnCommitOneTask(TaskID task_id);
	bool SendFinishRewardToUser();

	Role *m_role;

	time_t m_check_task_timestamp;
	TaskID m_last_dailytask_fb_scene_id;
};

#endif // __TUMO_TASK_HPP__

