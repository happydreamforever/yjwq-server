#include "combineserveractivityconfig.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "config/logicconfigmanager.hpp"
#include "item/itempool.h"

CombineServerActivityConfig::CombineServerActivityConfig()
{
	memset(m_sub_activity_rank_type_map, 0, sizeof(m_sub_activity_rank_type_map));
	memset(m_rank_type_sub_activity_map, 0, sizeof(m_rank_type_sub_activity_map));

	m_sub_activity_rank_type_map[CSA_SUB_TYPE_RANK_QIANGGOU] = CSA_RANK_TYPE_QIANGGOU;
	m_sub_activity_rank_type_map[CSA_SUB_TYPE_CHONGZHI_RANK] = CSA_RANK_TYPE_CHONGZHI;
	m_sub_activity_rank_type_map[CSA_SUB_TYPE_CONSUME_RANK] = CSA_RANK_TYPE_CONSUME;

	for (int sub_type = CSA_SUB_TYPE_INVALID + 1; sub_type < CSA_SUB_TYPE_MAX; ++sub_type)
	{
		int rank_type = m_sub_activity_rank_type_map[sub_type];
		if (rank_type > CSA_RANK_TYPE_INVALID && rank_type < CSA_RANK_TYPE_MAX)
		{
			m_rank_type_sub_activity_map[rank_type] = sub_type;
		}
	}
}

CombineServerActivityConfig::~CombineServerActivityConfig()
{

}

bool CombineServerActivityConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = { 0 };

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load CombineServerActivityConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// 子活动时间配置
		TiXmlElement *root_element = RootElement->FirstChildElement("activity_time");
		if (NULL == root_element)
		{
			*err = path + " xml not activity_time node ";
			return false;
		}

		iRet = this->InitSubActivityTimeCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitSubActivityTimeCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 排行奖励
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
		// 其他配置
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
		// 抢购配置
		TiXmlElement *root_element = RootElement->FirstChildElement("qianggou");
		if (NULL == root_element)
		{
			*err = path + " xml not qianggou node ";
			return false;
		}

		iRet = this->InitRankQianggouCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRankQianggouCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 摇奖配置
		TiXmlElement *root_element = RootElement->FirstChildElement("roll_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not roll_cfg node ";
			return false;
		}

		iRet = this->InitRollCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitRollCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 单笔充值配置
		TiXmlElement *root_element = RootElement->FirstChildElement("single_charge");
		if (NULL == root_element)
		{
			*err = path + " xml not single_charge node ";
			return false;
		}

		iRet = this->InitSingleChargeCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitSingleChargeCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 登录奖励配置
		TiXmlElement *root_element = RootElement->FirstChildElement("login_gift");
		if (NULL == root_element)
		{
			*err = path + " xml not login_gift node ";
			return false;
		}

		iRet = this->InitLoginGiftRewardCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitLoginGiftRewardCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 全民疯抢配置
		TiXmlElement *root_element = RootElement->FirstChildElement("server_panic_buy");
		if (NULL == root_element)
		{
			*err = path + ": xml no server_panic_buy node";
			return false;
		}

		iRet = this->InitServerPanicBuyCfg(root_element);
		if (iRet)
		{
			sprintf(err_info, "%s: InitServerPanicBuyCfg failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 个人疯抢配置
		TiXmlElement *root_element = RootElement->FirstChildElement("personal_panic_buy");
		if (NULL == root_element)
		{
			*err = path + ": xml no personal_panic_buy node";
			return false;
		}

		iRet = this->InitPersonalPanicBuyCfg(root_element);
		if (iRet)
		{
			sprintf(err_info, "%s: InitPersonalPanicBuyCfg failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 投资计划配置
		TiXmlElement *root_element = RootElement->FirstChildElement("touzi_jihua");
		if (NULL == root_element)
		{
			*err = path + ": xml no touzi_jihua node";
			return false;
		}

		iRet = this->InitTouzijihuaCfg(root_element);
		if (iRet)
		{
			sprintf(err_info, "%s: InitTouzijihuaCfg failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 成长基金配置
		TiXmlElement *root_element = RootElement->FirstChildElement("foundation");
		if (NULL == root_element)
		{
			*err = path + ": xml no foundation node";
			return false;
		}

		iRet = this->InitFoundationCfg(root_element);
		if (iRet)
		{
			sprintf(err_info, "%s: InitFoundationCfg failed %d", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

CSATimeConfig * CombineServerActivityConfig::GetCSATimeConfig(int activity_sub_type)
{
	if (activity_sub_type < 0 || activity_sub_type >= CSA_SUB_TYPE_MAX || activity_sub_type <= CSA_SUB_TYPE_INVALID) return NULL;

	return &m_time_config_list[activity_sub_type];
}

bool CombineServerActivityConfig::IsRankSubActivityType(int activity_sub_type)
{
	if (activity_sub_type > CSA_SUB_TYPE_INVALID && activity_sub_type < CSA_SUB_TYPE_MAX)
	{
		int rank_type = LOGIC_CONFIG->GetCombineServerActivityConfig().GetRelatedRankType(activity_sub_type);

		return rank_type > CSA_RANK_TYPE_INVALID && rank_type < CSA_RANK_TYPE_MAX;
	}

	return false;
}

int CombineServerActivityConfig::GetRelatedRankType(int sub_type)
{
	if (sub_type > CSA_SUB_TYPE_INVALID && sub_type < CSA_SUB_TYPE_MAX)
	{
		return m_sub_activity_rank_type_map[sub_type];
	}

	return CSA_RANK_TYPE_INVALID;
}

int CombineServerActivityConfig::GetRelatedSubType(int rank_type)
{
	if (rank_type > CSA_RANK_TYPE_INVALID && rank_type < CSA_RANK_TYPE_MAX)
	{
		return m_rank_type_sub_activity_map[rank_type];
	}

	return CSA_SUB_TYPE_INVALID;
}

const CSARankRewardConfig * CombineServerActivityConfig::GetCSARankRewardCfgByRankType(int rank_type)
{
	int sub_type = this->GetRelatedSubType(rank_type);

	return this->GetCSARankRewardCfgBySubType(sub_type);
}

const CSARankRewardConfig * CombineServerActivityConfig::GetCSARankRewardCfgBySubType(int sub_type)
{
	if (sub_type > CSA_SUB_TYPE_INVALID && sub_type < CSA_SUB_TYPE_MAX)
	{
		if (m_rank_reward_list[sub_type].IsValid())
		{
			return &m_rank_reward_list[sub_type];
		}
	}

	return NULL;
}

const CSAQianggouItemConfig * CombineServerActivityConfig::GetRankQianggouCfg(int item_idx)
{
	if (item_idx >= 0 && item_idx < COMBINE_SERVER_RANK_QIANGOU_ITEM_MAX_TYPE)
	{
		return &m_rank_qianggou_itemlist[item_idx];
	}

	return NULL;
}


const CSASingleChargeCfg::ConfigItem * CombineServerActivityConfig::GetSingleChargeCfg(long long charge_value)
{
	for (int index = m_single_charge_cfg.cfg_count - 1; index >= 0; index--)
	{
		CSASingleChargeCfg::ConfigItem *cfg_item = &m_single_charge_cfg.cfg_list[index];
		if (charge_value >= cfg_item->charge_value)
		{
			return cfg_item;
		}
	}

	return NULL;
}

const CSALoginGiftCfg::ConfigItem * CombineServerActivityConfig::GetLoginGiftRewardCfg(int seq)
{
	if (seq >= 0 && seq < m_login_gift_cfg.cfg_count)
	{
		return &m_login_gift_cfg.cfg_list[seq];
	}

	return NULL;
}


const CSAServerPanicBuyCfg::ConfigItem * CombineServerActivityConfig::GetServerPanicBuyItemCfg(int item_idx)
{
	if (item_idx >= 0 && item_idx < m_server_panic_buy_cfg.cfg_count)
	{
		return &m_server_panic_buy_cfg.cfg_list[item_idx];
	}

	return NULL;
}

const CSAPersonalPanicBuyCfg::ConfigItem * CombineServerActivityConfig::GetPersonalPanicBuyItemCfg(int item_idx)
{
	if (item_idx >= 0 && item_idx <= m_personal_panic_buy_cfg.cfg_count)
	{
		return &m_personal_panic_buy_cfg.cfg_list[item_idx];
	}

	return NULL;
}

const CSATouzijihuaCfg * CombineServerActivityConfig::GetTouzijihuaCfg(int phase)
{
	if (phase < 0 || phase >= static_cast<int>(m_touzijihua_reward_cfg_vec.size()))
	{
		return nullptr;
	}

	return &m_touzijihua_reward_cfg_vec[phase];
}

const CSAFoundationConfig * CombineServerActivityConfig::GetFoundationCfg(int chongzhi_num)
{
	for (const auto &cfg : m_foundation_cfg_vec)
	{
		if (cfg.chongzhi_gold == chongzhi_num)
		{
			return &cfg;
		}
	}

	return nullptr;
}

int CombineServerActivityConfig::GetFoundationRewardGold(int reward_index, int reward_times, int delta_level)
{
	if (reward_index < 0 || reward_index >= static_cast<int>(m_foundation_cfg_vec.size()))
	{
		return 0;
	}

	const CSAFoundationConfig &cfg = m_foundation_cfg_vec[reward_index];

	if (reward_times < 0 || reward_times >= static_cast<int>(cfg.reward_cfg_vec.size()))
	{
		return 0;
	}

	if (delta_level < cfg.reward_cfg_vec[reward_times].need_up_level)
	{
		return 0;
	}

	return cfg.reward_cfg_vec[reward_times].reward_gold;
}

int CombineServerActivityConfig::InitSubActivityTimeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int sub_type = 0;
	while (data_element != NULL)
	{
		if (!GetSubNodeValue(data_element, "sub_type", sub_type) || sub_type <= CSA_SUB_TYPE_INVALID || sub_type >= CSA_SUB_TYPE_MAX)
		{
			return -1;
		}

		CSATimeConfig &config = m_time_config_list[sub_type];
		config.sub_type = sub_type;

		int is_open = 0;
		if (!GetSubNodeValue(data_element, "is_open", is_open))
		{
			return -3;
		}
		config.is_open = (0 != is_open);

		if (!GetSubNodeValue(data_element, "begin_day", config.begin_day) || (config.is_open && config.begin_day <= 0))
		{
			return -4;
		}
		if (!GetSubNodeValue(data_element, "end_day", config.end_day) || (config.is_open && config.end_day < config.begin_day))
		{
			return -5;
		}
		if (!GetSubNodeValue(data_element, "end_time", config.end_time) || (config.is_open && (config.end_time < 0 || config.end_time > 2400)))
		{
			return -6;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int CombineServerActivityConfig::InitRankRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		int sub_type = 0;
		if (!GetSubNodeValue(data_element, "sub_type", sub_type) ||
			(!CombineServerActivityConfig::IsRankSubActivityType(sub_type) && CSA_SUB_TYPE_BOSS != sub_type))	//策划需求，合服boss排行榜需要显示10个玩家信息
		{
			return -1;
		}

		if (m_rank_reward_list[sub_type].IsValid())
		{
			return -2;
		}

		CSARankRewardConfig &cfg_item = m_rank_reward_list[sub_type];
		cfg_item.sub_type = sub_type;

		if (!GetSubNodeValue(data_element, "rank_limit", cfg_item.rank_limit))
		{
			return -3;
		}

		UNSTD_STATIC_CHECK(3 == COMBINE_SERVER_ACTIVITY_RANK_REWARD_ROLE_NUM);

		{
			TiXmlElement *reward_item = data_element->FirstChildElement("reward_item_1");
			if (NULL == reward_item)
			{
				return -100;
			}

			if (!cfg_item.rank_reward_items[0].ReadConfig(reward_item))
			{
				return -101;
			}
		}

		{
			TiXmlElement *reward_item = data_element->FirstChildElement("reward_item_2");
			if (NULL == reward_item)
			{
				return -110;
			}

			if (!cfg_item.rank_reward_items[1].ReadConfig(reward_item))
			{
				return -111;
			}
		}

		{
			TiXmlElement *reward_item = data_element->FirstChildElement("reward_item_3");
			if (NULL == reward_item)
			{
				return -120;
			}

			if (!cfg_item.rank_reward_items[2].ReadConfig(reward_item))
			{
				return -121;
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	for (int i = CSA_SUB_TYPE_INVALID + 1; i < CSA_SUB_TYPE_MAX; ++i)
	{
		if (CombineServerActivityConfig::IsRankSubActivityType(i) && NULL == this->GetCSARankRewardCfgBySubType(i))
		{
			return -20000;
		}
	}

	return 0;
}

int CombineServerActivityConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "roll_cost", m_roll_cfg.roll_cost) || m_roll_cfg.roll_cost <= 0)
	{
		return -1;
	}

	{
		int item_count = ItemConfigData::ReadConfigList(data_element, "gcz_chengzhu_reward", m_other_cfg.gcz_winner_item, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}
	}

	{
		int item_count = ItemConfigData::ReadConfigList(data_element, "gcz_camp_reward", m_other_cfg.gcz_camp_item, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -1000 + item_count;
		}
	}

	{
		int item_count = ItemConfigData::ReadConfigList(data_element, "xmz_mengzhu_reward", m_other_cfg.xmz_winner_item, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -10000 + item_count;
		}
	}

	{
		int item_count = ItemConfigData::ReadConfigList(data_element, "xmz_camp_reward", m_other_cfg.xmz_guild_item, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100000 + item_count;
		}
	}

	{
		TiXmlElement *kill_boss_item_element = data_element->FirstChildElement("kill_boss_reward");
		if (NULL == kill_boss_item_element)
		{
			return -142;
		}

		if (!m_other_cfg.kill_boss_reward_item.ReadConfig(kill_boss_item_element))
		{
			return -143;
		}

		TiXmlElement *boss_rank_master_reward_item_element = data_element->FirstChildElement("boss_rank_master_reward_item");
		if (NULL == boss_rank_master_reward_item_element)
		{
			return -145;
		}

		if (!m_other_cfg.boss_rank_master_reward_item.ReadConfig(boss_rank_master_reward_item_element))
		{
			return -146;
		}

		TiXmlElement *boss_rank_member_reward_item_element = data_element->FirstChildElement("boss_rank_member_reward_item");
		if (NULL == boss_rank_member_reward_item_element)
		{
			return -147;
		}

		if (!m_other_cfg.boss_rank_member_reward_item.ReadConfig(boss_rank_member_reward_item_element))
		{
			return -148;
		}

		if (!GetSubNodeValue(data_element, "kill_boss_reward_cost", m_other_cfg.kill_boss_reward_cost) || m_other_cfg.kill_boss_reward_cost <= 0)
		{
			return -144;
		}
	}

	{
		TiXmlElement *login_accumute_item_element = data_element->FirstChildElement("login_accumulate_reward");
		if (NULL == login_accumute_item_element)
		{
			return -152;
		}

		if (!m_login_gift_cfg.accumulate_reward.ReadConfig(login_accumute_item_element))
		{
			return -153;
		}

		if (!GetSubNodeValue(data_element, "need_accumulate_days", m_login_gift_cfg.need_accumulate_days) || m_login_gift_cfg.need_accumulate_days <= 0)
		{
			return -154;
		}
	}

	{
		if (!GetSubNodeValue(data_element, "touzi_jihua_buy_cost", m_other_cfg.touzi_jihua_buy_cost) || m_other_cfg.touzi_jihua_buy_cost <= 0)
		{
			return -155;
		}

		if (!GetSubNodeValue(data_element, "touzi_jihua_buy_reward_gold", m_other_cfg.touzi_jihua_buy_reward_gold) || m_other_cfg.touzi_jihua_buy_reward_gold < 0)
		{
			return -156;
		}

		if (!GetSubNodeValue(data_element, "gcz_sepcial_attr_add", m_other_cfg.gcz_sepcial_attr_add) || m_other_cfg.gcz_sepcial_attr_add < 0)
		{
			return -157;
		}

		if (!GetSubNodeValue(data_element, "gcz_sepcial_attr_add_limit", m_other_cfg.gcz_sepcial_attr_add_limit) || m_other_cfg.gcz_sepcial_attr_add_limit < 0)
		{
			return -158;
		}
	}

	return 0;
}

int CombineServerActivityConfig::InitRankQianggouCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int qianggou_cfg_count = 0;

	while (NULL != data_element)
	{
		if (qianggou_cfg_count >= COMBINE_SERVER_RANK_QIANGOU_ITEM_MAX_TYPE)
		{
			return -1;
		}

		CSAQianggouItemConfig &qg_cfg = m_rank_qianggou_itemlist[qianggou_cfg_count];

		if (!GetSubNodeValue(data_element, "limit_num", qg_cfg.limit_num) || qg_cfg.limit_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "cost", qg_cfg.cost) || qg_cfg.cost <= 0)
		{
			return -3;
		}

		TiXmlElement *reward_item_element = data_element->FirstChildElement("stuff_item");
		if (NULL == reward_item_element)
		{
			return -4;
		}

		if (!qg_cfg.stuff_item.ReadConfig(reward_item_element))
		{
			return -5;
		}

		++qianggou_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	if (COMBINE_SERVER_RANK_QIANGOU_ITEM_MAX_TYPE != qianggou_cfg_count)
	{
		return -20000;
	}

	return 0;
}

int CombineServerActivityConfig::InitRollCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		if (m_roll_cfg.cfg_count >= COMBINE_SERVER_ROLL_CFG_MAX_COUNT)
		{
			return -1;
		}

		CSARollConfigItem &cfg_item = m_roll_cfg.cfg_list[m_roll_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "seq", cfg_item.seq) || cfg_item.seq != m_roll_cfg.cfg_count)
		{
			return -2;
		}

		int is_broadcast = 0;
		if (!GetSubNodeValue(data_element, "is_broadcast", is_broadcast))
		{
			return -3;
		}
		cfg_item.is_broadcast = (0 != is_broadcast);

		if (!GetSubNodeValue(data_element, "weight", cfg_item.weight) || cfg_item.weight <= 0)
		{
			return -3;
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

		m_roll_cfg.total_weight += cfg_item.weight;
		++m_roll_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CombineServerActivityConfig::InitSingleChargeCfg(TiXmlElement *RootElement)
{

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1;
	}

	int last_charge_value = 0;

	while (NULL != data_element)
	{
		if (m_single_charge_cfg.cfg_count >= COMBINE_SERVER_SINGLE_CHARGE_CONFIG_MAX_COUNT)
		{
			return -2;
		}

		CSASingleChargeCfg::ConfigItem *cfg_item = &m_single_charge_cfg.cfg_list[m_single_charge_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "seq", cfg_item->seq) || cfg_item->seq != m_single_charge_cfg.cfg_count)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "charge_value", cfg_item->charge_value) || cfg_item->charge_value <= last_charge_value)
		{
			return -4;
		}
		last_charge_value = cfg_item->charge_value;

		TiXmlElement *reward_item = data_element->FirstChildElement("reward_item");
		if (NULL == reward_item)
		{
			return -5;
		}
		if (!cfg_item->reward_item.ReadConfig(reward_item))
		{
			return -6;
		}

		++m_single_charge_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int CombineServerActivityConfig::InitLoginGiftRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_login_gift_cfg.cfg_count = 0;

	int last_need_login_days = 0;

	while (NULL != data_element)
	{
		if (m_login_gift_cfg.cfg_count >= COMBINE_SERVER_LOGIN_GIFT_REWARD_CONFIG_MAX_COUNT)
		{
			return -1;
		}

		CSALoginGiftCfg::ConfigItem &cfg_item = m_login_gift_cfg.cfg_list[m_login_gift_cfg.cfg_count];

		if (!GetSubNodeValue(data_element, "need_login_days", cfg_item.need_login_days) || cfg_item.need_login_days <= last_need_login_days)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "seq", cfg_item.seq) || cfg_item.seq != m_login_gift_cfg.cfg_count)
		{
			return -3;
		}
		last_need_login_days = cfg_item.need_login_days;

		TiXmlElement *reward_item = data_element->FirstChildElement("reward_item");
		if (NULL == reward_item)
		{
			return -4;
		}

		if (!cfg_item.common_reward_item.ReadConfig(reward_item))
		{
			return -5;
		}

		TiXmlElement *vip_reward_item = data_element->FirstChildElement("vip_reward_item");
		if (NULL == vip_reward_item)
		{
			return -6;
		}

		if (!cfg_item.vip_reward_item.ReadConfig(vip_reward_item))
		{
			return -7;
		}

		++m_login_gift_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int CombineServerActivityConfig::InitServerPanicBuyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_server_panic_buy_cfg.cfg_count = 0;

	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_server_panic_buy_cfg.cfg_count || seq >= COMBINE_SERVER_SERVER_PANIC_BUY_ITEM_MAX_COUNT)
		{
			return -1;
		}

		CSAServerPanicBuyCfg::ConfigItem &cfg_item = m_server_panic_buy_cfg.cfg_list[m_server_panic_buy_cfg.cfg_count];
		cfg_item.seq = seq;

		if (!GetSubNodeValue(data_element, "gold_price", cfg_item.gold_price) || cfg_item.gold_price <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "server_limit_buy_count", cfg_item.server_limit_buy_count) || cfg_item.server_limit_buy_count <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "personal_limit_buy_count", cfg_item.personal_limit_buy_count) || cfg_item.personal_limit_buy_count <= 0)
		{
			return -4;
		}

		TiXmlElement *rewardItemElement = data_element->FirstChildElement("reward_item");
		if (NULL == rewardItemElement)
		{
			return -5;
		}

		if (!cfg_item.reward_item.ReadConfig(rewardItemElement))
		{
			return -6;
		}

		++m_server_panic_buy_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CombineServerActivityConfig::InitPersonalPanicBuyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	m_personal_panic_buy_cfg.cfg_count = 0;

	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_personal_panic_buy_cfg.cfg_count || seq >= COMBINE_SERVER_PERSONAL_PANIC_BUY_ITEM_MAX_COUNT)
		{
			return -1;
		}

		CSAPersonalPanicBuyCfg::ConfigItem &cfg_item = m_personal_panic_buy_cfg.cfg_list[m_personal_panic_buy_cfg.cfg_count];
		cfg_item.seq = seq;

		if (!GetSubNodeValue(data_element, "gold_price", cfg_item.gold_price) || cfg_item.gold_price <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "limit_buy_count", cfg_item.limit_buy_count) || cfg_item.limit_buy_count <= 0)
		{
			return -3;
		}

		TiXmlElement *rewardItemElement = data_element->FirstChildElement("reward_item");
		if (NULL == rewardItemElement)
		{
			return -4;
		}

		if (!cfg_item.reward_item.ReadConfig(rewardItemElement))
		{
			return -5;
		}

		++m_personal_panic_buy_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CombineServerActivityConfig::InitTouzijihuaCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	while (NULL != data_element)
	{
		CSATouzijihuaCfg cfg;
		int login_day = 0;
		if (!GetSubNodeValue(data_element, "login_day", login_day) || login_day <= 0 || login_day != static_cast<int>(m_touzijihua_reward_cfg_vec.size()) + 1)
		{
			return -1;
		}
		cfg.login_day = login_day;

		if (!GetSubNodeValue(data_element, "reward_gold", cfg.reward_gold) || cfg.reward_gold < 0)
		{
			return -2;
		}

		m_touzijihua_reward_cfg_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int CombineServerActivityConfig::InitFoundationCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -100000;
	}

	while (NULL != data_element)
	{
		int seq = -1;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0)
		{
			return -1;
		}

		int chongzhi_gold = 0;
		if (!GetSubNodeValue(data_element, "gold", chongzhi_gold) || chongzhi_gold <= 0)
		{
			return -2;
		}

		CSAFoundationConfig *cfg = nullptr;
		for (auto iter = m_foundation_cfg_vec.begin(); iter != m_foundation_cfg_vec.end(); ++iter)
		{
			if (iter->chongzhi_gold == chongzhi_gold)
			{
				cfg = &(*iter);
				break;
			}
		}

		if (nullptr == cfg)
		{
			CSAFoundationConfig new_cfg;
			new_cfg.seq = seq;
			new_cfg.chongzhi_gold = chongzhi_gold;
			m_foundation_cfg_vec.push_back(new_cfg);
			if (static_cast<int>(m_foundation_cfg_vec.size()) > COMBINE_SERVER_MAX_FOUNDATION_TYPE)
			{
				return -101;
			}

			cfg = &(*m_foundation_cfg_vec.rbegin());
		}

		if (nullptr == cfg)
		{
			return -100;
		}

		CSAFoundationConfig::CSAFoundationRewardCfg reward_cfg;
		if (!GetSubNodeValue(data_element, "need_up_level", reward_cfg.need_up_level) || reward_cfg.need_up_level <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "reward_gold", reward_cfg.reward_gold) || reward_cfg.reward_gold < 0)
		{
			return -7;
		}

		cfg->reward_cfg_vec.push_back(reward_cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

