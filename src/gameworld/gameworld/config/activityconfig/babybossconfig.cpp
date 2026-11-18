#include "babybossconfig.hpp"
#include "guildfbconfig.hpp"
#include "servercommon/configcommon.h"
#include "monster/monsterpool.h"
#include "item/itempool.h"
#include "scene/sceneregister/sceneregister.hpp"

BabyBossConfig::BabyBossConfig()
{

}

BabyBossConfig::~BabyBossConfig()
{

}

bool BabyBossConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG

	LOAD_CONFIG("other", InitOtherCfg)
	LOAD_CONFIG("kill_angry_value", InitKillAngryValueCfg)
	LOAD_CONFIG("enter_cost", InitEnterCostCfg)
	//LOAD_CONFIG("log_cfg", InitNeedLogItemConfig)
	LOAD_CONFIG("scene_cfg", InitSceneCfg)

	return true;
}

int BabyBossConfig::GetKillAngryValue(unsigned short monster_id)
{
	auto iter = m_kill_angry_value_cfg_map.find(monster_id);
	if (iter != m_kill_angry_value_cfg_map.end())
	{
		return iter->second;
	}

	return 0;
}

const BabyBossEnterCostCfg * BabyBossConfig::GetEnterCostCfg(int enter_times)
{
	int vec_size = static_cast<int>(m_enter_cost_cfg_vec.size());
	if (enter_times < 0 || enter_times >= vec_size)
	{
		return nullptr;
	}

	return &m_enter_cost_cfg_vec[enter_times];
}

bool BabyBossConfig::NeedLog(ItemID item_id)
{
	return m_need_log_item_set.find(item_id) != m_need_log_item_set.end();
}

const BabyBossSceneCfg * BabyBossConfig::GetSceneCfg(int scene_id)
{
	auto iter = m_scene_cfg.find(scene_id);
	if (m_scene_cfg.end() == iter)
	{
		return nullptr;
	}

	return &(iter->second);
}

bool BabyBossConfig::IsBabyBoss(int scene_id, int scene_type, unsigned short monster_id)
{
	if (scene_type != Scene::SCENE_TYPE_BABY_BOSS)
	{
		return false;
	}

	auto iter = m_scene_cfg.find(scene_id);
	if (m_scene_cfg.end() == iter)
	{
		return false;
	}

	return iter->second.boss_id_set.find(monster_id) != iter->second.boss_id_set.end();
}

int BabyBossConfig::InitOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000000;
	}

	if (!GetSubNodeValue(dataElement, "angry_value_add_per_minute", m_other_cfg.angry_value_add_per_minute) || m_other_cfg.angry_value_add_per_minute < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "angry_value_limit", m_other_cfg.angry_value_limit) || m_other_cfg.angry_value_limit < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "delay_kick_out_time", m_other_cfg.delay_kick_out_time) || m_other_cfg.delay_kick_out_time < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "logout_kick_out_time", m_other_cfg.logout_kick_out_time) || m_other_cfg.logout_kick_out_time < 0)
	{
		return -4;
	}

	return 0;
}

int BabyBossConfig::InitKillAngryValueCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	while (NULL != dataElement)
	{
		unsigned short monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || monster_id <= 0 || !MONSTERPOOL->IsMonsterExist(monster_id))
		{
			return -1;
		}

		int angry_value = -1;
		if (!GetSubNodeValue(dataElement, "angry_value", angry_value) || angry_value < 0)
		{
			return -2;
		}

		if (!m_kill_angry_value_cfg_map.insert(std::make_pair(monster_id, angry_value)).second)
		{
			return -3;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BabyBossConfig::InitEnterCostCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	while (NULL != dataElement)
	{
		int enter_times = -1;
		if (!GetSubNodeValue(dataElement, "enter_times", enter_times) || enter_times != static_cast<int>(m_enter_cost_cfg_vec.size()))
		{
			return -1;
		}

		BabyBossEnterCostCfg cfg;
		if (!GetSubNodeValue(dataElement, "cost", cfg.cost) || cfg.cost < 0)
		{
			return -2;
		}

		int is_bind = -1;
		if (!GetSubNodeValue(dataElement, "is_bind", is_bind) || (is_bind != 0 && is_bind != 1))
		{
			return -2;
		}
		cfg.is_bind = is_bind == 1;

		m_enter_cost_cfg_vec.push_back(cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BabyBossConfig::InitNeedLogItemConfig(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	while (NULL != dataElement)
	{
		ItemID item_id = 0;
		if (!GetSubNodeValue(dataElement, "item_id", item_id) || nullptr == ITEMPOOL->GetItem(item_id))
		{
			return -1;
		}

		if (!m_need_log_item_set.insert(item_id).second)
		{
			return false;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BabyBossConfig::InitSceneCfg(TiXmlElement *root_element)
{
	TiXmlElement *dataElement = root_element->FirstChildElement("data");

	while (NULL != dataElement)
	{
		int scene_id = -1;
		if (!GetSubNodeValue(dataElement, "scene_id", scene_id) || !SceneRegister::Instance().CheckSceneIsExist(scene_id))
		{
			return -1;
		}

		BabyBossSceneCfg &scene_cfg = m_scene_cfg[scene_id];

		scene_cfg.scene_id = scene_id;
		if (!GetSubNodeValue(dataElement, "enter_pos_x", scene_cfg.pos.x) || scene_cfg.pos.x < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "enter_pos_y", scene_cfg.pos.y) || scene_cfg.pos.y < 0)
		{
			return -3;
		}

		unsigned short boss_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", boss_id) || !MONSTERPOOL->IsMonsterExist(boss_id))
		{
			return -4;
		}

		if (!scene_cfg.boss_id_set.insert(boss_id).second)
		{
			return -5;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}
