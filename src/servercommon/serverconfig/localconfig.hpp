#ifndef __LOCAL_CONFIG_H__
#define __LOCAL_CONFIG_H__

#include <set>
#include "servercommon/servercommon.h"

union PlatTypeUnion
{
	int id;
	char spid[4];
};

class LocalConfig
{
public:
	static const int MAX_ALLOW_SERVER_ID_COUNT = 512;

	static LocalConfig & Instance();
	static void GetPlatName(int plat_type, PlatName plat_name);

	bool Init(const std::string &path, std::string *err);
	
	int GetPlatType() { return m_plat_type; }
	const char * GetPlatName() { return m_plat_name; }
	void GetPlatName(PlatName plat_name);

	bool IsServerIdAllowed(int server_id);
	bool IsMergedServer();

	int GetMergeServerId();
	std::set<int> & GetAllowServerIdSet() { return m_allow_server_id_set; }

	bool IsIOSPlatForm() { return m_is_ios_platform; }

	const char * GetRandCfgName() { return m_rand_cfg_name; }
	int GetRandActZhuanfuType() { return m_rand_act_zhuanfu_type; }

	bool IsShenheServer();

private:
	LocalConfig();
	~LocalConfig();

	PlatName m_plat_name;							// 平台名

	int m_rand_act_zhuanfu_type;
	RandConfigName m_rand_cfg_name; 

	int m_plat_type;								// 平台类型
	bool m_is_check_server_id;						// 是否检查服ID
	std::set<int> m_allow_server_id_set;			// 允许的服ID

	bool m_is_ios_platform;							// 是否是苹果平台
};

#endif	// __LOCAL_CONFIG_H__

