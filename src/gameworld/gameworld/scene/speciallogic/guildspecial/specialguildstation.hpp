#ifndef __GUILD_STATION_HPP__
#define __GUILD_STATION_HPP__

#include <map>
#include <set>
#include "iclockmodule.h"
#include "scene/speciallogic/speciallogic.hpp"
#include "config/guildactivityconfig.hpp"
#include "servercommon/serverdef.h"
#include "servercommon/internalprotocal/gglobalprotocal.h"

class SpecialGuildStation : public SpecialLogic
{
	struct UserInfo
	{
		int uid;
		long long  total_guild_boss_add_exp;
	};

public:
	SpecialGuildStation(Scene *scene);
	virtual ~SpecialGuildStation();

	virtual void Update(unsigned long interval, time_t now_second);
	virtual void OnAttack(Character *cha, ObjID enemy_id, int delta_hp);
	virtual void OnCharacterDie(Character *dead, ObjID killer_id);

	virtual void OnRoleEnterScene(Role *role);
	virtual bool SpecialCanMountOn(Role *role) { return false; }
	virtual bool CanDestroy() { return false; }

	virtual void OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos);

	virtual bool SpecialIsEnemy(Role *role, Obj *obj);
	virtual bool SpecialIsFriend(Role *role, Obj *obj, bool check_alive = true);

	virtual bool SpecialRelive(Role *role, int realive_type);

	virtual bool SpecialCanGather(Role *role, GatherObj *gather);

	void OnRoleGatherBigCoin(Role *role, GatherObj *bigcoin);

	bool CallGuildBoss(Role *role, int boss_level, bool is_super_boss);
	int GetGuildBossId() { return m_boss_id; }
	void ResetGuildBoss();

	void SendGuildBossInfo(Role *role = NULL);

	void OnOpenTianCiTongBi();
	void ForceTianCiTongBiNextState();
	void OnTianCiTongBiUseGather(Role *role);
	void SendTianCiTongBiRankInfo(Role *role = nullptr);

	void AddTreeMaturity(int maturity);


private:
	void GuildBossReward();
	void CreateBossGather();
	void TotemBless();

	Role * GetRole(GuildTianCiTongBiUser &dps_user);
	GuildTianCiTongBiUser * GetGuildTianCiTongBiUser(const UserID user_id);

	void OnTianCiTongBiOpen();
	void OnTianCiTongBiClose();
	void TianCiTongBiCheckGather();
	void TianCiTongBiRefreshGather();
	void TianCiTongBiRefreshBigCoin();
	void TianCiTongBiRoleGatherChange(Role *role, int gather_type);
	void RefreshTianCiTongBiRank(Role *role = nullptr);
	void ClearTianCiTongBiGahter();
	void ClearTianCiTongBiBigCoin();
	void SendGuildTianCiTongBiNpcInfo(Role *role = nullptr);
	void SendTianCiTongBiRoleGatherInfo(int flag = 0);


	int m_call_boss_uid;
	int m_boss_level;
	int m_boss_id;
	ObjID m_boss_objid;
	bool m_is_super_boss;
	unsigned int m_boss_dayid;
	std::map<int, unsigned int> m_boss_hurt_uid_list;
	std::set<ObjID> m_gathar_objid_list;

	time_t m_next_bless_time;

	std::map<int, UserInfo> m_user_map;

	///////////////////////////////////////////////////////////////////////////////////
	//GuildBossDPSUserMap m_guildboss_dps_map;

	bool m_tianci_tongbi_is_open;																			// 天赐铜币是否开启
	unsigned int m_tianci_tongbi_open_time;																	// 天赐铜币开始时间
	unsigned int m_tianci_tongbi_close_time;																// 天赐铜币结束时间
	int m_tianci_tongbi_tree_maturity_degree;																// 天赐铜币树成熟度
	int m_tianci_tongbi_readiness_time;																		// 活动开始准备时间
	Posi m_tianci_tongbi_npc_pos;																			// 天赐铜币npc坐标

	GuildTianCiTongBiUserMap m_guild_tianci_tongbi_user_map;												// 天赐铜币用户列表

	//unsigned int m_next_refresh_tianci_tongbi_rank_time;
	GuildTianCiTongBiRankItemVec m_guild_tianci_tongbi_rank_vec;

	std::set<ObjID> m_tianci_tongbi_big_coin_objid_set;														// 天赐铜币大金币列表

	struct TianCiTongBiGatherInfo
	{
		TianCiTongBiGatherInfo() : obj_id(INVALID_OBJ_ID), next_refresh_time(0) {}

		ObjID obj_id;
		unsigned int next_refresh_time;
	};
	TianCiTongBiGatherInfo m_tianci_tongbi_gather_list[GUILD_TIANCI_TONGBI_GAHTER_NUM_MAX];
	int m_gather_num;					

	unsigned int m_next_tianci_tongbi_check_gather_time;
};

#endif // __GUILD_STATION_HPP__

