#ifndef __CROSS_CONFIG_H__
#define __CROSS_CONFIG_H__

#include <string>
#include "servercommon/crossdef.hpp"
#include "servercommon/servercommon.h"

enum CROSS_FUNCTION_TYPE
{
	CROSS_FUNCTION_TYPE_MIN = 0,
	CROSS_FUNCTION_TYPE_COMMON = CROSS_FUNCTION_TYPE_MIN,					// 通用跨服功能


	// 跨服活动  =====================================================================================
	CROSS_FUNCTION_TYPE_CA_MIN = 300,										// 跨服活动最小值
};

struct CrossConfigItem							// cross配置
{
	NetAddress cross_server_addr;				// cross地址
};

int CrossActivityTypeToFunctionType(int cross_activity_type);

class CrossConfig
{
public:
	static CrossConfig & Instance();

	bool Init(const std::string &path, std::string *err);
	bool Reload(const std::string &path, std::string *err, bool *is_cross_addr_change, bool *is_open_cross_change);

	const CrossConfigItem & GetCrossConfig() { return m_cross_config; }
	bool IsOpenCross() { return m_is_open_cross; }
	bool IsHiddenServer() { return m_is_hidden_server; }

	int GetCrossTypeWithCrossFuncType(int func_type);

	bool CheckCrossServerHasCrossActivity(int cross_activity_type, int cross_type = -1); // 检查对应跨服类型是否设置了开启对应的跨服活动
	
private:
	CrossConfig();
	~CrossConfig();
	
	CrossConfigItem		m_cross_config;				// cross配置

	bool m_is_open_cross;							// 是否开放cross
	bool m_is_hidden_server;						// 是否隐藏服

	std::map<int, int> m_cross_function_type_map;									// CROSS_FUNCTION_TYPE对应的cross_type映射关系
	int m_common_cross_type;														// 默认跨服功能对应的cross_type

	int m_hidden_server_cross_type;													// 当前隐藏服对应的跨服类型（针对隐藏服才有效）
};

#endif	// __CROSS_CONFIG_H__

