#include "commonactivityconfig.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/activitydef.hpp"

CommonActivityConfig::CommonActivityConfig()
{

}

CommonActivityConfig::~CommonActivityConfig()
{

}

bool CommonActivityConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load CommonActivityConfig fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + " xml root node error";
		return false;
	}

	{
		// ¿ªÆôµ¥ÔªÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("open_unit");
		if (NULL == root_element)
		{
			*err = path + " xml not open_unit node ";
			return false;
		}

		iRet = this->InitOpenUnitCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOpenUnitCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

bool CommonActivityConfig::IsUnitOpen(int unit_type)
{
	std::set<int>::iterator it = m_open_unit.find(unit_type);
	if (m_open_unit.end() != it)
	{
		return true;
	}

	return false;
}

int CommonActivityConfig::InitOpenUnitCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int open_unit = 0;
		if (!GetSubNodeValue(dataElement, "open_unit", open_unit) || open_unit <= COMMON_ACTIVITY_UNIT_TYPE_INVALID || open_unit >= COMMON_ACTIVITY_UNIT_TYPE_MAX)
		{
			return -1;
		}

		if (m_open_unit.end() != m_open_unit.find(open_unit))
		{
			return -2;
		}

		m_open_unit.insert(open_unit);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

