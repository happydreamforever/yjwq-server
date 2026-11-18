#ifndef __LITTLEPET_CONFIG_HPP__
#define __LITTLEPET_CONFIG_HPP__

#include "servercommon/littlepetdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"

static const int LITTLEPET_MAX_QUALITY_TYPE = 4;								// 小宠物品质
static const int LITTLEPET_MAX_NUM = 20;										// 小宠物配置最大数量
static const int LITTLEPET_CHOU_CFG_MAX_COUNT = 50;								// 小宠物抽奖配置最大数量
static const int LITTLEPET_EXCHANGE_CFG_MAX_NUM = 50;							// 小宠物兑换配置最大数量
static const int LITTLEPET_FEED_LEVEL_MAX = 100;								// 小宠物喂养等级最大数
static const int LITTLEPET_EQUIP_LEVEL_MAX = 100;								// 小宠物装备等级最大数
static const int LITTLEPET_CONVERSION_PET_MAX_COUNT = 3;						// 兑换超级宠物列表

struct LittlePetOtherCfg
{
	LittlePetOtherCfg() : feed_need_gold(0),
		per_pet_interact_times(0), per_user_total_interact_times(0), per_interact_add_score(0), feed_clear_interval_h(0), fangsheng_grid_add_num(0),
		feed_value(0), one_chou_consume_gold(0), ten_chou_consume_gold(0), free_chou_interval_h(0), rename_consume(0), buy_special_pet_need_gold(0), can_conversion_time(0),
		little_target_activate_pet_count(0), little_target_activate_pet_quality(0), little_target_activate_need_gold(0)
	{}

	int feed_need_gold;
	int per_pet_interact_times;													// 每个宠物互动次数
	int per_user_total_interact_times;											// 每个玩家的总互动次数
	int per_interact_add_score;													// 每次互动增加次数
	int feed_clear_interval_h;													// 饱食度清空间隔
	int fangsheng_grid_add_num;													// 一个强化格子增加的返还物品数量
	int feed_value;																// 每次增加的饱食度
	int one_chou_consume_gold;													// 1抽所需消耗
	int ten_chou_consume_gold;													// 10抽所需消耗
	int free_chou_interval_h;													// 没费抽奖间隔
	int rename_consume;															// 更改名字所需消耗
	ItemConfigData first_reward_item_cfg;										// 首次抽奖物品
	int choujiang_get_score;													// 抽奖获得积分
	int buy_special_pet_need_gold;												// 购买
	int can_conversion_time;													// 系统开启后可收集兑换宠物的时间
	short little_target_activate_pet_count;										// 小目标所需激活宠物数量
	short little_target_activate_pet_quality;									// 小目标所需激活宠物品质
	ItemConfigData little_target_activate_reward;								// 小目标激活奖励
	int little_target_activate_need_gold;										// 小目标购买所需花费
};

struct LittlePetBirthValueCfg
{
	LittlePetBirthValueCfg() : value_type(0), value_max(0), value_min(0) {}

	int value_type;
	int value_max;
	int value_min;
};

struct LittlePetStrengthenValueCfg
{
	LittlePetStrengthenValueCfg() : value_type(0), weight(0), value_max(0), value_min(0), value_criticality(0) {}

	int value_type;
	int weight;
	int value_max;
	int value_min;
	int value_criticality;
};

struct LittlePetStrengthenCfg
{
	LittlePetStrengthenCfg() : point_type(-1), baodi_count(0), total_weight(0) {}

	int point_type;
	int baodi_count;
	int total_weight;

	LittlePetStrengthenValueCfg strengthen_value_cfg[LITTLEPET_VALUE_TYPE_MAX_NUM];
};

struct LittlePetQualityCfg
{
	LittlePetQualityCfg() : quality_type(0), grid_num(0), max_feed_degree(0), add_attr_percent(0), qianghua_need_item_id(0), qianghua_need_item_num(0), is_specail(0) {}

	int quality_type;									// 品质类型
	int grid_num;										// 强化格子数
	int max_feed_degree;								// 饱食度上限
	int add_attr_percent;								// 饱食属性加成
	ItemID qianghua_need_item_id;						// 强化所需物品
	int qianghua_need_item_num;							// 强化所需物品数量
	int is_specail;										// 是否有特殊点

	LittlePetBirthValueCfg base_value_cfg[LITTLEPET_VALUE_TYPE_MAX_NUM];
	LittlePetStrengthenCfg strengthen_cfg[LITTLEPET_QIANGHUAPOINT_CURRENT_NUM];							// 小宠物强化生成配置
};

struct LittlePetBaseCfg
{
	LittlePetBaseCfg() : little_pet_id(0), active_item_id(0), quality_type(0), using_img_id(0), attr_addition(0) { memset(pet_name, 0, sizeof(GameName)); }

	int little_pet_id;
	int active_item_id;
	int quality_type;
	int using_img_id;
	ItemConfigData return_item;
	GameName pet_name;

	int attr_list[LITTLEPET_VALUE_TYPE_MAX_NUM];
	int attr_addition;							// 增加基础属性百分比
};

struct LittlePetChouJiangCfg
{
	struct ChouJiangCfg
	{
		ChouJiangCfg() : seq(0), weight(0), is_broadcast(0) {}
		int seq;
		int weight;
		int is_broadcast;
		ItemConfigData reward_item_cfg;
	};

	ChouJiangCfg chou_cfg_list[LITTLEPET_CHOU_CFG_MAX_COUNT];
};

struct LittlePetExchangeCfg
{
	LittlePetExchangeCfg() : seq(0), need_score(0) {}

	int seq;
	int need_score;
	ItemConfigData exchange_item_cfg;
};

struct LittlePetFeedCfg
{
	LittlePetFeedCfg() : feed_level(0), max_hp(0), gongji(0), fangyu(0), base_attr_add_per(0)
	{
		memset(stuff_id_list, 0, sizeof(stuff_id_list));
		memset(stuff_num_list, 0, sizeof(stuff_num_list));
	}

	int feed_level;
	int max_hp;
	int gongji;
	int fangyu;
	int base_attr_add_per;
	int stuff_id_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	int stuff_num_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
};

struct LittlePetEquipUplevelCfg
{
	LittlePetEquipUplevelCfg() : equip_index(0), level(0), stuff_id(0), stuff_num(0), maxhp(0), gongji(0), fangyu(0), base_attrs_add_per(0) {}

	int equip_index;
	int level;
	int stuff_id;
	int stuff_num;
	int maxhp;
	int gongji;
	int fangyu;
	int base_attrs_add_per;
};

struct ConversionSpecialPet
{
	ConversionSpecialPet() : index(0), active_item_id(0) { memset(pet_id_list, 0, sizeof(pet_id_list)); }

	int index;
	int pet_id_list[LITTLE_PET_PERSON_MAX_NUM];
	int active_item_id;
};

class LittlePetCfg : public ConfigBase
{
public:
	LittlePetCfg();
	~LittlePetCfg();

	bool Init(std::string path, std::string *err);

	const LittlePetOtherCfg & GetLittlePetOtherCfg() { return m_other_cfg; }																	// 其他配置
	int GetQualityTypeByPetId(int id);
	const LittlePetBaseCfg * GetBaseCfgById(int Pet_id);
	const LittlePetBaseCfg * GetBaseCfgByItemID(ItemID item_id);
	const LittlePetBaseCfg * GetBaseCfgByImgId(int img_id);
	const LittlePetQualityCfg * GetLittlePetQualityCfg(int quality_type);
	const LittlePetStrengthenCfg * GetLittlePetStrengthenCfg(int quality_type, int point_type);
	int GetLittlePetChouCfgCount() { return  m_chou_cfg_count; }
	int GetLittlePetChouTotalWeight() { return  m_chou_total_weight; }
	const LittlePetChouJiangCfg & GetLittlePetChouCfg();
	int GetLittlePetExchangeCfgCount() { return m_exchange_cfg_count; }
	const LittlePetExchangeCfg * GetLittlePetExchangeCfg(int seq);

	const LittlePetEquipUplevelCfg * GetEquipmentUplevelCfg(int equip_index, int level);
	const LittlePetFeedCfg * GetFeedCfg(int feed_level);

	ConversionSpecialPet * GetConversionSpecialPetCfgByIndex(const int seq);

	bool IsValidSpecialPetSeq(int seq) { return seq >= 0 && seq < m_conversion_cfg_count && seq < LITTLEPET_CONVERSION_PET_MAX_COUNT; }

private:

	int InitOtherCfg(TiXmlElement *RootElement);
	int InitQualityCfg(TiXmlElement *RootElement);
	int InitLittlePetBaseCfg(TiXmlElement *RootElement);
	int InitStrengthenCfg(TiXmlElement *RootElement);
	int InitChouCfg(TiXmlElement *RootElement);
	int InitExchangeCfg(TiXmlElement *RootElement);
	int InitFeedCfg(TiXmlElement *RootElement);
	int InitEquipUplevelCfg(TiXmlElement *RootElement);
	int InitConversionSpecialPetCfg(TiXmlElement *RootElement);

	LittlePetOtherCfg m_other_cfg;																		// 其他配置

	int m_base_cfg_count;																				// 小宠物配置数量
	LittlePetBaseCfg m_base_cfg[LITTLEPET_MAX_NUM];														// 最大小宠物配置数量

	LittlePetQualityCfg m_quality_cfg[LITTLEPET_MAX_QUALITY_TYPE + 1];									// 小宠物品质配置

	int m_chou_cfg_count;																				// 小宠物抽奖配置数量
	int m_chou_total_weight;																			// 抽奖总权重
	LittlePetChouJiangCfg m_chou_cfg;																	// 小宠物抽奖配置

	int m_exchange_cfg_count;
	LittlePetExchangeCfg m_exchang_cfg[LITTLEPET_EXCHANGE_CFG_MAX_NUM];									// 小宠物兑换配置

	LittlePetFeedCfg m_feed_cfg_list[LITTLEPET_FEED_LEVEL_MAX + 1];										// 宠物喂养配置

	LittlePetEquipUplevelCfg m_equip_uplevel_cfg_list[LITTLEPET_EQUIP_INDEX_MAX_NUM][LITTLEPET_EQUIP_LEVEL_MAX + 1]; // 装备升级配置列表

	int m_conversion_cfg_count;
	ConversionSpecialPet conversion_special_pet_list[LITTLEPET_CONVERSION_PET_MAX_COUNT];				// 兑换特殊宠物所需宠物
};


#endif // __LITTLEPET_CONFIG_HPP__
