#include "shuxingdanconfig.hpp"
#include "servercommon/servercommon.h"

ShuxingdanConfig::ShuxingdanConfig()
{

}

ShuxingdanConfig::~ShuxingdanConfig() 
{

}

bool ShuxingdanConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load ShuxingdanConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// ÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("reward");
		if (NULL == root_element)
		{
			*err = path + " xml not reward node ";
			return false;
		}

		iRet = this->InitShuxingdanCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitShuxingdanCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int ShuxingdanConfig::InitShuxingdanCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -100000;
	}

	while (NULL != dataElement)
	{
		ShuxingdanItemConfig cfg;

		if (!GetSubNodeValue(dataElement, "type", cfg.type) || cfg.type <= SHUXINGDAN_TYPE_INVALID || cfg.type >= SHUXINGDAN_TYPE_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "slot_idx", cfg.slot_idx) || cfg.slot_idx < 0) 
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) 
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) 
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) 
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) 
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) 
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) 
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "use_limit_num", cfg.use_limit_num) || cfg.use_limit_num <= 0) 
		{
			return -10;
		}

		long long key = ConvertParamToLongLong(cfg.type, cfg.slot_idx);

		if (m_shuxingdan_cfglist.end() != m_shuxingdan_cfglist.find(key))
		{
			return -1000;
		}

		m_shuxingdan_cfglist[key] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const ShuxingdanItemConfig * ShuxingdanConfig::GetShuxingdanItem(int type, int slot_idx)
{
	long long key = ConvertParamToLongLong(type, slot_idx);

	ShuxingdanItemMapIt it = m_shuxingdan_cfglist.find(key);
	if (it != m_shuxingdan_cfglist.end())
	{
		return &it->second;
	}

	return NULL;
}

