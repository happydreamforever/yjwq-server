#include "xianzunkaconfig.hpp"
#include "servercommon/configcommon.h"
#include "item/itempool.h"

XianZunKaConfig::XianZunKaConfig()
{

}

XianZunKaConfig::~XianZunKaConfig()
{

}

bool XianZunKaConfig::Init(const std::string &path, std::string *err)
{
	char error_info[512] = { 0 };
	int iRet = 0;

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		*err = path + " Load XianZunKaConfig Failed : " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (nullptr == RootElement)
	{
		*err = path + "xml no RootElement.\n";
		return false;
	}

	//ÏÉ×ð¿¨»ù´¡ÅäÖÃ
	{
		TiXmlElement *xianzunka_base_element = RootElement->FirstChildElement("other_cfg");
		if (nullptr == xianzunka_base_element)
		{
			*err = path + "xml no [other_cfg] node.\n";
			return false;
		}

		iRet = this->InitOtherCfg(xianzunka_base_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitOtherCfg failed [%d]", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	//ÏÉ×ð¿¨»ù´¡ÅäÖÃ
	{
		TiXmlElement *xianzunka_base_element = RootElement->FirstChildElement("xianzunka_base_cfg");
		if (nullptr == xianzunka_base_element)
		{
			*err = path + "xml no [xianzunka_base_cfg] node.\n";
			return false;
		}

		iRet = this->InitXianZunKaCfg(xianzunka_base_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitXianZunKaCfg failed [%d]", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	//ÏÉ×ð¿¨¸½¼ÓÅäÖÃ
	{
		TiXmlElement *xianzunka_addition_element = RootElement->FirstChildElement("xianzunka_addition_cfg");
		if (nullptr == xianzunka_addition_element)
		{
			*err = path + "xml no [xianzunka_addition_cfg] node.\n";
			return false;
		}

		iRet = this->InitXianZunKaAdditionCfg(xianzunka_addition_element);
		if (iRet)
		{
			sprintf(error_info, "%s InitXianZunKaAdditionCfg failed [%d]", path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	return true;
}

const XianZunKaBaseConfig * XianZunKaConfig::GetXianZunKaBaseCfg(int card_type)
{
	if (card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
	{
		return nullptr;
	}

	if (m_xianzunka_cfg_list[card_type].card_type != card_type)
	{
		return nullptr;
	}

	return &m_xianzunka_cfg_list[card_type];
}

const XianZunKaAdditionConfig * XianZunKaConfig::GetXianZunKaAdditionCfg(int card_type)
{
	if (card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
	{
		return nullptr;
	}

	if (m_xianzunka_addition_cfg_list[card_type].card_type != card_type)
	{
		return nullptr;
	}

	return &m_xianzunka_addition_cfg_list[card_type];
}

int XianZunKaConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");

	if (data_element != nullptr)
	{

	}

	return 0;
}

int XianZunKaConfig::InitXianZunKaCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	int card_type = 0;

	while (nullptr != data_element)
	{
		if (!GetSubNodeValue(data_element, "card_type", card_type) || card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
		{
			return -1;
		}

		XianZunKaBaseConfig &xianzunka_cfg = m_xianzunka_cfg_list[card_type];
		xianzunka_cfg.card_type = card_type;

		if (!GetSubNodeValue(data_element, "valid_day", xianzunka_cfg.valid_day) || xianzunka_cfg.valid_day <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "need_gold", xianzunka_cfg.need_gold) || xianzunka_cfg.need_gold <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "daily_reward_bind_gold", xianzunka_cfg.daily_reward_bind_gold) || xianzunka_cfg.daily_reward_bind_gold < 0)
		{
			return -4;
		}

		TiXmlElement *first_active_reward_item_element = data_element->FirstChildElement("first_active_reward");
		if (nullptr == first_active_reward_item_element)
		{
			return -5;
		}

		if (!xianzunka_cfg.first_reward_item.ReadConfig(first_active_reward_item_element))
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "active_item_id", xianzunka_cfg.active_item_id) || nullptr == ITEMPOOL->GetItem(xianzunka_cfg.active_item_id))
		{
			return -7;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int XianZunKaConfig::InitXianZunKaAdditionCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	int card_type = 0;

	while (nullptr != data_element)
	{
		if (!GetSubNodeValue(data_element, "card_type", card_type) || card_type < XIANZUNKA_TYPE_SILVER || card_type >= XIANZUNKA_TYPE_MAX)
		{
			return -1;
		}

		XianZunKaAdditionConfig &addition_cfg = m_xianzunka_addition_cfg_list[card_type];
		addition_cfg.card_type = card_type;

		if (!GetSubNodeValue(data_element, "add_exp_per", addition_cfg.add_exp_per) || addition_cfg.add_exp_per < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_equip_strength_succ_rate", addition_cfg.add_equip_strength_succ_rate) || addition_cfg.add_equip_strength_succ_rate < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_mount_grade_attrs_per", addition_cfg.add_mount_grade_attrs_per) || addition_cfg.add_mount_grade_attrs_per < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_wing_grade_attrs_per", addition_cfg.add_wing_grade_attrs_per) || addition_cfg.add_wing_grade_attrs_per < 0)
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}