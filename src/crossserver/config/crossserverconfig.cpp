#include "crossserverconfig.h"
#include "servercommon/serverconfig/crosscommonconfig.hpp"
#include "servercommon/serverconfig/crossxiuluotowercommonconfig.hpp"
#include "servercommon/serverconfig/cross1v1commonconfig.hpp"
#include "servercommon/serverconfig/crossmultiuserchallengeconfig.hpp"
#include "servercommon/serverconfig/crosstuanzhanconfig.hpp"
#include "servercommon/serverconfig/crosspastureconfig.hpp"
#include "servercommon/serverconfig/crossbossconfig.hpp"
#include "servercommon/serverconfig/crosshotspringconfig.hpp"
#include "servercommon/serverconfig/crossshuijingconfig.hpp"
#include "servercommon/serverconfig/crossguildbattleconfig.hpp"
#include "servercommon/serverconfig/localconfig.hpp"
#include "servercommon/serverconfig/crossrandactivityopenconfig.hpp"
#include "servercommon/serverconfig/crosstianjiangbossconfig.hpp"
#include "servercommon/serverconfig/crossshenwubossconfig.hpp"
#include "servercommon/serverconfig/crossfishingconfig.hpp"
#include "servercommon/serverconfig/crosscommonbossconfig.hpp"
#include "servercommon/serverconfig/cloudpurchaseconfig.hpp"
#include "gameworld/gameworld/protocal/msgmining.h"
#include "gameworld/gameworld/protocal/msgmining.h"
#include "gameworld/gameworld/protocal/msgmining.h"

CrossServerConfig::CrossServerConfig()
{

}

CrossServerConfig::~CrossServerConfig()
{

}

CrossServerConfig & CrossServerConfig::Instance()
{
	static CrossServerConfig inst;
	return inst;
}

bool CrossServerConfig::Init(const std::string &path, std::string *err)
{
	std::string configpath;

	configpath = "cross_common.xml";
	if (!CrossCommonConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_xiuluotower.xml";
	if (!CrossXiuluoTowerCommonConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_1v1.xml";
	if (!Cross1V1CommonConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_mutiuserchallenge.xml";
	if (!CrossMultiUserChallengeConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_tuanzhan.xml";
	if (!CrossTuanzhanConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_pasture.xml";
	if (!CrossPastureConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_boss.xml";
	if (!CrossBossConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_hotspring.xml";
	if (!CrossHotSpringConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_shuijing.xml";
	if (!CrossShuiJingConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_guildbattle.xml";
	if (!CrossGuildBattleConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_tianjiang_boss.xml";
	if (!CrossTianjiangBossConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_shenwu_boss.xml";
	if (!CrossShenwuBossConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_common_boss.xml";
	if (!CrossCommonBossConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cloud_purchase.xml";
	if (!CloudPurchaseConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_mining.xml";
	if (!CrossMiningConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	configpath = "cross_fishing.xml";
	if (!CrossFishingConfig::Instance().Init(path + configpath, err))
	{
		return false;
	}

	char rand_open_cfg_path[256] = { 0 };
	SNPRINTF(rand_open_cfg_path, sizeof(rand_open_cfg_path), "cross_randactivity_open_cfg_%d.xml", LocalConfig::Instance().GetRandActZhuanfuType());
	if (!CrossRandActivityOpenConfig::Instance().Init(path + rand_open_cfg_path, err))
	{
		return false;
	}

	return true;
}



