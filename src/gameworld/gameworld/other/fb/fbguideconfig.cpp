#include "fbguideconfig.hpp"
#include "checkresourcecenter.hpp"
#include "task/taskpool.h"
#include "monster/drop/droppool.hpp"

FbGuideConfig::FbGuideConfig()
{
}

FbGuideConfig::~FbGuideConfig()
{
}

bool FbGuideConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load FunOpenFBConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 副本其他配置
		TiXmlElement *level_element = RootElement->FirstChildElement("guide_list");
		if (NULL == level_element)
		{
			*err = configname + ": no [fbguide_cfg].";
			return false;
		}

		iRet = this->InitFbGuideCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitFbGuideCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *leave_element = RootElement->FirstChildElement("exit_pos");
		if (NULL == leave_element)
		{
			*err = configname + ": no [exit_pos].";
			return false;
		}

		iRet = this->InitFbLeavePosCfg(leave_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitFbLeavePosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int FbGuideConfig::InitFbGuideCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_fb_guide_cfg_map.clear();

	while(NULL != dataElement)
	{
		FbGuideCfg cfg;

		if (!GetSubNodeValue(dataElement, "task_id", cfg.task_id) || cfg.task_id < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "is_target_type", cfg.is_target_type))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "target_type", cfg.target_type))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "reward_exp", cfg.reward_exp))
		{
			return -41;
		}

		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		{
			cfg.drop_id_list1.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("drop_id_list1");
			if (NULL == dropid_list_element)
			{
				return -5;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) break;	 // 策划可能会配空

				if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
				{
					cfg.drop_id_list1.push_back(dropid);
				}
				else
				{
					return -6;
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}

		{
			cfg.drop_id_list2.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("drop_id_list2");
			if (NULL == dropid_list_element)
			{
				return -7;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) break;	// 策划可能会配空

				if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
				{
					cfg.drop_id_list2.push_back(dropid);
				}
				else
				{
					return -8;
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}

		{
			cfg.drop_id_list3.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("drop_id_list3");
			if (NULL == dropid_list_element)
			{
				return -9;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) break;	// 策划可能会配空

				if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
				{
					cfg.drop_id_list3.push_back(dropid);
				}
				else
				{
					return -10;
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}

		{
			cfg.drop_id_list4.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("drop_id_list4");
			if (NULL == dropid_list_element)
			{
				return -1000;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) break;	// 策划可能会配空

				if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
				{
					cfg.drop_id_list4.push_back(dropid);
				}
				else
				{
					return -1200;
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}

		{
			TiXmlElement * item_list_element = dataElement->FirstChildElement("reward_item_list");
			if (NULL == item_list_element) return -12;

			TiXmlElement * item_element = item_list_element->FirstChildElement("reward_item");
			if (NULL != item_element)
			{
				int count = 0;
				while (NULL != item_element)
				{
					if (count >= MAX_ATTACHMENT_ITEM_NUM) return -13;

					if (!cfg.reward_item_list[count].ReadConfig(item_element)) break;	// 策划可能会配0

					count++;

					item_element = item_element->NextSiblingElement();
				}
			}
		}

		if (!GetSubNodeValue(dataElement, "pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -16;
		}

		{
			cfg.gather_id_list.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("gather_id_list");
			if (NULL == dropid_list_element)
			{
				return -17;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");// 采集物
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) return -18;

				if (0 != dropid && dropid > 0)
				{
					cfg.gather_id_list.push_back(dropid);
				}
				else
				{
					return -19;
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}


		if (!GetSubNodeValue(dataElement, "type", cfg.type) || cfg.type < 0)
		{
			return -20;
		}

		m_fb_guide_cfg_map[cfg.type] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int FbGuideConfig::InitFbLeavePosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	m_fb_leave_pos_map.clear();

	while (NULL != dataElement)
	{
		FbLeavePosCfg cfg;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0 || m_fb_leave_pos_map.find(cfg.scene_id) != m_fb_leave_pos_map.end())
		{
			return -1;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "exit_scene_id", cfg.exit_scene_id) || cfg.exit_scene_id <= 0)
		{
			return -2;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.exit_scene_id);

		if (!GetSubNodeValue(dataElement, "pos_x", cfg.exit_pos.x) || cfg.exit_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", cfg.exit_pos.y) || cfg.exit_pos.y <= 0)
		{
			return -4;
		}

		m_fb_leave_pos_map[cfg.scene_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const FbGuideCfg * FbGuideConfig::GetFbGuideCfgByTaskId(int type)
{
	if (type <= 0) return NULL;

	std::map<int, FbGuideCfg>::iterator iter = m_fb_guide_cfg_map.find(type);
	if (iter != m_fb_guide_cfg_map.end())
	{
		return &iter->second;
	}

	return NULL;
}

const FbGuideCfg * FbGuideConfig::GetFbGuideCfgBySceneId(int scene_id)
{
	if (scene_id <= 0) return NULL;

	std::map<int, FbGuideCfg>::iterator iter = m_fb_guide_cfg_map.begin();
	for (; iter != m_fb_guide_cfg_map.end(); ++iter)
	{
		if (iter->second.scene_id == scene_id)
		{
			return &iter->second;
		}
	}

	return NULL;
}

const FbLeavePosCfg * FbGuideConfig::GetFBLeaveCfgBySceneId(int scene_id)
{
	if (scene_id <= 0 || m_fb_leave_pos_map.empty()) return NULL;

	std::map<int, FbLeavePosCfg>::iterator iter = m_fb_leave_pos_map.find(scene_id);
	if (iter != m_fb_leave_pos_map.end() && iter->second.scene_id == scene_id)
	{
		return &iter->second;
	}

	return NULL;
}

bool FbGuideConfig::IsLawFulGatherId(int scene_id, int gather_id)
{
	const FbGuideCfg * cfg = this->GetFbGuideCfgBySceneId(scene_id);
	if (NULL == cfg) return false;

	int count = static_cast<int>(cfg->gather_id_list.size());
	for (int i = 0; i < count; i++)
	{
		if (gather_id == cfg->gather_id_list[i])
		{
			return true;
		}
	}

	return false;
}