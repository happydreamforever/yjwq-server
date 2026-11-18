#ifndef _ROLEFBEQUIP_HPP_
#define _ROLEFBEQUIP_HPP_

#include "servercommon/fbdef.hpp"
#include "neqfbconfig.hpp"

/*
	包含 精英须臾幻境 相关代码
*/

class Role;

class RoleFBEquip
{
public:
	RoleFBEquip();
	~RoleFBEquip();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, const NewEquipFBParam &newequipfb_param, const EquipFBInfo &team_param);
	void GetInitParam(NewEquipFBParam *newequipfb_param, EquipFBInfo *team_param);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void OnPersonalFBEnter(int scene_id);
	void OnTeamFBMemberEnter(int scene_id);

	void OnFBFinish(bool is_passed, bool can_jump, bool is_all_over);

	void SendFBInfo(bool is_personal);

	void OnPersonalBuyMysteryItem(int shop_item_seq);
	void OnTeamBuyMysteryItem(int shop_item_seq);

	void OnPersonalPass(int real_layer);
	void OnTeamPass(int real_layer);

	void OnPassNeqFB(bool passed, int chapter, int level, int seconds);
	void OnNeqFBEnterReq(int chapter, int level);
	void OnNeqTakeStarReward(int chapter, int reward_seq);

	bool CanEnterNeq(int chapter, int level);

	void OnNeqVipBuyTimes();
	bool OnNeqItemBuyTimes(int times);
	void OnNeqAutoReq(int chapter, int level);
	void SendNeqFBInfo();
	void SendNeqRollInfo(short reason, short hit_seq);
	void OnNeqRollReq();
	void OnNeqEnter(int chapter, int level);

	int GetNeqChapterTotalStar(int chapter);

	int GetNeqFBPassMaxLevel();
	int GetTeamFBPassMaxLevel() { return m_team_param.max_passed_real_layer; }

	void GMAddScore(int score);

	void OnLeaveScene();

	void CheckRollState();
	
	int GetNeqMaxStar(int chapter, int level);
	int GetNeqChapterMaxStar(int chapter);
	
private:
	void StartRoll(int star, int chapter, int level);
	char * RollItemQuickLog(const NeqRollItemToRole &roll_item);
	char * RollItemListQuickLog(NeqRollItemToRole roll_list[NEQFB_ROLLPOOL_TOTAL_COUNT]);
	int RandRollItemHelper(int already_roll_times, bool hit_list[NEQFB_ROLLPOOL_TOTAL_COUNT]);
	
	Role *m_role;

	NewEquipFBParam m_neq_param;								// 单人装备副本信息
	EquipFBInfo m_team_param;									// 组队装备副本信息

	int m_max_free_roll_times;									// 临时变量不保存
	int m_free_rolled_times;									// 临时变量不保存
	int m_gold_rolled_times;									// 临时变量不保存
	int m_roll_chapter;											// 临时变量不保存
	int m_roll_level;											// 临时变量不保存

	NeqRollItemToRole m_roll_list[NEQFB_ROLLPOOL_TOTAL_COUNT];
	bool m_hit_list[NEQFB_ROLLPOOL_TOTAL_COUNT];

	int m_get_type_0_count;										// 临时变量不保存
};


#endif

