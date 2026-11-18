#ifndef __PATAFB_CONFIG__
#define __PATAFB_CONFIG__

#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/maildef.hpp"
#include "servercommon/configbase.h"
#include "monster/monsterpool.h"
#include <map>

struct PataLevelConfig
{
	PataLevelConfig() : level(0), scene_id(0), birth_pos(0, 0), boss_id(0), boss_pos(0, 0),
		is_broadcast(false), has_normal_reward(false), reward_exp(0), capability(0)
	{
	}

	int level;
	int scene_id;
	Posi birth_pos;
	UInt16 boss_id;
	Posi boss_pos;

	bool is_broadcast;
	ItemConfigData first_reward_list[MAX_ATTACHMENT_ITEM_NUM];	// Ê×Í¨½±Àø
	bool has_normal_reward;
	int reward_exp;
	ItemConfigData normal_reward_list[MAX_ATTACHMENT_ITEM_NUM];	// ÆÕÍ¨½±Àø

	int capability;
};

struct PataOtherConfig
{
	PataOtherConfig():dec_hurt_buff_percent(0), add_role_hurt_buff_percent(0) {}

	int dec_hurt_buff_percent;
	int add_role_hurt_buff_percent;
};

class PataFbConfig : public ConfigBase
{
public:
	PataFbConfig();
	~PataFbConfig();

	bool Init(const std::string &configname, std::string *err);

	const PataLevelConfig * GetLevelCfgByMonsterID(UInt16 monster_id);
	const PataLevelConfig * GetLevelCfgByLevel(int pass_level);
	const PataOtherConfig & GetOtherCfg(){return m_other_cfg;}

private:
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitOtherCfg(TiXmlElement *RootElement);

	std::map<int, PataLevelConfig> m_level_cfg_map;

	PataOtherConfig m_other_cfg;
};

#endif


