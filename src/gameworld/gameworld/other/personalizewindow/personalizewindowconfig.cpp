#include "personalizewindowconfig.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/struct/shizhuangparam.hpp"

PersonalizeWindowConfig::PersonalizeWindowConfig()
{
	memset(max_bubble_level, 0, sizeof(max_bubble_level));
	memset(max_avatar_level, 0, sizeof(max_avatar_level));
}

PersonalizeWindowConfig::~PersonalizeWindowConfig()
{

}

bool PersonalizeWindowConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load PersonalizeWindowConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		// 气泡框配置信息
		TiXmlElement *root_element = RootElement->FirstChildElement("bubble_level_cfg");
		if (NULL == root_element)
		{
			*err = configname + ": no [bubble_level_cfg].";
			return false;
		}

		iRet = this->InitLevelConfig(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 头像框配置信息
		TiXmlElement *root_element = RootElement->FirstChildElement("avatar_rim_level");
		if (NULL == root_element)
		{
			*err = configname + ": no [avatar_rim_level].";
			return false;
		}

		iRet = this->InitAvatarLevelConfig(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitAvatarLevelConfig failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;	
}

const BubbleLevelConfig * PersonalizeWindowConfig::GetBubbleWindowLevelCfg(short bubble_type, short bubble_level)
{
	if (bubble_type < 0 || bubble_type >= BUBBLE_WINDOW_MAX_TYPE)
	{
		return NULL;
	}

	if (bubble_level < 0 || bubble_level > max_bubble_level[bubble_type] || bubble_level > BUBBLE_WINDOW_MAX_LEVEL)
	{
		return NULL;
	}

	if (m_bubble_level_cfg[bubble_type][bubble_level].bubble_type != bubble_type || m_bubble_level_cfg[bubble_type][bubble_level].bubble_level != bubble_level)
	{
		return NULL;
	}

	return &m_bubble_level_cfg[bubble_type][bubble_level];
}

const int PersonalizeWindowConfig::GetTuhaojinMaxLevel(short bubble_type)
{
	if (bubble_type < 0 || bubble_type >= BUBBLE_WINDOW_MAX_TYPE)
	{
		return 0;
	}

	return max_bubble_level[bubble_type];
}

const AvatarLevelConfig * PersonalizeWindowConfig::GetAvatarWindowLevelCfg(short avatar_type, short avatar_level)
{
	if (avatar_type < 0 || avatar_type >= AVATAR_WINDOW_MAX_TYPE)
	{
		return nullptr;
	}

	if (avatar_level < 0 || avatar_level > max_avatar_level[avatar_type] || avatar_level > AVATAR_WINDOW_MAX_LEVEL)
	{
		return nullptr;
	}

	if (m_avatar_level_cfg[avatar_type][avatar_level].avatar_type != avatar_type || m_avatar_level_cfg[avatar_type][avatar_level].avatar_level != avatar_level)
	{
		return nullptr;
	}

	return &m_avatar_level_cfg[avatar_type][avatar_level];
}

const int PersonalizeWindowConfig::GetAvatarMaxLevel(short avatar_type)
{
	if (avatar_type < 0 || avatar_type >= AVATAR_WINDOW_MAX_TYPE)
	{
		return 0;
	}

	return max_avatar_level[avatar_type];
}

int PersonalizeWindowConfig::InitLevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		short bubble_type = -1;
		if (!GetSubNodeValue(data_element, "bubble_type", bubble_type) || bubble_type < 0 || bubble_type >= BUBBLE_WINDOW_MAX_TYPE)
		{
			return -1;
		}

		short bubble_level = 0;
		if (!GetSubNodeValue(data_element, "bubble_level", bubble_level) || bubble_level < 0 || bubble_level > BUBBLE_WINDOW_MAX_LEVEL)
		{
			return -2;
		}

		BubbleLevelConfig &cfg = m_bubble_level_cfg[bubble_type][bubble_level];
		cfg.bubble_type = bubble_type;
		cfg.bubble_level = bubble_level;

		max_bubble_level[bubble_type] = bubble_level;

		if (!GetSubNodeValue(data_element, "is_active", cfg.is_active) || (cfg.is_active != 0 && cfg.is_active != 1))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "is_notice", cfg.is_notice) || (cfg.is_notice != 0 && cfg.is_notice != 1))
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -11;
		}

		TiXmlElement *Itemelement = data_element->FirstChildElement("common_item");
		if (!cfg.common_item.ReadConfig(Itemelement) && cfg.common_item.item_id != 0)
		{
			return -100;
		}

		Itemelement = data_element->FirstChildElement("prof_one_item");
		if (!cfg.prof_one_item.ReadConfig(Itemelement) && cfg.prof_one_item.item_id != 0)
		{
			return -101;
		}

		Itemelement = data_element->FirstChildElement("prof_two_item");
		if (!cfg.prof_two_item.ReadConfig(Itemelement) && cfg.prof_two_item.item_id != 0)
		{
			return -102;
		}

		Itemelement = data_element->FirstChildElement("prof_three_item");
		if (!cfg.prof_three_item.ReadConfig(Itemelement) && cfg.prof_three_item.item_id != 0)
		{
			return -103;
		}

		Itemelement = data_element->FirstChildElement("prof_four_item");
		if (!cfg.prof_four_item.ReadConfig(Itemelement) && cfg.prof_four_item.item_id != 0)
		{
			return -104;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int PersonalizeWindowConfig::InitAvatarLevelConfig(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		short avatar_type = -1;
		if (!GetSubNodeValue(data_element, "avatar_type", avatar_type) || avatar_type < 0 || avatar_type >= BUBBLE_WINDOW_MAX_TYPE)
		{
			return -1;
		}

		short avatar_level = 0;
		if (!GetSubNodeValue(data_element, "avatar_level", avatar_level) || avatar_level < 0 || avatar_level > BUBBLE_WINDOW_MAX_LEVEL)
		{
			return -2;
		}

		AvatarLevelConfig &cfg = m_avatar_level_cfg[avatar_type][avatar_level];
		cfg.avatar_type = avatar_type;
		cfg.avatar_level = avatar_level;

		max_avatar_level[avatar_type] = avatar_level;

		if (!GetSubNodeValue(data_element, "is_active", cfg.is_active) || (cfg.is_active != 0 && cfg.is_active != 1))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "is_notice", cfg.is_notice) || (cfg.is_notice != 0 && cfg.is_notice != 1))
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -11;
		}

		TiXmlElement *Itemelement = data_element->FirstChildElement("common_item");
		if (!cfg.common_item.ReadConfig(Itemelement) && cfg.common_item.item_id != 0)
		{
			return -100;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


