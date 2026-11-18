#include "discountbuyconfig.hpp"
#include "servercommon/configcommon.h"

DiscountBuyConfig::DiscountBuyConfig() 
{

}

DiscountBuyConfig::~DiscountBuyConfig()
{

}

bool DiscountBuyConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load DiscountBuyConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// ½×¶ÎÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("phase_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not phase_cfg node ";
			return false;
		}

		iRet = this->InitPhaseCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitPhaseCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// ÎïÆ·ÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("item_cfg");
		if (NULL == root_element)
		{
			*err = path + " xml not item_cfg node ";
			return false;
		}

		iRet = this->InitItemCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitItemCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

const DiscountBuyPhaseConfig::ConfigItem * DiscountBuyConfig::GetPhaseCfg(int phase)
{
	if (phase >= 0 && phase < m_pahse_cfg.cfg_count && phase < DISCOUNT_BUY_PHASE_MAX_COUNT)
	{
		return &m_pahse_cfg.cfg_list[phase];
	}

	return NULL;
}

const DiscountBuyItemConfig::ConfigItem * DiscountBuyConfig::GetItemCfg(int seq)
{
	if (seq >= 0 && seq < m_item_cfg.cfg_count && seq < DiscountBuyItemConfig::CONFIG_ITEM_MAX_COUNT)
	{
		return &m_item_cfg.cfg_list[seq];
	}

	return NULL;
}

int DiscountBuyConfig::InitPhaseCfg(TiXmlElement *RootElement)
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

	m_pahse_cfg.cfg_count = 0;

	int last_active_level = 0;

	while (NULL != data_element)
	{
		int phase = 0;
		if (!GetSubNodeValue(data_element, "phase", phase) || phase != m_pahse_cfg.cfg_count || phase >= DISCOUNT_BUY_PHASE_MAX_COUNT)
		{
			return -1;
		}

		DiscountBuyPhaseConfig::ConfigItem &cfg_item = m_pahse_cfg.cfg_list[m_pahse_cfg.cfg_count];
		cfg_item.phase = phase;

		if (!GetSubNodeValue(data_element, "active_level", cfg_item.active_level) || cfg_item.active_level <= last_active_level)
		{
			return -2;
		}
		last_active_level = cfg_item.active_level;

		if (!GetSubNodeValue(data_element, "last_time", cfg_item.last_time_s) || cfg_item.last_time_s <= 0)
		{
			return -3;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("notice_mail_item");
		if (NULL == item_element)
		{
			return -4;
		}

		if (!cfg_item.notice_mail_item.ReadConfig(item_element))
		{
			return -5;
		}

		++ m_pahse_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int DiscountBuyConfig::InitItemCfg(TiXmlElement *RootElement)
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

	m_item_cfg.cfg_count = 0;

	int last_item_seq[DISCOUNT_BUY_PHASE_MAX_COUNT];
	
	for (int i = 0; i < DISCOUNT_BUY_PHASE_MAX_COUNT; ++ i)
	{
		last_item_seq[i] = -1;
	}

	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq != m_item_cfg.cfg_count || seq >= DiscountBuyItemConfig::CONFIG_ITEM_MAX_COUNT)
		{
			return -1;
		}

		DiscountBuyItemConfig::ConfigItem &cfg_item = m_item_cfg.cfg_list[m_item_cfg.cfg_count];
		cfg_item.seq = seq;

		if (!GetSubNodeValue(data_element, "phase", cfg_item.phase) || cfg_item.phase < 0 || 
			cfg_item.phase >= DISCOUNT_BUY_PHASE_MAX_COUNT || cfg_item.phase >= m_pahse_cfg.cfg_count)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "item_seq", cfg_item.item_seq) || cfg_item.item_seq != last_item_seq[cfg_item.phase] + 1)
		{
			return -3;
		}
		last_item_seq[cfg_item.phase] = cfg_item.item_seq;

		if (!GetSubNodeValue(data_element, "price", cfg_item.price) || cfg_item.price <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "buy_limit_count", cfg_item.buy_limit_count) || cfg_item.buy_limit_count <= 0 || cfg_item.buy_limit_count > 100)
		{
			return -5;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("reward_item");
		if (NULL == item_element)
		{
			return -6;
		}

		if (!cfg_item.item.ReadConfig(item_element))
		{
			return -7;
		}

		++ m_item_cfg.cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	for (int i = 0; i < DISCOUNT_BUY_PHASE_MAX_COUNT && i < m_pahse_cfg.cfg_count; ++ i)
	{
		if (DISCOUNT_BUY_ITEM_PER_PHASE <= last_item_seq[i])
		{
			return -30000;
		}
	}

	return 0;
}
