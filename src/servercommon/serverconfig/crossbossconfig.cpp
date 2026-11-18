#include "crossbossconfig.hpp"
#include "servercommon/configcommon.h"
#include <set>

CrossBossConfig::CrossBossConfig() : m_cross_boss_scene_count(0)
{

}

CrossBossConfig::~CrossBossConfig()
{

}

CrossBossConfig & CrossBossConfig::Instance()
{
	static CrossBossConfig _instance;
	return _instance;
}

bool CrossBossConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load CrossBossConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// 其他配置
		TiXmlElement *OtherElement = RootElement->FirstChildElement("other");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		iRet = this->InitOtherCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 采集物出生点配置
		TiXmlElement *ReliveElement = RootElement->FirstChildElement("gather_point");
		if (NULL == ReliveElement)
		{
			*err = path + ": xml node error in [config->gather_point]";
			return false;
		}

		iRet = this->InitGatherPointCfg(ReliveElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitGatherPointCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 伤害奖励积分配置
		TiXmlElement *ReliveElement = RootElement->FirstChildElement("hurt_score");
		if (NULL == ReliveElement)
		{
			*err = path + ": xml node error in [config->hurt_score]";
			return false;
		}

		iRet = this->InitHurtScoreCfg(ReliveElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitHurtScoreCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 怪物刷新点配置
		TiXmlElement *ReliveElement = RootElement->FirstChildElement("monster_refresh_point");
		if (NULL == ReliveElement)
		{
			*err = path + ": xml node error in [config->monster_refresh_point]";
			return false;
		}

		iRet = this->InitMonsterRefreshCfg(ReliveElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterRefreshCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 怪物收益配置
		TiXmlElement *ReliveElement = RootElement->FirstChildElement("monster_reward");
		if (NULL == ReliveElement)
		{
			*err = path + ": xml node error in [config->monster_reward]";
			return false;
		}

		iRet = this->InitKillMonsterRewardCfg(ReliveElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitKillMonsterRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 跨服BOSS配置
		TiXmlElement *CrossBossElement = RootElement->FirstChildElement("crossboss_cfg");
		if (NULL == CrossBossElement)
		{
			*err = path + ": xml node error in [config->crossboss_cfg]";
			return false;
		}

		iRet = this->InitCrossBossCfg(CrossBossElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitCrossBossCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

// 	{
// 		// 跨服BOSS值配置
// 		TiXmlElement *CrossBossElement = RootElement->FirstChildElement("crossboss_val_cfg");
// 		if (NULL == CrossBossElement)
// 		{
// 			*err = path + ": xml node error in [config->crossboss_val_cfg]";
// 			return false;
// 		}
// 
// 		iRet = this->InitCrossBossValCfg(CrossBossElement);
// 		if (iRet)
// 		{
// 			sprintf(errinfo,"%s: InitCrossBossValCfg failed %d", path.c_str(), iRet);
// 			*err = errinfo;
// 			return false;
// 		}
// 	}

	return true;
}

int CrossBossConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int is_open = 0;
	if (!GetSubNodeValue(dataElement, "is_open", is_open))
	{
		return -1;
	}
	m_other_cfg.is_open = (is_open != 0);
	

	if (!GetSubNodeValue(dataElement, "gather_id", m_other_cfg.gather_id) || m_other_cfg.gather_id < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "gather_time_s", m_other_cfg.gather_time_s) || m_other_cfg.gather_time_s <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "gather_default_flush_num", m_other_cfg.gather_default_flush_num) || m_other_cfg.gather_default_flush_num < 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "gather_add_flush_num", m_other_cfg.gather_add_flush_num) || m_other_cfg.gather_add_flush_num < 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "gather_max_flush_num", m_other_cfg.gather_max_flush_num) || m_other_cfg.gather_max_flush_num < 0 || m_other_cfg.gather_max_flush_num > CROSS_BOSS_MAX_GATHER_NUM)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "gather_min_flush_num", m_other_cfg.gather_min_flush_num) || m_other_cfg.gather_min_flush_num > m_other_cfg.gather_max_flush_num)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "gather_score", m_other_cfg.gather_score) || m_other_cfg.gather_score <= 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "gather_day_max_num", m_other_cfg.gather_day_max_num) || m_other_cfg.gather_day_max_num <= 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "relive_xpos", m_other_cfg.player_relive_position.x) || m_other_cfg.player_relive_position.x < 0)
	{
		return -25;
	}

	if (!GetSubNodeValue(dataElement, "relive_ypos", m_other_cfg.player_relive_position.y) || m_other_cfg.player_relive_position.y < 0)
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "kill_boss_score", m_other_cfg.kill_boss_score) || m_other_cfg.kill_boss_score < 0)
	{
		return -27;
	}

	if (!GetSubNodeValue(dataElement, "buy_relive_times_need_gold", m_other_cfg.buy_relive_times_need_gold) || m_other_cfg.buy_relive_times_need_gold <= 0)
	{
		return -28;
	}

	if (!GetSubNodeValue(dataElement, "relive_time", m_other_cfg.relive_time) || m_other_cfg.relive_time <= 0)
	{
		return -29;
	}
// 	if (!GetSubNodeValue(dataElement, "base_boss_val", m_other_cfg.base_boss_val) || m_other_cfg.base_boss_val <= 0)
// 	{
// 		return -30;
// 	}

	return 0;
}

int CrossBossConfig::InitGatherPointCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_gather_point_list.clear();
	std::set<long long> union_check_set;

	while (NULL != dataElement)
	{
		Posi pos;
		if (!GetSubNodeValue(dataElement, "xpos", pos.x) || pos.x <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "ypos", pos.y) || pos.y <= 0)
		{
			return -2;
		}

		long long key = ConvertParamToLongLong(pos.x, pos.y);
		if (union_check_set.find(key) != union_check_set.end()) // 重复的点
		{
			return -3;
		}

		union_check_set.insert(key);
		m_gather_point_list.push_back(pos);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossBossConfig::InitHurtScoreCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int pre_rank = 0;

	m_hurt_score_list.clear();

	while (NULL != dataElement)
	{
		int rank = 0;

		if (!GetSubNodeValue(dataElement, "rank", rank) || rank != pre_rank + 1)
		{
			return -1;
		}
		pre_rank = rank;

		int score = 0;
		if (!GetSubNodeValue(dataElement, "score", score) || score < 0)
		{
			return -2;
		}

		m_hurt_score_list.push_back(score);

		dataElement = dataElement->NextSiblingElement();
	}

	if ((int)m_hurt_score_list.size() > CROSS_BOSS_MAX_RANK_NUM)
	{
		return -1000;
	}

	return 0;
}

int CrossBossConfig::InitMonsterRefreshCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	std::set<long long> union_check_set;
	m_monster_refresh_list.clear();

	while (NULL != dataElement)
	{

		CrossBossMonsterReflushCfg monster_cfg;

		if (!GetSubNodeValue(dataElement, "monster_type", monster_cfg.monster_type) || monster_cfg.monster_type < MONSTER_NORMAL || monster_cfg.monster_type >= MONSTER_MAX )
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", monster_cfg.posi.x) || monster_cfg.posi.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", monster_cfg.posi.y) || monster_cfg.posi.y <= 0)
		{
			return -4;
		}

		long long key = ConvertParamToLongLong(monster_cfg.posi.x, monster_cfg.posi.y);
		if (union_check_set.find(key) != union_check_set.end()) // 重复的点
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "monster_id", monster_cfg.monster_id) || monster_cfg.monster_id <= 0)
		{
			return -6;
		}

		m_monster_refresh_list.push_back(monster_cfg);
		dataElement = dataElement->NextSiblingElement();
	}

	if ((int)m_monster_refresh_list.size() > CROSS_BOSS_MAX_MONSTER_NUM)
	{
		return -10;
	}

	return 0;
}

int CrossBossConfig::InitKillMonsterRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int monster_type = -1;
		
		if (!GetSubNodeValue(dataElement, "monster_type", monster_type) || monster_type < MONSTER_NORMAL || monster_type >= MONSTER_MAX )
		{
			return -1;
		}

		CrossBossKillMonsterRewardCfg &monster_reward_cfg = m_kill_monster_reward_list[monster_type];
		monster_reward_cfg.monster_type = monster_type;

		if (monster_reward_cfg.reward_range_count >= CROSS_BOSS_KILL_MONSTER_REWARD_COUNT)
		{
			return -2;
		}

		CrossBossKillMonsterRewardCfg::RewardCfg &reward_cfg = monster_reward_cfg.reward_range_list[monster_reward_cfg.reward_range_count];
		if (!GetSubNodeValue(dataElement, "star_range", reward_cfg.star_range))
		{
			if (monster_reward_cfg.reward_range_count > 0)
			{
				if (reward_cfg.star_range != monster_reward_cfg.reward_range_list[monster_reward_cfg.reward_range_count - 1].end_range + 1)
				{
					return -3;
				}
			}
			else if (1 != reward_cfg.star_range)
			{
				return -4;
			}
		}

		if (!GetSubNodeValue(dataElement, "end_range", reward_cfg.end_range))
		{
			return -5;
		}

		if (0 == reward_cfg.end_range)
		{
			reward_cfg.end_range = INT_MAX;
		}

		if (reward_cfg.end_range < reward_cfg.star_range)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "reward_honor", reward_cfg.reward_honor) || reward_cfg.reward_honor <= 0)
		{
			return -7;
		}

		++ monster_reward_cfg.reward_range_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossBossConfig::InitCrossBossCfg(TiXmlElement *RootElement)
{
	m_cross_boss_scene_count = 0;
	int cross_boss_count = 0;
	int scene_level = 0;
	int last_scene_level = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "scene_level", scene_level) || scene_level <= 0)
		{
			return -2;
		}

		if (scene_level != last_scene_level)
		{
			last_scene_level = scene_level;
			++ m_cross_boss_scene_count;
			cross_boss_count = 1;
		}

		if (m_cross_boss_scene_count >= CROSS_BOSS_SCENE_MAX)
		{
			return -1;
		}

		CrossBossSceneCfg &crossboss_scenecfg = m_cross_boss_scenecfg_list[m_cross_boss_scene_count - 1];
		crossboss_scenecfg.scene_level = scene_level;
		crossboss_scenecfg.cross_boss_count = cross_boss_count ++;
		int boss_index = crossboss_scenecfg.cross_boss_count - 1;

		if (cross_boss_count >= MAX_CROSS_BOSS_PER_SCENE)
		{
			return -100;
		}

		if (boss_index < 0 || boss_index >= MAX_CROSS_BOSS_PER_SCENE)
		{
			return -160;
		}
		CrossBossFlushCfg &flush_cfg = crossboss_scenecfg.flush_list[boss_index];

		if (!GetSubNodeValue(dataElement, "min_lv", crossboss_scenecfg.min_lv) || crossboss_scenecfg.min_lv < 0)
		{
			return -10;
		}
		if (!GetSubNodeValue(dataElement, "max_lv", crossboss_scenecfg.max_lv) || crossboss_scenecfg.max_lv <= 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "need_item_id", crossboss_scenecfg.need_item_id) || crossboss_scenecfg.need_item_id <= 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "need_item_num", crossboss_scenecfg.need_item_num) || crossboss_scenecfg.need_item_num < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", crossboss_scenecfg.scene_id) || crossboss_scenecfg.scene_id <= 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "entry_x", crossboss_scenecfg.enter_pos.x) || crossboss_scenecfg.enter_pos.x <= 0)
		{
			return -15;
		}
		if (!GetSubNodeValue(dataElement, "entry_y", crossboss_scenecfg.enter_pos.y) || crossboss_scenecfg.enter_pos.y <= 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement, "boss_id", flush_cfg.boss_id) || flush_cfg.boss_id <= 0)
		{
			return -21;
		}

		if (!GetSubNodeValue(dataElement, "flush_interval", flush_cfg.flush_interval) || flush_cfg.flush_interval <= 0)
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "flush_pos_x", flush_cfg.flush_pos.x) || flush_cfg.flush_pos.x <= 0)
		{
			return -23;
		}

		if (!GetSubNodeValue(dataElement, "flush_pos_y", flush_cfg.flush_pos.y) || flush_cfg.flush_pos.y <= 0)
		{
			return -24;
		}

		if (!GetSubNodeValue(dataElement, "drop_id", flush_cfg.drop_id) || flush_cfg.drop_id <= 0)
		{
			return -26;
		}

		
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const CrossBossSceneCfg *CrossBossConfig::GetCrossBossSceneCfg(int scene_level, int zhuansheng_level)
{
	for (int i = 0; i < CROSS_BOSS_SCENE_MAX; i++)
	{
		if (m_cross_boss_scenecfg_list[i].scene_level == scene_level &&
			zhuansheng_level >= m_cross_boss_scenecfg_list[i].min_lv && zhuansheng_level <= m_cross_boss_scenecfg_list[i].max_lv)
		{
			return &m_cross_boss_scenecfg_list[i];
		}
	}

	return NULL;
}

const CrossBossSceneCfg *CrossBossConfig::GetCrossBossSceneCfg(int scene_level)
{
	for (int i = 0; i < CROSS_BOSS_SCENE_MAX; i++)
	{
		if (m_cross_boss_scenecfg_list[i].scene_level == scene_level)
		{
			return &m_cross_boss_scenecfg_list[i];
		}
	}

	return NULL;
}

int CrossBossConfig::GetSceneIdList(int scene_id_list[CROSS_BOSS_SCENE_MAX])
{
	int count = 0;

	for (int i = 0; i < CROSS_BOSS_SCENE_MAX; i++)
	{
		if (m_cross_boss_scenecfg_list[i].scene_id > 0)
		{
			scene_id_list[count ++] = m_cross_boss_scenecfg_list[i].scene_id;
		}
	}

	return count;
}

const CrossBossFlushCfg * CrossBossConfig::GetCrossBossFlushCfg(int scene_id, int index)
{
	if (index < 0 || index >= MAX_CROSS_BOSS_PER_SCENE)
	{
		return NULL;
	}

	for (int i = 0; i < m_cross_boss_scene_count && i < CROSS_BOSS_SCENE_MAX; i++)
	{
		if (m_cross_boss_scenecfg_list[i].scene_id == scene_id)
		{
			return &m_cross_boss_scenecfg_list[i].flush_list[index];
		}
	}

	return NULL;
}

int CrossBossConfig::GetCrossBossCount(int scene_id)
{
	for (int i = 0; i < m_cross_boss_scene_count && i < CROSS_BOSS_SCENE_MAX; i++)
	{
		if (m_cross_boss_scenecfg_list[i].scene_id == scene_id)
		{
			return m_cross_boss_scenecfg_list[i].cross_boss_count;
		}
	}

	return 0;
}

// int CrossBossConfig::GetConsumeBossVal(int scene_id, unsigned short monster_id)
// {
// 	for (int i = 0; i < m_cross_boss_scene_count && i < CROSS_BOSS_SCENE_MAX; i++)
// 	{
// 		if (m_cross_boss_scenecfg_list[i].scene_id == scene_id)
// 		{
// 			for (int j = 0; j < m_cross_boss_scenecfg_list[i].cross_boss_count && j < MAX_CROSS_BOSS_PER_SCENE; j++)
// 			{
// 				if (m_cross_boss_scenecfg_list[i].flush_list[j].boss_id == monster_id)
// 				{
// 					return m_cross_boss_scenecfg_list[i].flush_list[j].consume_bossval;
// 				}
// 			}
// 		}
// 	}
// 	
// 	return 0;
// }

int CrossBossConfig::GetScoreWithRank(int rank)
{
	int max_rank = static_cast<int>(m_hurt_score_list.size());

	if (rank <= 0 || rank > max_rank)
	{
		return 0;
	}

	return m_hurt_score_list[rank - 1];
}

int CrossBossConfig::GetKillMonsterRewardHonor(int monster_type, int kill_num)
{
	if (monster_type < MONSTER_NORMAL || monster_type >= MONSTER_MAX || kill_num <= 0)
	{
		return 0;
	}

	CrossBossKillMonsterRewardCfg &monster_reward_cfg = m_kill_monster_reward_list[monster_type];
	for (int i = 0; i < monster_reward_cfg.reward_range_count && i < CROSS_BOSS_KILL_MONSTER_REWARD_COUNT; ++ i)
	{
		if (kill_num >= monster_reward_cfg.reward_range_list[i].star_range && kill_num <= monster_reward_cfg.reward_range_list[i].end_range)
		{
			return monster_reward_cfg.reward_range_list[i].reward_honor;
		}
	}

	return 0;
}

int CrossBossConfig::GetKillMonsterTypeById(unsigned short monster_id)
{
	for (std::vector<CrossBossMonsterReflushCfg>::iterator it = m_monster_refresh_list.begin(); it != m_monster_refresh_list.end(); ++ it)
	{
		if (it->monster_id == monster_id)
		{
			return it->monster_type;
		}
	}

	return -1;
}
