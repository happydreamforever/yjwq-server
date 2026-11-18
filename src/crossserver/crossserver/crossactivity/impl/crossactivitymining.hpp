#ifndef __CROSS_MINIG_HPP__
#define __CROSS_MINIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"

#include "crossactivity/crossactivity.hpp"

class CrossActivityMining : public CrossActivity
{
public:
	CrossActivityMining(CrossActivityManager *cross_activity_manager);
	virtual ~CrossActivityMining();

	virtual void Init();

	virtual void Update(unsigned long interval, time_t now_second);
	virtual void OnDayChange();

	virtual bool CheckCanStartCross(const UniqueUserID &unique_user_id, int merge_server_id = 0);

	virtual void OnCrossUserLogin(CrossUser *cross_user);

	void OnReceiveInfoSync(crossgameprotocal::GameCrossMiningInfoSync * mis);

private:
	time_t CalcActivityNextOpenTime();
	virtual void OnChangeToNextStatus();
	void ClearRankTitle();

	int m_open_cfg_idx;
};

#endif