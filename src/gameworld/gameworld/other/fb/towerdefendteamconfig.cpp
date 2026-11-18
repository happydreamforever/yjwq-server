#include "towerdefendteamconfig.hpp"
#include <memory.h>
#include <stdlib.h>

#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "checkresourcecenter.hpp"
#include "monster/monsterpool.h"
#include "scene/scene.h"
#include <set>

#include <string>

TeamTowerDefendConfig::TeamTowerDefendConfig() : m_wave_refresh_start_delay(0), m_wave_refresh_interval(0),
	m_life_tower_monster_id(0), m_team_life_tower_monster_id(0), m_warning_interval_s(0), m_sync_interval_s(0)
{
	UNSTD_STATIC_CHECK(sizeof(m_warning_percent_list) / sizeof(m_warning_percent_list[0]) >= 2);

	m_warning_percent_list[0] = TEAM_TOWERDEFEND_WARNING_PERCENT_50;
	m_warning_percent_list[1] = TEAM_TOWERDEFEND_WARNING_PERCENT_10;

	memset(m_skill_up_cost_list, 0, sizeof(m_skill_up_cost_list));
}

TeamTowerDefendConfig::~TeamTowerDefendConfig()
{

}

bool TeamTowerDefendConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load TowerDefendConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 其他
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
		// 关卡配置
		TiXmlElement *level_element = RootElement->FirstChildElement("level_scene_cfg");
		if (NULL == level_element)
		{
			*err = configname + ": no [level_scene_cfg].";
			return false;
		}

		iRet = this->InitLevelCfg(level_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 组队塔防波次
		TiXmlElement *wave_element = RootElement->FirstChildElement("team_wave_list");
		if (NULL == wave_element)
		{
			*err = configname + ": no [team_wave_list].";
			return false;
		}

		iRet = this->InitTeamWaveCfg(wave_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTeamWaveCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 波次
		TiXmlElement *wave_element = RootElement->FirstChildElement("wave_list");
		if (NULL == wave_element)
		{
			*err = configname + ": no [wave_list].";
			return false;
		}

		iRet = this->InitWaveCfg(wave_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitWaveCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 路线
		TiXmlElement *path_element = RootElement->FirstChildElement("path_list");
		if (NULL == path_element)
		{
			*err = configname + ": no [path_list].";
			return false;
		}

		iRet = this->InitPathCfg(path_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitPathCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 技能
		TiXmlElement *skill_element = RootElement->FirstChildElement("skill_cfg");
		if (NULL == skill_element)
		{
			*err = configname + ": no [skill_cfg].";
			return false;
		}

		iRet = this->InitSkillCfg(skill_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSkillCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 购买参与次数
		TiXmlElement *buy_join_times_element = RootElement->FirstChildElement("buy_cost");
		if (NULL == buy_join_times_element)
		{
			*err = configname + ": no [buy_cost].";
			return false;
		}

		iRet = this->InitBuyJoinTimesCfg(buy_join_times_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBuyJoinTimesCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int TeamTowerDefendConfig::InitTeamWaveCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -100000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -200000;
	}

	int last_wave = -1;
	std::set<int> monsterid_repeat_checker;

	while (NULL != dataElement)
	{
		int wave = 0;
		if (!GetSubNodeValue(dataElement, "wave", wave) || wave != last_wave + 1 || wave >= TEAM_TOWERDEFEND_WAVE_COUNT)
		{
			return -2;
		}
		last_wave = wave;

		TeamTowerDefendWaveCfg &wave_cfg = m_other_cfg.team_wave_list[wave] ;
		wave_cfg.wave = wave;

		if (!GetSubNodeValue(dataElement, "next_wave_s", wave_cfg.next_wave_s) || wave_cfg.next_wave_s <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "kill_score", wave_cfg.kill_score) || wave_cfg.kill_score <= 0)
		{
			return -4;
		}

		{
			char tmp_tag[32];
			for (int i = TEAM_TOWERDEFEND_PATH_LEFT; i < TEAM_TOWERDEFEND_PATH_MAX; ++i)
			{
				memset(tmp_tag, 0, sizeof(tmp_tag));
				sprintf(tmp_tag, "monster_id_%d", i);
				if (!GetSubNodeValue(dataElement, tmp_tag, wave_cfg.monster_id_list[i]) || wave_cfg.monster_id_list[i] < 0)
				{
					return -20;
				}

				if (wave_cfg.monster_id_list[i] > 0)
				{
					if (!MONSTERPOOL->IsMonsterExist(wave_cfg.monster_id_list[i]))
					{
						return -21;
					}

					if (monsterid_repeat_checker.end() != monsterid_repeat_checker.find(wave_cfg.monster_id_list[i]))
					{
						return -22;
					}
				}

				memset(tmp_tag, 0, sizeof(tmp_tag));
				sprintf(tmp_tag, "monster_count_%d", i);
				if (!GetSubNodeValue(dataElement, tmp_tag, wave_cfg.monster_count_list[i]) || wave_cfg.monster_count_list[i] < 0)
				{
					return -25;
				}

				if (wave_cfg.monster_id_list[i] > 0 && 0 == wave_cfg.monster_count_list[i])
				{
					return -26;
				}

				if (wave_cfg.monster_count_list[i] * m_wave_refresh_interval >= wave_cfg.next_wave_s)
				{
					return -27; 
				}

				wave_cfg.total_monster_count += wave_cfg.monster_count_list[i];
			}
		}

		for (int i = TEAM_TOWERDEFEND_PATH_LEFT; i < TEAM_TOWERDEFEND_PATH_MAX; ++i)
		{
			monsterid_repeat_checker.insert(wave_cfg.monster_id_list[i]);
		}

		++ m_other_cfg.team_wave_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TeamTowerDefendConfig::InitWaveCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -100000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -200000;
	}

	int last_wave_list[TeamTowerDefendLevelCfg::CONFIG_ITEM_MAX_COUNT];
	for (int i = 0; i < TeamTowerDefendLevelCfg::CONFIG_ITEM_MAX_COUNT; ++ i)
	{
		last_wave_list[i] = -1;
	}

	while (NULL != dataElement)
	{
		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level < 0 || level >= TeamTowerDefendLevelCfg::CONFIG_ITEM_MAX_COUNT || level >= m_level_cfg.cfg_count)
		{
			return -1;
		}

		TeamTowerDefendLevelCfg::ConfigItem &cfg_item = m_level_cfg.cfg_list[level];
		int &last_wave = last_wave_list[level];

		int wave = 0;
		if (!GetSubNodeValue(dataElement, "wave", wave) || wave != last_wave + 1 || wave >= TEAN_TOWERDEFEND_WAVE_COUNT_PER_LEVEL)
		{
			return -2;
		}
		last_wave = wave;

		TeamTowerDefendWaveCfg &wave_cfg = cfg_item.wave_list[wave];
		wave_cfg.wave = wave;

		if (!GetSubNodeValue(dataElement, "next_wave_s", wave_cfg.next_wave_s) || wave_cfg.next_wave_s <= 0)
		{
			return -3;
		}

		{
			char tmp_tag[32];
			for (int i = TEAM_TOWERDEFEND_PATH_LEFT; i < TEAM_TOWERDEFEND_PATH_MAX; ++i)
			{
				memset(tmp_tag, 0, sizeof(tmp_tag));
				sprintf(tmp_tag, "monster_id_%d", i);
				if (!GetSubNodeValue(dataElement, tmp_tag, wave_cfg.monster_id_list[i]) || wave_cfg.monster_id_list[i] < 0)
				{
					return -20;
				}

				if (wave_cfg.monster_id_list[i] > 0 && !MONSTERPOOL->IsMonsterExist(wave_cfg.monster_id_list[i]))
				{
					return -21;
				}

				memset(tmp_tag, 0, sizeof(tmp_tag));
				sprintf(tmp_tag, "monster_count_%d", i);
				if (!GetSubNodeValue(dataElement, tmp_tag, wave_cfg.monster_count_list[i]) || wave_cfg.monster_count_list[i] < 0)
				{
					return -25;
				}

				if (wave_cfg.monster_id_list[i] > 0 && 0 == wave_cfg.monster_count_list[i])
				{
					return -26;
				}

				if (wave_cfg.monster_count_list[i] * m_wave_refresh_interval >= wave_cfg.next_wave_s)
				{
					return -27;
				}

				wave_cfg.total_monster_count += wave_cfg.monster_count_list[i];
			}
		}

		++ cfg_item.wave_count;

		dataElement = dataElement->NextSiblingElement();
	}

	for (int i = 0; i < m_level_cfg.cfg_count; ++ i)
	{
		if (!this->CheckLevelMonsterID(m_level_cfg.cfg_list[i]))
		{
			return -300000;
		}
	}

	return 0;
}

int TeamTowerDefendConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -100000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -200000;
	}

	m_level_cfg.cfg_count = 0;

	int last_level = -1;
	std::set<int> sceneid_set;

	while (NULL != dataElement)
	{
		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level != last_level + 1 || level >= TeamTowerDefendLevelCfg::CONFIG_ITEM_MAX_COUNT)
		{
			return -2;
		}
		last_level = level;

		TeamTowerDefendLevelCfg::ConfigItem &cfg_item = m_level_cfg.cfg_list[level];
		cfg_item.level = level;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg_item.scene_id) || cfg_item.scene_id <= 0)
		{
			return -3;
		}
		if (sceneid_set.end() != sceneid_set.find(cfg_item.scene_id))
		{
			return -4;
		}
		sceneid_set.insert(cfg_item.scene_id);
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg_item.scene_id);

		if (!GetSubNodeValue(dataElement, "birth_pos_x", cfg_item.birth_pos.x) || cfg_item.birth_pos.x <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "birth_pos_y", cfg_item.birth_pos.y) || cfg_item.birth_pos.y <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "need_level", cfg_item.role_level) || cfg_item.role_level <= 0)
		{
			return -7;
		}

		++ m_level_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TeamTowerDefendConfig::InitPathCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int path = 0;
		if (!GetSubNodeValue(dataElement, "path_idx", path) || path <= TEAM_TOWERDEFEND_PATH_INVALID || path >= TEAM_TOWERDEFEND_PATH_MAX)
		{
			return -2;
		}

		{
			char tmp_tag[32];
			for (int i = 0; i < TEAM_TOWERDEFEND_PATH_POINT_COUNT; ++i)
			{
				memset(tmp_tag, 0, sizeof(tmp_tag));
				sprintf(tmp_tag, "pos_x_%d", i + 1);
				if (!GetSubNodeValue(dataElement, tmp_tag, wave_pathway_list[path][i].x) || wave_pathway_list[path][i].x < 0)
				{
					return -10;
				}

				memset(tmp_tag, 0, sizeof(tmp_tag));
				sprintf(tmp_tag, "pos_y_%d", i + 1);
				if (!GetSubNodeValue(dataElement, tmp_tag, wave_pathway_list[path][i].y) || wave_pathway_list[path][i].y < 0)
				{
					return -11;
				}
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TeamTowerDefendConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "first_wave_s", m_wave_refresh_start_delay) || m_wave_refresh_start_delay <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", m_wave_refresh_interval) || m_wave_refresh_interval <= 0)
		{
			return -2;
		}

		{
			if (!GetSubNodeValue(dataElement, "life_tower_monster_id", m_life_tower_monster_id) || m_life_tower_monster_id <= 0)
			{
				return -6;
			}
			if (!MONSTERPOOL->IsMonsterExist(m_life_tower_monster_id))
			{
				return -7;
			}

			if (!GetSubNodeValue(dataElement, "team_life_tower_monster_id", m_team_life_tower_monster_id) || m_team_life_tower_monster_id <= 0)
			{
				return -6;
			}
			if (!MONSTERPOOL->IsMonsterExist(m_team_life_tower_monster_id))
			{
				return -7;
			}
		}

		if (!GetSubNodeValue(dataElement, "warning_interval_s", m_warning_interval_s) || m_warning_interval_s <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "sync_interval_s", m_sync_interval_s) || m_sync_interval_s <= 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "free_join_times", m_other_cfg.free_join_times) || m_other_cfg.free_join_times < 0 || m_other_cfg.free_join_times > 16)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "auto_fb_empty_grid", m_other_cfg.auto_fb_empty_grid) || m_other_cfg.auto_fb_empty_grid <= 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "auto_item_id", m_other_cfg.auto_item_id) || NULL == ITEMPOOL->GetItem(m_other_cfg.auto_item_id))
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "auto_item_count", m_other_cfg.auto_item_count) || m_other_cfg.auto_item_count <= 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement, "team_enter_sceneid", m_other_cfg.team_enter_sceneid) || m_other_cfg.team_enter_sceneid <= 0)
		{
			return -17;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.team_enter_sceneid);

		if (!GetSubNodeValue(dataElement, "team_birth_pos_x", m_other_cfg.team_enter_pos.x) || m_other_cfg.team_enter_pos.x <= 0)
		{
			return -18;
		}

		if (!GetSubNodeValue(dataElement, "team_birth_pos_y", m_other_cfg.team_enter_pos.y) || m_other_cfg.team_enter_pos.y <= 0)
		{
			return -19;
		}
	}

	return 0;
}

int TeamTowerDefendConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	int count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	std::set<int> skillid_repeat_checker;
	std::set<int> skill_seq_repeat_checker[TEAM_TOWERDEFEND_ATTRTYPE_MAX];

	while (NULL != dataElement)
	{
		TeamTowerDefendSkillCfg::ConfigItem cfg;

		if (!GetSubNodeValue(dataElement, "skill_index", cfg.skill_index) || cfg.skill_index < 0 || cfg.skill_index >= TeamTowerDefendSkillCfg::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		if (!m_skill_cfg.cfg_list[cfg.skill_index].Invalid())
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "cd_s", cfg.cd_s) || cfg.cd_s < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "distance", cfg.distance) || cfg.distance <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "param_a", cfg.param_a))
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "param_b", cfg.param_b))
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "param_c", cfg.param_c))
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "energy", cfg.energy_cost) || cfg.energy_cost < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "hurt_percent", cfg.hurt_percent) || cfg.hurt_percent < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "fix_hurt", cfg.fix_hurt) || cfg.fix_hurt < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "cd_factor", cfg.cd_factor) || cfg.cd_factor < 0)
		{
			return -13;
		}

		{
			if (!GetSubNodeValue(dataElement, "attr_type", cfg.attr_type) || cfg.attr_type < TEAM_TOWERDEFEND_ATTRTYPE_INVALID || cfg.attr_type >= TEAM_TOWERDEFEND_ATTRTYPE_MAX)
			{
				return -100;
			}

			if (!GetSubNodeValue(dataElement, "skill_seq", cfg.skill_seq) || cfg.skill_seq < 0 || cfg.skill_seq >= TEAM_TOWERDEFEND_NORMAL_SKILL_COUNT)
			{
				return -101;
			}

			if (!GetSubNodeValue(dataElement, "skill_id", cfg.skill_id) || cfg.skill_id < 0 || cfg.skill_id >= TEAM_TOWERDEFEND_MAX_SKILL_COUNT)
			{
				return -102;
			}

			if (TEAM_TOWERDEFEND_ATTRTYPE_INVALID == cfg.attr_type)
			{
				if (0 != cfg.skill_id)
				{
					return -103;
				}
			}
			if (cfg.attr_type > TEAM_TOWERDEFEND_ATTRTYPE_INVALID && cfg.attr_type < TEAM_TOWERDEFEND_ATTRTYPE_MAX)
			{
				if (skill_seq_repeat_checker[cfg.attr_type].end() != skill_seq_repeat_checker[cfg.attr_type].find(cfg.skill_seq))
				{
					return -104;
				}
				skill_seq_repeat_checker[cfg.attr_type].insert(cfg.skill_seq);

				if (skillid_repeat_checker.end() != skillid_repeat_checker.find(cfg.skill_id))
				{
					return -105;
				}
				skillid_repeat_checker.insert(cfg.skill_id);

				{
					UNSTD_STATIC_CHECK(sizeof(m_team_skill_base_list) / sizeof(m_team_skill_base_list[0]) == TEAM_TOWERDEFEND_MAX_SKILL_COUNT);
					UNSTD_STATIC_CHECK(TEAM_TOWERDEFEND_MAX_SKILL_LEVEL <= MAX_SKILL_LEVEL);

					TeamTowerDefendSkill &skill_base = m_team_skill_base_list[cfg.skill_id];
					UInt16 scene_skill_id = static_cast<UInt16>(GetSkillIDBySceneTypeAndIndex(Scene::SCENE_TYPE_TEAM_TOWERDEFEND, cfg.skill_id));
					skill_base.SetSkillID(scene_skill_id);
					skill_base.SetSkillCfgID(cfg.skill_id);
					skill_base.SetAttackDis(cfg.distance);

					for (int i = 1; i <= TEAM_TOWERDEFEND_MAX_SKILL_LEVEL; ++i)
					{
						skill_base.SetParamA(cfg.param_a, i);
						skill_base.SetParamB(cfg.param_b, i);
						skill_base.SetParamC(cfg.param_c, i);
						skill_base.SetCD(cfg.cd_s - i * cfg.cd_factor, i);
						skill_base.SetHurtPercent(cfg.hurt_percent, i);
						skill_base.SetFixHurt(cfg.fix_hurt, i);
					}
				}
			}
		}

		m_skill_cfg.cfg_list[cfg.skill_index] = cfg;

		++ count;

		dataElement = dataElement->NextSiblingElement();
	}

	if (count != TeamTowerDefendSkillCfg::CONFIG_ITEM_MAX_COUNT)
	{
		return -50;
	}

	for (int i = TEAM_TOWERDEFEND_ATTRTYPE_INVALID + 1; i < TEAM_TOWERDEFEND_ATTRTYPE_MAX; ++ i)
	{
		if (TEAM_TOWERDEFEND_NORMAL_SKILL_COUNT != (int)skill_seq_repeat_checker[i].size())
		{
			return -60;
		}
	}

	return 0;
}

int TeamTowerDefendConfig::InitBuyJoinTimesCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	m_buy_join_times_cfg.cfg_count = 0;

	int last_buy_times = 0;

	while (NULL != data_element)
	{
		if (m_buy_join_times_cfg.cfg_count >= TeamTowerDefendBuyJoinTimesCfg::CONFIG_ITEM_MAX_COUNT)
		{
			return -30000;
		}

		TeamTowerDefendBuyJoinTimesCfg::ConfigItem &cfg_item = m_buy_join_times_cfg.cfg_list[m_buy_join_times_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "buy_times", cfg_item.buy_times) || cfg_item.buy_times <= last_buy_times)
		{
			return -1;
		}
		last_buy_times = cfg_item.buy_times;

		if (!GetSubNodeValue(data_element, "gold_cost", cfg_item.gold_cost) || cfg_item.gold_cost <= 0)
		{
			return -2;
		}

		++ m_buy_join_times_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	if (1 != m_buy_join_times_cfg.cfg_list[0].buy_times)
	{
		return -40000;
	}

	return 0;
}

int TeamTowerDefendConfig::InitSkillLearnCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int skill_id = 0;
		int skill_level = 0;
		int score_cost = 0;

		if (!GetSubNodeValue(dataElement, "skill_index", skill_id) || skill_id <= 0 || skill_id >= TEAM_TOWERDEFEND_MAX_SKILL_COUNT)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "skill_level", skill_level) || skill_level <= 0 || skill_level > TEAM_TOWERDEFEND_MAX_SKILL_LEVEL)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "score_cost", score_cost) || score_cost < 0)
		{
			return -3;
		}

		m_skill_up_cost_list[skill_id][skill_level] = score_cost;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int TeamTowerDefendConfig::GetWaveCountBySceneID(int scene_id) const
{
	const TeamTowerDefendLevelCfg::ConfigItem * cfg_item = this->GetLevelCfgBySceneID(scene_id);
	if (NULL == cfg_item)
	{
		return 0;
	}

	return cfg_item->wave_count;
}

const TeamTowerDefendWaveCfg * TeamTowerDefendConfig::GetWaveCfg(int scene_id, int wave) const
{
	if (scene_id <= 0 || wave < 0 || wave >= TEAM_TOWERDEFEND_WAVE_COUNT)
	{
		return NULL;
	}

	const TeamTowerDefendLevelCfg::ConfigItem * cfg_item = this->GetLevelCfgBySceneID(scene_id);
	if (NULL != cfg_item)
	{
		if (wave < cfg_item->wave_count)
		{
			return &cfg_item->wave_list[wave];
		}
	}

	return NULL;
}

const TeamTowerDefendWaveCfg * TeamTowerDefendConfig::GetWaveCfgByMonsterID(int scene_id, int monster_id) const
{
	if (monster_id <= 0 || scene_id <= 0)
	{
		return NULL;
	}

	const TeamTowerDefendLevelCfg::ConfigItem *cfg_item = this->GetLevelCfgBySceneID(scene_id);
	if (NULL == cfg_item)
	{
		return NULL;
	}

	for (int i = 0; i < cfg_item->wave_count; ++ i)
	{
		const TeamTowerDefendWaveCfg *wave_cfg = &cfg_item->wave_list[i];

		for (int j = 0; j < TEAM_TOWERDEFEND_PATH_MAX; ++ j)
		{
			if (wave_cfg->monster_id_list[j] == monster_id)
			{
				return wave_cfg;
			}
		}
	}

	return NULL;
}

const TeamTowerDefendWaveCfg * TeamTowerDefendConfig::GetTeamWaveCfg(int wave) const
{
	if (wave >= 0 && wave < m_other_cfg.team_wave_count)
	{
		return &m_other_cfg.team_wave_list[wave];
	}

	return NULL;
}

const TeamTowerDefendWaveCfg * TeamTowerDefendConfig::GetTeamWaveCfgByMonsterID(int monster_id) const
{
	for (int wave = 0; wave < m_other_cfg.team_wave_count; ++ wave)
	{
		const TeamTowerDefendWaveCfg *wave_cfg = &m_other_cfg.team_wave_list[wave];

		for (int path_idx = 0; path_idx < TEAM_TOWERDEFEND_PATH_MAX; ++ path_idx)
		{
			if (wave_cfg->monster_id_list[path_idx] == monster_id)
			{
				return wave_cfg;
			}
		}
	}

	return NULL;
}

Posi TeamTowerDefendConfig::GetBirthPos(int path) const
{
	if (path <= TEAM_TOWERDEFEND_PATH_INVALID || path >= TEAM_TOWERDEFEND_PATH_MAX) 
	{
		return wave_pathway_list[TEAM_TOWERDEFEND_PATH_MID][0];
	}

	return wave_pathway_list[path][0];
}

bool TeamTowerDefendConfig::GetNextPosi(int birth_path, const Posi &curr_pos, Posi *pos)
{
	UNSTD_STATIC_CHECK(TEAM_TOWERDEFEND_PATH_MAX > 0);

	birth_path = birth_path % TEAM_TOWERDEFEND_PATH_MAX;

	Posi last_posi = wave_pathway_list[birth_path][TEAM_TOWERDEFEND_PATH_POINT_COUNT - 1];

	for (int count_i = 0; count_i < TEAM_TOWERDEFEND_PATH_MAX; count_i++)
	{
		int i = (count_i + birth_path) % TEAM_TOWERDEFEND_PATH_MAX;

		bool is_find = false;
		for (int j = 0; j < TEAM_TOWERDEFEND_PATH_POINT_COUNT - 1; j++)
		{
			Posi pos1 = wave_pathway_list[i][j], pos2 = wave_pathway_list[i][j+1];
			Posi deltaPos = pos2 - pos1;

			float dir = atan2((float)deltaPos.y, (float)deltaPos.x);
			dir = -dir;
			float distance = sqrt((float)(deltaPos.x * deltaPos.x + deltaPos.y * deltaPos.y));

			Posi offofset_pos = curr_pos - pos1;

			float x = offofset_pos.x * cos(dir) - offofset_pos.y * sin(dir);
			float y = offofset_pos.x * sin(dir) + offofset_pos.y * cos(dir);
			if (x >= -2.0f && x <= distance + 2.0f && y >= -20.0f && y <= 20.0f)
			{
				is_find = true;
				if (NULL != pos) *pos = pos2;
			}
		}
		if (is_find) return true;
	}

	if (NULL != pos) *pos = last_posi;

	return false;
}

bool TeamTowerDefendConfig::CheckWarning(int old_percent, int now_percent, int *warning_percent)
{
	for (int i = 0; i < TEAM_TOWERDEFEND_WARNING_PERCENT_COUNT; ++i)
	{
		if (old_percent >= m_warning_percent_list[i] && now_percent < m_warning_percent_list[i])
		{
			if (NULL != warning_percent) *warning_percent = m_warning_percent_list[i];
			return true;
		}
	}

	return false;
}

const TeamTowerDefendLevelCfg::ConfigItem * TeamTowerDefendConfig::GetLevelCfgBySceneID(int scene_id) const
{
	for (int i = 0; i < m_level_cfg.cfg_count && i < TeamTowerDefendLevelCfg::CONFIG_ITEM_MAX_COUNT; ++ i)
	{
		if (m_level_cfg.cfg_list[i].scene_id == scene_id)
		{
			return &m_level_cfg.cfg_list[i];
		}
	}

	return NULL;
}

const TeamTowerDefendLevelCfg::ConfigItem * TeamTowerDefendConfig::GetLevelCfg(int level) const
{
	if (level < 0 || level >= TeamTowerDefendLevelCfg::CONFIG_ITEM_MAX_COUNT || level >= m_level_cfg.cfg_count)
	{
		return NULL;
	}

	return &m_level_cfg.cfg_list[level];
}

const TeamTowerDefendSkillCfg::ConfigItem * TeamTowerDefendConfig::GetSkillCfg(int skill_index)
{
	if (skill_index < 0 || skill_index >= TeamTowerDefendSkillCfg::CONFIG_ITEM_MAX_COUNT)
	{
		return NULL;
	}

	return &m_skill_cfg.cfg_list[skill_index];
}

int TeamTowerDefendConfig::GetBuyJoinTimesCfg(int buy_times)
{
	for (int i = m_buy_join_times_cfg.cfg_count - 1; i >= 0; -- i)
	{
		if (buy_times >= m_buy_join_times_cfg.cfg_list[i].buy_times)
		{
			return m_buy_join_times_cfg.cfg_list[i].gold_cost;
		}
	}

	return 0;
}

const TeamTowerDefendSkillCfg::ConfigItem * TeamTowerDefendConfig::GetTeamSkillCfg(int skill_id)
{
	for (int i = 0; i < TeamTowerDefendSkillCfg::CONFIG_ITEM_MAX_COUNT; ++ i)
	{
		if (m_skill_cfg.cfg_list[i].attr_type > TEAM_TOWERDEFEND_ATTRTYPE_INVALID && m_skill_cfg.cfg_list[i].attr_type < TEAM_TOWERDEFEND_ATTRTYPE_MAX)
		{
			if (m_skill_cfg.cfg_list[i].skill_id == skill_id)
			{
				return &m_skill_cfg.cfg_list[i];
			}
		}
	}

	return NULL;
}

void TeamTowerDefendConfig::GetTeamSkillListByAttr(int attr_type, int skill_id_list[TEAM_TOWERDEFEND_NORMAL_SKILL_COUNT]) const
{
	for (int i = 0; i < TeamTowerDefendSkillCfg::CONFIG_ITEM_MAX_COUNT; ++i)
	{
		if (attr_type == m_skill_cfg.cfg_list[i].attr_type)
		{
			if (m_skill_cfg.cfg_list[i].skill_seq >= 0 && m_skill_cfg.cfg_list[i].skill_seq < TEAM_TOWERDEFEND_NORMAL_SKILL_COUNT)
			{
				skill_id_list[m_skill_cfg.cfg_list[i].skill_seq] = m_skill_cfg.cfg_list[i].skill_id;
			}
		}
	}
}

int TeamTowerDefendConfig::GetUpTeamSkillCost(int skill_id, int skill_level) const
{
	if (skill_id > 0 && skill_id < TEAM_TOWERDEFEND_MAX_SKILL_COUNT) 
	{
		if (skill_level >= 1 && skill_level <= TEAM_TOWERDEFEND_MAX_SKILL_LEVEL)
		{
			return m_skill_up_cost_list[skill_id][skill_level];
		}
	}

	return 9999999;
}

const TeamTowerDefendSkill * TeamTowerDefendConfig::GetTeamSkillBase(int skill_id) const
{
	if (skill_id <= 0 || skill_id >= TEAM_TOWERDEFEND_MAX_SKILL_COUNT) return NULL;

	return &m_team_skill_base_list[skill_id];
}

bool TeamTowerDefendConfig::CheckLevelMonsterID(const TeamTowerDefendLevelCfg::ConfigItem &cfg_item)
{
	std::set<int> monster_id_list;

	for (int j = 0; j < cfg_item.wave_count; ++ j)
	{
		const TeamTowerDefendWaveCfg &wave_cfg = cfg_item.wave_list[j];
		std::set<int> cur_wave_monster_id_list;

		for (int k = 0; k < TEAM_TOWERDEFEND_PATH_MAX; ++k)
		{
			if (wave_cfg.monster_id_list[k] > 0)
			{
				cur_wave_monster_id_list.insert(wave_cfg.monster_id_list[k]);
			}
		}

		if (cur_wave_monster_id_list.size() <= 0)
		{
			return false;
		}

		for (std::set<int>::iterator it = cur_wave_monster_id_list.begin(); cur_wave_monster_id_list.end() != it; ++ it)
		{
			if (monster_id_list.end() != monster_id_list.find(*it))
			{
				return false;
			}

			monster_id_list.insert(*it);
		}
	}

	return true;
}

