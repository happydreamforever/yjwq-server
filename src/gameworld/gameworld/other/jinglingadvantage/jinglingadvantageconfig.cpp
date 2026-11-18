#include "jinglingadvantageconfig.hpp"
#include "servercommon/configcommon.h"
#include "config/logicconfigmanager.hpp"
#include "config/monsterreplaceconfig.hpp"

JinglingAdvantageConfig::JinglingAdvantageConfig() : m_blue_gather_total_weight(0), m_purple_gather_total_weight(0)
{

}

JinglingAdvantageConfig::~JinglingAdvantageConfig()
{

}

bool JinglingAdvantageConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = { 0 };
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo, "%s: Load JinglingFazhen Config Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		// 其他
		TiXmlElement *element = RootElement->FirstChildElement("other");
		if (NULL == element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitJinglingAdvantageOtherCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitJinglingAdvantageOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 采集物
		TiXmlElement *element = RootElement->FirstChildElement("gather_info");
		if (NULL == element)
		{
			*err = configname + ": no [gather_info].";
			return false;
		}

		iRet = this->InitJinglingAdvantageGatherCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitJinglingAdvantageGatherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 其他
		TiXmlElement *element = RootElement->FirstChildElement("gather_pos");
		if (NULL == element)
		{
			*err = configname + ": no [gather_pos].";
			return false;
		}

		iRet = this->InitJinglingAdvantageGatherPosCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitJinglingAdvantageGatherPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// boss配置
		TiXmlElement *element = RootElement->FirstChildElement("boss_cfg");
		if (NULL == element)
		{
			*err = configname + ": no [boss_cfg].";
			return false;
		}

		iRet = this->InitJinglingAdvantageBossCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitJinglingAdvantageBossCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const JinglingAdvantageGatherCfg * JinglingAdvantageConfig::GetJinglingAdvantageRandGatherCfg(int type)
{
	int rand_weight = 0;
	switch (type)
	{
	case JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE:
		{
			if (m_blue_gather_total_weight <= 0)
			{
				return NULL;
			}
			rand_weight = rand() % m_blue_gather_total_weight;
		}
		break;

	case JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_PUEPLE:
		{
			if (m_purple_gather_total_weight <= 0)
			{
				return NULL;
			}
			rand_weight = rand() % m_purple_gather_total_weight;
		}
		break;

	default:
		return NULL;
	}

	for (std::map<int, JinglingAdvantageGatherCfg>::iterator it = m_jingling_gather_cfg_map.begin();
	it != m_jingling_gather_cfg_map.end(); ++it)
	{
		if (it->second.gather_type != type)
		{
			continue;
		}

		if (rand_weight < it->second.weight)
		{
			return &(it->second);
		}
		else
		{
			rand_weight -= it->second.weight;
		}
	}

	return NULL;
}

const JinglingAdvantageGatherCfg * JinglingAdvantageConfig::GetJinglingAdvantageGatherCfg(int gather_id)
{
	std::map<int, JinglingAdvantageGatherCfg>::iterator it = m_jingling_gather_cfg_map.find(gather_id);
	if (it != m_jingling_gather_cfg_map.end())
	{
		return &(it->second);
	}

	return NULL;
}

std::vector<JinglingAdvantageGatherPosCfg> & JinglingAdvantageConfig::GetJinglingAdvantageGatherRandPosCfg()
{
	return m_jingling_gather_pos_cfg_vec;
}

const JinglingAdvantageBossCfg * JinglingAdvantageConfig::GetJinglingAdvantageBossCfg(int vip_level)
{
	for (const auto &cfg : m_boss_cfg_vec)
	{
		if (vip_level >= cfg.vip_level_min && vip_level <= cfg.vip_level_max)
		{
			return &cfg;
		}
	}

	return nullptr;
}

bool JinglingAdvantageConfig::IsJingLingAdvantageBoss(unsigned short boss_id)
{
	unsigned short origin_boss_id = LOGIC_CONFIG->GetReMonsterCfg().GetOrginalWorldLevMonsterId(boss_id);
	for (const auto &cfg : m_boss_cfg_vec)
	{
		if (cfg.monster_id == origin_boss_id)
		{
			return true;
		}
	}

	return false;
}

int JinglingAdvantageConfig::InitJinglingAdvantageOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "times", m_other_cfg.times) || m_other_cfg.times <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "max_num", m_other_cfg.max_num) || m_other_cfg.max_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "min_num", m_other_cfg.min_num) || m_other_cfg.min_num <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "check_time_interval", m_other_cfg.check_time_interval) || m_other_cfg.check_time_interval <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "rate", m_other_cfg.rate) || m_other_cfg.rate <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "gather_time", m_other_cfg.gather_time) || m_other_cfg.gather_time <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "gather_level_limit", m_other_cfg.gather_level_limit) || m_other_cfg.gather_level_limit <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "skip_gather_consume", m_other_cfg.skip_gather_consume) || m_other_cfg.skip_gather_consume <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "skip_limit_level", m_other_cfg.skip_level_limit) || m_other_cfg.skip_level_limit <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "boss_max_drop_times", m_other_cfg.boss_max_drop_times) || m_other_cfg.boss_max_drop_times <= 0)
		{
			return -10;
		}
	}

	return 0;
}

int JinglingAdvantageConfig::InitJinglingAdvantageGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		JinglingAdvantageGatherCfg gather_cfg;

		if (!GetSubNodeValue(dataElement, "seq", gather_cfg.seq) || gather_cfg.seq < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "gather_type", gather_cfg.gather_type))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "gather_id", gather_cfg.gather_id) || gather_cfg.gather_id < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "weight", gather_cfg.weight) || gather_cfg.weight <= 0)
		{
			return -4;
		}

		int item_count = ItemConfigData::ReadConfigList(dataElement, "reward_item", gather_cfg.reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}

		switch (gather_cfg.gather_type)
		{
		case JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_BLUE:
			{
				m_blue_gather_total_weight += gather_cfg.weight;
			}
			break;
		case JinglingAdvantageGatherCfg::JINGLING_ADVANTAGE_GATHER_TYPE_PUEPLE:
			{
				m_purple_gather_total_weight += gather_cfg.weight;
			}
			break;

		default:
			return -6;
		}

		m_jingling_gather_cfg_map[gather_cfg.gather_id] = gather_cfg;
		dataElement = dataElement->NextSiblingElement();
	}

	if (m_blue_gather_total_weight <= 0)
	{
		return -7;
	}

	if (m_purple_gather_total_weight <= 0)
	{
		return -8;
	}

	return 0;
}

int JinglingAdvantageConfig::InitJinglingAdvantageGatherPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		JinglingAdvantageGatherPosCfg pos_cfg;

		if (!GetSubNodeValue(dataElement, "scene_id", pos_cfg.scene_id) || pos_cfg.scene_id <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", pos_cfg.pos.x) || pos_cfg.pos.x < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos_cfg.pos.y) || pos_cfg.pos.y < 0)
		{
			return -3;
		}

		m_jingling_gather_pos_cfg_vec.push_back(pos_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int JinglingAdvantageConfig::InitJinglingAdvantageBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		JinglingAdvantageBossCfg boss_cfg;

		if (!GetSubNodeValue(dataElement, "vip_level_min", boss_cfg.vip_level_min) || boss_cfg.vip_level_min < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "vip_level_max", boss_cfg.vip_level_max) || boss_cfg.vip_level_max < boss_cfg.vip_level_min)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "monster_id", boss_cfg.monster_id) || boss_cfg.monster_id <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "rate", boss_cfg.rate) || boss_cfg.rate <= 0)
		{
			return -4;
		}

		m_boss_cfg_vec.push_back(boss_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}