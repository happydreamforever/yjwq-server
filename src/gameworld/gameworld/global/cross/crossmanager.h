#ifndef __CROSS_MANAGER__
#define __CROSS_MANAGER__

#include "inetworkmodule.h"
#include "servercommon/servercommon.h"

class CrossManager
{
public:
	static CrossManager & Instance();

	void ConnectToCrossServerAsyn();
	void DisconnectFromCrossServer();

	void OnConnectCrossServerSucc(NetID netid);
	void OnDisconnectFromCrossServer();
	void CheckCrossConnection();

	bool ReloadCrossConfig();

	void ForceOpenCross();
	void ForceCloseCross();

	bool IsCrossServerConnected();

	void OnCrossHello();
	void Update(unsigned long interval, time_t now_second);

private:
	CrossManager();
	~CrossManager();

	bool IsCrossServerConnecting();

	void OnReloadCrossServerConfig(bool is_cross_addr_change, bool old_is_open);

	time_t m_cross_hello_timestamp;
};

#endif

