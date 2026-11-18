#include "flycorrectionconfig.hpp"
#include "servercommon/configcommon.h"
#include "servercommon/campdef.hpp"
#include "scene/sceneregister/sceneregister.hpp"

FlyCorrectionConfig::FlyCorrectionConfig()
{
}

FlyCorrectionConfig::~FlyCorrectionConfig()
{
}

bool FlyCorrectionConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;

	if (path == "" || !document.LoadFile(path))
	{
		*err = path + ": Load FlyCorrectionConfig Error,\n ." + document.ErrorDesc();
		return false;
	}

	TiXmlElement *root_element = document.RootElement();
	if (NULL == root_element)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	TiXmlElement *flycorrection_element = root_element->FirstChildElement("flycorrection");
	if (NULL == flycorrection_element)
	{
		*err = path + ": xml node error in [config->flycorrection]";
		return false;
	}

	TiXmlElement *data_element = flycorrection_element->FirstChildElement("data");
	while (NULL != data_element)
	{
		int scene_id = 0;
		if (!GetSubNodeValue(data_element, "scene_id", scene_id) || !SceneRegister::Instance().CheckSceneIsExist(scene_id))
		{
			*err = path + ": xml node error in [config->flycorrection->data->scene_id]";
			return false;
		}

		CorrectionSceneCfg &config = m_correction_scene_cfg_map[scene_id];
		if (0 != config.scene_id)
		{
			*err = path + ": xml node error in [config->flycorrection->data->scene_id] repeat";
			return false;
		}
		config.scene_id = scene_id;

		if (!GetSubNodeValue(data_element, "correction_scene_id", config.correction_scene_id) || !SceneRegister::Instance().CheckSceneIsExist(config.correction_scene_id))
		{
			*err = path + ": xml node error in [config->flycorrection->data->correction_scene_id]";
			return false;
		}

		if (!GetSubNodeValue(data_element, "correction_x", config.correction_x) || config.correction_x <= 0)
		{
			*err = path + ": xml node error in [config->flycorrection->data->correction_x]";
			return false;
		}

		if (!GetSubNodeValue(data_element, "correction_y", config.correction_y) || config.correction_y <= 0)
		{
			*err = path + ": xml node error in [config->flycorrection->data->correction_y]";
			return false;
		}

		if (!GetSubNodeValue(data_element, "ignore_camp", config.ignore_camp) || config.ignore_camp < 0 || config.ignore_camp >= CAMP_TYPE_MAX)
		{
			*err = path + ": xml node error in [config->flycorrection->data->ignore_camp]";
			return false;
		}

		data_element = data_element->NextSiblingElement();
	}

	return true;
}

CorrectionSceneCfg * FlyCorrectionConfig::GetCorrectionSceneCfg(int scene_id)
{
	std::map<int, CorrectionSceneCfg>::iterator it = m_correction_scene_cfg_map.find(scene_id);
	if (it != m_correction_scene_cfg_map.end())
	{
		return &it->second;
	}

	return NULL;
}

