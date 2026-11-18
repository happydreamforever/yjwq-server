#include "yizhandaodiconfig.hpp"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "scene/worldshadow/worldshadow.hpp"

YiZhanDaoDiConfig::YiZhanDaoDiConfig()
	: m_open_level(0), m_sceneid(0), m_realive_pos_count(0), m_dead_max_count(0), m_lucky_interval(0), 
	m_reward_count(0), m_jisha_title_count(0), m_jisha_score_reward_count(0), m_guwu_gongji_gold(0), m_guwu_gongji_max_per(0), m_guwu_gongji_percent(0), 
	m_guwu_maxhp_gold(0), m_guwu_maxhp_max_per(0), m_guwu_maxhp_percent(0), m_kill_honor(0), m_be_killed_honor(0), m_gather_id(0), m_gather_num(0), m_first_refresh_interval(0),
	m_refresh_interval(0), m_gather_time(0), m_gather_exit_time(0), m_gather_buff_total_pro(0), m_broact_role_num_interval(0), m_broact_title_id(0)
{
	memset(m_realive_poslist, 0, sizeof(m_realive_poslist));
	memset(m_rank_user_reward_title_id_list, 0, sizeof(m_rank_user_reward_title_id_list));
}

YiZhanDaoDiConfig::~YiZhanDaoDiConfig()
{

}

bool YiZhanDaoDiConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad CoinFB Config Error, " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *OtherConfigElement = RootElement->FirstChildElement("other");
		if (NULL == OtherConfigElement)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		TiXmlElement *DataElement = OtherConfigElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->other->data]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "open_level", m_open_level) || m_open_level <= 0)
		{
			*err = path + ": xml node error in [config->open_level]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "scene_id", m_sceneid) || m_sceneid <= 0)
		{
			*err = path + ": xml node error in [config->scene_id]";
			return false;
		}

		CheckResourceCenter::Instance().GetSceneCheck()->Add(m_sceneid);

		if (!GetSubNodeValue(DataElement, "dead_max_count", m_dead_max_count) || m_dead_max_count <= 0)
		{
			*err = path + ": xml node error in [config->dead_max_count]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "lucky_interval", m_lucky_interval) || m_lucky_interval <= 0)
		{
			*err = path + ": xml node error in [config->lucky_interval]";
			return false;
		}

		TiXmlElement *LuckyItemElement = DataElement->FirstChildElement("lucky_item");
		if (NULL == LuckyItemElement)
		{
			*err = path + ": xml node error in [config->lucky_item]";
			return false;
		}

		if (!m_lucky_item.ReadConfig(LuckyItemElement))
		{
			*err = path + ": xml node error in [config->lucky_item]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gongji_guwu_gold", m_guwu_gongji_gold) || m_guwu_gongji_gold <= 0)
		{
			*err = path + ": xml node error in [config->gongji_guwu_gold]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gongji_guwu_max_per", m_guwu_gongji_max_per) || m_guwu_gongji_max_per <= 0)
		{
			*err = path + ": xml node error in [config->gongji_guwu_max_per]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gongji_guwu_add_per", m_guwu_gongji_percent) || m_guwu_gongji_percent <= 0)
		{
			*err = path + ": xml node error in [config->gongji_guwu_add_per]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "hp_guwu_gold", m_guwu_maxhp_gold) || m_guwu_maxhp_gold <= 0)
		{
			*err = path + ": xml node error in [config->hp_guwu_gold]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "hp_guwu_max_per", m_guwu_maxhp_max_per) || m_guwu_maxhp_max_per <= 0)
		{
			*err = path + ": xml node error in [config->hp_guwu_max_per]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "hp_guwu_add_per", m_guwu_maxhp_percent) || m_guwu_maxhp_percent <= 0)
		{
			*err = path + ": xml node error in [config->hp_guwu_add_per]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "kill_honor", m_kill_honor) || m_kill_honor <= 0)
		{
			*err = path + ": xml node error in [config->kill_honor]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gather_id", m_gather_id) || m_gather_id <= 0)
		{
			*err = path + ": xml node error in [config->gather_id]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gather_num", m_gather_num) || m_gather_num < 0)
		{
			*err = path + ": xml node error in [config->gather_num]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "first_refresh_interval", m_first_refresh_interval) || m_first_refresh_interval <= 0)
		{
			*err = path + ": xml node error in [config->first_refresh_interval]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "refresh_interval", m_refresh_interval) || m_refresh_interval <= 0)
		{
			*err = path + ": xml node error in [config->refresh_interval]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gather_time", m_gather_time) || m_gather_time <= 0)
		{
			*err = path + ": xml node error in [config->gather_time]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "gather_exit_time", m_gather_exit_time) || m_gather_exit_time <= 0)
		{
			*err = path + ": xml node error in [config->gather_exit_time]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "broast_role_num_interval", m_broact_role_num_interval) || m_broact_role_num_interval <= 0)
		{
			*err = path + ": xml node error in [config->broast_role_num_interval]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "broact_title_id", m_broact_title_id) || m_broact_title_id <= 0)
		{
			*err = path + ": xml node error in [config->broact_title_id]";
			return false;
		}

		if (!GetSubNodeValue(DataElement, "be_killed_honor", m_be_killed_honor) || m_be_killed_honor <= 0)
		{
			*err = path + ": xml node error in [config->be_killed_honor]";
			return false;
		}
	}

	{
		TiXmlElement *realive_pos_listElement = RootElement->FirstChildElement("realive_pos_list");
		if (NULL == realive_pos_listElement)
		{
			*err = path + ": xml node error in [config->realive_pos_list]";
			return false;
		}

		TiXmlElement *DataElement = realive_pos_listElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->realive_pos_list->data]";
			return false;
		}

		int count = 0;
		while (NULL != DataElement)
		{
			if (count >= YIZHANDAODI_REALIVE_POS_MAX)
			{
				*err = path + ": xml node error in [config->realive_pos_list->data] more than limit";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "realive_pos_x", m_realive_poslist[count].x) || m_realive_poslist[count].x <= 0)
			{
				*err = path + ": xml node error in [config->realive_pos_list->data->realive_pos_x]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "realive_pos_y", m_realive_poslist[count].y) || m_realive_poslist[count].y <= 0)
			{
				*err = path + ": xml node error in [config->realive_pos_list->data->realive_pos_y]";
				return false;
			}

			++ count;
			DataElement = DataElement->NextSiblingElement();
		}

		m_realive_pos_count = count;
	}

	{
		TiXmlElement *kill_rank_rewardtElement = RootElement->FirstChildElement("kill_rank_reward");
		if (NULL == kill_rank_rewardtElement)
		{
			*err = path + ": xml node error in [config->kill_rank_reward]";
			return false;
		}

		TiXmlElement *DataElement = kill_rank_rewardtElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->kill_rank_reward->data]";
			return false;
		}

		while (NULL != DataElement)
		{
			int rank = 0;

			if (!GetSubNodeValue(DataElement, "rank", rank) || rank < 0 || rank > YIZHANDAODI_RANK_NUM)
			{
				*err = path + ": xml node error in [config->kill_rank_reward->data->rank]";
				return false;
			}
			
			TiXmlElement *RankItemElement = DataElement->FirstChildElement("reward_item");
			if (NULL == RankItemElement)
			{
				*err = path + ": xml node error in [config->reward_item]";
				return false;
			}

			if (!m_jisha_reward_list[rank].reward_item.ReadConfig(RankItemElement))
			{
				*err = path + ": xml node error in [config->reward_item]";
				return false;
			}

			DataElement = DataElement->NextSiblingElement();
		}
	}

	{
		TiXmlElement *kill_title_listElement = RootElement->FirstChildElement("kill_title");
		if (NULL == kill_title_listElement)
		{
			*err = path + ": xml node error in [config->kill_title]";
			return false;
		}

		TiXmlElement *DataElement = kill_title_listElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->kill_title->data]";
			return false;
		}

		int count = 0;
		while (NULL != DataElement)
		{
			if (count >= YIZHANDAODI_JISHA_TITLE_MAX)
			{
				*err = path + ": xml node error in [config->kill_title->data] more than limit";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "kill_count", m_jisha_title_list[count].jisha_count) || m_jisha_title_list[count].jisha_count <= 0)
			{
				*err = path + ": xml node error in [config->kill_title->data->kill_count]";
				return false;
			}

			if (count > 0 && m_jisha_title_list[count].jisha_count <= m_jisha_title_list[count - 1].jisha_count)
			{
				*err = path + ": xml node error in [config->kill_title->data->kill_count]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "title_id", m_jisha_title_list[count].title_id) || m_jisha_title_list[count].title_id <= 0)
			{
				*err = path + ": xml node error in [config->kill_title->data->title_id]";
				return false;
			}

			++ count;
			DataElement = DataElement->NextSiblingElement();
		}

		m_jisha_title_count = count;
	}
	
	// »÷É±»ý·Ö¶Ò»»ÈÙÓþÅäÖÃ
	{
		TiXmlElement *kill_score_reward_listElement = RootElement->FirstChildElement("kill_score_reward");
		if (NULL == kill_score_reward_listElement)
		{
			*err = path + ": xml node error in [config->kill_score_reward]";
			return false;
		}

		TiXmlElement *DataElement = kill_score_reward_listElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->kill_score_reward->data]";
			return false;
		}

		int count = 0;
		while (NULL != DataElement)
		{
			if (count >= YIZHANDAODI_JISHA_SCORE_REWARD_MAX)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data] more than limit";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "kill_score_min", m_jisha_score_reward_list[count].jisha_score_min) || m_jisha_score_reward_list[count].jisha_score_min <= 0)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->kill_score_min]";
				return false;
			}

			if (count > 0 && m_jisha_score_reward_list[count].jisha_score_min <= m_jisha_score_reward_list[count - 1].jisha_score_min)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->kill_score_min]";
				return false;
			}
			
			if (!GetSubNodeValue(DataElement, "kill_score_max", m_jisha_score_reward_list[count].jisha_score_max) || m_jisha_score_reward_list[count].jisha_score_max <= 0)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->kill_score_max]";
				return false;
			}

			if (count > 0 && m_jisha_score_reward_list[count].jisha_score_max <= m_jisha_score_reward_list[count - 1].jisha_score_max)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->kill_score_max]";
				return false;
			}
			
			if (m_jisha_score_reward_list[count].jisha_score_min >= m_jisha_score_reward_list[count].jisha_score_max)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->kill_score_max]";
				return false;
			}
			
			if (!GetSubNodeValue(DataElement, "reward_shengwang", m_jisha_score_reward_list[count].jisha_shengwang) || m_jisha_score_reward_list[count].jisha_shengwang <= 0)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->reward_honour]";
				return false;
			}

			if (count > 0 && m_jisha_score_reward_list[count].jisha_shengwang <= m_jisha_score_reward_list[count - 1].jisha_shengwang)
			{
				*err = path + ": xml node error in [config->kill_score_reward->data->reward_honour]";
				return false;
			}

			++ count;
			DataElement = DataElement->NextSiblingElement();
		}

		m_jisha_score_reward_count = count;
	}

	{
		// ±»É±ÅäÖÃ
		TiXmlElement *be_kill_reward_listElement = RootElement->FirstChildElement("be_kill_reward");
		if (NULL == be_kill_reward_listElement)
		{
			*err = path + ": xml node error in [config->be_kill_reward]";
			return false;
		}

		TiXmlElement *DataElement = be_kill_reward_listElement->FirstChildElement("data");
		if (NULL == DataElement)
		{
			*err = path + ": xml node error in [config->be_kill_reward->data]";
			return false;
		}

		int last_add_maxhp_percent = 0;

		while (NULL != DataElement)
		{
			int dead_times = 0;
			if (!GetSubNodeValue(DataElement, "be_kill_times", dead_times) || dead_times != m_dead_cfg.max_dead_times + 1)
			{
				*err = path + ": xml node error in [config->be_kill_reward->data->be_kill_times]";
				return false;
			}
			m_dead_cfg.max_dead_times = dead_times;

			if (dead_times >= YiZhanDaoDiDeadConfig::MAX_DEAD_TIMES)
			{
				*err = path + ": xml node error in [config->be_kill_reward->data too many]";
				return false;
			}

			YiZhanDaoDiDeadConfig::ConfigItem &cfg_item = m_dead_cfg.cfg_list[dead_times];
			cfg_item.dead_times = dead_times;

			if (!GetSubNodeValue(DataElement, "add_maxhp_percent", cfg_item.add_maxhp_percent) || cfg_item.add_maxhp_percent < last_add_maxhp_percent)
			{
				*err = path + ": xml node error in [config->be_kill_reward->data->add_maxhp_percent]";
				return false;
			}
			last_add_maxhp_percent = cfg_item.add_maxhp_percent;

			if (!GetSubNodeValue(DataElement, "add_maxhp_per_hurt", cfg_item.add_maxhp_per_hurt) || cfg_item.add_maxhp_per_hurt < 0)
			{
				*err = path + ": xml node error in [config->be_kill_reward->data->add_maxhp_per_hurt]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "has_item_reward", cfg_item.has_item_reward) || cfg_item.has_item_reward < 0)
			{
				*err = path + ": xml node error in [config->be_kill_reward->data->has_item_reward]";
				return false;
			}

			if (0 != cfg_item.has_item_reward)
			{
				TiXmlElement *reward_item_element = DataElement->FirstChildElement("reward_item");
				if (NULL == reward_item_element)
				{
					*err = path + ": xml node error in [config->be_kill_reward->data->reward_item not find]";
					return false;
				}

				if (!cfg_item.reward_item.ReadConfig(reward_item_element))
				{
					*err = path + ": xml node error in [config->be_kill_reward->data->reward_item read error]";
					return false;
				}
			}
			
			DataElement = DataElement->NextSiblingElement();
		}

		if (m_dead_cfg.max_dead_times < m_dead_max_count)
		{
			*err = path + ": xml node error in [config->be_kill_reward m_dead_cfg.max_dead_times must not less than m_dead_max_count]";
			return false;
		}
	}

	{
		TiXmlElement *gather_list_listElement = RootElement->FirstChildElement("gather_pos");
		if (NULL == gather_list_listElement)
		{
			*err = path + ": xml node error in [config->gather_pos]";
			return false;
		}

		TiXmlElement *DataElement = gather_list_listElement->FirstChildElement("data");
		while (NULL != DataElement)
		{
			Posi positem;

			if (!GetSubNodeValue(DataElement, "pos_x", positem.x))
			{
				*err = path + ": xml node error in [config->gather_pos->pos_x]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "pos_y", positem.y))
			{
				*err = path + ": xml node error in [config->gather_pos->pos_y]";
				return false;
			}

			m_gather_pos_list.push_back(positem);

			DataElement = DataElement->NextSiblingElement();
		}

		if (m_gather_num > static_cast<int>(m_gather_pos_list.size()))
		{
			*err = path + ": m_gather_pos_list.size() less than m_gather_num";
			return false;
		}
	}

	{
		TiXmlElement *gather_buff_listElement = RootElement->FirstChildElement("gather_buff");
		if (NULL == gather_buff_listElement)
		{
			*err = path + ": xml node error in [config->gather_buff]";
			return false;
		}

		TiXmlElement *DataElement = gather_buff_listElement->FirstChildElement("data");
		while (NULL != DataElement)
		{
			YiZhanDaoDiGatherBuffCfg buff_cfg;

			if (!GetSubNodeValue(DataElement, "buff_seq", buff_cfg.buff_seq) || buff_cfg.buff_seq <= 0 || m_gather_buff_map.find(buff_cfg.buff_seq) != m_gather_buff_map.end())
			{
				*err = path + ": xml node error in [config->gather_buff->buff_seq]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "buff_pro", buff_cfg.buff_pro) || buff_cfg.buff_pro < 0)
			{
				*err = path + ": xml node error in [config->gather_buff->buff_pro]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "buff_type", buff_cfg.buff_type) || buff_cfg.buff_seq < YIZHAN_BUFF_ADD_SPEED || buff_cfg.buff_type >= YIZHAN_BUFF_MAX_TYPE)
			{
				*err = path + ": xml node error in [config->gather_buff->buff_type]";
				return false;
			}

			for(int i = 0; i < 4; i++)
			{
				char temp_str[32] = {0};
				sprintf(temp_str, "param_%d", i + 1);

				if (!GetSubNodeValue(DataElement, temp_str, buff_cfg.param[i]) || buff_cfg.param[i] < 0)
				{
					*err = path + ": xml node error in [config->gather_buff->temp_str]";
					return false;
				}
			}

			if (!GetSubNodeValue(DataElement, "is_notice", buff_cfg.is_notice) || buff_cfg.is_notice < 0)
			{
				*err = path + ": xml node error in [config->gather_buff->is_notice]";
				return false;
			}

			m_gather_buff_total_pro += buff_cfg.buff_pro;
			m_gather_buff_map[buff_cfg.buff_seq] = buff_cfg;
			
			DataElement = DataElement->NextSiblingElement();
		}

		if (m_gather_buff_total_pro <= 0)
		{
			*err = path + ": m_gather_buff_total_pro must more than 0";
			return false;
		}
	}

	{
		TiXmlElement *Element = RootElement->FirstChildElement("rank_title");
		if (NULL == Element)
		{
			*err = path + ": xml node error in [config->rank_title]";
			return false;
		}

		TiXmlElement *DataElement = Element->FirstChildElement("data");
		while (NULL != DataElement)
		{
			YiZhanDaoDiGatherBuffCfg buff_cfg;

			int rank = -1;
			if (!GetSubNodeValue(DataElement, "rank", rank) || rank < 0 || rank >= YIZHANDAODI_REWARD_TITLE_RANK_COUNT)
			{
				*err = path + ": xml node error in [config->rank_title->rank]";
				return false;
			}

			if (!GetSubNodeValue(DataElement, "title_id", m_rank_user_reward_title_id_list[rank]) || m_rank_user_reward_title_id_list[rank] <= 0)
			{
				*err = path + ": xml node error in [config->rank_title->title_id]";
				return false;
			}

			DataElement = DataElement->NextSiblingElement();
		}
	}

	return true;
}

int YiZhanDaoDiConfig::GetEnterPos(Posi *enter_pos)
{
	if (this->RandomRealivePos(enter_pos))
	{
		return m_sceneid;
	}

	return 0;
}

bool YiZhanDaoDiConfig::RandomRealivePos(Posi *get_pos)
{
	if (NULL == get_pos || m_realive_pos_count <= 0 || m_realive_pos_count > YIZHANDAODI_REALIVE_POS_MAX) return false;

	int rand_idx = rand() % m_realive_pos_count;
	*get_pos = m_realive_poslist[rand_idx];

	return true;
}

int YiZhanDaoDiConfig::GetJiShaTitle(int jisha_count)
{
	for (int i = m_jisha_title_count - 1; i >= 0; i--)
	{
		if (jisha_count >= m_jisha_title_list[i].jisha_count)
		{
			return m_jisha_title_list[i].title_id;
		}
	}

	return 0;
}

const ItemConfigData * YiZhanDaoDiConfig::GetJishaRankRewardItem(int rank_idx)
{
	if (rank_idx < 0 || rank_idx > YIZHANDAODI_RANK_NUM) return NULL;

	return &m_jisha_reward_list[rank_idx].reward_item;
}

void YiZhanDaoDiConfig::GetGongjiGuWuInfo(int *need_gold, int *max_gpngji_per, int *add_gongji_per)
{
	if (NULL != need_gold) *need_gold = m_guwu_gongji_gold;
	if (NULL != max_gpngji_per) *max_gpngji_per = m_guwu_gongji_max_per;
	if (NULL != add_gongji_per) *add_gongji_per = m_guwu_gongji_percent;
}	

void YiZhanDaoDiConfig::GetMaxHPGuWuInfo(int *need_gold, int *max_hp_per, int *add_maxhp_per)
{
	if (NULL != need_gold) *need_gold = m_guwu_maxhp_gold;
	if (NULL != max_hp_per) *max_hp_per = m_guwu_maxhp_max_per;
	if (NULL != add_maxhp_per) *add_maxhp_per = m_guwu_maxhp_percent;
}

int YiZhanDaoDiConfig::GetJishaShengwangReward(int jiasha_score)
{
	for (int i = 0; i < m_jisha_score_reward_count; ++i)
	{
		if (jiasha_score >= m_jisha_score_reward_list[i].jisha_score_min && jiasha_score <= m_jisha_score_reward_list[i].jisha_score_max)
		{
			return m_jisha_score_reward_list[i].jisha_shengwang;
		}
	}
	
	return 0;
}

const YiZhanDaoDiDeadConfig::ConfigItem * YiZhanDaoDiConfig::GetDeadCfg(int dead_times)
{
	if (dead_times <= 0 || dead_times > m_dead_cfg.max_dead_times || dead_times >= YiZhanDaoDiDeadConfig::MAX_DEAD_TIMES)
	{
		return NULL;
	}

	return &m_dead_cfg.cfg_list[dead_times];
}

int YiZhanDaoDiConfig::GetRankTitle(int rank)
{
	if (rank < 0 || rank >= YIZHANDAODI_REWARD_TITLE_RANK_COUNT)
	{
		return 0;
	}

	return m_rank_user_reward_title_id_list[rank];
}
