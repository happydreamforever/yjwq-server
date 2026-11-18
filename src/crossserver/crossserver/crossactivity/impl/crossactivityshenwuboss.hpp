#ifndef __CROSS_ACTIVITY_CROSS_SHENWU_BOSS_HPP__
#define __CROSS_ACTIVITY_CROSS_SHENWU_BOSS_HPP__

#include "crossactivity/crossactivity.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include <map>

class CrossActivityShenwuBoss : public CrossActivity
{
public:
	CrossActivityShenwuBoss(CrossActivityManager *cross_activity_manager);
	~CrossActivityShenwuBoss();

	virtual void Init();
	virtual void OnRegisterGameServer(NetID global_netid);
	virtual void Update(unsigned long interval, time_t now_second) override;
	virtual void OnCrossUserLogin(CrossUser *cross_user);
	virtual bool CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id = 0) { return true; }

private:
	void SendCanEnterSceneNotice();
	virtual void OnChangeToNextStatus();
	
};

#endif // __CROSS_ACTIVITY_1V1_HPP__


