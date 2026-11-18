#include "crossxiuluotowercommonconfig.hpp"
#include "servercommon/configcommon.h"

CrossXiuluoTowerCommonConfig::CrossXiuluoTowerCommonConfig()
	: m_layer_reward_cfg_count(0), m_rank_reward_cfg_count(0), m_kill_boss_reward_item_id(0), m_kill_role_reward_honor(0),
	m_kill_role_score(0), m_kill_monster_score(0), m_pass_layer_score(0), m_boss_refresh_time(0), m_boss_refresh_notice_time(0),
	m_dur_dead_buff_count(0), m_dur_kill_buff_count(0), m_server_title_drop_total_weight(0), m_server_mount_drop_total_weight(0), m_server_glodbox_drop_total_weight(0)
{

}

CrossXiuluoTowerCommonConfig::~CrossXiuluoTowerCommonConfig()
{

}

CrossXiuluoTowerCommonConfig & CrossXiuluoTowerCommonConfig::Instance()
{
	static CrossXiuluoTowerCommonConfig cxtcc;
	return cxtcc;
}

bool CrossXiuluoTowerCommonConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad CrossXiuluoTowerCommonConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *ActivityTimeCfgElement = RootElement->FirstChildElement("activity_time_cfg");
		if (NULL == ActivityTimeCfgElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg]";
			return false;
		}

		if (!GetSubNodeValue(ActivityTimeCfgElement, "is_open", m_activity_time_cfg.is_open))
		{
			*err = path + ": xml node error in [config->activity_time_cfg->is_open]";
			return false;
		}

		TiXmlElement *OpenDayListElement = ActivityTimeCfgElement->FirstChildElement("open_day_list");
		if (NULL == OpenDayListElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->open_day_list]";
			return false;
		}

		TiXmlElement *OpenDayElement = OpenDayListElement->FirstChildElement("open_day");
		if (NULL == OpenDayElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
			return false;
		}

		while (NULL != OpenDayElement)
		{
			int open_day = 0;
			if (!GetNodeValue(OpenDayElement, open_day) || open_day <= 0 || open_day > CROSS_ACTIVITY_XIULUO_TOWER_MAX_WEEK_DAYS)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
				return false;
			}

			open_day = open_day % CROSS_ACTIVITY_XIULUO_TOWER_MAX_WEEK_DAYS;
			if (open_day < 0 || open_day >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_WEEK_DAYS)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
				return false;
			}

			m_activity_time_cfg.open_day_list[open_day] = true;

			OpenDayElement = OpenDayElement->NextSiblingElement();
		}

		if (!GetSubNodeValue(ActivityTimeCfgElement, "is_open", m_activity_time_cfg.is_open))
		{
			*err = path + ": xml node error in [config->activity_time_cfg->is_open]";
			return false;
		}

		TiXmlElement *IntervalElement = ActivityTimeCfgElement->FirstChildElement("time_interval");
		if (NULL == IntervalElement)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval]";
			return false;
		}

		int hour = 0, minute = 0, second = 0, standby_dur_s = 0, open_dur_s = 0;
		if (!GetSubNodeValue(IntervalElement, "hour", hour) || hour < 0 || hour >= 24)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->hour]";
			return false;
		}
		if (!GetSubNodeValue(IntervalElement, "minute", minute) || minute < 0 || minute >= 60)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->minute]";
			return false;
		}
		if (!GetSubNodeValue(IntervalElement, "second", second) || second < 0 || second >= 60)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->second]";
			return false;
		}
		if (!GetSubNodeValue(IntervalElement, "standby_dur_s", standby_dur_s) || standby_dur_s <= 0)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->standby_dur_s]";
			return false;
		}
		if (!GetSubNodeValue(IntervalElement, "open_dur_s", open_dur_s) || open_dur_s <= 0)
		{
			*err = path + ": xml node error in [config->activity_time_cfg->time_interval->open_dur_s]";
			return false;
		}

		m_activity_time_cfg.open_day_second = hour * 3600 + minute * 60 + second;
		m_activity_time_cfg.standby_dur_s = standby_dur_s;
		m_activity_time_cfg.open_dur_s = open_dur_s;
	}

	{
		TiXmlElement *LayerListElement = RootElement->FirstChildElement("layer_list");
		if (NULL == LayerListElement)
		{
			*err = path + ": xml node error in [config->layer_list]";
			return false;
		}

		TiXmlElement *LayerElement = LayerListElement->FirstChildElement("layer_cfg");
		if (NULL == LayerElement)
		{
			*err = path + ": xml node error in [config->layer_list->layer_cfg]";
			return false;
		}

		int layer_count = 0;
		while (NULL != LayerElement)
		{
			if (layer_count >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER)
			{
				*err = path + ": xml node error in [config->layer_list->layer_cfg] more than limit";
				return false;
			}

			if (!GetSubNodeValue(LayerElement, "scene_id", m_layer_list[layer_count].scene_id) || m_layer_list[layer_count].scene_id <= 0)
			{
				*err = path + ": xml node error in [config->layer_list->layer_cfg->scene_id]";
				return false;
			}

			if (!GetSubNodeValue(LayerElement, "up_layer_need_kills", m_layer_list[layer_count].up_layer_need_kills) || m_layer_list[layer_count].up_layer_need_kills <= 0)
			{
				*err = path + ": xml node error in [config->layer_list->layer_cfg->up_layer_need_kills]";
				return false;
			}

			TiXmlElement *RealivePointListElement = LayerElement->FirstChildElement("realive_point_list");
			if (NULL == RealivePointListElement)
			{
				*err = path + ": xml node error in [config->layer_list->layer_cfg->realive_point_list]";
				return false;
			}

			TiXmlElement *RealivePointElement = RealivePointListElement->FirstChildElement("realive_point");
			if (NULL == RealivePointElement)
			{
				*err = path + ": xml node error in [config->layer_list->layer_cfg->realive_point_list->realive_point]";
				return false;
			}

			int point_count = 0;
			while (NULL != RealivePointElement)
			{
				if (point_count >= CROSS_ACTIVITY_XIULUO_TOWER_REALIVE_POINT_MAX)
				{
					*err = path + ": xml node error in [config->layer_list->layer_cfg->realive_point_list->realive_point] more than limit";
					return false;
				}

				if (!GetSubNodeValue(RealivePointElement, "realive_pos_x", m_layer_list[layer_count].realive_point_list[point_count].x) || m_layer_list[layer_count].realive_point_list[point_count].x <= 0)
				{
					*err = path + ": xml node error in [config->layer_list->layer_cfg->realive_pos_x]";
					return false;
				}

				if (!GetSubNodeValue(RealivePointElement, "realive_pos_y", m_layer_list[layer_count].realive_point_list[point_count].y) || m_layer_list[layer_count].realive_point_list[point_count].y <= 0)
				{
					*err = path + ": xml node error in [config->layer_list->layer_cfg->realive_pos_y]";
					return false;
				}

				++point_count;
				RealivePointElement = RealivePointElement->NextSiblingElement();
			}

			m_layer_list[layer_count].realive_point_count = point_count;

			++layer_count;
			LayerElement = LayerElement->NextSiblingElement();
		}
	}

	{
		TiXmlElement *RewardListElement = RootElement->FirstChildElement("layer_reward_list");
		if (NULL == RewardListElement)
		{
			*err = path + ": xml node error in [config->layer_reward_list]";
			return false;
		}

		TiXmlElement *RewardElement = RewardListElement->FirstChildElement("reward");
		if (NULL == RewardElement)
		{
			*err = path + ": xml node error in [config->layer_reward_list->reward]";
			return false;
		}

		int reward_count = 0;
		while (NULL != RewardElement)
		{
			if (reward_count >= CROSS_ACTIVITY_XIULUO_TOWER_REWARD_CFG_MAX)
			{
				*err = path + ": xml node error in [config->layer_reward_list->reward] more than limit";
				return false;
			}

			if (!GetSubNodeValue(RewardElement, "reward_layer", m_layer_reward_cfg_list[reward_count].reward_layer) || m_layer_reward_cfg_list[reward_count].reward_layer <= 0 || m_layer_reward_cfg_list[reward_count].reward_layer > CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER)
			{
				*err = path + ": xml node error in [config->layer_reward_list->reward->reward_layer]";
				return false;
			}

			if (!GetSubNodeValue(RewardElement, "reward_cross_honor", m_layer_reward_cfg_list[reward_count].reward_cross_honor) || m_layer_reward_cfg_list[reward_count].reward_cross_honor <= 0)
			{
				*err = path + ": xml node error in [config->layer_reward_list->reward->reward_cross_honor]";
				return false;
			}

			TiXmlElement *RewardItemElement = RewardElement->FirstChildElement("reward_item");
			if (NULL == RewardItemElement)
			{
				*err = path + ": xml node error in [config->layer_reward_list->reward->reward_item_list->reward_item]";
				return false;
			}

			if (!m_layer_reward_cfg_list[reward_count].reward_item.ReadConfigNoCheck(RewardItemElement))
			{
				*err = path + ": xml node error in [config->layer_reward_list->reward->reward_item_list->reward_item]";
				return false;
			}

			++reward_count;
			RewardElement = RewardElement->NextSiblingElement();
		}
		m_layer_reward_cfg_count = reward_count;
	}

	{
		TiXmlElement *RewardListElement = RootElement->FirstChildElement("rank_reward_list");
		if (NULL == RewardListElement)
		{
			*err = path + ": xml node error in [config->rank_reward_list]";
			return false;
		}

		TiXmlElement *RewardElement = RewardListElement->FirstChildElement("reward");
		if (NULL == RewardElement)
		{
			*err = path + ": xml node error in [config->rank_reward_list->reward]";
			return false;
		}

		int rank_reward_count = 0;
		while (NULL != RewardElement)
		{
			if (rank_reward_count >= CROSS_ACTIVITY_XIULUO_TOWER_RANK_REWARD_CFG_MAX)
			{
				*err = path + ": xml node error in [config->rank_reward_list->reward] more than limit";
				return false;
			}

			if (!GetSubNodeValue(RewardElement, "min_pos", m_rank_reward_cfg_list[rank_reward_count].min_pos) || m_rank_reward_cfg_list[rank_reward_count].min_pos <= 0)
			{
				*err = path + ": xml node error in [config->rank_reward_list->reward->min_pos]";
				return false;
			}

			if (rank_reward_count > 0)
			{
				if (m_rank_reward_cfg_list[rank_reward_count].min_pos <= m_rank_reward_cfg_list[rank_reward_count - 1].max_pos)
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->min_pos]";
					return false;
				}
			}

			if (!GetSubNodeValue(RewardElement, "max_pos", m_rank_reward_cfg_list[rank_reward_count].max_pos) || m_rank_reward_cfg_list[rank_reward_count].max_pos < m_rank_reward_cfg_list[rank_reward_count].min_pos)
			{
				*err = path + ": xml node error in [config->rank_reward_list->reward->max_pos]";
				return false;
			}

			TiXmlElement *LevelRewardElement = RewardElement->FirstChildElement("level_reward");
			if (NULL == LevelRewardElement)
			{
				*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward]";
				return false;
			}

			int level_reward_count = 0;
			while (NULL != LevelRewardElement)
			{
				if (level_reward_count >= CROSS_ACTIVITY_XIULUO_TOWER_RANK_REWARD_LEVEL_CFG_MAX)
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward] more than limit";
					return false;
				}

				if (!GetSubNodeValue(LevelRewardElement, "min_level", m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].min_level) || m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].min_level <= 0)
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward->min_level]";
					return false;
				}

				if (level_reward_count > 0)
				{
					if (m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].min_level <= m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count - 1].max_level)
					{
						*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward->min_level]";
						return false;
					}
				}

				if (!GetSubNodeValue(LevelRewardElement, "max_level", m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].max_level) || m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].max_level < m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].min_level)
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward->max_level]";
					return false;
				}

				if (!GetSubNodeValue(LevelRewardElement, "reward_honor", m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].reward_honor) || m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].reward_honor <= 0)
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward->reward_honor]";
					return false;
				}

				TiXmlElement *RewardItemElement = LevelRewardElement->FirstChildElement("reward_item");
				if (NULL == RewardItemElement)
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward->reward_item]";
					return false;
				}

				if (!m_rank_reward_cfg_list[rank_reward_count].level_reward_list[level_reward_count].reward_item.ReadConfigNoCheck(RewardItemElement))
				{
					*err = path + ": xml node error in [config->rank_reward_list->reward->level_reward->reward_item]";
					return false;
				}

				++level_reward_count;
				LevelRewardElement = LevelRewardElement->NextSiblingElement();
			}

			m_rank_reward_cfg_list[rank_reward_count].level_reward_count = level_reward_count;
			++rank_reward_count;
			RewardElement = RewardElement->NextSiblingElement();
		}
		m_rank_reward_cfg_count = rank_reward_count;
	}

	{
		if (!GetSubNodeValue(RootElement, "kill_boss_reward_item_id", m_kill_boss_reward_item_id) || m_kill_boss_reward_item_id <= 0)
		{
			*err = path + ": xml node error in [config->kill_boss_reward_item_id]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "kill_role_reward_honor", m_kill_role_reward_honor) || m_kill_role_reward_honor <= 0)
		{
			*err = path + ": xml node error in [config->kill_role_reward_honor]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "kill_role_score", m_kill_role_score) || m_kill_role_score <= 0)
		{
			*err = path + ": xml node error in [config->kill_role_score]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "kill_monster_score", m_kill_monster_score) || m_kill_monster_score <= 0)
		{
			*err = path + ": xml node error in [config->kill_monster_score]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "pass_layer_score", m_pass_layer_score) || m_pass_layer_score <= 0)
		{
			*err = path + ": xml node error in [config->pass_layer_score]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "boss_refresh_time", m_boss_refresh_time) || m_boss_refresh_time <= 0)
		{
			*err = path + ": xml node error in [config->boss_refresh_time]";
			return false;
		}

		if (!GetSubNodeValue(RootElement, "boss_refresh_notice_time", m_boss_refresh_notice_time) || m_boss_refresh_notice_time <= 0)
		{
			*err = path + ": xml node error in [config->boss_refresh_notice_time]";
			return false;
		}
	}

	{
		TiXmlElement *DurKillBuffListElement = RootElement->FirstChildElement("dur_kill_buff_list");
		if (NULL == DurKillBuffListElement)
		{
			*err = path + ": xml node error in [config->dur_kill_buff_list]";
			return false;
		}

		TiXmlElement *DataElement = DurKillBuffListElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->dur_kill_buff_list->data]";
			return false;
		}

		m_dur_kill_buff_count = 0;
		while (NULL != DataElement)
		{
			if (m_dur_kill_buff_count >= CROSS_ACTIVITY_XIULUO_TOWER_DUR_KILL_BUFF_MAX)
			{
				*err = path + ": xml node error in [config->dur_kill_buff_list->data] more than limit";
				return false;
			}

			CrossXiuluoTowerDurKillBuff &cfg = m_dur_kill_buff_list[m_dur_kill_buff_count];

			if (!GetSubNodeValue(DataElement, "dur_kill_count", cfg.dur_kill_count) || cfg.dur_kill_count <= 0)
			{
				*err = path + ": xml node error in [config->dur_kill_buff_list->data->dur_kill_count]";
				return false;
			}

			if (m_dur_kill_buff_count > 0 && m_dur_kill_buff_list[m_dur_kill_buff_count - 1].dur_kill_count >= cfg.dur_kill_count)
			{
				*err = path + ": xml node error in [config->dur_kill_buff_list->data->dur_kill_count]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "add_max_hp_per", cfg.add_max_hp_per) || cfg.add_max_hp_per <= 0)
			{
				*err = path + ": xml node error in [config->dur_kill_buff_list->data->add_max_hp_per]";
				return false;
			}


			if (!GetSubNodeValue(DataElement, "add_gongji_per", cfg.add_gongji_per) || cfg.add_gongji_per <= 0)
			{
				*err = path + ": xml node error in [config->dur_kill_buff_list->data->add_gongji_per]";
				return false;
			}


			++m_dur_kill_buff_count;
			DataElement = DataElement->NextSiblingElement();
		}
	}

	{
		TiXmlElement *DurDeadBuffListElement = RootElement->FirstChildElement("dur_dead_buff_list");
		if (NULL == DurDeadBuffListElement)
		{
			*err = path + ": xml node error in [config->dur_dead_buff_list]";
			return false;
		}

		TiXmlElement *DataElement = DurDeadBuffListElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->dur_dead_buff_list->data]";
			return false;
		}

		m_dur_dead_buff_count = 0;
		while (NULL != DataElement)
		{
			if (m_dur_dead_buff_count >= CROSS_ACTIVITY_XIULUO_TOWER_DUR_DEAD_BUFF_MAX)
			{
				*err = path + ": xml node error in [config->dur_dead_buff_list->data] more than limit";
				return false;
			}

			CrossXiuluoTowerDurDeadBuff &cfg = m_dur_dead_buff_list[m_dur_dead_buff_count];

			if (!GetSubNodeValue(DataElement, "dur_dead_count", cfg.dur_dead_count) || cfg.dur_dead_count <= 0)
			{
				*err = path + ": xml node error in [config->dur_dead_buff_list->data->dur_dead_count]";
				return false;
			}

			if (m_dur_dead_buff_count > 0 && m_dur_dead_buff_list[m_dur_dead_buff_count - 1].dur_dead_count >= cfg.dur_dead_count)
			{
				*err = path + ": xml node error in [config->dur_dead_buff_list->data->dur_dead_count]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "add_max_hp_per", cfg.add_max_hp_per) || cfg.add_max_hp_per <= 0)
			{
				*err = path + ": xml node error in [config->dur_dead_buff_list->data->add_max_hp_per]";
				return false;
			}


			if (!GetSubNodeValue(DataElement, "add_gongji_per", cfg.add_gongji_per) || cfg.add_gongji_per <= 0)
			{
				*err = path + ": xml node error in [config->dur_dead_buff_list->data->add_gongji_per]";
				return false;
			}


			++m_dur_dead_buff_count;
			DataElement = DataElement->NextSiblingElement();
		}
	}

	{
		TiXmlElement *buff_reward_element = RootElement->FirstChildElement("buff_reward");
		if (NULL == buff_reward_element)
		{
			*err = path + ": xml node error in [config->buff_reward] is NULL";
			return false;
		}

		if (!m_reward_cfg.buff_item.ReadConfigNoCheck(buff_reward_element))
		{
			*err = path + ": xml node error in [config->buff_reward]";
			return false;
		}
	}

	{
		TiXmlElement *first_reward_element = RootElement->FirstChildElement("first_reward");
		if (NULL == first_reward_element)
		{
			*err = path + ": xml node error in [config->first_reward] is NULL";
			return false;
		}

		TiXmlElement *data_element = first_reward_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml node error in [config->first_reward->data]";
			return false;
		}

		while (NULL != data_element)
		{
			int layer = 0;
			if (!GetSubNodeValue(data_element, "layer", layer) || layer < 0 || CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER <= layer)
			{
				*err = path + ": xml node error in [config->first_reward->data->layer]";
				return false;
			}

			CrossXiuluoTowerFirstRewardCfg *first_cfg = &m_reward_cfg.first_reward[layer];
			if (!GetSubNodeValue(data_element, "honour", first_cfg->honour) || first_cfg->honour < 0)
			{
				*err = path + ": xml node error in [config->first_reward->data->honour]";
				return false;
			}

			TiXmlElement *reward_element = data_element->FirstChildElement("reward_item");
			if (NULL != reward_element)
			{
				if (!first_cfg->item.ReadConfigNoCheck(reward_element))
				{
					*err = path + ": xml node error in [config->first_reward->data->reward_item]";
					return false;
				}
			}

			data_element = data_element->NextSiblingElement();
		}
	}

	{
		TiXmlElement *boss_cfg_element = RootElement->FirstChildElement("boss_cfg");
		if (NULL == boss_cfg_element)
		{
			*err = path + ": xml node error in [config->boss_cfg] is NULL";
			return false;
		}

		CrossXiuluoTowerBossCfg *boss_cfg = &m_reward_cfg.boss_cfg;
		if (!GetSubNodeValue(boss_cfg_element, "boss_id", boss_cfg->monster_id) || boss_cfg->monster_id <= 0)
		{
			*err = path + ": xml node error in [config->boss_cfg->boss_id]";
			return false;
		}

		if (!GetSubNodeValue(boss_cfg_element, "boss_num", boss_cfg->monster_num) || boss_cfg->monster_num <= 0)
		{
			*err = path + ": xml node error in [config->boss_cfg->boss_num]";
			return false;
		}

		if (!GetSubNodeValue(boss_cfg_element, "pos_x", boss_cfg->pos.x) || boss_cfg->pos.x < 0)
		{
			*err = path + ": xml node error in [config->boss_cfg->pos_x]";
			return false;
		}

		if (!GetSubNodeValue(boss_cfg_element, "pos_y", boss_cfg->pos.y) || boss_cfg->pos.y < 0)
		{
			*err = path + ": xml node error in [config->boss_cfg->pos_y]";
			return false;
		}
	}

	{
		TiXmlElement *score_reward_element = RootElement->FirstChildElement("score_reward");
		if (NULL == score_reward_element)
		{
			*err = path + ": xml node error in [config->score_reward] is NULL";
			return false;
		}

		TiXmlElement *data_element = score_reward_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml node error in [config->score_reward->data]";
			return false;
		}

		int last_score = 0;
		int index = 0;
		while (NULL != data_element)
		{
			if (index < 0 || index >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_SCORE_REWARD)
			{
				*err = path + ": xml node error in [config->score_reward->data] too max";
				return false;
			}

			CrossXiuluoTowerScoreRewardCfg *cfg = &m_reward_cfg.score_reward[index];
			if (!GetSubNodeValue(data_element, "score", cfg->score) || cfg->score <= last_score)
			{
				*err = path + ": xml node error in [config->score_reward->data->score]";
				return false;
			}

			if (!GetSubNodeValue(data_element, "reward_honor", cfg->reward_honor) || cfg->reward_honor <= 0)
			{
				*err = path + ": xml node error in [config->score_reward->data->reward_honor]";
				return false;
			}

			cfg->item_count = 0;

			TiXmlElement *reward_element = data_element->FirstChildElement("reward_item");
			while (NULL != reward_element)
			{
				if (cfg->item_count < 0 || cfg->item_count >= MAX_ATTACHMENT_ITEM_NUM)
				{
					*err = path + ": xml node error in [config->score_reward->data->reward_item] too max";
					return false;
				}

				if (!cfg->item_list[cfg->item_count].ReadConfigNoCheck(reward_element))
				{
					*err = path + ": xml node error in [config->first_reward->data->reward_item]";
					return false;
				}

				cfg->item_count++;
				reward_element = reward_element->NextSiblingElement("reward_item");
			}

			index++;
			data_element = data_element->NextSiblingElement();
		}
	}

	{
		TiXmlElement *gather_reward_element = RootElement->FirstChildElement("gather_reward");
		if (NULL == gather_reward_element)
		{
			*err = path + ": xml node error in [config->gather_reward] is NULL";
			return false;
		}

		TiXmlElement *data_element = gather_reward_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml node error in [config->gather_reward->data]";
			return false;
		}

		while (NULL != data_element)
		{
			int gather_id = 0;
			if (!GetSubNodeValue(data_element, "gather_id", gather_id) || gather_id <= 0)
			{
				*err = path + ": xml node error in [config->gather_reward->data->gather_id]";
				return false;
			}

			CrossXiuluoTowerGatherRewardCfg &cfg = m_reward_cfg.gather_reward_map[gather_id];
			if (0 != cfg.gather_id)
			{
				*err = path + ": xml node error in [config->gather_reward->data->gather_id] exist";
				return false;
			}

			int is_golden = 0;
			cfg.is_golden = false;
			if (!GetSubNodeValue(data_element, "is_golden", is_golden) || is_golden < 0)
			{
				*err = path + ": xml node error in [config->gather_reward->data->gather_id]";
				return false;
			}

			if (0 < is_golden)
			{
				cfg.is_golden = true;
			}

			if (!GetSubNodeValue(data_element, "item_id", cfg.reward_item.item_id))
			{
				return false;
			}

			if (!GetSubNodeValue(data_element, "is_bind", cfg.reward_item.is_bind))
			{
				return false;
			}

			if (!GetSubNodeValue(data_element, "num", cfg.reward_item.num) || cfg.reward_item.num <= 0)
			{
				return false;
			}

			data_element = data_element->NextSiblingElement();
		}
	}


	{
		TiXmlElement *gather_reward_element = RootElement->FirstChildElement("drop_weight");
		if (NULL == gather_reward_element)
		{
			*err = path + ": xml node error in [config->drop_weight] is NULL";
			return false;
		}

		TiXmlElement *data_element = gather_reward_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml node error in [config->drop_weight->data]";
			return false;
		}

		while (NULL != data_element)
		{
			int layer_id = 0;
			if (!GetSubNodeValue(data_element, "layer_id", layer_id) || layer_id < 0 || CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER <= layer_id)
			{
				*err = path + ": xml node error in [config->drop_weight->data->layer_id]";
				return false;
			}

			int drop_weight = 0;
			if (!GetSubNodeValue(data_element, "drop_weight", drop_weight) || drop_weight < 0 || drop_weight > 100)
			{
				*err = path + ": xml node error in [config->drop_weight->data->drop_weight]";
				return false;
			}
			m_drop_weight_list[layer_id] = drop_weight;

			data_element = data_element->NextSiblingElement();
		}
	}

	{
		int iRet = 0;
		char error_info[512] = { 0 };

		TiXmlElement *other_element = RootElement->FirstChildElement("other_cfg");
		if (NULL == other_element)
		{
			*err = path + "xml node no [other_cfg] node.\n";
			return false;
		}
		
		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitOtherCfg failed: %d\n", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	// ³ÆºÅµôÂäÏÞÖÆÅäÖÃ
	{
		int iRet = 0;
		char error_info[512] = { 0 };

		TiXmlElement *other_element = RootElement->FirstChildElement("title_drop_limit");
		if (NULL == other_element)
		{
			*err = path + "xml node no [title_drop_limit] node.\n";
			return false;
		}

		iRet = this->InitServerTitleDropLimitCfg(other_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitServerTitleDropLimitCfg failed: %d\n", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	// ×øÆïµôÂäÏÞÖÆÅäÖÃ
	{
		int iRet = 0;
		char error_info[512] = { 0 };

		TiXmlElement *other_element = RootElement->FirstChildElement("mount_drop_limit");
		if (NULL == other_element)
		{
			*err = path + "xml node no [other_cfg] node.\n";
			return false;
		}

		iRet = this->InitServerMountDropLimitCfg(other_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitServerMountDropLimitCfg failed: %d\n", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	// ½ðÏä×ÓµôÂäÏÞÖÆÅäÖÃ
	{
		int iRet = 0;
		char error_info[512] = { 0 };

		TiXmlElement *other_element = RootElement->FirstChildElement("goldbox_drop_limit");
		if (NULL == other_element)
		{
			*err = path + "xml node no [other_cfg] node.\n";
			return false;
		}

		iRet = this->InitServerGoldBoxDropLimitCfg(other_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitServerGoldBoxDropLimitCfg failed: %d\n", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	return true;
}

int CrossXiuluoTowerCommonConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -1000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1001;
	}

	if (!GetSubNodeValue(data_element, "gather_buff_gold", m_other_cfg.gather_buff_gold) || m_other_cfg.gather_buff_gold <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "gather_buff_duration", m_other_cfg.gather_buff_duration) || m_other_cfg.gather_buff_duration <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "title_drop_id", m_other_cfg.title_drop_id) || m_other_cfg.title_drop_id <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "title_drop_rate", m_other_cfg.title_drop_rate) || m_other_cfg.title_drop_rate <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "server_title_drop_total_num_limit", m_other_cfg.server_title_drop_total_num_limit) || m_other_cfg.server_title_drop_total_num_limit <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "mount_drop_id", m_other_cfg.mount_drop_id) || m_other_cfg.mount_drop_id <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "mount_drop_rate", m_other_cfg.mount_drop_rate) || m_other_cfg.mount_drop_rate <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(data_element, "server_mount_drop_total_num_limit", m_other_cfg.server_mount_drop_total_num_limit) || m_other_cfg.server_mount_drop_total_num_limit <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "gold_box_title_item_id", m_other_cfg.gold_box_item_id) || m_other_cfg.gold_box_item_id <= 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(data_element, "gold_box_title_item_rate", m_other_cfg.gold_box_item_rate) || m_other_cfg.gold_box_item_rate <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(data_element, "server_gold_box_total_num_limit", m_other_cfg.server_gold_box_total_num_limit) || m_other_cfg.server_gold_box_total_num_limit <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(data_element, "role_title_drop_daily_num_limit", m_other_cfg.role_title_drop_daily_num_limit) || m_other_cfg.role_title_drop_daily_num_limit <= 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(data_element, "role_mount_drop_daily_num_limit", m_other_cfg.role_mount_drop_daily_num_limit) || m_other_cfg.role_mount_drop_daily_num_limit <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(data_element, "role_gold_box_item_daily_num_limit", m_other_cfg.role_gold_box_item_daily_num_limit) || m_other_cfg.role_gold_box_item_daily_num_limit <= 0)
	{
		return -14;
	}

	return 0;
}

int CrossXiuluoTowerCommonConfig::InitServerTitleDropLimitCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -1000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1001;
	}

	m_server_title_drop_total_weight = 0;

	int i = 0;

	while (NULL != data_element)
	{
		if (i >= CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX)
		{
			return -100;
		}

		CrossXiuluoTowerDropLimitConfig &drop_limit_cfg = m_server_title_drop_limit_cfg_list[i];

		if (!GetSubNodeValue(data_element, "drop_num_limit", drop_limit_cfg.drop_num_limit) || drop_limit_cfg.drop_num_limit <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "weight", drop_limit_cfg.weight) || drop_limit_cfg.weight <= 0)
		{
			return -2;
		}

		m_server_title_drop_total_weight += drop_limit_cfg.weight;
		++i;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossXiuluoTowerCommonConfig::InitServerMountDropLimitCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -1000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1001;
	}

	m_server_title_drop_total_weight = 0;

	int i = 0;

	while (NULL != data_element)
	{
		if (i >= CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX)
		{
			return -100;
		}

		CrossXiuluoTowerDropLimitConfig &drop_limit_cfg = m_server_mount_drop_limit_cfg_list[i];

		if (!GetSubNodeValue(data_element, "drop_num_limit", drop_limit_cfg.drop_num_limit) || drop_limit_cfg.drop_num_limit <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "weight", drop_limit_cfg.weight) || drop_limit_cfg.weight <= 0)
		{
			return -2;
		}

		m_server_mount_drop_total_weight += drop_limit_cfg.weight;
		++i;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossXiuluoTowerCommonConfig::InitServerGoldBoxDropLimitCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -1000;
	}

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1001;
	}

	m_server_title_drop_total_weight = 0;

	int i = 0;

	while (NULL != data_element)
	{
		if (i >= CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX)
		{
			return -100;
		}

		CrossXiuluoTowerDropLimitConfig &drop_limit_cfg = m_server_goldbox_drop_limit_cfg_list[i];

		if (!GetSubNodeValue(data_element, "drop_num_limit", drop_limit_cfg.drop_num_limit) || drop_limit_cfg.drop_num_limit <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "weight", drop_limit_cfg.weight) || drop_limit_cfg.weight <= 0)
		{
			return -2;
		}

		m_server_glodbox_drop_total_weight += drop_limit_cfg.weight;
		++i;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossXiuluoTowerCommonConfig::GetLayerSceneId(int layer, Posi *enter_pos)
{
	if (layer < 0 || layer >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER) return 0;

	if (NULL != enter_pos) *enter_pos = this->GetRealivePos(layer);

	return m_layer_list[layer].scene_id;
}

int CrossXiuluoTowerCommonConfig::GetUpLayerNeedKills(int layer)
{
	if (layer < 0 || layer >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER)
	{
		return 999999;
	}

	return m_layer_list[layer].up_layer_need_kills;
}

Posi CrossXiuluoTowerCommonConfig::GetRealivePos(int layer)
{
	if (layer < 0 || layer >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER)
	{
		return Posi(0, 0);
	}

	if (0 < m_layer_list[layer].realive_point_count && m_layer_list[layer].realive_point_count < CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER)
	{
		int rand_index = rand() % m_layer_list[layer].realive_point_count;
		return m_layer_list[layer].realive_point_list[rand_index];
	}

	return Posi(0, 0);
}

CrossXiuluoTowerRankRewardCfg::LevelRewardCfg * CrossXiuluoTowerCommonConfig::GetRankRewardItem(int rank_pos, int level)
{
	for (int i = 0; i < m_rank_reward_cfg_count && i < CROSS_ACTIVITY_XIULUO_TOWER_RANK_REWARD_CFG_MAX; i++)
	{
		if (m_rank_reward_cfg_list[i].min_pos <= rank_pos && rank_pos <= m_rank_reward_cfg_list[i].max_pos)
		{
			for (int j = 0; j < m_rank_reward_cfg_list[i].level_reward_count && j < CROSS_ACTIVITY_XIULUO_TOWER_RANK_REWARD_LEVEL_CFG_MAX; j++)
			{
				if (m_rank_reward_cfg_list[i].level_reward_list[j].min_level <= level && level <= m_rank_reward_cfg_list[i].level_reward_list[j].max_level)
				{
					return &m_rank_reward_cfg_list[i].level_reward_list[j];
				}
			}
		}
	}

	return NULL;
}

bool CrossXiuluoTowerCommonConfig::GetLayerReward(int layer, ItemConfigData *reward_item, int *reward_cross_honor)
{
	if (NULL == reward_item || NULL == reward_cross_honor)
	{
		return false;
	}

	for (int i = m_layer_reward_cfg_count - 1; i >= 0; i--)
	{
		if (m_layer_reward_cfg_list[i].reward_layer <= layer)
		{
			*reward_item = m_layer_reward_cfg_list[i].reward_item;
			*reward_cross_honor = m_layer_reward_cfg_list[i].reward_cross_honor;

			return true;
		}
	}

	return false;
}

bool CrossXiuluoTowerCommonConfig::GetDurDeadBuff(int dur_dead_count, int *add_max_hp_per, int *add_gongji_per)
{
	if (NULL == add_max_hp_per || NULL == add_gongji_per) return false;

	for (int i = m_dur_dead_buff_count - 1; i >= 0; i--)
	{
		if (dur_dead_count >= m_dur_dead_buff_list[i].dur_dead_count)
		{
			*add_max_hp_per = m_dur_dead_buff_list[i].add_max_hp_per;
			*add_gongji_per = m_dur_dead_buff_list[i].add_gongji_per;

			return true;
		}
	}

	return false;
}

bool CrossXiuluoTowerCommonConfig::GetDurKillBuff(int dur_kill_count, int *add_max_hp_per, int *add_gongji_per)
{
	if (NULL == add_max_hp_per || NULL == add_gongji_per) return false;

	for (int i = m_dur_kill_buff_count - 1; i >= 0; i--)
	{
		if (dur_kill_count >= m_dur_kill_buff_list[i].dur_kill_count)
		{
			*add_max_hp_per = m_dur_kill_buff_list[i].add_max_hp_per;
			*add_gongji_per = m_dur_kill_buff_list[i].add_gongji_per;

			return true;
		}
	}

	return false;
}

const ItemConfigData * CrossXiuluoTowerCommonConfig::GetBuffReward()
{
	if (m_reward_cfg.buff_item.num <= 0) return NULL;

	return &m_reward_cfg.buff_item;
}

const CrossXiuluoTowerBossCfg * CrossXiuluoTowerCommonConfig::GetCrossXiuluoTowerBossCfg()
{
	if (m_reward_cfg.boss_cfg.monster_num <= 0) return NULL;

	return &m_reward_cfg.boss_cfg;
}

const CrossXiuluoTowerFirstRewardCfg * CrossXiuluoTowerCommonConfig::GetCrossXiuluoTowerFirstRewardCfg(int layer)
{
	if (layer < 0 || CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER <= layer) return NULL;

	if (m_reward_cfg.first_reward[layer].honour <= 0 &&
		m_reward_cfg.first_reward[layer].item.num <= 0) return NULL;

	return &m_reward_cfg.first_reward[layer];
}

const CrossXiuluoTowerScoreRewardCfg * CrossXiuluoTowerCommonConfig::GetCrossXiuluoTowerScoreRewardCfg(int index)
{
	if (index < 0 || CROSS_ACTIVITY_XIULUO_TOWER_MAX_SCORE_REWARD <= index) return NULL;

	if (m_reward_cfg.score_reward[index].score <= 0) return NULL;

	return &m_reward_cfg.score_reward[index];
}

const CrossXiuluoTowerGatherRewardCfg * CrossXiuluoTowerCommonConfig::GetCrossXiuluoTowerGatherRewardCfg(int gather_id)
{
	std::map<int, CrossXiuluoTowerGatherRewardCfg>::iterator it = m_reward_cfg.gather_reward_map.find(gather_id);
	if (it == m_reward_cfg.gather_reward_map.end())
	{
		return NULL;
	}

	return &it->second;
}

int CrossXiuluoTowerCommonConfig::GetDropWeightByLayerID(int layer_id)
{
	if (layer_id < 0 || layer_id >= CROSS_ACTIVITY_XIULUO_TOWER_MAX_LAYER)
	{
		return 100;
	}

	return m_drop_weight_list[layer_id];
}

const int CrossXiuluoTowerCommonConfig::GetCrossXiuluoServerTitleDropNumLimit()
{
	if (m_server_title_drop_total_weight <= 0)
	{
		return 1;
	}

	int rand_val = RandomNum(m_server_title_drop_total_weight);

	for (int i = 0; i < CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX; ++i)
	{
		if (rand_val < m_server_title_drop_limit_cfg_list[i].weight)
		{
			return  m_server_title_drop_limit_cfg_list[i].drop_num_limit;
		}

		rand_val -= m_server_title_drop_limit_cfg_list[i].weight;
	}

	return 1;
}

const int CrossXiuluoTowerCommonConfig::GetCrossXiuluoServerMountDropNumLimit()
{
	if (m_server_mount_drop_total_weight <= 0)
	{
		return 1;
	}

	int rand_val = RandomNum(m_server_mount_drop_total_weight);

	for (int i = 0; i < CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX; ++i)
	{
		if (rand_val < m_server_mount_drop_limit_cfg_list[i].weight)
		{
			return  m_server_mount_drop_limit_cfg_list[i].drop_num_limit;
		}

		rand_val -= m_server_mount_drop_limit_cfg_list[i].weight;
	}

	return 1;
}

const int CrossXiuluoTowerCommonConfig::GetCrossXiuluoServerGoldBoxDropNumLimit()
{
	if (m_server_glodbox_drop_total_weight <= 0)
	{
		return 1;
	}

	int rand_val = RandomNum(m_server_glodbox_drop_total_weight);

	for (int i = 0; i < CROSS_ACTIVITY_XIULUO_TOWER_DROP_LIMIT_CFG_COUNT_MAX; ++i)
	{
		if (rand_val < m_server_goldbox_drop_limit_cfg_list[i].weight)
		{
			return  m_server_goldbox_drop_limit_cfg_list[i].drop_num_limit;
		}

		rand_val -= m_server_goldbox_drop_limit_cfg_list[i].weight;
	}

	return 1;
}
