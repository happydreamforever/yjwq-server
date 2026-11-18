#ifndef __CROSS_TIANJIANG_BOSS_CONFIG_HPP__
#define __CROSS_TIANJIANG_BOSS_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/serverdef.h"

#include <vector>

static const int CROSS_TIANJIANG_BOSS_MAX_LAYER = 10;						// 天将boss最大层数
static const int CROSS_TIANJIANG_BOSS_COST_CFG_MAX_COUNT = 10;				// 天将boss进入消耗配置数
static const int CROSS_TIANJIANG_BOSS_MONSTER_CFG_MAX_COUNT = 100;			// 天将boss怪物数量

struct CrossTianjiangBossOtherCfg
{
	CrossTianjiangBossOtherCfg() : is_open(false), free_enter_count(0), delay_kickout_times(0) {}

	bool is_open;															// 是否开放本功能-总开关
	int free_enter_count;													// 免费次数	--废弃，使用vip权限表控制
	int delay_kickout_times;
};

struct CrossTianjiangBossLayerConfig
{
	CrossTianjiangBossLayerConfig() : scene_id(0), enter_pos(0, 0), angry_val_limit(0), add_angry_val_per_min(0) {}

	int scene_id;
	Posi enter_pos;
	int angry_val_limit;			// 愤怒值限制
	int add_angry_val_per_min;		// 每分钟增加愤怒值
};

struct CrossTianjiangBossEnterCostConfig
{
	CrossTianjiangBossEnterCostConfig() : enter_times(0), is_bind_gold(0), cost_num(0) {}

	int enter_times;
	int is_bind_gold;
	int cost_num;
};

struct CrossTianjiangMonsterConfig
{
	CrossTianjiangMonsterConfig() : monster_id(0), scene_id(0), pos(0, 0), add_angry_val(0) {}

	int monster_id;
	int scene_id;
	Posi pos;
	int add_angry_val;
};

class CrossTianjiangBossConfig
{
public:
	CrossTianjiangBossConfig();
	~CrossTianjiangBossConfig();

	static CrossTianjiangBossConfig & Instance();
	bool Init(const std::string &path, std::string *err);

	const CrossTianjiangBossOtherCfg & GetOtherCfg() { return m_other_cfg; }

	int GetSceneIdList(int scene_id_list[CROSS_TIANJIANG_BOSS_MAX_LAYER]);
	const CrossTianjiangBossLayerConfig * GetLayerCfg(int scene_id);
	const CrossTianjiangBossEnterCostConfig * GetCostCfg(int enter_times);
	const CrossTianjiangMonsterConfig * GetMonsterCfg(int monster_id);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitLayerCfg(TiXmlElement *RootElement);
	int InitEnterCostCfg(TiXmlElement *RootElement);
	int InitMonsterCfg(TiXmlElement *RootElement);

	CrossTianjiangBossOtherCfg m_other_cfg;

	int m_layer_cfg_count;
	CrossTianjiangBossLayerConfig m_layer_cfg_list[CROSS_TIANJIANG_BOSS_MAX_LAYER];

	int m_enter_cost_cfg_count;
	CrossTianjiangBossEnterCostConfig m_enter_cost_cfg_list[CROSS_TIANJIANG_BOSS_COST_CFG_MAX_COUNT];

	int m_monster_cfg_count;
	CrossTianjiangMonsterConfig m_monster_cfg_list[CROSS_TIANJIANG_BOSS_MONSTER_CFG_MAX_COUNT];
};

#endif // __CROSS_TIANJIANG_BOSS_CONFIG_HPP__

