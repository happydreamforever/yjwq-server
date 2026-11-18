//-------------------------------------------------------------------------------------------

// 角色在线缓存，下线后保留若干秒，然后就不保存了

//-------------------------------------------------------------------------------------------

#ifndef __ROLE_ONLINE_CACHE_MANAGER_HPP__
#define __ROLE_ONLINE_CACHE_MANAGER_HPP__

#include <unordered_map>
#include <set>
#include "servercommon/servercommon.h"
#include "roleonlinecachedef.hpp"

class Role;

class RoleOnlineCacheManager
{
public:
	static RoleOnlineCacheManager & Instance();

	void Update(unsigned long interval, time_t now_second);
	void OnRoleLogin(Role *role);
	void OnRoleLogout(Role *role);

	//RoleOnlineCacheData * GetRoleOnlineData(int uid);

	void PushGetGoldTask(int uid, int gold_num, int reason);
	bool PopGetGoldTask(int uid, int *gold, int *reason);

private:
	RoleOnlineCacheManager() {}
	~RoleOnlineCacheManager() {}

	std::unordered_map<int, RoleOnlineCacheData> m_online_data_cache;				// 在线缓存
	std::set<int> m_delay_remove_uid_set;											// 延时删除缓存玩家
};

#endif