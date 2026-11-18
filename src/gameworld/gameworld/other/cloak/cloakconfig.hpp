#ifndef __CLOAK_CONFIG_HPP__
#define __CLOAK_CONFIG_HPP__

#include <map>
#include "servercommon/struct/itemlistparam.h"
#include "item/itembase.h"
#include "servercommon/cloakdef.hpp"
#include "servercommon/configbase.h"

class TiXmlElement;

struct CloakOtherCfg
{
	CloakOtherCfg(): chengzhangdan_percent(0), active_equip_level(0), active_equip_skill_level(0)
	{}

	int chengzhangdan_percent;
	short active_equip_level;
	short active_equip_skill_level;
};

struct CloakUpLevelCfg
{
	CloakUpLevelCfg() : level(0), up_level_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), 
		active_image(0), pack_num(0), is_broadcast(0), is_broadcast_image(0), shuxingdan_limit(0)
	{}

	int level;
	int up_level_exp;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;

	int active_image;
	int pack_num;

	int is_broadcast;
	int is_broadcast_image;

	int shuxingdan_limit;

};

// 升级物品
struct CloakUpLevelStuffCfg
{
	CloakUpLevelStuffCfg() : up_level_item_index(0), up_level_item_id(0), add_exp(0), baoji_per(0), baoji_mul(0) {}

	short up_level_item_index;
	ItemID up_level_item_id;
	int add_exp;
	int baoji_per;
	int baoji_mul;
};

// 形象配置
struct CloakImageConfig
{
	CloakImageConfig() : image_id(0)
	{
	}

	int image_id;
};

// 特殊形象
struct CloakSpecialImgCfg
{
	CloakSpecialImgCfg() : image_id(0) {}

	bool IsValid() { return 0 != image_id; }

	int image_id;
};

//特殊形象进阶
struct CloakSpecialImgUpgradeCfg
{
	CloakSpecialImgUpgradeCfg() : image_id(0), grade(0), stuff_id(0), stuff_num(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0),
		shuxingdan_count(0), chengzhangdan_count(0), equip_level(0) {}

	int image_id;
	int grade;
	int stuff_id;
	int stuff_num;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;

	int shuxingdan_count;
	int chengzhangdan_count;
	int equip_level;
};

// 装备
struct CloakEquipConifg
{
	CloakEquipConifg() : max_level(0) {}

	int max_level;

	struct FootprintEquipLevelInfo
	{
		FootprintEquipLevelInfo() : maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), add_percent(0) {}

		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;

		ItemConfigData item;
		int add_percent;
	};

	FootprintEquipLevelInfo level_cfg[CloakParam::EQUIP_MAX_LEVEL];
};

// 技能
struct CloakSkillConifg
{
	CloakSkillConifg() : index(0), skill_type(0), skill_level(0), cloak_level(0),
		uplevel_stuff_id(0), uplevel_stuff_num(0), param_a(0), param_b(0), param_c(0), param_d(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0) {}

	int index;
	int skill_type;
	int skill_level;
	int cloak_level;
	ItemID uplevel_stuff_id;
	int uplevel_stuff_num;

	int param_a;
	int param_b;
	int param_c;
	int param_d;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int capability;
};

class CloakConfig : public ConfigBase
{
public:
	CloakConfig();
	~CloakConfig();

	bool Init(const std::string &configname, std::string *err);

	int GetChengZhangDanPercent() { return m_other_cfg.chengzhangdan_percent; }
	int GetActiveEquipLevel() { return m_other_cfg.active_equip_level; }
	int GetActiveEquipSkillLevel() { return m_other_cfg.active_equip_skill_level; }

	const CloakUpLevelCfg * GetUpLevelCfg(int star_level);
	const CloakUpLevelStuffCfg * GetUpLevelStuffCfg(int stuff_index);

	const CloakImageConfig * GetCommonImage(int attr_id) const;

	int GetEquipSkillLevel(int min_equip_level);

	const CloakSpecialImgCfg * GetSpecialImgCfg(int special_img_id);
	const CloakSpecialImgUpgradeCfg * GetSpecialImgUpgradeCfg(int special_img_id, int grade);

	const CloakEquipConifg * GetEquipCfg(int equip_idx);

	const CloakSkillConifg * GetSkillCfg(int skill_idx, int level);

private:
	int InitOther(TiXmlElement *RootElement);
	int InitUpLevelCfg(TiXmlElement *RootElement);
	int InitUpLevelStuffCfg(TiXmlElement *RootElement);

	int InitImageCfg(TiXmlElement *RootElement);
	int InitSpecialImageCfg(TiXmlElement *RootElement);
	int InitSpecialImageUpgradeCfg(TiXmlElement *RootElement);
	int InitEquipCfg(TiXmlElement *RootElement);
	int InitSkillCfg(TiXmlElement *RootElement);
	
	int InitEquipSkillLevel(TiXmlElement *RootElement);

	CloakOtherCfg m_other_cfg;

	CloakUpLevelCfg m_up_level_cfg_list[CloakParam::MAX_LEVEL + 1];
	CloakUpLevelStuffCfg m_upstar_item_list[CloakParam::MAX_UP_LEVEL_ITEM_COUNT];

	CloakImageConfig m_image_list[CloakParam::MAX_IMAGE_ID + 1];

	////////////////////////////////////////////////////////////////////////////
	CloakSpecialImgCfg m_special_img_cfglist[CloakParam::MAX_SPECIAL_IMAGE_ID + 1];

	struct CloakSpecialImgUpgradeCfgList
	{
		CloakSpecialImgUpgradeCfgList() : max_grade(0) {}

		int max_grade;
		CloakSpecialImgUpgradeCfg upgrade_list[CloakParam::MAX_UPGRADE_LIMIT + 1];
	};

	typedef std::map<int, CloakSpecialImgUpgradeCfgList> CloakSpecialImgUpgradeCfgMap;
	CloakSpecialImgUpgradeCfgMap m_special_img_upgrade_map;

	////////////////////////////////////////////////////////////////////////////
	CloakEquipConifg m_equip_cfg_list[CloakParam::EQUIP_COUNT];
	int m_equip_skill_level_cfg[CloakParam::EQUIP_MAX_LEVEL];

	//////////////////////////////////////////////////////////////////////////
	CloakSkillConifg m_skill_cfg_list[CloakParam::SKILL_COUNT][CloakParam::SKILL_MAX_LEVEL + 1];
	
	
};

#endif

