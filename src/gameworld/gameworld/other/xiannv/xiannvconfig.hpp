#ifndef __XIANNV_CONFIG_HPP__
#define __XIANNV_CONFIG_HPP__

#include "servercommon/struct/xiannvparam.hpp"
#include "servercommon/configbase.h"
#include <set>
#include <map>

class TiXmlElement;

struct XiannvOtherCfg
{
	XiannvOtherCfg() : main_percent(0), aid_percent(0), idle_percent(0), rename_consume_gold(0), chou_ling_free_times(0), double_ling_gold(0), fetch_ling_time(0),
					   special_xiannv_free_open_time_limit(0), activate_xiannv_id(0), special_xiannv_activate_card_cost(0), special_xiannv_id(0), special_xiannv_attr_percent(0),
					   small_target_need_activate_xiannv_id(0), small_target_buy_reward_item_cost(0), huanhua_num(0), special_cap_add(0)
	{
	}

	int main_percent;
	int aid_percent;
	int idle_percent;
	int rename_consume_gold;
	int chou_ling_free_times;										// 每日免费引灵次数
	int double_ling_gold;											// 双倍领取灵液
	int fetch_ling_time;											// 每天最大领取次数
	int special_xiannv_free_open_time_limit;						// 特殊伙伴免费开启时间限制					
	int activate_xiannv_id;											// 激活伙伴ID(激活条件)
	ItemConfigData  special_xiannv_activate_card;					// 特殊伙伴激活卡 
	int special_xiannv_activate_card_cost;							// 购买特殊伙伴激活卡花费
	int special_xiannv_id;											// 特殊伙伴索引（幻化索引）
	int special_xiannv_attr_percent;								// 特殊伙伴属性加成万分比

	int small_target_need_activate_xiannv_id;
	ItemConfigData small_target_reward_item;
	int small_target_buy_reward_item_cost;
	int huanhua_num;
	int special_cap_add;
};

struct XiannvBaseCfg
{
	struct ConfigItem 
	{
		ConfigItem() : xiannv_id(0), skill_id(0), active_item_id(0)
		{
			memset(xiannv_name, 0, sizeof(xiannv_name));
		}

		int xiannv_id;
		GameName xiannv_name;
		int skill_id;
		ItemID active_item_id;
	};

	XiannvBaseCfg() {}

	ConfigItem cfg_list[MAX_XIANNV_COUNT];
};

const static int MAX_XIANNV_LEVEL = 1000;	// 最大仙女等级
struct XiannvLevelCfg
{
	struct ConfigItem
	{
		ConfigItem() : id(0), level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), xiannv_gongji(0)
		{
		}

		int id;
		int level;
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int xiannv_gongji;
	};

	XiannvLevelCfg() {}

	ConfigItem cfg_list[MAX_XIANNV_COUNT][MAX_XIANNV_LEVEL + 1];
};

const static int MAX_XIANNV_ZIZHI = 100;	// 最大仙女资质
struct XiannvZiZhiCfg
{
	struct ConfigItem
	{
		ConfigItem() : id(0), level(0), uplevel_stuff_id(0), uplevel_stuff_num(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), xiannv_gongji(0)
		{
		}

		int id;
		int level;
		ItemID uplevel_stuff_id;
		int uplevel_stuff_num;
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int xiannv_gongji;
	};

	XiannvZiZhiCfg() {}

	ConfigItem cfg_list[MAX_XIANNV_COUNT][MAX_XIANNV_ZIZHI + 1];
};

struct XiannvHuanHuaCfg
{
	struct ConfigItem
	{
		ConfigItem() : id(0), active_item_id(0), xiannv_gongji(0)
		{
		}

		int id;
		ItemID active_item_id;
		int xiannv_gongji;
	};

	XiannvHuanHuaCfg() : huanhua_count(0) {}

	int huanhua_count;
	ConfigItem cfg_list[MAX_XIANNV_HUANHUA_COUNT];
};

const static int MAX_XIANNV_HUANHUA_LEVEL = 150;	// 最大仙女幻化等级
struct XiannvHuanHuaLevelCfg
{
	struct ConfigItem
	{
		ConfigItem() : id(0), level(0), uplevel_stuff_id(0), uplevel_stuff_num(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), xiannv_gongji(0)
		{
		}

		int id;
		int level;
		ItemID uplevel_stuff_id;
		int uplevel_stuff_num;
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int xiannv_gongji;
	};

	XiannvHuanHuaLevelCfg() {}

	ConfigItem cfg_list[MAX_XIANNV_HUANHUA_COUNT][MAX_XIANNV_HUANHUA_LEVEL + 1];
};

struct NvshenShengwuOtherCfg
{
	NvshenShengwuOtherCfg() : one_chou_need_gold(0), ten_chou_need_gold(0) {}

	int one_chou_need_gold;
	int ten_chou_need_gold;
};

struct NvshenShengwuSkillCfg
{
	static const int MAX_SKILL_LEVEL = 10;

	struct SkillItem
	{
		SkillItem() : level(0), trigger_rate(0), cool_down_ms(0), param_1(0), param_2(0) {}

		int level;
		int trigger_rate;							// 技能触发万份比
		int cool_down_ms;
		int param_1;
		int param_2;
	};

	NvshenShengwuSkillCfg() : skill_id(0), max_level(-1) {}

	int skill_id;

	int max_level;
	SkillItem level_cfg_list[MAX_SKILL_LEVEL + 1];
};

struct NvshenShengwuInfoCfg
{
	static const int MAX_LEVEL = 300;

	enum
	{
		BROADCAST_TYPE_NONE = 0,
		BROADCAST_TYPE_1,			// 法则升级传闻
		BROADCAST_TYPE_2,			// 技能升级传闻

		BROADCAST_TYPE_COUNT,
	};

	struct ShengwuItem
	{
		ShengwuItem() : level(0), upgrade_need_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), fujia(0), mianshang(0), skill_id(0), skill_level(0), broadcast_type(BROADCAST_TYPE_NONE)
		{
		}

		int level;					// 等级	
		int upgrade_need_exp;		// 升级需要经验
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int fujia;
		int mianshang;
		int skill_id;				// 附带技能
		int skill_level;			// 技能等级

		int broadcast_type;			// 抽到后传闻类型
	};

	NvshenShengwuInfoCfg() : shengwu_id(0), max_level(-1) {}

	int shengwu_id;

	int max_level;
	ShengwuItem level_cfg_list[MAX_LEVEL + 1];
};

struct NvshenShengwuChouConsumeCfg
{
	NvshenShengwuChouConsumeCfg() : min_level(0), max_level(0), chou_exp_stuff(0), chou_exp_gold(0)
	{}

	int min_level;
	int max_level;
	int chou_exp_stuff;
	int chou_exp_gold;
};

struct NvshenShengwuExpChouCfg
{
	enum ChouType
	{
		CHOU_TYPE_NORMAL = 0,		// 普通抽
		CHOU_TYPE_PERFECT,			// 完美抽

		CHOU_TYPE_COUNT
	};

	NvshenShengwuExpChouCfg() : chou_type(0), rate1_exp(0), rate2_exp(0), rate3_exp(0)
	{
		memset(rate_shengwu_list, 0, sizeof(rate_shengwu_list));
	}

	int chou_type;
	int rate1_exp;					// 概率1(20%)增加的经验值
	int rate2_exp;					// 概率2(20%)增加的经验值
	int rate3_exp;					// 概率3(60%)增加的经验值

	int rate_shengwu_list[XIANNV_SHENGWU_MAX_ID + 1]; // 每个圣物对应能抽到的概率
};

struct NvshenShengwuGongmingCfg
{
	static const int MAX_LEVEL = 150;	// 最大格子等级

	struct ItemCfg
	{
		ItemCfg() : level(0), upgrade_need_ling(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), fujia(0), mianshang(0), skill_id(0),
		            trigger_rate(0), cool_down_ms(0), param_1(0), param_2(0), capbility(0), attr_percent(0), is_broadcast(false) {}

		int level;
		int upgrade_need_ling;
		int maxhp;
		int gongji;
		int fangyu;
		int mingzhong;
		int shanbi;
		int baoji;
		int jianren;
		int fujia;
		int mianshang;

		int skill_id;			// 增益对应技能的属性
		int trigger_rate;		// 触发万分比
		int cool_down_ms;		// 冷却时间（毫秒）
		int param_1;
		int param_2;

		int capbility;			// 技能增加加战力（没属性加成的时候也要给点战力增加）
		int attr_percent;		// 增加整个系统属性万份比

		bool is_broadcast;
	};

	NvshenShengwuGongmingCfg() : grid_id(0), max_level(-1) {}

	int grid_id;

	int max_level;
	ItemCfg level_cfg_list[MAX_LEVEL + 1];
};

struct NvshenShengwuChouLingCfg
{
	static const int MAX_LING_CFG_COUNT = 7;		// 注意，是指抽灵配置的个数，不是配置里的‘灵字数量’

	NvshenShengwuChouLingCfg() : ling_count(0), ling_value(0), gold_rate(0), free_rate(0) {}

	int ling_count;									// 灵字数量
	int ling_value;
	int gold_rate;
	int free_rate;
};

struct NvshenShengwuChouLingConsumeCfg
{
	const static int MAX_CFG_COUNT = 10;

	NvshenShengwuChouLingConsumeCfg(): chou_ling_times(0), consume_gold(0) {}

	int chou_ling_times;
	int consume_gold;								// 消耗元宝
};

class XiannvConfig : public ConfigBase
{
public:
	XiannvConfig();
	~XiannvConfig();

	bool Init(std::string path, std::string *err);

	const XiannvOtherCfg * GetOtherCfg() const { return &m_other_cfg; }
	const XiannvBaseCfg::ConfigItem * GetBaseCfg(int xiannv_id) const;
	const XiannvLevelCfg::ConfigItem * GetLevelCfg(int xiannv_id, int level) const;
	const XiannvZiZhiCfg::ConfigItem * GetZiZhiCfg(int xiannv_id, int level) const;
	int GetHuanHuaCount() const { return m_huanhua_cfg.huanhua_count; }
	const XiannvHuanHuaCfg::ConfigItem * GetHuanHuaCfg(int huanhua_id) const;
	const XiannvHuanHuaLevelCfg::ConfigItem * GetHuanHuaLevelCfg(int huanhua_id, int level) const;

	const NvshenShengwuSkillCfg::SkillItem * GetShengwuSkillCfg(int skill_id, int skill_level) const;
	const NvshenShengwuExpChouCfg * GetShengwuExpChouCfg(int chou_type) const;
	const NvshenShengwuInfoCfg::ShengwuItem * GetShengwuCfg(int shengwu_id, int shengwu_level) const;
	const NvshenShengwuChouConsumeCfg* GetShengwuChouConsumeCfg(int level) const;
	const NvshenShengwuGongmingCfg::ItemCfg * GetGongmingGridCfg(int grid_id, int level) const;
	const std::set<int> * GetGridDependCfg(int grid) const;
	const NvshenShengwuChouLingCfg * GetChouLingCfg(int cur_ling_count) const;
	const int GetChouLingConsumeGold(int chou_ling_times) const;

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitBaseCfg(TiXmlElement *RootElement);
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitZiZhiCfg(TiXmlElement *RootElement);
	int InitHuanHuaCfg(TiXmlElement *RootElement);
	int InitHuanHuaLevelCfg(TiXmlElement *RootElement);

	int InitSkillCfg(TiXmlElement *RootElement);
	int InitShengwuInfoCfg(TiXmlElement *RootElement);
	int InitShengwuChouConsumeCfg(TiXmlElement *RootElement);
	int InitExpCfg(TiXmlElement *RootElement);
	int InitGongmingCfg(TiXmlElement *RootElement);
	int InitGridDependCfg(TiXmlElement *RootElement);
	int InitChouLingCfg(TiXmlElement *RootElement);
	int InitChouLingConsumeCfg(TiXmlElement *RootElement);

	XiannvOtherCfg m_other_cfg;
	XiannvBaseCfg m_base_cfg;
	XiannvLevelCfg m_level_cfg;
	XiannvZiZhiCfg m_zizhi_cfg;
	XiannvHuanHuaCfg m_huanhua_cfg;
	XiannvHuanHuaLevelCfg m_huanhua_level_cfg;

	NvshenShengwuSkillCfg m_skill_cfg_list[XIANNV_SHENGWU_SKILL_TYPE_COUNT];

	int m_shengwu_max_id;
	NvshenShengwuInfoCfg m_shengwu_info_cfg_list[XIANNV_SHENGWU_MAX_ID + 1];

	int m_shengwu_chou_comsume_count;
	NvshenShengwuChouConsumeCfg m_shengwu_chou_comsuem_list[XIANNV_SHENGWU_CHOU_COMSUEM_MAX_COUNT];

	NvshenShengwuExpChouCfg m_chou_exp_cfg_list[NvshenShengwuExpChouCfg::CHOU_TYPE_COUNT];

	NvshenShengwuGongmingCfg m_grid_cfg_list[XIANNV_SHENGWU_GONGMING_MAX_GRID_ID + 1];

	std::map<int, std::set<int> > m_grid_depend_list_map;		// 格子依赖关系配置

	NvshenShengwuChouLingCfg m_chou_ling_cfg_list[NvshenShengwuChouLingCfg::MAX_LING_CFG_COUNT];

	int m_chou_ling_consume_cfg_count;
	NvshenShengwuChouLingConsumeCfg m_chou_ling_consume_cfg_list[NvshenShengwuChouLingConsumeCfg::MAX_CFG_COUNT];
};

#endif // __XIANNV_CONFIG_HPP__
