#include "guajiactivityconfig.hpp"
#include "servercommon/configcommon.h"
#include "gameworld/gameworld/checkresourcecenter.hpp"

GuaJiActivityConfig::GuaJiActivityConfig()
	: m_reward_interval(0), m_reward_times(0), m_scene_id_count(0)
{
	memset(m_scene_id_list,0,sizeof(m_scene_id_list));
}

GuaJiActivityConfig::~GuaJiActivityConfig()
{

}

bool GuaJiActivityConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;

	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load guaji Config Error, " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// 其他配置
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + ": xml no other node";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 挂机活动场景ID配置
	{
		TiXmlElement *root_element = RootElement->FirstChildElement("guaji_activity");
		if (NULL == root_element)
		{
			*err = path + ": xml no guaji_activity node";
			return false;
		}

		iRet = this->InitGuaJiSceneIdCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitGuaJiSceneIdCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}


int GuaJiActivityConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "reward_interval", m_reward_interval) || m_reward_interval <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "reward_times", m_reward_times) || m_reward_times <= 0)
	{
		return -2;
	}

	return 0;
}

int GuaJiActivityConfig::InitGuaJiSceneIdCfg(TiXmlElement *RootElement)
{
	TiXmlElement *DataElement = RootElement->FirstChildElement("data");
	if (NULL == DataElement)
	{
		return -3;
	}
	
	int count = 0;
	while (NULL != DataElement)
	{
		if (count >= GUAJI_SCENE_ID_MAX)
		{
			return -4;
		}

		int scene_id = 0;
		if (!GetSubNodeValue(DataElement, "scene_id", scene_id) || scene_id <= 0)
		{
			return -5;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(scene_id);

		if (this->IsGuaJiSceneID(scene_id))
		{
			return -6;
		}
		m_scene_id_set.insert(scene_id);

		m_scene_id_list[count ++] = scene_id;

		DataElement = DataElement->NextSiblingElement();
	}

	m_scene_id_count = count;

	return 0;
}

bool GuaJiActivityConfig::IsGuaJiSceneID(int scene_id)
{
	std::set<int>::iterator it = m_scene_id_set.find(scene_id);
	if (it != m_scene_id_set.end())
	{
		return true;
	}

	return false;
}

int GuaJiActivityConfig::GetGuaJiSceneIdByIndex(int index)
{
	if (index >= 0 && index < GUAJI_SCENE_ID_MAX)
	{
		return m_scene_id_list[index];
	}

	return 0;
}


