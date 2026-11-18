#include "commondataglobal.hpp"

CommonDataGlobal::CommonDataGlobal(GlobalRole *g_role) : IGlobalRoleItem(g_role)
{
}

CommonDataGlobal::~CommonDataGlobal()
{
}

void CommonDataGlobal::Init(const CommonDataGlobalParam & attr_data)
{
	m_param = attr_data;
}

void CommonDataGlobal::GetAttr(CommonDataGlobalParam & attr_data)
{
	attr_data = m_param;
}
