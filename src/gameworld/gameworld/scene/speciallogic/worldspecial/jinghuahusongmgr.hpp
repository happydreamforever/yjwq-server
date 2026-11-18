#ifndef _JINGHUASONG_MGR_HPP_
#define _JINGHUASONG_MGR_HPP_

#include "servercommon/servercommon.h"

class Role;

enum JH_HUSONG_STATUS
{
	JH_HUSONG_STATUS_NONE = 0,	// 没护送
	JH_HUSONG_STATUS_HS_FULL,   // 满载护送中
	JH_HUSONG_STATUS_HS_LOST,	// 损失护送中
	JH_HUSONG_STATUS_MAX,
};

class JingHuaHuSongMgr
{
public:
	static JingHuaHuSongMgr & Instance();

	void OnServerStart();
	void OnRoleLogin(Role *role);

	void Update(unsigned long interval, time_t now_second);

	void CheckJingHuaHusongTime(Role *role, time_t now_second);

	void OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos);
	void OnRoleDie(Role *die_role, Role *killer_role);
	void OnCommit(Role *role);
	void OnHusongTimeout(Role *role);
	void CheckBuffStatus(Role *role, bool is_add);

	void OnRoleHusongStatusChange(Role *role, int status, int type);
	bool IsLevelLimit(Role *role);
	bool IsHusongStatus(Role *role);
	int GetRemainGatherTimes(ObjID obj_id);
	unsigned int GetNextRefreshTime(ObjID obj_id);

	void SyncRoleHusongInfo(Role *role);
	void BroadcastHusongInfo(Role *role);

	void BuyGatherTimes(Role *role);
	void GmRefresh();
	void SendGatherInfo(Role *role);
	bool IsInJingHuaHusongScene(Role *role);

	bool CanSweep(Role* role);
	void Sweep(Role* role);
	short GetSweepLeftTimes(Role* role);
	void SetNextRefreshTime(UInt32 next_refresh_time);
	void OnFinish();

private:
	JingHuaHuSongMgr();
	~JingHuaHuSongMgr();

	void JinghuaRefreshNotice(int type);
	void BeRobbed(Role* role, Role* killer);

	UInt32 last_dayid;
	UInt32 m_next_try_refresh_time;

	bool m_isopen;
	bool m_is_finish;

	struct JingHuaHuSongControlParam
	{
		JingHuaHuSongControlParam() : last_refresh_gather_times(0), cur_remain_gather_times(0), next_try_refresh_time(0), gather_objid(0)
		{}

		int last_refresh_gather_times;
		int cur_remain_gather_times;
		UInt32 next_try_refresh_time;

		ObjID gather_objid;
	};

	std::vector<JingHuaHuSongControlParam> m_refresh_control_vec;
};

#endif




