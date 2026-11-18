#ifndef __SPECIAL_CROSS_MINING_HPP__
#define __SPECIAL_CROSS_MINING_HPP__

#include "scene/speciallogic/speciallogic.hpp"
#include "servercommon/serverconfig/crossminingconfig.hpp"

#include <map>
#include "protocal/msgmining.h"

static const int CROSS_ACTIVITY_MINING_MAX_RANK_NUM = 100;

enum CROSS_ACTIVITY_MINING_STATUS
{
	CROSS_ACTIVITY_MINING_STATUS_CLOSE,
	CROSS_ACTIVITY_MINING_STATUS_STANDY,
	CROSS_ACTIVITY_MINING_STATUS_OPEN,
};

enum SPECIAL_CROSS_MINING_ROLE_STATUS
{
	//SPECIAL_CROSS_MINING_ROLE_STATUS_NORMAL = 0,
	SPECIAL_CROSS_MINING_ROLE_STATUS_MINING,			// 挖矿状态
	SPECIAL_CROSS_MINING_ROLE_STATUS_AUTO_MINING,		// 自动挖矿

	SPECIAL_CROSS_MINING_ROLE_STATUS_MAX
};

class SpecialCrossMining : public SpecialLogic
{
public:
	struct RoleInfo
	{
		RoleInfo() : uuid(0), prof(0), last_mining_area_index(0), rank(0), status(SPECIAL_CROSS_MINING_ROLE_STATUS_MINING), has_buy_auto_mining(false), used_mining_times(0),
			add_mining_times(0), cur_score_stage(0), score_reward_flag(0), score(0), combo_reward_flag(0), combo_times(0), max_combo_times(0), start_mining_timestamp(0), enter_scene_timestamp(0)
		{
			memset(name, 0, sizeof(name));
			memset(hit_area_times_list, 0, sizeof(hit_area_times_list));
			memset(mine_num_list, 0, sizeof(mine_num_list));
		}

		long long uuid;
		GameName name;
		char prof;
		char last_mining_area_index;				// 上次挖矿区域
		short rank;									// 积分排名
		int status;
		bool has_buy_auto_mining;					// 是否购买过自动挖矿
		short used_mining_times;					// 已经挖矿次数
		short add_mining_times;						// 增加的挖矿次数
		int cur_score_stage;						// 当前积分阶段
		int score_reward_flag;						// 积分奖励标记
		int score;									// 拥有积分
		short combo_reward_flag;					// 连击奖励领取标记
		short combo_times;							// 连击次数
		int max_combo_times;						// 最大连击次数
		unsigned int start_mining_timestamp;		// 每次挖矿开始时间戳
		unsigned int enter_scene_timestamp;			// 进入场景时间戳

		int hit_area_times_list[CROSS_MINING_AREA_TYPE_MAX];	// 区域集中次数列表
		int mine_num_list[CROSS_MINING_MINE_TYPE_MAX];			// 矿石数量列表

		time_t next_skill_perfrom_timestamp = 0;		// 下次可以使用技能的时间
		time_t gather_buff_end_timestamp = 0;
		int use_skill_times = 0;						// 使用技能次数
		int buy_buff_times = 0;							// 购买buff次数
		unsigned int buff_end_time = 0;							// buff结束时间

		std::vector<ItemConfigData> get_reward_item_vec;	// 获得奖励物品
	};

	struct RankItemInfo
	{
		RankItemInfo() : uuid(0), score(0)
		{
			memset(name, 0, sizeof(name));
		}

		long long uuid;
		GameName name;
		int score;
	};


public:
	SpecialCrossMining(Scene *scene);
	virtual ~SpecialCrossMining();

	virtual void Update(unsigned long interval, time_t now_second);
	virtual bool CanDestroy() { return CROSS_ACTIVITY_MINING_STATUS_CLOSE == m_activity_status; }
	virtual void OnRoleEnterScene(Role *role);
	virtual void OnRoleLeaveScene(Role *role, bool is_logout);
	virtual void OnAddObj(Obj *obj);
	virtual void OnRemoveObj(Obj *obj);
	virtual void OnCharacterDie(Character *dead, ObjID killer_id);
	virtual bool SpecialCanGather(Role *role, GatherObj *gather);
	virtual void OnStartGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos);
	virtual void OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos);
	virtual int GetSpecialParam(Role *role);

	void OnActivityOpen();
	void OnActivityClose();
	void OnActivityStandy();

	void OperaMining(Role *role, int area_index);
	void OperaAutoMining(Role *role);
	void OperaCancelAutoMining(Role *role);
	void AddScore(Role *role, int score);
	void OperaExchange(Role *role, int seq);
	void StopGather(Role *role);
	void CheckFetchScoreReward(Role *role);
	void OnUseSkill(Role *role, ObjID target_obj_id);
	void OnBuyBuff(Role *role);

	void SendRoleInfo(Role *role);
	void SendRankInfo(Role *role = nullptr);
	void SendGatherPosInfo(Role *role = nullptr);
	void SetEndTime(unsigned int end_time) { m_activity_end_time = end_time; }

	void GmSetNextEvent(int event_type)
	{
		m_gm_next_event_type = event_type;
		m_gm_set_event_valid = true;
	}

private:

	void UpdateRankInfo(long long uuid);
	void FreshRoleAutoMiningInfo();
	void CreateMonster(Role *role, int gather_id);
	void BeStolen(Role *role, int be_stolen_times);
	void RefreshGahter(int gather_id);

	void RewardOnActivityClose();
	void AddRewardItem(long long uuid, const ItemConfigData *reward_item_list, int put_count);

	int m_activity_status;
	unsigned int m_now_second;
	bool m_had_update;

	std::map<int, time_t> m_next_refresh_gather_timestamp_map;

	typedef std::map<long long, RoleInfo> RoleInfoMap;
	typedef std::map<long long, RoleInfo>::iterator RoleInfoMapIt;
	RoleInfoMap m_role_info_map;

	RankItemInfo m_rank_info[CROSS_ACTIVITY_MINING_MAX_RANK_NUM];
	std::map<ObjID, Protocol::SCCrossMiningGatherPosInfo::PosCfg> m_gather_pos_map;

	int m_gm_next_event_type;
	bool m_gm_set_event_valid;

	unsigned int m_activity_end_time;
	int m_broadcast_times;
	unsigned int m_next_broadcast_time;
};

#endif