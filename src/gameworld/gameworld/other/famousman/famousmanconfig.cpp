#include "famousmanconfig.hpp"
#include "servercommon/configcommon.h"

FamousManConfig::FamousManConfig()
{
	
}

FamousManConfig::~FamousManConfig()
{

}

bool FamousManConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load GoldVipConfig fail !\n %s", path.c_str(), document.ErrorDesc());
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
		// ÃûÈËÅäÖÃ
		TiXmlElement *root_element = RootElement->FirstChildElement("famous_man");
		if (NULL == root_element)
		{
			*err = path + " xml not goldvip_active node ";
			return false;
		}

		iRet = this->InitFamousManCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitFamousManCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int FamousManConfig::InitFamousManCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	int last_famous_type = 0;
	while (NULL != data_element)
	{
		int famous_man_type = 0;
		if (!GetSubNodeValue(data_element, "famous_type", famous_man_type) || famous_man_type <= FAMOUSN_MAN_INVAILD || famous_man_type >= FAMOUS_MAN_MAX_TYPE || famous_man_type <= last_famous_type)
		{
			return -1;
		}

		FamousManCfg &cfg = m_famous_man_cfg[famous_man_type];
		cfg.famous_type = famous_man_type;
		last_famous_type = famous_man_type;

		if (!GetSubNodeValue(data_element, "param_1", cfg.param_1) || cfg.param_1 <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "param_2", cfg.param_2) || cfg.param_2 < 0)
		{
			return -3;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const FamousManCfg * FamousManConfig::GetFamousManCfg(int famous_type)
{
	if (famous_type <= FAMOUSN_MAN_INVAILD || famous_type >= FAMOUS_MAN_MAX_TYPE)
	{
		return NULL;
	}

	if (m_famous_man_cfg[famous_type].famous_type != famous_type)
	{
		return NULL;
	}

	return &m_famous_man_cfg[famous_type];
}





