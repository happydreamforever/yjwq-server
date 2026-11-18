
#include "servercommon/servercommon.h"
#include "shenqiconfig.hpp"
#include "gameworld/gameworld/item/itempool.h"

ShenqiConfig::ShenqiConfig() : m_shenbing_uplevel_cfg_count(0), m_baojia_uplevel_cfg_count(0), m_shenbing_active_texiao_cfg_count(0), m_baojia_active_texiao_cfg_count(0),
	m_uplevel_addexp_cfg_count(0), m_uplevel_addexp_total_weight(0)
{
	
}

bool ShenqiConfig::Init(const std::string& config_path, std::string* err)
{
	int iRet = 0;
	char error_info[512] = { 0 };
	TiXmlDocument doc;

	if ("" == config_path || !doc.LoadFile(config_path))
	{
		*err = config_path + "LaodFile error" + doc.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = doc.RootElement();
	if (nullptr == RootElement)
	{
		*err = config_path + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement* other_element = RootElement->FirstChildElement("other");
		if (nullptr == other_element)
		{
			*err = config_path + " xml no [other] node.";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if(iRet)
		{
			sprintf(error_info, "%s:InitOtherCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* decompose_element = RootElement->FirstChildElement("decompose");
		if (nullptr == decompose_element)
		{
			*err = config_path + " xml no [decompose] node.";
			return false;
		}

		iRet = this->InitDecomposeCfg(decompose_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitDecomposeCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* shenbing_inlay_element = RootElement->FirstChildElement("shenbing_inlay");
		if (nullptr == shenbing_inlay_element)
		{
			*err = config_path + " xml no [shenbing_inlay] node.";
			return false;
		}

		iRet = this->InitShenbingInlayCfg(shenbing_inlay_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitShenbingInlayCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* shenbing_image_element = RootElement->FirstChildElement("shenbing_image");
		if (nullptr == shenbing_image_element)
		{
			*err = config_path + " xml no [shenbing_image] node.";
			return false;
		}

		iRet = this->InitShenbingImageCfg(shenbing_image_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitShenbingImageCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* shenbing_uplevel_element = RootElement->FirstChildElement("shenbing_uplevel");
		if (nullptr == shenbing_uplevel_element)
		{
			*err = config_path + " xml no [shenbing_uplevel] node.";
			return false;
		}

		iRet = this->InitShenbingUplevelCfg(shenbing_uplevel_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitShenbingUplevelCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* baojia_inlay_element = RootElement->FirstChildElement("baojia_inlay");
		if (nullptr == baojia_inlay_element)
		{
			*err = config_path + " xml no [baojia_inlay] node.";
			return false;
		}

		iRet = this->InitBaojiaInlayCfg(baojia_inlay_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitBaojiaInlayCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* baojia_image_element = RootElement->FirstChildElement("baojia_image");
		if (nullptr == baojia_image_element)
		{
			*err = config_path + " xml no [baojia_image] node.";
			return false;
		}

		iRet = this->InitBaojiaImageCfg(baojia_image_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitBaojiaImageCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* baojia_uplevel = RootElement->FirstChildElement("baojia_uplevel");
		if (nullptr == baojia_uplevel)
		{
			*err = config_path + " xml no [baojia_uplevel] node.";
			return false;
		}

		iRet = this->InitBaojiaUplevelCfg(baojia_uplevel);
		if (iRet)
		{
			sprintf(error_info, "%s:InitBaojiaUplevelCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* root_element = RootElement->FirstChildElement("uplevel_addexp");
		if (nullptr == root_element)
		{
			*err = config_path + " xml no [uplevel_addexp] node.";
			return false;
		}

		iRet = this->InitUplevelAddexpCfg(root_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitUplevelAddexpCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* root_element = RootElement->FirstChildElement("shenbing_texiao");
		if (nullptr == root_element)
		{
			*err = config_path + " xml no [shenbing_texiao] node.";
			return false;
		}

		iRet = this->InitShenbingActiveTeXiaoCfg(root_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitShenbingActiveTeXiaoCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}

	{
		TiXmlElement* root_element = RootElement->FirstChildElement("baojia_texiao");
		if (nullptr == root_element)
		{
			*err = config_path + " xml no [baojia_texiao] node.";
			return false;
		}

		iRet = this->InitBaojiagActiveTeXiaoCfg(root_element);
		if (iRet)
		{
			sprintf(error_info, "%s:InitBaojiagActiveTeXiaoCfg failed [%d]", config_path.c_str(), iRet);
			*err = error_info;
			return false;
		}
	}


	return true;
}

const ShenqiDecomposeCfg* ShenqiConfig::GetDecomposeCfg(const int item_id) const
{
	if (m_decompose_cfg_map.find(item_id) == m_decompose_cfg_map.end()) return nullptr;

	auto it = m_decompose_cfg_map.find(item_id);
	return &it->second;
}

const ShenqiInlayCfg* ShenqiConfig::GetShenBingInlayCfg(const short id, const short part_type) const
{
	int key = ConvertParamInt(id, part_type);
	if (m_shenbing_inlay_cfg_map.find(key) == m_shenbing_inlay_cfg_map.end()) return nullptr;

	auto it = m_shenbing_inlay_cfg_map.find(key);
	return &it->second;
}

const ShenqiImageCfg* ShenqiConfig::GetShenbingImageCfg(const short id) const
{
	if (id <= 0 || id >= SHENQI_MAX_ID)
	{
		return nullptr;
	}

	if (m_shenbing_image_cfg_list[id].id != id)
	{
		return nullptr;
	}

	return &m_shenbing_image_cfg_list[id];
}

const ShenqiUplevelCfg* ShenqiConfig::GetShenBingUplevelCfg(const int level) const
{
	for (int i = 0; i < m_shenbing_uplevel_cfg_count && i < SHENQI_UPLEVEL_MAX_LEVEL; ++i)
	{
		if (m_shenbing_uplevel_cfg_list[i].level == level)
		{
			return &m_shenbing_uplevel_cfg_list[i];
		}
	}

	return nullptr;
}

const ShenqiInlayCfg* ShenqiConfig::GetBaojiaInlayCfg(const short id, const short part_type) const
{
	int key = ConvertParamInt(id, part_type);
	if (m_baojia_inlay_cfg_map.find(key) == m_baojia_inlay_cfg_map.end()) return nullptr;

	auto it = m_baojia_inlay_cfg_map.find(key);
	return &it->second;
}

const ShenqiImageCfg* ShenqiConfig::GetBaojiaImageCfg(const short id) const
{
	if (id <= 0 || id >= SHENQI_MAX_ID)
	{
		return nullptr;
	}

	if (m_baojia_image_cfg_list[id].id != id)
	{
		return nullptr;
	}

	return &m_baojia_image_cfg_list[id];
}

const ShenqiUplevelCfg* ShenqiConfig::GetBaojieUplevelCfg(const int level) const
{
	for (int i = 0; i < m_baojia_uplevel_cfg_count && i < SHENQI_UPLEVEL_MAX_LEVEL; ++i)
	{
		if (m_baojia_uplevel_cfg_list[i].level == level)
		{
			return &m_baojia_uplevel_cfg_list[i];
		}
	}

	return nullptr;
}

const int ShenqiConfig::GetUplevelRandAddexp() const
{
	int rand_val = RandomNum(m_uplevel_addexp_total_weight);

	for (int i = 0; i < m_uplevel_addexp_cfg_count && i < SHENQI_UPLEVEL_ADDEXP_CFG_NUM_MAX; ++i)
	{
		if (rand_val < m_uplevel_addexp_cfg_list[i].weight)
		{
			return m_uplevel_addexp_cfg_list[i].addexp;
		}

		rand_val -= m_uplevel_addexp_cfg_list[i].weight;
	}

	return 0;
}

const ShenqiActiveTeXiaoCfg * ShenqiConfig::GetShenbingActiveTeXiaoCfg(const short shenqi_id) const
{
	for (int i = 0; i < SHENQI_MAX_ID; ++i)
	{
		if (m_shenbing_active_texiao_list[i].shenqi_id == shenqi_id)
		{
			return &m_shenbing_active_texiao_list[i];
		}
	}

	return nullptr;
}

const ShenqiActiveTeXiaoCfg * ShenqiConfig::GetBaojiaActiveTeXiaoCfg(const short shenqi_id) const
{
	for (int i = 0; i < SHENQI_MAX_ID; ++i)
	{
		if (m_baojia_active_texiao_list[i].shenqi_id == shenqi_id)
		{
			return &m_baojia_active_texiao_list[i];
		}
	}

	return nullptr;
}

int ShenqiConfig::InitOtherCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	if (!GetSubNodeValue(data_element, "shenbing_uplevel_stuff", m_other_cfg.shenbing_uplevel_stuff_id) ||
		nullptr == ITEMPOOL->GetItem(m_other_cfg.shenbing_uplevel_stuff_id))
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "baojia_uplevel_stuff_id", m_other_cfg.baojia_uplevel_stuff_id) ||
		nullptr == ITEMPOOL->GetItem(m_other_cfg.baojia_uplevel_stuff_id))
	{
		return -3;
	}

	//if (!GetSubNodeValue(data_element, "shenbing_active_texiao_stuff_id", m_other_cfg.shenbing_active_texiao_stuff_id) ||
	//	m_other_cfg.shenbing_active_texiao_stuff_id < 0)
	//{
	//	return -4;
	//}
	//if (!GetSubNodeValue(data_element, "shenbing_active_texiao_stuff_count", m_other_cfg.shenbing_active_texiao_stuff_count) ||
	//	m_other_cfg.shenbing_active_texiao_stuff_count < 0)
	//{
	//	return -4;
	//}

	if (!GetSubNodeValue(data_element, "shenbing_suit_trigger_quality", m_other_cfg.shenbing_suit_trigger_quality) || 
		m_other_cfg.shenbing_suit_trigger_quality <= SHENQI_QUALITY_TYPE_INVALID || 
		m_other_cfg.shenbing_suit_trigger_quality >= SHENQI_QUALITY_TYPE_MAX)
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "shenbing_suit_trigger_per", m_other_cfg.shenbing_suit_trigger_per) || 
		m_other_cfg.shenbing_suit_trigger_per < 0 || m_other_cfg.shenbing_suit_trigger_per > 100)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "shenbing_suit_duration_time", m_other_cfg.shenbing_suit_duration_time) || 
		m_other_cfg.shenbing_suit_duration_time < 0)
	{
		return -7;
	}

	//if (!GetSubNodeValue(data_element, "baojia_active_texiao_stuff_id", m_other_cfg.baojia_active_texiao_stuff_id) ||
	//	m_other_cfg.baojia_active_texiao_stuff_id < 0)
	//{
	//	return -8;
	//}
	//if (!GetSubNodeValue(data_element, "baojia_active_texiao_stuff_count", m_other_cfg.baojia_active_texiao_stuff_count) ||
	//	m_other_cfg.baojia_active_texiao_stuff_count < 0)
	//{
	//	return -8;
	//}

	if (!GetSubNodeValue(data_element, "baojia_suit_trigger_quality", m_other_cfg.baojia_suit_trigger_quality) ||
		m_other_cfg.baojia_suit_trigger_quality <= SHENQI_QUALITY_TYPE_INVALID ||
		m_other_cfg.baojia_suit_trigger_quality >= SHENQI_QUALITY_TYPE_MAX)
	{
		return -9;
	}

	return 0;
}

int ShenqiConfig::InitDecomposeCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	while (data_element != nullptr)
	{
		int stuff_id = 0;
		if (!GetSubNodeValue(data_element, "stuff_id", stuff_id) || nullptr == ITEMPOOL->GetItem(stuff_id) ||
			m_decompose_cfg_map.find(stuff_id) != m_decompose_cfg_map.end())
		{
			return -1;
		}

		ShenqiDecomposeCfg& cfg = m_decompose_cfg_map[stuff_id];
		cfg.item_id = stuff_id;

		cfg.get_item_count = ItemConfigData::ReadConfigList(data_element, "get_item", cfg.get_item_list, MAX_ATTACHMENT_ITEM_NUM);

		if (cfg.get_item_count <= 0)
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitShenbingInlayCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	int last_key = 0;
	int last_quality = 0;

	while (data_element != nullptr)
	{
		short id = -1;
		if (!GetSubNodeValue(data_element, "id", id) || id < 0 || id >= SHENQI_SUIT_NUM_MAX)
		{
			return -1;
		}

		short part_type = 0;
		if (!GetSubNodeValue(data_element, "part_type", part_type) || part_type < SHENQI_PART_TYPE_0 || part_type >= SHENQI_PART_TYPE_MAX)
		{
			return -2;
		}

		int key = ConvertParamInt(id, part_type);
		if (key != last_key)
		{
			last_key = key;
			last_quality = 0;
		}

		ShenqiInlayCfg& cfg = m_shenbing_inlay_cfg_map[key];
		cfg.id = id;
		cfg.part_type = part_type;

		int quality = -1;
		if (!GetSubNodeValue(data_element, "quality", quality) || quality != last_quality + 1 || quality <= SHENQI_QUALITY_TYPE_INVALID || quality >= SHENQI_QUALITY_TYPE_MAX)
		{
			return -5;
		}
		last_quality = quality;

		if (!GetSubNodeValue(data_element, "inlay_stuff_id", cfg.inlay_stuff_list[quality]) || nullptr == ITEMPOOL->GetItem(cfg.inlay_stuff_list[quality]))
		{
			return -6;
		}

		if (!cfg.attibute_config_list[quality].ReadConfig(data_element))
		{
			return -7;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitShenbingImageCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	int last_id = 0;

	while (data_element != nullptr)
	{
		short id = 0;
		if (!GetSubNodeValue(data_element, "id", id) || id != last_id + 1 || id >= SHENQI_MAX_ID)
		{
			return -1;
		}
		last_id = id;

		ShenqiImageCfg &cfg = m_shenbing_image_cfg_list[id];
		cfg.id = id;

		if (!GetSubNodeValue(data_element, "need_quality", cfg.need_quality) || cfg.need_quality <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "active_image_id", cfg.active_image_id) || cfg.active_image_id <= 0)
		{
			return -4;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitShenbingUplevelCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	m_shenbing_uplevel_cfg_count = 0;
	int last_level = 0;

	while (data_element != nullptr)
	{
		if (m_shenbing_uplevel_cfg_count >= SHENQI_UPLEVEL_MAX_LEVEL)
		{
			return -100;
		}

		ShenqiUplevelCfg& cfg = m_shenbing_uplevel_cfg_list[m_shenbing_uplevel_cfg_count];

		if (!GetSubNodeValue(data_element, "level", cfg.level) || cfg.level != last_level + 1)
		{
			return -1;
		}
		last_level = cfg.level;

		if (!GetSubNodeValue(data_element, "need_exp", cfg.need_exp) || cfg.need_exp <= 0)
		{
			return -2;
		}

		//if (GetSubNodeValue(data_element, "active_texiao_id", cfg.active_texiao_id))
		//{
		//	if (cfg.active_texiao_id <= 0 || cfg.active_texiao_id >= SHENQI_SUIT_NUM_MAX)
		//	{
		//		return -3;
		//	}
		//}

		if (!cfg.attibute_config.ReadConfig(data_element))
		{
			return -4;
		}

		++m_shenbing_uplevel_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitBaojiaInlayCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	int last_key = 0;
	int last_quality = 0;

	while (data_element != nullptr)
	{
		short id = -1;
		if (!GetSubNodeValue(data_element, "id", id) || id <= 0 || id >= SHENQI_SUIT_NUM_MAX)
		{
			return -1;
		}

		short part_type = 0;
		if (!GetSubNodeValue(data_element, "part_type", part_type) || part_type < SHENQI_PART_TYPE_0 || part_type >= SHENQI_PART_TYPE_MAX)
		{
			return -2;
		}

		int key = ConvertParamInt(id, part_type);
		if (key != last_key)
		{
			last_key = key;
			last_quality = 0;
		}

		ShenqiInlayCfg& cfg = m_baojia_inlay_cfg_map[key];
		cfg.id = id;
		cfg.part_type = part_type;

		int quality = -1;
		if (!GetSubNodeValue(data_element, "quality", quality) || quality != last_quality + 1 || quality <= SHENQI_QUALITY_TYPE_INVALID || quality >= SHENQI_QUALITY_TYPE_MAX)
		{
			return -5;
		}
		last_quality = quality;

		if (!GetSubNodeValue(data_element, "inlay_stuff_id", cfg.inlay_stuff_list[quality]) || nullptr == ITEMPOOL->GetItem(cfg.inlay_stuff_list[quality]))
		{
			return -6;
		}

		if (!cfg.attibute_config_list[quality].ReadConfig(data_element))
		{
			return -7;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitBaojiaImageCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	int last_id = 0;

	while (data_element != nullptr)
	{
		short id = 0;
		if (!GetSubNodeValue(data_element, "id", id) || id != last_id + 1 || id >= SHENQI_MAX_ID)
		{
			return -1;
		}
		last_id = id;

		ShenqiImageCfg &cfg = m_baojia_image_cfg_list[id];
		cfg.id = id;

		if (!GetSubNodeValue(data_element, "need_quality", cfg.need_quality) || cfg.need_quality <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "active_image_id", cfg.active_image_id) || cfg.active_image_id <= 0)
		{
			return -4;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitBaojiaUplevelCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	m_baojia_uplevel_cfg_count = 0;
	int last_level = 0;

	while (data_element != nullptr)
	{
		if (m_baojia_uplevel_cfg_count >= SHENQI_UPLEVEL_MAX_LEVEL)
		{
			return -100;
		}

		ShenqiUplevelCfg& cfg = m_baojia_uplevel_cfg_list[m_baojia_uplevel_cfg_count];

		if (!GetSubNodeValue(data_element, "level", cfg.level) || cfg.level != last_level + 1)
		{
			return -1;
		}
		last_level = cfg.level;

		if (!GetSubNodeValue(data_element, "need_exp", cfg.need_exp) || cfg.need_exp <= 0)
		{
			return -2;
		}

		//if (GetSubNodeValue(data_element, "active_texiao_id", cfg.active_texiao_id))
		//{
		//	if (cfg.active_texiao_id <= 0 || cfg.active_texiao_id >= SHENQI_SUIT_NUM_MAX)
		//	{
		//		return -3;
		//	}
		//}

		if (!cfg.attibute_config.ReadConfig(data_element))
		{
			return -4;
		}

		++m_baojia_uplevel_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitUplevelAddexpCfg(TiXmlElement* RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	m_uplevel_addexp_total_weight = 0;
	m_uplevel_addexp_cfg_count = 0;

	while (data_element != nullptr)
	{
		if (m_uplevel_addexp_cfg_count >= SHENQI_UPLEVEL_ADDEXP_CFG_NUM_MAX)
		{
			return -100;
		}

		ShenqiUplevelAddexpCfg& cfg = m_uplevel_addexp_cfg_list[m_uplevel_addexp_cfg_count];

		if (!GetSubNodeValue(data_element, "addexp", cfg.addexp) || cfg.addexp <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "weight", cfg.weight) || cfg.weight <= 0)
		{
			return -2;
		}

		m_uplevel_addexp_total_weight += cfg.weight;

		++m_uplevel_addexp_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	if (m_uplevel_addexp_total_weight <= 0) return -200;

	return 0;
}

int ShenqiConfig::InitShenbingActiveTeXiaoCfg(TiXmlElement * RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	m_shenbing_active_texiao_cfg_count = 0;

	while (data_element != nullptr)
	{
		if (m_shenbing_active_texiao_cfg_count >= SHENQI_SUIT_NUM_MAX)
		{
			return -100;
		}

		ShenqiActiveTeXiaoCfg &cfg = m_shenbing_active_texiao_list[m_shenbing_active_texiao_cfg_count];

		if (!GetSubNodeValue(data_element, "active_texiao_stuff_id", cfg.active_texiao_stuff_id) || cfg.active_texiao_stuff_id < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "active_texiao_stuff_count", cfg.active_texiao_stuff_count) || cfg.active_texiao_stuff_count <= 0)
		{
			return -2;
		}

		if (GetSubNodeValue(data_element, "seq", cfg.shenqi_id))
		{
			if (cfg.shenqi_id <= 0 || cfg.shenqi_id>= SHENQI_SUIT_NUM_MAX)
			{
				return -3;
			}
		}

		if (!cfg.attibute_config.ReadConfig(data_element))
		{
			return -4;
		}

		++m_shenbing_active_texiao_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int ShenqiConfig::InitBaojiagActiveTeXiaoCfg(TiXmlElement * RootElement)
{
	TiXmlElement* data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100;
	}

	m_baojia_active_texiao_cfg_count = 0;

	while (data_element != nullptr)
	{
		if (m_baojia_active_texiao_cfg_count >= SHENQI_UPLEVEL_MAX_LEVEL)
		{
			return -100;
		}

		ShenqiActiveTeXiaoCfg &cfg = m_baojia_active_texiao_list[m_baojia_active_texiao_cfg_count];
		if (!GetSubNodeValue(data_element, "active_texiao_stuff_id", cfg.active_texiao_stuff_id) || cfg.active_texiao_stuff_id < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "active_texiao_stuff_count", cfg.active_texiao_stuff_count) || cfg.active_texiao_stuff_count <= 0)
		{
			return -2;
		}

		if (GetSubNodeValue(data_element, "seq", cfg.shenqi_id))
		{
			if (cfg.shenqi_id <= 0 || cfg.shenqi_id >= SHENQI_SUIT_NUM_MAX)
			{
				return -3;
			}
		}

		if (!cfg.attibute_config.ReadConfig(data_element))
		{
			return -4;
		}

		++m_baojia_active_texiao_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}
