#ifndef __XUNZHANG_CONFIG_HPP__
#define __XUNZHANG_CONFIG_HPP__

#include <string>
#include "servercommon/struct/xunzhangparam.hpp"
#include "servercommon/configbase.h"
#include "obj/character/attribute.hpp"

class TiXmlElement;

static const int MAX_XUNZHANG_SUIT_CFG_COUNT = 10;

struct XunZhangLevelCfg
{
	XunZhangLevelCfg() : xunzhang_id(0), level_limit(0), uplevel_stuff_id(0), uplevel_stuff_num(0),
		maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0), 
		per_jingzhun(0), per_baoji(0), per_pofang(0), per_mianshang(0), per_boss_hurt(0), per_monster_exp(0), per_monster_hurt(0) {}

	void CalcAllAttr(int level)
	{
		maxhp *= level;
		gongji *= level;
		fangyu *= level;
		mingzhong *= level;
		shanbi *= level;
		baoji *= level;
		jianren *= level;
		per_jingzhun *= level;
		per_baoji *= level;
		per_pofang *= level;
		per_mianshang *= level;

		per_boss_hurt *= CalaOneSpecialParam(level);
		per_monster_exp *= CalaOneSpecialParam(level);
		per_monster_hurt *= CalaOneSpecialParam(level);
	}

	int CalaOneSpecialParam(int level)
	{
		//该属性每10级提升一次
		return level / 10;
	}

	int ReCalcStuffNum(int level) const
	{
		float temp = 0.3f + level * 0.05f;
		temp = temp < 1.0f ? temp : 1.0f;
		temp *= uplevel_stuff_num;
		int result = static_cast<int>(temp);
		if (temp - static_cast<int>(temp) > 0.01f)
		{
			++result;
		}
		return result;
	}

	int xunzhang_id;
	int level_limit;
	ItemID uplevel_stuff_id;
	short uplevel_stuff_num;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int per_jingzhun;
	int per_baoji;
	int per_pofang;
	int per_mianshang;

	int per_boss_hurt;
	int per_monster_exp;
	int per_monster_hurt;
};

struct XunZhangSuitCfg
{
	XunZhangSuitCfg() : total_level(0), mount_attr_add(0), wing_attr_add(0), halo_attr_add(0), magic_bow_attr_add(0), magic_wing_attr_add(0), footprint_attr_add(0){}

	int total_level;
	int mount_attr_add;
	int wing_attr_add;
	int halo_attr_add;
	int magic_bow_attr_add;
	int magic_wing_attr_add;
	int footprint_attr_add;
};

class XunZhangConfig : public ConfigBase
{
public:
	XunZhangConfig();
	~XunZhangConfig();

	bool Init(std::string path, std::string *err);

	const XunZhangLevelCfg * GetXunZhangLevelCfg(int xunzhang_id, int level);
	XunZhangSuitCfg * GetXunZhangSuitCfg(int total_level);

private:
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitSuitCfg(TiXmlElement *RootElement);

	XunZhangLevelCfg m_level_cfg_list[MAX_XUNZHANG_COUNT];

	int m_suit_cfg_count;
	XunZhangSuitCfg m_suit_cfg_list[MAX_XUNZHANG_SUIT_CFG_COUNT];

	XunZhangLevelCfg m_level_cfg_cache;
};

#endif // __XUNZHANG_CONFIG_HPP__
