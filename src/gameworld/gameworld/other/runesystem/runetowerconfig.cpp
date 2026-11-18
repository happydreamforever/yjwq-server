#include "runetowerconfig.hpp"
#include "servercommon/servercommon.h"
#include "checkresourcecenter.hpp"
#include "monster/monsterpool.h"
#include "servercommon/configcommon.h"

RuneTowerConfig::RuneTowerConfig()
{
}

RuneTowerConfig::~RuneTowerConfig()
{
}

bool RuneTowerConfig::Init(const std::string &configname, std::string *err)
{
	int iRet;
	char errinfo[1024] = { 0 };

	TiXmlDocument document;
	if ("" == configname || !document.LoadFile(configname))
	{
		SNPRINTF(errinfo, sizeof(errinfo), "%s load RuneTowerCfg fail !\n %s", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + "xml root node error";
		return false;
	}

	// ÆäËûÅäÖÃ
	LOAD_CONFIG("other", InitOtherCfg);

	// ²ãÅäÖÃ
	LOAD_CONFIG("layer", InitLayerCfg);

	return true;
}

int RuneTowerConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	if (!GetSubNodeValue(data_element, "offline_time_max", m_other_cfg.offline_time_max) || m_other_cfg.offline_time_max <= 0)
	{
		return -1001;
	}

	if (!GetSubNodeValue(data_element, "offline_time_free", m_other_cfg.offline_time_free) || m_other_cfg.offline_time_free <= 0)
	{
		return -1002;
	}

	if (!GetSubNodeValue(data_element, "offline_time_free_count", m_other_cfg.offline_time_free_count) || m_other_cfg.offline_time_free_count < 0)
	{
		return -1003;
	}

	if (!GetSubNodeValue(data_element, "add_hp_per", m_other_cfg.add_hp_per) || m_other_cfg.add_hp_per < 0)
	{
		return -1004;
	}

	if (!GetSubNodeValue(data_element, "add_gongji_per", m_other_cfg.add_gongji_per) || m_other_cfg.add_gongji_per < 0)
	{
		return -1005;
	}

	if (!GetSubNodeValue(data_element, "add_role_gongji_per", m_other_cfg.add_role_gongji_per) || m_other_cfg.add_role_gongji_per < 0)
	{
		return -1006;
	}

	return 0;
}

int RuneTowerConfig::InitLayerCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -2000;
	}

	while (NULL != data_element)
	{
		int fb_layer = 0;
		if (!GetSubNodeValue(data_element, "fb_layer", fb_layer) || fb_layer <= 0 || fb_layer > RUNE_TOWER_FB_LAYER_MAX)
		{
			return -2001;
		}

		RuneTowerLayerCfg &cfg = m_layer_list[fb_layer];
		cfg.fb_layer = fb_layer;
		
		if (!GetSubNodeValue(data_element, "level_limit", cfg.level_limit) || cfg.level_limit < 0)
		{
			return -2002;
		}

		if (!GetSubNodeValue(data_element, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -2003;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(data_element, "enter_pos_x", cfg.enter_pos.x) || cfg.enter_pos.x <= 0)
		{
			return -2004;
		}

		if (!GetSubNodeValue(data_element, "enter_pos_y", cfg.enter_pos.y) || cfg.enter_pos.y <= 0)
		{
			return -2005;
		}

		if (!GetSubNodeValue(data_element, "monster_id", cfg.monster_id) || !MONSTERPOOL->IsMonsterExist(cfg.monster_id))
		{
			return -2006;
		}

		if (!GetSubNodeValue(data_element, "monster_num", cfg.monster_num) || cfg.monster_num <= 0)
		{
			return -2007;
		}

		if (!GetSubNodeValue(data_element, "monster_pos_x", cfg.monster_pos.x) || cfg.monster_pos.x <= 0)
		{
			return -2008;
		}

		if (!GetSubNodeValue(data_element, "monster_pos_y", cfg.monster_pos.y) || cfg.monster_pos.y <= 0)
		{
			return -2009;
		}

		if (!GetSubNodeValue(data_element, "monster_range", cfg.monster_range) || cfg.monster_range <= 0)
		{
			return -2010;
		}

		if (!GetSubNodeValue(data_element, "monster_rune_exp_rate", cfg.monster_rune_exp_rate) || cfg.monster_rune_exp_rate < 0)
		{
			return -2011;
		}

		if (!GetSubNodeValue(data_element, "monster_rune_exp_min", cfg.monster_rune_exp_min) || cfg.monster_rune_exp_min < 0)
		{
			return -2012;
		}

		if (!GetSubNodeValue(data_element, "monster_rune_exp_max", cfg.monster_rune_exp_max) || cfg.monster_rune_exp_max < cfg.monster_rune_exp_min)
		{
			return -2013;
		}

		if (!GetSubNodeValue(data_element, "first_reward_rune_exp", cfg.first_reward_rune_exp) || cfg.first_reward_rune_exp < 0)
		{
			return -2014;
		}

		{
			int item_count = ItemConfigData::ReadConfigListNoCheck(data_element, std::string("first_reward_item"), cfg.first_reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
			if (item_count < 0)
			{
				return -2100 + item_count;
			}
		}

		if (!GetSubNodeValue(data_element, "normal_reward_rune_exp", cfg.normal_reward_rune_exp) || cfg.normal_reward_rune_exp < 0)
		{
			return -2015;
		}

		{
			int item_count = ItemConfigData::ReadConfigListNoCheck(data_element, std::string("normal_reward_item"), cfg.normal_reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
			if (item_count < 0)
			{
				return -2200 + item_count;
			}
		}

		if (!GetSubNodeValue(data_element, "capability", cfg.capability) || cfg.capability <= 0)
		{
			return -2016;
		}

		if (!GetSubNodeValue(data_element, "kill_monster_speed", cfg.kill_monster_speed) || cfg.kill_monster_speed <= 0.0f)
		{
			return -2017;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const RuneTowerLayerCfg * RuneTowerConfig::GetRuneTowerLayerCfg(int layer) const
{
	if (layer <= 0 || layer > RUNE_TOWER_FB_LAYER_MAX || 0 == m_layer_list[layer].fb_layer)
	{
		return NULL;
	}

	return &m_layer_list[layer];
}
