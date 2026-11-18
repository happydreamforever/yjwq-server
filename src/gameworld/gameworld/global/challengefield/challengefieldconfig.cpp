#include "challengefieldconfig.hpp"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "engineadapter.h"
#include <algorithm>
#include "servercommon/namefilter.hpp"

ChallengeFieldConfig::ChallengeFieldConfig() : m_rank_reward_time_cfgcount(0), m_best_rank_pos_cfg_count(0)
{

}

ChallengeFieldConfig::~ChallengeFieldConfig()
{

}

bool ChallengeFieldConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load ChallengeFieldConfig fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + " xml root node error";
		return false;
	}

	{
		// 杂项配置
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + " xml not other node ";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitOtherCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 积分奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("jifen_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not jifen_reward node ";
			return false;
		}

		iRet = this->InitJifenRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitJifenRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 积分具体奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("jifen_reward_detail");
		if (NULL == root_element)
		{
			*err = path + " xml not jifen_reward_detail node ";
			return false;
		}

		iRet = this->InitJifenRewardDetailCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitJifenRewardDetailCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}
	
	{
		// 幸运奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("luck_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not luck_reward node ";
			return false;
		}

		iRet = this->InitLuckyRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitLuckyRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 排名奖励
		TiXmlElement *root_element = RootElement->FirstChildElement("rank_reward");
		if (NULL == root_element)
		{
			*err = path + " xml not rank_reward node ";
			return false;
		}

		iRet = this->InitRankRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRankRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 排名奖励时间配置
		TiXmlElement *root_element = RootElement->FirstChildElement("rank_reward_time_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not rank_reward_time_cfg node ";
			return false;
		}

		iRet = this->InitRankRewardTimeCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRankRewardTimeCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

 	{
 		// 历史排名奖励时间配置
 		TiXmlElement *root_element = RootElement->FirstChildElement("history_rank_reward");
 		if (NULL == root_element)
 		{
 			*err = path + " xml not history_rank_reward node ";
 			return false;
 		}
 
 		iRet = this->InitHistoryRewardConfig(root_element);
 		if (0 != iRet)
 		{
 			sprintf(err_info, "%s InitHistoryRewardConfig fail %d ", path.c_str(), iRet);
 			*err = err_info;
 			return false;
 		}
 	}

	{
		// 机器人配置
		TiXmlElement *root_element = RootElement->FirstChildElement("robot_config");
		if (NULL == root_element)
		{
			*err = path + " xml not robot_config node ";
			return false;
		}

		iRet = this->InitRobotConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRobotConfig fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

const ChallengeFieldJifenRewardConfig::ConfigItem * ChallengeFieldConfig::GetJifenCfg(int seq)
{
	if (seq >= 0 && seq < CHALLENGE_FIELD_JIFEN_REWARD_MAX_COUNT && seq < m_jifen_reward_cfg.cfg_count)
	{
		return &m_jifen_reward_cfg.cfg_list[seq];
	}

	return NULL;
}

const ChallengeFieldLuckRewardConfig::ConfigItem * ChallengeFieldConfig::GetLuckyRewardCfg(int seq)
{
	if (seq >= 0 && seq < CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT && seq < m_lucky_reward_cfg.cfg_count)
	{
		return &m_lucky_reward_cfg.cfg_list[seq];
	}

	return NULL;
}

const ChallengeFieldRankRewardConfig::ConfigItem * ChallengeFieldConfig::GetRankRewardCfg(int seq)
{
	if (seq >= 0 && seq < ChallengeFieldRankRewardConfig::CONFIG_ITEM_MAX_COUNT && seq < m_rank_reward_cfg.cfg_count)
	{
		return &m_rank_reward_cfg.cfg_list[seq];
	}

	return NULL;
}

unsigned int ChallengeFieldConfig::CalNextRankRewadTime(int *reward_percent)
{
	const static int ONE_DAY_INTERVAL = 24 * 3600;

	time_t now_time = EngineAdapter::Instance().Time();
	int min_interval = ONE_DAY_INTERVAL;
	int percent = 0;

	{
		for (int i = 0; i < m_rank_reward_time_cfgcount; ++ i)
		{
			int interval = EngineAdapter::Instance().NextDayInterval(m_rank_reward_time_cfglist[i].hour, m_rank_reward_time_cfglist[i].minute, 0);
			if (interval <= min_interval)
			{
				min_interval = interval;
				percent = m_rank_reward_time_cfglist[i].percent;
			}
		}
	}

	unsigned int next_time = static_cast<unsigned int>(now_time + min_interval);
	if (NULL != reward_percent) *reward_percent = percent;

	return next_time;
}

const ChallengeFieldRankRewardTime * ChallengeFieldConfig::GetFirstRankRewardTime()
{
	return &m_rank_reward_time_cfglist[0];
}

ChallengeFieldHistoryRankRewardConfig::ConfigItem * ChallengeFieldConfig::GetHistoryRankRewardCfg(int rank_pos)
{
	if (rank_pos > m_history_reward_cfg.max_rank_pos)
	{
		rank_pos = m_history_reward_cfg.max_rank_pos;
	}

	if (rank_pos < m_history_reward_cfg.min_rank_pos)
	{
		rank_pos = m_history_reward_cfg.min_rank_pos;
	}

	for (int i = 0; i < m_history_reward_cfg.cfg_count; ++ i)
	{
		if (rank_pos <= m_history_reward_cfg.cfg_list[i].best_rank_pos)
		{
			return &m_history_reward_cfg.cfg_list[i];
		}
	}

	return NULL;
}

const std::vector<ChallengeFieldRobotConfig> & ChallengeFieldConfig::GetChallengeFieldRobotName()
{
	return m_robot_name_vector;
}

int ChallengeFieldConfig::InitOtherCfg(TiXmlElement *RootElement)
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

	if (!GetSubNodeValue(data_element, "scene_id", m_other_cfg.scene_id) || m_other_cfg.scene_id <= 0)
	{
		return -1;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.scene_id);

	if (!GetSubNodeValue(data_element, "sponsor_pos_x", m_other_cfg.sponsor_pos.x) || m_other_cfg.sponsor_pos.x <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "sponsor_pos_y", m_other_cfg.sponsor_pos.y) || m_other_cfg.sponsor_pos.y <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "opponent_pos_x", m_other_cfg.opponent_pos.x) || m_other_cfg.opponent_pos.x <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "opponent_pos_y", m_other_cfg.opponent_pos.y) || m_other_cfg.opponent_pos.y <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "free_join_times_before", m_other_cfg.free_join_times_before) || m_other_cfg.free_join_times_before < 0)
	{
		return -200;
	}

	if (!GetSubNodeValue(data_element, "free_join_times", m_other_cfg.free_join_times) || m_other_cfg.free_join_times < 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "buy_join_times_cost", m_other_cfg.buy_join_times_cost) || m_other_cfg.buy_join_times_cost <= 0)
	{
		return -7;
	}

// 	if (!GetSubNodeValue(data_element, "win_add_jifen", m_other_cfg.win_add_jifen) || m_other_cfg.win_add_jifen < 0)
// 	{
// 		return -8;
// 	}
// 
// 	if (!GetSubNodeValue(data_element, "lose_add_jifen", m_other_cfg.lose_add_jifen) || m_other_cfg.lose_add_jifen < 0)
// 	{
// 		return -9;
// 	}

	if (!GetSubNodeValue(data_element, "win_add_exp", m_other_cfg.win_add_exp) || m_other_cfg.win_add_exp <= 0)
	{
		return -101;
	}

	if (!GetSubNodeValue(data_element, "lose_add_exp", m_other_cfg.lose_add_exp) || m_other_cfg.lose_add_exp <= 0)
	{
		return -102;
	}

	if (!GetSubNodeValue(data_element, "win_add_guanghui", m_other_cfg.win_add_guanghui) || m_other_cfg.win_add_guanghui <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(data_element, "lose_add_guanghui", m_other_cfg.lose_add_guanghui) || m_other_cfg.lose_add_guanghui <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(data_element, "buy_buff_gold", m_other_cfg.buy_buff_gold) || m_other_cfg.buy_buff_gold <= 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(data_element, "buy_buff_times_max", m_other_cfg.buy_buff_times_max) || m_other_cfg.buy_buff_times_max <= 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(data_element, "buff_add_maxhp_per", m_other_cfg.buff_add_maxhp_per) || m_other_cfg.buff_add_maxhp_per <= 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(data_element, "buff_add_gongji_per", m_other_cfg.buff_add_gongji_per) || m_other_cfg.buff_add_gongji_per <= 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(data_element, "rank_reward_count", m_other_cfg.rank_reward_count) || m_other_cfg.rank_reward_count <= 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(data_element, "rank_reward_wing_id", m_other_cfg.rank_reward_wing_id) || m_other_cfg.rank_reward_wing_id <= 0)
	{
		return -17;
	}

	return 0;
}

int ChallengeFieldConfig::InitJifenRewardCfg(TiXmlElement *RootElement)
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

	m_jifen_reward_cfg.cfg_count = 0;

	int last_need_jifen = 0;

	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_jifen_reward_cfg.cfg_count || seq >= CHALLENGE_FIELD_JIFEN_REWARD_MAX_COUNT)
		{
			return -1;
		}

		ChallengeFieldJifenRewardConfig::ConfigItem &cfg_item = m_jifen_reward_cfg.cfg_list[m_jifen_reward_cfg.cfg_count];
		cfg_item.seq = seq;

		if (!GetSubNodeValue(data_element, "need_jifen", cfg_item.need_jifen) || cfg_item.need_jifen < last_need_jifen)
		{
			return -2;
		}
		last_need_jifen = cfg_item.need_jifen;

		++ m_jifen_reward_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int ChallengeFieldConfig::InitJifenRewardDetailCfg(TiXmlElement *RootElement)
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

	int last_role_level[CHALLENGE_FIELD_JIFEN_REWARD_MAX_COUNT];
	memset(last_role_level, 0, sizeof(last_role_level));

	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= m_jifen_reward_cfg.cfg_count)
		{
			return -1;
		}

		ChallengeFieldJifenRewardConfig::ConfigItem &cfg_item = m_jifen_reward_cfg.cfg_list[seq];

		if (cfg_item.detail_reward_cfg_count >= ChallengeFieldJifenRewardConfig::DETAIL_REWARD_CFG_MAX_COUNT)
		{
			return -2;
		}

		ChallengeFieldJifenRewardConfig::DetailRewardConfig &reward_detail = cfg_item.detail_reward_cfglist[cfg_item.detail_reward_cfg_count];

		if (!GetSubNodeValue(data_element, "role_level", reward_detail.role_level) || reward_detail.role_level <= last_role_level[seq])
		{
			return -3;
		}
		last_role_level[seq] = reward_detail.role_level;

		if (!GetSubNodeValue(data_element, "reward_guanghui", reward_detail.reward_guanghui) || reward_detail.reward_guanghui < 0)
		{
			return -4;
		}

		TiXmlElement *reward_item_element = data_element->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -6;
		}

		bool has_item = false;

		ItemID item_id = 0;
		if (GetSubNodeValue(reward_item_element, "item_id", item_id))
		{
			if (!reward_detail.reward_item.ReadConfig(reward_item_element))
			{
				reward_detail.reward_item.item_id = 0;
				return -7;
			}

			has_item = true;
		}

		if (!has_item && 0 == reward_detail.reward_guanghui)
		{
			return -8;
		}

		++ cfg_item.detail_reward_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	for (int i = 0; i < m_jifen_reward_cfg.cfg_count; ++ i)
	{
		const ChallengeFieldJifenRewardConfig::ConfigItem &cfg_item = m_jifen_reward_cfg.cfg_list[i];

		if (cfg_item.detail_reward_cfg_count <= 0 || 1 != cfg_item.detail_reward_cfglist[0].role_level)
		{
			return -3000;
		}
	}

	return 0;
}

int ChallengeFieldConfig::InitLuckyRewardCfg(TiXmlElement *RootElement)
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

	m_lucky_reward_cfg.cfg_count = 0;

	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_lucky_reward_cfg.cfg_count || seq >= CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT)
		{
			return -1;
		}

		ChallengeFieldLuckRewardConfig::ConfigItem &cfg_item = m_lucky_reward_cfg.cfg_list[m_lucky_reward_cfg.cfg_count];
		cfg_item.seq = seq;

		if (!GetSubNodeValue(data_element, "reward_guanghui", cfg_item.reward_guanghui) || cfg_item.reward_guanghui <= 0)
		{
			return -2;
		}

		++ m_lucky_reward_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	if (m_lucky_reward_cfg.cfg_count != CHALLENGE_FIELD_LUCK_RANK_POS_MAX_COUNT)
	{
		return -30000;
	}

	return 0;
}

int ChallengeFieldConfig::InitRankRewardCfg(TiXmlElement *RootElement)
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

	m_rank_reward_cfg.cfg_count = 0;
	
	int last_rank_pos = -1;

	while (NULL != data_element)
	{
		if (m_rank_reward_cfg.cfg_count >= ChallengeFieldRankRewardConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		ChallengeFieldRankRewardConfig::ConfigItem &cfg_item = m_rank_reward_cfg.cfg_list[m_rank_reward_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "min_rank_pos", cfg_item.min_rank_pos) || cfg_item.min_rank_pos != last_rank_pos + 1)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "max_rank_pos", cfg_item.max_rank_pos) || cfg_item.max_rank_pos < cfg_item.min_rank_pos)
		{
			return -3;
		}
		last_rank_pos = cfg_item.max_rank_pos;

		if (!GetSubNodeValue(data_element, "reward_guanghui", cfg_item.reward_guanghui) || cfg_item.reward_guanghui < 0)
		{
			return -4;
		}

		int count = ItemConfigData::ReadConfigList(data_element, "reward_item", cfg_item.reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (count < 0)
		{
			return -100 + count;
		}

		++ m_rank_reward_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChallengeFieldConfig::InitRankRewardTimeCfg(TiXmlElement *RootElement)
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

	m_rank_reward_time_cfgcount = 0;

	while (NULL != data_element)
	{
		if (m_rank_reward_time_cfgcount >= RANK_REWARD_TIME_MAX_COUNT)
		{
			return -1;
		}

		ChallengeFieldRankRewardTime &cfg_item = m_rank_reward_time_cfglist[m_rank_reward_time_cfgcount];

		if (!GetSubNodeValue(data_element, "honor", cfg_item.hour) || cfg_item.hour < 0 || cfg_item.hour >= 24)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "min", cfg_item.minute) || cfg_item.minute < 0 || cfg_item.minute >= 60)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "percent", cfg_item.percent) || cfg_item.percent <= 0)
		{
			return -4;
		}

		++ m_rank_reward_time_cfgcount;
		data_element = data_element->NextSiblingElement();
	}

	if (m_rank_reward_time_cfgcount > 1)
	{
		for (int i = 1; i < m_rank_reward_time_cfgcount; ++ i)
		{
			bool is_invalid = false; // 越靠后的配置，时间应该越大
			{
				if (m_rank_reward_time_cfglist[i - 1].hour != m_rank_reward_time_cfglist[i].hour)
				{
					if (m_rank_reward_time_cfglist[i -1].hour > m_rank_reward_time_cfglist[i].hour)
					{
						is_invalid = true;
					}
				}
				else
				{
					if (m_rank_reward_time_cfglist[i - 1].minute >= m_rank_reward_time_cfglist[i].minute)
					{
						is_invalid = true;
					}
				}
			}

			if (is_invalid)
			{
				return -20000;
			}
		}
	}

	return 0;
}

int ChallengeFieldConfig::InitHistoryRewardConfig(TiXmlElement *RootElement)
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

	int last_rank_pos = CHALLENGE_FIELD_MAX_USER + 1;
	int last_index = -1;

	while (NULL != data_element)
	{
		ChallengeFieldBestRankPosCfg cfg;
		int index;
		if (!GetSubNodeValue(data_element, "index", index) || (last_index + 1) != index || index >= CHALLENGE_FIELD_BEST_RANK_CFG_MAX_COUNT)
		{
			return -1;
		}
		last_index = index;

		if (!GetSubNodeValue(data_element, "best_rank_pos", cfg.rank_pos) || cfg.rank_pos >= last_rank_pos || cfg.rank_pos < 0)
		{
			return -2;
		}
		last_rank_pos = cfg.rank_pos;

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "reward_guanghui", cfg.reward_guanghui) || cfg.reward_guanghui < 0)
		{
			return -6;
		}

		int item_count = ItemConfigData::ReadConfigList(data_element, "reward_item", cfg.reward_item, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}

		++m_best_rank_pos_cfg_count;
		m_best_rank_pos_cfg_list[index] = cfg;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ChallengeFieldConfig::InitRobotConfig(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	m_robot_name_vector.clear();

	std::vector<std::string> prefix_name_vector;		// 通用前缀
	std::vector<std::string> common_suffix_vector;		// 通用后缀
	std::vector<std::string> male_suffix_vector;		// 男性专用后缀
	std::vector<std::string> female_suffix_vector;		// 女性专用后缀

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -20000;
	}

	while (NULL != data_element)
	{
		// 加载通用前缀
		std::string commom_prefix_name;
		if (GetSubNodeValue(data_element, "prefix", commom_prefix_name))
		{
			prefix_name_vector.push_back(commom_prefix_name);
		}

		// 加载通用后缀
		std::string common_suffix_name;
		if (GetSubNodeValue(data_element, "suffix", common_suffix_name))
		{
			common_suffix_vector.push_back(common_suffix_name);
		}

		// 加载男性专用后缀
		std::string male_suffix_name;
		if (GetSubNodeValue(data_element, "malesuffix", male_suffix_name))
		{
			male_suffix_vector.push_back(male_suffix_name);
		}

		// 加载女性专用后缀
		std::string female_suffix_name;
		if (GetSubNodeValue(data_element, "femalesuffix", female_suffix_name))
		{
			female_suffix_vector.push_back(female_suffix_name);
		}

		data_element = data_element->NextSiblingElement();
	}

	for (std::vector<std::string>::const_iterator prefix_it = prefix_name_vector.begin(); prefix_it != prefix_name_vector.end(); ++ prefix_it)
	{
		for (std::vector<std::string>::const_iterator it = common_suffix_vector.begin(); it != common_suffix_vector.end(); ++ it)
		{
			ChallengeFieldRobotConfig robot_cfg;
			SNPRINTF(robot_cfg.robot_name, sizeof(robot_cfg.robot_name), "%s%s", prefix_it->c_str(), it->c_str());
			if (NameFilter::Instance().HasSensitiveWord(sizeof(robot_cfg.robot_name), robot_cfg.robot_name))
			{
				return -5;
			}

			robot_cfg.is_sex_common = true;
			robot_cfg.robot_sex = SEX_MAX;
			m_robot_name_vector.push_back(robot_cfg);
		}

		for (std::vector<std::string>::const_iterator it = male_suffix_vector.begin(); it != male_suffix_vector.end(); ++ it)
		{
			ChallengeFieldRobotConfig robot_cfg;
			SNPRINTF(robot_cfg.robot_name, sizeof(robot_cfg.robot_name), "%s%s", prefix_it->c_str(), it->c_str());
			if (NameFilter::Instance().HasSensitiveWord(sizeof(robot_cfg.robot_name), robot_cfg.robot_name))
			{
				return -6;
			}

			robot_cfg.is_sex_common = false;
			robot_cfg.robot_sex = MALE;
			m_robot_name_vector.push_back(robot_cfg);
		}

		for (std::vector<std::string>::const_iterator it = female_suffix_vector.begin(); it != female_suffix_vector.end(); ++ it)
		{
			ChallengeFieldRobotConfig robot_cfg;
			SNPRINTF(robot_cfg.robot_name, sizeof(robot_cfg.robot_name), "%s%s", prefix_it->c_str(), it->c_str());
			if (NameFilter::Instance().HasSensitiveWord(sizeof(robot_cfg.robot_name), robot_cfg.robot_name))
			{
				return -7;
			}

			robot_cfg.is_sex_common = false;
			robot_cfg.robot_sex = FEMALE;
			m_robot_name_vector.push_back(robot_cfg);
		}
	}

	random_shuffle(m_robot_name_vector.begin(), m_robot_name_vector.end());

	if (static_cast<int>(m_robot_name_vector.size()) < ChallengeFieldRobotConfig::CONFIG_ITEM_MAX_COUNT)
	{
		return -8;
	}

	return 0;
}

const ChallengeFieldJifenRewardConfig::DetailRewardConfig * ChallengeFieldJifenRewardConfig::ConfigItem::GetDetailReward(int role_level) const
{
	for (int i = detail_reward_cfg_count - 1; i >= 0; -- i)
	{
		if (role_level >= detail_reward_cfglist[i].role_level)
		{
			return &detail_reward_cfglist[i];
		}
	}

	return NULL;
}


const ChallengeFieldBestRankPosCfg * ChallengeFieldConfig::GetBestRankPosCfgByLeveL(int level)
{
	if(level < 0 || level >= m_best_rank_pos_cfg_count || level >= CHALLENGE_FIELD_BEST_RANK_CFG_MAX_COUNT)
	{
		return nullptr;
	}

	return &m_best_rank_pos_cfg_list[level];
}

