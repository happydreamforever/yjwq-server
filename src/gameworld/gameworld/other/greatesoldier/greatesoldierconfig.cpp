

#include "greatesoldierconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "servercommon/configcommon.h"
#include "item/itempool.h"

GreateSoldierConfig::GreateSoldierConfig() : m_current_max_seq(0), m_max_level(0), m_max_grade(0)
{
}

GreateSoldierConfig::~GreateSoldierConfig()
{
}


bool GreateSoldierConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("other", InitOtherCfg);

	LOAD_CONFIG("greate_soldier", InitGreateSoldierCfg);

	LOAD_CONFIG("grade", InitGradeCfg);

	LOAD_CONFIG("level", InitLevelCfg);

	LOAD_CONFIG("passive_skill", InitPassiveSkillCfg);

	LOAD_CONFIG("special_img", InitSpecialImgCfg);

	LOAD_CONFIG("special_img_uplevel", InitSpecialImgUplevelCfg);

	return true;
}

const GreateSoldierInfoConfig::CfgItem* GreateSoldierConfig::GetGreateSoldierCfg(int seq)
{
	if (!this->IsValidGreateSoldierSeq(seq)) return nullptr;

	return &m_greate_soldier_cfg.cfg_item_list[seq];
}

const GreateSoldierLevelConfig::CfgItem * GreateSoldierConfig::GetLevelCfg(int color, int level)
{
	if (!this->IsValidGreateSoldierColor(color) || !this->IsValidGreateSoldierLevel(level)) return nullptr;

	return &m_level_cfg.cfg_item_list[color][level];
}

const GreateSoldierPassiveSkillConfig::CfgItem * GreateSoldierConfig::GetPassiveSkillCfg(int seq)
{
	if (!this->IsValidPassiveSkillSeq(seq)) return nullptr;

	return &m_passive_skill_cfg.cfg_item_list[seq];
}

const GreateSoldierSpecialImgCfg * GreateSoldierConfig::GetSpecialImgCfg(int special_img_id)
{
	if (special_img_id <= 0 || special_img_id >= GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX)
	{
		return NULL;
	}

	if (m_greate_soldier_special_img_list[special_img_id].special_img_id == special_img_id)
	{
		return &m_greate_soldier_special_img_list[special_img_id];
	}

	return NULL;
}

const GreateSoldierSpecailImgUplevelCfg::LevelItem * GreateSoldierConfig::GetSpecialImgLevelCfg(int special_img_id, int level)
{
	if (special_img_id <= 0 || special_img_id >= GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX ||
		level < 0 || level > GREATE_SOLDIER_SPECIAL_IMG_LEVEL_MAX)
	{
		return NULL;
	}

	if (level > m_greate_soldier_special_img_uplevel_cfg_list[special_img_id].max_level ||
		m_greate_soldier_special_img_uplevel_cfg_list[special_img_id].level_item_list[level].level != level)
	{
		return NULL;
	}

	return &m_greate_soldier_special_img_uplevel_cfg_list[special_img_id].level_item_list[level];
}

int GreateSoldierConfig::GetGradeRate(int grade)
{
	if (!this->IsValidGreateSoldierGrade(grade)) return 0;

	return m_grade_cfg.cfg_item_list[grade].grade_rate;
}

int GreateSoldierConfig::GetGreateSoldierColor(int seq)
{
	if (!this->IsValidPassiveSkillSeq(seq)) return GREATE_SOLDIER_COLOR_INVALID;

	return m_greate_soldier_cfg.cfg_item_list[seq].color;
}

int GreateSoldierConfig::InitOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	if (!GetSubNodeValue(data_element, "max_level", m_other_cfg.max_level) || m_other_cfg.max_level <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "bianshen_duration_s", m_other_cfg.bianshen_duration_s) || m_other_cfg.bianshen_duration_s <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "bianshen_cd_s", m_other_cfg.bianshen_cd_s) || m_other_cfg.bianshen_cd_s <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "guangwu_shuxingdan", m_other_cfg.guangwu_shuxingdan) || NULL == ITEMPOOL->GetItem(m_other_cfg.guangwu_shuxingdan))
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "fazhen_shuxingdan", m_other_cfg.fazhen_shuxingdan) || NULL == ITEMPOOL->GetItem(m_other_cfg.fazhen_shuxingdan))
	{
		return -5;
	}


	if (!GetSubNodeValue(data_element, "small_goal_valid_day", m_other_cfg.small_goal_valid_day) || m_other_cfg.small_goal_valid_day < 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "small_goal_need_grade", m_other_cfg.small_goal_need_grade) || m_other_cfg.small_goal_need_grade <= 0)
	{
		return -7;
	}

	TiXmlElement *small_goal_reward_item = data_element->FirstChildElement("small_goal_reward_item");
	if (nullptr == small_goal_reward_item)
	{
		return -8;
	}

	if (!m_other_cfg.small_goal_reward_item.ReadConfig(small_goal_reward_item))
	{
		return -9;
	}

	if (!GetSubNodeValue(data_element, "small_goal_gold_price", m_other_cfg.small_goal_gold_price) || m_other_cfg.small_goal_gold_price <= 0)
	{
		return -10;
	}

	return 0;
}

int GreateSoldierConfig::InitGreateSoldierCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (data_element)
	{
		GreateSoldierInfoConfig::CfgItem cfg;
		if (!GetSubNodeValue(data_element, "seq", cfg.seq) || !IsValidGreateSoldierSeq(cfg.seq, true))
		{
			return -1;
		}
		m_current_max_seq = (m_current_max_seq > cfg.seq ? m_current_max_seq : cfg.seq);

		std::string name;
		if (!GetSubNodeValue(data_element, "name", name))
		{
			return -2;
		}
		if (name.length() >= sizeof(cfg.name))
		{
			return -3;
		}

		memcpy(cfg.name, name.c_str(), (int)name.length());
		cfg.name[name.length()] = '\0';

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "image_id", cfg.image_id) || cfg.image_id <= 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "color", cfg.color) || !IsValidGreateSoldierColor(cfg.color))
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "item_id", cfg.item_id) || NULL == ITEMPOOL->GetItem(cfg.item_id))
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "active_passive_skill_seq", cfg.active_passive_skill_seq) || !IsValidPassiveSkillSeq(cfg.active_passive_skill_seq))
		{
			return -15;
		}

		if (!GetSubNodeValue(data_element, "active_skill_type", cfg.active_skill_type) || cfg.active_skill_type < 0)
		{
			return -15;
		}

		m_greate_soldier_cfg.cfg_item_list[cfg.seq] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int GreateSoldierConfig::InitGradeCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int grade = 0, last_grade = -1;
	while (data_element)
	{
		GreateSoldierGradeConfig::CfgItem cfg;
		if (!GetSubNodeValue(data_element, "grade", grade) || !IsValidGreateSoldierGrade(grade, true) || (last_grade + 1) != grade)
		{
			return -1;
		}

		last_grade = grade;

		if (!GetSubNodeValue(data_element, "grade_rate", cfg.grade_rate) || cfg.grade_rate < 0)
		{
			return -2;
		}

		m_grade_cfg.cfg_item_list[grade] = cfg;

		m_max_grade = grade;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GreateSoldierConfig::InitLevelCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int color = -1;
	int level = -1;
	while (data_element)
	{
		GreateSoldierLevelConfig::CfgItem cfg;
		if (!GetSubNodeValue(data_element, "color", color) || !IsValidGreateSoldierColor(color))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "level", level) || !IsValidGreateSoldierLevel(level, true))
		{
			return -2;
		}

		m_max_level = (m_max_level > level ? m_max_level : level);

		if (!GetSubNodeValue(data_element, "item_id", cfg.item_id) || NULL == ITEMPOOL->GetItem(cfg.item_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "item_num", cfg.item_num) || cfg.item_num <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "need_exp", cfg.need_exp) || cfg.need_exp <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "add_exp", cfg.add_exp) || cfg.add_exp <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -17;
		}

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -18;
		}

		m_level_cfg.cfg_item_list[color][level] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GreateSoldierConfig::InitPassiveSkillCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (data_element)
	{
		GreateSoldierPassiveSkillConfig::CfgItem cfg;
		if (!GetSubNodeValue(data_element, "seq", cfg.seq) || !IsValidPassiveSkillSeq(cfg.seq))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "add_gongji_per", cfg.add_gongji_per) || cfg.add_gongji_per < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "add_fangyu_per", cfg.add_fangyu_per) || cfg.add_fangyu_per < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "add_maxhp_per", cfg.add_maxhp_per) || cfg.add_maxhp_per < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "add_hurt_increase", cfg.add_hurt_increase) || cfg.add_hurt_increase < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "add_hurt_reduce", cfg.add_hurt_reduce) || cfg.add_hurt_reduce < 0)
		{
			return -6;
		}

		m_passive_skill_cfg.cfg_item_list[cfg.seq] = cfg;

		data_element = data_element->NextSiblingElement();
	}


	return 0;
}

int GreateSoldierConfig::InitSpecialImgCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int special_img_id = 0;

	while (data_element)
	{
		if (!GetSubNodeValue(data_element, "special_img_id", special_img_id) || special_img_id <= 0 || special_img_id >= GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX)
		{
			return -1;
		}

		GreateSoldierSpecialImgCfg &special_img_cfg = m_greate_soldier_special_img_list[special_img_id];
		special_img_cfg.special_img_id = special_img_id;

		if (!GetSubNodeValue(data_element, "res_id", special_img_cfg.special_img_res_id) || special_img_cfg.special_img_res_id <= 0)
		{
			return -1;
		}

		TiXmlElement *active_item_element = data_element->FirstChildElement("active_item");
		if (NULL == active_item_element)
		{
			return -2;
		}

		if (!special_img_cfg.active_item.ReadConfig(active_item_element))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "system_open_day", special_img_cfg.system_open_day) || special_img_cfg.system_open_day <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "need_active_soldier_seq", special_img_cfg.need_active_soldier_seq) || special_img_cfg.need_active_soldier_seq < 0
			|| special_img_cfg.need_active_soldier_seq >= GREATE_SOLDIER_MAX_COUNT)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "gold_price", special_img_cfg.gold_price) || special_img_cfg.gold_price <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "add_other_soldier_attr_per", special_img_cfg.add_other_soldier_attr_per) || special_img_cfg.add_other_soldier_attr_per <= 0)
		{
			return -6;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int GreateSoldierConfig::InitSpecialImgUplevelCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int special_img_id = 0;
	int level = 0;

	while (data_element)
	{
		if (!GetSubNodeValue(data_element, "special_img_id", special_img_id) || special_img_id <= 0 || special_img_id >= GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX)
		{
			return -1;
		}

		GreateSoldierSpecailImgUplevelCfg &uplevel_cfg = m_greate_soldier_special_img_uplevel_cfg_list[special_img_id];
		uplevel_cfg.special_img_id = special_img_id;

		if (!GetSubNodeValue(data_element, "level", level) || level < 0 || level > GREATE_SOLDIER_SPECIAL_IMG_LEVEL_MAX || level != uplevel_cfg.max_level)
		{
			return -2;
		}

		GreateSoldierSpecailImgUplevelCfg::LevelItem &level_cfg = uplevel_cfg.level_item_list[level];
		level_cfg.level = level;

		if (!GetSubNodeValue(data_element, "maxhp", level_cfg.max_hp) || level_cfg.max_hp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "gongji", level_cfg.gongji) || level_cfg.gongji < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "fangyu", level_cfg.fangyu) || level_cfg.fangyu < 0)
		{
			return -5;
		}

		++uplevel_cfg.max_level;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}
