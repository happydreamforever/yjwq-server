#ifndef CARD_CONFIG_H
#define CARD_CONFIG_H

#include <string>
#include "servercommon/configcommon.h"
#include "servercommon/struct/cardparam.hpp"
#include "servercommon/configbase.h"

// 卡牌
struct CardBaseConfig
{
	CardBaseConfig() :
		card_idx(0), slot_idx(0), color(0), maxhp(0), gongji(0), fangyu(0),
		mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{
		memset(stuff_id_list, 0, sizeof(stuff_id_list));
	}

	int card_idx;
	int slot_idx;
	int color;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;

	ItemID stuff_id_list[PROF_TYPE_PROF_4 + 1];
};


// 卡牌等级
struct CardLevelConfig
{
	CardLevelConfig() : level(0), need_exp(0), maxhp(0), gongji(0), fangyu(0), mingzhong(0), shanbi(0), baoji(0), jianren(0)
	{}

	int level;
	int need_exp;

	int maxhp;
	int gongji;
	int fangyu;
	int mingzhong;
	int shanbi;
	int baoji;
	int jianren;
};

struct CardOtherConfig
{
	CardOtherConfig() : level_limit(0)
	{}

	int level_limit;
};

class CardConfig : public ConfigBase
{
public:
	CardConfig();
	~CardConfig();

	bool Init(const std::string &configname, std::string *err);

	bool GetLevelUpNeedExp(int current_level, int *p_need_level);
	const CardBaseConfig * GetOneCardBaseConfig(int card_idx, int slot_idx, int color);
	const CardLevelConfig * GetCardLevelConfigByLevel(int level);
	bool GetMaxCardIdxByLevel(int level, int *p_max_card_idx);
	bool IsActiveSlotItem(int card_idx, int slot_idx, int *p_color, int prof, ItemID item_id);
	bool CheckCanUse(int role_level);

private:
	int InitCardCfg(TiXmlElement *root_element);
	int InitCardLevelCfg(TiXmlElement *root_element);
	int InitPageCfg(TiXmlElement *root_element);
	int InitCardOtherCfg(TiXmlElement *root_element);

	CardBaseConfig	m_card_cfg_list[CARD_MAX_COUNT][SLOT_PER_CARD][CARD_COLOR_MAX];
	CardLevelConfig m_card_level_list[CARD_MAX_LEVEL];							// 0-500
	int				m_page_open_level[PAGE_MAX_COUNT];							// 章节开放等级 0-3
	CardOtherConfig m_card_other_cfg;
};

#endif  // CARD_CONFIG_H

