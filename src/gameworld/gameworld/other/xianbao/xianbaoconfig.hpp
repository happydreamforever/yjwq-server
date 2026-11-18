#ifndef XIANBAO_CONFIG_HPP
#define XIANBAO_CONFIG_HPP

#include <map>
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/struct/xianbaoparam.hpp"
#include "servercommon/configbase.h"
#include "item/itembase.h"

#define XIANBAO_CFG() LOGIC_CONFIG->GetXianBaoConfig()

class TiXmlElement;

struct XianBaoOtherConfig
{
	XianBaoOtherConfig() : extra_attrs_per_grade(0), extra_attrs_per(0) {}

	int extra_attrs_per_grade;
	int extra_attrs_per;
};

// 仙宝等级
struct XianBaoLevelConfig
{
	XianBaoLevelConfig() : xianbao_level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{
	}

	int xianbao_level;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
};

// 仙宝进阶
struct XianBaoGradeConfig
{
	XianBaoGradeConfig() : grade(0), client_grade(0), upgrade_stuff_id(0), upgrade_stuff2_id(0), upgrade_stuff_count(0),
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

// 仙宝进阶成功率
struct XianBaoUpGradeProbConfig
{
	XianBaoUpGradeProbConfig() : low_bless_val(0), high_bless_val(0), succ_rate(0),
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
struct XianBaoImageConfig								 
{
	XianBaoImageConfig() : image_id(0)
	{
		memset(image_name, 0, sizeof(image_name));
	}

	int image_id;
	GameName image_name;
};

// 特殊形象
struct XianBaoSpecialImgCfg
{
	XianBaoSpecialImgCfg() : image_id(0){}

	bool IsValid() { return 0 != image_id; }

	int image_id;
};

struct XianBaoSpecialImgUpgradeCfg
{
	XianBaoSpecialImgUpgradeCfg() : image_id(0), grade(0), stuff_id(0), stuff_num(0),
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

// 仙宝装备
struct XianBaoEquipConifg
{
	XianBaoEquipConifg() : max_level(0) {}

	int max_level;

	struct XianBaoEquipLevelInfo
	{
		XianBaoEquipLevelInfo(): maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), add_percent(0) {}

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

	XianBaoEquipLevelInfo level_cfg[XianBaoParam::EQUIP_MAX_LEVEL + 1];
};

// 仙宝技能
struct XianBaoSkillConifg
{
	XianBaoSkillConifg() : index(0), skill_type(0), skill_level(0), xianbao_grade(0),
		uplevel_stuff_id(0), uplevel_stuff_num(0), param_a(0), param_b(0), param_c(0), param_d(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0) , capability(0){}

	int index;
	int skill_type;
	int skill_level;
	int xianbao_grade;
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

struct XianBaoUpStarExpCfg
{
	XianBaoUpStarExpCfg(): up_star_level_exp(0), up_start_total_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), movespeed(0) {}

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

struct XianBaoUpStarStuffCfg
{
	XianBaoUpStarStuffCfg(): up_star_item_index(0), up_star_item_id(0), star_exp(0), baoji_per(0), baoji_mul(0){}

	short up_star_item_index;
	ItemID up_star_item_id;
	int star_exp;
	int baoji_per;
	int baoji_mul;
};

class XianBaoConfig : public ConfigBase
{
public:
	XianBaoConfig();
	~XianBaoConfig();

	bool Init(const std::string &configname, std::string *err);

	const XianBaoOtherConfig & GetOtherCfg() { return m_other_cfg; }

	const XianBaoLevelConfig * GetLevelConfig(int xianbao_level);
	const XianBaoGradeConfig * GetGradeConfig(int grade);
	const XianBaoUpGradeProbConfig * GetUpGradeProbConfig(int grade, int bless_val);
	const XianBaoImageConfig * GetXianBaoImage(int xianbao_image_id);

	int GetUseJinjieCardRewardItemID() { return m_use_jinjie_card_reward_itemid; }
	int GetChengZhangDanPercent() { return m_chengzhangdan_percent; }
	int GetTemporaryImageValidTime(){return m_temporary_image_time;}
	int GetActiveEquipGrade() {return m_active_equip_grade;}
	int GetActiveEquipSkillLevel() {return m_active_equip_skill_level;}
	int GetEquipSkillLevel(int min_equip_level);

	const XianBaoSpecialImgCfg * GetSpecialImgCfg(int special_img_id);
	const XianBaoSpecialImgUpgradeCfg * GetSpecialImgUpgradeCfg(int special_img_id, int grade);
	const XianBaoEquipConifg * GetEquipCfg(int equip_idx);
	const XianBaoSkillConifg * GetSkillCfg(int skill_idx, int level);
	const XianBaoUpStarExpCfg * GetUpStarExpCfg(int star_level);
	int GetMaxStarLevel() { return m_max_star_level; }

	const XianBaoUpStarStuffCfg * GetUpStarStuffCfg(int stuff_index);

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

	XianBaoOtherConfig m_other_cfg;

	int m_use_jinjie_card_reward_itemid;
	int m_chengzhangdan_percent;
	int m_temporary_image_time;
	short m_active_equip_grade;
	short m_active_equip_skill_level;

	//////////////////////////////////////////////////////////////////////////
	XianBaoLevelConfig m_level_list[XianBaoParam::MAX_LEVEL + 1];

	//////////////////////////////////////////////////////////////////////////
	XianBaoGradeConfig m_grade_cfg_list[XianBaoParam::MAX_GRADE];

	struct XianBaoUpGradeProbList
	{
		static const int MAX_PROB_COUNT_PER_GRADE = 600;

		XianBaoUpGradeProbList() : grade(0), prob_count(0) {}

		bool Add(XianBaoUpGradeProbConfig &cfg)
		{
			if (prob_count >= MAX_PROB_COUNT_PER_GRADE) return false;
			
			prob_list[prob_count ++] = cfg;
			return true;
		}

		short grade;
		short prob_count;
		XianBaoUpGradeProbConfig prob_list[MAX_PROB_COUNT_PER_GRADE];
	};

	std::map<int, XianBaoUpGradeProbList> m_upgrade_prob_map;

	XianBaoImageConfig m_image_list[XianBaoParam::MAX_IMAGE_ID + 1];

	////////////////////////////////////////////////////////////////////////////
	XianBaoSpecialImgCfg m_special_img_cfglist[XianBaoParam::MAX_SPECIAL_IMAGE_ID + 1];

	struct XianBaoSpecialImgUpgradeCfgList
	{
		XianBaoSpecialImgUpgradeCfgList() : max_grade(0) {}

		int max_grade;
		XianBaoSpecialImgUpgradeCfg upgrade_list[XianBaoParam::MAX_UPGRADE_LIMIT + 1];
	};

	typedef std::map<int, XianBaoSpecialImgUpgradeCfgList> XianBaoSpecialImgUpgradeCfgMap;
	XianBaoSpecialImgUpgradeCfgMap m_special_img_upgrade_map;

	////////////////////////////////////////////////////////////////////////////
	XianBaoEquipConifg m_old_equip_cfg_list[XianBaoParam::EQUIP_COUNT];
	XianBaoEquipConifg m_equip_cfg_list[XianBaoParam::EQUIP_COUNT];
	int m_equip_skill_level_cfg[XianBaoParam::EQUIP_MAX_LEVEL + 1];

	//////////////////////////////////////////////////////////////////////////
	XianBaoSkillConifg m_skill_cfg_list[XianBaoParam::SKILL_COUNT][XianBaoParam::SKILL_MAX_LEVEL + 1];

	int m_max_star_level;
	XianBaoUpStarExpCfg m_upstar_exp_list[XianBaoParam::MAX_STAR_LEVEL];
	XianBaoUpStarStuffCfg m_upstar_item_list[XianBaoParam::MAX_UP_STAR_ITEM_COUNT];
};

#endif

