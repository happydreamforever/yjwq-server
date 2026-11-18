#include "guajisceneconfig.hpp"
#include "servercommon/configcommon.h"

GuajiSceneConfig::GuajiSceneConfig()
{
	
}

GuajiSceneConfig::~GuajiSceneConfig()
{

}

bool GuajiSceneConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG

	LOAD_CONFIG("other", InitOtherCfg)
	LOAD_CONFIG("pos_list_new", InitScenePosCfg)
	LOAD_CONFIG("role_save_area", InitRoleSaveAreaCfg)

	return true;
}

const GuajiScenePosCfg * GuajiSceneConfig::GetSuitableGuajiSceneCfg(int level)
{
	for (const auto &cfg : m_guaji_scene_pos_cfg_vec)
	{
		if (level >= cfg.min_level && level <= cfg.max_level)
		{
			return &cfg;
		}
	}

	return nullptr;
}

bool GuajiSceneConfig::IsInRoleSaveArea(int scene_id, const Posi &pos)
{
	std::map<int, GuajiRoleSaveAreaCfg>::iterator it = m_role_save_area_map.find(scene_id);

	if (it != m_role_save_area_map.end())
	{
		GuajiRoleSaveAreaCfg &save_area_cfg = it->second;

		for (int i = 0; i < save_area_cfg.save_area_count && i < MAX_ROLE_SAVE_AREA_COUNT_ONE_SCENE; ++i)
		{
			GuajiRoleSaveAreaCfg::SaveAreaInfo &save_area_info = save_area_cfg.save_area_list[i];

			if (pos.x >= save_area_info.center_pos.x - save_area_info.border_len && pos.x <= save_area_info.center_pos.x + save_area_info.border_len &&
				pos.y >= save_area_info.center_pos.y - save_area_info.border_len && pos.y <= save_area_info.center_pos.y + save_area_info.border_len)
			{
				return true;
			}
		}
	}

	return false;
}

int GuajiSceneConfig::InitOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000000;
	}

	if (!GetSubNodeValue(dataElement, "kill_limit", m_other_cfg.kill_limit) || m_other_cfg.kill_limit < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "boss_refresh_begin_hour", m_other_cfg.boss_refresh_begin_hour) ||
		m_other_cfg.boss_refresh_begin_hour < 0 || m_other_cfg.boss_refresh_begin_hour >= 24)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "boss_refresh_end_hour", m_other_cfg.boss_refresh_end_hour) || m_other_cfg.boss_refresh_end_hour < 0 ||
		m_other_cfg.boss_refresh_end_hour >= 24 || m_other_cfg.boss_refresh_end_hour <= m_other_cfg.boss_refresh_begin_hour)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "activity_level_limit", m_other_cfg.activity_level_limit) || m_other_cfg.activity_level_limit <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "activity_add_exp_per", m_other_cfg.activity_add_exp_per) || m_other_cfg.activity_add_exp_per < 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "activity_add_drop_times", m_other_cfg.activity_add_drop_times) || m_other_cfg.activity_add_drop_times < 0)
	{
		return -6;
	}

	return 0;
}

int GuajiSceneConfig::InitScenePosCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	while (NULL != dataElement)
	{
		GuajiScenePosCfg cfg;

		if (!GetSubNodeValue(dataElement, "min_level", cfg.min_level) || cfg.min_level <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "max_level", cfg.max_level) || cfg.max_level <= 0 || cfg.max_level <= cfg.min_level)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id_1", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -3;
		}

		m_guaji_scene_pos_cfg_vec.push_back(cfg);
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuajiSceneConfig::InitRoleSaveAreaCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	int scene_id = 0;

	while (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "scene_id", scene_id) || scene_id <= 0)
		{
			return -1;
		}

		if (m_role_save_area_map.find(scene_id) != m_role_save_area_map.end())
		{
			return -100;
		}

		GuajiRoleSaveAreaCfg role_save_area_cfg;

		role_save_area_cfg.scene_id = scene_id;

		char temp_str[32] = { 0 };
		for (role_save_area_cfg.save_area_count = 0; role_save_area_cfg.save_area_count < MAX_ROLE_SAVE_AREA_COUNT_ONE_SCENE; ++role_save_area_cfg.save_area_count)
		{
			GuajiRoleSaveAreaCfg::SaveAreaInfo &save_area_info = role_save_area_cfg.save_area_list[role_save_area_cfg.save_area_count];

			sprintf(temp_str, "center_pos_%d_x", role_save_area_cfg.save_area_count);
			if (!GetSubNodeValue(dataElement, temp_str, save_area_info.center_pos.x) || save_area_info.center_pos.x <= 0)
			{
				break;
			}

			sprintf(temp_str, "center_pos_%d_y", role_save_area_cfg.save_area_count);
			if (!GetSubNodeValue(dataElement, temp_str, save_area_info.center_pos.y) || save_area_info.center_pos.y <= 0)
			{
				break;
			}

			sprintf(temp_str, "border_%d_len", role_save_area_cfg.save_area_count);
			if (!GetSubNodeValue(dataElement, temp_str, save_area_info.border_len) || save_area_info.border_len <= 0)
			{
				break;
			}
		}

		if (role_save_area_cfg.save_area_count <= 0)
		{
			return -2;
		}

		m_role_save_area_map.insert(std::make_pair(scene_id, role_save_area_cfg));

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

