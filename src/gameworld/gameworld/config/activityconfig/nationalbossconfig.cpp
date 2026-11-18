#include "nationalbossconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "world.h"
#include "scene/scene.h"

NationalBossConfig::NationalBossConfig() : m_scene_id(0), m_refresh_interval_s(0), m_buff_gold(0), m_buy_gongji_percent(0),
	m_max_buy_times(0), m_refresh_count(0), m_reward_count(0)
{
}

NationalBossConfig::~NationalBossConfig()
{

}

bool NationalBossConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load NationalBossConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 
		TiXmlElement *pos_element = RootElement->FirstChildElement("poslist");
		if (NULL == pos_element)
		{
			*err = configname + ": no [poslist].";
			return false;
		}

		iRet = this->InitPosCfg(pos_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 
		TiXmlElement *rwd_element = RootElement->FirstChildElement("rankreward");
		if (NULL == rwd_element)
		{
			*err = configname + ": no [rankreward].";
			return false;
		}

		iRet = this->InitRankRewardCfg(rwd_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitRankRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 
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
		// ÈÎÎñ½±Àø
		TiXmlElement *task_reward_element = RootElement->FirstChildElement("task_reward");
		if (NULL == task_reward_element)
		{
			*err = configname + ": no [task_reward].";
			return false;
		}

		iRet = this->InitTaskRewardCfg(task_reward_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTaskRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int NationalBossConfig::InitPosCfg(TiXmlElement *RootElement)
{
	m_refresh_count =  0;

	int last_world_level = -1;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		if (m_refresh_count >= NATIONALBOSS_FRESH_CONFIG_COUNT)
		{
			return -1;
		}

		NBRefreshItem &cfg_item = m_refresh_list[m_refresh_count];

		if (!GetSubNodeValue(dataElement, "world_level", cfg_item.world_level) || cfg_item.world_level < last_world_level)
		{
			return -2;
		}
		last_world_level = cfg_item.world_level;

		UNSTD_STATIC_CHECK(NATIONALBOSS_FRESH_BOSS_COUNT >= 4);

		{
			int tmp_boss_id = 0;
			if (!GetSubNodeValue(dataElement, "boss_id_1", tmp_boss_id) || !MONSTERPOOL->IsMonsterExist(tmp_boss_id))
			{
				return -13;
			}
			cfg_item.boss_id_list[0] = tmp_boss_id;

			Posi tmp_pos;
			if (!GetSubNodeValue(dataElement, "pos_x_1", tmp_pos.x) || tmp_pos.x <= 0)
			{
				return -14;
			}
			if (!GetSubNodeValue(dataElement, "pos_y_1", tmp_pos.y) || tmp_pos.y <= 0)
			{
				return -15;
			}
			cfg_item.born_pos_list[0] = tmp_pos;
		}

		{
			int tmp_boss_id = 0;
			if (!GetSubNodeValue(dataElement, "boss_id_2", tmp_boss_id) || !MONSTERPOOL->IsMonsterExist(tmp_boss_id))
			{
				return -23;
			}
			cfg_item.boss_id_list[1] = tmp_boss_id;

			Posi tmp_pos;
			if (!GetSubNodeValue(dataElement, "pos_x_2", tmp_pos.x) || tmp_pos.x <= 0)
			{
				return -24;
			}
			if (!GetSubNodeValue(dataElement, "pos_y_2", tmp_pos.y) || tmp_pos.y <= 0)
			{
				return -25;
			}
			cfg_item.born_pos_list[1] = tmp_pos;
		}

		{
			int tmp_boss_id = 0;
			if (!GetSubNodeValue(dataElement, "boss_id_3", tmp_boss_id) || !MONSTERPOOL->IsMonsterExist(tmp_boss_id))
			{
				return -33;
			}
			cfg_item.boss_id_list[2] = tmp_boss_id;

			Posi tmp_pos;
			if (!GetSubNodeValue(dataElement, "pos_x_3", tmp_pos.x) || tmp_pos.x <= 0)
			{
				return -34;
			}
			if (!GetSubNodeValue(dataElement, "pos_y_3", tmp_pos.y) || tmp_pos.y <= 0)
			{
				return -35;
			}
			cfg_item.born_pos_list[2] = tmp_pos;
		}

		{
			int tmp_boss_id = 0;
			if (!GetSubNodeValue(dataElement, "boss_id_4", tmp_boss_id) || !MONSTERPOOL->IsMonsterExist(tmp_boss_id))
			{
				return -33;
			}
			cfg_item.boss_id_list[3] = tmp_boss_id;

			Posi tmp_pos;
			if (!GetSubNodeValue(dataElement, "pos_x_4", tmp_pos.x) || tmp_pos.x <= 0)
			{
				return -34;
			}
			if (!GetSubNodeValue(dataElement, "pos_y_4", tmp_pos.y) || tmp_pos.y <= 0)
			{
				return -35;
			}
			cfg_item.born_pos_list[3] = tmp_pos;
		}

		++ m_refresh_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (0 != m_refresh_list[0].world_level)
	{
		return -100;
	}

	return 0;
}

int NationalBossConfig::InitRankRewardCfg(TiXmlElement *RootElement)
{
	m_reward_count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (m_reward_count >= MAX_REWARD_NUM)
		{
			break;
		}

		NBRankReward cfg;

		if (!GetSubNodeValue(dataElement, "min_rank", cfg.min_rank))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "max_rank", cfg.max_rank))
		{
			return -2;
		}

		TiXmlElement *RandItemElement = dataElement->FirstChildElement("reward_item");
		if (NULL == RandItemElement)
		{
			return -10;
		}

		if (!cfg.item_cfg.ReadConfig(RandItemElement))
		{
			return -11;
		}

		m_reward_list[m_reward_count++] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int NationalBossConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "refresh_interval_s", m_refresh_interval_s) )
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", m_scene_id) )
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "buff_gold", m_buff_gold) )
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "buy_gongji_percent", m_buy_gongji_percent) )
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "max_buy_times", m_max_buy_times) )
		{
			return -5;
		}
	}

	return 0;
}

int NationalBossConfig::InitTaskRewardCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -20000;
	}

	int last_world_level = -1; int last_hurt_percent = -1;

	while (NULL != dataElement)
	{
		if (m_task_reward_cfg.cfg_count >= NBTaskRewardConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -30000;
		}

		NBTaskRewardConfig::ConfigItem &cfg_item = m_task_reward_cfg.cfg_list[m_task_reward_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "world_level", cfg_item.world_level) || cfg_item.world_level < last_world_level)
		{
			return -11;
		}
		if (last_world_level != cfg_item.world_level)
		{
			last_world_level = cfg_item.world_level;
			last_hurt_percent = -1;			
		}

		if (!GetSubNodeValue(dataElement, "hurt_percent", cfg_item.hurt_percent) || cfg_item.hurt_percent <= last_hurt_percent)
		{
			return -1;
		}
		last_hurt_percent = cfg_item.hurt_percent;

		if (!GetSubNodeValue(dataElement, "reward_exp", cfg_item.reward_exp) || cfg_item.reward_exp <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "reward_coin", cfg_item.reward_coin) || cfg_item.reward_coin <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "reward_level", cfg_item.reward_level) || cfg_item.reward_level <= 0)
		{
			return -4;
		}

		++ m_task_reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_task_reward_cfg.cfg_count <= 0)
	{
		return -40000;
	}

	if (0 != m_task_reward_cfg.cfg_list[0].world_level)
	{
		return -50000;
	}

	return 0;
}

const NBRefreshItem * NationalBossConfig::GetRefreshList(int world_level)
{
	for (int i = m_refresh_count - 1; i >= 0; -- i)
	{
		if (world_level >= m_refresh_list[i].world_level)
		{
			return &m_refresh_list[i];
		}
	}

	return NULL;
}

ItemConfigData * NationalBossConfig::GetRankReward(int rank)
{
	if (rank <= 10)
	{
		for (int i = 0; i < m_reward_count; ++i)
		{
			if (rank >= m_reward_list[i].min_rank && rank <= m_reward_list[i].max_rank)
			{
				return &m_reward_list[i].item_cfg;
			}
		}
	}
	else
	{
		for (int i = m_reward_count - 1; i >= 0; --i)
		{
			if (rank >= m_reward_list[i].min_rank && rank <= m_reward_list[i].max_rank)
			{
				return &m_reward_list[i].item_cfg;
			}
		}
	}

	return NULL;
}

const NBTaskRewardConfig::ConfigItem * NationalBossConfig::GetTaskReward(int world_level, int hurt_percent)
{
	int suitable_world_level = 0;
	for (int i = m_task_reward_cfg.cfg_count - 1; i >= 0; -- i)
	{
		if (world_level >= m_task_reward_cfg.cfg_list[i].world_level)
		{
			suitable_world_level = m_task_reward_cfg.cfg_list[i].world_level;
			break;
		}
	}

	for (int i = m_task_reward_cfg.cfg_count - 1; i >= 0; -- i)
	{
		if (suitable_world_level == m_task_reward_cfg.cfg_list[i].world_level)
		{
			if (hurt_percent >= m_task_reward_cfg.cfg_list[i].hurt_percent)
			{
				return &m_task_reward_cfg.cfg_list[i];
			}
		}
	}

	return NULL;
}


