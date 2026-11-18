#ifndef __LINGGONG_CONFIG_HPP__
#define __LINGGONG_CONFIG_HPP__

#include <map>
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/struct/linggongparam.hpp"
#include "servercommon/configbase.h"
#include "item/itembase.h"

#define LINGGONG_CFG() LOGIC_CONFIG->GetLingGongConfig()

class TiXmlElement;

struct LingGongOtherConfig
{
	LingGongOtherConfig() : extra_attrs_per_grade(0), extra_attrs_per(0) {}

	int extra_attrs_per_grade;
	int extra_attrs_per;
};

// 头饰等级
struct LingGongLevelConfig
{
	LingGongLevelConfig() : linggong_level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{
	}

	int linggong_level;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
};

// 头饰进阶
struct LingGongGradeConfig
{
	LingGongGradeConfig() : grade(0), client_grade(0), upgrade_stuff_id(0), upgrade_stuff2_id(0), upgrade_stuff_count(0),
		coin(0), active_image_id(0), bless_val_limit(0), is_clear_bless(false),bless_addition(0), shuxingdan_limit(0), chengzhangdan_limit(0),equip_level_limit(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), movespeed(0), is_broadcast(false), pack_num(0)
	{
	}

	short grade;											// 阶数
	short client_grade;										// 客户端阶数
	ItemID upgrade_stuff_id;								// 进阶材料id
	ItemID upgrade_stuff2_id;								// 进阶材料2id
	short upgrade_stuff_count;								// 进阶材料数量
	int coin;												// 铜钱
	short active_image_id;									// 激活形象ID
	int bless_val_limit;									// 祝福值上限
	int is_clear_bless;										// 是否清空祝福值
	int bless_addition;										// 祝福值进度条加成万分比
	int shuxingdan_limit;									// 属性丹限制
	int chengzhangdan_limit;								// 成长丹限制
	int equip_level_limit;									// 装备等级限制

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int movespeed;

	bool is_broadcast;										// 是否传闻

	int pack_num;
};

// 头饰进阶成功率
struct LingGongUpGradeProbConfig
{
	LingGongUpGradeProbConfig() : low_bless_val(0), high_bless_val(0), succ_rate(0),
		fail_add_1_bless_rate(0), fail_add_2_bless_rate(0), fail_add_3_bless_rate(0)
	{
	}

	short RandAddBlessVal() const
	{
		int rand_val = RandomNum(100);
		if (rand_val < fail_add_1_bless_rate) return 8;
		else if (rand_val < fail_add_2_bless_rate) return 10;
		else return 12;		
	}

	int low_bless_val;										// 祝福值下限
	int high_bless_val;										// 祝福值上限
	int succ_rate;											// 成功率
	int fail_add_1_bless_rate;								// 失败加1祝福值概率
	int fail_add_2_bless_rate;								// 失败加2祝福值概率
	int fail_add_3_bless_rate;								// 失败加3祝福值概率
};

// 形象配置
struct LingGongImageConfig								 
{
	LingGongImageConfig() : image_id(0)
	{
		memset(image_name, 0, sizeof(image_name));
	}

	int image_id;
	GameName image_name;
};

// 特殊形象
struct LingGongSpecialImgCfg
{
	LingGongSpecialImgCfg() : image_id(0){}

	bool IsValid() { return 0 != image_id; }

	int image_id;
};

struct LingGongSpecialImgUpgradeCfg
{
	LingGongSpecialImgUpgradeCfg() : image_id(0), grade(0), stuff_id(0), stuff_num(0),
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

// 头饰装备
struct LingGongEquipConifg
{
	LingGongEquipConifg() : max_level(0) {}

	int max_level;

	struct LingGongEquipLevelInfo
	{
		LingGongEquipLevelInfo(): maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), add_percent(0) {}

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

	LingGongEquipLevelInfo level_cfg[LingGongParam::EQUIP_MAX_LEVEL + 1];
};

// 头饰技能
struct LingGongSkillConifg
{
	LingGongSkillConifg() : index(0), skill_type(0), skill_level(0), linggong_grade(0),
		uplevel_stuff_id(0), uplevel_stuff_num(0), param_a(0), param_b(0), param_c(0), param_d(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0) , capability(0){}

	int index;
	int skill_type;
	int skill_level;
	int linggong_grade;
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

struct LingGongUpStarExpCfg
{
	LingGongUpStarExpCfg(): up_star_level_exp(0), up_start_total_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), movespeed(0) {}

	int up_star_level_exp;
	int up_start_total_exp;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int movespeed;
};

struct LingGongUpStarStuffCfg
{
	LingGongUpStarStuffCfg(): up_star_item_index(0), up_star_item_id(0), star_exp(0), baoji_per(0), baoji_mul(0){}

	short up_star_item_index;
	ItemID up_star_item_id;
	int star_exp;
	int baoji_per;
	int baoji_mul;
};

class LingGongConfig : public ConfigBase
{
public:
	LingGongConfig();
	~LingGongConfig();

	bool Init(const std::string &configname, std::string *err);

	const LingGongOtherConfig & GetOtherCfg() { return m_other_cfg; }

	const LingGongLevelConfig * GetLevelConfig(int linggong_level);
	const LingGongGradeConfig * GetGradeConfig(int grade);
	const LingGongUpGradeProbConfig * GetUpGradeProbConfig(int grade, int bless_val);
	const LingGongImageConfig * GetLingGongImage(int linggong_image_id);

	int GetUseJinjieCardRewardItemID() { return m_use_jinjie_card_reward_itemid; }
	int GetChengZhangDanPercent() { return m_chengzhangdan_percent; }
	int GetTemporaryImageValidTime(){return m_temporary_image_time;}
	int GetActiveEquipGrade() {return m_active_equip_grade;}
	int GetActiveEquipSkillLevel() {return m_active_equip_skill_level;}
	int GetEquipSkillLevel(int min_equip_level);

	const LingGongSpecialImgCfg * GetSpecialImgCfg(int special_img_id);
	const LingGongSpecialImgUpgradeCfg * GetSpecialImgUpgradeCfg(int special_img_id, int grade);
	const LingGongEquipConifg * GetEquipCfg(int equip_idx);
	const LingGongSkillConifg * GetSkillCfg(int skill_idx, int level);
	const LingGongUpStarExpCfg * GetUpStarExpCfg(int star_level);
	int GetMaxStarLevel() { return m_max_star_level; }

	const LingGongUpStarStuffCfg * GetUpStarStuffCfg(int stuff_index);

	bool IsValidGrade(int grade);
	bool IsValidClientGrade(int client_grade);
	bool IsValidLevel(int level);
	bool IsValidImageID(int image_id);
	bool IsValidSpecialImageID(int image_id);
	bool IsValidSpecialImageGrade(int grade);
	bool IsValidEquipIdx(int equip_idx);
	bool IsValidEquipLevel(int level);
	bool IsValidSkillIdx(int skill_idx);
	bool IsValidSkillLevel(int level);
	bool IsValidStartLevel(int level);
	bool IsValidStuffIdx(int stuff_idx);


private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitGradeCfg(TiXmlElement *RootElement);
	int InitUpGradeProbCfg(TiXmlElement *RootElement);
	int InitImageCfg(TiXmlElement *RootElement);
	int InitSpecialImageCfg(TiXmlElement *RootElement);
	int InitSpecialImageUpgradeCfg(TiXmlElement *RootElement);
	int InitEquipCfg(TiXmlElement *RootElement);
	int InitSkillCfg(TiXmlElement *RootElement);
	int InitUpStarExpCfg(TiXmlElement *RootElement);
	int InitUpStarStuffCfg(TiXmlElement *RootElement);
	int InitEquipSkillLevel(TiXmlElement *RootElement);

	LingGongOtherConfig m_other_cfg;

	int m_use_jinjie_card_reward_itemid;
	int m_chengzhangdan_percent;
	int m_temporary_image_time;
	short m_active_equip_grade;
	short m_active_equip_skill_level;

	//////////////////////////////////////////////////////////////////////////
	LingGongLevelConfig m_level_list[LingGongParam::MAX_LEVEL + 1];

	//////////////////////////////////////////////////////////////////////////
	LingGongGradeConfig m_grade_cfg_list[LingGongParam::MAX_GRADE];

	struct LingGongUpGradeProbList
	{
		static const int MAX_PROB_COUNT_PER_GRADE = 600;

		LingGongUpGradeProbList() : grade(0), prob_count(0) {}

		bool Add(LingGongUpGradeProbConfig &cfg)
		{
			if (prob_count >= MAX_PROB_COUNT_PER_GRADE) return false;
			
			prob_list[prob_count ++] = cfg;
			return true;
		}

		short grade;
		short prob_count;
		LingGongUpGradeProbConfig prob_list[MAX_PROB_COUNT_PER_GRADE];
	};

	std::map<int, LingGongUpGradeProbList> m_upgrade_prob_map;

	LingGongImageConfig m_image_list[LingGongParam::MAX_IMAGE_ID + 1];

	////////////////////////////////////////////////////////////////////////////
	LingGongSpecialImgCfg m_special_img_cfglist[LingGongParam::MAX_SPECIAL_IMAGE_ID + 1];

	struct LingGongSpecialImgUpgradeCfgList
	{
		LingGongSpecialImgUpgradeCfgList() : max_grade(0) {}

		int max_grade;
		LingGongSpecialImgUpgradeCfg upgrade_list[LingGongParam::MAX_UPGRADE_LIMIT + 1];
	};

	typedef std::map<int, LingGongSpecialImgUpgradeCfgList> LingGongSpecialImgUpgradeCfgMap;
	LingGongSpecialImgUpgradeCfgMap m_special_img_upgrade_map;

	////////////////////////////////////////////////////////////////////////////
	LingGongEquipConifg m_old_equip_cfg_list[LingGongParam::EQUIP_COUNT];
	LingGongEquipConifg m_equip_cfg_list[LingGongParam::EQUIP_COUNT];
	int m_equip_skill_level_cfg[LingGongParam::EQUIP_MAX_LEVEL + 1];

	//////////////////////////////////////////////////////////////////////////
	LingGongSkillConifg m_skill_cfg_list[LingGongParam::SKILL_COUNT][LingGongParam::SKILL_MAX_LEVEL + 1];

	int m_max_star_level;
	LingGongUpStarExpCfg m_upstar_exp_list[LingGongParam::MAX_STAR_LEVEL];
	LingGongUpStarStuffCfg m_upstar_item_list[LingGongParam::MAX_UP_STAR_ITEM_COUNT];
};

#endif

