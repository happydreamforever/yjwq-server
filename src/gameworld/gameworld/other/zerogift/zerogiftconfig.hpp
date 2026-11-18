#ifndef __ZERO_GIFT_CONFIG_HPP__
#define __ZERO_GIFT_CONFIG_HPP__

#include "servercommon/struct/itemlistparam.h"
#include "servercommon/maildef.hpp"
#include "servercommon/struct/zerogiftparam.hpp"
#include "servercommon/configbase.h"

struct ZeroGiftPhaseCfg
{
	ZeroGiftPhaseCfg() : seq(-1), active_level(0), level_limit(0), vaild_buy_time(0), buy_gold(0), need_wait_time(0), is_bind_gold(0), reward_gold(0) {}

	short seq;
	short active_level;
	short level_limit;
	unsigned int vaild_buy_time;
	int buy_gold;
	unsigned int need_wait_time;
	short is_bind_gold;
	int reward_gold;
	ItemConfigData gift_item[MAX_ATTACHMENT_ITEM_NUM];

	static const int REWARD_DAY_COUNT = 3;
	ItemConfigData reward_item_list[REWARD_DAY_COUNT][MAX_ATTACHMENT_ITEM_NUM];
};

class ZeroGifgConfig : public ConfigBase
{
public:
	ZeroGifgConfig();
	~ZeroGifgConfig();

	bool Init(std::string path, std::string *err);

	const ZeroGiftPhaseCfg * GetPhaseCfg(int seq);
	const int GetPhaseNum(){ return m_zero_gift_pahse_max;}

private:
	int InitPhaseCfg(TiXmlElement *RootElement);

	int m_zero_gift_pahse_max;
	ZeroGiftPhaseCfg m_phase_cfg[ZERO_GIFT_PHASE_MAX];
};

#endif // __ZERO_GIFT_CONFIG_HPP__

