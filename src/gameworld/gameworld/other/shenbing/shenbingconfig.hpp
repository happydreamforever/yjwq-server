#ifndef __SHENBING_CONFIG_HPP__
#define __SHENBING_CONFIG_HPP__

#include <string>
#include "servercommon/struct/shenbingparam.hpp"
#include "servercommon/configbase.h"

class TiXmlElement;

struct ShenBingLevelCfg
{
	ShenBingLevelCfg() : level(0), uplevel_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0),
		per_jingzhun(0), is_broadcast(0) {}

	int level;
	int uplevel_exp;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
	int per_jingzhun;
	bool is_broadcast;
};

struct ShenBingSkillCfg
{
	ShenBingSkillCfg() : skill_idx(0), skill_level(0), shenbing_level(0), param_a(0), param_b(0), param_c(0),param_d(0) {}

	int skill_idx;
	int skill_level;
	int shenbing_level;
	int param_a;
	int param_b;
	int param_c;
	int param_d;
};

struct ShenBingUpLevelStuffCfg
{
	ShenBingUpLevelStuffCfg(): up_level_item_index(0), up_level_item_id(0), level_exp(0), baoji_per(0), baoji_mul(0){}

	short up_level_item_index;
	ItemID up_level_item_id;
	int level_exp;
	int baoji_per;
	int baoji_mul;
};

class ShenBingConfig : public ConfigBase
{
public:
	static const int MAX_SHENBING_LEVEL = 1000;
	static const int MAX_SHENBING_SKILL_COUNT = 4;
	static const int MAX_SHENBING_SKILL_LEVEL = 1;
	static const int MAX_UP_LEVEL_ITEM_COUNT = 3;

	ShenBingConfig();
	~ShenBingConfig();

	bool Init(std::string path, std::string *err);

	const ShenBingLevelCfg * GetShenBingLevelCfg(int level);
	const ShenBingSkillCfg * GetShenBingSkillCfg(int skill_idx, int skill_level);
	const ShenBingUpLevelStuffCfg * GetUpLevelStuffCfg(int stuff_index);

private:
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitSkillCfg(TiXmlElement *RootElement);
	int InitUpLevelStuffCfg(TiXmlElement *RootElement);

	ShenBingLevelCfg m_level_cfg_list[MAX_SHENBING_LEVEL + 1];
	ShenBingSkillCfg m_skill_cfg_list[MAX_SHENBING_SKILL_COUNT][MAX_SHENBING_SKILL_LEVEL + 1];

	ShenBingUpLevelStuffCfg m_uplevel_item_list[MAX_UP_LEVEL_ITEM_COUNT];
};

#endif // __SHENBING_CONFIG_HPP__
