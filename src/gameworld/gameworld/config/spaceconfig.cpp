#include "spaceconfig.hpp"
#include "servercommon/configcommon.h"

SpaceConfig::SpaceConfig()	
	: m_cai_addrenqi(0), m_cai_addhuoli(0), m_cai_dayhuoli_limit(0), m_gift_addrenqi(0), m_gift_addhuoli(0), m_gift_cost(0)
{

}

SpaceConfig::~SpaceConfig()
{

}

bool SpaceConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load SpaceConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		TiXmlElement *root_element = RootElement->FirstChildElement("other_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOtherCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int SpaceConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "cai_addrenqi", m_cai_addrenqi) || m_cai_addrenqi <= 0)
	{
		return -11;
	}
	if (!GetSubNodeValue(dataElement, "cai_addhuoli", m_cai_addhuoli) || m_cai_addhuoli <= 0)
	{
		return -12;
	}
	if (!GetSubNodeValue(dataElement, "cai_dayhuoli_limit", m_cai_dayhuoli_limit) || m_cai_dayhuoli_limit <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "gift_addrenqi", m_gift_addrenqi) || m_gift_addrenqi <= 0)
	{
		return -14;
	}
	if (!GetSubNodeValue(dataElement, "gift_addhuolizhi", m_gift_addhuoli) || m_gift_addhuoli <= 0)
	{
		return -15;
	}
	if (!GetSubNodeValue(dataElement, "gift_cost", m_gift_cost) || m_gift_cost <= 0)
	{
		return -16;
	}

	return 0;
}




