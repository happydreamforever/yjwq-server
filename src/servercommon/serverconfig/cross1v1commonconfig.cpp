#include "cross1v1commonconfig.hpp"
#include "servercommon/configcommon.h"

Cross1V1CommonConfig::Cross1V1CommonConfig()
	: m_first_n_win(0), m_first_n_win_score(0), m_first_n_win_honor(0), m_fight_wait_s(0), m_win_score(0), 
	m_win_honor(0), m_fail_score(0), m_fail_honor(0), m_init_score(0), m_match_fail_score(0), m_match_fail_honor(0), m_per_dur_win_score(0), m_pos_1(0, 0), m_pos_2(0, 0), m_scene_id(0),
	m_join_honor(0), m_cross_info_clear_time(0), m_top_shizhuang_type(0), m_top_shizhuang_index(0), m_end_durwin_reward_cfg_count(0), m_day_durwin_reward_cfg_count(0), 
	m_week_score_reward_cfg_count(0), m_max_score_reward_cfg_count(0), m_dur_lose_buff_count(0), m_rank_shizhuang_index(0), m_rank_weapon_index(0), m_continuous_win_add_match_score(0),
	m_rank_reward_cfg_count(0)
{

}

Cross1V1CommonConfig::~Cross1V1CommonConfig()
{

}

Cross1V1CommonConfig & Cross1V1CommonConfig::Instance()
{
	static Cross1V1CommonConfig cvcc;
	return cvcc;
}

bool Cross1V1CommonConfig::GetTopShizhuang(int *top_shizhuang_type, int *top_shizhuang_index) const
{
	if (NULL != top_shizhuang_type) *top_shizhuang_type = m_top_shizhuang_type;
	if (NULL != top_shizhuang_index) *top_shizhuang_index = m_top_shizhuang_index;

	return true;
}

bool Cross1V1CommonConfig::GetEndDurWinReward(int dur_win, Cross1V1EndDurWinReward *reward_cfg)
{
	if (NULL == reward_cfg || dur_win <= 0) 
	{
		return false;
	}

	for (int i = 0; i < m_end_durwin_reward_cfg_count && i < END_DUR_WIN_REWARD_CFG_MAX_COUNT; i ++)
	{
		Cross1V1EndDurWinReward &cfg = m_end_durwin_reward_cfglist[i];
		
		if (dur_win >= cfg.min_win && dur_win <= cfg.max_win)
		{
			*reward_cfg = cfg;

			return true;
		}
	}

	return false;
}

bool Cross1V1CommonConfig::GetDayDurWinReward(int dur_win, Cross1V1DayDurWinReward *reward_cfg)
{
	if (NULL == reward_cfg || dur_win <= 0) 
	{
		return false;
	}

	reward_cfg->honor = 0;

	for (int i = 0; i < m_day_durwin_reward_cfg_count && i < DAY_DUR_WIN_REWARD_CFG_MAX_COUNT; i ++)
	{
		Cross1V1DayDurWinReward &cfg = m_day_durwin_reward_cfglist[i];

		if (dur_win >= cfg.min_win && dur_win <= cfg.max_win)
		{
			*reward_cfg = cfg;

			return true;
		}
	}

	return false;
}

bool Cross1V1CommonConfig::GetWeekScoreReward(int score, Cross1V1WeekScoreReward *reward_cfg)
{
	if (NULL == reward_cfg || score <= 0)
	{
		return false;
	}

	for (int i = 0; i < m_week_score_reward_cfg_count && i < WEEK_SCORE_REWARD_CFG_MAX_COUNT; i ++)
	{
		Cross1V1WeekScoreReward &cfg = m_week_score_reward_cfglist[i];

		if (score >= cfg.min_score && score <= cfg.max_score)
		{
			*reward_cfg = cfg;
			return true;
		}
	}

	return false;
}

const Cross1V1MaxScoreReward * Cross1V1CommonConfig::GetMaxScoreReward(int seq)
{
	if (seq < 0 || seq >= m_max_score_reward_cfg_count || seq >= MAX_SCORE_REWARD_CFG_MAX_COUNT) return NULL;

	return &m_max_score_reward_cfglist[seq];
}

bool Cross1V1CommonConfig::GetXiaZhuConfig(int seq, Cross1V1XiazhuConfig::ConfigItem *cfg_item)
{
	if (NULL == cfg_item)
	{
		return false;
	}

	for (int i = 0; i < m_xiazhu_cfg.cfg_count && i < Cross1V1XiazhuConfig::XIAZHU_CONFIG_MAX_COUNT; i ++)
	{
		if (seq == m_xiazhu_cfg.cfg_list[i].seq)
		{
			*cfg_item = m_xiazhu_cfg.cfg_list[i];
			return true;
		}
	}

	return false;
}

int Cross1V1CommonConfig::GetXiaZhuRewardHonorTimes(int seq)
{
	int reward_times = 100;

	for (int i = 0; i < m_xiazhu_cfg.cfg_count && i < Cross1V1XiazhuConfig::XIAZHU_CONFIG_MAX_COUNT; i ++)
	{
		if (seq == m_xiazhu_cfg.cfg_list[i].seq)
		{
			reward_times = m_xiazhu_cfg.cfg_list[i].honor_reward_times;
			break;
		}
	}

	if (reward_times < 100)
	{
		reward_times = 100;
	}

	return reward_times;
}

bool Cross1V1CommonConfig::GetRankShizhuangReward(int *shizhuang_index, int *weapon_index)
{
	if (NULL != shizhuang_index) *shizhuang_index = m_rank_shizhuang_index;
	if (NULL != weapon_index) *weapon_index = m_rank_weapon_index;

	return true;
}

const Cross1V1RankRewardCfg * Cross1V1CommonConfig::GetRankRewardCfg(const int rank_pos) const
{
	// rank pos 从1开始
	if (rank_pos <= 0) return nullptr;

	for (int i = 0; i < m_rank_reward_cfg_count && i < Cross1V1CommonConfig::RANK_REWARD_CFG_COUNT; ++i)
	{
		if (rank_pos <= m_rank_reward_cfg_list[i].max_rank_pos)
		{
			return &m_rank_reward_cfg_list[i];
		}
	}

	// 默认给最后一档奖励
	if (m_rank_reward_cfg_count > 0)
	{
		return &m_rank_reward_cfg_list[m_rank_reward_cfg_count - 1];
	}

	return nullptr;
}

bool Cross1V1CommonConfig::GetDurLoseBuff(int dur_lose_count, int *add_max_hp_per, int *add_gongji_per)
{
	if (NULL == add_max_hp_per || NULL == add_gongji_per) return false;

	for (int i = m_dur_lose_buff_count - 1; i >= 0; i--)
	{
		if (dur_lose_count >= m_dur_lose_buff_list[i].dur_lose_count)
		{
			*add_max_hp_per = m_dur_lose_buff_list[i].add_max_hp_per;
			*add_gongji_per = m_dur_lose_buff_list[i].add_gongji_per;

			return true;
		}
	}

	return false;
}

bool Cross1V1CommonConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load CrossMultiUserChallengeConfig Error,\n" + document.ErrorDesc();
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
			if (!GetNodeValue(OpenDayElement, open_day) || open_day <= 0 || open_day > CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS)
			{
				*err = path + ": xml node error in [config->activity_time_cfg->open_day_list->open_day]";
				return false;
			}

			open_day = open_day % CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS;
			if (open_day < 0 || open_day >= CROSS_ACTIVITY_1V1_MAX_WEEK_DAYS)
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
		TiXmlElement *OtherElement = RootElement->FirstChildElement("other");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "first_n_win", m_first_n_win) || m_first_n_win <= 0)
		{
			*err = path + ": xml node error in [config->other->first_n_win]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "first_n_win_score", m_first_n_win_score) || m_first_n_win_score <= 0)
		{
			*err = path + ": xml node error in [config->other->first_n_win_score]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "first_n_win_honor", m_first_n_win_honor) || m_first_n_win_honor <= 0)
		{
			*err = path + ": xml node error in [config->other->first_n_win_honor]";
			return false;
		}

		TiXmlElement *ItemElement = OtherElement->FirstChildElement("first_n_win_item");
		if (NULL == ItemElement)
		{
			*err = path + ": xml node error in [config->other->first_n_win_item]";
			return false;
		}

		if (!m_first_n_win_item.ReadConfigNoCheck(ItemElement))
		{
			*err = path + ": xml node error in [config->other->first_n_win_item]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "fight_wait_s", m_fight_wait_s) || m_fight_wait_s < 0)
		{
			*err = path + ": xml node error in [config->other->fight_wait_s]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "win_score", m_win_score) || m_win_score <= 0)
		{
			*err = path + ": xml node error in [config->other->win_score]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "win_honor", m_win_honor) || m_win_honor <= 0)
		{
			*err = path + ": xml node error in [config->other->win_honor]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "fail_score", m_fail_score) || m_fail_score < 0)
		{
			*err = path + ": xml node error in [config->other->fail_score]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "fail_honor", m_fail_honor) || m_fail_honor < 0)
		{
			*err = path + ": xml node error in [config->other->fail_honor]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "init_score", m_init_score) || m_init_score <= 0)
		{
			*err = path + ": xml node error in [config->other->init_score]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "match_fail_score", m_match_fail_score) || m_match_fail_score < 0)
		{
			*err = path + ": xml node error in [config->other->match_fail_score]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "match_fail_honor", m_match_fail_honor) || m_match_fail_honor <= 0)
		{
			*err = path + ": xml node error in [config->other->match_fail_honor]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "per_dur_win_score", m_per_dur_win_score) || m_per_dur_win_score <= 0)
		{
			*err = path + ": xml node error in [config->other->per_dur_win_score]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "pos_1_x", m_pos_1.x) || m_pos_1.x <= 0)
		{
			*err = path + ": xml node error in [config->other->pos_1_x]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "pos_1_y", m_pos_1.y) || m_pos_1.y <= 0)
		{
			*err = path + ": xml node error in [config->other->pos_1_x]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "pos_2_x", m_pos_2.x) || m_pos_2.x <= 0)
		{
			*err = path + ": xml node error in [config->other->pos_2_x]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "pos_2_y", m_pos_2.y) || m_pos_2.y <= 0)
		{
			*err = path + ": xml node error in [config->other->pos_2_y]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "scene_id", m_scene_id) || m_scene_id <= 0)
		{
			*err = path + ": xml node error in [config->other->scene_id]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "join_honor", m_join_honor) || m_join_honor <= 0)
		{
			*err = path + ": xml node error in [config->other->join_honor]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "cross_info_clear_time", m_cross_info_clear_time) || m_cross_info_clear_time <= 0)
		{
			*err = path + ": xml node error in [config->other->cross_info_clear_time]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "top_shizhuang_type", m_top_shizhuang_type) || m_top_shizhuang_type < 0)
		{
			*err = path + ": xml node error in [config->other->top_shizhuang_type]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "top_shizhuang_index", m_top_shizhuang_index) || m_top_shizhuang_index <= 0)
		{
			*err = path + ": xml node error in [config->other->top_shizhuang_index]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "rank_shizhuang_index", m_rank_shizhuang_index) || m_rank_shizhuang_index <= 0)
		{
			*err = path + ": xml node error in [config->other->rank_shizhuang_index]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "rank_weapon_index", m_rank_weapon_index) || m_rank_weapon_index <= 0)
		{
			*err = path + ": xml node error in [config->other->rank_weapon_index]";
			return false;
		}

		if (!GetSubNodeValue(OtherElement, "win_add_match_score", m_continuous_win_add_match_score) || m_continuous_win_add_match_score < 0)
		{
			*err = path + ": xml node error in [config->other->win_add_match_score]";
			return false;
		}
	}

	{
		// 终结连胜奖励
		TiXmlElement *EndDurWinRewardElement = RootElement->FirstChildElement("end_dur_win_reward");
		if (NULL == EndDurWinRewardElement)
		{
			*err = path + ": xml node error in [config->end_dur_win_reward]";
			return false;
		}

		iRet = this->InitEndDurWinRewardCfg(EndDurWinRewardElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEndDurWinRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日连胜奖励
		TiXmlElement *DayDurWinRewardElement = RootElement->FirstChildElement("day_dur_win_reward");
		if (NULL == DayDurWinRewardElement)
		{
			*err = path + ": xml node error in [config->day_dur_win_reward]";
			return false;
		}

		iRet = this->InitDayDurWinRewardCfg(DayDurWinRewardElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDayDurWinRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每周积分奖励
		TiXmlElement *WeekScoreRewardElement = RootElement->FirstChildElement("week_score_reward");
		if (NULL == WeekScoreRewardElement)
		{
			*err = path + ": xml node error in [config->week_score_reward]";
			return false;
		}

		iRet = this->InitWeekScoreCfg(WeekScoreRewardElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitWeekScoreCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 历史最高积分奖励
		TiXmlElement *MaxScoreRewardElement = RootElement->FirstChildElement("max_score_reward");
		if (NULL == MaxScoreRewardElement)
		{
			*err = path + ": xml node error in [config->max_score_reward]";
			return false;
		}

		iRet = this->InitMaxScoreCfg(MaxScoreRewardElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMaxScoreCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 连败buff
		TiXmlElement *DurLoseBuffListElement = RootElement->FirstChildElement("dur_lose_buff_list");
		if (NULL == DurLoseBuffListElement)
		{
			*err = path + ": xml node error in [config->dur_lose_buff_list]";
			return false;
		}

		iRet = this->InitDurLoseBuffCfg(DurLoseBuffListElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDurLoseBuffCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 下注配置
		TiXmlElement *XiaZhuCfgElement = RootElement->FirstChildElement("xiazhu_cfg");
		if (NULL == XiaZhuCfgElement)
		{
			*err = path + ": xml node error in [config->xiazhu_cfg]";
			return false;
		}

		iRet = this->InitXiaZhuCfg(XiaZhuCfgElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitXiaZhuCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 排行配置
		TiXmlElement *XiaZhuCfgElement = RootElement->FirstChildElement("rank_reward_cfg");
		if (NULL == XiaZhuCfgElement)
		{
			*err = path + ": xml node error in [config->rank_reward_cfg]";
			return false;
		}

		iRet = this->InitRankRewardCfg(XiaZhuCfgElement);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRankRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int Cross1V1CommonConfig::InitEndDurWinRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	m_end_durwin_reward_cfg_count = 0;
	int last_max_win = 0; int last_reward_honor = 0;

	while (NULL != dataElement)
	{
		if (m_end_durwin_reward_cfg_count >= END_DUR_WIN_REWARD_CFG_MAX_COUNT)
		{
			return -1;
		}

		Cross1V1EndDurWinReward &cfg = m_end_durwin_reward_cfglist[m_end_durwin_reward_cfg_count];

		if (!GetSubNodeValue(dataElement, "min_win", cfg.min_win) || (0 != last_max_win && cfg.min_win != last_max_win + 1))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "max_win", cfg.max_win) || cfg.max_win < cfg.min_win)
		{
			return -3;
		}
		last_max_win = cfg.max_win;

		if (!GetSubNodeValue(dataElement, "honor", cfg.honor) || cfg.honor < last_reward_honor)
		{
			return -4;
		}
		last_reward_honor = cfg.honor;

		++ m_end_durwin_reward_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_end_durwin_reward_cfg_count <= 0)
	{
		return -20;
	}

	return 0;
}

int Cross1V1CommonConfig::InitDayDurWinRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	m_day_durwin_reward_cfg_count = 0;
	int last_max_win = 0; int last_reward_honor = 0;

	while (NULL != dataElement)
	{
		if (m_day_durwin_reward_cfg_count >= DAY_DUR_WIN_REWARD_CFG_MAX_COUNT)
		{
			return -1;
		}

		Cross1V1DayDurWinReward &cfg = m_day_durwin_reward_cfglist[m_day_durwin_reward_cfg_count];

		if (!GetSubNodeValue(dataElement, "min_win", cfg.min_win) || (0 != last_max_win && cfg.min_win != last_max_win + 1))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "max_win", cfg.max_win) || cfg.max_win < cfg.min_win)
		{
			return -3;
		}
		last_max_win = cfg.max_win;

		if (!GetSubNodeValue(dataElement, "honor", cfg.honor) || cfg.honor < last_reward_honor)
		{
			return -4;
		}
		last_reward_honor = cfg.honor;

		++ m_day_durwin_reward_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_day_durwin_reward_cfg_count <= 0)
	{
		return -20;
	}

	return 0;
}

int Cross1V1CommonConfig::InitWeekScoreCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	m_week_score_reward_cfg_count = 0;
	int last_max_score = 0; int last_reward_honor = 0;

	while (NULL != dataElement)
	{
		if (m_week_score_reward_cfg_count >= WEEK_SCORE_REWARD_CFG_MAX_COUNT)
		{
			return -1;
		}

		Cross1V1WeekScoreReward &cfg = m_week_score_reward_cfglist[m_week_score_reward_cfg_count];

		if (!GetSubNodeValue(dataElement, "min_score", cfg.min_score) || (0 != last_max_score && cfg.min_score != last_max_score + 1))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "max_score", cfg.max_score) || cfg.max_score < cfg.min_score)
		{
			return -3;
		}
		last_max_score = cfg.max_score;

		if (!GetSubNodeValue(dataElement, "honor", cfg.honor) || cfg.honor < last_reward_honor)
		{
			return -4;
		}
		last_reward_honor = cfg.honor;

		TiXmlElement *reward_item_element = dataElement->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -5;
		}

		if (!cfg.reward_item.ReadConfigNoCheck(reward_item_element))
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "weekly_dec_score", cfg.weekly_dec_score) || cfg.weekly_dec_score < 0)
		{
			return -7;
		}

		++ m_week_score_reward_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_week_score_reward_cfg_count <= 0)
	{
		return -20;
	}

	return 0;
}

int Cross1V1CommonConfig::InitMaxScoreCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	m_max_score_reward_cfg_count = 0;
	int last_min_score = 0;

	while (NULL != dataElement)
	{
		if (m_max_score_reward_cfg_count >= MAX_SCORE_REWARD_CFG_MAX_COUNT)
		{
			return -1;
		}

		Cross1V1MaxScoreReward &cfg = m_max_score_reward_cfglist[m_max_score_reward_cfg_count];

		if (!GetSubNodeValue(dataElement, "min_score", cfg.min_score) || cfg.min_score <= last_min_score)
		{
			return -2;
		}
		last_min_score = cfg.min_score;

		TiXmlElement *reward_item_element = dataElement->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -4;
		}

		cfg.reward_item_count = 0;
		while (NULL != reward_item_element && cfg.reward_item_count < MAX_ATTACHMENT_ITEM_NUM)
		{
			if (!cfg.reward_item_list[cfg.reward_item_count].ReadConfigNoCheck(reward_item_element))
			{
				return -5;
			}

			cfg.reward_item_count++;
			reward_item_element = reward_item_element->NextSiblingElement("reward_item");
		}

		++ m_max_score_reward_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_max_score_reward_cfg_count <= 0)
	{
		return -20;
	}

	return 0;
}

int Cross1V1CommonConfig::InitDurLoseBuffCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	m_dur_lose_buff_count = 0;
	while (NULL != dataElement)
	{
		if (m_dur_lose_buff_count >= DUR_LOSE_BUFF_MAX_COUNT)
		{
			return -1;
		}

		Cross1V1DurLoseBuff &cfg = m_dur_lose_buff_list[m_dur_lose_buff_count];

		if (!GetSubNodeValue(dataElement, "dur_lose_count", cfg.dur_lose_count) || cfg.dur_lose_count <= 0)
		{
			return -2;
		}

		if (m_dur_lose_buff_count > 0 && m_dur_lose_buff_list[m_dur_lose_buff_count - 1].dur_lose_count >= cfg.dur_lose_count)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "add_max_hp_per", cfg.add_max_hp_per) || cfg.add_max_hp_per <= 0)
		{
			return -4;
		}
	

		if (!GetSubNodeValue(dataElement, "add_gongji_per", cfg.add_gongji_per) || cfg.add_gongji_per <= 0)
		{
			return -5;
		}
	

		++ m_dur_lose_buff_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_dur_lose_buff_count <= 0)
	{
		return -20;
	}

	return 0;
}


int Cross1V1CommonConfig::InitXiaZhuCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	m_xiazhu_cfg.cfg_count = 0;
	
	int last_dur_win = 0; int last_seq = 0;

	while (NULL != dataElement)
	{
		if (m_xiazhu_cfg.cfg_count >= Cross1V1XiazhuConfig::XIAZHU_CONFIG_MAX_COUNT)
		{
			return -1;
		}

		Cross1V1XiazhuConfig::ConfigItem &cfg = m_xiazhu_cfg.cfg_list[m_xiazhu_cfg.cfg_count];

		if (!GetSubNodeValue(dataElement, "min_gold", cfg.min_gold) || cfg.min_gold <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "max_gold", cfg.max_gold) || cfg.max_gold <= cfg.min_gold)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "dur_win", cfg.dur_win) || cfg.dur_win <= last_dur_win)
		{
			return -3;
		}
		last_dur_win = cfg.dur_win;

		if (!GetSubNodeValue(dataElement, "honor_times", cfg.honor_reward_times) || cfg.honor_reward_times <= 100)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "bind_gold_reward_times", cfg.bind_gold_reward_times) || cfg.bind_gold_reward_times <= 100)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "seq", cfg.seq) || cfg.seq != last_seq + 1)
		{
			return -6;
		}
		last_seq = cfg.seq;

		++ m_xiazhu_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_xiazhu_cfg.cfg_count <= 0)
	{
		return -20;
	}

	return 0;
}

int Cross1V1CommonConfig::InitRankRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10;
	}

	int last_rank_pos = 0;
	m_rank_reward_cfg_count = 0;

	while (NULL != dataElement)
	{
		if (m_rank_reward_cfg_count >= Cross1V1CommonConfig::RANK_REWARD_CFG_COUNT)
		{
			return -100;
		}

		Cross1V1RankRewardCfg &rank_cfg = m_rank_reward_cfg_list[m_rank_reward_cfg_count];

		if (!GetSubNodeValue(dataElement, "rank_pos", rank_cfg.max_rank_pos) || rank_cfg.max_rank_pos <= 0 || rank_cfg.max_rank_pos <= last_rank_pos)
		{
			return -1;
		}
		last_rank_pos = rank_cfg.max_rank_pos;

		if (!GetSubNodeValue(dataElement, "reward_honor", rank_cfg.reward_honor) || rank_cfg.reward_honor <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "is_reward_shizhuang", rank_cfg.is_reward_shizhuang) || rank_cfg.is_reward_shizhuang < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "is_reward_weapon", rank_cfg.is_reward_weapon) || rank_cfg.is_reward_weapon < 0)
		{
			return -1;
		}

		++m_rank_reward_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

void Cross1V1CommonConfig::GetWinReward(int day_win, int *win_score, int *win_honor) const
{
	if (day_win <= 0 || NULL == win_score || NULL == win_honor)
	{
		return;
	}

	if (day_win <= m_first_n_win)
	{
		*win_score = m_first_n_win_score;
		*win_honor = m_first_n_win_honor;
	}
	else
	{
		*win_score = m_win_score;
		*win_honor = m_win_honor;
	}
}

void Cross1V1CommonConfig::GetLoseReward(int *fail_score, int *fail_honor) const
{
	if (NULL != fail_score) *fail_score = m_fail_score;
	if (NULL != fail_honor) *fail_honor = m_fail_honor;
}

void Cross1V1CommonConfig::GetMatchFailReward(int *score, int *honor) const
{
	if (NULL != score) *score = m_match_fail_score;
	if (NULL != honor) *honor = m_match_fail_honor;
}
