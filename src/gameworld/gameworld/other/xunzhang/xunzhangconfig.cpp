#include "xunzhangconfig.hpp"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"

XunZhangConfig::XunZhangConfig() : m_suit_cfg_count(0)
{

}

XunZhangConfig::~XunZhangConfig()
{

}

bool XunZhangConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load XunZhangConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// 等级属性
		TiXmlElement *element = RootElement->FirstChildElement("level_attr");
		if (NULL == element)
		{
			*err = path + " xml not level_attr node ";
			return false;
		}

		iRet = this->InitLevelCfg(element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitLevelCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	{
		// 套装属性
		TiXmlElement *element = RootElement->FirstChildElement("suit_attr");
		if (NULL == element)
		{
			*err = path + " xml not suit_attr node ";
			return false;
		}

		iRet = this->InitSuitCfg(element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitSuitCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int XunZhangConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		int xunzhang_id = 0;
		if (!GetSubNodeValue(dataElement, "xunzhang_id", xunzhang_id) || xunzhang_id < 0 || xunzhang_id >= MAX_XUNZHANG_COUNT)
		{
			return -1;
		}

		XunZhangLevelCfg &cfg = m_level_cfg_list[xunzhang_id];

		cfg.xunzhang_id = xunzhang_id;
		if (!GetSubNodeValue(dataElement, "level_limit", cfg.level_limit) || cfg.level_limit < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_id", cfg.uplevel_stuff_id) || NULL == ITEMPOOL->GetItem(cfg.uplevel_stuff_id)) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_num", cfg.uplevel_stuff_num) || cfg.uplevel_stuff_num <= 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(dataElement, "per_jingzhun", cfg.per_jingzhun) || cfg.per_jingzhun < 0) return -108;

		if (!GetSubNodeValue(dataElement, "per_baoji", cfg.per_baoji) || cfg.per_baoji < 0) return -109;

		if (!GetSubNodeValue(dataElement, "per_pofang", cfg.per_pofang) || cfg.per_pofang < 0) return -110;

		if (!GetSubNodeValue(dataElement, "per_mianshang", cfg.per_mianshang) || cfg.per_mianshang < 0) return -111;

		if (!GetSubNodeValue(dataElement, "per_monster_exp", cfg.per_monster_exp) || cfg.per_monster_exp < 0) return -112;

		if (!GetSubNodeValue(dataElement, "per_boss_hurt", cfg.per_boss_hurt) || cfg.per_boss_hurt < 0) return -113;

		if (!GetSubNodeValue(dataElement, "per_monster_hurt", cfg.per_monster_hurt) || cfg.per_monster_hurt < 0) return -114;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int XunZhangConfig::InitSuitCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	m_suit_cfg_count = 0;
	int last_total_level = 0;

	while (NULL != dataElement)
	{
		if (m_suit_cfg_count >= MAX_XUNZHANG_SUIT_CFG_COUNT)
		{
			return -100;
		}

		XunZhangSuitCfg &cfg = m_suit_cfg_list[m_suit_cfg_count];

		if (!GetSubNodeValue(dataElement, "total_level", cfg.total_level) || cfg.total_level < last_total_level)
		{
			return -1;
		}

		last_total_level = cfg.total_level;

		if (!GetSubNodeValue(dataElement, "mount_attr_add", cfg.mount_attr_add) || cfg.mount_attr_add < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "wing_attr_add", cfg.wing_attr_add) || cfg.wing_attr_add < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "halo_attr_add", cfg.halo_attr_add) || cfg.halo_attr_add < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "magic_bow_attr_add", cfg.magic_bow_attr_add) || cfg.magic_bow_attr_add < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "magic_wing_attr_add", cfg.magic_wing_attr_add) || cfg.magic_wing_attr_add < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "footprint_attr_add", cfg.footprint_attr_add) || cfg.footprint_attr_add < 0)
		{
			return -10;
		}

		m_suit_cfg_count++;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const XunZhangLevelCfg * XunZhangConfig::GetXunZhangLevelCfg(int xunzhang_id, int level)
{
	if (xunzhang_id < 0 || xunzhang_id >= MAX_XUNZHANG_COUNT)
	{
		return nullptr;
	}

	if (level < 0 || level > m_level_cfg_list[xunzhang_id].level_limit)
	{
		return nullptr;
	}

	m_level_cfg_cache = m_level_cfg_list[xunzhang_id];

	m_level_cfg_cache.CalcAllAttr(level);

	return &m_level_cfg_cache;
}

XunZhangSuitCfg * XunZhangConfig::GetXunZhangSuitCfg(int total_level)
{
	if (m_suit_cfg_count <= 0 || m_suit_cfg_count > MAX_XUNZHANG_SUIT_CFG_COUNT)
	{
		return NULL;
	}

	for (int i = m_suit_cfg_count - 1; i >= 0; i--)
	{
		if (total_level >= m_suit_cfg_list[i].total_level)
		{
			return &m_suit_cfg_list[i];
		}
	}

	return NULL;
}
