#include "updatenoticeconfig.hpp"
#include "servercommon/configcommon.h"

UpdateNoticeConfig::UpdateNoticeConfig()
{
	
}

UpdateNoticeConfig::~UpdateNoticeConfig()
{

}

bool UpdateNoticeConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(errinfo,"%s: Load UpdateNoticeConfig Error,\n %s.", path.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + "xml root node error.";
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + "xml no other node.";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitOtherCfg fail %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int UpdateNoticeConfig::InitOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000000;
	}

	if (!GetSubNodeValue(dataElement, "version", m_other_cfg.version) || m_other_cfg.version < 0)
	{
		return -1;
	}

	TiXmlElement *reward_item_element = dataElement->FirstChildElement("reward_item");
	if (NULL == reward_item_element)
	{
		return -2;
	}

	if (!m_other_cfg.reward_item.ReadConfig(reward_item_element))
	{
		return -3;
	}

	return 0;
}

