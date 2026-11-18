#ifndef __CROSS_SHENWU_BOSS_CONFIG_HPP__
#define __CROSS_SHENWU_BOSS_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/serverdef.h"

static const int CROSS_SHENWU_BOSS_MAX_LAYER = 10;							// 神武boss最大层数
static const int CROSS_SHENWU_BOSS_COST_CFG_MAX_COUNT = 10;					// 神武boss进入消耗配置数
static const int CROSS_SHENWU_BOSS_MONTER_CFG_MAX_COUNT = 100;				// 神武boss怪物最大怪物数量

struct CrossShenwuBossOtherCfg
{
	CrossShenwuBossOtherCfg() : is_open(false), free_weary_val_limit(0), open_time(0), close_time(0), delay_kickout_interval(0){}

	bool is_open;															// 是否开放本功能-总开关
	int free_weary_val_limit;												// 免费疲劳值上限
	int open_time;															// 开放时间点
	int close_time;															// 结算时间点
	int delay_kickout_interval;												// 结束之后延X秒后时踢出(0表示不踢出)
};

struct CrossShenwuBossLayerConfig
{
	CrossShenwuBossLayerConfig() : scene_id(0), enter_pos(0, 0) {}

	int scene_id;
	Posi enter_pos;
};

struct CrossShenwuBuyCostConfig
{
	CrossShenwuBuyCostConfig() : weary_val(0), is_bind_gold(0), cost_num(0) {}

	int weary_val;
	int is_bind_gold;
	int cost_num;
};

struct CrossShenwuMonsterConfig
{
	CrossShenwuMonsterConfig() : monster_id(0), scene_id(0), pos(0, 0) {}

	int monster_id;
	int scene_id;
	Posi pos;
};


class CrossShenwuBossConfig
{
public:
	CrossShenwuBossConfig();
	~CrossShenwuBossConfig();

	static CrossShenwuBossConfig & Instance();
	bool Init(const std::string &path, std::string *err);

	const CrossShenwuBossOtherCfg & GetOtherCfg() { return m_other_cfg; }

	int GetSceneIdList(int scene_id_list[CROSS_SHENWU_BOSS_MAX_LAYER]);
	const CrossShenwuBossLayerConfig * GetLayerCfg(int scene_id);
	const CrossShenwuBuyCostConfig * GetBuyCostCfg(int weary_val);
	const CrossShenwuMonsterConfig * GetMonsterCfg(int monster_id);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitLayerCfg(TiXmlElement *RootElement);
	int InitBuyCostCfg(TiXmlElement *RootElement);
	int InitMonsterCfg(TiXmlElement *RootElement);

	CrossShenwuBossOtherCfg m_other_cfg;

	int m_layer_cfg_count;
	CrossShenwuBossLayerConfig m_layer_cfg_list[CROSS_SHENWU_BOSS_MAX_LAYER];

	int m_cost_cfg_count;
	CrossShenwuBuyCostConfig m_cost_cfg_list[CROSS_SHENWU_BOSS_COST_CFG_MAX_COUNT];

	int m_monster_cfg_count;
	CrossShenwuMonsterConfig m_monster_cfg_list[CROSS_SHENWU_BOSS_MONTER_CFG_MAX_COUNT];
};

#endif // __CROSS_SHENWU_BOSS_CONFIG_HPP__

