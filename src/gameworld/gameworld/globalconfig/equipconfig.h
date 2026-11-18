#ifndef EQUIPCONFIG_H
#define EQUIPCONFIG_H

#include <map>
#include <vector>
#include "servercommon/struct/itemlistparam.h"
#include "equipment/equipment.h"
#include "item/itembase.h"
#include "servercommon/maildef.hpp"
#include "item/itempool.h"

class TiXmlElement;

/*
装备配置 equipforge.xml
*/

struct EquipOtherCfg
{
	int xianpin_attr_level_param = 0;
	int xianpin_attr_level_color_gold = 0;							// 金色装备仙品属性等级参数
};

/////强化操作配置////////////////////////////////////////////////
struct StrengthBaseConfig										
{
	StrengthBaseConfig() : equip_index(0), strength_level(0), equip_level(0), need_order(0), stone_hole_num(0), coin(0), stuff_id(0), stuff_count(0),
						   base_succ_rate(0), is_downlevel_on_fail(0), protect_stuff_id(0), protect_stuff_count(0), lucky_val_success(0), lucky_val_fail(0), 
						  add_maxhp(0), add_gongji(0), add_fangyu(0), add_mingzhong(0), add_shanbi(0), add_baoji(0), add_jianren(0)
	{
	}

	short equip_index;
	short strength_level;										// 强化等级
	short equip_level;											// 装备等级
	short need_order;											// 所需的阶数等级
	short stone_hole_num;										// 宝石孔数
	int coin;													// 消耗铜钱
	ItemID stuff_id;											// 强化材料ID
	short stuff_count;											// 强化材料数量
	int base_succ_rate;											// 基础成功率
	int is_downlevel_on_fail;									// 失败时是否掉级
	ItemID protect_stuff_id;									// 保护符ID
	short protect_stuff_count;									// 保护符数量
	short lucky_val_success;									// 幸运值上限
	short lucky_val_fail;										// 幸运值下限

	int add_maxhp;												// 强化气血
	int add_gongji;												// 强化攻击
	int add_fangyu;                                             // 强化防御
	int add_mingzhong;
	int add_shanbi;
	int add_baoji;
	int add_jianren;
};

//////全身总强化等级加成配置////////////////////////////////////
struct StrengthTotalLvlAddConfig
{
	StrengthTotalLvlAddConfig() : seq(0), total_strength_level(0), add_maxhp(0), add_gongji(0), add_fangyu(0),
								add_mingzhong(0), add_shanbi(0), add_baoji(0), add_jianren(0), is_broadcast(0)
	{
	}
	
	int seq;
	short total_strength_level;										// 强化总等级
	int add_maxhp;
	int add_gongji;
	int add_fangyu;
	int add_mingzhong;
	int add_shanbi;
	int add_baoji;
	int add_jianren;
	int is_broadcast;
};

//////升星配置/////////////////////////////////////////////////////
struct UpStarConfig
{
	UpStarConfig() : equip_index(0), star_level(0), equip_level(0), need_mojing(0), add_maxhp(0), add_gongji(0), add_fangyu(0), is_broadcast(0)
	{
	}

	int equip_index;
	int star_level;
	int equip_level;
	int need_mojing;
	int add_maxhp;
	int add_gongji;
	int add_fangyu;
	int is_broadcast;
};

// 全身升星
struct UpStarTotalConfig
{
	UpStarTotalConfig() : seq(0), total_star(0), add_maxhp(0), add_gongji(0), add_fangyu(0), is_broadcast(0)
	{
	}
	
	int seq;
	int total_star;
	int add_maxhp;
	int add_gongji;
	int add_fangyu;
	int is_broadcast;
};


//////传承配置/////////////////////////////////////////////////////

// 仙品属性的类型属于那种装备的，BIG_TYPE_ALL:攻击、防御类型的装备都可以有这种仙品属性
enum BIG_TYPE
{
	BIG_TYPE_GONGJI = 0,					// 攻击
	BIG_TYPE_FANGYU,						// 防御
	BIG_TYPE_ALL,							// 全部
};

enum QUALITY_COLOR_TYPE
{
	QUALITY_COLOR_TYPE_INVALID = 0,	

	QUALITY_COLOR_TYPE_GOOD,						
	QUALITY_COLOR_TYPE_NORMAL,					

	QUALITY_COLOR_TYPE_MAX,
};


enum INHERIT_TYPE
{
	COMMON_INHERIT = 0,				// 普通继承
	LUCKY_INHERIT,					// 幸运继承
	INHERIT_MAX,
};

enum COST_TYPE
{
	COST_COIN = 0,					// 铜钱
	COST_GOLD,						// 元宝
	COST_MAX,
};

struct InheritConfig									 
{
	InheritConfig() : coin(0), gold(0), xy_gold(0)
	{

	}

	int coin;											
	int gold;
	int xy_gold;
};

//////提升品质配置////////////////////////////////////////////////
// struct UpQualityConfig
// {
// 	UpQualityConfig() : equip_index(0), quality(0), equip_level(0), coin(0), 
// 						stuff_id(0), stuff_count(0), attr_percent(0)
// 	{
// 	}
// 
// 	short equip_index;
// 	short quality;												// 品质
// 	short equip_level;											// 装备等级
// 	int coin;													// 消耗铜钱
// 	ItemID stuff_id;											// 消耗材料ID
// 	short stuff_count;											// 消耗材料数量
// 	int attr_percent;
// };

//////神铸////////////////////////////////////////////////////
struct ShenOPConfig
{
	ShenOPConfig() : equip_index(0), shen_level(0), equip_level(0), coin(0), stuff_id(0), stuff_count(0), 
					 attr_percent(0), add_maxhp(0), add_gongji(0), add_fangyu(0), add_mingzhong(0), add_shanbi(0), add_baoji(0), add_jianren(0),
					 is_broadcast(0)
	{
	}

	int equip_index;
	int shen_level;
	int equip_level;
	int coin;
	ItemID stuff_id;
	short stuff_count;

	int attr_percent;
	int add_maxhp;
	int add_gongji;
	int add_fangyu;
	int add_mingzhong;
	int add_shanbi;
	int add_baoji;
	int add_jianren;
	short is_broadcast;
};

struct ShenOPTotalConfig
{
	ShenOPTotalConfig() : shen_level(0), add_maxhp(0), add_gongji(0), add_fangyu(0), add_mingzhong(0), add_shanbi(0), add_baoji(0), add_jianren(0), is_broadcast(0)
	{
	}

	int shen_level;
	int add_maxhp;
	int add_gongji;
	int add_fangyu;
	int add_mingzhong;
	int add_shanbi;
	int add_baoji;
	int add_jianren;
	int is_broadcast;
};

//////升级配置////////////////////////////////////////////////////
struct UpLevelConfig
{
	UpLevelConfig() : m_old_equip_id(0), m_new_equip_id(0), m_nv_wa_shi(0)
	{
	}

	short m_old_equip_id;										// 旧装备ID
	short m_new_equip_id;										// 新装备ID
	int m_nv_wa_shi;											// 消耗女娲石
};

// 宝石
struct StoneCfg
{
	StoneCfg() : item_id(0), stone_type(0), attr_type1(0), att_value1(0), attr_type2(0), att_value2(0),attr_type3(0),att_value3(0), level(0)
	{
	}

	int item_id;
	int stone_type;
	short attr_type1;
	int att_value1;
	short attr_type2;
	int att_value2;
	short attr_type3;
	int att_value3;
	int level;
	int level_need_num;
};

struct StoneExAdd
{
	StoneExAdd() : seq(0), total_level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), is_broadcast(0){}

	int seq;
	int total_level;													
	int maxhp;													
	int gongji;													
	int fangyu;												
	int mingzhong;													
	int shanbi;
	int baoji;
	int jianren;
	int is_broadcast;
};

struct EquipFulingConfig
{
	EquipFulingConfig() :fuling_level(0), equip_level_limit(0), equip_color_limit(0), wuqi_stuff_id(0), wuqi_stuff_count(0), 
		shipin_stuff_id(0), shipin_stuff_count(0),hujia_stuff_id(0), hujia_stuff_count(0), fangju_stuff_id(0), 
		fangju_stuff_count(0), coin(0), gongji_per(0), gongji(0), fangyu_per(0), fangyu(0), is_broadcast(0)
	{
	}

	int fuling_level;
	int equip_level_limit;
	int equip_color_limit;
	int wuqi_stuff_id;
	int wuqi_stuff_count;
	int shipin_stuff_id;
	int shipin_stuff_count;
	int hujia_stuff_id;
	int hujia_stuff_count;
	int fangju_stuff_id;
	int fangju_stuff_count;
	int coin;	

	int gongji_per;											
	int gongji;												
	int fangyu_per;											
	int fangyu;

	short is_broadcast;
};

struct EquipFumoConfig
{
	EquipFumoConfig() : id(0), equip_sub_type(0), time(0), gongji(0), max_hp(0), fangyu(0), mingzhong(0), shanbi(0) {}
	
	int id;
	int equip_sub_type;
	int time;
	int gongji;
	int max_hp;
	int fangyu;
	int mingzhong;
	int shanbi;
};

const static int EQUIP_CROSS_EQUIP_CONFIG_MAX_COUNT = 30;

struct EquipCrossEquipConfig
{
	EquipCrossEquipConfig() : item_id(0), gongji(0), fangyu(0), maxhp(0), mingzhong(0), shanbi(0), fujiashanghai(0), dikangshanghai(0) {}

	ItemID item_id;

	int gongji;													
	int fangyu;													
	int maxhp;													
	int mingzhong;												
	int shanbi;													
	int fujiashanghai;													
	int dikangshanghai;		
};

//////仙品配置////////////////////////////////////////////////////
struct EquipXianPinCountConfig
{
	EquipXianPinCountConfig(): xianpin_count(0), hight_quality_count(0){}

	short xianpin_count;
	short hight_quality_count;
};

struct EquipXianPinConfig
{
	EquipXianPinConfig() : xianpin_type(0), big_type(0), add_value(0), weight(0), shuxing_type(0), equip_color(0), hight_quality_color(0) {}

	int xianpin_type;
	int big_type;
	int add_value;
	int weight;
	int shuxing_type;
	int equip_color;
	int hight_quality_color;
};

struct EquipXianPinFixConfig
{
	EquipXianPinFixConfig() : get_way(0), equip_id(0), param_1(0) 
	{
		memset(xianpin_type_list, 0, sizeof(xianpin_type_list));
	}

	int get_way;
	ItemID equip_id;
	int param_1;
	short xianpin_type_list[ItemNamespace::MAX_XIANPIN_NUM];
};

struct EquipXianPinDropConfig
{
	static const int DROP_XIANPIN_MAX_COUNT = 3;

	EquipXianPinDropConfig() : equip_id(0)
	{
		memset(drop_rate_list, 0, sizeof(drop_rate_list));
		memset(drop_xianpin_type_list, 0, sizeof(drop_xianpin_type_list));
		//memset(rare_boss_drop_rate_list, 0, sizeof(rare_boss_drop_rate_list));
		//memset(rare_boss_xianpin_type_list, 0, sizeof(rare_boss_xianpin_type_list));
	}

	ItemID equip_id;
	//int drop_rate_list[DROP_XIANPIN_MAX_COUNT];
	//int drop_xianpin_type_list[DROP_XIANPIN_MAX_COUNT];
	//int rare_boss_drop_rate_list[DROP_XIANPIN_MAX_COUNT];
	//int rare_boss_xianpin_type_list[DROP_XIANPIN_MAX_COUNT];

	int drop_rate_list[MonsterInitParam::BOSS_TYPE_MAX][DROP_XIANPIN_MAX_COUNT];
	int drop_xianpin_type_list[MonsterInitParam::BOSS_TYPE_MAX][DROP_XIANPIN_MAX_COUNT];
};

enum TAOZHUANG_TYPE
{
	BAOSHI_TAOZHUANG = 0,
	STREGNGTHEN_TAOZHUANG =1,
	UPSTAR_TAOZHUANG =2
};

//////装备专属技能////////////////////////////////////////////////////
struct EquipSkillConfig
{
	EquipSkillConfig() : item_id(0), skill_id(0), skill_level(0) {}

	int item_id;
	int skill_id;
	int skill_level;
};

//////装备成长属性////////////////////////////////////////////////////
struct EquipGrowUpConfig
{
	EquipGrowUpConfig() : equip_index(0), add_maxhp(0), add_gongji(0), add_fangyu(0), add_mingzhong(0), add_shanbi(0), add_baoji(0), add_jianren(0)
	{
	}

	int equip_index;
	int add_maxhp;
	int add_gongji;
	int add_fangyu;
	int add_mingzhong;
	int add_shanbi;
	int add_baoji;
	int add_jianren;
};

enum STONE_LIMIT_TYPE
{
	STONE_LIMIT_TYPE_NULL = 0,			// 无限制
	STONE_LIMIT_TYPE_PATA,				// 勇者之塔层数
	STONE_LIMIT_TYPE_VIP,			    // vip等级
	STONE_LIMIT_TYPE_LEVEL,				// 人物等级限制
	STONE_LIMIT_TYPE_MAX		  	
};

struct StoneGridOpenLimit
{
	StoneGridOpenLimit() : stone_index(-1), limit(0), param1(0){}

	int stone_index;
	int limit;
	int param1;
};

// 装备合成
struct EquipmentCompoundCfg
{
	EquipmentCompoundCfg(): item_id(0), xianpin_count(0), gain_item(0), compound_xianpin(0), is_notice(0)
	{}

	ItemID item_id;
	short xianpin_count;
	ItemConfigData stuff_item;
	ItemID gain_item;
	int compound_xianpin;
	short is_notice;
	ItemConfigData discard_return[MAX_ATTACHMENT_ITEM_NUM];
};

// 永恒装备
struct EquipEternityCfg
{
	EquipEternityCfg() : equip_index(0), eternity_level(0), show_level(0), stuff_id(0), stuff_count(0), stuff_2_id(0), stuff_2_num(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), is_broadcast(false) {}

	int equip_index;
	int eternity_level;
	int show_level;
	ItemID stuff_id;
	short stuff_count;
	ItemID stuff_2_id;
	short stuff_2_num;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	bool is_broadcast;
};

// 永恒套装
struct EquipEternitySuitCfg
{
	EquipEternitySuitCfg() : suit_level(0), show_level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), hxyj(0), hxyj_hurt_per(0), per_attr(0), is_broadcast(false) {}

	int suit_level;
	int show_level;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int hxyj;						// 会心一击
	int hxyj_hurt_per;				// 会心一击伤害率
	int per_attr;
	bool is_broadcast;
};

// 彩装合成
static const int COLOR_EQUIPMENET_COMPOSE_CFG_NUM_MAX = 100;								// 彩装合成配置最大数

struct ColorEquipmentComposeCfg
{
	ColorEquipmentComposeCfg() : compose_equipmenet_id(0), need_coin(0), stuff_count(0)
	{
		memset(stuff_id_list, 0, sizeof(stuff_id_list));
		memset(stuff_num_list, 0, sizeof(stuff_num_list));
	}

	int compose_equipmenet_id;			// 合成装备id
	int need_coin;
	int stuff_count;
	int stuff_id_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
	int stuff_num_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
};

// 炼魂
struct EquipmentLianhunCfg
{
	EquipmentLianhunCfg() : equip_index(0), lianhun_level(0), need_equipment_order(0), stuff_id(0), stuff_count(0), stuff_2_id(0), stuff_2_num(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), is_broadcast(false) {}

	int equip_index;
	int lianhun_level;
	int need_equipment_order;
	ItemID stuff_id;
	short stuff_count;
	ItemID stuff_2_id;
	short stuff_2_num;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	bool is_broadcast;
};

// 炼魂套装
struct EquipmentLianhunSuitCfg
{
	EquipmentLianhunSuitCfg() : suit_level(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), hxyj(0), hxyj_hurt_per(0), per_attr(0), skill_trigger_rate(0), 
		skill_cd (0), effect_type(0), is_broadcast(false) {}

	int suit_level;
	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int hxyj;						// 会心一击
	int hxyj_hurt_per;				// 会心一击伤害率
	int per_attr;
	int skill_trigger_rate;			// 技能触发几率
	int skill_cd;					// 技能cd
	int effect_type;				// 技能特效
	bool is_broadcast;
};

struct RedColorEquipComposeCfg
{
	RedColorEquipComposeCfg() : prof(0), order(0)
	{
		memset(equipment_list, 0, sizeof(equipment_list));
	}

	short prof;
	short order;
	
	ItemID equipment_list[Equipment::E_INDEX_MAX];
};

//////////////////////////////////////////////////////////////////////////
class EquipConfig
{
public:
	static const int MAX_EQUIPMENT_SHEN_LEVEL = 100;										// 装备神铸最大等级
	static const int TOTAL_SHEN_OP_CFG_MAX_COUNT = 50;										// 全身神铸配置最大数量
	static const int MAX_STAR_LEVEL = 1000;													// 装备星星最大等级
	static const int TOTAL_STAR_CFG_MAX_COUNT = 60;											// 全身星星配置最大数量
	static const int MAX_STRENGTH_LEVEL = 60;												// 最大强化等级
	static const int TOTAL_STRENGTH_LEVEL_CFG_MAX_COUNT = 50;								// 全身强化等级配置最大数量
	static const int TOTAL_STONE_LEVEL_CFG_MAX_COUNT = 64;									// 全身宝石等级配置最大数量
	static const int MAX_XIANPING_CFG_NUM = 512;											// 仙类最大数
	static const int MAX_FULIN_MAX_LEVEL = 10;
	static const int MAX_STONE_LEVEL = 10;
	static const int MAX_ETERNITY_LEVEL = 100;												// 最大永恒等级
	static const int ETERNITY_SUIT_COUNT = 10;												// 永恒套装数量

	static const int MAX_LIANHUN_LEVEL = 100;												// 最大炼魂等级
	static const int LIANHUN_ACTIVE_NEED_COUNT = 10;										// 炼魂套装激活所需装备数

	static int inherit_need_coin;	//传承需要铜币
	static int inherit_need_gold;	//传承需要元宝

	EquipConfig();
	~EquipConfig();

	bool Init(const std::string &configname, std::string *err);

	const EquipOtherCfg & GetOtherCfg() const { return m_other_cfg; }

	// 强化相关
	const StrengthBaseConfig * GetStrengthBaseCfg(int equip_type, short strength_level) const;
	const int GetStrengthMaxValue(int equip_type, short jieshu) const;	// 当前阶数能达到的最大强度
	const StrengthTotalLvlAddConfig * GetStrengthTotallvlAddCfg(short strength_level) const;
	
	// 提升星星相关
	const UpStarConfig * GetUpStarCfg(int equip_type, int star_level) const;
	const UpStarTotalConfig * GetUpStarTotalCfg(int star_level, bool is_system_msg) const;
	
	// 传承相关
	const InheritConfig * GetInheritCfg() const {return &m_inherit_cfg; };

	// 提升品质相关
	//const UpQualityConfig * GetUpQualityCfg(int equip_type, int quality) const;

	// 神铸相关
	const ShenOPConfig * GetShenOPCfg(int equip_type, int shen_level) const;
	const ShenOPTotalConfig * GetShenOPTotalCfg(int shen_level, bool is_system_msg = false) const;

	// 升级相关
	const UpLevelConfig * GetUpLevelCfg(ItemID old_equip_id) const;

	// 宝石相关
	const StoneCfg * GetStoneCfg(int item_id) const;
	const StoneExAdd * GetStoneExAdd(int stone_level) const;
	const StoneGridOpenLimit * GetStoneOpenLimit(int index) const;

	// 装备附灵
	const EquipFulingConfig *GetFulingCfg(int fuling_level) const;

	// 跨服装备
	const EquipCrossEquipConfig * GetCrossEquipCfg(ItemID item_id) const;
	
	// 获得仙品配置
	const EquipXianPinCountConfig * GetXianPinCountCfg(int color) const;
	const EquipXianPinConfig * GetXianPinEquipCfg(int xianpin_type) const;
	const bool GetFixedXianPinType(ItemGridData *item_grid_data, int get_way, int param_1) const;

	const EquipXianPinDropConfig * GetXianPinDropCfg(int equip_id) const;
	const bool GetDropXianPinType(ItemGridData *item_grid_data, int monster_id) const;

	int GetXianPinOrderAddPer(int xianpin_type, int order) const;

	// 附魔配置
	const EquipFumoConfig *GetFumoEquipCfg(int id) const;

	// 为装备获得随机仙品属性
	const bool GetRandomXianpin(ItemGridData *item_grid_data, int getway = 0, int getway_param1 = 0, int getway_param2 = 0) const;
	const bool GetLucky(ItemGridData *item_grid_data) const;

	// 获取装备技能
	const EquipSkillConfig * GetSkillCfg(ItemID item_id) const;

	// 获取装备成长
	const EquipGrowUpConfig * GetEquipGrowUpConfig(int equip_type) const;
	
	// 装备合成
	const EquipmentCompoundCfg * GetEquipCompoundConfig(ItemID item_id, short xianpin_count) const;

	const EquipEternityCfg * GetEquipEternityCfg(int equip_index, int eternity_level) const;
	const EquipEternitySuitCfg * GetEquipEternitySuitCfg(int eternity_suit_level) const;

	// 粉装合成
	const ColorEquipmentComposeCfg * GetColorEquipmentComposeCfg(int compose_equipment_id) const;

	// 炼魂
	const EquipmentLianhunCfg * GetEquipmentLianhunCfg(int equip_index, int lianhun_level) const;
	const EquipmentLianhunSuitCfg * GetEquipmentLianhunSuitCfg(int lianhun_suit_level) const;

	// 红装合成
	const RedColorEquipComposeCfg * GetRedColorEquipmentComposeCfg(int prof, int order) const;

private:
	union ParamToLongLong
	{
		struct
		{
			short m_param1;
			short m_param2;										
			short m_param3;									
			short m_param4;										
		};

		long long val;
	};
	long long ConvertParamToLongLong(short param1 = 0, short param2 = 0, short param3 = 0, short param4 = 0) const;

	int InitOtherCfg(TiXmlElement *RootElement);
	EquipOtherCfg m_other_cfg;

	// 强化相关
	int InitStrengthBaseCfg(TiXmlElement *RootElement);
	int InitStrengthTotallvlCfg(TiXmlElement *RootElement);
	StrengthBaseConfig m_strength_base_cfg_list[Equipment::E_INDEX_MAX][MAX_STRENGTH_LEVEL + 1];

	int m_strength_totallvl_cfg_count;
	StrengthTotalLvlAddConfig m_strength_totallvl_cfg_list[TOTAL_STRENGTH_LEVEL_CFG_MAX_COUNT];
	
	//升星相关
	int InitUpStarCfg(TiXmlElement *RootElement);
	int InitUpStarTotalCfg(TiXmlElement *RootElement);
	UpStarConfig m_up_star_list[Equipment::E_INDEX_MAX][MAX_STAR_LEVEL + 1];

	int m_up_star_total_cfg_count;
	UpStarTotalConfig m_up_star_total_cfg_list[TOTAL_STAR_CFG_MAX_COUNT];

	// 传承相关
	InheritConfig m_inherit_cfg;

	// 品质相关
	//int InitUpQualityCfg(TiXmlElement *RootElement);
	//std::map<int, UpQualityConfig> m_up_quality_map;
	//UpQualityConfig m_up_quality_list[Equipment::EQUIPMENT_TYPE_COUNT][ItemBase::I_QUALITY_MAX];

	// 神铸相关
	int InitShenOpCfg(TiXmlElement *RootElement);
	int InitShenOpTotalCfg(TiXmlElement *RootElement);
	std::map<int, ShenOPConfig> m_shen_op_map;
	ShenOPConfig m_shen_op_list[Equipment::E_INDEX_MAX][MAX_EQUIPMENT_SHEN_LEVEL + 1];

	int m_shen_op_total_cfg_count;
	ShenOPTotalConfig m_shen_op_total_cfg_list[TOTAL_SHEN_OP_CFG_MAX_COUNT];

	// 升级相关
	int InitUpLevelCfg(TiXmlElement *RootElement);
	std::map<ItemID, UpLevelConfig> m_uplevel_map;

	// 传承相关
	int InitInheritCfg(TiXmlElement *RootElement);

	// 宝石相关
	int InitStoneBaseCfg(TiXmlElement *RootElement);
	int InitStoneExAddCfg(TiXmlElement *RootElement);
	std::map<int, StoneCfg> m_stone_map;

	int m_stone_totallvl_cfg_count;
	StoneExAdd m_stone_ex_add_list[TOTAL_STONE_LEVEL_CFG_MAX_COUNT];

	// 宝石格子开放限制
	int InitStoneGridOpenLimit(TiXmlElement *RootElement);
	std::vector<StoneGridOpenLimit> m_stone_grid_open_limit_vct;

	// 附灵相关
	int InitFulingCfg(TiXmlElement *RootElement);
	EquipFulingConfig m_fuling_list[MAX_FULIN_MAX_LEVEL + 1];

	// 附魔相关
	int InitFumoCfg(TiXmlElement *RootElement);
	std::map<int, EquipFumoConfig> m_fumo_map;

	// 跨服装备	
	typedef std::map<ItemID, EquipCrossEquipConfig> CrossEquipMap;
	typedef std::map<ItemID, EquipCrossEquipConfig>::const_iterator CrossEquipMapIt;

	int InitCrossEquip(TiXmlElement *RootElement);
	CrossEquipMap m_cross_equip_map;

	// 仙品属性相关
	int InitXianPinCfg(TiXmlElement *RootElement);
	int InitXianPinCountCfg(TiXmlElement *RootElement);
	int InitXianPinOrderAddCfg(TiXmlElement *RootElement);

	EquipXianPinCountConfig m_xianpin_count_cfg[ItemBase::I_COLOR_MAX];
	EquipXianPinConfig m_xianpin_cfg_list[MAX_XIANPING_CFG_NUM];
	int m_xianpin_cfg_total_num;
	int m_gongji_xianpin_total_weight[ItemBase::I_COLOR_MAX];
	int m_fangyu_xianpin_taotal_weight[ItemBase::I_COLOR_MAX];
	int m_xianpin_order_add_cfg_list[MAX_XIANPING_CFG_NUM][ItemPool::MAX_EQUIPMENT_ORDER];

	// 固定仙品
	int InitXianPinFixCfg(TiXmlElement *RootElement);
	typedef std::map<long long, EquipXianPinFixConfig> EquipXianPinFixConfigMap;
	typedef std::map<long long, EquipXianPinFixConfig>::const_iterator EquipXianPinFixConfigMapIt;
	EquipXianPinFixConfigMap m_xianpin_fix_cfg_map;

	// 掉落仙品配置
	int InitXianPinDropCfg(TiXmlElement *RootElement);
	typedef std::map<int, EquipXianPinDropConfig> EquipXianPinDropConfigMap;
	typedef std::map<int, EquipXianPinDropConfig>::const_iterator EquipXianPinDropConfigMapIt;
	EquipXianPinDropConfigMap m_xianpin_drop_cfg_map;

	// 武器专属技能
	int InitEquipSkillCfg(TiXmlElement *RootElement);
	std::map<ItemID, EquipSkillConfig> m_equip_skill_map;

	// 装备成长属性
	int InitEquipGrowUpConfig(TiXmlElement *RootElement);
	EquipGrowUpConfig m_equip_grow_up_list[Equipment::EQUIPMENT_TYPE_COUNT];
	
	// 装备合成
	int InitEquipmentCompoundCfg(TiXmlElement *RootElement);
	std::map<int, EquipmentCompoundCfg> m_equipment_compound_cfg;

	int InitEternityCfg(TiXmlElement *RootElement);
	int InitEternitySuitCfg(TiXmlElement *RootElement);
	EquipEternityCfg m_eternity_cfg_list[Equipment::E_INDEX_MAX][MAX_ETERNITY_LEVEL + 1];
	EquipEternitySuitCfg m_eternity_suit_cfg_list[MAX_ETERNITY_LEVEL + 1];

	// 粉装合成
	int InitColorEquipmentComposeCfg(TiXmlElement *RootElement);
	int m_color_equipment_compose_cfg_count;
	ColorEquipmentComposeCfg m_color_equipment_compose_cfg_list[COLOR_EQUIPMENET_COMPOSE_CFG_NUM_MAX];

	// 炼魂
	int InitEquipmentLianhunCfg(TiXmlElement *RootElement);
	int InitEquipmentLianhunSuitCfg(TiXmlElement *RootElement);

	EquipmentLianhunCfg m_lianhun_cfg_list[Equipment::E_INDEX_MAX][MAX_LIANHUN_LEVEL + 1];	
	EquipmentLianhunSuitCfg m_lianhun_suit_cfg_list[MAX_LIANHUN_LEVEL];

	int InitRedColorEquipComposeCfg(TiXmlElement *RootElement);

	RedColorEquipComposeCfg m_red_color_equip_compose_cfg_list[PROF_TYPE_PROF_NO_LIMIT][ItemPool::MAX_EQUIPMENT_ORDER];
};

#endif
