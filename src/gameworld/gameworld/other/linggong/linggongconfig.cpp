#include "linggongconfig.hpp"
#include "servercommon/servercommon.h"
#include "globalconfig/equipconfig.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "gameworld/checkresourcecenter.hpp"
#include <string>

LingGongConfig::LingGongConfig() : m_use_jinjie_card_reward_itemid(0), m_chengzhangdan_percent(0), m_temporary_image_time(0),
m_active_equip_grade(0), m_active_equip_skill_level(0), m_max_star_level(0)
{
	memset(m_equip_skill_level_cfg, 0, sizeof(m_equip_skill_level_cfg));
}

LingGongConfig::~LingGongConfig()
{
}

bool LingGongConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("other", InitOtherCfg);

	LOAD_CONFIG("level", InitLevelCfg);

	LOAD_CONFIG("grade", InitGradeCfg);

	LOAD_CONFIG("upgrade_prob", InitUpGradeProbCfg);

	LOAD_CONFIG("image_list", InitImageCfg);

	LOAD_CONFIG("special_img", InitSpecialImageCfg);

	LOAD_CONFIG("special_image_upgrade", InitSpecialImageUpgradeCfg);

	LOAD_CONFIG("up_start_stuff", InitUpStarStuffCfg);

	LOAD_CONFIG("up_start_exp", InitUpStarExpCfg);

	//LOAD_CONFIG("linggong_equip_info", InitEquipCfg);

	//LOAD_CONFIG("linggong_skill", InitSkillCfg);

	//LOAD_CONFIG("equip_skill_level", InitEquipSkillLevel);

	return true;
}

int LingGongConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");

	if (nullptr == data_element)
	{
		return -100000;
	}

	if (nullptr != data_element)
	{
		if (!GetSubNodeValue(data_element, "jinjie_card_upgrade_reward_id", m_use_jinjie_card_reward_itemid) || nullptr == ITEMPOOL->GetItem(m_use_jinjie_card_reward_itemid))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "chengzhangdan_percent", m_chengzhangdan_percent) || m_chengzhangdan_percent <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "temporary_image_time", m_temporary_image_time) || m_temporary_image_time < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "active_equip_grade", m_active_equip_grade) || !IsValidGrade(m_active_equip_grade))
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "active_equip_skill_level", m_active_equip_skill_level) || !IsValidLevel(m_active_equip_skill_level))
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "extra_attrs_per_grade", m_other_cfg.extra_attrs_per_grade) || m_other_cfg.extra_attrs_per_grade <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "extra_attrs_per", m_other_cfg.extra_attrs_per) || m_other_cfg.extra_attrs_per < 0)
		{
			return -7;
		}
	}

	return 0;
}

int LingGongConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");

	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_level = 0;
	while (nullptr != data_element)
	{
		LingGongLevelConfig cfg;

		if (!GetSubNodeValue(data_element, "level", cfg.linggong_level) || !IsValidLevel(cfg.linggong_level) || last_level + 1 != cfg.linggong_level)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		m_level_list[cfg.linggong_level] = cfg;

		last_level = cfg.linggong_level;

		data_element = data_element->NextSiblingElement();
	}

	if (last_level != LingGongParam::MAX_LEVEL)
	{
		return -2;
	}

	return 0;
}

int LingGongConfig::InitGradeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (nullptr != data_element)
	{
		short grade = 0;
		if (!GetSubNodeValue(data_element, "grade", grade) || !IsValidGrade(grade))
		{
			return -1;
		}

		LingGongGradeConfig &cfg = m_grade_cfg_list[grade];
		cfg.grade = grade;

		if (!GetSubNodeValue(data_element, "client_grade", cfg.client_grade) || !IsValidClientGrade(cfg.client_grade))
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "upgrade_stuff_id", cfg.upgrade_stuff_id) || nullptr == ITEMPOOL->GetItem(cfg.upgrade_stuff_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "upgrade_stuff2_id", cfg.upgrade_stuff2_id) || nullptr == ITEMPOOL->GetItem(cfg.upgrade_stuff2_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "upgrade_stuff_count", cfg.upgrade_stuff_count) || cfg.upgrade_stuff_count <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "coin", cfg.coin) || cfg.coin < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "image_id", cfg.active_image_id) || cfg.active_image_id <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "bless_val_limit", cfg.bless_val_limit) || cfg.bless_val_limit <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "broadcast", cfg.is_broadcast))
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "shuxingdan_limit", cfg.shuxingdan_limit) || cfg.shuxingdan_limit < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "chengzhangdan_limit", cfg.chengzhangdan_limit) || cfg.chengzhangdan_limit < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "is_clear_bless", cfg.is_clear_bless) || cfg.is_clear_bless < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "bless_addition", cfg.bless_addition) || cfg.bless_addition < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "equip_level_limit", cfg.equip_level_limit) || cfg.equip_level_limit < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(data_element, "movespeed", cfg.movespeed) || cfg.movespeed < 0) return -108;

		if (!GetSubNodeValue(data_element, "pack_num", cfg.pack_num) || cfg.pack_num <= 0) return -109;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitUpGradeProbCfg(TiXmlElement *RootElement)
{
	short last_high = -1;
	short last_grade = 0;

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	while (nullptr != data_element)
	{
		int grade = 0;
		if (!GetSubNodeValue(data_element, "grade", grade) || !IsValidGrade(grade))
		{
			return -1;
		}

		if (grade != last_grade) last_high = -1;

		LingGongUpGradeProbConfig cfg;

		if (!GetSubNodeValue(data_element, "low_bless", cfg.low_bless_val) || cfg.low_bless_val < 0)
		{
			return -3;
		}

		if (cfg.low_bless_val != last_high + 1)
		{
			return -20;
		}

		if (!GetSubNodeValue(data_element, "high_bless", cfg.high_bless_val) || cfg.high_bless_val < cfg.low_bless_val)
		{
			return -4;
		}

		last_high = cfg.high_bless_val;

		if (!GetSubNodeValue(data_element, "succ_rate", cfg.succ_rate) || cfg.succ_rate < 0 || cfg.succ_rate > 10000)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "fail_add_1_rate", cfg.fail_add_1_bless_rate) || cfg.fail_add_1_bless_rate < 0 || cfg.fail_add_1_bless_rate > 100)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "fail_add_2_rate", cfg.fail_add_2_bless_rate) || cfg.fail_add_2_bless_rate < 0 || cfg.fail_add_2_bless_rate > 100)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "fail_add_3_rate", cfg.fail_add_3_bless_rate) || cfg.fail_add_3_bless_rate < 0 || cfg.fail_add_3_bless_rate > 100)
		{
			return -8;
		}

		if (cfg.fail_add_1_bless_rate + cfg.fail_add_2_bless_rate + cfg.fail_add_3_bless_rate != 100)
		{
			return -9;
		}

		cfg.fail_add_2_bless_rate += cfg.fail_add_1_bless_rate;
		cfg.fail_add_3_bless_rate += cfg.fail_add_2_bless_rate;

		std::map<int, LingGongUpGradeProbList>::iterator iter = m_upgrade_prob_map.find(grade);
		if (m_upgrade_prob_map.end() != iter)
		{
			LingGongUpGradeProbList &cfg_list = iter->second;
			if (!cfg_list.Add(cfg))
			{
				return -50;
			}
		}
		else
		{
			LingGongUpGradeProbList cfg_list;
			cfg_list.grade = grade;
			cfg_list.Add(cfg);
			m_upgrade_prob_map[grade] = cfg_list;
		}

		last_grade = grade;

		data_element = data_element->NextSiblingElement();
	}

	for (std::map<int, LingGongUpGradeProbList>::const_iterator iter = m_upgrade_prob_map.begin(); m_upgrade_prob_map.end() != iter; ++iter)
	{
		const LingGongUpGradeProbList &cfg_list = iter->second;

		if (cfg_list.prob_count <= 0 || cfg_list.prob_count > LingGongUpGradeProbList::MAX_PROB_COUNT_PER_GRADE)
		{
			return -60;
		}
		const LingGongGradeConfig *grade_cfg = this->GetGradeConfig(cfg_list.grade);
		if (nullptr == grade_cfg)
		{
			return -100;
		}
		if (grade_cfg->bless_val_limit != cfg_list.prob_list[cfg_list.prob_count - 1].high_bless_val)
		{
			return -101;
		}
	}

	return 0;
}

int LingGongConfig::InitImageCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	while (nullptr != data_element)
	{
		int image_id = 0;
		if (!GetSubNodeValue(data_element, "image_id", image_id) || image_id < 0)
		{
			return -1;
		}

		LingGongImageConfig cfg;

		cfg.image_id = image_id;

		m_image_list[cfg.image_id] = cfg;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitSpecialImageCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	while (nullptr != data_element)
	{
		int image_id = 0;
		if (!GetSubNodeValue(data_element, "image_id", image_id) || !IsValidSpecialImageID(image_id))
		{
			return -1;
		}

		LingGongSpecialImgCfg &cfg_item = m_special_img_cfglist[image_id];
		if (cfg_item.IsValid())
		{
			return -2;
		}

		cfg_item.image_id = image_id;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitSpecialImageUpgradeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	int last_image_id = 0;
	int last_grade = -1;

	while (nullptr != data_element)
	{
		int image_id = 0;
		if (!GetSubNodeValue(data_element, "special_img_id", image_id) || !IsValidSpecialImageID(image_id))
		{
			return -1;
		}

		if (image_id != last_image_id)
		{
			last_image_id = image_id;
			last_grade = -1;
		}

		LingGongSpecialImgUpgradeCfgList &cfg_list = m_special_img_upgrade_map[image_id];

		cfg_list.max_grade = 0;
		if (!GetSubNodeValue(data_element, "grade", cfg_list.max_grade) || !IsValidSpecialImageGrade(cfg_list.max_grade) || cfg_list.max_grade != last_grade + 1)
		{
			return -2;
		}

		last_grade = cfg_list.max_grade;

		LingGongSpecialImgUpgradeCfg &cfg_item = cfg_list.upgrade_list[cfg_list.max_grade];
		cfg_item.grade = cfg_list.max_grade;

		if (!GetSubNodeValue(data_element, "stuff_id", cfg_item.stuff_id) || nullptr == ITEMPOOL->GetItem(cfg_item.stuff_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "stuff_num", cfg_item.stuff_num) || cfg_item.stuff_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "shuxingdan_count", cfg_item.shuxingdan_count) || cfg_item.shuxingdan_count < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "chengzhangdan_count", cfg_item.chengzhangdan_count) || cfg_item.chengzhangdan_count < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "equip_level", cfg_item.equip_level) || cfg_item.equip_level < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg_item.maxhp) || cfg_item.maxhp < 0) return -101;

		if (!GetSubNodeValue(data_element, "gongji", cfg_item.gongji) || cfg_item.gongji < 0) return -102;

		if (!GetSubNodeValue(data_element, "fangyu", cfg_item.fangyu) || cfg_item.fangyu < 0) return -103;

		if (!GetSubNodeValue(data_element, "mingzhong", cfg_item.mingzhong) || cfg_item.mingzhong < 0) return -104;

		if (!GetSubNodeValue(data_element, "shanbi", cfg_item.shanbi) || cfg_item.shanbi < 0) return -105;

		if (!GetSubNodeValue(data_element, "baoji", cfg_item.baoji) || cfg_item.baoji < 0) return -106;

		if (!GetSubNodeValue(data_element, "jianren", cfg_item.jianren) || cfg_item.jianren < 0) return -107;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitEquipCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	while (nullptr != data_element)
	{
		int equip_idx = 0;
		if (!GetSubNodeValue(data_element, "equip_idx", equip_idx) || !IsValidEquipIdx(equip_idx))
		{
			return -1;
		}

		LingGongEquipConifg &equip_cfg = m_equip_cfg_list[equip_idx];

		int level = 0;

		if (!GetSubNodeValue(data_element, "equip_level", level) || !IsValidEquipLevel(level))
		{
			return -2;
		}

		TiXmlElement *item_element = data_element->FirstChildElement("item");
		if (nullptr != item_element)
		{
			if (!equip_cfg.level_cfg[level].item.ReadConfig(item_element))
			{
				return -3;
			}
		}

		if (!GetSubNodeValue(data_element, "maxhp", equip_cfg.level_cfg[level].maxhp) || equip_cfg.level_cfg[level].maxhp < 0) return -101;

		if (!GetSubNodeValue(data_element, "gongji", equip_cfg.level_cfg[level].gongji) || equip_cfg.level_cfg[level].gongji < 0) return -102;

		if (!GetSubNodeValue(data_element, "fangyu", equip_cfg.level_cfg[level].fangyu) || equip_cfg.level_cfg[level].fangyu < 0) return -103;

		if (!GetSubNodeValue(data_element, "mingzhong", equip_cfg.level_cfg[level].mingzhong) || equip_cfg.level_cfg[level].mingzhong < 0) return -104;

		if (!GetSubNodeValue(data_element, "shanbi", equip_cfg.level_cfg[level].shanbi) || equip_cfg.level_cfg[level].shanbi < 0) return -105;

		if (!GetSubNodeValue(data_element, "baoji", equip_cfg.level_cfg[level].baoji) || equip_cfg.level_cfg[level].baoji < 0) return -106;

		if (!GetSubNodeValue(data_element, "jianren", equip_cfg.level_cfg[level].jianren) || equip_cfg.level_cfg[level].jianren < 0) return -107;

		if (!GetSubNodeValue(data_element, "add_percent", equip_cfg.level_cfg[level].add_percent) || equip_cfg.level_cfg[level].add_percent < 0) return -108;

		equip_cfg.max_level++;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	while (nullptr != data_element)
	{
		int skill_idx = 0;
		if (!GetSubNodeValue(data_element, "skill_idx", skill_idx) || !IsValidSkillIdx(skill_idx))
		{
			return -1;
		}

		int skill_level = 0;
		if (!GetSubNodeValue(data_element, "skill_level", skill_level) || !IsValidSkillLevel(skill_level))
		{
			return -2;
		}

		LingGongSkillConifg &cfg = m_skill_cfg_list[skill_idx][skill_level];
		cfg.index = skill_idx;
		cfg.skill_level = skill_level;

		if (!GetSubNodeValue(data_element, "skill_type", cfg.skill_type) || cfg.skill_type < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "grade", cfg.linggong_grade) || cfg.linggong_grade < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "uplevel_stuff_id", cfg.uplevel_stuff_id) || nullptr == ITEMPOOL->GetItem(cfg.uplevel_stuff_id))
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "uplevel_stuff_num", cfg.uplevel_stuff_num) || cfg.uplevel_stuff_num <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "param_a", cfg.param_a) || cfg.param_a < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "param_b", cfg.param_b) || cfg.param_b < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "param_c", cfg.param_c) || cfg.param_c < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "param_d", cfg.param_d) || cfg.param_d < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(data_element, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(data_element, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(data_element, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(data_element, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(data_element, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(data_element, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(data_element, "capability", cfg.capability) || cfg.capability < 0) return -108;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitUpStarExpCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	int last_star_level = -1;
	while (nullptr != data_element)
	{
		int star_level = 0;
		if (!GetSubNodeValue(data_element, "star_level", star_level) || !IsValidStartLevel(star_level) || last_star_level + 1 != star_level)
		{
			return -1;
		}

		LingGongUpStarExpCfg &cfg = m_upstar_exp_list[star_level];
		last_star_level = star_level;

		if (star_level > m_max_star_level)
		{
			m_max_star_level = star_level;
		}

		if (!GetSubNodeValue(data_element, "up_star_level_exp", cfg.up_star_level_exp) || cfg.up_star_level_exp <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "up_start_total_exp", cfg.up_start_total_exp) || cfg.up_start_total_exp < 0)
		{
			return -3;
		}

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

		if (!GetSubNodeValue(data_element, "movespeed", cfg.movespeed) || cfg.movespeed < 0)
		{
			return -11;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitUpStarStuffCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	int last_up_star_item_index = -1;
	while (nullptr != data_element)
	{
		int up_star_item_index = 0;
		if (!GetSubNodeValue(data_element, "up_star_item_index", up_star_item_index) || !IsValidStuffIdx(up_star_item_index) || up_star_item_index <= last_up_star_item_index)
		{
			return -1;
		}

		LingGongUpStarStuffCfg &cfg = m_upstar_item_list[up_star_item_index];
		cfg.up_star_item_index = up_star_item_index;

		last_up_star_item_index = up_star_item_index;

		if (!GetSubNodeValue(data_element, "up_star_item_id", cfg.up_star_item_id)|| nullptr == ITEMPOOL->GetItem(cfg.up_star_item_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "star_exp", cfg.star_exp) || cfg.star_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(data_element, "baoji_per", cfg.baoji_per) || cfg.baoji_per < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "baoji_mul", cfg.baoji_mul) || cfg.baoji_mul <= 0)
		{
			return -5;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int LingGongConfig::InitEquipSkillLevel(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -10000;
	}

	while (nullptr != data_element)
	{
		int equip_min_level = 0;
		if (!GetSubNodeValue(data_element, "equip_min_level", equip_min_level) || !IsValidSkillLevel(equip_min_level))
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "equip_skill_level", m_equip_skill_level_cfg[equip_min_level]) || m_equip_skill_level_cfg[equip_min_level] < 0)
		{
			return -2;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

const LingGongLevelConfig * LingGongConfig::GetLevelConfig(int linggong_level)
{
	if (!this->IsValidLevel(linggong_level))
	{
		return nullptr;
	}

	if (m_level_list[linggong_level].linggong_level != linggong_level)
	{
		return nullptr;
	}

	return &m_level_list[linggong_level];
}

const LingGongGradeConfig * LingGongConfig::GetGradeConfig(int grade)
{
	if (!IsValidGrade(grade))
	{
		return nullptr;
	}

	return &m_grade_cfg_list[grade];
}

const LingGongUpGradeProbConfig * LingGongConfig::GetUpGradeProbConfig(int grade, int bless_val)
{
	if (!IsValidGrade(grade))
	{
		return nullptr;
	}

	std::map<int, LingGongUpGradeProbList>::const_iterator iter = m_upgrade_prob_map.find(grade);
	if (m_upgrade_prob_map.end() != iter)
	{
		const LingGongUpGradeProbList &cfg_list = iter->second;

		for (int i = 0; i < cfg_list.prob_count && i < LingGongUpGradeProbList::MAX_PROB_COUNT_PER_GRADE; ++i)
		{
			if (cfg_list.prob_list[i].low_bless_val <= bless_val && bless_val <= cfg_list.prob_list[i].high_bless_val)
			{
				return &cfg_list.prob_list[i];
			}
		}
	}

	return nullptr;
}

const LingGongImageConfig * LingGongConfig::GetLingGongImage(int linggong_image_id)
{
	if (!IsValidImageID(linggong_image_id))
	{
		return nullptr;
	}

	if (m_image_list[linggong_image_id].image_id != linggong_image_id)
	{
		return nullptr;
	}

	return &m_image_list[linggong_image_id];
}

const LingGongSpecialImgCfg * LingGongConfig::GetSpecialImgCfg(int special_img_id)
{
	if (IsValidSpecialImageID(special_img_id))
	{
		if (m_special_img_cfglist[special_img_id].IsValid())
		{
			return &m_special_img_cfglist[special_img_id];
		}
	}

	return nullptr;
}


const LingGongSpecialImgUpgradeCfg * LingGongConfig::GetSpecialImgUpgradeCfg(int special_img_id, int grade)
{
	if (!IsValidSpecialImageID(special_img_id) || IsValidSpecialImageGrade(grade))
	{
		return nullptr;
	}

	LingGongSpecialImgUpgradeCfgMap::iterator iter = m_special_img_upgrade_map.find(special_img_id);
	if (iter != m_special_img_upgrade_map.end())
	{
		LingGongSpecialImgUpgradeCfgList &cfg_list = iter->second;

		if (grade > iter->second.max_grade)
		{
			return nullptr;
		}

		if (cfg_list.upgrade_list[grade].grade == grade)
		{
			return &cfg_list.upgrade_list[grade];
		}
	}

	return nullptr;
}

const LingGongEquipConifg * LingGongConfig::GetEquipCfg(int equip_idx)
{
	if (IsValidEquipIdx(equip_idx))
	{
		return &m_equip_cfg_list[equip_idx];
	}

	return nullptr;
}

const LingGongSkillConifg * LingGongConfig::GetSkillCfg(int skill_idx, int level)
{
	if (IsValidSkillIdx(skill_idx) && IsValidSkillLevel(level))
	{
		return &m_skill_cfg_list[skill_idx][level];
	}

	return nullptr;
}

const LingGongUpStarExpCfg * LingGongConfig::GetUpStarExpCfg(int star_level)
{
	if (!IsValidStartLevel(star_level) || m_upstar_exp_list[star_level].up_star_level_exp <= 0)
		return nullptr;

	return &m_upstar_exp_list[star_level];
}

const LingGongUpStarStuffCfg * LingGongConfig::GetUpStarStuffCfg(int stuff_index)
{
	if (!IsValidStuffIdx(stuff_index))
		return nullptr;

	return &m_upstar_item_list[stuff_index];
}

int LingGongConfig::GetEquipSkillLevel(int min_equip_level)
{
	if (min_equip_level >= m_active_equip_skill_level && IsValidEquipLevel(min_equip_level))
	{
		return m_equip_skill_level_cfg[min_equip_level];
	}

	return -1;
}

bool LingGongConfig::IsValidGrade(int grade)
{
	return grade > 0 && grade <= LingGongParam::MAX_GRADE;
}

bool LingGongConfig::IsValidClientGrade(int client_grade)
{
	return client_grade >= 0 && client_grade < LingGongParam::MAX_GRADE;
}

bool LingGongConfig::IsValidLevel(int level)
{
	return level >= 0 && level <= LingGongParam::MAX_LEVEL;
}

bool LingGongConfig::IsValidImageID(int image_id)
{
	return image_id > 0 && image_id <= LingGongParam::MAX_IMAGE_ID;
}

bool LingGongConfig::IsValidSpecialImageID(int image_id)
{
	return image_id > 0 && image_id <= LingGongParam::MAX_SPECIAL_IMAGE_ID;
}

bool LingGongConfig::IsValidSpecialImageGrade(int grade)
{
	return grade >= 0 && grade <= LingGongParam::MAX_UPGRADE_LIMIT;
}

bool LingGongConfig::IsValidEquipIdx(int equip_idx)
{
	return equip_idx >= 0 && equip_idx < LingGongParam::EQUIP_COUNT;
}

bool LingGongConfig::IsValidEquipLevel(int level)
{
	return level >= 0 && level <= LingGongParam::EQUIP_MAX_LEVEL;
}

bool LingGongConfig::IsValidSkillIdx(int skill_idx)
{
	return skill_idx >= 0 && skill_idx < LingGongParam::SKILL_COUNT;
}

bool LingGongConfig::IsValidSkillLevel(int level)
{
	return level >= 0 && level <= LingGongParam::SKILL_MAX_LEVEL;
}

bool LingGongConfig::IsValidStartLevel(int level)
{
	return level >= 0 && level <= LingGongParam::MAX_STAR_LEVEL;
}

bool LingGongConfig::IsValidStuffIdx(int stuff_idx)
{
	return stuff_idx >= 0 && stuff_idx < LingGongParam::MAX_UP_STAR_ITEM_COUNT;
}