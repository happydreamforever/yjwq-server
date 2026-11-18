#include "vipconfig.hpp"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"

VipConfig::VipConfig() : m_qifu_cost_cfg_count(0)
{
	memset(m_auth_list, 0, sizeof(m_auth_list));
	memset(m_max_exp_list, 0, sizeof(m_max_exp_list));
}

VipConfig::~VipConfig()
{

}

bool VipConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024]= {0};
	int iRet = 0;

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo, "Load vip config [%s] Error.%s", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo, "Load vip config [%s] Error.cannot find root node.", configname.c_str());
		*err = errinfo;
		return false;
	}

	{
		// µÈ¼¶ÅäÖÃ
		TiXmlElement *lvl_element = RootElement->FirstChildElement("level");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [level].";
			return false;
		}

		iRet = InitLevelCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// Éý¼¶ÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("uplevel");
		if (NULL == root_element)
		{
			*err = configname + ": no [uplevel].";
			return false;
		}

		iRet = InitUplevelCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitUplevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// Éý¼¶ÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("level_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [level_reward].";
			return false;
		}

		iRet = InitLevelReward(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelReward failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// Æí¸£µÄÒ¡½±Àø»¨·ÑÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("qifu_cost");
		if (NULL == root_element)
		{
			*err = configname + ": no [qifu_cost].";
			return false;
		}

		iRet = InitQiFuCostCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQiFuCostCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// Æí¸£µÄ½á¹ûÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("qifu_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [qifu_reward].";
			return false;
		}

		iRet = InitQiFuRewardCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQiFuRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ÆäËû
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = InitOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// Æí¸£µÄÁìÈ¡½±ÀøµÄÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("qifu_times_reward");
		if (NULL == root_element)
		{
			*err = configname + ": no [qifu_times_reward].";
			return false;
		}

		iRet = InitQiFuTimesRewardCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitQiFuTimesRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// vipbuffÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("vipbuff");
		if (NULL == root_element)
		{
			*err = configname + ": no [vipbuff].";
			return false;
		}

		iRet = InitVipBuffcfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitVipBuffcfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	

	return true;
}

int VipConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int auth_type = 0;
		if (!GetSubNodeValue(dataElement, "auth_type", auth_type) || auth_type < 0 || auth_type >= VAT_MAX)
		{
			return -1;
		}

		char tag_name[32] = {0};

		for (int i = 0; i <= MAX_VIP_LEVEL; ++i)
		{
			SNPRINTF(tag_name, sizeof(tag_name), "param_%d", i);

			int param = 0;
			if (!GetSubNodeValue(dataElement, tag_name, param))
			{
				return -600;
			}

			m_auth_list[i][auth_type] = param;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int VipConfig::InitUplevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	int last_vip_level = -1;

	while (NULL != dataElement)
	{
		int vip_level = 0;
		if (!GetSubNodeValue(dataElement, "level", vip_level) || vip_level < 0 || vip_level > MAX_VIP_LEVEL || vip_level != last_vip_level + 1)
		{
			return -1;
		}
		last_vip_level = vip_level;

		if (!GetSubNodeValue(dataElement, "need_gold", m_max_exp_list[vip_level]) || m_max_exp_list[vip_level] <= 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	if (last_vip_level != MAX_VIP_LEVEL)
	{
		return -1000000;
	}

	return 0;
}

int VipConfig::InitLevelReward(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000000;
	}

	int last_seq = -1;

	while (NULL != dataElement)
	{
		int seq = 0;
		if (!GetSubNodeValue(dataElement, "seq", seq) || seq >= VipLevelReward::ITEM_CONFIG_MAX_COUNT || seq != last_seq + 1)
		{
			return -1;
		}
		last_seq = seq;

		VipLevelReward::ConfigItem &cfg_item = m_level_reward.cfg_list[seq];
		cfg_item.seq =seq;

		if (!GetSubNodeValue(dataElement, "level", cfg_item.need_level) || cfg_item.need_level <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "week_reward_num", cfg_item.week_reward_num) || cfg_item.week_reward_num <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "cost", cfg_item.cost) || cfg_item.cost <= 0)
		{
			return -5;
		}

		TiXmlElement *reward_item_element = dataElement->FirstChildElement("reward_item");
		if (NULL == reward_item_element)
		{
			return -3;
		}
		if (!cfg_item.reward_item.ReadConfig(reward_item_element))
		{
			return -4;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	m_level_reward.cfg_count = last_seq + 1;

	return 0;
}

int VipConfig::InitQiFuCostCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000000;
	}

	m_qifu_cost_cfg_count = 0;

	int last_max_times = 0;

	while (NULL != dataElement)
	{
		if (m_qifu_cost_cfg_count >= QIFU_COST_CFG_MAX_COUNT)
		{
			return -1000000;
		}

		QiFuCostConfig &qf_cost = m_qifu_cost_cfglist[m_qifu_cost_cfg_count];

		if (!GetSubNodeValue(dataElement, "min_buy_times", qf_cost.min_buy_times) ||  qf_cost.min_buy_times != last_max_times + 1)
		{
			return -1;
		}

		if(!GetSubNodeValue(dataElement, "max_buy_times", qf_cost.max_buy_times) || qf_cost.max_buy_times < qf_cost.min_buy_times)
		{
			return -2;
		}

		last_max_times = qf_cost.max_buy_times;

		if (!GetSubNodeValue(dataElement, "buy_coin_cost", qf_cost.buycoin_cost) || qf_cost.buycoin_cost <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "buy_yuanli_cost", qf_cost.buyyuanli_cost) || qf_cost.buyyuanli_cost <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "buy_xianhun_cost", qf_cost.buyxianhun_cost) || qf_cost.buyxianhun_cost <= 0)
		{
			return -5;
		}

		++ m_qifu_cost_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int VipConfig::InitQiFuTimesRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	int last_seq_list[QIFU_TYPE_MAX];

	for (int i = 0; i < QIFU_TYPE_MAX; ++ i)
	{
		last_seq_list[i] = -1;
	}

	while (NULL != dataElement)
	{
		int type = 0;
		if (!GetSubNodeValue(dataElement, "type", type) || type < 0 || type > QIFU_TYPE_MAX)
		{
			return -1;
		}

		QiFuTimesRewardConfig &reward_cfg = m_qifu_times_reward_cfg[type];
		reward_cfg.type = type;

		if (reward_cfg.cfg_count >= QiFuTimesRewardConfig::REWARD_CFG_ITEM_MAX_COUNT)
		{
			return -2000000;
		}

		int seq = -1;
		if (!GetSubNodeValue(dataElement, "seq", seq) || seq < 0 || seq >= QiFuTimesRewardConfig::REWARD_CFG_ITEM_MAX_COUNT || 
			seq != last_seq_list[type] + 1 || seq != reward_cfg.cfg_count)
		{
			return -2;
		}
		last_seq_list[type] = seq;

		QiFuTimesRewardConfig::QiFuRewardItemCfg &cfg_item = reward_cfg.cfg_list[reward_cfg.cfg_count];
		cfg_item.seq = seq;

		if (!GetSubNodeValue(dataElement, "need_count", cfg_item.need_count) || cfg_item.need_count <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "reward_coin_factor", cfg_item.reward_coin_factor) || cfg_item.reward_coin_factor < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "reward_xianhun_factor", cfg_item.reward_xianhun_factor) || cfg_item.reward_xianhun_factor < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "reward_yuanli_factor", cfg_item.reward_yuanli_factor) || cfg_item.reward_yuanli_factor < 0)
		{
			return -6;
		}

		if (cfg_item.reward_coin_factor <= 0 && cfg_item.reward_xianhun_factor <= 0 && cfg_item.reward_yuanli_factor <= 0)
		{
			return -7;
		}

		++ reward_cfg.cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}	

	return 0;
}

int VipConfig::InitQiFuRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	int last_level = 0;

	while (NULL != dataElement)
	{
		QiFuRewardConfig reward_cfg;

		if (!GetSubNodeValue(dataElement, "level", reward_cfg.level) || reward_cfg.level < 0 || reward_cfg.level > MAX_ROLE_LEVEL || reward_cfg.level != last_level + 1)
		{
			return -1;
		}
		last_level = reward_cfg.level;

		if (!GetSubNodeValue(dataElement, "coin", reward_cfg.coin) || reward_cfg.coin <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "yuanli", reward_cfg.yuanli) || reward_cfg.yuanli <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "xianhun", reward_cfg.xianhun) || reward_cfg.xianhun <= 0)
		{
			return -4;
		}

		m_qifu_reward_cfg[last_level] = reward_cfg;
		dataElement = dataElement->NextSiblingElement();
	}
// 
// 	if (last_level != MAX_ROLE_LEVEL)
// 	{
// 		return -100000;
// 	}

	return 0;
}

int VipConfig::InitVipBuffcfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_level = 0;
	while (NULL != dataElement)
	{
		VipBuffConfig vipbuff_cfg;
		if (!GetSubNodeValue(dataElement, "level", vipbuff_cfg.level) || vipbuff_cfg.level < 0 || vipbuff_cfg.level > MAX_VIP_LEVEL || vipbuff_cfg.level != last_level + 1)
		{
			return -1;
		}
		last_level = vipbuff_cfg.level;

		if (!GetSubNodeValue(dataElement, "maxhp", vipbuff_cfg.maxhp) || vipbuff_cfg.maxhp <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "gongji", vipbuff_cfg.gongji) || vipbuff_cfg.gongji <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", vipbuff_cfg.fangyu) || vipbuff_cfg.fangyu <= 0)
		{
			return -4;
		}

		m_vipbuff_cfg[vipbuff_cfg.level] = vipbuff_cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int VipConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "qifu_coin_free_times", m_other_cfg.qifu_coin_free_times) || m_other_cfg.qifu_coin_free_times < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "qifu_yuanli_free_times", m_other_cfg.qifu_yuanli_free_times) || m_other_cfg.qifu_yuanli_free_times < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "qifu_xianhun_free_times", m_other_cfg.qifu_xianhun_free_times) || m_other_cfg.qifu_xianhun_free_times < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "week_reward_id", m_other_cfg.week_reward_id) || m_other_cfg.week_reward_id < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "time_limit_vip_time", m_other_cfg.time_limit_vip_time) || m_other_cfg.time_limit_vip_time <= 0)
	{
		return -5;
	}

	return 0;
}

int VipConfig::GetAuthParam(int vip_level, int auth_type)
{
	if (vip_level < 0 || vip_level > MAX_VIP_LEVEL || auth_type < 0 || auth_type >= VAT_MAX)
	{
		return 0;
	}

	return m_auth_list[vip_level][auth_type];
}

int VipConfig::GetVipExpMaxByLevel(int vip_level)
{
	if (vip_level < 0 || vip_level > MAX_VIP_LEVEL)
	{
		return 999999999;
	}

	return m_max_exp_list[vip_level];
}

const VipLevelReward::ConfigItem * VipConfig::GetLevelReward(int seq)
{
	if (seq < 0 || seq >= VipLevelReward::ITEM_CONFIG_MAX_COUNT || seq >= m_level_reward.cfg_count)
	{
		return NULL;
	}

	return &m_level_reward.cfg_list[seq];
}

const VipBuffConfig *VipConfig::GetVipBuffCfg(int vip_level) const
{
	if (vip_level <= 0 || vip_level > MAX_VIP_LEVEL)
	{
		return NULL;
	}

	return &m_vipbuff_cfg[vip_level];
}

