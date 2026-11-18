#ifndef __DYNAMIC_CAP_ADJUST_CONFIG_HPP__
#define __DYNAMIC_CAP_ADJUST_CONFIG_HPP__

#include "servercommon/configbase.h"
#include "servercommon/servercommon.h"
#include <string>
#include <vector>
#include <map>

class TiXmlElement;

struct CapAdjustKeyObj 
{
	CapAdjustKeyObj() : cap_type(-1), param_0(0), param_1(0)
	{}

	CapAdjustKeyObj(int _cap_type, int _param_0, int _param_1) : cap_type(_cap_type), param_0(_param_0), param_1(_param_1)
	{}

	bool operator <(const CapAdjustKeyObj &rhs) const
	{
		if (cap_type != rhs.cap_type)
		{
			return cap_type < rhs.cap_type;
		}
		else if (param_0 != rhs.param_0)
		{
			return param_0 < rhs.param_0;
		}

		return param_1 < rhs.param_1;
	}

	int cap_type;
	int param_0;
	int param_1;
};

/*
 * 该配置用于解决这样的问题:利用存在worldstatus里的数据去计算角色的战力，则在隐藏服内会导致战力下降
 * 因为原服和隐藏服的数据库的worldstatus表是不同的
 */

class DynamicCapAdjustConfig : public ConfigBase
{
public:
	DynamicCapAdjustConfig();
	~DynamicCapAdjustConfig();

	bool Init(const std::string &path, std::string *err);

	int GetSubIndex(const CapAdjustKeyObj &key);
	const std::map<CapAdjustKeyObj, int> & GetAdjustMap() { return m_cap_adjust_map; }

private:
	int InitCapAdjustCfg(TiXmlElement *root_element);

	std::map<CapAdjustKeyObj, int> m_cap_adjust_map;
};

#endif // __DYNAMIC_CAP_ADJUST_CONFIG_HPP__

