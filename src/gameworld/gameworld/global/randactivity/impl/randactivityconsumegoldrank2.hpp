#ifndef __RANDACTIVITY_CONSUME_GOLD_RANK_2__
#define __RANDACTIVITY_CONSUME_GOLD_RANK_2__

#include "global/randactivity/randactivity.hpp"

class RandActivityConsumeGoldRank2 : public RandActivity
{
public:
	RandActivityConsumeGoldRank2(RandActivityManager *rand_activity_manager);
	virtual ~RandActivityConsumeGoldRank2();

	virtual void OnSpecialActivityStatusChange(int from_status, int to_status);
};

#endif //__RANDACTIVITY_CONSUME_GOLD_RANK_2__


