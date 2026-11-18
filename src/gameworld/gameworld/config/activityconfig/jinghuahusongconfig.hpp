#ifndef _JINGHUASONG_CONFIG_HPP_
#define _JINGHUASONG_CONFIG_HPP_

#include "servercommon/configbase.h"
#include "gamedef.h"

#include <vector>

class TiXmlElement;

struct JHHusongOtherCfg
{
	JHHusongOtherCfg() : open_time_s(0), end_time_s(0), gather_id(0), gather_scene_id(0), gather_pos(0,0), 
					gather_time(0), gather_change_times(0),
					gather_min_times(0), gather_max_times(0), commit_npcid(0), gather_day_count(0), gather_get_jinghua(0),
					lost_jinghua_per(0), husong_timeout(0), buy_cost(0), refresh_interval_s(0), gather_type(0)
	{}

	unsigned int open_time_s;
	unsigned int end_time_s;
	int gather_id;
	int gather_scene_id;
	Posi gather_pos;
	int gather_time;
	int gather_change_times;
	int gather_min_times;
	int gather_max_times;
	int commit_npcid;
	int gather_day_count;
	int gather_get_jinghua;
	int lost_jinghua_per;
	int husong_timeout;
	int buy_cost;
	int refresh_interval_s;
	int gather_type;
};

struct JHHusongRewardCfg
{
	JHHusongRewardCfg() : gather_type(0), commit_times(0), reward_per(0), total_reward_item_count(0), be_robbed_reward_item_count(0) {}

	int gather_type;
	int commit_times;
	int reward_per;

	int total_reward_item_count;
	ItemConfigData total_reward_item_list[MAX_ATTACHMENT_ITEM_NUM];

	int be_robbed_reward_item_count;
	ItemConfigData be_robbed_reward_item_list[MAX_ATTACHMENT_ITEM_NUM];
};

class JingHuaHusongConfig : public ConfigBase
{
public:
	JingHuaHusongConfig();
	~JingHuaHusongConfig();

	enum JINGHUA_HUSONG_TYPE
	{
		JINGHUA_HUSONG_TYPE_VALID = 0,

		JINGHUA_HUSONG_TYPE_BIG = JINGHUA_HUSONG_TYPE_VALID,
		JINGHUA_HUSONG_TYPE_SMALL = 1,

		JINGHUA_HUSONG_TYPE_MAX,
	};

	bool Init(const std::string &configname, std::string *err);

	int GetGatherTypeCount() { return m_other_cfg_vec.size(); }

	const JHHusongOtherCfg * GetOtherCfg(int gather_type);
	const JHHusongOtherCfg * GetOtherCfgByGatherID(int gather_id);

	const JHHusongRewardCfg * GetJingHuaRewardCfg(int gather_type, int commit_times);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitRewardCfg(TiXmlElement *RootElement);
	
	std::vector<JHHusongOtherCfg> m_other_cfg_vec;

	typedef std::vector<JHHusongRewardCfg> JhhusongRewardVec;
	std::vector<JhhusongRewardVec> m_reward_vec;
};

#endif	// _JINGHUASONG_CONFIG_HPP_



