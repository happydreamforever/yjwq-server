#include "dynamicadjustconfig.hpp"
#include "servercommon/configcommon.h"
#include "scene/sceneregister/sceneregister.hpp"
#include "monster/monsterpool.h"

DynamicAdjustConfig::DynamicAdjustConfig()
{
	
}

DynamicAdjustConfig::~DynamicAdjustConfig()
{

}

bool DynamicAdjustConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG

	LOAD_CONFIG("refresh_adjust", InitRefreshAdjustCfg)

	return true;
}

bool DynamicAdjustConfig::IsAdjustRefreshTime(const RefreshAdjustKeyObj &obj)
{
	return m_refresh_adjust_cfg_map.find(obj) != m_refresh_adjust_cfg_map.end();
}

int DynamicAdjustConfig::GetRefreshAdjustInterval(const RefreshAdjustKeyObj &obj, int role_num)
{
	auto map_iter = m_refresh_adjust_cfg_map.find(obj);
	if (map_iter == m_refresh_adjust_cfg_map.end())
	{
		return 0;
	}

	auto &vec = map_iter->second;
	for (auto vec_it = vec.rbegin(); vec_it != vec.rend(); ++vec_it)
	{
		if (role_num >= vec_it->scene_role_num)
		{
			return vec_it->refresh_interval_ms;
		}
	}

	return 0;
}

int DynamicAdjustConfig::InitRefreshAdjustCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	while (NULL != dataElement)
	{
		RefreshAdjustKeyObj key;

		if (!GetSubNodeValue(dataElement, "scene_id", key.scene_id) || key.scene_id <= 0 || !SceneRegister::Instance().CheckSceneIsExist(key.scene_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "refresh_type", key.refresh_type) || 
			key.refresh_type < RefreshAdjustKeyObj::REFRESH_OBJ_TYPE_GATHER || key.refresh_type >= RefreshAdjustKeyObj::REFRESH_OBJ_TYPE_MAX_COUNT)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "refresh_obj_id", key.refresh_id) || key.refresh_id <= 0 ||
			(RefreshAdjustKeyObj::REFRESH_OBJ_TYPE_COMMON_MONSTER == key.refresh_type && !MONSTERPOOL->IsMonsterExist(key.refresh_id)))
		{
			return -3;
		}

		RefreshAdjustRoleNumToTimeCfg time_cfg;
		if (!GetSubNodeValue(dataElement, "scene_role_num", time_cfg.scene_role_num) || time_cfg.scene_role_num < 0)
		{
			return -4;
		}

		int refresh_interval_s = 0;
		if (!GetSubNodeValue(dataElement, "refresh_interval", refresh_interval_s) || refresh_interval_s <= 0)
		{
			return -5;
		}
		time_cfg.refresh_interval_ms = refresh_interval_s * 1000;

		auto map_iter = m_refresh_adjust_cfg_map.find(key);
		if (map_iter == m_refresh_adjust_cfg_map.end())
		{
			RefreshAdjustRoleNumToTimeCfgVec time_vec;
			time_vec.push_back(time_cfg);
			m_refresh_adjust_cfg_map[key] = time_vec;
		}
		else
		{
			auto &vec = map_iter->second;

			//±£Ö¤ÉýÐòÅÅÐò
			if (vec.rbegin()->scene_role_num >= time_cfg.scene_role_num)
			{
				return -6;
			}
			else
			{
				vec.push_back(time_cfg);
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

