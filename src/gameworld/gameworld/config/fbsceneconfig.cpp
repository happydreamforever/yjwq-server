#include "servercommon/configcommon.h"
#include "fbsceneconfig.hpp"

FbSceneCfg::FbSceneCfg()
{
	
}

FbSceneCfg::~FbSceneCfg()
{

}

bool FbSceneCfg::Init(const std::string &configname, std::string *err)
{
	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		*err = configname + ": Load RankConfig Error " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *root_element = document.RootElement();
	if (NULL == root_element)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *fb_element = root_element->FirstChildElement("fb_scene_cfg_list");
		if (NULL == fb_element)
		{
			*err = configname + ": xml node error in [fb_scene_cfg_list].";
			return false;
		}

		TiXmlElement *data_element = fb_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = configname + ": xml node error in [fb_scene_cfg_list->data] empty.";
			return false;
		}

		while (NULL != data_element)
		{
			int scene_type = -1;
			if (!GetSubNodeValue(data_element, "scene_type", scene_type) || scene_type < 0 || scene_type >= Scene::SCENE_TYPE_COUNT)
			{
				*err = configname + ": xml node error in [fb_scene_cfg_list->data->scene_type].";
				return false;
			}
			
			FbSceneConfig &cfg = scene_cfg[scene_type];
			cfg.scene_type = scene_type;
	
			if (!GetSubNodeValue(data_element, "pb_mount", cfg.pb_mount) || (cfg.pb_mount != 0 && cfg.pb_mount != 1))
			{
				*err = configname + ": xml node error in [fb_scene_cfg_list->data->pb_mount].";
				return false;
			}

			if (!GetSubNodeValue(data_element, "pb_fightmount", cfg.pb_fightmount) || (cfg.pb_fightmount != 0 && cfg.pb_fightmount != 1))
			{
				*err = configname + ": xml node error in [fb_scene_cfg_list->data->pb_fightmount].";
				return false;
			}

			if (!GetSubNodeValue(data_element, "pb_lingchong", cfg.pb_lingchong) || (cfg.pb_lingchong != 0 && cfg.pb_lingchong != 1))
			{
				*err = configname + ": xml node error in [fb_scene_cfg_list->data->pb_lingchong].";
				return false;
			}

			data_element = data_element->NextSiblingElement();
		}
	}

	return true;
}

const FbSceneConfig * FbSceneCfg::GetFbSceneCfg(int scene_type)
{
	if (scene_type < 0 || scene_type >= Scene::SCENE_TYPE_COUNT)
		return NULL;

	return &scene_cfg[scene_type];
}

