#include "shengongconfig.hpp"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "gameworld/checkresourcecenter.hpp"
#include <string>

ShengongConfig::ShengongConfig() : m_use_jinjie_card_reward_itemid(0), m_chengzhangdan_percent(0),
		m_max_star_level(0)
{
	memset(m_equip_skill_level_cfg, 0, sizeof(m_equip_skill_level_cfg));
}

ShengongConfig::~ShengongConfig()
{

}

bool ShengongConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load Shengong OP Config Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();

	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		// 其他
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = InitOther(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOther failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 等级配置
		TiXmlElement *lvl_element = RootElement->FirstChildElement("level");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [level].";
			return false;
		}

		iRet = InitLevelCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 进阶配置
		TiXmlElement *grade_element = RootElement->FirstChildElement("grade");
		if (NULL == grade_element)
		{
			*err = configname + ": no [grade].";
			return false;
		}

		iRet = InitShengongGradeCfg(grade_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitShengongGradeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 进阶成功率配置
		TiXmlElement *upgrade_succ_element = RootElement->FirstChildElement("upgrade_prob");
		if (NULL == upgrade_succ_element)
		{
			*err = configname + ": no [upgrade_prob].";
			return false;
		}

		iRet = InitUpGradeProbCfg(upgrade_succ_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitUpGradeProbCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 进阶形象
		TiXmlElement *image_element = RootElement->FirstChildElement("image_list");
		if (NULL == image_element)
		{
			*err = configname + ": no [image_list].";
			return false;
		}

		iRet = InitImageCfg(image_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitImageCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 特殊形象配置
		TiXmlElement *spec_shengong_element = RootElement->FirstChildElement("special_img");
		if (NULL == spec_shengong_element)
		{
			*err = configname + ": no [special_img].";
			return false;
		}

		iRet = InitSpecialImageCfg(spec_shengong_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSpecialImageCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 神弓特殊形象进阶
		TiXmlElement *special_img_upgrade_element = RootElement->FirstChildElement("special_image_upgrade");
		if (NULL == special_img_upgrade_element)
		{
			*err = configname + ": no [special_image_upgrade].";
			return false;
		}

		iRet = InitSpecialImageUpgradeCfg(special_img_upgrade_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSpecialImageUpgradeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 装备配置
		TiXmlElement *shengong_equip_element = RootElement->FirstChildElement("old_shengong_equip_info");
		if (NULL == shengong_equip_element)
		{
			*err = configname + ": no [shengong_equip_element].";
			return false;
		}

		iRet = InitOldEquipCfg(shengong_equip_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitOldEquipCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 装备配置
		TiXmlElement *shengong_equip_element = RootElement->FirstChildElement("shengong_equip_info");
		if (NULL == shengong_equip_element)
		{
			*err = configname + ": no [shengong_equip_element].";
			return false;
		}

		iRet = InitEquipCfg(shengong_equip_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEquipCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 神弓技能
		TiXmlElement *shengong_skill_element = RootElement->FirstChildElement("shengong_skill");
		if (NULL == shengong_skill_element)
		{
			*err = configname + ": no [shengong_skill_element].";
			return false;
		}

		iRet = InitSkillCfg(shengong_skill_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitSkillCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 升星物品配置
		TiXmlElement *up_start_stuff = RootElement->FirstChildElement("up_start_stuff");
		if (NULL == up_start_stuff)
		{
			*err = configname + ": no [up_start_stuff].";
			return false;
		}

		iRet = InitUpStarStuffCfg(up_start_stuff);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitUpStarStuffCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 升星经验值配置
		TiXmlElement *up_start_exp = RootElement->FirstChildElement("up_start_exp");
		if (NULL == up_start_exp)
		{
			*err = configname + ": no [up_start_exp].";
			return false;
		}

		iRet = InitUpStarExpCfg(up_start_exp);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitUpStarExpCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 装备技能等级配置
		TiXmlElement *equip_skill_level = RootElement->FirstChildElement("equip_skill_level");
		if (NULL == equip_skill_level)
		{
			*err = configname + ": no [equip_skill_level].";
			return false;
		}

		iRet = InitEquipSkillLevel(equip_skill_level);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitEquipSkillLevel failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int ShengongConfig::InitOther(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "shengong_grade_reward_id", m_use_jinjie_card_reward_itemid) || NULL == ITEMPOOL->GetItem(m_use_jinjie_card_reward_itemid))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "chengzhangdan_percent", m_chengzhangdan_percent) || m_chengzhangdan_percent <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "active_equip_grade", m_active_equip_grade) || m_active_equip_grade < 0 || m_active_equip_grade > ShengongParam::MAX_GRADE)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "active_equip_skill_level", m_active_equip_skill_level) || m_active_equip_skill_level <= 0 || m_active_equip_skill_level > ShengongParam::EQUIP_MAX_LEVEL)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "extra_attrs_per_grade", m_other_cfg.extra_attrs_per_grade) || m_other_cfg.extra_attrs_per_grade <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "extra_attrs_per", m_other_cfg.extra_attrs_per) || m_other_cfg.extra_attrs_per < 0)
		{
			return -6;
		}
	}

	return 0;
}

int ShengongConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");

	int last_level = 0;
	while (NULL != dataElement)
	{
		int shengong_level = 0;
		if (!GetSubNodeValue(dataElement, "shengong_level", shengong_level) || shengong_level <= 0 || shengong_level > ShengongParam::MAX_LEVEL)
		{
			return -1;
		}

		ShengongLevelConfig cfg;
		cfg.shengong_level = shengong_level;

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		m_level_list[shengong_level] = cfg;
		last_level = shengong_level;

		dataElement = dataElement->NextSiblingElement();
	}

	if (last_level != ShengongParam::MAX_LEVEL)
	{
		return -2;
	}

	return 0;
}

int ShengongConfig::InitShengongGradeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		short grade = 0;
		if (!GetSubNodeValue(dataElement, "grade", grade) || grade < 0 || grade >= ShengongParam::MAX_GRADE)
		{
			return -1;
		}

		ShengongGradeConfig &cfg = m_grade_cfg_list[grade];
		cfg.grade = grade;

		if (!GetSubNodeValue(dataElement, "client_grade", cfg.client_grade) || cfg.client_grade < 0 || cfg.client_grade >=ShengongParam::MAX_GRADE)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "upgrade_stuff_id", cfg.upgrade_stuff_id) || NULL == ITEMPOOL->GetItem(cfg.upgrade_stuff_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "upgrade_stuff2_id", cfg.upgrade_stuff2_id) || NULL == ITEMPOOL->GetItem(cfg.upgrade_stuff2_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "upgrade_stuff_count", cfg.upgrade_stuff_count) || cfg.upgrade_stuff_count <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "coin", cfg.coin) || cfg.coin < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "image_id", cfg.active_image_id) || cfg.active_image_id <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "bless_val_limit", cfg.bless_val_limit) || cfg.bless_val_limit <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "broadcast", cfg.is_broadcast))
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "shuxingdan_limit", cfg.shuxingdan_limit) || cfg.shuxingdan_limit < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "chengzhangdan_limit", cfg.chengzhangdan_limit) || cfg.chengzhangdan_limit < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "is_clear_bless", cfg.is_clear_bless) || cfg.is_clear_bless < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "bless_addition", cfg.bless_addition) || cfg.bless_addition < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "equip_level_limit", cfg.equip_level_limit) || cfg.equip_level_limit < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(dataElement, "pack_num", cfg.pack_num) || cfg.pack_num < 0) return -108;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitUpGradeProbCfg(TiXmlElement *RootElement)
{
 	short last_high = -1;
 	short last_grade = 0;
 
 	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
 	while (NULL != dataElement)
 	{
 		int grade = 0;
 		if (!GetSubNodeValue(dataElement, "grade", grade) || grade < 0)
 		{
 			return -1;
 		}
 
 		if (grade != last_grade) last_high = -1;
 
 		ShengongUpGradeProbConfig cfg;
 
 		if (!GetSubNodeValue(dataElement, "low_bless", cfg.low_bless_val) || cfg.low_bless_val < 0)
 		{
 			return -3;
 		}
 
 		if (cfg.low_bless_val != last_high + 1) 
 		{
 			return -20;
 		}
 
 		if (!GetSubNodeValue(dataElement, "high_bless", cfg.high_bless_val) || cfg.high_bless_val < cfg.low_bless_val)
 		{
 			return -4;
 		}
 
 		last_high = cfg.high_bless_val;
 
 		if (!GetSubNodeValue(dataElement, "succ_rate", cfg.succ_rate) || cfg.succ_rate < 0 || cfg.succ_rate > 10000)
 		{
 			return -5;
 		}
 
 		if (!GetSubNodeValue(dataElement, "fail_add_1_rate", cfg.fail_add_1_bless_rate) || cfg.fail_add_1_bless_rate < 0 || cfg.fail_add_1_bless_rate > 100)
 		{
 			return -6;
 		}
 
 		if (!GetSubNodeValue(dataElement, "fail_add_2_rate", cfg.fail_add_2_bless_rate) || cfg.fail_add_2_bless_rate < 0 || cfg.fail_add_2_bless_rate > 100)
 		{
 			return -7;
 		}
 
 		if (!GetSubNodeValue(dataElement, "fail_add_3_rate", cfg.fail_add_3_bless_rate) || cfg.fail_add_3_bless_rate < 0 || cfg.fail_add_3_bless_rate > 100)
 		{
 			return -8;
 		}
 
 		if (cfg.fail_add_1_bless_rate + cfg.fail_add_2_bless_rate + cfg.fail_add_3_bless_rate != 100)
 		{
 			return -9;
 		}
 
 		cfg.fail_add_2_bless_rate += cfg.fail_add_1_bless_rate;
 		cfg.fail_add_3_bless_rate += cfg.fail_add_2_bless_rate;
 
 		std::map<int, ShengongUpGradeProbList>::iterator iter = m_upgrade_prob_map.find(grade);
 		if (m_upgrade_prob_map.end() != iter)
 		{
 			ShengongUpGradeProbList &cfg_list = iter->second;
 			if (!cfg_list.Add(cfg))
 			{
 				return -50;
 			}
 		}
 		else
 		{
 			ShengongUpGradeProbList cfg_list;
 			cfg_list.grade = grade;
 			cfg_list.Add(cfg);
 			m_upgrade_prob_map[grade] = cfg_list;
 		}
 
 		last_grade = grade;
 
 		dataElement = dataElement->NextSiblingElement();
 	}
 
 	for (std::map<int, ShengongUpGradeProbList>::const_iterator iter = m_upgrade_prob_map.begin(); m_upgrade_prob_map.end() != iter; ++iter)
 	{
 		const ShengongUpGradeProbList &cfg_list = iter->second;
 
 		if (cfg_list.prob_count <= 0 || cfg_list.prob_count > ShengongUpGradeProbList::MAX_PROB_COUNT_PER_GRADE)
 		{
 			return -60;
 		}
 		const ShengongGradeConfig *grade_cfg = this->GetGradeConfig(cfg_list.grade);
 		if (NULL == grade_cfg)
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

int ShengongConfig::InitImageCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int image_id = 0;
		if (!GetSubNodeValue(dataElement, "image_id", image_id) || image_id < 0)
		{
			return -1;
		}

		ShengongImageConfig cfg;

		cfg.image_id = image_id;

		m_image_list[cfg.image_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitSpecialImageCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int image_id = 0;
		if (!GetSubNodeValue(dataElement, "image_id", image_id) || image_id <= 0 || image_id > ShengongParam::MAX_SPECIAL_IMAGE_ID)
		{
			return -1;
		}

		ShengongSpecialImgCfg &cfg_item = m_special_img_cfglist[image_id];
		if (cfg_item.IsValid())
		{
			return -2;
		}

		cfg_item.image_id = image_id;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitSpecialImageUpgradeCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_image_id = 0;
	int last_grade = -1;

	while (NULL != dataElement)
	{
		int image_id = 0;
		if (!GetSubNodeValue(dataElement, "special_img_id", image_id) || image_id <= 0 || image_id > ShengongParam::MAX_SPECIAL_IMAGE_ID)
		{
			return -1;
		}

		if (image_id != last_image_id)
		{
			last_image_id = image_id;
			last_grade = -1;
		}

		ShengongSpecialImgUpgradeCfgList &cfg_list = m_special_img_upgrade_map[image_id];

		cfg_list.max_grade = 0;
		if (!GetSubNodeValue(dataElement, "grade", cfg_list.max_grade) || cfg_list.max_grade < 0 || cfg_list.max_grade > ShengongParam::MAX_UPGRADE_LIMIT 
			|| cfg_list.max_grade != last_grade + 1)
		{
			return -2;
		}

		last_grade = cfg_list.max_grade;

		ShengongSpecialImgUpgradeCfg &cfg_item = cfg_list.upgrade_list[cfg_list.max_grade];
		cfg_item.grade = cfg_list.max_grade;

		if (!GetSubNodeValue(dataElement, "stuff_id", cfg_item.stuff_id) || NULL == ITEMPOOL->GetItem(cfg_item.stuff_id))
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "stuff_num", cfg_item.stuff_num) || cfg_item.stuff_num <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "shuxingdan_count", cfg_item.shuxingdan_count) || cfg_item.shuxingdan_count < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "chengzhangdan_count", cfg_item.chengzhangdan_count) || cfg_item.chengzhangdan_count < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "equip_level", cfg_item.equip_level) || cfg_item.equip_level < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg_item.maxhp) || cfg_item.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg_item.gongji) || cfg_item.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg_item.fangyu) || cfg_item.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg_item.mingzhong) || cfg_item.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg_item.shanbi) || cfg_item.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg_item.baoji) || cfg_item.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg_item.jianren) || cfg_item.jianren < 0) return -107;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitOldEquipCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int equip_idx = 0;
	int equip_level = 0;
	int old_equip_idx = 0;
	int old_equip_level = 0;
	while (NULL != dataElement)
	{

		if (!GetSubNodeValue(dataElement, "equip_idx", equip_idx) || equip_idx < 0 || equip_idx >= ShengongParam::EQUIP_COUNT || equip_idx < old_equip_idx)
		{
			return -1;
		}

		ShengongEquipConifg &equip_cfg = m_old_equip_cfg_list[equip_idx];
		equip_cfg.equip_idx = equip_idx;

		if (old_equip_idx != equip_idx)
		{
			old_equip_level = equip_idx;
			old_equip_level = 0;
		}

		if (!GetSubNodeValue(dataElement, "equip_level", equip_level) || equip_level < 0 || equip_level > ShengongParam::EQUIP_MAX_LEVEL || equip_level < old_equip_level) return -2;

		old_equip_level = equip_level;

		ShengongEquipConifg::ShengongEquipUpLevelConfig &equip_level_cfg = equip_cfg.equip_level_cfg_list[equip_level];
		equip_level_cfg.equip_level = equip_level;

		TiXmlElement *Itemelement = dataElement->FirstChildElement("item");
		if (!equip_level_cfg.item.ReadConfig(Itemelement)) return -3;

		if (!GetSubNodeValue(dataElement, "maxhp", equip_level_cfg.maxhp) || equip_level_cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", equip_level_cfg.gongji) || equip_level_cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", equip_level_cfg.fangyu) || equip_level_cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", equip_level_cfg.mingzhong) || equip_level_cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", equip_level_cfg.shanbi) || equip_level_cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", equip_level_cfg.baoji) || equip_level_cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", equip_level_cfg.jianren) || equip_level_cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(dataElement, "add_percent", equip_level_cfg.add_percent) || equip_level_cfg.add_percent < 0) return -108;

		equip_cfg.max_level++;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitEquipCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int equip_idx = 0;
	int equip_level = 0;
	int old_equip_idx = 0;
	int old_equip_level = 0;
	while (NULL != dataElement)
	{

		if (!GetSubNodeValue(dataElement, "equip_idx", equip_idx) || equip_idx < 0 || equip_idx >= ShengongParam::EQUIP_COUNT || equip_idx < old_equip_idx)
		{
			return -1;
		}

		ShengongEquipConifg &equip_cfg = m_equip_cfg_list[equip_idx];
		equip_cfg.equip_idx = equip_idx;

		if (old_equip_idx != equip_idx)
		{
			old_equip_level = equip_idx;
			old_equip_level = 0;
		}

		if (!GetSubNodeValue(dataElement, "equip_level", equip_level) || equip_level < 0 || equip_level > ShengongParam::EQUIP_MAX_LEVEL || equip_level < old_equip_level) return -2;

		old_equip_level = equip_level;

		ShengongEquipConifg::ShengongEquipUpLevelConfig &equip_level_cfg = equip_cfg.equip_level_cfg_list[equip_level];
		equip_level_cfg.equip_level = equip_level;

		TiXmlElement *Itemelement = dataElement->FirstChildElement("item");
		if (!equip_level_cfg.item.ReadConfig(Itemelement)) return -3;

		if (!GetSubNodeValue(dataElement, "maxhp", equip_level_cfg.maxhp) || equip_level_cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", equip_level_cfg.gongji) || equip_level_cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", equip_level_cfg.fangyu) || equip_level_cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", equip_level_cfg.mingzhong) || equip_level_cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", equip_level_cfg.shanbi) || equip_level_cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", equip_level_cfg.baoji) || equip_level_cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", equip_level_cfg.jianren) || equip_level_cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(dataElement, "add_percent", equip_level_cfg.add_percent) || equip_level_cfg.add_percent < 0) return -108;

		equip_cfg.max_level++;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}


int ShengongConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int skill_idx = 0;
		if (!GetSubNodeValue(dataElement, "skill_idx", skill_idx) || skill_idx < 0 || skill_idx >= ShengongParam::EQUIP_COUNT)
		{
			return -1;
		}

		int skill_level = 0;
		if (!GetSubNodeValue(dataElement, "skill_level", skill_level) || skill_level <= 0)
		{
			return -2;
		}

		ShengongSkillConifg &cfg = m_skill_cfg_list[skill_idx][skill_level];
		cfg.index = skill_idx;
		cfg.skill_level = skill_level;

		if (!GetSubNodeValue(dataElement, "skill_type", cfg.skill_type) || cfg.skill_type < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "grade", cfg.shengong_grade) || cfg.shengong_grade < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_id", cfg.uplevel_stuff_id) || (cfg.skill_type > 0 && NULL == ITEMPOOL->GetItem(cfg.uplevel_stuff_id)))
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "uplevel_stuff_num", cfg.uplevel_stuff_num) || cfg.uplevel_stuff_num < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "param_a", cfg.param_a) || cfg.param_a < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "param_b", cfg.param_b) || cfg.param_b < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "param_c", cfg.param_c) || cfg.param_c < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "param_d", cfg.param_d) || cfg.param_d < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0) return -101;

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0) return -102;

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0) return -103;

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0) return -104;

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0) return -105;

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0) return -106;

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0) return -107;

		if (!GetSubNodeValue(dataElement, "capability", cfg.capability) || cfg.capability < 0) return -108;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitUpStarExpCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_star_level = -1;
	m_max_star_level = 0;
	while (NULL != dataElement)
	{
		int star_level = 0;
		if (!GetSubNodeValue(dataElement, "star_level", star_level) || star_level < 0 || star_level > ShengongParam::MAX_STAR_LEVEL || star_level <= last_star_level)
		{
			return -1;
		}

		ShengongUpStarExpCfg &cfg = m_upstar_exp_list[star_level];
		last_star_level = star_level;

		if (star_level > m_max_star_level)
		{
			m_max_star_level = star_level;
		}

		if (!GetSubNodeValue(dataElement, "up_star_level_exp", cfg.up_star_level_exp) || cfg.up_star_level_exp <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "up_start_total_exp", cfg.up_start_total_exp) || cfg.up_start_total_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitUpStarStuffCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_up_star_item_index = -1;
	while (NULL != dataElement)
	{
		int up_star_item_index = 0;
		if (!GetSubNodeValue(dataElement, "up_star_item_index", up_star_item_index) || up_star_item_index < 0 || up_star_item_index > ShengongParam::MAX_UP_STAR_ITEM_COUNT || up_star_item_index <= last_up_star_item_index)
		{
			return -1;
		}

		ShengongUpStarStuffCfg &cfg = m_upstar_item_list[up_star_item_index];
		cfg.up_star_item_index = up_star_item_index;

		last_up_star_item_index = up_star_item_index;

		if (!GetSubNodeValue(dataElement, "up_star_item_id", cfg.up_star_item_id) || cfg.up_star_item_id < 0 || NULL == ITEMPOOL->GetItem(cfg.up_star_item_id))
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "star_exp", cfg.star_exp) || cfg.star_exp < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "baoji_per", cfg.baoji_per) || cfg.baoji_per < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "baoji_mul", cfg.baoji_mul) || cfg.baoji_mul <= 0)
		{
			return -5;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ShengongConfig::InitEquipSkillLevel(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int equip_min_level = 0;
		if (!GetSubNodeValue(dataElement, "equip_min_level", equip_min_level) || equip_min_level < 0 || equip_min_level >= ShengongParam::EQUIP_MAX_LEVEL)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "equip_skill_level", m_equip_skill_level_cfg[equip_min_level]) || m_equip_skill_level_cfg[equip_min_level] < 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const ShengongLevelConfig * ShengongConfig::GetLevelConfig(int shengong_level) const
{
	if (shengong_level < 0 || shengong_level > ShengongParam::MAX_LEVEL)
	{
		return NULL;
	}

	if (m_level_list[shengong_level].shengong_level != shengong_level)
	{
		return NULL;
	}

	return &m_level_list[shengong_level];
}

const ShengongGradeConfig * ShengongConfig::GetGradeConfig(int grade) const
{
	if (grade < 0 || grade >= ShengongParam::MAX_GRADE || m_grade_cfg_list[grade].grade <= 0)
	{
		return NULL;
	}

	return &m_grade_cfg_list[grade];	
}

const ShengongUpGradeProbConfig * ShengongConfig::GetUpGradeProbConfig(int grade, int bless_val) const
{
	std::map<int, ShengongUpGradeProbList>::const_iterator iter = m_upgrade_prob_map.find(grade);
	if (m_upgrade_prob_map.end() != iter)
	{
		const ShengongUpGradeProbList &cfg_list = iter->second;

		for (int i = 0; i < cfg_list.prob_count && i < ShengongUpGradeProbList::MAX_PROB_COUNT_PER_GRADE; ++i)
		{
			if (cfg_list.prob_list[i].low_bless_val <= bless_val && bless_val <= cfg_list.prob_list[i].high_bless_val)
			{
				return &cfg_list.prob_list[i];
			}
		}
	}	

	return NULL;
}

const ShengongImageConfig * ShengongConfig::GetShengongImage(int shengong_attr_id) const
{
	if (shengong_attr_id < 0 || shengong_attr_id > ShengongParam::MAX_IMAGE_ID)
	{
		return NULL;
	}

	if (m_image_list[shengong_attr_id].image_id != shengong_attr_id)
	{
		return NULL;
	}

	return &m_image_list[shengong_attr_id];
}

const ShengongSpecialImgCfg * ShengongConfig::GetSpecialImgCfg(int special_img_id)
{
	if (special_img_id > 0 && special_img_id <= ShengongParam::MAX_SPECIAL_IMAGE_ID)
	{
		if (m_special_img_cfglist[special_img_id].IsValid())
		{
			return &m_special_img_cfglist[special_img_id];
		}
	}

	return NULL;
}


const ShengongSpecialImgUpgradeCfg * ShengongConfig::GetSpecialImgUpgradeCfg(int special_img_id, int grade)
{
	ShengongSpecialImgUpgradeCfgMap::iterator iter = m_special_img_upgrade_map.find(special_img_id);
	if (iter != m_special_img_upgrade_map.end())
	{
		ShengongSpecialImgUpgradeCfgList &cfg_list = iter->second;

		if (grade < 0 || grade > ShengongParam::MAX_UPGRADE_LIMIT || grade > iter->second.max_grade)
		{
			return NULL;
		}

		if (cfg_list.upgrade_list[grade].grade == grade)
		{
			return &cfg_list.upgrade_list[grade];
		}
	}

	return NULL;
}

const ShengongEquipConifg * ShengongConfig::GetOldEquipCfg(int equip_idx)
{
	if (equip_idx >= 0 && equip_idx < ShengongParam::EQUIP_COUNT)
	{
		return &m_old_equip_cfg_list[equip_idx];
	}

	return NULL;
}

const ShengongEquipConifg * ShengongConfig::GetEquipCfg(int equip_idx)
{
	if (equip_idx >= 0 && equip_idx < ShengongParam::EQUIP_COUNT)
	{
		return &m_equip_cfg_list[equip_idx];
	}

	return NULL;
}

const ShengongSkillConifg * ShengongConfig::GetSkillCfg(int skill_idx, int level)
{
	if (skill_idx >= 0 && skill_idx < ShengongParam::SKILL_COUNT 
		&& level > 0 && level <= ShengongParam::SKILL_MAX_LEVEL 
		&& m_skill_cfg_list[skill_idx][level].skill_level > 0)
	{
		return &m_skill_cfg_list[skill_idx][level];
	}

	return NULL;
}

const ShengongUpStarExpCfg * ShengongConfig::GetUpStarExpCfg(int star_level)
{
	if (star_level < 0 || star_level >= ShengongParam::MAX_STAR_LEVEL || m_upstar_exp_list[star_level].up_star_level_exp <= 0)
		return NULL;

	return &m_upstar_exp_list[star_level];
}

const ShengongUpStarStuffCfg * ShengongConfig::GetUpStarStuffCfg(int stuff_index)
{
	if (stuff_index < 0 || stuff_index >= ShengongParam::MAX_UP_STAR_ITEM_COUNT)
		return NULL;

	return &m_upstar_item_list[stuff_index];
}

int ShengongConfig::GetEquipSkillLevel(int min_equip_level)
{
	if (min_equip_level >= m_active_equip_skill_level && min_equip_level <= ShengongParam::EQUIP_MAX_LEVEL)
	{
		return m_equip_skill_level_cfg[min_equip_level];
	}

	return -1;
}
