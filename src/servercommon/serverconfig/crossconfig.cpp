#include "crossconfig.hpp"
#include <servercommon/configcommon.h>

CrossConfig::CrossConfig() : m_is_open_cross(false), m_is_hidden_server(false), m_common_cross_type(0), m_hidden_server_cross_type(0)
{

}

CrossConfig::~CrossConfig()
{

}

CrossConfig & CrossConfig::Instance()
{
	static CrossConfig cc;
	return cc;
}

bool CrossConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load Cross Config Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *AddrElement = RootElement->FirstChildElement("CrossServerAddr");
		if (NULL == AddrElement)
		{
			*err = path + ": xml node error in [config->CrossServerAddr]";
			return false;
		}

		NetAddress addr;
		if (!GetSubNodeValue(AddrElement, "Ip", addr.ipstr) || addr.ipstr.empty())
		{
			*err = path + ": xml node error in [config->CrossServerAddr->Ip]";
			return false;
		}
		if (!GetSubNodeValue(AddrElement, "Port", addr.port) || 0 == addr.port)
		{
			*err = path + ": xml node error in [config->CrossServerAddr->Port]";
			return false;
		}

		m_cross_config.cross_server_addr = addr;
	}

	{
		if (!GetSubNodeValue(RootElement, "open_cross", m_is_open_cross))
		{
			*err = path + ": xml node error in [config->open_cross]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "is_hidden_server", m_is_hidden_server))
		{
			*err = path + ": xml node error in [config->is_hidden_server]";
			return false;
		}

		if (m_is_hidden_server && !m_is_open_cross)
		{
			*err = path + ": xml node error in [config->is_hidden_server] and [config->open_cross], hidden server must open cross!";
			return false;
		}
	}

	return true;
}

bool CrossConfig::Reload(const std::string &path, std::string *err, bool *is_cross_addr_change, bool *is_open_cross_change)
{
	CrossConfigItem old_cross_config = m_cross_config;
	bool old_open_cross = m_is_open_cross;

	bool ret = this->Init(path, err);
	if (ret)
	{
		if (NULL != is_cross_addr_change) 
		{
			*is_cross_addr_change = (old_cross_config.cross_server_addr != m_cross_config.cross_server_addr);
		}

		if (NULL != is_open_cross_change) 
		{
			*is_open_cross_change = (old_open_cross != m_is_open_cross);
		}
	}

	return ret;
}

bool CrossConfig::CheckCrossServerHasCrossActivity(int cross_activity_type, int cross_type)
{
	if (-1 == cross_type)
	{
		cross_type = m_hidden_server_cross_type;
	}

	int act_cross_type = this->GetCrossTypeWithCrossFuncType(CrossActivityTypeToFunctionType(cross_activity_type));
	return (cross_type == act_cross_type);
}

int CrossConfig::GetCrossTypeWithCrossFuncType(int func_type)
{
	if (m_cross_function_type_map.find(func_type) != m_cross_function_type_map.end())
	{
		return m_cross_function_type_map[func_type];
	}

	return m_common_cross_type; // 找不到匹配的，则返回默认cross类型
}

int CrossActivityTypeToFunctionType(int cross_activity_type)
{
	int cross_func_type = CROSS_FUNCTION_TYPE_COMMON;
	if (cross_activity_type > CROSS_ACTIVITY_TYPE_INVALID && cross_activity_type < CROSS_ACTIVITY_TYPE_RESERVED)
	{
		cross_func_type = cross_activity_type - CROSS_ACTIVITY_TYPE_INVALID - 1 + CROSS_FUNCTION_TYPE_CA_MIN;
	}

	return cross_func_type;
}