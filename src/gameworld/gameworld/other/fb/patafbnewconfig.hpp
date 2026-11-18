#ifndef __PATAFB_NEW_CONFIG__
#define __PATAFB_NEW_CONFIG__

#include "servercommon/configcommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/maildef.hpp"
#include "servercommon/configbase.h"
#include "monster/monsterpool.h"
#include <map>

struct PataNewLevelConfig
{
	PataNewLevelConfig() : level(0), scene_id(0), birth_pos(0, 0), boss_id(0), boss_pos(0, 0),
		is_broadcast(false), has_normal_reward(false), first_reward_exp(0), reward_exp(0), capability(0)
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
	int first_reward_exp;
	int reward_exp;
	ItemConfigData normal_reward_list[MAX_ATTACHMENT_ITEM_NUM];	// ÆÕÍ¨½±Àø

	int capability;
};

struct PataNewOtherConfig
{
	PataNewOtherConfig():dec_hurt_buff_percent(0), add_role_hurt_buff_percent(0) {}

	int dec_hurt_buff_percent;
	int add_role_hurt_buff_percent;
};

struct PataNewShenqiConfig
{
	short shenqi_level = 0;
	short need_pata_level = 0;

	int mount_level = 0;
	int maxhp = 0;
	int gongji = 0;
	int fangyu = 0;
	int mingzhong = 0;
	int shanbi = 0;
	int baoji = 0;
	int jianren = 0;

	long long add_exp_per_min = 0;
	long long exp_max = 0;

	short add_exp_per = 0;
};

class PataFbNewConfig : public ConfigBase
{
public:
	PataFbNewConfig();
	~PataFbNewConfig();

	bool Init(const std::string &configname, std::string *err);

	const PataNewLevelConfig * GetLevelCfgByMonsterID(UInt16 monster_id);
	const PataNewLevelConfig * GetLevelCfgByLevel(int pass_level);
	const PataNewOtherConfig & GetOtherCfg(){return m_other_cfg;}

	const PataNewShenqiConfig * GetShenqiCfgByLevel(int shenqi_level);

private:
	int InitLevelCfg(TiXmlElement *RootElement);
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitPataShenqiCfg(TiXmlElement *RootElement);

	std::map<int, PataNewLevelConfig> m_level_cfg_map;

	PataNewOtherConfig m_other_cfg;

	std::map<int, PataNewShenqiConfig> m_shenqi_cfg_map;

};

#endif


