#ifndef __CROSS_ACTIVITY_CROSS_TIANJIANG_BOSS_HPP__
#define __CROSS_ACTIVITY_CROSS_TIANJIANG_BOSS_HPP__

#include "crossactivity/crossactivity.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include <map>

class CrossActivityTianjiangBoss : public CrossActivity
{
public:
	CrossActivityTianjiangBoss(CrossActivityManager *cross_activity_manager);
	~CrossActivityTianjiangBoss();

	virtual void Init();
	virtual void OnRegisterGameServer(NetID global_netid);
	virtual void OnCrossUserLogin(CrossUser *cross_user);
	virtual bool CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id = 0) { return true; }

private:
	virtual void OnChangeToNextStatus();
};

#endif // __CROSS_ACTIVITY_1V1_HPP__


