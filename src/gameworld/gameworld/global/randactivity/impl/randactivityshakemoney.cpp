#include "stdafx.h"
#include "randactivityshakemoney.hpp"
#include "world.h"
#include "global/randactivity/randactivitymanager.hpp"
#include "config/logicconfigmanager.hpp"

RandActivityShakeMoney::RandActivityShakeMoney(RandActivityManager *rand_activity_manager)
: RandActivity(rand_activity_manager, RAND_ACTIVITY_TYPE_SHAKE_MONEY)
{

}

RandActivityShakeMoney::~RandActivityShakeMoney()
{

}


