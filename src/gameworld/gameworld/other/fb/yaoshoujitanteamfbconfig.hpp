#ifndef __YAOSHOUJITAN_TEAM_FB_CONFIG_HPP__
#define __YAOSHOUJITAN_TEAM_FB_CONFIG_HPP__

#include "servercommon/serverdef.h"
#include "servercommon/welfaredef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"
#include <vector>
#include <map>

class TiXmlElement;

static const int YAOSHOUJITAN_WAVE_COUNT_MAX = 50;						// 妖兽祭坛波数最大值
static const int YAOSHOUJITAN_LEVEL_STAGE_COUNT = 20;					// 妖兽祭坛等级区间数

struct YaoShouJiTanTeamFBModeConfig
{
	YaoShouJiTanTeamFBModeConfig() : mode(0), scene_id(0), enter_pos(0, 0), free_join_times(0), 
		boss_id(0), boss_pos(0, 0), change_time_gap(0), boss_js_per(0) {}

	int mode;
	int scene_id;
	Posi enter_pos;
	int free_join_times;
	int boss_id;
	Posi boss_pos;
	int change_time_gap;
	int boss_js_per;

	ItemConfigData reward_item1;
	ItemConfigData reward_item2;
	ItemConfigData reward_item3;
};

struct YaoshoujitanMonsterConfig
{
	struct WaveConfig
	{
		WaveConfig() : wave(0), monster_id(0), pos(0, 0) {}

		int wave;
		int monster_id;
		Posi pos;
	};

	YaoshoujitanMonsterConfig() : wave_count(0) {}

	int wave_count;
	WaveConfig wave_cfg_list[YAOSHOUJITAN_WAVE_COUNT_MAX + 1];
};

struct YaoshoujitanMonsterDropCfg
{
	YaoshoujitanMonsterDropCfg() : drop_cfg_count(0) {}

	struct DropConfig
	{
		DropConfig() : level_limit(0) {}

		int level_limit;
		std::vector<int> drop_id_vec;
	};

	int drop_cfg_count;
	DropConfig drop_cfg_list[YAOSHOUJITAN_LEVEL_STAGE_COUNT];
};

class YaoShouJiTanTeamFbConfig : public ConfigBase
{
public:
	YaoShouJiTanTeamFbConfig();
	~YaoShouJiTanTeamFbConfig();

	bool Init(std::string path, std::string *err);

	const YaoShouJiTanTeamFBModeConfig *GetFbModeCfg(int mode);
	int GetModeBySceneId(int scene_id);
	
	const int GetWaveCount(int mode);
	const YaoshoujitanMonsterConfig::WaveConfig * GetWaveCfg(int mode, int wave);
	const YaoshoujitanMonsterDropCfg::DropConfig * GetMonsterDropCfg(int monster_id, int role_level);

	void GetDailyFindReward(int *item_count, ItemConfigData item_list[DailyFindRewardItem::ITEM_MAX_COUNT], int reward_factor = 1);

private:
	int InitModeList(TiXmlElement *RootElement);
	int InitMonsterCfg(TiXmlElement *RootElement);
	int InitMonsterDropCfg(TiXmlElement *RootElement);
	
	std::vector<YaoShouJiTanTeamFBModeConfig> m_teamfb_mode_vec;

	YaoshoujitanMonsterConfig m_monster_cfg_list[TEAM_FB_MAX_MODE];		// 怪物配置

	std::map<int, YaoshoujitanMonsterDropCfg> m_monster_drop_cfg_map;	// 怪物掉落配置
};

#endif


