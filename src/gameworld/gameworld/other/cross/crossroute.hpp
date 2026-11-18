#ifndef __CROSS_ROUTE__
#define __CROSS_ROUTE__

#include "servercommon/internalprotocal/crossgameprotocal.h"

class GlobalUser;

class CrossRoute
{
public:
	static CrossRoute & Instance();

	void OnCrossMultiuserChallengeScoreRankReward(crossgameprotocal::CrossGameMultiuserChallengeScoreRankReward *cgmcsrr);

private:
	CrossRoute();
	~CrossRoute();
};

#endif // __CROSS_ROUTE__

