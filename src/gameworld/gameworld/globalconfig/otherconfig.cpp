#include "otherconfig.h"
#include "servercommon/configcommon.h"

OtherConfig::OtherConfig()
{
}

OtherConfig::~OtherConfig()
{

}

bool OtherConfig::Init(const std::string &path, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load OtherConfig Error,\n" + document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// 其他配置信息
		TiXmlElement *root_element = RootElement->FirstChildElement("other");
		if (NULL == root_element)
		{
			*err = path + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 红装收集
		TiXmlElement *root_element = RootElement->FirstChildElement("red_equip_collect");
		if (NULL == root_element)
		{
			*err = path + ": no [red_equip_collect].";
			return false;
		}

		iRet = this->InitRedEquipCollectCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRedEquipCollectCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 红装收集属性配置
		TiXmlElement *root_element = RootElement->FirstChildElement("red_equip_collect_attr");
		if (NULL == root_element)
		{
			*err = path + ": no [red_equip_collect_attr].";
			return false;
		}

		iRet = this->InitRedEquipCollectAttrCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRedEquipCollectAttrCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 红装收集其他
		TiXmlElement *root_element = RootElement->FirstChildElement("red_equip_collect_other");
		if (NULL == root_element)
		{
			*err = path + ": no [red_equip_collect_other].";
			return false;
		}

		iRet = this->InitRedEquipCollectOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRedEquipCollectOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 红装收集活动
		TiXmlElement *root_element = RootElement->FirstChildElement("red_equip_collect_act");
		if (NULL == root_element)
		{
			*err = path + ": no [red_equip_collect_act].";
			return false;
		}

		iRet = this->InitRedEquipCollectActCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitRedEquipCollectActCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	//--------------------------------------------------
	{
		// 橙装收集
		TiXmlElement *root_element = RootElement->FirstChildElement("orange_equip_collect");
		if (NULL == root_element)
		{
			*err = path + ": no [orange_equip_collect].";
			return false;
		}

		iRet = this->InitOrangeEquipCollectCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOrangeEquipCollectCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 橙装收集属性配置
		TiXmlElement *root_element = RootElement->FirstChildElement("orange_equip_collect_attr");
		if (NULL == root_element)
		{
			*err = path + ": no [orange_equip_collect_attr].";
			return false;
		}

		iRet = this->InitOrangeEquipCollectAttrCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOrangeEquipCollectAttrCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 橙装收集其他
		TiXmlElement *root_element = RootElement->FirstChildElement("orange_equip_collect_other");
		if (NULL == root_element)
		{
			*err = path + ": no [orange_equip_collect_other].";
			return false;
		}

		iRet = this->InitOrangeEquipCollectOtherCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOrangeEquipCollectOtherCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 橙装收集活动
		TiXmlElement *root_element = RootElement->FirstChildElement("orange_equip_collect_act");
		if (NULL == root_element)
		{
			*err = path + ": no [orange_equip_collect_act].";
			return false;
		}

		iRet = this->InitOrangeEquipCollectActCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOrangeEquipCollectActCfg failed %d", path.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const RedEquipCollectAttrConfig::CfgItem * OtherConfig::GetRedEquipCollectAttrCfg(int seq, int cnt)
{
	if (!IsValidRedEquipCollectAttrConfigSeqCount(seq, cnt))
	{
		return nullptr;
	}

	return &m_red_equip_collect_attr_cfg.cfg_item_list[seq * RED_EQUIP_COLLECT_SLOT_COUNT + cnt];
}

const RedEquipCollectConfig::CfgItem * OtherConfig::GetRedEquipCollectItemCfg(int seq, int prof)
{
	if (!IsValidRedEquipCollectConfigSeqProf(seq, prof))
	{
		return nullptr;
	}

	return &m_red_equip_collect_cfg.cfg_item_list[seq * PROF_TYPE_PROF_NO_LIMIT + prof];
}

const RedEquipCollectOtherConfig::CfgItem * OtherConfig::GetRedEquipCollectOtherCfg(int seq, int pro)
{
	if (!IsValidRedEquipCollectSeq(seq) || !m_red_equip_collect_other_cfg.cfg_item_list[seq][pro].has_read)
	{
		return nullptr;
	}
	if (!IsValidRedEquipCollectPro(pro))
	{
		return nullptr;
	}

	return &m_red_equip_collect_other_cfg.cfg_item_list[seq][pro];
}

const RedEquipCollectActConfig::CfgItem * OtherConfig::GetRedEquipCollectActCfg(int seq)
{
	if (!IsValidRedEquipActRewardSeq(seq))
	{
		return nullptr;
	}

	const auto &cfg_item = m_red_equip_collect_act_cfg.cfg_item_list[seq];
	if (!cfg_item.has_read)
	{
		return nullptr;
	}

	return &cfg_item;
}

//---------------------------------------------------------------------------------------------------
const OrangeEquipCollectAttrConfig::CfgItem * OtherConfig::GetOrangeEquipCollectAttrCfg(int seq, int cnt)
{
	if (!IsValidOrangeEquipCollectAttrConfigSeqCount(seq, cnt))
	{
		return nullptr;
	}

	return &m_orange_equip_collect_attr_cfg.cfg_item_list[seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT + cnt];
}

const OrangeEquipCollectConfig::CfgItem * OtherConfig::GetOrangeEquipCollectItemCfg(int seq, int prof)
{
	if (!IsValidOrangeEquipCollectConfigSeqProf(seq, prof))
	{
		return nullptr;
	}

	return &m_orange_equip_collect_cfg.cfg_item_list[seq * PROF_TYPE_PROF_NO_LIMIT + prof];
}

const OrangeEquipCollectOtherConfig::CfgItem * OtherConfig::GetOrangeEquipCollectOtherCfg(int seq)
{
	if (!IsValidOrangeEquipCollectSeq(seq) || !m_orange_equip_collect_other_cfg.cfg_item_list[seq].has_read)
	{
		return nullptr;
	}

	return &m_orange_equip_collect_other_cfg.cfg_item_list[seq];
}

const OrangeEquipCollectActConfig::CfgItem * OtherConfig::GetOrangeEquipCollectActCfg(int seq)
{
	if (!IsValidOrangeEquipActRewardSeq(seq))
	{
		return nullptr;
	}

	const auto &cfg_item = m_orange_equip_collect_act_cfg.cfg_item_list[seq];
	if (!cfg_item.has_read)
	{
		return nullptr;
	}

	return &cfg_item;
}

int OtherConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -10000;
	}

	if (!GetSubNodeValue(data_element, "cross_relive_gold", m_other_cfg.cross_relive_gold) || m_other_cfg.cross_relive_gold <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "cross_free_relive_time", m_other_cfg.cross_free_relive_time) || m_other_cfg.cross_free_relive_time <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "special_grid_open_level", m_other_cfg.special_grid_open_level) || m_other_cfg.special_grid_open_level <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "today_free_relive_num", m_other_cfg.today_free_relive_num) || m_other_cfg.today_free_relive_num < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "team_fb_assist_times", m_other_cfg.team_fb_assist_times) || m_other_cfg.team_fb_assist_times <= 0)
	{
		return -5;
	}

	TiXmlElement *assis_gift_element = data_element->FirstChildElement("team_fb_assist_gift");
	if (nullptr == assis_gift_element)
	{
		return -6;
	}

	if (!m_other_cfg.team_fb_assist_gift.ReadConfig(assis_gift_element))
	{
		return  -7;
	}

	if (!GetSubNodeValue(data_element, "red_equip_collect_active_puton_count", m_other_cfg.red_equip_collect_active_puton_count) || m_other_cfg.red_equip_collect_active_puton_count <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "disable_public_sale", m_other_cfg.disable_public_sale) || m_other_cfg.disable_public_sale < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(data_element, "orange_equip_collect_active_puton_count", m_other_cfg.orange_equip_collect_active_puton_count) || m_other_cfg.orange_equip_collect_active_puton_count <= 0)
	{
		return -10;
	}

	return 0;
}


int OtherConfig::InitRedEquipCollectCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0, prof = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !GetSubNodeValue(data_element, "prof", prof)) return -1000;

		if (prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT)
		{
			return -1001;
		}

		if (!this->IsValidRedEquipCollectConfigSeqProf(seq, prof, true)) return -1002;

		int ret = m_red_equip_collect_cfg.cfg_item_list[seq * PROF_TYPE_PROF_NO_LIMIT + prof].ReadConfig(data_element, seq, prof);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int OtherConfig::InitRedEquipCollectAttrCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0, collect_count = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !GetSubNodeValue(data_element, "collect_count", collect_count)) return -1000;

		if (!this->IsValidRedEquipCollectAttrConfigSeqCount(seq, collect_count, true)) return -1001;

		int ret = m_red_equip_collect_attr_cfg.cfg_item_list[seq * RED_EQUIP_COLLECT_SLOT_COUNT + collect_count].ReadConfig(data_element, seq, collect_count);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int OtherConfig::InitRedEquipCollectOtherCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !IsValidRedEquipCollectSeq(seq)) return -1000;
		int pro = 0;
		if (!GetSubNodeValue(data_element, "prof", pro) || !IsValidRedEquipCollectPro(pro)) return -2000;

		int ret = m_red_equip_collect_other_cfg.cfg_item_list[seq][pro].ReadConfig(data_element, seq, pro);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int OtherConfig::InitRedEquipCollectActCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !IsValidRedEquipActRewardSeq(seq)) return -1000;

		int ret = m_red_equip_collect_act_cfg.cfg_item_list[seq].ReadConfig(data_element, seq);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

//-------------------------------------------------------------------------------------------

inline bool OtherConfig::IsValidRedEquipCollectAttrConfigSeqCount(int seq, int cnt, bool is_init)
{
	if (seq < 0 || seq >= RED_EQUIP_COLLECT_SEQ_MAX_COUNT) return false;
	if (cnt <= 0 || cnt >= RED_EQUIP_COLLECT_SLOT_COUNT) return false;
	if (!is_init && !m_red_equip_collect_attr_cfg.cfg_item_list[seq * RED_EQUIP_COLLECT_SLOT_COUNT + cnt].has_read) return false;
	return true;
}

inline bool OtherConfig::IsValidRedEquipCollectConfigSeqProf(int seq, int prof, bool is_init)
{
	if (seq < 0 || seq >= RED_EQUIP_COLLECT_SEQ_MAX_COUNT) return false;
	if (prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT) return false;
	if (!is_init && !m_red_equip_collect_cfg.cfg_item_list[seq * PROF_TYPE_PROF_NO_LIMIT + prof].has_read) return false;
	return true;
}

//------------------------------------------------------------------------------------------------
int OtherConfig::InitOrangeEquipCollectCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0, prof = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !GetSubNodeValue(data_element, "prof", prof)) return -1000;

		if (prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT)
		{
			return -1001;
		}

		if (!this->IsValidOrangeEquipCollectConfigSeqProf(seq, prof, true)) return -1002;

		int ret = m_orange_equip_collect_cfg.cfg_item_list[seq * PROF_TYPE_PROF_NO_LIMIT + prof].ReadConfig(data_element, seq, prof);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int OtherConfig::InitOrangeEquipCollectAttrCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0, collect_count = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !GetSubNodeValue(data_element, "collect_count", collect_count)) return -1000;

		if (!this->IsValidOrangeEquipCollectAttrConfigSeqCount(seq, collect_count, true)) return -1001;

		int ret = m_orange_equip_collect_attr_cfg.cfg_item_list[seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT + collect_count].ReadConfig(data_element, seq, collect_count);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int OtherConfig::InitOrangeEquipCollectOtherCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !IsValidOrangeEquipCollectSeq(seq)) return -1000;

		int ret = m_orange_equip_collect_other_cfg.cfg_item_list[seq].ReadConfig(data_element, seq);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int OtherConfig::InitOrangeEquipCollectActCfg(TiXmlElement *root_element)
{
	auto data_element = root_element->FirstChildElement("data");
	while (data_element)
	{
		int seq = 0;
		if (!GetSubNodeValue(data_element, "seq", seq) || !IsValidOrangeEquipActRewardSeq(seq)) return -1000;

		int ret = m_orange_equip_collect_act_cfg.cfg_item_list[seq].ReadConfig(data_element, seq);
		if (ret != 0)
		{
			return ret;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

inline bool OtherConfig::IsValidOrangeEquipCollectAttrConfigSeqCount(int seq, int cnt, bool is_init)
{
	if (seq < 0 || seq >= ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT) return false;
	if (cnt <= 0 || cnt >= ORANGE_EQUIP_COLLECT_SLOT_COUNT) return false;
	if (!is_init && !m_orange_equip_collect_attr_cfg.cfg_item_list[seq * ORANGE_EQUIP_COLLECT_SLOT_COUNT + cnt].has_read) return false;
	return true;
}

inline bool OtherConfig::IsValidOrangeEquipCollectConfigSeqProf(int seq, int prof, bool is_init)
{
	if (seq < 0 || seq >= ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT) return false;
	if (prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT) return false;
	if (!is_init && !m_orange_equip_collect_cfg.cfg_item_list[seq * PROF_TYPE_PROF_NO_LIMIT + prof].has_read) return false;
	return true;
}

