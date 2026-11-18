
#include "chongzhiconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "world.h"
#include "config/sharedconfig/sharedconfig.h"

ChongzhiConfig::ChongzhiConfig() : m_reward_count(0), m_daily_chongzhi_min_chongzhi(0), m_first_chongzhi_max_count(0),
	m_daily_chongzhi_times_max_day(0)
{
}

ChongzhiConfig::~ChongzhiConfig()
{

}

bool ChongzhiConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load ChongzhiConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 充值奖励
		TiXmlElement *rwd_element = RootElement->FirstChildElement("reward");
		if (NULL == rwd_element)
		{
			*err = configname + ": no [reward].";
			return false;
		}

		iRet = this->InitChongzhiCfg(rwd_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitChongzhiCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 其他配置
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 特殊首冲奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("special_chongzhi_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [special_chongzhi_reward].";
			return false;
		}

		iRet = this->InitSpecialFirstRechargeCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSpecialFirstRechargeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日首冲奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_fisrt_chongzhi_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [daily_fisrt_chongzhi_reward].";
			return false;
		}

		iRet = this->InitDailyFirstRechargeRewardCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyFirstRechargeRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日累冲阶段
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_total_chongzhi_stage");
		if (NULL == root_element)
		{
			*err = configname + ": no [daily_total_chongzhi_stage].";
			return false;
		}

		iRet = this->InitDailyTotalStageCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyTotalStageCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日累冲奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_total_chongzhi_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [daily_total_chongzhi_reward].";
			return false;
		}

		iRet = this->InitDailyTotalRechargeRewardCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyTotalRechargeRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 我要变元宝充值活动配置
		TiXmlElement *root_element = RootElement->FirstChildElement("total_chongzhi_want_money");
		if (NULL == root_element)
		{
			*err = configname + ": no [total_chongzhi_want_money].";
			return false;
		}

		iRet = this->InitChargeWantMoneyCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitChargeWantMoneyCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日累冲
		TiXmlElement *root_element = RootElement->FirstChildElement("weekday_total_chongzhi");
		if (NULL == root_element)
		{
			*err = configname + ": no [weekday_total_chongzhi].";
			return false;
		}

		iRet = this->InitDiffWeekdayChongzhiCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDiffWeekdayChongzhiCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 首次充值奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("first_chongzhi_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [first_chongzhi_reward].";
			return false;
		}

		iRet = this->InitFirstChongzhiRewradCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitFirstChongzhiRewradCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日充值奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_chongzhi_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [daily_chongzhi_reward].";
			return false;
		}

		iRet = this->InitDailyChongzhiRewradCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyChongzhiRewradCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日充值次数奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_chongzhi_times_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [daily_chongzhi_times_reward].";
			return false;
		}

		iRet = this->InitDailyChongzhiTimesRewradCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyChongzhiTimesRewradCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 每日充值奖励2
		TiXmlElement *root_element = RootElement->FirstChildElement("daily_chongzhi_reward2");
		if (NULL == root_element)
		{
			*err = configname + ": no [daily_chongzhi_reward2].";
			return false;
		}

		iRet = this->InitDailyChongzhiRewrad2Cfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDailyChongzhiRewrad2Cfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int ChongzhiConfig::InitChongzhiCfg(TiXmlElement *RootElement)
{
	m_reward_count = 0;

	int last_chongzhi = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (m_reward_count >= CHONGZHI_REWARD_CONFIG_MAX_NUM)
		{
			break;
		}

		ChongzhiReward cfg; 

		if (!GetSubNodeValue(dataElement, "seq", cfg.seq) || cfg.seq != m_reward_count)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "chongzhi", cfg.chongzhi) || cfg.chongzhi <= last_chongzhi)
		{
			return -2;
		}
		last_chongzhi = cfg.chongzhi;

		if (!GetSubNodeValue(dataElement, "extra_coin", cfg.extra_bind_coin) || cfg.extra_bind_coin < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "extra_bind_gold", cfg.extra_bind_gold) || cfg.extra_bind_gold < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "extra_gold", cfg.extra_gold) || cfg.extra_gold < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "reward_type", cfg.reward_type) || cfg.reward_type < CHONGZHI_EXTRA_REWARD_TYPE_INVALID || cfg.reward_type >= CHONGZHI_EXTRA_REWARD_TYPE_MAX)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "openserver_extra_gold", cfg.openserver_extra_gold) || cfg.openserver_extra_gold < 0)
		{
			return -7;
		}
		
		if ((CHONGZHI_EXTRA_REWARD_TYPE_GOLD_BIND == cfg.reward_type && 0 == cfg.extra_bind_gold) || 
			(CHONGZHI_EXTRA_REWARD_TYPE_COIN_BIND == cfg.reward_type && 0 == cfg.extra_bind_coin) || 
			(CHONGZHI_EXTRA_REWARD_TYPE_GOLD == cfg.reward_type && 0 == cfg.extra_gold))
		{
			return -8;
		}

		m_reward_list[m_reward_count] = cfg;
		++ m_reward_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "first_recharge_extra_bind_gold_times", m_other_cfg.first_recharge_extra_bind_gold_times) || m_other_cfg.first_recharge_extra_bind_gold_times < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "daily_first_recharge_extra_reward_need_times", m_other_cfg.daily_first_recharge_extra_reward_need_times) || m_other_cfg.daily_first_recharge_extra_reward_need_times <= 0)
	{
		return -3;
	}

	TiXmlElement *first_recharge_extra_reward_item_element = data_element->FirstChildElement("daily_first_recharge_extra_reward_item");
	if (NULL == first_recharge_extra_reward_item_element)
	{
		return -4;
	}

	if (!m_other_cfg.daily_first_recharge_extra_reward_item.ReadConfig(first_recharge_extra_reward_item_element))
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "zai_chongzhi_need_chongzhi", m_other_cfg.zai_chongzhi_need_chongzhi) || m_other_cfg.zai_chongzhi_need_chongzhi <= 0)
	{
		return -6;
	}

	TiXmlElement *zai_chongzhi_reward_item_element = data_element->FirstChildElement("zai_chongzhi_reward_item");
	if (NULL == zai_chongzhi_reward_item_element)
	{
		return -7;
	}

	if (!m_other_cfg.zai_chongzhi_reward_item.ReadConfig(zai_chongzhi_reward_item_element))
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "third_chongzhi_need_chongzhi", m_other_cfg.third_chongzhi_need_chongzhi) || m_other_cfg.third_chongzhi_need_chongzhi <= 0)
	{
		return -9;
	}

	TiXmlElement *third_chongzhi_reward_item_element = data_element->FirstChildElement("third_chongzhi_reward_item");
	if (NULL == third_chongzhi_reward_item_element)
	{
		return -10;
	}

	if (!m_other_cfg.third_chongzhi_reward_item.ReadConfig(third_chongzhi_reward_item_element))
	{
		return -11;
	}

	if (!GetSubNodeValue(data_element, "chongzhi_seven_day_need_gold", m_other_cfg.chongzhi_seven_day_need_gold) || m_other_cfg.chongzhi_seven_day_need_gold <= 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(data_element, "chongzhi_seven_day_reward_day", m_other_cfg.chongzhi_seven_day_reward_day) || m_other_cfg.chongzhi_seven_day_reward_day <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(data_element, "chongzhi_seven_day_reward_bind_gold", m_other_cfg.chongzhi_seven_day_reward_bind_gold) || m_other_cfg.chongzhi_seven_day_reward_bind_gold <= 0)
	{
		return -14;
	}

	return 0;
}

int ChongzhiConfig::InitSpecialFirstRechargeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		if (m_special_first_recharge_cfg.cfg_count >= ChongzhiSpecialFirstRechargeConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		ChongzhiSpecialFirstRechargeConfig::ConfigItem &cfg_item = m_special_first_recharge_cfg.cfg_list[m_special_first_recharge_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "seq", cfg_item.seq) || cfg_item.seq != m_special_first_recharge_cfg.cfg_count)
		{
			return -2;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
		if (NULL == item_element)
		{
			return -3;
		}

		if (!cfg_item.reward_item.ReadConfig(item_element))
		{
			return -4;
		}

		++ m_special_first_recharge_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitDailyFirstRechargeRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int cfg_count = 0;

	while (NULL != data_element)
	{
		if (cfg_count >= ChongzhiDailyFirstRewardConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		ChongzhiDailyFirstRewardConfig::ConfigItem &cfg_item = m_daily_reward_cfg.cfg_list[cfg_count];

		if (!GetSubNodeValue(data_element, "day", cfg_item.wday) || cfg_item.wday != cfg_count)
		{
			return -2;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("first_recharge");
		if (NULL == item_element)
		{
			return -3;
		}

		if (!cfg_item.first_recharge_reward_item.ReadConfig(item_element))
		{
			return -4;
		}

		++ cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	if (cfg_count != ChongzhiDailyFirstRewardConfig::CONFIG_ITEM_MAX_COUNT)
	{
		return -20000;
	}

	return 0;
}

int ChongzhiConfig::InitDailyTotalRechargeRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		int stage = 0;
		if (!GetSubNodeValue(data_element, "stage", stage) || stage <= 0 || stage > m_daily_total_stage_cfg.cfg_count)
		{
			return -1;
		}

		ChongzhiDailyTotalStageConfig::ConfigItem &cfg_item = m_daily_total_stage_cfg.cfg_list[stage - 1];

		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= ChongzhiDailyTotalStageConfig::REWARD_ITEM_MAX_COUNT ||
			seq != cfg_item.total_recharge_reward_item_count)
		{
			return -2;
		}

		int need_total_chongzhi = 0;
		if (!GetSubNodeValue(data_element, "need_total_chongzhi", need_total_chongzhi) || need_total_chongzhi <= 0)
		{
			return -3;
		}
		cfg_item.total_recharge_reward_need_chongzhi[seq] = need_total_chongzhi;

		TiXmlElement *reward_item_element = data_element->FirstChildElement("total_recharge");
		if (NULL == reward_item_element)
		{
			return -4;
		}

		if (!cfg_item.total_recharge_reward_item_list[seq].ReadConfig(reward_item_element))
		{
			return -5;
		}

		++ cfg_item.total_recharge_reward_item_count;
		data_element = data_element->NextSiblingElement();
	}

	for (int i = 0; i < m_daily_total_stage_cfg.cfg_count; ++ i)
	{
		if (m_daily_total_stage_cfg.cfg_list[i].total_recharge_reward_item_count <= 0)
		{
			return -20000;
		}
	}

	return 0;
}

int ChongzhiConfig::InitDailyTotalStageCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_day = 0;

	while (NULL != data_element)
	{
		if (m_daily_total_stage_cfg.cfg_count >= ChongzhiDailyTotalStageConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		ChongzhiDailyTotalStageConfig::ConfigItem &cfg_item = m_daily_total_stage_cfg.cfg_list[m_daily_total_stage_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "stage", cfg_item.stage) || cfg_item.stage != m_daily_total_stage_cfg.cfg_count + 1)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "start_day", cfg_item.start_day) || cfg_item.start_day <= 0)
		{
			return -3;
		}
		if (last_day != 0 && cfg_item.start_day != last_day + 1)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "end_day", cfg_item.end_day) || cfg_item.end_day < cfg_item.start_day)
		{
			return -5;
		}
		last_day = cfg_item.end_day;

		++ m_daily_total_stage_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitChargeWantMoneyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_state = -1;
	long long last_need_chongzhi = 0;

	while (NULL != data_element)
	{
		TotalChongzhiWantMoneyConfig::ConfigItem cfg_item;

		if (!GetSubNodeValue(data_element, "state", cfg_item.state) || cfg_item.state != last_state + 1)
		{
			return -1;
		}
		last_state = cfg_item.state;

		if (!GetSubNodeValue(data_element, "charged", cfg_item.need_chongzhi) || cfg_item.need_chongzhi <= last_need_chongzhi)
		{
			return -2;
		}
		last_need_chongzhi = cfg_item.need_chongzhi;

		if (!GetSubNodeValue(data_element, "random_min", cfg_item.random_min) || cfg_item.random_min <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "random_max", cfg_item.random_max) || cfg_item.random_max < cfg_item.random_min)
		{
			return -4;
		}

		m_total_chongzhi_want_money_cfg.cfg_list[cfg_item.state] = cfg_item;
		m_total_chongzhi_want_money_cfg.m_max_state = cfg_item.state;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitDiffWeekdayChongzhiCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int weekday = 0;
	int last_weekday = 0;

	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "day_of_week", weekday) || weekday >= DIFF_WD_CHONGZHI_MAX_DAY_Of_WEEK)
		{
			return -1;
		}

		if (weekday != last_weekday && 1 != weekday - last_weekday)
		{
			return -2;
		}
		last_weekday = weekday;

		DiffWeekdayChongzhiConfig &cfg = m_daily_diffwd_chongzhi_cfg[weekday];

		if (cfg.stage_cfg_count >= DIFF_WD_CHONGZHI_MAX_STAGE)
		{
			return -3;
		}

		DiffWeekdayChongzhiConfig::RewardItemCfg &cfg_item = cfg.stage_item_list[cfg.stage_cfg_count];

		if (!GetSubNodeValue(data_element, "need_total_chongzhi", cfg_item.need_chongzhi) || cfg_item.need_chongzhi <= 0)
		{
			return -4;
		}

		TiXmlElement *reward_item_element = data_element->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -4;
		}

		if (!cfg_item.reward_item.ReadConfig(reward_item_element))
		{
			return -5;
		}

		++ cfg.stage_cfg_count;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitFirstChongzhiRewradCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_first_chongzhi_max_count = 0;
	int last_seq = -1;
	int last_chongzhi = 0;

	while (NULL != data_element)
	{
		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= MAX_FIRST_CHONGZHI_REWARD_COUNT || seq != last_seq + 1)
		{
			return -1;
		}

		FirstChongzhiRewradConfig &cfg = m_first_chongzhi_reward_cfg[seq];
		cfg.seq = seq;
		last_seq = seq;

		if (!GetSubNodeValue(data_element, "need_danbi_chongzhi", cfg.need_total_chongzhi) || cfg.need_total_chongzhi <= 0 || cfg.need_total_chongzhi < last_chongzhi)
		{
			return -2;
		}

		last_chongzhi = cfg.need_total_chongzhi;

		{
			TiXmlElement *item_element = data_element->FirstChildElement("first_reward_item");
			if (NULL == item_element)
			{
				return -6;
			}

			if (!cfg.first_reward_item.ReadConfig(item_element) && cfg.first_reward_item.item_id != 0)
			{
				return -7;
			}
		}

		++m_first_chongzhi_max_count;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitDailyChongzhiRewradCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_daily_chongzhi_min_chongzhi = INT_MAX;
	int openserver_day = 0;
	int last_openserver_day = 0;
	int openserver_stage = -1;

	while (NULL != data_element)
	{
		//int level_seq = -1;
		//if (!GetSubNodeValue(data_element, "level_seq", level_seq) || level_seq < 0 || level_seq >= MAX_DAILY_CHONGZHI_LEVEL_SEQ)
		//{
		//	return -1;
		//}

		if (!GetSubNodeValue(data_element, "openserver_day", openserver_day) || openserver_day <= 0)
		{
			return -1;
		}

		if (openserver_day != last_openserver_day)
		{
			last_openserver_day = openserver_day;
			++openserver_stage;
		}

		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= MAX_DAILY_CHONGZHI_REWARD_COUNT)
		{
			return -2;
		}

		if (openserver_stage < 0 || openserver_stage >= MAX_DAILY_CHONGZHI_OPEN_SERVER_DAY)
		{
			return -3;
		}

		DailyChongzhiRewradConfig &cfg = m_daily_chongzhi_reward_cfg_list[openserver_stage][seq];
		cfg.openserver_day = openserver_day;
		cfg.seq = seq;

		//if (!GetSubNodeValue(data_element, "min_level", cfg.min_level) || cfg.min_level < 0)
		//{
		//	return -3;
		//}

		//if (!GetSubNodeValue(data_element, "max_level", cfg.max_level) || cfg.max_level < 0 || cfg.min_level > cfg.max_level)
		//{
		//	return -4;
		//}

		if (!GetSubNodeValue(data_element, "need_total_chongzhi", cfg.need_total_chongzhi) || cfg.need_total_chongzhi <= 0)
		{
			return -5;
		}

		if (m_daily_chongzhi_min_chongzhi > cfg.need_total_chongzhi)
		{
			m_daily_chongzhi_min_chongzhi = cfg.need_total_chongzhi;
		}

		{
			TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
			if (NULL == item_element)
			{
				return -8;
			}

			if (!cfg.reward_item.ReadConfig(item_element) && 0 != cfg.reward_item.item_id)
			{
				return -9;
			}
		}


		// 每日充值三选一奖励，策划需求不要了，再要的时候把代码开回来就可以了
// 		{
// 			TiXmlElement *item_list_element = data_element->FirstChildElement("select_reward_item_list");
// 			if (NULL == item_list_element)
// 			{
// 				return -1001;
// 			}
// 
// 			TiXmlElement *item_element = item_list_element->FirstChildElement("select_reward_item");
// 			if (NULL == item_element)
// 			{
// 				return -1002;
// 			}
// 
// 			int item_count = 0;
// 			while (NULL != item_element)
// 			{
// 				if (item_count >= MAX_DAILY_CHONGZHI_SELECT_COUNT)
// 				{
// 					return -1003;
// 				}
// 
// 				if (!cfg.select_reward_item_list[item_count].ReadConfig(item_element))
// 				{
// 					return -1004;
// 				}
// 
// 				item_count++;
// 				item_element = item_element->NextSiblingElement();
// 			}
// 		}

		//m_daily_chongzhi_max_level_seq++;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitDailyChongzhiTimesRewradCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_daily_chongzhi_times_max_day = 0;
	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= MAX_DAILY_CHONGZHI_TIMES_REWARD_COUNT)
		{
			return -1;
		}

		DailyChongzhiTimesRewradConfig &cfg = m_daily_chongzhi_times_reward_cfg_list[seq];
		cfg.seq = seq;

		if (!GetSubNodeValue(data_element, "complete_days", cfg.complete_days) || cfg.complete_days <= 0)
		{
			return -2;
		}

		if (cfg.complete_days > m_daily_chongzhi_times_max_day)
		{
			m_daily_chongzhi_times_max_day = cfg.complete_days;
		}

		{
			TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
			if (NULL == item_element || !cfg.reward_item.ReadConfig(item_element))
			{
				return -3;
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChongzhiConfig::InitDailyChongzhiRewrad2Cfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_seq = -1;
	int last_open_day = 0;
	int last_max_level = 0;
	int count_index = 0;

	while (NULL != data_element)
	{
		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= DAILY_CHONGZHI_REWRAD2_REQ_MAX)
		{
			return -2;
		}

		if (last_seq != seq)
		{
			last_seq = seq;
			last_open_day = 0;
			last_max_level = 0;
			count_index = 0;
		}

		if (count_index < 0 || count_index >= DAILY_CHONGZHI_REWRAD2_COUNT_MAX)
		{
			return -3;
		}

		DailyChongzhiRewrad2Config &cfg = m_daily_chongzhi_reward2_cfg_list[seq][count_index];
		if (cfg.seq >= 0)
		{
			return -4;
		}
		cfg.seq = seq;

		if (!GetSubNodeValue(data_element, "open_day", cfg.open_day) || cfg.open_day < last_open_day)
		{
			return -5;
		}

		if (cfg.open_day != last_open_day)
		{
			last_open_day = cfg.open_day;
			last_max_level = 0;
		}

		if (!GetSubNodeValue(data_element, "max_level", cfg.max_level) || cfg.max_level <= last_max_level)
		{
			return -6;
		}
		last_max_level = cfg.max_level;

		if (!GetSubNodeValue(data_element, "need_chongzhi", cfg.need_chongzhi) || cfg.need_chongzhi <= 0)
		{
			return -7;
		}

		{
			TiXmlElement *item_list_element = data_element->FirstChildElement("reward_item_list");
			if (NULL == item_list_element)
			{
				return -1001;
			}

			TiXmlElement *item_element = item_list_element->FirstChildElement("reward_item");
			if (NULL == item_element)
			{
				return -1002;
			}

			cfg.reward_item_count = 0;
			while (NULL != item_element)
			{
				if (cfg.reward_item_count < 0 || cfg.reward_item_count >= DAILY_CHONGZHI_REWRAD2_ITEM_COUNT_MAX)
				{
					return -1003;
				}

				if (!cfg.reward_item_list[cfg.reward_item_count].ReadConfig(item_element))
				{
					return -1004;
				}

				cfg.reward_item_count++;
				item_element = item_element->NextSiblingElement();
			}
		}

		count_index++;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const TotalChongzhiWantMoneyConfig::ConfigItem * ChongzhiConfig::GetWantMoneyCfg(int state)
{
	if (state < 0 || state > m_total_chongzhi_want_money_cfg.m_max_state)
	{
		return NULL;
	}

	return &m_total_chongzhi_want_money_cfg.cfg_list[state];
}

const ChongzhiReward * ChongzhiConfig::GetExtraRewardByNum(int chongzhi)
{
	for (int i = 0; i < m_reward_count; ++ i)
	{
		if (chongzhi == m_reward_list[i].chongzhi)
		{
			return &m_reward_list[i];
		}
	}

	return NULL;
}

const ChongzhiReward * ChongzhiConfig::GetExtraRewardBySeq(int seq)
{
	if (seq >= 0 && seq < m_reward_count)
	{
		return &m_reward_list[seq];
	}

	return NULL;
}

const ChongzhiDailyFirstRewardConfig::ConfigItem * ChongzhiConfig::GetDailyFirstReward(int wday_idx)
{
	if (wday_idx >= 0 && wday_idx < ChongzhiDailyFirstRewardConfig::CONFIG_ITEM_MAX_COUNT)
	{
		return &m_daily_reward_cfg.cfg_list[wday_idx];
	}

	return NULL;
}

const ChongzhiSpecialFirstRechargeConfig::ConfigItem * ChongzhiConfig::GetSpecialFirstRechargeReward(int seq)
{
	if (seq >= 0 && seq < m_special_first_recharge_cfg.cfg_count)
	{
		return &m_special_first_recharge_cfg.cfg_list[seq];
	}

	return NULL;
}

const ChongzhiDailyTotalStageConfig::ConfigItem * ChongzhiConfig::GetDailyTotalStageByDay(int open_day)
{
	for (int i = 0; i < m_daily_total_stage_cfg.cfg_count; ++ i)
	{
		if (open_day >= m_daily_total_stage_cfg.cfg_list[i].start_day && open_day <= m_daily_total_stage_cfg.cfg_list[i].end_day)
		{
			return &m_daily_total_stage_cfg.cfg_list[i];
		}
	}

	return NULL;
}

const ChongzhiDailyTotalStageConfig::ConfigItem * ChongzhiConfig::GetDailyTotalStageByStage(int stage)
{
	if (stage > 0 && stage <= m_daily_total_stage_cfg.cfg_count)
	{
		return &m_daily_total_stage_cfg.cfg_list[stage - 1];
	}

	return NULL;
}

bool ChongzhiConfig::IsVaildDailyTotalChongzhiStage(int stage)
{
	if (stage > 0 && stage <= m_daily_total_stage_cfg.cfg_count)
	{
		return true;
	}

	return false;
}

bool ChongzhiConfig::IsValidDailyTotalChongzhiDay(int open_day)
{
	if (m_daily_total_stage_cfg.cfg_count <= 0)
	{
		return false;
	}

	if (open_day >= m_daily_total_stage_cfg.cfg_list[0].start_day && 
		open_day <= m_daily_total_stage_cfg.cfg_list[m_daily_total_stage_cfg.cfg_count - 1].end_day)
	{
		return true;
	}
	
	return false;
}

int ChongzhiConfig::GetDailyTotalChongzhiMinStartDay()
{
	return m_daily_total_stage_cfg.cfg_list[0].start_day;
}

const DiffWeekdayChongzhiConfig::RewardItemCfg * ChongzhiConfig::GetDiffWeekdayChongzhiCfg(int weekday, int stage)
{
	if (weekday < 0 || weekday >= DIFF_WD_CHONGZHI_MAX_DAY_Of_WEEK ||
		stage < 0 || stage >= DIFF_WD_CHONGZHI_MAX_STAGE)
	{
		return NULL;
	}

	DiffWeekdayChongzhiConfig &cfg = m_daily_diffwd_chongzhi_cfg[weekday];

	return &cfg.stage_item_list[stage];
}

const DiffWeekdayChongzhiConfig * ChongzhiConfig::GetDiffWeekdayChongzhiCfgList(int weekday)
{
	if (weekday < 0 || weekday >= DIFF_WD_CHONGZHI_MAX_DAY_Of_WEEK)
	{
		return NULL;
	}

	return &m_daily_diffwd_chongzhi_cfg[weekday];
}

const DailyChongzhiRewradConfig * ChongzhiConfig::GetDailyChongzhiRewradConfig(int level, int seq)
{
	if (level <= 0 || level > MAX_ROLE_LEVEL)
	{
		return NULL;
	}

	if (seq < 0 || seq >= MAX_DAILY_CHONGZHI_REWARD_COUNT)
	{
		return NULL;
	}

	// 现修改为按天数拿取奖励
	int openserver_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;

	for (int day_index = 0; day_index < MAX_DAILY_CHONGZHI_OPEN_SERVER_DAY; ++day_index)
	{
		if (openserver_day <= m_daily_chongzhi_reward_cfg_list[day_index][seq].openserver_day)
		{
			return &m_daily_chongzhi_reward_cfg_list[day_index][seq];
		}
	}

	//for (int i = 0; i < m_daily_chongzhi_max_level_seq && i < MAX_DAILY_CHONGZHI_OPEN_SERVER_DAY; i++)
	//{
	//	DailyChongzhiRewradConfig &cfg = m_daily_chongzhi_reward_cfg_list[i][seq];
	//	if (cfg.min_level <= level && level <= cfg.max_level)
	//	{
	//		if (m_daily_chongzhi_reward_cfg_list[i][seq].seq == seq)
	//		{
	//			return &m_daily_chongzhi_reward_cfg_list[i][seq];
	//		}
	//	}
	//}

	return NULL;
}

const FirstChongzhiRewradConfig * ChongzhiConfig::GetFirstChongzhiRewradConfig(int seq)
{
	if (seq < 0 || seq >= m_first_chongzhi_max_count || seq >= MAX_FIRST_CHONGZHI_REWARD_COUNT) return NULL;

	FirstChongzhiRewradConfig &cfg = m_first_chongzhi_reward_cfg[seq];
	if (cfg.seq != seq) return NULL;

	return &cfg;
}

const DailyChongzhiTimesRewradConfig * ChongzhiConfig::GetDailyChongzhiTimesRewradConfig(int seq)
{
	if (seq < 0 || seq >= MAX_DAILY_CHONGZHI_TIMES_REWARD_COUNT || m_daily_chongzhi_times_reward_cfg_list[seq].seq != seq)
	{
		return NULL;
	}

	return &m_daily_chongzhi_times_reward_cfg_list[seq];
}

const DailyChongzhiRewrad2Config * ChongzhiConfig::GetDailyChongzhiRewrad2Config(int level, int seq, int opengame_day)
{
	if (seq < 0 || seq >= DAILY_CHONGZHI_REWRAD2_REQ_MAX || m_daily_chongzhi_reward2_cfg_list[seq][0].seq < 0)
	{
		return NULL;
	}

	for (int i = 0; i < DAILY_CHONGZHI_REWRAD2_COUNT_MAX; i++)
	{
		DailyChongzhiRewrad2Config &cfg = m_daily_chongzhi_reward2_cfg_list[seq][i];
		if (cfg.seq < 0)
		{
			return NULL;
		}

		if (opengame_day < cfg.open_day && level <= cfg.max_level)
		{
			return &cfg;
		}
	}

	return NULL;
}
