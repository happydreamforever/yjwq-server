#ifndef __RAND_ACTIVITY_SHAKE_MONEY_HPP__
#define __RAND_ACTIVITY_SHAKE_MONEY_HPP__

#include "global/randactivity/randactivity.hpp"

class RandActivityShakeMoney : public RandActivity
{
public:
	RandActivityShakeMoney(RandActivityManager *rand_activity_manager);
	virtual ~RandActivityShakeMoney();
};

#endif

