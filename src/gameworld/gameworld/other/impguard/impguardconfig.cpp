#include "impguardconfig.hpp"
#include "servercommon/servercommon.h"
#include "globalconfig/equipconfig.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "gameworld/checkresourcecenter.hpp"
#include <string>

ImpGuardConfig::ImpGuardConfig()
{
	memset(&m_other_cfg,0,sizeof(m_other_cfg));
	memset(&m_imp_cfg_list,0,sizeof(m_imp_cfg_list));
}

ImpGuardConfig::~ImpGuardConfig()
{
}

bool ImpGuardConfig::Init(const std::string & configname, std::string * err)
{
	PRE_LOAD_CONFIG;

	// ∆‰À˚≈‰÷√
	LOAD_CONFIG("other", InitOtherCfg);
	// –°πÌ≈‰÷√
	LOAD_CONFIG("imp", InitImpCfg);

	return true;
}

const ImpConfig * ImpGuardConfig::GetImpCfgByImpType(int imp_type) const
{
	if (imp_type <= 0 || imp_type > IMP_GUARD_MAX_IMP_TYPE)
	{
		return NULL;
	}

	return &m_imp_cfg_list[imp_type];
}

const ImpConfig * ImpGuardConfig::GetImpCfgByItemId(ItemID item_id) const
{
	for (int i = 1; i <= IMP_GUARD_MAX_IMP_TYPE; i++)
	{
		if (m_imp_cfg_list[i].item_id == item_id)
		{
			return &m_imp_cfg_list[i];
		}
	}

	return NULL;
}

int ImpGuardConfig::InitOtherCfg(TiXmlElement * RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}


	if (!GetSubNodeValue(data_element, "free_imp_type", m_other_cfg.free_imp_type) || m_other_cfg.free_imp_type < 0 || m_other_cfg.free_imp_type > IMP_GUARD_MAX_IMP_TYPE)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "free_imp_item_id", m_other_cfg.free_imp_item_id))// || NULL == ITEMPOOL->GetItem(m_other_cfg.free_imp_item_id))
	{
		return -2;
	}

	return 0;
}

int ImpGuardConfig::InitImpCfg(TiXmlElement * RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int imp_type = 0;
	int last_imp_type = 0;
	while (NULL != data_element)
	{
		if (!GetSubNodeValue(data_element, "imp_type", imp_type) || imp_type <= 0 || imp_type > IMP_GUARD_MAX_IMP_TYPE || imp_type != last_imp_type + 1)
		{
			return -1;
		}

		last_imp_type = imp_type;
		m_imp_cfg_list[imp_type].imp_type = imp_type;

		if (!GetSubNodeValue(data_element, "item_id", m_imp_cfg_list[imp_type].item_id) || NULL == ITEMPOOL->GetItem(m_imp_cfg_list[imp_type].item_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_per_exp", m_imp_cfg_list[imp_type].add_per_exp) || m_imp_cfg_list[imp_type].add_per_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "per_mianshang", m_imp_cfg_list[imp_type].per_mianshang) || m_imp_cfg_list[imp_type].per_mianshang < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "fangyu", m_imp_cfg_list[imp_type].fangyu) || m_imp_cfg_list[imp_type].fangyu < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "gongji", m_imp_cfg_list[imp_type].gongji) || m_imp_cfg_list[imp_type].gongji < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "maxhp", m_imp_cfg_list[imp_type].maxhp) || m_imp_cfg_list[imp_type].maxhp < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "is_auto_pick", m_imp_cfg_list[imp_type].is_auto_pick) || m_imp_cfg_list[imp_type].is_auto_pick < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "use_day", m_imp_cfg_list[imp_type].use_day) || m_imp_cfg_list[imp_type].use_day < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "gold_price", m_imp_cfg_list[imp_type].gold_price) || m_imp_cfg_list[imp_type].gold_price < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "bind_gold_price", m_imp_cfg_list[imp_type].bind_gold_price) || m_imp_cfg_list[imp_type].bind_gold_price < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "appe_image_id", m_imp_cfg_list[imp_type].appe_image_id) || m_imp_cfg_list[imp_type].appe_image_id < 0)
		{
			return -11;
		}
		if (!GetSubNodeValue(data_element, "is_bind_gold", m_imp_cfg_list[imp_type].is_bind_gold) || m_imp_cfg_list[imp_type].is_bind_gold < 0)
		{
			return -12;
		}
		

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}
