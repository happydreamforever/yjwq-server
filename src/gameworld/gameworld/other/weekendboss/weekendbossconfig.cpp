#include "config/logicconfigmanager.hpp"
#include "servercommon/configcommon.h"
#include "other/weekendboss/weekendbossconfig.hpp"
#include "monster/monsterpool.h"
#include <algorithm>

WeekendBossConfig::WeekendBossConfig() :m_max_rank_pos(0)
{
}

WeekendBossConfig::~WeekendBossConfig()
{
}

bool WeekendBossConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("boss_cfg", InitWeekendBossCfg);

	LOAD_CONFIG("refresh_cfg", InitRefreshCfg);

	LOAD_CONFIG("score", InitScoreCfg);

	LOAD_CONFIG("score_fact", InitScoreFactCfg);

	LOAD_CONFIG("other", InitOtherCfg);

	LOAD_CONFIG("score_boss_rank_reward", InitScoreBossRankReward);
	
	return true;
}

int WeekendBossConfig::RandomSceneID(int boss_type)
{
	std::vector<SceneID> &scene_vec = m_refresh_scene_list[boss_type];

	std::random_shuffle(scene_vec.begin(), scene_vec.end());

	return scene_vec.front();
}

WeekendBossRefreshConfig * WeekendBossConfig::GetBossRefreshCfg(int boss_type, int scene_id)
{
	if (!IsValidBossType(boss_type))
	{
		return nullptr;
	}

	std::map<BossType, std::map<SceneID, WeekendBossRefreshConfig>>::iterator boss_type_it = m_refresh_cfg_map.find(boss_type);
	if (m_refresh_cfg_map.end() != boss_type_it)
	{
		std::map<SceneID, WeekendBossRefreshConfig>::iterator scene_it = boss_type_it->second.find(scene_id);
		if (boss_type_it->second.end() != scene_it)
		{
			return &(scene_it->second);
		}
	}

	return nullptr;
}

WeekendBossBaseConfig * WeekendBossConfig::GetBossBaseConfig(int boss_type, int weekday, int world_level)
{
	if (!IsValidBossType(boss_type) || !IsValidWeekDay(weekday) || !IsValidWorldLevel(world_level))
	{
		return nullptr;
	}

	for (auto &cfg : m_worldboss_cfg)
	{
		if (boss_type == cfg.boss_type && weekday == cfg.refresh_weekday && world_level >= cfg.world_level_min && world_level <= cfg.world_level_max)
		{
			return &cfg;
		}
	}

	return nullptr;
}

WeekendBossRankRewardConfig * WeekendBossConfig::GetRankRewardByRankPos(int world_level, int rank_pos)
{
	if (!IsValidWorldLevel(world_level))
	{
		return nullptr;
	}

	for (auto &cfg : m_rank_reward_cfg_vec)
	{
		if (cfg.world_level > world_level && cfg.rank_min <= rank_pos && cfg.rank_max >= rank_pos)
		{
			return &cfg;
		}
	}

	return nullptr;
}

int WeekendBossConfig::InitWeekendBossCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (data_element)
	{
		WeekendBossBaseConfig cfg;

		if (!GetSubNodeValue(data_element, "boss_type", cfg.boss_type) || !IsValidBossType(cfg.boss_type))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "refresh_weekday", cfg.refresh_weekday) || !IsValidWeekDay(cfg.refresh_weekday))
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "world_level_min", cfg.world_level_min) || !IsValidWorldLevel(cfg.world_level_min))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "world_level_max", cfg.world_level_max) || !IsValidWorldLevel(cfg.world_level_max)
			|| cfg.world_level_min > cfg.world_level_max)
		{
			return -4;
		}

		char temp_str[32] = "";

		for (int seq = 0; seq < WEEKEND_BOSS_MAX_BOSS_NUM; ++seq)
		{
			sprintf(temp_str, "boss_id_%d", seq + 1);

			if (!GetSubNodeValue(data_element, temp_str, cfg.boss_id[seq]))
			{
				if (0 != cfg.boss_id[seq] && !MONSTERPOOL->IsMonsterExist(cfg.boss_id[seq]))
				{
					return -(5 + seq);
				}
			}

		}

		m_worldboss_cfg.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int WeekendBossConfig::InitScoreCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (data_element)
	{
		if (!GetSubNodeValue(data_element, "total_score", m_score_cfg.total_score) || m_score_cfg.total_score <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "score_min", m_score_cfg.score_min) || m_score_cfg.score_min <= 0)
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;

}

int WeekendBossConfig::InitRefreshCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int scene_id = 0;
	int boss_type = 0;
	while (data_element)
	{
		if (!GetSubNodeValue(data_element, "boss_type", boss_type) || !IsValidBossType(boss_type))
		{
			return -1;
		}

		std::vector<SceneID> &scene_vec = m_refresh_scene_list[boss_type];
		if (!GetSubNodeValue(data_element, "scene_id", scene_id) || scene_id <= 0)
		{
			return -2;
		}

		std::map<SceneID, WeekendBossRefreshConfig> &cfg_map = m_refresh_cfg_map[boss_type];
		WeekendBossRefreshConfig &cfg = cfg_map[scene_id];

		Posi pos(0, 0);
		if (!GetSubNodeValue(data_element, "pos_x", pos.x) || pos.x <= 0)
		{
			return -3;
		}
		if (!GetSubNodeValue(data_element, "pos_y", pos.y) || pos.y <= 0)
		{
			return -4;
		}

		cfg.pos_vector.push_back(pos);
		scene_vec.push_back(scene_id);

		data_element = data_element->NextSiblingElement();
	}

	return 0;

}

int WeekendBossConfig::InitScoreFactCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (data_element)
	{
		WeekendBossScoreFactConfig cfg;
		char temp_str[32] = "";
		for (int i = 0; i < WEEKEND_BOSS_SCORE_FACT_NUM; i++)
		{
			sprintf(temp_str, "fact_%d", i);
			if (!GetSubNodeValue(data_element, temp_str, cfg.fact[i]) || cfg.fact[i] < 0)
			{
				return -1;
			}
		}
		m_score_fact_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;

}

int WeekendBossConfig::InitScoreBossRankReward(TiXmlElement * root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_rank_max = 0;
	int last_world_level = -1;
	while (data_element)
	{
		WeekendBossRankRewardConfig cfg;
		if (!GetSubNodeValue(data_element, "world_level", cfg.world_level) || !IsValidWorldLevel(cfg.world_level - 1)  // 策划要求小于 所以减1
			|| last_world_level > cfg.world_level)
		{
			return -1;
		}

		if (last_world_level != cfg.world_level)
		{
			last_world_level = cfg.world_level;
			last_rank_max = 0;
		}

		if (!GetSubNodeValue(data_element, "rank_min", cfg.rank_min) || cfg.rank_min <= 0 || last_rank_max + 1 != cfg.rank_min)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "rank_max", cfg.rank_max) || cfg.rank_max <= 0 || cfg.rank_min > cfg.rank_max)
		{
			return -4;
		}
		last_rank_max = cfg.rank_max;
		m_max_rank_pos = (cfg.rank_max > m_max_rank_pos ? cfg.rank_max : m_max_rank_pos);

		int item_count = ItemConfigData::ReadConfigList(data_element, "reward_item", cfg.reward_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}

		if (!GetSubNodeValue(data_element, "reward_score", cfg.reward_score) || cfg.reward_score < 0)
		{
			return -5;
		}

		m_rank_reward_cfg_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int WeekendBossConfig::InitOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (data_element)
	{
		int begin_hour = 0;
		if (!GetSubNodeValue(data_element, "equip_boss_refresh_start_time", begin_hour) || begin_hour <= 0 || begin_hour >= 24)
		{
			return -1;
		}
		m_other_cfg.equip_boss_refresh_start_time = begin_hour * SECOND_PER_HOUR;

		int end_hour = 0;
		if (!GetSubNodeValue(data_element, "equip_boss_refresh_end_time", end_hour) || end_hour <= 0
			|| end_hour >= 24 || begin_hour > end_hour)
		{
			return -2;
		}
		m_other_cfg.equip_boss_refresh_end_time = end_hour * SECOND_PER_HOUR;

		data_element = data_element->NextSiblingElement();
	}

	return 0;

}


bool WeekendBossConfig::IsValidBossType(short boss_type)
{
	if (boss_type >= 0 && boss_type < WEEKEND_BOSS_MAX_BOSS_TYPE) return true;

	return false;
}

bool WeekendBossConfig::IsValidWeekDay(short week_day)
{
	if (week_day >= WEEKEND_INDEX_BEGIN && week_day <= WEEKEND_INDEX_END) return true;

	return false;
}

bool WeekendBossConfig::IsValidWorldLevel(short world_level)
{
	if (world_level >= 0 && world_level <= MAX_ROLE_LEVEL) return true;

	return false;
}

