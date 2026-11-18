#include "crossminingconfig.hpp"
#include "servercommon/configcommon.h"

CrossMiningConfig::CrossMiningConfig() : m_activity_open_time_cfg_list_count(0), m_mining_combo_cfg_count(0), m_score_reward_cfg_count(0), 
	m_exchange_cfg_count(0), m_monsterdrop_cfg_count(0)
{
}

CrossMiningConfig::~CrossMiningConfig()
{

}

CrossMiningConfig & CrossMiningConfig::Instance()
{
	static CrossMiningConfig instance;
	return instance;
}

bool CrossMiningConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = { 0 };
	
	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(errinfo, "%s load MiningCfg fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + "xml root node error";
		return false;
	}


	{
		// 其他配置
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = path + ": xml node error in [config->other]";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 活动开启时间配置
		TiXmlElement *open_time_list_element = RootElement->FirstChildElement("activity_open_time");
		if (NULL == open_time_list_element)
		{
			sprintf(errinfo, "%s:xml node error in node [config->activity_open_time]", path.c_str());
			*err = errinfo;
			return false;
		}

		iRet = this->InitActivityOpenTimeCfg(open_time_list_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitActivityOpenTimeCfg fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 采集物配置
		TiXmlElement *rank_element = RootElement->FirstChildElement("gather_cfg");
		if (NULL == rank_element)
		{
			*err = path + ": xml node error in [config->gather_cfg]";
			return false;
		}

		iRet = this->InitGatherCfg(rank_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitGatherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 采集物坐标配置
		TiXmlElement *open_time_list_element = RootElement->FirstChildElement("gather_pos");
		if (NULL == open_time_list_element)
		{
			sprintf(errinfo, "%s:xml node error in node [config->gather_pos]", path.c_str());
			*err = errinfo;
			return false;
		}

		iRet = this->InitGatherPosCfg(open_time_list_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitGatherPosCfg fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 区域积分奖励
		TiXmlElement *open_time_list_element = RootElement->FirstChildElement("area_score_cfg");
		if (NULL == open_time_list_element)
		{
			sprintf(errinfo, "%s:xml node error in node [config->area_score_cfg]", path.c_str());
			*err = errinfo;
			return false;
		}

		iRet = this->InitAreaRewardCfg(open_time_list_element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s InitAreaRewardCfg fail %d ", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 挖矿奖励配置
		TiXmlElement *reward_element = RootElement->FirstChildElement("mining_reward_cfg");
		if (NULL == reward_element)
		{
			*err = path + ": xml node error in [config->mining_reward_cfg]";
			return false;
		}

		iRet = this->InitMiningRewardCfg(reward_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 连击奖励配置
		TiXmlElement *combo_reward_element = RootElement->FirstChildElement("combo_reward_cfg");
		if (NULL == combo_reward_element)
		{
			*err = path + ": xml node error in [config->combo_reward_cfg]";
			return false;
		}

		iRet = this->InitComboCfg(combo_reward_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitComboCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 矿石偷取概率
		TiXmlElement *combo_reward_element = RootElement->FirstChildElement("mine_cfg");
		if (NULL == combo_reward_element)
		{
			*err = path + ": xml node error in [config->mine_cfg]";
			return false;
		}

		iRet = this->InitMineCfg(combo_reward_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMineCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 积分奖励配置
		TiXmlElement *rank_element = RootElement->FirstChildElement("score_reward");
		if (NULL == rank_element)
		{
			*err = path + ": xml node error in [config->score_reward]";
			return false;
		}

		iRet = this->InitScoreRewardCfg(rank_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitScoreRewardCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 兑换配置
		TiXmlElement *rank_element = RootElement->FirstChildElement("exchange");
		if (NULL == rank_element)
		{
			*err = path + ": xml node error in [config->exchange]";
			return false;
		}

		iRet = this->InitExchangeCfg(rank_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitExchangeCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 传闻配置
		TiXmlElement *element = RootElement->FirstChildElement("broadcast_cfg");
		if (NULL == element)
		{
			*err = path + ": xml node error in [config->broadcast_cfg]";
			return false;
		}

		iRet = this->InitBroadcastCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitBroadcastCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	//{
	//	// 怪物掉落
	//	TiXmlElement *rank_element = RootElement->FirstChildElement("monster_drop");
	//	if (NULL == rank_element)
	//	{
	//		*err = path + ": xml node error in [config->monster_drop]";
	//		return false;
	//	}

	//	iRet = this->InitMonsterDropCfg(rank_element);
	//	if (iRet)
	//	{
	//		sprintf(errinfo, "%s: InitMonsterDropCfg failed %d", path.c_str(), iRet);
	//		*err = errinfo;
	//		return false;
	//	}
	//}

	return true;
}

int CrossMiningConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int is_open = 0;
	if (!GetSubNodeValue(data_element, "is_open", is_open))
	{
		return -1;
	}
	m_other_cfg.is_open = (is_open != 0);

	if (!GetSubNodeValue(data_element, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -1001;
	}

	//if (!GetSubNodeValue(data_element, "gather_id", m_other_cfg.gather_id) || m_other_cfg.gather_id <= 0)
	//{
	//	return -2;
	//}

	//if (!GetSubNodeValue(data_element, "gather_num", m_other_cfg.gather_num) || m_other_cfg.gather_num <= 0)
	//{
	//	return -3;
	//}

	//if (!GetSubNodeValue(data_element, "gather_times", m_other_cfg.gather_times) || m_other_cfg.gather_times <= 0)
	//{
	//	return -4;
	//}

	//if (!GetSubNodeValue(data_element, "gather_disappear", m_other_cfg.gather_disappear) || m_other_cfg.gather_disappear < 0)
	//{
	//	return -5;
	//}

	//if (!GetSubNodeValue(data_element, "gather_refresh_interval", m_other_cfg.gather_refresh_interval) || m_other_cfg.gather_refresh_interval <= 0)
	//{
	//	return -6;
	//}

	//if (!GetSubNodeValue(data_element, "auto_mining_need_gold", m_other_cfg.auto_mining_need_gold) || m_other_cfg.auto_mining_need_gold <= 0)
	//{
	//	return -1002;
	//}

	if (!GetSubNodeValue(data_element, "relive_pos_x", m_other_cfg.realive_pos.x) || m_other_cfg.realive_pos.x <= 0)
	{
		return -1003;
	}

	if (!GetSubNodeValue(data_element, "relive_pos_y", m_other_cfg.realive_pos.y) || m_other_cfg.realive_pos.y <= 0)
	{
		return -1004;
	}

	if (!GetSubNodeValue(data_element, "role_activity_interval_s", m_other_cfg.role_activity_interval_s) || m_other_cfg.role_activity_interval_s <= 0)
	{
		return -1101;
	}


	if (!GetSubNodeValue(data_element, "role_waiting_time_s", m_other_cfg.role_waiting_time_s) || m_other_cfg.role_waiting_time_s < 0)
	{
		return -1102;
	}

	if (!GetSubNodeValue(data_element, "per_turn_wait_time_s", m_other_cfg.per_turn_wait_time_s) || m_other_cfg.per_turn_wait_time_s < 0)
	{
		return -1103;
	}

	if (!GetSubNodeValue(data_element, "per_turn_interval_s", m_other_cfg.per_turn_interval_s) || m_other_cfg.per_turn_interval_s <= 0)
	{
		return -1104;
	}

	if (!GetSubNodeValue(data_element, "mining_times", m_other_cfg.free_mining_times) || m_other_cfg.free_mining_times <= 0)
	{
		return -1105;
	}

	if (!GetSubNodeValue(data_element, "rank_title_id", m_other_cfg.rank_title_id) || m_other_cfg.rank_title_id < 0)
	{
		return -1106;
	}

	//if (!GetSubNodeValue(data_element, "gather_pos_offset_range", m_other_cfg.gather_pos_offset_range) || m_other_cfg.gather_pos_offset_range < 0)
	//{
	//	return -1106;
	//}

	if (!GetSubNodeValue(data_element, "rank_title_item_id", m_other_cfg.rank_title_item_id) || m_other_cfg.rank_title_item_id <= 0)
	{
		return -1107;
	}

	if (!GetSubNodeValue(data_element, "skill_limit_times", m_other_cfg.rank_title_item_id) || m_other_cfg.rank_title_item_id <= 0)
	{
		return -1108;
	}

	if (!GetSubNodeValue(data_element, "skill_cd", m_other_cfg.skill_cd) || m_other_cfg.skill_cd <= 0)
	{
		return -1109;
	}

	if (!GetSubNodeValue(data_element, "skill_duration_time", m_other_cfg.skill_duration_time) || m_other_cfg.skill_duration_time <= 0)
	{
		return -1110;
	}

	if (!GetSubNodeValue(data_element, "skill_distance", m_other_cfg.skill_distance) || m_other_cfg.skill_distance <= 0)
	{
		return -1111;
	}

	if (!GetSubNodeValue(data_element, "skill_limit_times", m_other_cfg.skill_limit_times) || m_other_cfg.skill_limit_times <= 0)
	{
		return -1112;
	}

	if (!GetSubNodeValue(data_element, "buy_buff_cost", m_other_cfg.buy_buff_cost) || m_other_cfg.buy_buff_cost <= 0)
	{
		return -1113;
	}

	if (!GetSubNodeValue(data_element, "buy_buff_limit", m_other_cfg.buy_buff_limit) || m_other_cfg.buy_buff_limit <= 0)
	{
		return -1114;
	}

	if (!GetSubNodeValue(data_element, "buff_duration_time", m_other_cfg.buff_duration_time) || m_other_cfg.buff_duration_time <= 0)
	{
		return -1115;
	}

	return 0;
}

int CrossMiningConfig::InitActivityOpenTimeCfg(TiXmlElement *RootElement)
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

	int pre_activity_week_day = 0;
	int pre_activity_end_time = 0;
	m_activity_open_time_cfg_list_count = 0;

	while (NULL != dataElement)
	{
		if (m_activity_open_time_cfg_list_count >= CROSS_PASTURE_OPEN_TIME_MAX_COUNT)
		{
			return -1;
		}

		CrossMiningActivityOpenTimeInfo &open_cfg = m_activity_open_time_cfg_list[m_activity_open_time_cfg_list_count];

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

int CrossMiningConfig::InitGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	while (NULL != data_element)
	{
		int gather_id = 0;
		if (!GetSubNodeValue(data_element, "gather_id", gather_id) || gather_id <= 0)
		{
			return -1;
		}

		CrossMiningGatherCfg cfg;
		cfg.gather_id = gather_id;
		if (!GetSubNodeValue(data_element, "gather_num", cfg.gather_num) || cfg.gather_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "gather_refresh_interval", cfg.gather_refresh_interval) || cfg.gather_refresh_interval <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gather_disappear", cfg.gather_disappear) || cfg.gather_disappear < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "extra_reward_times", cfg.extra_reward_times) || cfg.extra_reward_times < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "monster_id", cfg.monster_id) || cfg.monster_id <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "box_num", cfg.box_num) || cfg.box_num < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "box_pos_range", cfg.box_pos_range) || cfg.box_pos_range <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "box_gather_id", cfg.box_gather_id) || cfg.box_gather_id <= 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "box_gather_time", cfg.box_gather_time) || cfg.box_gather_time <= 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "gather_time", cfg.gather_time) || cfg.gather_time <= 0)
		{
			return -12;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("box_reward_item");
		if (nullptr == item_element)
		{
			return -13;
		}

		if (!cfg.box_reward_item.ReadConfigNoCheck(item_element))
		{
			return -14;
		}

		if (!m_gather_cfg_map.insert(std::make_pair(gather_id, cfg)).second)
		{
			return -15;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitGatherPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	Posi pos;

	while (NULL != data_element)
	{
		int gather_id = 0;
		if (!GetSubNodeValue(data_element, "gather_id", gather_id) || gather_id <= 0)
		{
			return -100;
		}

		auto iter = m_gather_cfg_map.find(gather_id);
		if (iter == m_gather_cfg_map.end())
		{
			return -101;
		}

		if (!GetSubNodeValue(data_element, "pos_x", pos.x) || pos.x <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "pos_y", pos.y) || pos.y <= 0)
		{
			return -2;
		}

		iter->second.gather_pos_vec.push_back(pos);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitAreaRewardCfg(TiXmlElement *RootElement)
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

	int area_index = 0;	

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "area_index", area_index) || area_index < 0 || area_index >= CROSS_MINING_AREA_TYPE_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "area_score", m_mining_area_cfg_list[area_index].reward_score) || m_mining_area_cfg_list[area_index].reward_score <= 0)
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitMiningRewardCfg(TiXmlElement *RootElement)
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

	int area_index = 0;
	int seq = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "area_index", area_index) || area_index < 0 || area_index >= CROSS_MINING_AREA_TYPE_MAX)
		{
			return -1;
		}

		CrossMiningAreaCfg& area_cfg = m_mining_area_cfg_list[area_index];

		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= CROSS_MINING_AREA_REWARD_CFG_MAX_NUM
			|| seq != area_cfg.reward_cfg_count)
		{
			return -2;
		}

		area_cfg.reward_cfg_list[seq].seq = seq;

		CrossMiningAreaCfg::RewardConfig &reward_cfg = area_cfg.reward_cfg_list[seq];
		if (!GetSubNodeValue(data_element, "weight", reward_cfg.weight) || reward_cfg.weight <= 0)
		{
			return -3;
		}
		area_cfg.total_weight += reward_cfg.weight;

		if (!GetSubNodeValue(data_element, "event_type", reward_cfg.evnet_type) || reward_cfg.evnet_type < 0 || reward_cfg.evnet_type >= CROSS_MINING_EVENT_TYPE_MAX)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "event_param1", reward_cfg.param_1) || reward_cfg.param_1 < 0)
		{
			return -7;
		}

		if (CROSS_MINING_EVENT_TYPE_REWARD_MINE == reward_cfg.evnet_type && (reward_cfg.param_1 < CROSS_MINING_MINE_TYPE_BRASS || reward_cfg.param_1 >= CROSS_MINING_MINE_TYPE_MAX))
		{
			return -70;
		}

		if (!GetSubNodeValue(data_element, "event_param2", reward_cfg.param_2) || reward_cfg.param_2 < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "event_param3", reward_cfg.param_3) || reward_cfg.param_3 < 0)
		{
			return -9;
		}

		int can_extra_reward = 0;
		if (!GetSubNodeValue(data_element, "can_extre_reward", can_extra_reward))
		{
			return -10;
		}

		reward_cfg.can_extra_reward = can_extra_reward > 0;

		++area_cfg.reward_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	for (int i = 0; i < CROSS_MINING_AREA_TYPE_MAX; ++i)
	{
		if (m_mining_area_cfg_list[i].total_weight <= 0)
		{
			return -10;
		}
	}

	return 0;
}

int CrossMiningConfig::InitComboCfg(TiXmlElement *RootElement)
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

	m_mining_combo_cfg_count = 0;
	int last_combo_cfg_times = 0;
	int seq = 0;

	while (NULL != data_element)
	{
		if (m_mining_combo_cfg_count >= CROSS_MINING_COMBO_CFG_MAX_NUM)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= CROSS_MINING_COMBO_CFG_MAX_NUM
			|| seq != m_mining_combo_cfg_count)
		{
			return -2;
		}

		CrossMiningComboCfg &combo_cfg = m_mining_combo_cfg_list[seq];
		combo_cfg.seq = seq;

		if (!GetSubNodeValue(data_element, "combo_times", combo_cfg.combo_times) || combo_cfg.combo_times <= 0 || combo_cfg.combo_times <= last_combo_cfg_times)
		{
			return -3;
		}
		last_combo_cfg_times = combo_cfg.combo_times;

		if (!GetSubNodeValue(data_element, "reward_score", combo_cfg.reward_score) || combo_cfg.reward_score <= 0)
		{
			return -4;
		}

		++m_mining_combo_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitScoreRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_score_reward_cfg_count = 0;
	int last_need_score = 0;
	int seq = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= CROSS_MINING_SCORE_REWARD_CFG_MAX_NUM
			|| seq != m_score_reward_cfg_count)
		{
			return -1;
		}

		CrossMiningScoreRewardCfg &cfg = m_score_reward_cfg_list[seq];
		cfg.seq = seq;

		if (!GetSubNodeValue(data_element, "need_score", cfg.need_score) || cfg.need_score <= last_need_score)
		{
			return -2;
		}
		last_need_score = cfg.need_score;

		int item_count = ItemConfigData::ReadConfigListNoCheck(data_element, std::string("reward_item"), cfg.reward_item, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -10 + item_count;
		}

		if (!GetSubNodeValue(data_element, "exp", cfg.exp) || cfg.exp < 0)
		{
			return -5;
		}

		++m_score_reward_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitExchangeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_exchange_cfg_count = 0;
	char tmp_str[64] = { 0 };

	while (NULL != data_element)
	{
		if (m_exchange_cfg_count >= CROSS_MINING_EXCHANGE_CFG_MAX_NUM)
		{
			return -1;
		}

		CrossMiningExchangeCfg &cfg = m_exchange_cfg_list[m_exchange_cfg_count];

		if (!GetSubNodeValue(data_element, "seq", cfg.seq) || cfg.seq != m_exchange_cfg_count)
		{
			return -100;
		}

		bool is_all_zero = true;
		for (int i = CROSS_MINING_MINE_TYPE_BRASS; i < CROSS_MINING_MINE_TYPE_MAX; ++i)
		{
			sprintf(tmp_str, "mine_type_%d", i);
			if (!GetSubNodeValue(data_element, tmp_str, cfg.mine_type_num[i]) || cfg.mine_type_num[i] < 0)
			{
				return -2;
			}

			if (cfg.mine_type_num[i] > 0)
			{
				is_all_zero = false;
			}
		}

		if (is_all_zero)
		{
			return -200;
		}

		if (!GetSubNodeValue(data_element, "reward_score", cfg.reward_score) || cfg.reward_score < 0)
		{
			return -3;
		}

		TiXmlElement *reward_item_element = data_element->FirstChildElement("reward_item");
		if (nullptr == reward_item_element)
		{
			return -4;
		}

		if (!cfg.reward_item.ReadConfigNoCheck(reward_item_element))
		{
			return -5;
		}

		++m_exchange_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitMonsterDropCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	m_monsterdrop_cfg_count = 0;
	char tmp_str[64] = { 0 };

	while (NULL != data_element)
	{
		if (m_monsterdrop_cfg_count >= CROSS_MINING_MONSTER__DROP__CFG_NUM)
		{
			return -1;
		}

		CrossMiningMonsterDropConfig &cfg = m_monster_drop_cfg_list[m_monsterdrop_cfg_count];

		if (!GetSubNodeValue(data_element, "monster_id", cfg.monster_id) || cfg.monster_id <= 0)
		{
			return -100;
		}

		for (int i = 0; i < CrossMiningMonsterDropConfig::MAX_DROP_MINE_COUNT; ++i)
		{
			sprintf(tmp_str, "mine_%d_type", i);
			if (!GetSubNodeValue(data_element, tmp_str, cfg.mine_list[i].mine_type))
			{
				return -2;
			}

			sprintf(tmp_str, "mine_%d_num", i);
			if (!GetSubNodeValue(data_element, tmp_str, cfg.mine_list[i].mine_num) || cfg.mine_list[i].mine_num < 0)
			{
				return -3;
			}

			if (cfg.mine_list[i].mine_type >= CROSS_MINING_MINE_TYPE_BRASS && cfg.mine_list[i].mine_type < CROSS_MINING_MINE_TYPE_MAX)
			{
				++cfg.mine_count;
			}
			else
			{
				break;
			}
		}

		++m_monsterdrop_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitMineCfg(TiXmlElement *RootElement)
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

	int mine_type = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "mine_type", mine_type) || mine_type < 0 || mine_type >= CROSS_MINING_MINE_TYPE_MAX)
		{
			return -1;
		}

		CrossMiningMineCfg &mine_cfg = m_mine_cfg_list[mine_type];
		mine_cfg.mine_type = mine_type;

		if (!GetSubNodeValue(data_element, "weight", mine_cfg.be_steal_weight) || mine_cfg.be_steal_weight < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "score", mine_cfg.reward_score) || mine_cfg.reward_score < 0)
		{
			return -3;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CrossMiningConfig::InitBroadcastCfg(TiXmlElement *RootElement)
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

	while (NULL != data_element)
	{
		unsigned int interval = 0;
		if (!GetSubNodeValue(data_element, "interval", interval) || interval < 0)
		{
			return -1;
		}

		m_broadcast_interval_vec.push_back(interval);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

CrossMiningActivityOpenTimeInfo *CrossMiningConfig::GetActivityOpenTimeInfo(int index)
{
	if (index >= 0 && index < m_activity_open_time_cfg_list_count && index < CROSS_PASTURE_OPEN_TIME_MAX_COUNT)
	{
		return &m_activity_open_time_cfg_list[index];
	}

	return NULL;
}


CrossMiningActivityOpenTimeInfo * CrossMiningConfig::GetActivityOpenTimeInfoByWeek(int week)
{
	for (int i = 0; i < m_activity_open_time_cfg_list_count; ++i)
	{
		auto cfg = this->GetActivityOpenTimeInfo(i);
		if (cfg && cfg->activity_week_day == week)
		{
			return cfg;
		}
	}
	return nullptr;
}

int CrossMiningConfig::GetOpenActivityConfigList(CrossMiningActivityOpenTimeInfo cfg_list[CROSS_PASTURE_OPEN_TIME_MAX_COUNT]) const
{
	memcpy(cfg_list, m_activity_open_time_cfg_list, sizeof(m_activity_open_time_cfg_list));
	return m_activity_open_time_cfg_list_count;
}

CrossMiningGatherCfg * CrossMiningConfig::GetGatherCfg(int gather_id)
{
	auto iter = m_gather_cfg_map.find(gather_id);
	if (iter != m_gather_cfg_map.end())
	{
		return &iter->second;
	}

	return nullptr;
}

bool CrossMiningConfig::GetBoxRandomPos(Scene *scene, Posi curr_pos, int offset, int *get_idx, Posi *get_pos)
{
	if (NULL == scene || NULL == get_idx || NULL == get_pos)
	{
		return false;
	}

	// 位置偏移
	static Posi POS_OFFSET_LIST[] = {
		Posi(0, 0),   Posi(-1, 0),  Posi(-1, -1), Posi(0, -1),  Posi(1, -1),  Posi(1, 0),   Posi(1, 1),   Posi(0, 1),   Posi(-1, 1),
		Posi(-1, -2), Posi(0, -2),  Posi(1, -2),  Posi(2, -2),  Posi(2, -1),  Posi(2, 0),   Posi(2, 1),   Posi(2, 2),   Posi(1, 2),
		Posi(0, 2),   Posi(-1, 2),  Posi(-2, 2),  Posi(-2, 1),  Posi(-2, 0),  Posi(-2, -1), Posi(-2, -2), Posi(-2, -3), Posi(-1, -3),
		Posi(0, -3),  Posi(1, -3),  Posi(2, -3),  Posi(3, -3),  Posi(3, -2),  Posi(3, -1),  Posi(3, 0),   Posi(3, 1),   Posi(3, 2),
		Posi(3, 3),   Posi(2, 3),   Posi(1, 3),   Posi(0, 3),   Posi(-1, 3),  Posi(-2, 3),  Posi(-3, 3),  Posi(-3, 2),  Posi(-3, 1),
		Posi(-3, 0),  Posi(-3, -1), Posi(-3, -2), Posi(-3, -3), Posi(-3, -4), Posi(-2, -4), Posi(-1, -4), Posi(0, -4),  Posi(1, -4),
		Posi(2, -4),  Posi(3, -4),  Posi(4, -4),  Posi(4, -3),  Posi(4, -2),  Posi(4, -1),  Posi(4, 0),   Posi(4, 1),   Posi(4, 2),
		Posi(4, 3),   Posi(4, 4),   Posi(3, 4),   Posi(2, 4),   Posi(1, 4),   Posi(0, 4),   Posi(-1, 4),  Posi(-2, 4),  Posi(-3, 4),
		Posi(-4, 4),  Posi(-4, 3),  Posi(-4, 2),  Posi(-4, 1),  Posi(-4, 0),  Posi(-4, -1), Posi(-4, -2), Posi(-4, 3),  Posi(-4, -4)
	};

	static int MAX_POS_COUNT = sizeof(POS_OFFSET_LIST) / sizeof(POS_OFFSET_LIST[0]);

	static bool is_init = false;
	if (!is_init)
	{
		is_init = true;
		for (int i = 0; i < MAX_POS_COUNT; i++)
		{
			POS_OFFSET_LIST[i].x *= offset;
			POS_OFFSET_LIST[i].y *= offset;
		}
	}

	*get_idx = (*get_idx) % MAX_POS_COUNT;
	get_pos->x = curr_pos.x + POS_OFFSET_LIST[*get_idx].x;
	get_pos->y = curr_pos.y + POS_OFFSET_LIST[*get_idx].y;
	(*get_idx)++;

	return true;
}

const CrossMiningGatherCfg * CrossMiningConfig::GetGatherCfgByMonsterID(int monster_id)
{
	for (const auto &cfg : m_gather_cfg_map)
	{
		if (cfg.second.monster_id == monster_id)
		{
			return &cfg.second;
		}
	}

	return nullptr;
}

bool CrossMiningConfig::DayTimeFormatInvalid(int day_time)
{
	int hour = day_time / 100;
	int minute = day_time % 100;

	return (hour < 0 || hour >= 24 || minute < 0 || minute >= 60);
}

const int CrossMiningConfig::GetAreaScore(int area_index)
{
	if (area_index < 0 || area_index >= CROSS_MINING_AREA_TYPE_MAX)
	{
		return 0;
	}

	return m_mining_area_cfg_list[area_index].reward_score;
	
}

const CrossMiningAreaCfg::RewardConfig * CrossMiningConfig::GetMiningRewardCfg(int area_index)
{
	if (area_index < 0 || area_index >= CROSS_MINING_AREA_TYPE_MAX)
	{
		return nullptr;
	}

	CrossMiningAreaCfg& area_cfg = m_mining_area_cfg_list[area_index];

	int rand_val = RandomNum(area_cfg.total_weight);
	for (int i = 0; i < area_cfg.reward_cfg_count && i < CROSS_MINING_AREA_REWARD_CFG_MAX_NUM; ++i)
	{
		if (rand_val < area_cfg.reward_cfg_list[i].weight)
		{
			return &area_cfg.reward_cfg_list[i];
		}

		rand_val -= area_cfg.reward_cfg_list[i].weight;
	}

	return nullptr;
}

const CrossMiningAreaCfg::RewardConfig * CrossMiningConfig::GmGetMiningRewardCfg(int area_index, int event_type)
{
	if (area_index < 0 || area_index >= CROSS_MINING_AREA_TYPE_MAX)
	{
		return nullptr;
	}

	CrossMiningAreaCfg& area_cfg = m_mining_area_cfg_list[area_index];

	// 先在区域内找
	for (int i = 0; i < area_cfg.reward_cfg_count && i < CROSS_MINING_AREA_REWARD_CFG_MAX_NUM; ++i)
	{
		if (event_type == area_cfg.reward_cfg_list[i].evnet_type)
		{
			return &area_cfg.reward_cfg_list[i];
		}
	}

	// 找不到才在区域外找
	for (const auto &cfg : m_mining_area_cfg_list)
	{
		for (int i = 0; i < cfg.reward_cfg_count && i < CROSS_MINING_AREA_REWARD_CFG_MAX_NUM; ++i)
		{
			if (event_type == cfg.reward_cfg_list[i].evnet_type)
			{
				return &cfg.reward_cfg_list[i];
			}
		}
	}

	return nullptr;
}

const CrossMiningMineCfg * CrossMiningConfig::GetMineCfg(int mine_type)
{
	if (mine_type < 0 || mine_type >= CROSS_MINING_MINE_TYPE_MAX)
	{
		return nullptr;
	}

	if (m_mine_cfg_list[mine_type].mine_type != mine_type)
	{
		return nullptr;
	}

	return &m_mine_cfg_list[mine_type];
}

const int CrossMiningConfig::GetRandomStealMineType(int(&own_list)[CROSS_MINING_MINE_TYPE_MAX])
{
	int real_total_weight = 0;

	for (int i = 0; i < CROSS_MINING_MINE_TYPE_MAX; ++i)
	{
		if (m_mine_cfg_list[i].be_steal_weight > 0 && own_list[i] > 0)
		{
			real_total_weight += m_mine_cfg_list[i].be_steal_weight;
		}
	}

	if (real_total_weight > 0)
	{
		int rand_val = RandomNum(real_total_weight);
		for (int i = 0; i < CROSS_MINING_MINE_TYPE_MAX; ++i)
		{
			if (rand_val < m_mine_cfg_list[i].be_steal_weight && own_list[i] > 0)
			{
				return i;
			}

			rand_val -= m_mine_cfg_list[i].be_steal_weight;
		}
	}

	return -1;
}

const CrossMiningComboCfg * CrossMiningConfig::GetMiningComboRewardCfg(int combo_times)
{
	for (int i = m_mining_combo_cfg_count - 1; i >= 0 && i < CROSS_MINING_COMBO_CFG_MAX_NUM; --i)
	{
		if (combo_times >= m_mining_combo_cfg_list[i].combo_times)
		{
			return &m_mining_combo_cfg_list[i];
		}
	}

	return nullptr;
}

const CrossMiningScoreRewardCfg * CrossMiningConfig::GetMiningScoreRewardCfg(int seq)
{
	if (seq < 0 || seq >= m_score_reward_cfg_count || seq >= CROSS_MINING_SCORE_REWARD_CFG_MAX_NUM)
	{
		return nullptr;
	}

	if (m_score_reward_cfg_list[seq].seq != seq)
	{
		return nullptr;
	}

	return &m_score_reward_cfg_list[seq];
}

const CrossMiningExchangeCfg * CrossMiningConfig::GetMiningExchangeCfg(int seq)
{
	if (seq < 0 || seq >= m_exchange_cfg_count || seq >= CROSS_MINING_EXCHANGE_CFG_MAX_NUM)
	{
		return nullptr;
	}

	if (m_exchange_cfg_list[seq].seq != seq)
	{
		return nullptr;
	}

	return &m_exchange_cfg_list[seq];
}

const CrossMiningMonsterDropConfig * CrossMiningConfig::GetMonsterDropCfg(int monster_id) const
{
	for (int i = 0; i < m_monsterdrop_cfg_count && i < CROSS_MINING_MONSTER__DROP__CFG_NUM; ++i)
	{
		if (m_monster_drop_cfg_list[i].monster_id == monster_id)
		{
			return &m_monster_drop_cfg_list[i];
		}
	}

	return nullptr;
}

unsigned int CrossMiningConfig::GetBroadCastInterval(int index)
{
	if (index < 0 || index >= static_cast<int>(m_broadcast_interval_vec.size()))
	{
		return 0;
	}

	return m_broadcast_interval_vec[index];
}
