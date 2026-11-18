#include "commandspeakerconfig.hpp"
#include "servercommon/configcommon.h"

CommandSpeakerConfig::CommandSpeakerConfig()
{
}

CommandSpeakerConfig::~CommandSpeakerConfig()
{
}

bool CommandSpeakerConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = { 0 };

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo, "Load CommandSpeaker config [%s] Error.%s", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo, "Load CommandSpeaker config [%s] Error.cannot find root node.", configname.c_str());
		*err = errinfo;
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		int ret = this->InitOtherConfig(root_element);
		if (ret)
		{
			sprintf(errinfo, "%s: InitOtherConfig failed %d", configname.c_str(), ret);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int CommandSpeakerConfig::InitOtherConfig(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "consume", m_other_cfg.consume) || m_other_cfg.consume <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "reward_role_limit", m_other_cfg.reward_role_limit) || m_other_cfg.reward_role_limit <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "bind_gold_num", m_other_cfg.bind_gold_num) || m_other_cfg.bind_gold_num <= 0)
	{
		return -4;
	}

	return 0;
}