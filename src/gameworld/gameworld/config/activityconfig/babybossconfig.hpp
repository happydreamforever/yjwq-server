#ifndef _BABY_BOSS_CONFIG_HPP_
#define _BABY_BOSS_CONFIG_HPP_

#include "servercommon/configbase.h"
#include "gamedef.h"
#include <vector>
#include <map>
#include <set>

class TiXmlElement;

struct BabyBossOtherCfg
{
	BabyBossOtherCfg() : angry_value_add_per_minute(0), angry_value_limit(0), delay_kick_out_time(0), logout_kick_out_time(0)
	{}

	int angry_value_add_per_minute;
	int angry_value_limit;
	unsigned int delay_kick_out_time;
	unsigned int logout_kick_out_time;
};

struct BabyBossEnterCostCfg 
{
	BabyBossEnterCostCfg() : cost(0), is_bind(false)
	{}

	int cost;
	bool is_bind;
};

struct BabyBossSceneCfg 
{
	BabyBossSceneCfg() : scene_id(0), pos(0, 0)
	{}

	int scene_id;
	Posi pos;
	std::set<unsigned short> boss_id_set;
};

class BabyBossConfig : public ConfigBase
{
public:
	BabyBossConfig();
	~BabyBossConfig();

	bool Init(const std::string &configname, std::string *err);

	const BabyBossOtherCfg & GetOtherCfg() { return m_other_cfg; }
	int GetKillAngryValue(unsigned short monster_id);
	const BabyBossEnterCostCfg * GetEnterCostCfg(int enter_times);
	bool NeedLog(ItemID item_id);
	const BabyBossSceneCfg * GetSceneCfg(int scene_id);
	const std::map<int, BabyBossSceneCfg> & GetAllSceneCfg() { return m_scene_cfg; }
	bool IsBabyBoss(int scene_id, int scene_type, unsigned short monster_id);

private:
	int InitOtherCfg(TiXmlElement *root_element);
	int InitKillAngryValueCfg(TiXmlElement *root_element);
	int InitEnterCostCfg(TiXmlElement *root_element);
	int InitNeedLogItemConfig(TiXmlElement *root_element);
	int InitSceneCfg(TiXmlElement *root_element);

	BabyBossOtherCfg m_other_cfg;
	std::map<unsigned short, int> m_kill_angry_value_cfg_map;
	std::vector<BabyBossEnterCostCfg> m_enter_cost_cfg_vec;
	std::set<ItemID> m_need_log_item_set;
	std::map<int, BabyBossSceneCfg> m_scene_cfg;
};

#endif // _BABY_BOSS_CONFIG_HPP_



