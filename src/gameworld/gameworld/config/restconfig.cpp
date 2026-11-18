#include "restconfig.hpp"
#include "servercommon/configcommon.h"

RestConfig::RestConfig()
{
}

RestConfig::~RestConfig()
{
}

bool RestConfig::Init(const std::string &path, std::string *err)
{
	char errinfo[1024] = {0};
	TiXmlDocument document;

	if (path == "" || !document.LoadFile(path))
	{
		sprintf(errinfo,"%s: Load Rest Config Error,\n %s.", path.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	TiXmlElement *RestReward_Element = RootElement->FirstChildElement("rest_reward");
	if (NULL == RestReward_Element)
	{
		sprintf(errinfo, "%s: xml node error in [config->rest_reward]", path.c_str());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RewardItem_Element = RestReward_Element->FirstChildElement("data");
	if (NULL == RewardItem_Element)
	{
		sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item]", path.c_str());
		*err = errinfo;
		return false;
	}

	while (NULL != RewardItem_Element)
	{
		int level = 0;
		if (!GetSubNodeValue(RewardItem_Element, "level", level) || level <= 0 || level > MAX_ROLE_LEVEL)
		{
			sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item->level: %d]", path.c_str(), level);
			*err = errinfo;
			return false;
		}

		if (!m_reward[level].Invalid())
		{
			sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item->level: %d] repeated", path.c_str(), level);
			*err = errinfo;
			return false;
		}
		
		{
			int exp = 0;
			if (!GetSubNodeValue(RewardItem_Element, "exp", exp) || exp < 0)
			{
				sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item->exp: %d]", path.c_str(), exp);
				*err = errinfo;
				return false;
			}
			m_reward[level].exp = exp;
		}

		{
			int xianhun = 0;
			if (!GetSubNodeValue(RewardItem_Element, "xianhun", xianhun) || xianhun < 0)
			{
				sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item->xianhun: %d]", path.c_str(), xianhun);
				*err = errinfo;
				return false;
			}
			m_reward[level].xianhun = xianhun;
		}

		{
			int yuanli = 0;
			if (!GetSubNodeValue(RewardItem_Element, "xianhun", yuanli) || yuanli < 0)
			{
				sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item->yuanli: %d]", path.c_str(), yuanli);
				*err = errinfo;
				return false;
			}
			m_reward[level].yuanli = yuanli;
		}

		{
			int mojing = 0;
			if (!GetSubNodeValue(RewardItem_Element, "mojing", mojing) || mojing < 0)
			{
				sprintf(errinfo, "%s: xml node error in [config->rest_reward->reward_item->mojing: %d]", path.c_str(), mojing);
				*err = errinfo;
				return false;
			}
			m_reward[level].mojing = mojing;
		}

		RewardItem_Element = RewardItem_Element->NextSiblingElement();
	}

	return true;
}

bool RestConfig::GetRestReward(int level, long long *exp, int *xianhun, int *yuanli, int *mojing)
{
	if (level <= 0 || level > MAX_ROLE_LEVEL) return false;

	if (NULL != exp) *exp = m_reward[level].exp;
	if (NULL != xianhun) *xianhun = m_reward[level].xianhun;
	if (NULL != yuanli) *yuanli = m_reward[level].yuanli;
	if (NULL != mojing) *mojing = m_reward[level].mojing;

	return true;
}

