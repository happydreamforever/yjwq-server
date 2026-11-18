#ifndef MOUNTOPCONFIG_HPP
#define MOUNTOPCONFIG_HPP

#include <map>
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/struct/mountparam.hpp"
#include "servercommon/configbase.h"
#include "item/itembase.h"

class TiXmlElement;

struct MountOtherConfig
{
	MountOtherConfig() : extra_attrs_per_grade(0), extra_attrs_per(0) {}

	int extra_attrs_per_grade;			//额外属性万分比阶数
	int extra_attrs_per;				//额外属性万分比
};

// 坐骑等级
struct MountLevelConfig
{
	MountLevelConfig() : mount_level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{
	}

	int mount_level;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
};

// 坐骑进阶
struct MountGradeConfig
{
	MountGradeConfig() : grade(0), client_grade(0), upgrade_stuff_id(0), upgrade_stuff2_id(0), upgrade_stuff_count(0),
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

// 坐骑进阶成功率
struct MountUpGradeProbConfig
{
	MountUpGradeProbConfig() : low_bless_val(0), high_bless_val(0), succ_rate(0),
		fail_add_1_bless_rate(0), fail_add_2_bless_rate(0), fail_add_3_bless_rate(0)
	{
	}

	short RandAddBlessVal() const
	{
		int rand_val = rand() % 100;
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
struct MountImageConfig								 
{
	MountImageConfig() : image_id(0)
	{
		memset(image_name, 0, sizeof(image_name));
	}

	int image_id;
	GameName image_name;
};

// 特殊形象
struct MountSpecialImgCfg
{
	MountSpecialImgCfg() : image_id(0){}

	bool IsValid() { return 0 != image_id; }

	int image_id;
};

struct MountSpecialImgUpgradeCfg
{
	MountSpecialImgUpgradeCfg() : image_id(0), grade(0), stuff_id(0), stuff_num(0),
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

// 坐骑装备
struct MountEquipConifg
{
	MountEquipConifg() : max_level(0) {}

	int max_level;

	struct MountEquipLevelInfo
	{
		MountEquipLevelInfo(): maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), add_percent(0) {}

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

	MountEquipLevelInfo level_cfg[MountParam::EQUIP_MAX_LEVEL + 1];
};

// 坐骑技能
struct MountSkillConifg
{
	MountSkillConifg() : index(0), skill_type(0), skill_level(0), mount_grade(0),
		uplevel_stuff_id(0), uplevel_stuff_num(0), param_a(0), param_b(0), param_c(0), param_d(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0) {}

	int index;
	int skill_type;
	int skill_level;
	int mount_grade;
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

struct MountUpStarExpCfg
{
	MountUpStarExpCfg(): up_star_level_exp(0), up_start_total_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), movespeed(0) {}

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

struct MountUpStarStuffCfg
{
	MountUpStarStuffCfg(): up_star_item_index(0), up_star_item_id(0), star_exp(0), baoji_per(0), baoji_mul(0){}

	short up_star_item_index;
	ItemID up_star_item_id;
	int star_exp;
	int baoji_per;
	int baoji_mul;
};

class MountOpConfig : public ConfigBase
{
public:
	MountOpConfig();
	~MountOpConfig();

	bool Init(const std::string &configname, std::string *err);

	const MountOtherConfig & GetOtherCfg() { return m_other_cfg; }

	const MountLevelConfig * GetLevelConfig(int mount_level) const;

	const MountGradeConfig * GetGradeConfig(int grade) const;
	const MountUpGradeProbConfig * GetUpGradeProbConfig(int grade, int bless_val) const;
	const MountImageConfig * GetMountImage(int mount_attr_id) const;

	int GetUseJinjieCardRewardItemID() { return m_use_jinjie_card_reward_itemid; }
	int GetChengZhangDanPercent() { return m_chengzhangdan_percent; }
	int GetTemporaryImageValidTime(){return m_temporary_image_time;}
	int GetActiveEquipGrade() {return m_active_equip_grade;}
	int GetActiveEquipSkillLevel() {return m_active_equip_skill_level;}
	int GetEquipSkillLevel(int min_equip_level);

	const MountSpecialImgCfg * GetSpecialImgCfg(int special_img_id);
	const MountSpecialImgUpgradeCfg * GetSpecialImgUpgradeCfg(int special_img_id, int grade);

	const MountEquipConifg * GetOldEquipCfg(int equip_idx);
	const MountEquipConifg * GetEquipCfg(int equip_idx);

	const MountSkillConifg * GetSkillCfg(int skill_idx, int level);

	const MountUpStarExpCfg * GetUpStarExpCfg(int star_level);
	int GetMaxStarLevel() { return m_max_star_level; }

	const MountUpStarStuffCfg * GetUpStarStuffCfg(int stuff_index);

private:
	int InitOther(TiXmlElement *RootElement);
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitMountGradeCfg(TiXmlElement *RootElement);
	int InitUpGradeProbCfg(TiXmlElement *RootElement);
	int InitImageCfg(TiXmlElement *RootElement);
	int InitSpecialImageCfg(TiXmlElement *RootElement);
	int InitSpecialImageUpgradeCfg(TiXmlElement *RootElement);
	int InitOldEquipCfg(TiXmlElement *RootElement);
	int InitEquipCfg(TiXmlElement *RootElement);
	int InitSkillCfg(TiXmlElement *RootElement);
	int InitUpStarExpCfg(TiXmlElement *RootElement);
	int InitUpStarStuffCfg(TiXmlElement *RootElement);
	int InitEquipSkillLevel(TiXmlElement *RootElement);

	MountOtherConfig m_other_cfg;

	int m_use_jinjie_card_reward_itemid;
	int m_chengzhangdan_percent;
	int m_temporary_image_time;
	short m_active_equip_grade;
	short m_active_equip_skill_level;

	//////////////////////////////////////////////////////////////////////////
	MountLevelConfig m_level_list[MountParam::MAX_LEVEL + 1];

	//////////////////////////////////////////////////////////////////////////
	MountGradeConfig m_grade_cfg_list[MountParam::MAX_GRADE];

	struct MountUpGradeProbList
	{
		static const int MAX_PROB_COUNT_PER_GRADE = 600;

		MountUpGradeProbList() : grade(0), prob_count(0) {}

		bool Add(MountUpGradeProbConfig &cfg)
		{
			if (prob_count >= MAX_PROB_COUNT_PER_GRADE) return false;
			
			prob_list[prob_count ++] = cfg;
			return true;
		}

		short grade;
		short prob_count;
		MountUpGradeProbConfig prob_list[MAX_PROB_COUNT_PER_GRADE];
	};

	std::map<int, MountUpGradeProbList> m_upgrade_prob_map;

	MountImageConfig m_image_list[MountParam::MAX_IMAGE_ID + 1];

	////////////////////////////////////////////////////////////////////////////
	MountSpecialImgCfg m_special_img_cfglist[MountParam::MAX_SPECIAL_IMAGE_ID + 1];

	struct MountSpecialImgUpgradeCfgList
	{
		MountSpecialImgUpgradeCfgList() : max_grade(0) {}

		int max_grade;
		MountSpecialImgUpgradeCfg upgrade_list[MountParam::MAX_UPGRADE_LIMIT + 1];
	};

	typedef std::map<int, MountSpecialImgUpgradeCfgList> MountSpecialImgUpgradeCfgMap;
	MountSpecialImgUpgradeCfgMap m_special_img_upgrade_map;

	////////////////////////////////////////////////////////////////////////////
	MountEquipConifg m_old_equip_cfg_list[MountParam::EQUIP_COUNT];
	MountEquipConifg m_equip_cfg_list[MountParam::EQUIP_COUNT];
	int m_equip_skill_level_cfg[MountParam::EQUIP_MAX_LEVEL + 1];

	//////////////////////////////////////////////////////////////////////////
	MountSkillConifg m_skill_cfg_list[MountParam::SKILL_COUNT][MountParam::SKILL_MAX_LEVEL + 1];

	int m_max_star_level;
	MountUpStarExpCfg m_upstar_exp_list[MountParam::MAX_STAR_LEVEL];
	MountUpStarStuffCfg m_upstar_item_list[MountParam::MAX_UP_STAR_ITEM_COUNT];
};

#endif

