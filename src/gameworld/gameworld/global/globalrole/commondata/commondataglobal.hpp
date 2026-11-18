#ifndef __COMMONDATA_GLOBAL_HPP__
#define __COMMONDATA_GLOBAL_HPP__

#include "global/globalrole/globalrole.hpp"

class Role;

class CommonDataGlobal : public IGlobalRoleItem
{
public:
	CommonDataGlobal(GlobalRole *g_role);
	~CommonDataGlobal();

	virtual void Init(const CommonDataGlobalParam &attr_data);
	virtual void GetAttr(CommonDataGlobalParam &attr_data);

	void SetBabyFunOpenTimeStamp(unsigned int open_timestamp) { m_param.baby_fun_open_timestamp = open_timestamp; }
	unsigned int GetBabyFunOpenTimeStamp() { return m_param.baby_fun_open_timestamp; }

private:

	CommonDataGlobalParam m_param;
};

#endif // __COMMONDATA_GLOBAL_HPP__
