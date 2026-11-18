#ifndef _ROLEFBTOWERDEFEND_HPP_
#define _ROLEFBTOWERDEFEND_HPP_

#include "other/fb/towerdefendconfig.hpp"
#include "other/fb/towerdefendteamconfig.hpp"
#include "servercommon/fbdef.hpp"
#include "monster/monsterinitparam.h"

class Role;

class RoleFBTowerDefend
{
public:
	RoleFBTowerDefend();
	~RoleFBTowerDefend();

	void SetRole(Role *role) { m_role = role; }

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void OnLogin();

	void Init(Role *role, const TowerDefendFBParam &param);
	void GetInitParam(TowerDefendFBParam *param);

	void SendInfo();

	bool PersonalFBCanEnter(int level);
	void PersonalFBAutoFB(int level);
	void OnPersonalFBEnter();
	void OnPersonalFBFinish(bool is_pass, int scene_id, int star_level);
	void PersonalBuyJoinTimes();
	bool PersonalItemAddJoinTimes(int times);


	// 组队塔防相关
	void LeaderSetAttrType(int uid, char type);
	void BroadcastAttrType();
	void OnJoinTeam();
	void OnLeaveTeam();
	void SetTeamAttrType(char type);
	char GetTeamAttrType() { return m_td_param.team_attrtype; }
	const TowerDefendFBParam* GetTowerDefFBParam(int level) const;
	void SetTeamPassedWave(int wave) { m_td_param.team_max_wave_passed = wave; }

private:
	void AutoFbDrophelper(const TowerDefendWaveCfg &wave_cfg, ItemConfigData reward_item_list[MonsterInitParam::MAX_DROP_ITEM_COUNT], 
		int *index_count, int *reward_exp, int *reward_coin, int *reward_yuanli);

	Role *m_role;
	TowerDefendFBParam m_td_param;
};

#endif
