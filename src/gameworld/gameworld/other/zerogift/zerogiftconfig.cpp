#include "zerogiftconfig.hpp"
#include "servercommon/configcommon.h"

ZeroGifgConfig::ZeroGifgConfig(): m_zero_gift_pahse_max(0)
{

}

ZeroGifgConfig::~ZeroGifgConfig()
{

}

bool ZeroGifgConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load ZeroGiftConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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

	return true;
}

const ZeroGiftPhaseCfg * ZeroGifgConfig::GetPhaseCfg(int seq)
{
	if (seq < 0 || seq >= ZERO_GIFT_PHASE_MAX || seq >= m_zero_gift_pahse_max) return NULL;

	ZeroGiftPhaseCfg &cfg = m_phase_cfg[seq];

	if (cfg.seq != seq) return NULL;

	return &cfg;
}

int ZeroGifgConfig::InitPhaseCfg(TiXmlElement *RootElement)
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

	m_zero_gift_pahse_max = 0;
	int last_seq = -1;
	while (NULL != data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= ZERO_GIFT_PHASE_MAX || seq != last_seq + 1)
		{
			return -1;
		}

		ZeroGiftPhaseCfg &cfg = m_phase_cfg[seq];
		cfg.seq = seq;
		last_seq = seq;

		if (!GetSubNodeValue(data_element, "level_limit", cfg.level_limit) || cfg.level_limit < 0 || cfg.level_limit > MAX_ROLE_LEVEL)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "vaild_buy_time", cfg.vaild_buy_time) || cfg.vaild_buy_time <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "buy_gold", cfg.buy_gold) || cfg.buy_gold < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "need_wait_time", cfg.need_wait_time) || cfg.need_wait_time < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "reward_gold", cfg.reward_gold) || cfg.reward_gold < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "active_level", cfg.active_level) || cfg.active_level < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "is_bind_gold", cfg.is_bind_gold) || cfg.is_bind_gold < 0)
		{
			return -8;
		}

		{
			TiXmlElement *element = data_element->FirstChildElement("gift_item_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("gift_item");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -101 - i;
				}

				if (!cfg.gift_item[i].ReadConfig(item_element))
				{
					return - 151 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}
		
		{
			for (int i = 0; i < ZeroGiftPhaseCfg::REWARD_DAY_COUNT; ++i)
			{
				char cfg_string[32] = { 0 };
				SNPRINTF(cfg_string, sizeof(cfg_string), "reward_item_list_%d", i);

				int count = ItemConfigData::ReadConfigList(data_element, cfg_string, cfg.reward_item_list[i], MAX_ATTACHMENT_ITEM_NUM);
				if (count < 0)
				{
					return -1000 + count;
				}
			}
		}

		++m_zero_gift_pahse_max;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}
