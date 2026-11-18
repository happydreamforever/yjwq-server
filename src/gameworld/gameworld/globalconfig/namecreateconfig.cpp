#include "namecreateconfig.hpp"
#include "globalconfig/globalconfig.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"

NameCreateConfig::NameCreateConfig()
{

}

NameCreateConfig::~NameCreateConfig()
{

}

bool NameCreateConfig::Init(const std::string &configname, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		*err = configname + " Load fail: " + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + ": xml node error in root";
		return false;
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("random_name");
		if (NULL == root_element)
		{
			*err = configname + ": xml node error in root->degree";
			return false;
		}

		iRet = this->InitNameCreateConfig(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s:InitNameCreateConfig fail %d\n", configname.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

int NameCreateConfig::InitNameCreateConfig(TiXmlElement *RootElement)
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
	
	// Å®
	std::string female_first;
	if (!GetSubNodeValue(data_element, "female_first", female_first))
	{
		return -1;
	}
	F_STRSPLIT(m_female_first_vec, female_first, ",");
	if (m_female_first_vec.size() <= 0) return -2;
	
	std::string female_last;
	if (!GetSubNodeValue(data_element, "female_last", female_last))
	{
		return -3;
	}
	F_STRSPLIT(m_female_last_vec, female_last, ",");
	if (m_female_last_vec.size() <= 0) return -4;

	// ÄÐ
	std::string male_first;
	if (!GetSubNodeValue(data_element, "male_first", male_first))
	{
		return -5;
	}
	F_STRSPLIT(m_male_first_vec, male_first, ",");
	if (m_male_first_vec.size() <= 0) return -6;

	std::string male_last;
	if (!GetSubNodeValue(data_element, "male_last", male_last))
	{
		return -7;
	}
	F_STRSPLIT(m_male_last_vec, male_last, ",");
	if (m_male_last_vec.size() <= 0) return -8;

	return 0;
}

bool NameCreateConfig::GetRandName(GameName name)
{
	if (m_female_first_vec.size() <= 0 || m_female_last_vec.size() <= 0 || m_male_first_vec.size() <= 0 || m_male_last_vec.size() <= 0)
	{
		return false;
	}

	if (rand() % 2 > 0)
	{
		std::string first = m_female_first_vec[rand() % m_female_first_vec.size()];
		std::string last = m_female_last_vec[rand() % m_female_last_vec.size()];
		SNPRINTF(name, sizeof(GameName), "%s%s", first.c_str(), last.c_str());
	}
	else
	{
		std::string first = m_male_first_vec[rand() % m_male_first_vec.size()];
		std::string last = m_male_last_vec[rand() % m_male_last_vec.size()];
		SNPRINTF(name, sizeof(GameName), "%s%s", first.c_str(), last.c_str());
	}
	return true;
}

bool NameCreateConfig::GetRandName(GameName name, int rand_index, bool is_female)
{
	if (m_female_first_vec.size() <= 0 || m_female_last_vec.size() <= 0 || m_male_first_vec.size() <= 0 || m_male_last_vec.size() <= 0)
	{
		return false;
	}

	if (is_female)
	{
		std::string first = m_female_first_vec[rand_index % m_female_first_vec.size()];
		std::string last = m_female_last_vec[rand_index % m_female_last_vec.size()];
		SNPRINTF(name, sizeof(GameName), "%s%s", first.c_str(), last.c_str());
	}
	else
	{
		std::string first = m_male_first_vec[rand_index % m_male_first_vec.size()];
		std::string last = m_male_last_vec[rand_index % m_male_last_vec.size()];
		SNPRINTF(name, sizeof(GameName), "%s%s", first.c_str(), last.c_str());
	}
	return true;
}