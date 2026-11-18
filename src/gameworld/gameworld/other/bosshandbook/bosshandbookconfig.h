#ifndef __BOSS_HANDBOOK_CONFIG_H__
#define __BOSS_HANDBOOK_CONFIG_H__

#include <string>
#include "servercommon/configcommon.h"
#include "servercommon/configbase.h"
#include "servercommon/struct/bosshandbookparam.hpp"

#define BOSS_HANDBOOK_CFG() LOGIC_CONFIG->GetBossHandBookConfig()

struct BossHandBookCardConfig
{
	int card_idx = 0;
	int card_level = 0;

	int maxhp = 0;
	int gongji = 0;
	int fangyu = 0;
	int mingzhong = 0;
	int shanbi = 0;
	int baoji = 0;
	int jianren = 0;

	ItemID stuff_id[BOSS_HANDBOOK_PART_PER_CARD] = { 0 };
	int stuff_num[BOSS_HANDBOOK_PART_PER_CARD] = { 0 };
};

class BossHandBookConfig : public ConfigBase
{
	using BossHandBookCardConfigMap = std::map<int, BossHandBookCardConfig>;

public:
	BossHandBookConfig();
	~BossHandBookConfig();

	bool Init(const std::string &configname, std::string *err);

	bool GetCardSlotNeedNum(int card_idx, int level, int part_idx, int *need_num);
	bool GetCardSlotNeedItem(int card_idx, int level, int part_idx, ItemID * need_item_id);
	BossHandBookCardConfig * GetCardCfg(int card_idx, int level);

	bool IsValidCardIndex(int card_idx);
	bool IsValidCardPart(int part_idx);
	bool IsValidLevel(int level, bool is_init = false);

	bool IsCardOpen(Role *role, int card_idx);

private:
	int InitCardCfg(TiXmlElement *root_element);
	int InitPageCfg(TiXmlElement *root_element);

	int m_max_level;
	BossHandBookCardConfigMap m_card_cfg_list[BOSS_HANDBOOK_CARD_MAX_COUNT];
	int m_open_level[BOSS_HANDBOOK_CARD_MAX_COUNT];
};

#endif  // __BOSS_HANDBOOK_CONFIG_H__

