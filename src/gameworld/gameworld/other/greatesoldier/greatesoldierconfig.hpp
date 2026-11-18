// 名将系统配置（M-名将.xls）
#ifndef __GREATE_SOLDIER_CONFIG_HPP__
#define __GREATE_SOLDIER_CONFIG_HPP__

#include "servercommon/greatesoldierdef.hpp"

#define GREATE_SOLDIER_CFG() LOGIC_CONFIG->GetGreateSoldierConfig()

// 其它
struct GreateSoldierOtherConfig
{
	int max_level = 0;						// 名将最高等级
	int bianshen_duration_s = 0;			// 变身持续时间
	int bianshen_cd_s = 0;					// 变身CD
	ItemID guangwu_shuxingdan = 0;
	ItemID fazhen_shuxingdan = 0;

	int small_goal_valid_day = 0;
	int small_goal_need_grade = 0;
	int small_goal_gold_price = 0;
	ItemConfigData small_goal_reward_item;
};

struct GreateSoldierInfoConfig
{
	struct CfgItem
	{
		int seq = 0;																// 索引
		GameName name = { 0 };														// 名将名字
		int image_id = 0;															// 形象ID
		int color = 0;																// 品质
		ItemID item_id = 0;															// 进阶消耗物品
		int	maxhp = 0;																// 血量
		int	gongji = 0;																// 攻击
		int	fangyu = 0;																// 防御
		int	mingzhong = 0;															// 命中
		int	shanbi = 0;																// 闪避
		int	baoji = 0;																// 暴击
		int	jianren = 0;															// 坚韧
		int active_passive_skill_seq = 0;											// 激活被动技能索引
		int active_skill_type = 0;													// 激活主动技能类型
		int is_broadcast = 0;														// 激活是否广播
	};

	CfgItem cfg_item_list[GREATE_SOLDIER_MAX_COUNT];
};


// 阶
struct GreateSoldierGradeConfig
{
	struct CfgItem
	{
		int grade_rate = 0;															// 升阶倍率
	};

	CfgItem cfg_item_list[GREATE_SOLDIER_GRADE_MAX_COUNT + 1];
};

// 等级
struct GreateSoldierLevelConfig
{
	struct CfgItem
	{
		ItemID item_id = 0;															// 升级消耗物品
		int item_num = 0;															// 升级消耗数量
		int	maxhp = 0;																// 血量
		int	gongji = 0;																// 攻击
		int	fangyu = 0;																// 防御
		int	mingzhong = 0;															// 命中
		int	shanbi= 0;																// 闪避
		int	baoji = 0;																// 暴击
		int	jianren = 0;															// 坚韧
		int need_exp = 0;															// 需要经验
		int add_exp = 0;															// 一次加经验
	};

	CfgItem cfg_item_list[GREATE_SOLDIER_COLOR_MAX][GREATE_SOLDIER_LEVEL_MAX_COUNT + 1];
};

// 被动技能
struct GreateSoldierPassiveSkillConfig
{
	struct CfgItem
	{
		int seq = 0;					// 技能类型索引
		int add_gongji_per = 0;			// 加攻击百分比
		int add_fangyu_per = 0;			// 加防御百分比
		int add_maxhp_per = 0;			// 加生命上限百分比
		int add_hurt_increase = 0;		// 加伤害增加百分比
		int add_hurt_reduce = 0;		// 加伤害减免百分比
	};

	CfgItem cfg_item_list[GREATE_SOLDIER_PASSIVE_SKILL_MAX_COUNT];
};

struct GreateSoldierSpecialImgCfg
{
	int special_img_id = 0;
	int special_img_res_id = 0;
	ItemConfigData active_item;
	int system_open_day = 0;
	int need_active_soldier_seq = 0;
	int gold_price = 0;
	int add_other_soldier_attr_per = 0;
};

struct GreateSoldierSpecailImgUplevelCfg
{
	struct LevelItem
	{
		int level = 0;
		int max_hp = 0;
		int gongji = 0;
		int fangyu = 0;
	};

	int special_img_id = 0;
	int max_level = 0;

	LevelItem level_item_list[GREATE_SOLDIER_SPECIAL_IMG_LEVEL_MAX + 1];
};

class GreateSoldierConfig : public ConfigBase
{
public:
	GreateSoldierConfig();
	~GreateSoldierConfig();

	bool Init(const std::string &configname, std::string *err);

	const GreateSoldierOtherConfig & GetOtherCfg() { return m_other_cfg; }
	const GreateSoldierInfoConfig::CfgItem * GetGreateSoldierCfg(int seq);
	const GreateSoldierLevelConfig::CfgItem * GetLevelCfg(int color, int level);
	const GreateSoldierPassiveSkillConfig::CfgItem * GetPassiveSkillCfg(int seq);
	const GreateSoldierSpecialImgCfg * GetSpecialImgCfg(int special_img_id);
	const GreateSoldierSpecailImgUplevelCfg::LevelItem * GetSpecialImgLevelCfg(int special_img_id, int level);

	int GetGradeRate(int grade);
	int GetGreateSoldierColor(int seq);
	int GetCurrentMaxSeq() { return m_current_max_seq; }
	ItemID GetGuangwuShuxingdanID() { return m_other_cfg.guangwu_shuxingdan; }
	ItemID GetFazhenShuxingdanID() { return m_other_cfg.fazhen_shuxingdan; }

	bool IsValidGreateSoldierColor(int color);
	bool IsValidGreateSoldierGrade(int grade, bool is_init = false);
	bool IsValidGreateSoldierLevel(int level, bool is_init = false);
	bool IsValidGreateSoldierSeq(int seq, bool is_init = false);				// 是否是合法的名将索引
	bool IsValidPassiveSkillSeq(int seq);				// 是否是合法的被动技能索引

private:
	int InitOtherCfg(TiXmlElement *root_element);
	int InitGreateSoldierCfg(TiXmlElement *root_element);
	int InitGradeCfg(TiXmlElement *root_element);
	int InitLevelCfg(TiXmlElement *root_element);
	int InitPassiveSkillCfg(TiXmlElement *root_element);
	int InitSpecialImgCfg(TiXmlElement *root_element);
	int InitSpecialImgUplevelCfg(TiXmlElement *root_element);

private:

	int m_current_max_seq;
	int m_max_level;
	int m_max_grade;

	GreateSoldierOtherConfig m_other_cfg;
	GreateSoldierInfoConfig m_greate_soldier_cfg;
	GreateSoldierGradeConfig m_grade_cfg;
	GreateSoldierLevelConfig m_level_cfg;
	GreateSoldierPassiveSkillConfig m_passive_skill_cfg;

	GreateSoldierSpecialImgCfg m_greate_soldier_special_img_list[GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX];
	GreateSoldierSpecailImgUplevelCfg m_greate_soldier_special_img_uplevel_cfg_list[GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX];
};

//-------------------------------------------------------------------------------------------

inline bool GreateSoldierConfig::IsValidGreateSoldierColor(int color)
{
	if (color <= GREATE_SOLDIER_COLOR_INVALID || color >= GREATE_SOLDIER_COLOR_MAX) return false;

	return true;
}

inline bool GreateSoldierConfig::IsValidGreateSoldierSeq(int seq, bool is_init)
{
	if (seq < 0 || seq >= GREATE_SOLDIER_MAX_COUNT) return false;

	if (!is_init && seq > m_current_max_seq) return false;

	return true;
}

inline bool GreateSoldierConfig::IsValidGreateSoldierGrade(int grade, bool is_init)
{
	// 展晖说他需要一个0阶
	if (is_init && 0 == grade) return true;

	if (!is_init && grade > m_max_grade) return false;

	if (grade <= 0 || grade > GREATE_SOLDIER_GRADE_MAX_COUNT) return false;

	return true;
}

inline bool GreateSoldierConfig::IsValidGreateSoldierLevel(int level, bool is_init)
{
	if (!is_init && level > m_max_level) return false;

	if (level < 0 || level > GREATE_SOLDIER_LEVEL_MAX_COUNT) return false;

	return true;
}

inline bool GreateSoldierConfig::IsValidPassiveSkillSeq(int seq)
{
	if (seq < 0 || seq >= GREATE_SOLDIER_PASSIVE_SKILL_MAX_COUNT) return false;

	return true;
}


//-------------------------------------------------------------------------------------------

#endif // __GREATE_SOLDIER_CONFIG_HPP__