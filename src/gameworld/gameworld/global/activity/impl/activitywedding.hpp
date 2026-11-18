#ifndef __ACTIVITY_WEDDING_HPP__
#define __ACTIVITY_WEDDING_HPP__

#include "global/activity/activity.hpp"

static const int WEDDING_HUNYAN_MAX_COUNT = 23;				// 每天23场婚宴

class ActivityWedding : public Activity
{
public:
	ActivityWedding(ActivityManager *activity_manager);
	virtual ~ActivityWedding();

	virtual void Update(unsigned long interval, time_t now_second);
	inline bool IsValidHunyanIdx(int hunyan_idx);
	bool AddRoleIdIntoGuestList(int uid, int hunyan_idx);	// 添加roleid到宾客列表
	bool RemoveRoleIdIntoGuestList(int uid, int hunyan_idx);// 从宾客列表中删除roleid
	bool RoleIdIsInGuestList(int uid, int hunyan_idx);		// roleid是否在宾客列表
	void ClearGuestListByHunyanIdx(int hunyan_idx);				// 清掉某场次婚宴的宾客列表
	const std::set<int>& GetGuestListByIdx(int hunyan_idx);		// 获取某场次的婚宴宾客列表

private:
	int old_activity_status;
	std::set<int> guest_role_id_list[WEDDING_HUNYAN_MAX_COUNT];		// 临时存储所有婚宴宾客列表
};

#endif // __ACTIVITY_WEDDING_HPP__

