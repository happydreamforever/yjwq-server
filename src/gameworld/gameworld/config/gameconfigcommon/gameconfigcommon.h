/************************************************************************
 *																		* 
 * 说明：一些通用的配置结构和方法											*
 *																		*
 ************************************************************************/
#pragma once 

#ifndef __GAME_CONFIG_COMMON_H__
#define __GAME_CONFIG_COMMON_H__

#include "common/typetransform.h"
#include "gamedef.h"
#include "servercommon/configcommon.h"
#include "servercommon/serverdef.h"
#include "servercommon/servercommon.h"
#include "servercommon/struct/itemlistparam.h"
#include "skill/skillpool.hpp"
#include "item/itempool.h"

class Character;
class CharIntAttrs;
struct AttributesConfig;

extern bool check_res_mode;		// 是否是检查模式
extern bool is_check_res_succ;	// 资源检查是否成功

//-------------------------------------------------------------------------------------------

// 常量

static constexpr int DRAW_ITEM_MAX_COUNT = 100;					// 抽奖项目最大数量
static constexpr int LEVEL_DUAN_MAX_COUNT = 10;					// 等级段最大数量

//-------------------------------------------------------------------------------------------

// 宏

// 把读配置的错误信息打印到标准输出
#define CFG_ERROR_LOG(...)										\
do																\
{																\
	printf("[CONFIG READ ERROR] in function[%s],"				\
	" excel book[%s] ",											\
	__FUNCTION__,												\
	root_element->Value());										\
	printf(__VA_ARGS__);										\
	printf("\n");												\
} while(0)

// 基础类型转换成std::string
#define ToString(X) std::to_string(X)

// 用于简化读取配置表代码
#define INIT_CFG_START()						\
	char errinfo[1024] = {0};					\
	int iRet = 0;								\
	TiXmlDocument document;						\
	if (configname == "" || !document.LoadFile(configname))	\
	{											\
		sprintf(errinfo,"%s: Load %s Error,\n %s.", configname.c_str(), configname.c_str(), document.ErrorDesc());	\
		*err = errinfo;							\
		return false;							\
	}											\
	TiXmlElement *RootElement = document.RootElement();		\
	if (NULL == RootElement)					\
	{											\
		*err = configname + ": xml root node error.";		\
		return false;							\
	}

#define INIT_CFG_LIST(element_val, init_func)	\
do \
{												\
	TiXmlElement *root_element = RootElement->FirstChildElement(#element_val);	\
	if (NULL == root_element)					\
	{											\
		*err = configname + ": no ["#element_val"]";		\
		return false;							\
	}											\
	iRet = this->init_func(root_element);		\
	if (iRet)									\
	{											\
		sprintf(errinfo,"%s: "#init_func" failed %d", configname.c_str(), iRet);	\
		*err = errinfo;							\
		return false;							\
	}											\
} while(0)

//-------------------------------------------------------------------------------------------

// 函数

// 按分隔符分解内容，存到result里，返回分解的个数
template<class T>
inline int ParseParam(const char *src, std::vector<T> &result, const char *delim)
{
	static char temp[1024 * 8] = {};

	STRNCPY(temp, src, sizeof(temp));
	result.clear();

	char *token = strtok(temp, delim);

	while (NULL != token)
	{
		static T v;
		StringToBaseType(token, v);
		result.push_back(v);
		token = strtok(NULL, delim);
	}

	return (int)result.size();
}

// 读item
inline bool ReadItemConfig(TiXmlElement *data_element, const char *item_str, ItemConfigData &item)
{
	TiXmlElement *item_element = data_element->FirstChildElement(item_str);
	if (NULL == item_element)
	{
		return false;
	}
	if (!item.ReadConfig(item_element))
	{
		return false;
	}
	return true;
}


// 读itemlist
inline bool ReadItemListConfig(TiXmlElement *data_element, const char *item_str, std::vector<ItemConfigData> &item_list)
{
	std::string list_str = std::string(item_str) + "_list";

	TiXmlElement *reward_item_list_ele = data_element->FirstChildElement(list_str.c_str());
	if (NULL == reward_item_list_ele)
	{
		return false;
	}
	item_list.reserve(8);
	TiXmlElement *reward_item_ele = reward_item_list_ele->FirstChildElement(item_str);
	while (NULL != reward_item_ele)
	{
		ItemConfigData item_config;
		if (!item_config.ReadConfig(reward_item_ele))
		{
			return false;
		}
		item_list.push_back(item_config);

		reward_item_ele = reward_item_ele->NextSiblingElement();
	}

	return true;
}

// 读ItemID
inline bool ReadItemID(TiXmlElement *data_element, const char *name, ItemID &item_id)
{
	return GetSubNodeValue(data_element, name, item_id) && ITEMPOOL->GetItem(item_id);
}

// 读场景
extern bool ReadSceneID(TiXmlElement *data_element, const char *name, int &scene_id);

// 读MonsterID
extern bool ReadMonsterID(TiXmlElement *data_element, const char *name, UInt16 &monster_id);
extern bool ReadMonsterID(TiXmlElement *data_element, const char *name, UInt16 &monster_id);

// 读TaskID
extern bool ReadTaskID(TiXmlElement *data_element, const char *name, TaskID &task_id);
extern bool ReadTaskID(TiXmlElement *data_element, const char *name, TaskID &task_id);

// 读正整数
inline bool ReadPositiveInt(TiXmlElement *data_element, const char *name, int &value)
{
	return GetSubNodeValue(data_element, name, value) && value > 0;
}

// 读正短整数
inline bool ReadPositiveShort(TiXmlElement *data_element, const char *name, short &value)
{
	return GetSubNodeValue(data_element, name, value) && value > 0;
}

// 读非负浮点数
inline bool ReadNonNegativeDouble(TiXmlElement *data_element, const char *name, double &value)
{
	return GetSubNodeValue(data_element, name, value) && value >= 0;
}

// 读正浮点数
inline bool ReadPositiveDouble(TiXmlElement *data_element, const char *name, double &value)
{
	return GetSubNodeValue(data_element, name, value) && value > 0;
}

// 读非负整数
inline bool ReadNonNegativeInt(TiXmlElement *data_element, const char *name, int &value)
{
	return GetSubNodeValue(data_element, name, value) && value >= 0;
}

// 读非负短整数
inline bool ReadNonNegativeShort(TiXmlElement *data_element, const char *name, short &value)
{
	return GetSubNodeValue(data_element, name, value) && value >= 0;
}

// 读HHMM
inline bool ReadHHMM(TiXmlElement *data_element, const char *name, short &hhmm)
{
	return GetSubNodeValue(data_element, name, hhmm) && hhmm >= 0 && hhmm < 2400;
}


//-------------------------------------------------------------------------------------------

// 各种配置结构体

// 简单的属性对
struct AttrPairConfig
{
	enum SPECIAL_ATTR_TYPE
	{
		SPECIAL_ATTR_TYPE_ALL_PERCENT = 10000,	// 所有属性百分比
		
		SPECIAL_ATTR_TYPE_PERCENT_TOUKUI,		// 头盔属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_YIFU,			// 衣服属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_KUZI,			// 裤子属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_XIEZI,		// 鞋子属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_HUSHOU,		// 护手属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_XIANGLIAN,	// 项链属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_WUQI,			// 武器属性万分比
		SPECIAL_ATTR_TYPE_PERCENT_YAODAI,		// 腰带属性玩比分
	};

	bool ReadConfig(TiXmlElement *data_element, const char *type, const char *value);
	void AddAttrs(CharIntAttrs &attrs, double factor = 1.0) const;			// config_attrs 加到 base_attrs
	int GetEquipPercentAttrs(int equip_index) const;						// 获取装备属性万分比，equip_index对应不上则返回0

	int attr_type = 0;
	int attr_value = 0;
};

// 基础属性
struct AttributesConfig
{
	friend AttributesConfig operator-(const AttributesConfig &lhs, const AttributesConfig &rhs);
	friend AttributesConfig operator+(const AttributesConfig &lhs, const AttributesConfig &rhs);
	bool operator!=(const AttributesConfig &rhs) const;

	AttributesConfig() { this->Reset(); }
	void Reset()
	{
		maxhp = 0;
		gongji = 0;
		fangyu = 0;
		mingzhong = 0;
		shanbi = 0;
		baoji = 0;
		jianren = 0;
		hurt_increase = 0;
		hurt_reduce = 0;
		ignore_fangyu = 0;
		ice_master = 0;
		fire_master = 0;
		thunder_master = 0;
		poison_master = 0;
		per_baoji = 0;
		per_kangbao = 0;
		per_baoji_hurt = 0;
		per_mingzhong = 0;
		per_shanbi = 0;
		per_pofang = 0;
		per_mianshang = 0;
		per_pvp_hurt_increase = 0;
		per_pvp_hurt_reduce = 0;
		per_xixue = 0;
		per_xuanyun = 0;
		constant_zengshang = 0;
		constant_mianshang = 0;
		move_speed = 0;
	}

	bool ReadConfig(TiXmlElement * data_element)
	{
		GetSubNodeValue(data_element, "maxhp", maxhp);
		GetSubNodeValue(data_element, "gongji", gongji);
		GetSubNodeValue(data_element, "fangyu", fangyu);
		GetSubNodeValue(data_element, "mingzhong", mingzhong);
		GetSubNodeValue(data_element, "shanbi", shanbi);
		GetSubNodeValue(data_element, "baoji", baoji);
		GetSubNodeValue(data_element, "jianren", jianren);
		//GetSubNodeValue(data_element, "hurt_increase", hurt_increase);
		//GetSubNodeValue(data_element, "hurt_reduce", hurt_reduce);
		//GetSubNodeValue(data_element, "ignore_fangyu", ignore_fangyu);
		//GetSubNodeValue(data_element, "ice_master", ice_master);
		//GetSubNodeValue(data_element, "fire_master", fire_master);
		//GetSubNodeValue(data_element, "thunder_master", thunder_master);
		//GetSubNodeValue(data_element, "poison_master", poison_master);
		//GetSubNodeValue(data_element, "per_baoji", per_baoji);
		//GetSubNodeValue(data_element, "per_kangbao", per_kangbao);
		//GetSubNodeValue(data_element, "per_baoji_hurt", per_baoji_hurt);
		//GetSubNodeValue(data_element, "per_mingzhong", per_mingzhong);
		//GetSubNodeValue(data_element, "per_shanbi", per_shanbi);
		//GetSubNodeValue(data_element, "per_pofang", per_pofang);
		//GetSubNodeValue(data_element, "per_mianshang", per_mianshang);
		//GetSubNodeValue(data_element, "per_pvp_hurt_increase", per_pvp_hurt_increase);
		//GetSubNodeValue(data_element, "per_pvp_hurt_reduce", per_pvp_hurt_reduce);
		//GetSubNodeValue(data_element, "per_xixue", per_xixue);
		//GetSubNodeValue(data_element, "per_xuanyun", per_xuanyun);
		//GetSubNodeValue(data_element, "constant_zengshang", constant_zengshang);
		//GetSubNodeValue(data_element, "constant_mianshang", constant_mianshang);
		//GetSubNodeValue(data_element, "move_speed", move_speed);

		return true;
	}

	void AddAttrs(CharIntAttrs &attrs, double factor = 1.0) const;			// config_attrs 加到 base_attrs
	void AddFightAttrs(CharIntAttrs &attrs, double factor = 1.0) const;		// config_attrs 加到 fight_attrs

	int maxhp;					// 最大血量
	int gongji;					// 攻击
	int fangyu;					// 防御
	int mingzhong;				// 命中
	int shanbi;					// 闪避
	int baoji;					// 暴击
	int jianren;				// 坚韧（抗暴）
	int hurt_increase;			// 伤害追加
	int hurt_reduce;			// 伤害减免
	int ignore_fangyu;			// 无视防御
	int ice_master;				// 冰精通
	int fire_master;			// 火精通
	int thunder_master;			// 雷精通
	int poison_master;			// 毒精通
	int per_baoji;				// 暴击率
	int per_kangbao;			// 抗暴率
	int per_baoji_hurt;			// 暴击伤害率
	int per_mingzhong;			// 命中率
	int per_shanbi;				// 闪避率
	int per_pofang;				// 伤害增加率
	int per_mianshang;			// 伤害减少率
	int per_pvp_hurt_increase;	// pvp伤害增加率
	int per_pvp_hurt_reduce;	// pvp伤害减少率
	int per_xixue;				// 吸血率
	int per_xuanyun;			// 眩晕率
	int constant_zengshang;		// 固定增伤
	int constant_mianshang;		// 固定免伤
	int move_speed;				// 移动速度
};

// 精通属性
struct AttributesMasterConfig
{
	AttributesMasterConfig() { this->Reset(); }

	void Reset()
	{
		ice_master = 0;
		fire_master = 0;
		thunder_master = 0;
		poison_master = 0;
	}

	int ice_master;				// 冰精通
	int fire_master;			// 火精通
	int thunder_master;			// 雷精通
	int poison_master;			// 毒精通

	bool ReadConfig(TiXmlElement * data_element)
	{
		GetSubNodeValue(data_element, "ice_master", ice_master);
		GetSubNodeValue(data_element, "fire_master", fire_master);
		GetSubNodeValue(data_element, "thunder_master", thunder_master);
		GetSubNodeValue(data_element, "poison_master", poison_master);

		if (ice_master < 0 ||
			fire_master < 0 ||
			thunder_master < 0 ||
			poison_master < 0)
		{
			return false;
		}

		return true;
	}

	// 设置基础、战斗属性
	void SetAttr(CharIntAttrs &attrs) const;
};

// 基础属性百分比加成（配置默认万分比）
struct AttributesPerConfig
{
	AttributesPerConfig() : maxhp_per(0), gongji_per(0), fangyu_per(0), mingzhong_per(0), shanbi_per(0), baoji_per(0), jianren_per (0) {}

	int maxhp_per;
	int gongji_per;
	int fangyu_per;
	int mingzhong_per;
	int shanbi_per;
	int baoji_per;
	int jianren_per;

	bool ReadConfig(TiXmlElement * data_element)
	{
		GetSubNodeValue(data_element, "per_maxhp", maxhp_per);
		GetSubNodeValue(data_element, "per_gongji", gongji_per);
		GetSubNodeValue(data_element, "per_fangyu", fangyu_per);
		GetSubNodeValue(data_element, "per_mingzhong", mingzhong_per);
		GetSubNodeValue(data_element, "per_shanbi", shanbi_per);
		GetSubNodeValue(data_element, "per_baoji", baoji_per);
		GetSubNodeValue(data_element, "per_jianren", jianren_per);

		if (maxhp_per < 0
			|| gongji_per < 0
			|| fangyu_per < 0
			|| mingzhong_per < 0
			|| shanbi_per < 0
			|| baoji_per < 0
			|| jianren_per)
		{
			return false;
		}

		return true;
	}
};

// 各种战斗属性率加成（配置默认万分比）
struct AttributesRateConfig
{
	AttributesRateConfig() : mingzhong_rate(0), shanbi_rate(0), baoji_rate(0), baoji_hurt_rate(0){}

	int mingzhong_rate;			//命中率
	int shanbi_rate;			//闪避率
	int baoji_rate;				//暴击率
	int baoji_hurt_rate;		//暴击伤害率
	//其他有需要再加

	bool ReadConfig(TiXmlElement * data_element)
	{
		GetSubNodeValue(data_element, "mingzhong_rate", mingzhong_rate);
		GetSubNodeValue(data_element, "shanbi_rate", shanbi_rate);
		GetSubNodeValue(data_element, "baoji_rate", baoji_rate);
		GetSubNodeValue(data_element, "baoji_hurt_rate", baoji_hurt_rate);

		if (mingzhong_rate < 0
			|| shanbi_rate < 0
			|| baoji_rate < 0
			|| baoji_hurt_rate < 0)
		{
			return false;
		}

		return true;
	}
};

// 坐标，例：50,50
struct PointConfig
{
	PointConfig() : pos(0, 0) {}

	static bool ParsePos(const char pos_str[], Posi &pos)
	{
		char tmp_buff[1024];
		STRNCPY(tmp_buff, pos_str, sizeof(tmp_buff));

		char *token = strtok(tmp_buff, ",");
		if (NULL == token)
		{
			return false;
		}
		if (!StringToBaseType(token, pos.x))
		{
			return false;
		}

		token = strtok(NULL, ",");
		if (NULL == token)
		{
			return false;
		}

		if (!StringToBaseType(token, pos.y))
		{
			return false;
		}

		return true;
	}

	bool ReadConfig(TiXmlElement * data_element, const char *node)
	{
		std::string tmp_str;
		if ( !GetSubNodeValue(data_element, node, tmp_str))
		{
			return false;
		}

		char buffer[1024] = {0};
		if (SNPRINTF(buffer, sizeof(buffer), "%s", tmp_str.c_str()) < 0)
		{
			return false;
		}

		if (!ParsePos(buffer, pos))
		{
			return false;
		}

		return true;
	}

	const Posi &GetPos() const { return pos; }

private:
	Posi pos;
};

// 坐标列表，例：50,50|20,20
struct PointListConfig
{
	PointListConfig() { point_list.reserve(16); }

	bool ReadConfig(TiXmlElement * data_element, const char *node)
	{
		std::string tmp_str;
		if ( !GetSubNodeValue(data_element, node, tmp_str))
		{
			return false;
		}

		char buffer[1024] = {0};
		if (SNPRINTF(buffer, sizeof(buffer), "%s", tmp_str.c_str()) < 0)
		{
			return false;
		}

		std::vector<std::string> result;
		int count = ParseParam(buffer, result, "|");

		for (int i = 0; i < count; ++i)
		{
			Posi pos;
			if ( !PointConfig::ParsePos(result[i].c_str(), pos))
			{
				return false;
			}

			point_list.push_back(pos);
		}

		return true;
	}

	int Count() const
	{
		return (int)point_list.size();
	}

	const Posi* Value(int i) const
	{
		if (i < 0 || i >= (int)point_list.size())
		{
			return NULL;
		}
		return &point_list[i];
	}

private:
	std::vector<Posi> point_list;
};

//-------------------------------------------------------------------------------------------

// 列表配置，用"|"分隔
template<class T>
class ListConfig
{
public:
	bool ReadConfig(TiXmlElement * data_element, const char *node);


	bool IsValidIndex(size_t i) const { return i >= 0 && i < value_list.size(); }
	const T& operator[](size_t i) const { return value_list[i]; }

	int Count() const { return (int)value_list.size(); }

	// 返回下标为i的元素
	const T* Value(size_t i) const
	{
		if (i < 0 || i >= value_list.size())
		{
			return nullptr;
		}
		return &value_list[i];
	}

	// 返回v的下标，没有返回-1
	int ValueIdx(T v) const
	{
		for (typename std::vector<T>::const_iterator it = value_list.begin(); it != value_list.end(); ++it)
		{
			if (v == *it) return (int)(it - value_list.begin());
		}
		return -1;
	}

	// 是否存在v
	bool HasValue(T v) const
	{
		for (typename std::vector<T>::const_iterator it = value_list.begin(); it != value_list.end(); ++it)
		{
			if (v == *it) return true;
		}
		return false;
	}

private:
	std::vector<T> value_list;
	static std::string error_desc; // 仅保留最后一次的错误描述
};

template<class T>
std::string ListConfig<T>::error_desc = "No error";

template<class T>
bool ListConfig<T>::ReadConfig(TiXmlElement * data_element, const char *node)
{
	std::string tmp_str;
	if (!GetSubNodeValue(data_element, node, tmp_str))
	{
		error_desc = "no " + std::string(node);
		return false;
	}

	ParseParam(tmp_str.c_str(), value_list, "|");

	return true;
}

//-------------------------------------------------------------------------------------------

// 祝福值暴击配置，如： 暴击值：1|5|10 暴击概率：50|30|20
struct LuckyConfig
{
	struct LuckyItem
	{
		LuckyItem(int _val, int _weight) : val(_val), weight(_weight) {}
		int val = 0;
		int weight = 0;
	};

	template<class T>
	bool ReadConfig(T *data_element, const char *lucky_vals_name, const char *lucky_rates_name)
	{
		ListConfig<int> lucky_vals_cfg;
		if (!lucky_vals_cfg.ReadConfig(data_element, lucky_vals_name)) return false;

		ListConfig<int> lucky_rates_cfg;
		if (!lucky_rates_cfg.ReadConfig(data_element, lucky_rates_name)) return false;

		if (lucky_vals_cfg.Count() != lucky_rates_cfg.Count()) return false;

		luck_item_list.reserve(lucky_vals_cfg.Count());
		for (int i = 0; i < lucky_vals_cfg.Count(); ++i)
		{
			luck_item_list.push_back(LuckyItem(*lucky_vals_cfg.Value(i), *lucky_rates_cfg.Value(i)));
		}

		return true;
	}

	// 随机一个暴击值
	int Random() const;

	// 是否合法
	bool IsValid() const
	{
		return luck_item_list.size() > 0;
	}

private:
	std::vector<LuckyItem> luck_item_list;
};

// 随机项目（可以用于抽奖）
struct RandItemConfig
{
	struct RandItem
	{
		RandItem() = default;
		RandItem(int _seq, int _weight) : seq(_seq), weight(_weight) {}

		int seq = 0;
		int weight = 0;
	};

	bool ReadConfig(TiXmlElement *data_element, const char *weight_str)
	{
		RandItem ri;
		if (!GetSubNodeValue(data_element, "seq", ri.seq) || ri.seq < 0) return false;
		if (!GetSubNodeValue(data_element, weight_str, ri.weight) || ri.weight < 0) return false;
		rand_item_list.emplace_back(ri);
		return true;
	}



	void Insert(int seq, int weight)
	{
		rand_item_list.emplace_back(seq, weight);
	}

	void Insert(const RandItem &rand_item)
	{
		rand_item_list.emplace_back(rand_item);
	}

	bool Empty() const { return rand_item_list.empty(); }
	int Size() const { return (int)rand_item_list.size(); }

	RandItem& operator[](int i) { return rand_item_list[i]; }

	// 随机到一个项目
	const RandItem * Rand() const;

	std::vector<RandItem> rand_item_list;
};

// 消耗物品
struct ConsumeItemConfig
{
	bool ReadConfig(TiXmlElement *data_element, const char *item_id_name, const char *item_num_name)
	{
		if (!ReadItemID(data_element, item_id_name, item_id)) return false;
		if (!GetSubNodeValue(data_element, item_num_name, item_num) || item_num <= 0) return false;

		return true;
	}


	bool IsValid() const
	{
		return ITEMPOOL->GetItem(item_id) && item_num > 0;
	}

	ItemID item_id = 0;
	short item_num = 0;
};

#endif