#ifndef __ACTIVITY_SHADOW_HPP__
#define __ACTIVITY_SHADOW_HPP__

#include <map>
#include <vector>
#include <algorithm>
#include "servercommon/internalprotocal/gglobalprotocal.h"
#include "servercommon/activitydef.hpp"
#include "protocal/msgactivity.hpp"
#include "obj/otherobj/bigcoinobj.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "servercommon/crossrandactivitydef.hpp"

class Role;
class Monster;

struct PersonHurtRankInfo
{
	PersonHurtRankInfo() : uid(0), hurt(0) {}

	PersonHurtRankInfo(int _uid, long long _hurt) :uid(_uid), hurt(_hurt) {}

	int uid;
	long long hurt;
};

class ActivityShadow
{
public:
	static ActivityShadow & Instance();

	int GetFBKeyByRoomIndex(int room_index) { return room_index + 1; }

	bool SetActivityStatus(ActivityStatus *as);
	void OnSyncActivityStatus(ActivityStatus *as);
	void OnSyncCrossActivityStatus(crossgameprotocal::CrossGameSyncActivityStatus *cgsas);
	
	bool IsActivtyOpen(int activity_type);
	bool IsActivtyStandy(int activity_type);
	bool IsActivtyClose(int activity_type);
	bool IsCrossRandActivityOpen(int cross_rand_activity_type);
	unsigned int GetActivityBeginTime(int activity_type);
	unsigned int GetActivityEndTime(int activity_type);
	unsigned int GetRandActivityBeginTime(int activity_type);
	unsigned int GetRandActivityEndTime(int activity_type);

	unsigned int GetSpecialActivityBeginTime(int special_activity_type);
	unsigned int GetSpecialActivityEndTime(int special_activity_type);
	bool IsSpecialActivityOpen(int special_activity_type);
	bool IsInSpecialActivityOpenTime(int special_activity_type, unsigned int timestamp);
	bool IsInGameOpenActivityTime(unsigned int timestamp);
	bool IsInCombineActivityTime(unsigned int timestamp);
	bool IsInCurrentCrossRandActivityOpenTime(int cross_rand_activity_type, unsigned int timestamp);

	bool IsRandActivityOpen(int rand_activity_type);
	bool IsInRandActivityOpenTime(int rand_activity_type, unsigned int timestamp);
	bool HadOpenActivityBefore(int rand_activity_type);
	
	void Update(unsigned long interval);
	void OnDayChange(unsigned int old_dayid, unsigned int now_day_id);

	void OnRolePickBigCoin(Role *role, BigCoinObj *bigcoin);
	SpecialZhuXieUser * GetZhuXieUser(const UserID &user_id, int world_level);
	
	void OnUserLogin(Role *role);
	void SendMonsterInvadeNoticeNextTime(Role *role);
	void SendMillionaireBoxNoticeNextTime(Role *role);

	int GetWeekendBossBossID() { return m_weekend_score_boss_info.boss_id; }
	void OnRoleHurtMonster(Role *role, Monster *monster, int hurt);		 // 修正前伤害
	void OnRoleRealHurtMonster(Role *role, Monster *monster, int hurt);	 // 修正后怪物受到的真实伤害
	void OnKillMonster(Role *role, Monster *monster);

	bool IsGuaJiActivityExtraReward(Role *role, int *extra_reward_times);

	void OnCSASubActivitySyncState(gglobalprotocal::CombineServerActivitySyncState *csass);
	bool IsCSASubActivityNoStart(int sub_type);
	bool IsCSASubActivityOpen(int sub_type);
	bool IsCSASubActivityFinish(int sub_type);

	bool IsCrossActivityStandby(int cross_activity_type);
	bool IsCrossActivityOpen(int cross_activity_type);
	bool IsCrossActivityClose(int cross_activity_type); 
	unsigned int GetCrossActivityBeginTime(int cross_activity_type);
	unsigned int GetCrossActivityEndTime(int cross_activity_type);

	CrossXiuluoTowerUser * GetCrossXiuluoTowerUser(long long uuid);
	CrossXiuluoTowerUser * RandGetCrossXiuluoTowerUser(long long uuid);
	void CheckCrossXiuluoTowerRank(long long uuid);
	int GetCrossXiuluoTowerRankList(Protocol::SCCrossXiuluoTowerRankInfo::RankInfo rank_list[CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM]);
	int GetCrossXiuluoTowerMaxLayer() { return m_cross_xiuluo_tower_max_layer; }
	void SetCrossXiuluoTowerMaxLayer(int max_layer) { m_cross_xiuluo_tower_max_layer = max_layer; }
	void IncCrossXiuluoTowerServerDropTitleNum() { ++m_xiuluotower_server_daily_drop_title_num; }
	void IncCrossXiuluoTowerServerDropMountNum() { ++m_xiuluotower_server_daily_drop_mount_num; }
	void IncCrossXiuluoTowerServerGoldBoxNum() { ++m_xiuluotower_server_daily_gold_box_num; }

	const int GetCrossXiuluoTowerServerDropTitleNum() { return m_xiuluotower_server_daily_drop_title_num; }
	const int GetCrossXiuluoTowerServerDropMountNum() { return m_xiuluotower_server_daily_drop_mount_num; }
	const int GetCrossXiuluoTowerServerGoldBoxNum() { return m_xiuluotower_server_daily_gold_box_num; }

	const int GetCrossXiuluoTowerServerDropMountNumLimit();
	const int GetCrossXiuluoTowerServerDropTitleNumLimit();
	const int GetCrossXiuluoTowerServerDropGoldBoxNumLimit();

	void IncreaseCrossGuildBattleDropWingNum() { ++m_guild_battle_daily_drop_wing_num; }
	const int GetCrossGuildBattleDropWingNum() { return m_guild_battle_daily_drop_wing_num; }

	CrossActivity1v1FightUnit* GetCross1v1FightMatchUnit(long long uuid);
	void OnCross1v1MatchInfo(crossgameprotocal::CrossGameSyncCross1v1MatchInfo *cgscmi);
	unsigned int GetCross1v1FightStartTime() { return m_cross_1v1_fight_start_time; }
	unsigned int GetCross1v1LastMatchTime() { return m_cross_1v1_last_match_time; }
	unsigned int GetCross1v1NextMatchTime() { return m_cross_1v1_next_match_time; }

	void CrossActivityForceNextState(int activity_type);

	SyncUserInfoOnBack * GetCrossUserInfoOnBack(long long uuid);
	void DeleteCrossUserInfoOnBack(long long uuid);

	const CrossTeamFBUserInfo * GetCrossTeamFBUserInfo(long long uuid);
	void SyncCrossTeamFBRoomInfo(CrossTeamFBUserInfo info);

	time_t GetXiuLuoTowerBossRefreshTime() { return m_xiuluotower_boss_refresh_time; }
	void SetXiuLuoTowerBossRefreshTime(time_t boss_refresh_time) { m_xiuluotower_boss_refresh_time = boss_refresh_time; }
	unsigned int GetXiuLuoTowerBossCount() { return m_xiuluotower_boss_count; }
	void SetXiuLuoTowerBossCount(int boss_count) { m_xiuluotower_boss_count = boss_count; }
	void SendXiuLuoTowerAllRoleInfo();

	void ChangeShenzhouGatherNum(int num);
	int GetShenzhouGatherNum(){return m_shenzhou_weapon_gather_num;}
	unsigned int GetShenzhouGatherNextRefreshTime(){return static_cast<unsigned int>(m_shenzhou_weapon_next_refresh_gather_time);}
	void SynceShenzhouGatherInfoToAll();
	void SetMillionairBossNextFreshTime(unsigned int next_refresh_time){m_next_millionaire_refresh_boss_time = next_refresh_time;}
	unsigned int GetMillionairBossNextFreshTime(){ return m_next_millionaire_refresh_boss_time;}

	void OnAddGuildBattleRoleScore(Role *role, int score);
	int GetGuildBattleRoleScore(Role *role);

	bool IsOnTripleGuaji(Role *role);

	void OnGetCrossTianjiangBossInfo(Role *role = nullptr);
	void OnSyncCrossTianjiangBossInfo(CrossBossStatusInfo *sync_boss_info);

	void OnGetCrossShenwuBossInfo(Role *role = nullptr);
	void OnSyncCrossShenwuBossInfo(CrossBossStatusInfo *sync_boss_info);
	void OnCrossShenwuBossCanEnterNotice(Role *role = nullptr);

	void OnCrossGuildBattleSpecialTimeNotice(Role *role = nullptr);
	bool CheckCrossGuildBattleSpecialTime();

	void GetWeekendBossHurtRank(Role *role);

private:
	void OnZhuxieClose();	
	void OnWeekendBossOpen();																// 周末boss
	void OnWeekendBossClose();
	void SendWeekendBossInfo(Role *role = nullptr);

	void OnRaUpgradeMountRankClose();
	void OnRaUpgradeFootprintRankClose();
	void OnRaUpgradeWingRankClose();
	void OnRaUpgradeShengongRankClose();
	void OnRaUpgradeShenyiRankClose();
	void OnRaHaloCapabilityRankClose();
	void OnRaStoneTotalLevelRankClose();
	void OnRAXianNvTotalRankClose();
	void OnRAJingLingTotalRankClose();
	void OnRAFightMountTotalRankClose();
	void OnRATotalCapRankClose();
	void OnRaUpgradeRankClose(int rank_type, int ra_type);

	void OnGuaJiActivityOpen();																	// 幸运挂机
	void OnGuaJiActivityClose();
	void CheckGuaJiActivityReward(time_t now_second);

	void SendCSASubActivityState(Role *role);
	void SyncCrossActivityStatusToUser(int cross_activity_type, Role *user = NULL);
	void OnCrossActivityStatusChange(int cross_activity_type, int from_status, int to_status, unsigned int end_time = 0);

	void ShenzhouWeaponCalcNextFleshGatherTime(time_t now);
	void ShenzhouWeaponReFreshGathers();

	ActivityShadow();
	~ActivityShadow();

	ActivityStatus m_activity_status[ACTIVITY_TYPE_MAX];										// 活动状态
	ActivityStatus m_special_activity_status[SPECIAL_ACTIVITY_TYPE_MAX];						// 特殊活动状态
	ActivityStatus m_rand_activity_status[RAND_ACTIVITY_TYPE_MAX];								// 随机活动状态
	ActivityStatus m_cross_activity_status[CROSS_ACTIVITY_TYPE_MAX];							// 随机活动状态
	ActivityStatus m_cross_rand_activity_status[CROSS_RAND_ACTIVITY_TYPE_MAX_COUNT];			// 跨服随机活动状态

	SpecialZhuXieUserMap m_zhuxie_usermap;														// 诛邪战场的用户列表 

	time_t m_next_monster_invade_time;															// 下一波怪物入侵时间

	unsigned int m_next_millionaire_refresh_box_time;											// 大富豪下一波宝箱刷新时间
	unsigned int m_next_millionaire_refresh_boss_time;											// 大富豪boss刷新时间

	time_t m_guaji_reward_next_timetamp;														// 挂机活动

	char m_csa_sub_activity_state_list[CSA_SUB_TYPE_MAX];										// 合服活动子活动状态

	typedef std::map<long long, CrossXiuluoTowerUser> CrossXiuluoTowerUserMap;
	typedef std::map<long long, CrossXiuluoTowerUser>::iterator CrossXiuluoTowerUserMapIt;

	CrossXiuluoTowerUserMap m_cross_xiuluo_tower_user_map;

	int m_cross_xiuluo_tower_rank_count;
	CrossXiuluoTowerUserRankItem m_cross_xiuluo_tower_rank_list[CROSS_ACTIVITY_XIULUO_TOWER_RANK_NUM];

	int m_cross_xiuluo_tower_max_layer;

	std::map<long long, CrossActivity1v1FightUnit> m_cross_1v1_match_map;
	unsigned int m_cross_1v1_fight_start_time;
	unsigned int m_cross_1v1_last_match_time;
	unsigned int m_cross_1v1_next_match_time;

	typedef std::map<long long, SyncUserInfoOnBack> SyncUserInfoOnBackMap;
	typedef std::map<long long, SyncUserInfoOnBack>::iterator SyncUserInfoOnBackMapIt;
	SyncUserInfoOnBackMap m_syncuserinfo_onback_map;

	short m_shenzhou_weapon_gather_num;
	time_t m_shenzhou_weapon_next_refresh_gather_time;

	typedef std::map<long long, CrossTeamFBUserInfo> CrossTeamFBUserInfoMap;
	typedef std::map<long long, CrossTeamFBUserInfo>::iterator CrossTeamFBUserInfoMapIt;
	CrossTeamFBUserInfoMap m_cross_team_fb_user_info;

	time_t m_xiuluotower_boss_refresh_time;
	int m_xiuluotower_boss_count;

	typedef std::map<UniqueUserID, CrossGuildBattleUserInfo> CrossGuildBattleMap;
	CrossGuildBattleMap m_cross_guildbattle_map;

	int m_xiuluotower_server_daily_drop_title_num_limit;		// 修罗塔每日掉落称号数量上限
	int m_xiuluotower_server_daily_drop_mount_num_limit;		// 修罗塔每日掉落坐骑数量上限
	int m_xiuluotower_server_daily_gold_box_num_limit;			// 修罗塔每日金箱子奖励数量上限

	int m_xiuluotower_server_daily_drop_title_num;				// 修罗塔每日掉落称号数量
	int m_xiuluotower_server_daily_drop_mount_num;				// 修罗塔每日掉落坐骑数量
	int m_xiuluotower_server_daily_gold_box_num;				// 修罗塔每日金箱子奖励数量

	int m_guild_battle_daily_drop_wing_num;						// 跨服帮派战羽翼掉落数量

	//////////////////////////////////////// 跨服天将boss /////////////////////////////
	struct CrossTianjiangBossSceneInfo
	{
		int scene_id;
		std::map<int, CrossBossStatusInfo> boss_map;
	};

	typedef std::map<int, CrossTianjiangBossSceneInfo> CrossTianjiangBossSceneInfoMap;
	CrossTianjiangBossSceneInfoMap m_cross_tianjiang_scene_info_map;

	//////////////////////////////////////// 跨服神武boss /////////////////////////////
	struct CrossShenwuBossSceneInfo
	{
		int scene_id;
		std::map<int, CrossBossStatusInfo> boss_map;
	};

	typedef std::map<int, CrossShenwuBossSceneInfo> CrossShenwBossSceneInfoMap;
	CrossShenwBossSceneInfoMap m_cross_shenwu_scene_info_map;

	//////////////////////////////////////// 周末boss /////////////////////////////
	struct WeekendScoreBossInfo
	{
		enum WEEKENDBOSS_STATUS
		{
			WEEKENDBOSS_NOT_EXIT,
			WEEKENDBOSS_EXIT,
		};

		static const int RANK_INTERVAL = 2;

		void Reset()
		{
			monster = nullptr;
			boss_id = 0;
			scene_id = 0;
			boss_status = WEEKENDBOSS_NOT_EXIT;
			pos.x = 0;
			pos.y = 0;
			role_hurt_map.clear();
			role_rank_hurt_map.clear();
			role_score_map.clear();
			person_rank_vec.clear();
		}

		void Rank()
		{
			person_rank_vec.clear();
			for (auto &role_rank_hurt_it : role_rank_hurt_map)
			{
				person_rank_vec.emplace_back(role_rank_hurt_it.first, role_rank_hurt_it.second);
			}
			if (!person_rank_vec.empty())
			{
				std::sort(person_rank_vec.begin(), person_rank_vec.end(), [](const PersonHurtRankInfo value1, const PersonHurtRankInfo value2) {
					return value1.hurt > value2.hurt;
				});
			}
		}

		Monster *monster;
		int boss_id;				
		int scene_id;
		int boss_status;	
		Posi pos;
		std::map<int, int> role_score_map;
		std::map<int, int> role_hurt_map;					// 实际伤害记录（修正后）
		std::map<int, long long> role_rank_hurt_map;		// 造成伤害记录（修正前，用于排行）
		std::vector<PersonHurtRankInfo> person_rank_vec;
	};

	unsigned int m_weekend_score_next_rank_time;
	WeekendScoreBossInfo m_weekend_score_boss_info;
};

#endif // __ACTIVITY_SHADOW_HPP__



