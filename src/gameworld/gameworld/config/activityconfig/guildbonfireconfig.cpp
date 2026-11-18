#include "guildbonfireconfig.hpp"
#include "gamecommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "world.h"
#include <string>

#include "item/itempool.h"

GuildBonfireConfig::GuildBonfireConfig()
	: m_guildexp_cost(0), m_timereward_cd_s(0), m_timereward_range(0), m_timereward_gongxian(0),
	m_gathar_id(0), m_gathar_time_s(0), m_gathar_exist_time_s(0),
	m_gathar_max(0), m_gathar_self_max(0), m_gather_cd(0), m_gather_pos(0, 0), m_gather_range(0), m_mucai_itemid(0), mucai_add_banggong(0), mucai_add_count_limit(0)
{
	memset(m_openfire_scene_list, 0, sizeof(m_openfire_scene_list));
}

GuildBonfireConfig::~GuildBonfireConfig()
{

}

bool GuildBonfireConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		*err = configname + "£ºLoad guild bonfire Config Error, " + document.ErrorDesc();
		return false;
	}  

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *other_element = RootElement->FirstChildElement("other_cfg");
		if (NULL == other_element)
		{
			*err = configname + ": no [other_cfg].";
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
		TiXmlElement *atl_element = RootElement->FirstChildElement("timereward_cfg_list");
		if (NULL == atl_element)
		{
			*err = configname + ": no [activity_time_list].";
			return false;
		}

		iRet = this->InitTimeRewardCfg(atl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTimeRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}
	
	{
		TiXmlElement *ll_element = RootElement->FirstChildElement("gathar_cfg_list");
		if (NULL == ll_element)
		{
			*err = configname + ": no [gathar_cfg_list].";
			return false;
		}

		iRet = this->InitGatharRewardCfg(ll_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitGatharRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *ll_element = RootElement->FirstChildElement("open_fire_scene");
		if (NULL == ll_element)
		{
			*err = configname + ": no [open_fire_scene].";
			return false;
		}

		iRet = this->InitOpenFireSceneCfg(ll_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOpenFireSceneCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int GuildBonfireConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "guildexp_cost", m_guildexp_cost) || m_guildexp_cost < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "timereward_cd_s", m_timereward_cd_s) || m_timereward_cd_s <= 0)
	{
		return -11;
	}
	if (!GetSubNodeValue(dataElement, "timereward_range", m_timereward_range) || m_timereward_range <= 0)
	{
		return -12;
	}
	if (!GetSubNodeValue(dataElement, "timereward_gongxian", m_timereward_gongxian) || m_timereward_gongxian <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "gathar_id", m_gathar_id) || m_gathar_id <= 0)
	{
		return -145;
	}
	if (!GetSubNodeValue(dataElement, "gathar_time_s", m_gathar_time_s) || m_gathar_time_s <= 0)
	{
		return -15;
	}
	if (!GetSubNodeValue(dataElement, "gathar_exist_time_s", m_gathar_exist_time_s) || m_gathar_exist_time_s <= 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "gathar_max", m_gathar_max) || m_gathar_max <= 0)
	{
		return -17;
	}
	if (!GetSubNodeValue(dataElement, "gathar_self_max", m_gathar_self_max) || m_gathar_self_max <= 0)
	{
		return -18;
	}

	if (!GetSubNodeValue(dataElement, "mucai_itemid", m_mucai_itemid) || m_mucai_itemid <= 0)
	{
		return -19;
	}
	if (NULL == ITEMPOOL->GetItem(m_mucai_itemid))
	{
		return -199;
	}

	{
		TiXmlElement *element = dataElement->FirstChildElement("mucai_add_reward_list");
		if (NULL == element)
		{
			return -100;
		}

		int i = 0;
		TiXmlElement *item_element = element->FirstChildElement("mucai_add_reward");
		while (NULL != item_element)
		{
			if (i >= MAX_ATTACHMENT_ITEM_NUM)
			{
				return -101 - i;
			}

			if (!m_mucai_add_reward[i].ReadConfig(item_element))
			{
				return - 151 - i;
			}

			i++;
			item_element = item_element->NextSiblingElement();
		}
	}

	if (!GetSubNodeValue(dataElement, "mucai_add_banggong", mucai_add_banggong) || mucai_add_banggong < 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "mucai_add_count_limit", mucai_add_count_limit) || mucai_add_count_limit < 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "gather_cd", m_gather_cd) || m_gather_cd < 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "gather_pos_x", m_gather_pos.x) || m_gather_pos.x < 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "gather_pos_y", m_gather_pos.y) || m_gather_pos.y < 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "gather_range", m_gather_range) || m_gather_range <= 0)
	{
		return -25;
	}

	return 0;
}

int GuildBonfireConfig::InitTimeRewardCfg(TiXmlElement *RootElement)
{
	int count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (count >= GUILD_BONFIRE_LV_CFG_MAX)
		{
			return -1;
		}

		GuildBonfireTimesCfg *cfg = &m_timereward_cfg_list[count];

		if (!GetSubNodeValue(dataElement, "min_lv", cfg->min_lv) || cfg->min_lv <= 0)
		{
			return -2;
		}
		if (!GetSubNodeValue(dataElement, "max_lv", cfg->max_lv) || cfg->max_lv <= 0)
		{
			return -3;
		}
		if (!GetSubNodeValue(dataElement, "base_exp", cfg->base_exp) || cfg->base_exp < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "base_bangong", cfg->base_bangong) || cfg->base_bangong < 0)
		{
			return -5;
		}

		++ count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildBonfireConfig::InitGatharRewardCfg(TiXmlElement *RootElement)
{
	int count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (count >= GUILD_BONFIRE_LV_CFG_MAX)
		{
			return -1;
		}

		GuildBonfireLvCfg *cfg = &m_gatharreward_cfg_list[count];

		if (!GetSubNodeValue(dataElement, "min_lv", cfg->min_lv) || cfg->min_lv <= 0)
		{
			return -2;
		}
		if (!GetSubNodeValue(dataElement, "max_lv", cfg->max_lv) || cfg->max_lv <= 0)
		{
			return -3;
		}
		if (!GetSubNodeValue(dataElement, "base_exp", cfg->base_exp) || cfg->base_exp < 0)
		{
			return -4;
		}
		
		{
			TiXmlElement *element = dataElement->FirstChildElement("gather_reward_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("gather_reward");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -101 - i;
				}

				if (!cfg->gather_reward[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}

		++ count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildBonfireConfig::InitOpenFireSceneCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	int count = 0;
	while (NULL != dataElement)
	{
		if (count >= GUILD_BONFIRE_SCENE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "guild_bonfire_limit", m_openfire_scene_list[count]) || m_openfire_scene_list[count] < 0)
		{
			return -3;
		}

		++ count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const GuildBonfireTimesCfg * GuildBonfireConfig::GetTimeRewardByLv(int role_lv)
{
	for (int i = 0; i < GUILD_BONFIRE_LV_CFG_MAX; i++)
	{
		if (role_lv >= m_timereward_cfg_list[i].min_lv && role_lv <= m_timereward_cfg_list[i].max_lv)
		{
			return &m_timereward_cfg_list[i];
		}
	}
	
	return NULL;
}

const GuildBonfireLvCfg *  GuildBonfireConfig::GetGatharRewardByLv(int role_lv)
{
	for (int i = 0; i < GUILD_BONFIRE_LV_CFG_MAX; i++)
	{
		if (role_lv >= m_gatharreward_cfg_list[i].min_lv && role_lv <= m_gatharreward_cfg_list[i].max_lv)
		{
			return &m_gatharreward_cfg_list[i];
		}
	}

	return NULL;
}

const void GuildBonfireConfig::GetAddMucaiReward(ItemConfigData *mucai_add_reward)
{
	if (NULL == mucai_add_reward) return;

	for(int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; i++)
	{
		mucai_add_reward[i].item_id = m_mucai_add_reward[i].item_id;
		mucai_add_reward[i].is_bind = m_mucai_add_reward[i].is_bind;
		mucai_add_reward[i].num = m_mucai_add_reward[i].num;
	}
}

bool GuildBonfireConfig::IsOpenFireScene(int scene_id)
{
	for (int i = 0; i < GUILD_BONFIRE_SCENE_MAX; i++)
	{
		if (m_openfire_scene_list[i] == scene_id)
		{
			return true;
		}
	}

	return false;
}

bool GuildBonfireConfig::CanCreateGather(const Posi &pos)
{
	if (abs(pos.x - m_gather_pos.x) > m_gather_range || abs(pos.y - m_gather_pos.y) > m_gather_range)
	{
		return false;
	}

	return true;
}






