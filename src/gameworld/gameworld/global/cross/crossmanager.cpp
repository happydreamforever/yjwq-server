#include "crossmanager.h"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "internalcomm.h"
#include "engineadapter.h"
#include "servercommon/serverconfig/localconfig.hpp"
#include "servercommon/serverconfig/crosscommonconfig.hpp"
#include "utility/configpath.h"
#include "crossusershadow.hpp"
#include "global/cross/crossuserregister.hpp"
#include "global/cross/crossactivity/crossrecordmanager.hpp"
#include "gamelog.h"
#include "config/sharedconfig/sharedconfig.h"
#include "servercommon/struct/roleallparam.hpp"
#include "world.h"

CrossManager::CrossManager() : m_cross_hello_timestamp(0)
{

}

CrossManager::~CrossManager()
{

}

CrossManager & CrossManager::Instance()
{
	static CrossManager cm;
	return cm;
}


void CrossManager::ConnectToCrossServerAsyn()
{
	if (this->IsCrossServerConnected() || this->IsCrossServerConnecting()) return;

	const CrossConfigItem cross_cfg = CrossConfig::Instance().GetCrossConfig();
	if (cross_cfg.cross_server_addr.Invalid()) return;

	int handle = -1;
	bool ret = InternalComm::Instance().NetConnectAsyn(cross_cfg.cross_server_addr.ipstr.c_str(), cross_cfg.cross_server_addr.port, &handle, CROSS_CONNECT_ASYN_TIME_OUT_MS);
	if (ret)
	{
		InternalComm::Instance().m_reconnet_cross_handle = handle;

		//gamelog::g_log_world.printf(LL_INFO, "[DEBUG] %u: ConnectToCrossServerAsyn ...\n", (unsigned int)EngineAdapter::Instance().Time());
	}
}

void CrossManager::DisconnectFromCrossServer()
{
	if (!this->IsCrossServerConnected()) return;

	NetID netid = InternalComm::Instance().m_cross_server_id;
	if ((NetID)-1 != netid)
	{
		InternalComm::Instance().NetDisconnect(netid);
	}
}

void CrossManager::OnConnectCrossServerSucc(NetID netid)
{
	gamelog::g_log_world.printf(LL_INFO, "[DEBUG] %u: Connect CrossServer Succ!", (unsigned int)EngineAdapter::Instance().Time());

	std::set<int> server_id_set = LocalConfig::Instance().GetAllowServerIdSet();
	if (server_id_set.empty()) return;

	static const int PLAT_TYPE = LocalConfig::Instance().GetPlatType();

	{
		crossgameprotocal::GameCrossRegisterGameServer gcrgs;
		gcrgs.cross_protocal_ver = CROSS_PROTOCAL_VERSION;
		gcrgs.plat_type = PLAT_TYPE;
		gcrgs.server_start_time = (unsigned int)SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime();
		gcrgs.role_all_param_size = sizeof(RoleAllParam);
		gcrgs.server_version = SHAREDCONFIG->GetOpenServerConfig().GetServerVersion();

		gcrgs.count = 0;
		for (std::set<int>::iterator it = server_id_set.begin(), end = server_id_set.end(); it != end; ++it)
		{
			gcrgs.server_id_list[gcrgs.count++] = *it;

			if (gcrgs.count >= crossgameprotocal::GameCrossRegisterGameServer::MAX_SERVER_ID_NUM) break;
		}
		UNSTD_STATIC_CHECK(crossgameprotocal::GameCrossRegisterGameServer::MAX_SERVER_ID_NUM == LocalConfig::MAX_ALLOW_SERVER_ID_COUNT);

		InternalComm::Instance().NetSend(netid, (const char *)&gcrgs, sizeof(gcrgs));
	}

	CrossUserRegister::Instance().OnConnectCrossServerSucc();
	CrossRecordManager::Instance().OnConnectCrossServerSucc();

	m_cross_hello_timestamp = EngineAdapter::Instance().Time();
}

void CrossManager::OnDisconnectFromCrossServer()
{
	//gamelog::g_log_world.printf(LL_INFO, "[DEBUG] %u: Disconnect From CrossServer!\n", (unsigned int)EngineAdapter::Instance().Time());
	World::GetInstWorld()->GetSceneManager()->OnDisconnectFromCrossServer();
	CrossUserShadow::Instance().OnDisconnectFromCrossServer();
}

void CrossManager::CheckCrossConnection()
{
	if (CrossConfig::Instance().IsOpenCross())
	{
		this->ConnectToCrossServerAsyn();
	}
	else
	{
		this->OnDisconnectFromCrossServer();
	}
}

bool CrossManager::ReloadCrossConfig()
{
	std::string config_dir = "../config";
	EngineAdapter::Instance().ConfigSyncValue(ROOT/"ConfigDir", &config_dir, config_dir);
	if (config_dir[config_dir.length() - 1] != '/')
	{
		config_dir += '/';
	}

	bool old_is_open = CrossConfig::Instance().IsOpenCross();
	std::string err;
	std::string configpath = config_dir + "cross.xml";
	bool is_cross_addr_change = false, is_open_cross_change = false;

	if (!CrossConfig::Instance().Reload(configpath, &err, &is_cross_addr_change, &is_open_cross_change))
	{
		return false;
	}

	this->OnReloadCrossServerConfig(is_cross_addr_change, old_is_open);

	return true;
}

bool CrossManager::IsCrossServerConnected()
{
	return ((NetID)-1 != InternalComm::Instance().m_cross_server_id);
}

bool CrossManager::IsCrossServerConnecting()
{
	return (-1 != InternalComm::Instance().m_reconnet_cross_handle);
}

void CrossManager::OnReloadCrossServerConfig(bool is_cross_addr_change, bool old_is_open)
{
	bool now_is_open = CrossConfig::Instance().IsOpenCross();

	if (old_is_open)
	{
		if (!now_is_open || is_cross_addr_change) 
		{
			this->DisconnectFromCrossServer();
		}
	}
	else
	{
		if (now_is_open || is_cross_addr_change)
		{
			this->ConnectToCrossServerAsyn();
		}
	}
}

void CrossManager::OnCrossHello()
{
	m_cross_hello_timestamp = EngineAdapter::Instance().Time();
}

void CrossManager::Update(unsigned long interval, time_t now_second)
{
	const static int CROSS_HELLO_TIME_OUT = 10;

	if (this->IsCrossServerConnected())
	{
		if (0 != m_cross_hello_timestamp && now_second >= m_cross_hello_timestamp + CROSS_HELLO_TIME_OUT)
		{
			m_cross_hello_timestamp = 0;

#ifndef _DEBUG
			this->DisconnectFromCrossServer();
			gamelog::g_log_world.printf(LL_INFO, "CrossManager::not receive cross hello more than %d s, disconnect cross_netid\n", CROSS_HELLO_TIME_OUT);
#endif
		}
	}
}


