#include "fbequipconfig.hpp"
#include <stdlib.h>
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "task/taskpool.h"
#include "checkresourcecenter.hpp"
#include <string>
#include <set>

FBEquipConfig::FBEquipConfig() : m_team_max_layer(0), m_personal_fb_max_show_layer(0)
{

}

FBEquipConfig::~FBEquipConfig()
{

}

bool FBEquipConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load FBEquipConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();

	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	//{
	//	// 单人层配置
	//	TiXmlElement *personal_layer_element = RootElement->FirstChildElement("personal_layer_list");
	//	if (NULL == personal_layer_element)
	//	{
	//		*err = configname + ": no [personal_layer_list].";
	//		return false;
	//	}

	//	iRet = this->InitPersonalLayerCfg(personal_layer_element);
	//	if (iRet)
	//	{
	//		sprintf(errinfo,"%s: InitPersonalLayerCfg failed %d", configname.c_str(), iRet);
	//		*err = errinfo;
	//		return false;
	//	}
	//}

	//{
	//	// 单人神秘层商店
	//	TiXmlElement *personal_my_shop_element = RootElement->FirstChildElement("personal_mystery_shop");
	//	if (NULL == personal_my_shop_element)
	//	{
	//		*err = configname + ": no [personal_mystery_shop].";
	//		return false;
	//	}

	//	iRet = this->InitPersonalMysteryShopCfg(personal_my_shop_element);
	//	if (iRet)
	//	{
	//		sprintf(errinfo,"%s: InitPersonalMysteryShopCfg failed %d", configname.c_str(), iRet);
	//		*err = errinfo;
	//		return false;
	//	}
	//}

	{
		// 其他配置
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 组队层配置
		TiXmlElement *team_layer_element = RootElement->FirstChildElement("team_layer_list");
		if (NULL == team_layer_element)
		{
			*err = configname + ": no [team_layer_list].";
			return false;
		}

		iRet = this->InitTeamLayerCfg(team_layer_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTeamLayerCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 组队神秘层商店
		TiXmlElement *team_my_shop_element = RootElement->FirstChildElement("team_mystery_shop");
		if (NULL == team_my_shop_element)
		{
			*err = configname + ": no [team_mystery_shop].";
			return false;
		}

		iRet = this->InitTeamMysteryShopCfg(team_my_shop_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTeamMysteryShopCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const FBEquipLayerCfg * FBEquipConfig::GetPersonalLayerCfgByLayer(int layer) const
{
	if (layer < 0 || layer > FB_EQUIP_MAX_LAYER_ID) return NULL;

	return &m_personal_layer_cfg[layer];
}

const FBEquipLayerCfg * FBEquipConfig::GetPersonalLayerCfgBySceneID(int scene_id) const
{
	std::map<int, FBEquipLayerCfg>::const_iterator iter = m_personal_scene_to_layer_map.find(scene_id);
	if (m_personal_scene_to_layer_map.end() == iter) return NULL;

	return &iter->second;
}

const FBEquipJumpLayerCfg * FBEquipConfig::GetPersonalJumpCfgByLayer(int layer) const
{
	if (layer < 0 || layer > FB_EQUIP_MAX_LAYER_ID) return NULL;

	return &m_personal_layer_cfg[layer].jump_layer_cfg;
}

const FBEquipJumpLayerCfg * FBEquipConfig::GetPersonalJumpCfgBySceneID(int scene_id) const
{
	std::map<int, FBEquipLayerCfg>::const_iterator iter = m_personal_scene_to_layer_map.find(scene_id);
	if (m_personal_scene_to_layer_map.end() == iter) return NULL;

	return &iter->second.jump_layer_cfg;
}

const FBEquipMysteryShopItem * FBEquipConfig::GetPersonalMysteryShopCfg(int shop_item_seq) const
{
	if (shop_item_seq < 0 || shop_item_seq >= FB_EQUIP_MAX_GOODS_SEQ) return NULL;
	if (0 == m_personal_mystery_shop_list[shop_item_seq].item_cfg_data.item_id) return NULL;

	return &m_personal_mystery_shop_list[shop_item_seq];
}

int FBEquipConfig::GetPersonalSceneIDByLayer(int layer)
{
	if (layer < 0 || layer > FB_EQUIP_MAX_LAYER_ID) return 0;

	return m_personal_layer_cfg[layer].scene_id;
}

int FBEquipConfig::GetPersonalLayerBySceneID(int scene_id)
{
	std::map<int, FBEquipLayerCfg>::const_iterator iter = m_personal_scene_to_layer_map.find(scene_id);
	if (m_personal_scene_to_layer_map.end() == iter) return 0;

	return iter->second.layer;
}

int FBEquipConfig::GetTrialPersonalEnterSceneID(Posi *pos)
{
	if (NULL != pos) *pos = m_other_cfg.trial_personal_enter_pos;
	return m_other_cfg.trial_personal_begin_scene_id;
}

const FBEquipLayerCfg * FBEquipConfig::GetTeamLayerCfgByLayer(int layer) const
{
	if (layer < 0 || layer > FB_EQUIP_MAX_LAYER_ID) return NULL;

	return &m_team_layer_cfg[layer];
}

const FBEquipLayerCfg * FBEquipConfig::GetTeamLayerCfgBySceneID(int scene_id) const
{
	std::map<int, FBEquipLayerCfg>::const_iterator iter = m_team_scene_to_layer_map.find(scene_id);
	if (m_team_scene_to_layer_map.end() == iter) return NULL;

	return &iter->second;
}

const FBEquipJumpLayerCfg * FBEquipConfig::GetTeamJumpCfgByLayer(int layer) const
{
	if (layer < 0 || layer > FB_EQUIP_MAX_LAYER_ID) return NULL;
	if (m_team_layer_cfg[layer].layer != layer) return NULL;

	return &m_team_layer_cfg[layer].jump_layer_cfg;
}

const FBEquipJumpLayerCfg * FBEquipConfig::GetTeamJumpCfgBySceneID(int scene_id) const
{
	std::map<int, FBEquipLayerCfg>::const_iterator iter = m_team_scene_to_layer_map.find(scene_id);
	if (m_team_scene_to_layer_map.end() == iter) return NULL;

	return &iter->second.jump_layer_cfg;
}

const FBEquipMysteryShopItem * FBEquipConfig::GetTeamMysteryShopCfg(int shop_item_seq) const
{
	if (shop_item_seq < 0 || shop_item_seq >= FB_EQUIP_MAX_GOODS_SEQ) return NULL;
	if (0 == m_team_mystery_shop_list[shop_item_seq].item_cfg_data.item_id) return NULL;

	return &m_team_mystery_shop_list[shop_item_seq];
}

int FBEquipConfig::GetTeamSceneIDByLayer(int layer)
{
	if (layer < 0 || layer > FB_EQUIP_MAX_LAYER_ID) return 0;
	if (m_team_layer_cfg[layer].layer != layer) return 0;

	return m_team_layer_cfg[layer].scene_id;
}

int FBEquipConfig::GetTeamLayerBySceneID(int scene_id)
{
	std::map<int, FBEquipLayerCfg>::const_iterator iter = m_team_scene_to_layer_map.find(scene_id);
	if (m_team_scene_to_layer_map.end() == iter) return 0;

	return iter->second.layer;
}

int FBEquipConfig::InitPersonalLayerCfg(TiXmlElement *RootElement)
{
	int count = 0;
	m_personal_fb_max_show_layer = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		FBEquipLayerCfg cfg;

		if (!GetSubNodeValue(dataElement, "layer", cfg.layer) || cfg.layer <= 0 || cfg.layer > FB_EQUIP_MAX_LAYER_ID)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id))
		{
			return -2;
		}

		if (0 != m_personal_layer_cfg[cfg.layer].layer)
		{
			return -10;
		}

		int is_mystery = 0;
		if (!GetSubNodeValue(dataElement, "is_mystery_layer", is_mystery) || (0 != is_mystery && 1 != is_mystery))
		{
			return -11;
		}
		cfg.is_mystery = (0 != is_mystery);

		if (!GetSubNodeValue(dataElement, "show_layer", cfg.show_layer) || cfg.show_layer < 0 || (!cfg.is_mystery && 0 == cfg.show_layer))
		{
			return -12;
		}

		if (cfg.show_layer > m_personal_fb_max_show_layer)
		{
			m_personal_fb_max_show_layer = cfg.show_layer;
		}

		if (!GetSubNodeValue(dataElement, "pass_exp", cfg.pass_exp))
		{
			return -3;
		}

		{	// 读取跳层配置
			if (!GetSubNodeValue(dataElement, "jump_target_layer", cfg.jump_layer_cfg.target_layer) || cfg.jump_layer_cfg.target_layer > FB_EQUIP_MAX_LAYER_ID || 
				(cfg.jump_layer_cfg.target_layer > 0 && cfg.jump_layer_cfg.target_layer <= cfg.layer + 1))
			{
				return -12;
			}
			if (!GetSubNodeValue(dataElement, "jump_limit_time", cfg.jump_layer_cfg.limit_time) || cfg.jump_layer_cfg.limit_time < 0)
			{
				return -13;
			}

			TiXmlElement *jumpGiftItem = dataElement->FirstChildElement("jump_gift_item");
			if (NULL == jumpGiftItem)
			{
				return -14;
			}

			if (!cfg.jump_layer_cfg.gift_item.ReadConfig(jumpGiftItem))
			{
				return -15; 
			}

			if (!GetSubNodeValue(dataElement, "enter_pos_x", cfg.jump_layer_cfg.enter_pos.x) || cfg.jump_layer_cfg.enter_pos.x < 0)
			{
				return -16;
			}
			if (!GetSubNodeValue(dataElement, "enter_pos_y", cfg.jump_layer_cfg.enter_pos.y) || cfg.jump_layer_cfg.enter_pos.y < 0)
			{
				return -17;
			}

		}
		
		if (m_personal_scene_to_layer_map.end() != m_personal_scene_to_layer_map.find(cfg.scene_id))
		{
			return -20;
		}

		m_personal_layer_cfg[cfg.layer].layer = cfg.layer;
		m_personal_layer_cfg[cfg.layer].scene_id = cfg.scene_id;
		m_personal_layer_cfg[cfg.layer].is_mystery = cfg.is_mystery;
		m_personal_layer_cfg[cfg.layer].show_layer = cfg.show_layer;
		m_personal_layer_cfg[cfg.layer].pass_exp = cfg.pass_exp;
		m_personal_layer_cfg[cfg.layer].jump_layer_cfg = cfg.jump_layer_cfg;

		m_personal_scene_to_layer_map[cfg.scene_id] = cfg;

		++ count;

		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		dataElement = dataElement->NextSiblingElement();
	}

	if (FB_EQUIP_MAX_LAYER_ID != count)
	{
		return -100;
	}

	return 0;
}

int FBEquipConfig::InitPersonalMysteryShopCfg(TiXmlElement *RootElement)
{
	int counter[FB_EQUIP_MAX_LAYER_ID + 1];
	memset(counter, 0, sizeof(counter));

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int shop_item_seq = 0;
		if (!GetSubNodeValue(dataElement, "shop_item_seq", shop_item_seq) || shop_item_seq < 0 || shop_item_seq >= FB_EQUIP_MAX_GOODS_SEQ)
		{
			return -1;
		}

		int layer = 0;
		if (!GetSubNodeValue(dataElement, "layer", layer) || layer <= 0 || layer > FB_EQUIP_MAX_LAYER_ID)
		{
			return -2;
		}

		TiXmlElement *item_element = dataElement->FirstChildElement("item");
		if (NULL == item_element)
		{
			return -3;
		}

		ItemConfigData item_cfg_data;
		if (!item_cfg_data.ReadConfig(item_element))
		{
			return -4;
		}

		if (false == item_cfg_data.is_bind)
		{
			return -50;
		}

		int gold_cost = 0;
		if (!GetSubNodeValue(dataElement, "gold_cost", gold_cost) || gold_cost <= 0)
		{
			return -5;
		}

		int buy_limit = 0;
		if (!GetSubNodeValue(dataElement, "buy_limit", buy_limit) || buy_limit <= 0 || buy_limit >= 120)
		{
			return -6;
		}

		if (0 != m_personal_mystery_shop_list[shop_item_seq].item_cfg_data.item_id)
		{
			return -10;
		}

		m_personal_mystery_shop_list[shop_item_seq].mystery_layer = layer;
		m_personal_mystery_shop_list[shop_item_seq].item_cfg_data = item_cfg_data;
		m_personal_mystery_shop_list[shop_item_seq].gold_price = gold_cost;
		m_personal_mystery_shop_list[shop_item_seq].buy_limit = buy_limit;
		
		++ counter[layer];

		dataElement = dataElement->NextSiblingElement();
	}

	int mystery_layer_count = 0;

	int length = static_cast<int>(sizeof(counter) / sizeof(counter[0]));
	for (int i = 0; i < length; ++i)
	{
		if (counter[i] > 0)
		{
			++ mystery_layer_count;
			
			if (FB_EQUIP_MAX_GOODS_NUM_PER_MYSTERYLAYER != counter[i])
			{
				return -100;
			}			
		}
	}

	if (mystery_layer_count > FB_EQUIP_MAX_MYSTERYLAYER_NUM)
	{
		return -200;
	}

	return 0;
}

int FBEquipConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "personal_double_cost_gold", m_other_cfg.personal_double_cost_gold) || 
			m_other_cfg.personal_double_cost_gold <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "team_double_cost_gold", m_other_cfg.team_double_cost_gold) || 
			m_other_cfg.personal_double_cost_gold <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "trial_task_begin_scend_id", m_other_cfg.trial_personal_begin_scene_id) || 
			m_other_cfg.trial_personal_begin_scene_id <= 0)
		{
			return -3;
		}
		if (m_personal_scene_to_layer_map.end() != m_personal_scene_to_layer_map.find(m_other_cfg.trial_personal_begin_scene_id))
		{
			return -4;
		}
		//CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.trial_personal_begin_scene_id);

		if (!GetSubNodeValue(dataElement, "trial_task_end_scene_id", m_other_cfg.trial_personal_end_scene_id) || 
			m_other_cfg.trial_personal_end_scene_id <= 0)
		{
			return -5;
		}
		if (m_personal_scene_to_layer_map.end() != m_personal_scene_to_layer_map.find(m_other_cfg.trial_personal_end_scene_id))
		{
			return -6;
		}
		//CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.trial_personal_end_scene_id);

		if (!GetSubNodeValue(dataElement, "begin_scene_enter_pos_x", m_other_cfg.trial_personal_enter_pos.x) || m_other_cfg.trial_personal_enter_pos.x < 0)
		{
			return -7;
		}
		if (!GetSubNodeValue(dataElement, "begin_scene_enter_pos_y",  m_other_cfg.trial_personal_enter_pos.y) || m_other_cfg.trial_personal_enter_pos.y < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "trial_task_id",  m_other_cfg.trial_task_id) || NULL == TASKPOOL->GetCfgByTaskID(m_other_cfg.trial_task_id))
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "guild_add_gongji_percent",  m_other_cfg.guild_add_gongji_percent) || m_other_cfg.guild_add_gongji_percent <= 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "join_times", m_other_cfg.join_times) || m_other_cfg.join_times <= 0)
		{
			return -11;
		}
	}

	return 0;
}

int FBEquipConfig::InitTeamLayerCfg(TiXmlElement *RootElement)
{
	m_team_max_layer = 0;
	int count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		FBEquipLayerCfg cfg;

		if (!GetSubNodeValue(dataElement, "layer", cfg.layer) || cfg.layer <= 0 || cfg.layer > FB_EQUIP_MAX_LAYER_ID)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id))
		{
			return -2;
		}

		if (0 != m_team_layer_cfg[cfg.layer].layer)
		{
			return -10;
		}

		int is_mystery = 0;
		if (!GetSubNodeValue(dataElement, "is_mystery_layer", is_mystery) || (0 != is_mystery && 1 != is_mystery))
		{
			return -11;
		}
		cfg.is_mystery = (0 != is_mystery);

		if (!GetSubNodeValue(dataElement, "show_layer", cfg.show_layer) || cfg.show_layer < 0 || (!cfg.is_mystery && 0 == cfg.show_layer))
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "pass_exp", cfg.pass_exp))
		{
			return -3;
		}

		{	// 读取跳层配置
			if (!GetSubNodeValue(dataElement, "jump_target_layer", cfg.jump_layer_cfg.target_layer) || cfg.jump_layer_cfg.target_layer > FB_EQUIP_MAX_LAYER_ID || 
				(cfg.jump_layer_cfg.target_layer > 0 && cfg.jump_layer_cfg.target_layer <= cfg.layer + 1))
			{
				return -12;
			}
			if (!GetSubNodeValue(dataElement, "jump_limit_time", cfg.jump_layer_cfg.limit_time) || cfg.jump_layer_cfg.limit_time < 0)
			{
				return -13;
			}

			TiXmlElement *jumpGiftItem = dataElement->FirstChildElement("jump_gift_item");
			if (NULL == jumpGiftItem)
			{
				return -14;
			}

			if (!cfg.jump_layer_cfg.gift_item.ReadConfig(jumpGiftItem))
			{
				return -15; 
			}

			if (!GetSubNodeValue(dataElement, "enter_pos_x", cfg.jump_layer_cfg.enter_pos.x) || cfg.jump_layer_cfg.enter_pos.x < 0)
			{
				return -16;
			}
			if (!GetSubNodeValue(dataElement, "enter_pos_y", cfg.jump_layer_cfg.enter_pos.y) || cfg.jump_layer_cfg.enter_pos.y < 0)
			{
				return -17;
			}
		}

		if (m_team_scene_to_layer_map.end() != m_team_scene_to_layer_map.find(cfg.scene_id))
		{
			return -20;
		}

		if (m_team_max_layer < cfg.layer)
		{
			m_team_max_layer = cfg.layer;
		}

		m_team_layer_cfg[cfg.layer].layer = cfg.layer;
		m_team_layer_cfg[cfg.layer].scene_id = cfg.scene_id;
		m_team_layer_cfg[cfg.layer].is_mystery = cfg.is_mystery;
		m_team_layer_cfg[cfg.layer].show_layer = cfg.show_layer;
		m_team_layer_cfg[cfg.layer].pass_exp = cfg.pass_exp;
		m_team_layer_cfg[cfg.layer].jump_layer_cfg = cfg.jump_layer_cfg;

		m_team_scene_to_layer_map[cfg.scene_id] = cfg;

		++ count;

		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		dataElement = dataElement->NextSiblingElement();
	}

	//if (count < FB_EQUIP_MAX_LAYER_ID)
	//{
	//	return -100;
	//}

	return 0;
}

int FBEquipConfig::InitTeamMysteryShopCfg(TiXmlElement *RootElement)
{
	int counter[FB_EQUIP_MAX_LAYER_ID + 1];
	memset(counter, 0, sizeof(counter));

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int shop_item_seq = 0;
		if (!GetSubNodeValue(dataElement, "shop_item_seq", shop_item_seq) || shop_item_seq < 0 || shop_item_seq >= FB_EQUIP_MAX_GOODS_SEQ)
		{
			return -1;
		}

		int layer = 0;
		if (!GetSubNodeValue(dataElement, "layer", layer) || layer <= 0 || layer > FB_EQUIP_MAX_LAYER_ID)
		{
			return -2;
		}

		TiXmlElement *item_element = dataElement->FirstChildElement("item");
		if (NULL == item_element)
		{
			return -3;
		}

		ItemConfigData item_cfg_data;
		if (!item_cfg_data.ReadConfig(item_element))
		{
			return -4;
		}

		if (false == item_cfg_data.is_bind)
		{
			return -50;
		}

		int gold_cost = 0;
		if (!GetSubNodeValue(dataElement, "gold_cost", gold_cost) || gold_cost <= 0)
		{
			return -5;
		}

		int buy_limit = 0;
		if (!GetSubNodeValue(dataElement, "buy_limit", buy_limit) || buy_limit <= 0 || buy_limit >= 120)
		{
			return -6;
		}

		if (0 != m_team_mystery_shop_list[shop_item_seq].item_cfg_data.item_id)
		{
			return -10;
		}

		m_team_mystery_shop_list[shop_item_seq].mystery_layer = layer;
		m_team_mystery_shop_list[shop_item_seq].item_cfg_data = item_cfg_data;
		m_team_mystery_shop_list[shop_item_seq].gold_price = gold_cost;
		m_team_mystery_shop_list[shop_item_seq].buy_limit = buy_limit;

		++ counter[layer];

		dataElement = dataElement->NextSiblingElement();
	}

	int mystery_layer_count = 0;

	int length = static_cast<int>(sizeof(counter) / sizeof(counter[0]));
	for (int i = 0; i < length; ++i)
	{
		if (counter[i] > 0)
		{
			++ mystery_layer_count;

			if (FB_EQUIP_MAX_GOODS_NUM_PER_MYSTERYLAYER != counter[i])
			{
				return -100;
			}
		}
	}

	if (mystery_layer_count > FB_EQUIP_MAX_MYSTERYLAYER_NUM)
	{
		return -200;
	}

	return 0;
}
