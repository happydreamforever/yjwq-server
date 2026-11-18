#include "crossguildbattleconfig.hpp"
#include "servercommon/configcommon.h"
#include <set>

CrossGuildBattleConfig::CrossGuildBattleConfig() : m_activity_open_time_cfg_list_count(0), m_flag_num(0), m_drop_total_weight(0), m_warning_interval_s(0)
{
	m_warning_percent_list[0] = CROSS_GUILD_BATTLE_FLAG_HP_WARNING_20;
	m_warning_percent_list[1] = CROSS_GUILD_BATTLE_FLAG_HP_WARNING_50;
}

CrossGuildBattleConfig::~CrossGuildBattleConfig()
{

}

CrossGuildBattleConfig & CrossGuildBattleConfig::Instance()
{
	static CrossGuildBattleConfig _instance;
	return _instance;
}

bool CrossGuildBattleConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "£ºLoad CrossGuildBattleConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// ÆäËûÅäÖÃ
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
		TiXmlElement *OtherElement = RootElement->FirstChildElement("activity_open_time");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->activity_open_time]";
			return false;
		}

		iRet = this->InitActivityOpenTimeCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitActivityOpenTimeCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *OtherElement = RootElement->FirstChildElement("city");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->city]";
			return false;
		}

		iRet = this->InitSceneCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSceneCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *OtherElement = RootElement->FirstChildElement("flag");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->flag]";
			return false;
		}

		iRet = this->InitFlagCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitFlagCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *OtherElement = RootElement->FirstChildElement("own_reward");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->own_reward]";
			return false;
		}

		iRet = this->InitOwnRewardCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOwnRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *OtherElement = RootElement->FirstChildElement("score_reward");
		if (NULL == OtherElement)
		{
			*err = path + ": xml node error in [config->score_reward]";
			return false;
		}

		iRet = this->InitScoreRewardCfg(OtherElement);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitScoreRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *TaskElement = RootElement->FirstChildElement("task_cfg");
		if (NULL == TaskElement)
		{
			*err = path + ": xml node error in [config->task_cfg]";
			return false;
		}

		iRet = this->InitTaskCfg(TaskElement);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitTaskCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *BossElement = RootElement->FirstChildElement("boss_cfg");
		if (NULL == BossElement)
		{
			*err = path + ": xml node error in [config->boss_cfg]";
			return false;
		}

		iRet = this->InitBossCfg(BossElement);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitBossCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *Element = RootElement->FirstChildElement("monster_convert_credit");
		if (NULL == Element)
		{
			*err = path + ": xml node error in [config->monster_convert_credit]";
			return false;
		}

		iRet = this->InitMonsterConvertCreditCfg(Element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMonsterConvertCreditCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *Element = RootElement->FirstChildElement("drop_num_cfg");
		if (NULL == Element)
		{
			*err = path + ": xml node error in [config->drop_num_cfg]";
			return false;
		}

		iRet = this->InitDropNumWeightCfg(Element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitDropNumWeightCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int CrossGuildBattleConfig::InitOtherCfg(TiXmlElement *RootElement)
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

	if (!GetSubNodeValue(dataElement, "relive_time", m_other_cfg.relive_time) || m_other_cfg.relive_time < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "kill_add_score", m_other_cfg.kill_add_score) || m_other_cfg.kill_add_score < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "assist_time", m_other_cfg.assist_time) || m_other_cfg.assist_time < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "assist_add_score", m_other_cfg.assist_add_score) || m_other_cfg.assist_add_score < 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "add_score_interval", m_other_cfg.add_score_interval) || m_other_cfg.add_score_interval <= 0)
	{
		return -6;
	}
	
	if (!GetSubNodeValue(dataElement, "add_score_once", m_other_cfg.add_score_once) || m_other_cfg.add_score_once < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "level_limit", m_other_cfg.level_limit) || m_other_cfg.level_limit < 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "openserver_limit", m_other_cfg.openserver_limit) || m_other_cfg.openserver_limit < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "skip_task_consume", m_other_cfg.skip_task_consume) || m_other_cfg.skip_task_consume <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "skip_task_level_limit", m_other_cfg.skip_task_level_limit) || m_other_cfg.skip_task_level_limit < 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "wing_drop_id", m_other_cfg.wing_drop_id) || m_other_cfg.wing_drop_id < 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "wing_drop_rate", m_other_cfg.wing_drop_rate) || m_other_cfg.wing_drop_rate < 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "wing_drop_daily_num_limit", m_other_cfg.wing_drop_daily_num_limit) || m_other_cfg.wing_drop_daily_num_limit < 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "wing_drop_total_num", m_other_cfg.wing_drop_total_num) || m_other_cfg.wing_drop_total_num < 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "warning_interval_s", m_warning_interval_s) || m_warning_interval_s <= 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "extra_drop_times", m_other_cfg.extra_drop_times) || m_other_cfg.extra_drop_times < 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(dataElement, "main_scene_id", m_other_cfg.main_scene_id) || m_other_cfg.main_scene_id <= 0)
	{
		return -18;
	}

	if (!GetSubNodeValue(dataElement, "special_open_time", m_other_cfg.special_open_time) || m_other_cfg.special_open_time <= 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "special_end_time", m_other_cfg.special_end_time) || m_other_cfg.special_end_time <= 0)
	{
		return -20;
	}

	return 0;
}

int CrossGuildBattleConfig::InitActivityOpenTimeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int pre_activity_week_day = 0;
	int pre_activity_end_time = 0;

	while (NULL != dataElement)
	{
		if (m_activity_open_time_cfg_list_count >= CROSS_PASTURE_OPEN_TIME_MAX_COUNT)
		{
			return -1;
		}

		CrossGuildBattleActivityOpenTimeInfo &open_cfg = m_activity_open_time_cfg_list[m_activity_open_time_cfg_list_count];

		if (!GetSubNodeValue(dataElement, "activity_week_day", open_cfg.activity_week_day) || open_cfg.activity_week_day < SUNDAY || open_cfg.activity_week_day > SATURDAY)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "activity_ready_time", open_cfg.activity_ready_time) || open_cfg.activity_ready_time < 0 || this->DayTimeFormatInvalid(open_cfg.activity_ready_time))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "activity_start_time", open_cfg.activity_start_time) || open_cfg.activity_start_time < 0 || this->DayTimeFormatInvalid(open_cfg.activity_start_time))
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "activity_end_time", open_cfg.activity_end_time) || open_cfg.activity_end_time < 0 || this->DayTimeFormatInvalid(open_cfg.activity_end_time))
		{
			return -5;
		}

		if (open_cfg.activity_week_day < pre_activity_week_day)
		{
			return -6;
		}
		else if (open_cfg.activity_week_day == pre_activity_week_day)
		{
			if (open_cfg.activity_ready_time <= pre_activity_end_time)
			{
				return -7;
			}
		}

		pre_activity_end_time = open_cfg.activity_end_time;
		pre_activity_week_day = open_cfg.activity_week_day;

		int ready_time_sec = int(open_cfg.activity_ready_time / 100) * 3600 + (open_cfg.activity_ready_time % 100) * 60;
		int start_time_sec = int(open_cfg.activity_start_time / 100) * 3600 + (open_cfg.activity_start_time % 100) * 60;
		int end_time_sec = int(open_cfg.activity_end_time / 100) * 3600 + (open_cfg.activity_end_time % 100) * 60;

		open_cfg.ready_dur_s = start_time_sec - ready_time_sec;
		open_cfg.open_dur_s = end_time_sec - start_time_sec;

		if (open_cfg.ready_dur_s < 0 || open_cfg.open_dur_s <= 0)
		{
			return -9;
		}

		++m_activity_open_time_cfg_list_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossGuildBattleConfig::InitSceneCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int index = 0;
	while (NULL != dataElement)
	{
		if (index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
		{
			return -100;
		}

		CrossGuildBattleSceneCfg &scene_cfg = m_scene_cfgs[index ++];

		if (!GetSubNodeValue(dataElement, "scene_id", scene_cfg.scene_id) || scene_cfg.scene_id <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "max_score", scene_cfg.max_score) || scene_cfg.max_score <= 0)
		{
			return -2;
		}

		char config_str[32] = { 0 };
		for (int i = 0; i < CrossGuildBattleSceneCfg::ENTER_POS_COUNT; ++i)
		{
			SNPRINTF(config_str, sizeof(config_str), "relive_pos_%d_x", i);
			if (!GetSubNodeValue(dataElement, config_str, scene_cfg.enter_pos_list[i].x) || scene_cfg.enter_pos_list[i].x <= 0)
			{
				return -3;
			}

			SNPRINTF(config_str, sizeof(config_str), "relive_pos_%d_y", i);
			if (!GetSubNodeValue(dataElement, config_str, scene_cfg.enter_pos_list[i].y) || scene_cfg.enter_pos_list[i].y <= 0)
			{
				return -3;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossGuildBattleConfig::InitFlagCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_flag_num = 0;
	while (NULL != dataElement)
	{
		if (m_flag_num >= CrossGuildBattleConfig::MAX_FALG_CFG_NUM)
		{
			return -100;
		}

		CrossGuildBattleFlagCfg &scene_cfg = m_flag_cfgs[m_flag_num ++];

		if (!GetSubNodeValue(dataElement, "scene_id", scene_cfg.scene_id) || scene_cfg.scene_id <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "flag_id", scene_cfg.flag_id) || scene_cfg.flag_id <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "monster_x", scene_cfg.flush_pos.x) || scene_cfg.flush_pos.x <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "monster_y", scene_cfg.flush_pos.y) || scene_cfg.flush_pos.y <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "add_score_interval", scene_cfg.add_score_interval) || scene_cfg.add_score_interval <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "add_score_once", scene_cfg.add_score_once) || scene_cfg.add_score_once <= 0)
		{
			return -6;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossGuildBattleConfig::InitOwnRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int index = 0;
	while (NULL != dataElement)
	{
		if (index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
		{
			return -100;
		}
		
		CrossGuildBattleOwnRewardCfg &reward_cfg = m_own_reward_cfgs[index ++];

		{
			TiXmlElement *item_element = dataElement->FirstChildElement("server_reward_item");
			if (NULL == item_element)
			{
				return -1;
			}

			if (!reward_cfg.server_reward_item.ReadConfigNoCheck(item_element))
			{
				return -2;
			}
		}

		{
			TiXmlElement *item_element = dataElement->FirstChildElement("guild_reward_item");
			if (NULL == item_element)
			{
				return -3;
			}

			if (!reward_cfg.guild_reward_item.ReadConfigNoCheck(item_element))
			{
				return -4;
			}
		}

		if (!GetSubNodeValue(dataElement, "part_0", reward_cfg.part_0) || reward_cfg.part_0 < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "index_0", reward_cfg.index_0) || reward_cfg.index_0 < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "part_1", reward_cfg.part_1) || reward_cfg.part_1 < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "index_1", reward_cfg.index_1) || reward_cfg.index_1 < 0)
		{
			return -4;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossGuildBattleConfig::InitScoreRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	//int index = 0;
	int last_score = 0;

	while (NULL != dataElement)
	{
		//if (index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
		//{
		//	return -100;
		//}

		CrossGuildBattleScoreRewardCfg reward_cfg;

		if (!GetSubNodeValue(dataElement, "score", reward_cfg.score) || reward_cfg.score <= 0 || reward_cfg.score <= last_score)
		{
			return -1;
		}
		last_score = reward_cfg.score;

		if (!GetSubNodeValue(dataElement, "exp", reward_cfg.exp) || reward_cfg.exp < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "convert_credit", reward_cfg.convert_credit) || reward_cfg.convert_credit < 0)
		{
			return -20;
		}

		if (!GetSubNodeValue(dataElement, "cross_honor", reward_cfg.cross_honor) || reward_cfg.cross_honor < 0)
		{
			return -21;
		}

		{
			TiXmlElement *item_element = dataElement->FirstChildElement("reward_item");
			if (NULL == item_element)
			{
				return -3;
			}

			if (!reward_cfg.reward_item.ReadConfigNoCheck(item_element))
			{
				return -4;
			}
		}

		m_score_reward_vec.push_back(reward_cfg);

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int CrossGuildBattleConfig::InitTaskCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int scene_id = 0;
		if (!GetSubNodeValue(dataElement, "scene_id", scene_id) || scene_id <= 0)
		{
			return -1;
		}

		CrossGuildBattleTaskCfg cfg;
		cfg.scene_id = scene_id;

		if (!GetSubNodeValue(dataElement, "task_index", cfg.task_index) || cfg.task_index < 0 || cfg.task_index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "task_id", cfg.task_id) || cfg.task_id < 0 || cfg.task_id >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "task_type", cfg.task_type) || (cfg.task_type != 0 && cfg.task_type != 1))
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "task_param", cfg.task_param) || cfg.task_param < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "task_count", cfg.task_count) || cfg.task_count < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "reward_credit", cfg.reward_credit) || cfg.reward_credit < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "extra_credit", cfg.extra_credit) || cfg.extra_credit < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "cross_honor", cfg.cross_honor) || cfg.cross_honor < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "extra_cross_honor", cfg.extra_cross_honor) || cfg.extra_cross_honor < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "auto_complete_need_gold", cfg.auto_complete_need_gold) || cfg.auto_complete_need_gold <= 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "special_time_extra_credit", cfg.special_time_extra_credit) || cfg.special_time_extra_credit < 0)
		{
			return -14;
		}

		if (0 >= cfg.task_param && 0 >= cfg.task_count)
		{
			return -15;
		}

		if (m_task_cfg_map[scene_id].find(cfg.task_id) != m_task_cfg_map[scene_id].end())
		{
			return -16;
		}

		m_task_cfg_map[scene_id][cfg.task_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int CrossGuildBattleConfig::InitBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int boss_id = 0;
		if (!GetSubNodeValue(dataElement, "boss_id", boss_id) || boss_id <= 0)
		{
			return -1;
		}

		if (m_boss_map.find(boss_id) != m_boss_map.end())
		{
			return -2;
		}

		CrossGuildBattleBossCfg cfg;
		cfg.boss_id = boss_id;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "born_x", cfg.born_pos.x) || cfg.born_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "born_y", cfg.born_pos.y) || cfg.born_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "kill_credit", cfg.kill_credit) || cfg.kill_credit < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "start_refresh_time", cfg.start_refresh_time) || cfg.start_refresh_time < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "end_refresh_time", cfg.end_refresh_time) || cfg.end_refresh_time < 0 || cfg.end_refresh_time <= cfg.start_refresh_time)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", cfg.refresh_interval) || cfg.refresh_interval <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "start_refresh_time1", cfg.start_refresh_time1) || cfg.start_refresh_time1 < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "end_refresh_time1", cfg.end_refresh_time1) || cfg.end_refresh_time1 < 0 || cfg.end_refresh_time1 <= cfg.start_refresh_time1)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval1", cfg.refresh_interval1) || cfg.refresh_interval1 <= 0)
		{
			return -12;
		}

		if (cfg.start_refresh_time1 < cfg.end_refresh_time)
		{
			return -13;
		}

		m_boss_map[boss_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}
	return 0;
}

int CrossGuildBattleConfig::InitMonsterConvertCreditCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -10000;
	}

	while (nullptr != dataElement)
	{
		unsigned short monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || monster_id <= 0)
		{
			return -1;
		}

		CrossGuildBattleMonsterCredit cfg;
		if (!GetSubNodeValue(dataElement, "convert_credit", cfg.credit) || cfg.credit <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "extra_credit", cfg.extra_credit) || cfg.extra_credit <= 0)
		{
			return -3;
		}

		if (!m_monster_convert_credit_cfg_map.insert(std::make_pair(monster_id, cfg)).second)
		{
			return -4;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossGuildBattleConfig::InitSpecialImgCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -10000;
	}

	while (nullptr != dataElement)
	{
		unsigned short monster_id = 0;
		if (!GetSubNodeValue(dataElement, "monster_id", monster_id) || monster_id <= 0)
		{
			return -1;
		}

		int wing_drop_rate = 0;
		if (!GetSubNodeValue(dataElement, "wing_drop_rate", wing_drop_rate) || wing_drop_rate <= 0)
		{
			return -2;
		}

		if (!m_special_img_cfg_map.insert(std::make_pair(monster_id, wing_drop_rate)).second)
		{
			return -3;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int CrossGuildBattleConfig::InitDropNumWeightCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -10000;
	}

	while (nullptr != dataElement)
	{
		CrossGuildBattleDropNumWeight drop_cfg;
		if (!GetSubNodeValue(dataElement, "drop_times", drop_cfg.drop_times) || drop_cfg.drop_times < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "weight", drop_cfg.weight) || drop_cfg.weight < 0)
		{
			return -2;
		}

		m_drop_total_weight += drop_cfg.weight;
		
		m_drop_weight_cfg_vec.push_back(drop_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	if (m_drop_total_weight <= 0)
	{
		return -3;
	}

	return 0;
}

CrossGuildBattleActivityOpenTimeInfo *CrossGuildBattleConfig::GetActivityOpenTimeInfo(int index)
{
	if (index >= 0 && index < m_activity_open_time_cfg_list_count && index < CROSS_PASTURE_OPEN_TIME_MAX_COUNT)
	{
		return &m_activity_open_time_cfg_list[index];
	}

	return NULL;
}

int CrossGuildBattleConfig::GetOpenActivityConfigList(CrossGuildBattleActivityOpenTimeInfo cfg_list[CROSS_PASTURE_OPEN_TIME_MAX_COUNT])
{
	memcpy(cfg_list, m_activity_open_time_cfg_list, sizeof(m_activity_open_time_cfg_list));
	return m_activity_open_time_cfg_list_count;
}

const CrossGuildBattleSceneCfg *CrossGuildBattleConfig::GetBattleSceneCfg(int scene_id)
{
	for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++ i)
	{
		if (m_scene_cfgs[i].scene_id == scene_id)
		{
			return &m_scene_cfgs[i];
		}
	}
	
	return NULL;
}

bool CrossGuildBattleConfig::IsCrossGuildBattleScene(int scene_id)
{
	for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
	{
		if (m_scene_cfgs[i].scene_id == scene_id)
		{
			return true;
		}
	}

	return false;
}

Posi CrossGuildBattleConfig::GetRandEnterPosBySceneID(int scene_id)
{
	int rand_index = RandomNum(CrossGuildBattleSceneCfg::ENTER_POS_COUNT);

	for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++i)
	{
		if (m_scene_cfgs[i].scene_id == scene_id)
		{
			return m_scene_cfgs[i].enter_pos_list[rand_index];
		}
	}

	return Posi(0, 0);
}

int CrossGuildBattleConfig::GetRandEnterPosByIndex(int index, Posi *pos)
{
	if (nullptr == pos)
	{
		return 0;
	}

	if (index < 0 || index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
	{
		return 0;
	}

	int rand_index = RandomNum(CrossGuildBattleSceneCfg::ENTER_POS_COUNT);
	*pos = m_scene_cfgs[index].enter_pos_list[rand_index];

	return m_scene_cfgs[index].scene_id;
}

void CrossGuildBattleConfig::GetGuildBattleSceneIdList(int scene_id_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM])
{
	for (int i = 0; i < CROSS_GUILDBATTLE_MAX_SCENE_NUM; ++ i)
	{
		scene_id_list[i] = m_scene_cfgs[i].scene_id;
	}
}

void CrossGuildBattleConfig::GetFlagIdList(int scene_id, int flag_id_list[CROSS_GUILDBATTLE_MAX_FLAG_IN_SCENE])
{
	int num = 0;
	for (int i = 0; i < m_flag_num && i < CrossGuildBattleConfig::MAX_FALG_CFG_NUM; ++ i)
	{
		if (m_flag_cfgs[i].scene_id == scene_id && num < CROSS_GUILDBATTLE_MAX_FLAG_IN_SCENE)
		{
			flag_id_list[num ++] = m_flag_cfgs[i].flag_id;
		}
	}
}

const CrossGuildBattleFlagCfg *CrossGuildBattleConfig::GetFlagCfg(int scene_id, int flag_id)
{
	for (int i = 0; i < m_flag_num && i < CrossGuildBattleConfig::MAX_FALG_CFG_NUM; ++ i)
	{
		if (m_flag_cfgs[i].scene_id == scene_id && m_flag_cfgs[i].flag_id == flag_id)
		{
			return &m_flag_cfgs[i];
		}
	}

	return NULL;
}

bool CrossGuildBattleConfig::IsFlag(int flag_id)
{
	for (int i = 0; i < m_flag_num && i < CrossGuildBattleConfig::MAX_FALG_CFG_NUM; ++i)
	{
		if (m_flag_cfgs[i].flag_id == flag_id)
		{
			return true;
		}
	}

	return false;
}

const CrossGuildBattleScoreRewardCfg *CrossGuildBattleConfig::GetScoreRewardCfg(int old_score, int new_score)
{
	if (old_score >= new_score)
	{
		return NULL;
	}

	ScoreRewardVec::iterator iter = m_score_reward_vec.begin();
	for (; m_score_reward_vec.end() != iter; ++ iter)
	{
		if (old_score < iter->score && new_score >= iter->score)
		{
			return &(*iter);
		}
	}

	return NULL;
}

const CrossGuildBattleOwnRewardCfg *CrossGuildBattleConfig::GetOwnServerRewardCfg(int index)
{
	if (index < 0 || index >= CROSS_GUILDBATTLE_MAX_SCENE_NUM)
	{
		return NULL;
	}

	return &m_own_reward_cfgs[index];
}

bool CrossGuildBattleConfig::DayTimeFormatInvalid(int day_time)
{
	int hour = day_time / 100;
	int minute = day_time % 100;

	return (hour < 0 || hour >= 24 || minute < 0 || minute >= 60);
}

const CrossGuildBattleTaskCfg *CrossGuildBattleConfig::GetGuildBattleTaskCfg(int scend_id, int task_id)
{
	if (m_task_cfg_map.find(scend_id) == m_task_cfg_map.end()) return NULL;

	if (m_task_cfg_map[scend_id].find(task_id) == m_task_cfg_map[scend_id].end()) return NULL;

	return &m_task_cfg_map[scend_id][task_id];
}

const CrossGuildBattleBossCfg *CrossGuildBattleConfig::GetGuildBattleBossCfg(int boss_id)
{
	if (m_boss_map.find(boss_id) == m_boss_map.end()) return NULL;

	return &m_boss_map[boss_id];
}

const CrossGuildBattleMonsterCredit * CrossGuildBattleConfig::GetMonsterConvertCreditCfg(unsigned short monster_id)
{
	auto iter = m_monster_convert_credit_cfg_map.find(monster_id);
	if (iter != m_monster_convert_credit_cfg_map.end())
	{
		return &(iter->second);
	}

	return nullptr;
}

int CrossGuildBattleConfig::GetSpecialImgDropRate(unsigned short monster_id)
{
	auto iter = m_special_img_cfg_map.find(monster_id);
	if (iter != m_special_img_cfg_map.end())
	{
		return iter->second;
	}

	return 0;
}

int CrossGuildBattleConfig::GetRandDropWingNum()
{
	if (m_drop_total_weight <= 0)
	{
		return 1;
	}

	int rand_weight = RandomNum(0, m_drop_total_weight);
	for (const auto &cfg : m_drop_weight_cfg_vec)
	{
		if (rand_weight < cfg.weight)
		{
			return cfg.drop_times;
		}

		rand_weight -= cfg.weight;
	}

	return 1;
}

bool CrossGuildBattleConfig::CheckWarning(int old_percent, int now_percent, int *warning_percent)
{
	for (int i = 0; i < WARNING_HP_LIST_LEN; ++i)
	{
		if (old_percent >= m_warning_percent_list[i] && now_percent < m_warning_percent_list[i])
		{
			if (nullptr != warning_percent) *warning_percent = m_warning_percent_list[i];
			return true;
		}
	}

	return false;
}

