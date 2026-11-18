#ifndef __ROLE_CROSS_H__
#define __ROLE_CROSS_H__

#include "protocal/msgactivity.hpp"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "servercommon/rolecrossdef.hpp"

class Role;
namespace Protocol
{
	class CSEnterBossFamily;
}

class RoleCross
{
public:
	RoleCross();
	~RoleCross();

	void SetRole(Role *role) { m_role = role; }

	void InitParam(Role *role, const RoleCrossParam &param);
	void GetInitParam(RoleCrossParam *param);

	void Update(time_t now_sec, unsigned long interval);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void OnWeekChange();
	void OnLogin();
	void OnLogout();
	void OnRoleLeaveTeam();
	RoleCrossParam & GetRoleCrossParam() { return m_param; }

	void OnStartCrossReq(int activity_type, bool is_force = false, short param_1 = 0, unsigned short param_2 = 0, unsigned short param_3 = 0);
	void OnStartCrossAck(crossgameprotocal::CrossGameStartCrossAck *cgsca);

	const UniqueUserID & GetCrossOriginalUniqueUserID() { return m_cross_original_unique_user_id; }
	const int GetMergeServerId() { return m_param.merge_server_id; }
	bool IsFromSameGameServer(Role *role);

	void OnCrossXiuluoTowerBuyBuff(bool is_buy_realive);
	void SendCrossXiuluoTowerInfo();
	short GetCrossXiuluoTowerBuyRealiveCount() { return m_param.cross_xiuluo_tower_buy_realive_count; }
	char GetCrossXiuluoTowerAddGongjiPer() { return m_param.cross_xiuluo_tower_add_gongji_per; }
	char GetCrossXiuluoTowerAddHpPer() { return m_param.cross_xiuluo_tower_add_hp_per; }

	void IncCrossXiuluoTowerDailyDropTitleNum() { ++m_param.cross_xiuluotower_daily_drop_title_get_num; }
	void IncCrossXiuluoTowerDailyDropMountNum() { ++m_param.cross_xiuluotower_daily_drop_mount_get_num; }
	void IncCrossXiuluoTowerDailyGoldBoxTitleNum() { ++m_param.cross_xiuluotower_daily_gold_box_title_get_num; }
	char GetCrossXiuluoTowerDailyDropTitleNum() { return m_param.cross_xiuluotower_daily_drop_title_get_num; }
	char GetCrossXiuluoTowerDailyDropMountNum() { return m_param.cross_xiuluotower_daily_drop_mount_get_num; }
	char GetCrossXiuluoTowerDailyGoldBoxNum() { return m_param.cross_xiuluotower_daily_gold_box_title_get_num; }

	unsigned int GetCrossXiuluoTowerGatherBuffEndTimestamp() { return m_param.cross_xiuluo_tower_gather_buff_end_timestamp; }
	void SetCrossXiuluoTowerGatherBuffEndTimestamp(unsigned int end_timestamp) { m_param.cross_xiuluo_tower_gather_buff_end_timestamp = end_timestamp; }

	void IncreaseCrossGuildBattleDailyDropWingNum() { ++m_param.cross_guild_battle_daily_drop_wing_get_num; }
	char GetCrossGuildBattleDailyDropWingNum() { return m_param.cross_guild_battle_daily_drop_wing_get_num; }

	// 跨服1v1 --------------------------------------------------------------------------------------------------------
	void OnCrossMatch1v1Req();
	void OnCrossCancelMatch1v1Req();
	void OnCrossFetchRewardReq(int seq);
	void OnSyncCross1V1Info();
	void SendCross1V1SelfInfo();
	bool IsInCross1v1Matching();
	int GetCross1V1DayWinCount() { return m_param.cross_1v1_day_win_count; }
	const int GetCross1V1Score() { return m_param.cross_1v1_score; }
	// 由于跨服1v1依赖跨服排行榜，确保排行榜同步过来再发奖励,因此延迟weekchange 触发
	// 或者当收到跨服结算协议再发奖励(此方法如果当时服没有连接跨服也存在bug)
	void OnCross1V1WeekChangeReward();

	// 跨服3v3 --------------------------------------------------------------------------------------------------------
	void OnSyncCrossMultiuserChallengeMatchingState(crossgameprotocal::CrossGameMultiuserChallengeMatchingStateNotify *scmcms);

	void OnCrossMultiuserChallengeOpera(bool is_matching_req);
	void OnCrossMultiuserChallengeFetchDaycountReward();
	void CancelCrossMultiuserChallengeMatching();
	void SendCrossMultiuserChallengeSelfActivityInfo();
	int GetCrossMultiuserChallengeScore() { return m_param.cross_multiuser_challenge_score; }
	int GetCrossMultiuserChallengeMatchTotalCount() { return m_param.cross_multiuser_challenge_total_match_count; }
	int GetCrossMultiuserChallengeMatchWinCount() { return m_param.cross_multiuser_challenge_win_match_count; }
	int GetCrossMultiuserChallengeMvpCount() { return m_param.cross_multiuser_challenge_mvp_count; }
	int GetCrossMultiuserChallengeWinPercent();
	int GetCrossMultiuserChallengeMatchingState() { return m_param.cross_multiuser_challenge_matching_state; }
	void ResetCrossMultiuserChallengeMatchingState() { m_param.cross_multiuser_challenge_matching_state = -1; }
	void SyncCrossMultiuserChallengeRecordInfo();
	void SyncCrossTuanzhanRecordInfo();

	// 跨服牧场 --------------------------------------------------------------------------------------------------------
	bool AddPastureScore(int add_score, const char *reason);
	unsigned int GetPastureScore() { return m_param.cross_pasture_score; }
	bool AddPastureGetScoreTimes(int add_score_times, const char *reason);
	int GetPastureGetScoreTimes() { return m_param.cross_pasture_today_get_score_times; }
	void SyncCrossPastureRecordInfo();

	// 跨服BOSS --------------------------------------------------------------------------------------------------------
	short GetCrossBossSceneLevel() { return m_param.cross_boss_scene_level; }
	void SendCrossBossSelfInfo(int reason = 0);
	void SyncCrossBossRecordInfo();
	void OnCrossBossBuyReliveTimes(int buy_times);

	void OnEnterCrossBossScene(int scene_level);
	bool AddCrossBossScore(int score_val, const char *type, bool send_info = true);
	bool AddCrossBossReliveTimes(int add_times, const char *reason, bool send_info = true);
	bool AddCrossBossHonor(int honor_val, const char *reason, bool send_info = true);
	bool AddCrossBossEliteHonor(int honor_val, const char *reason, bool send_info = true);

	int GetCrossBossScore() { return m_param.cross_boss_score; }
	int GetCrossBossReliveTimes() { return m_param.cross_boss_relive_times; }
	int GetCrossBossHonor() { return m_param.cross_boss_honor; }
	int GetCrossBossEliteHonor() { return m_param.cross_boss_elite_honor; }

	// 跨服消耗元宝----------------------------------------------------------------------------------------------------
	void SyncCrossCommonRecordInfo();
	int GetAllowToCrossFlag() { return m_allow_to_cross_flag; }

	// 跨服组队本----------------------------------------------------------------------------------------------------
	void OnCrossTeamFBOption(int option_type, int layer, int room, int param, int param2 = 0, int param3 = 0);
	void OnCrossTeamFBEnter();
	bool IsCrossTeamFBPass(int layer);
	int GetCrossTeamFBDayCount();
	void OnCrossTeamFBPassLayer(int layer);
	void SendCrossTeamRBInfo();

	// 跨服帮派战----------------------------------------------------------------------------------------------------
	void CheckCrossGuildBattleClacTime();
	void SyncCrossGuildBattleInfo();
	void OnFetchCrossGuildBattleReward(int reward_type, int index);
	void ReqCrossGuildBattleGetRankLog();
	void RespCrossGuildBattleGetRankLog(CrossGuildBattleSceneLogInfo scene_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM]);
	int GetCrossGuildBattleSceneId() { return m_param.cross_guildbattle_scene_id; }
	void GetCrossGuildBattleTuanzhangName(GameName name) { F_STRNCPY(name, m_param.cross_guild_tuanzhang_name, sizeof(GameName)); }
	void SetCrossGuildBattleTuanzhangProf(char prof) { m_param.cross_guildbattle_tuanzhang_prof = prof; }
	void SetCrossGuildBattleTuanzhangSex(char sex) { m_param.cross_guildbattle_tuanzhang_sex = sex; }
	char GetCrossGuildBattleTuanzhangProf() { return m_param.cross_guildbattle_tuanzhang_prof; }
	char GetCrossGuildBattleTuanzhangSex() { return m_param.cross_guildbattle_tuanzhang_sex; }
	void SendGuildBattleTaskInfo();
	void SkipCrossGuildBattleTask();

	// 天将boss
	const int GetCrossTianjiangBossSelectBossID() { return m_param.cross_tianjiang_boss_enter_bossid; }
	void SendCrossTianjiangBossInfo();
	void AddCrossTianjiangBossAngryVal(const int add_angry_val);
	const int GetCrossTianjiangBossAngryVal() { return m_param.cross_tianjiang_boss_angry_val; }

	// 神武boss
	void OnBuyCrossShenwuBossWearyValLimit();
	void AddCrossShenwuBossWearyVal(const int weary_val);
	const int GetCrossShenwuBossWearyVal() { return m_param.cross_shenwu_boss_weary_value; }
	const int GetCrossShenwuBossBuyWearyValLimit() { return m_param.cross_shenwu_boss_buy_weary_value_limit; }
	const int GetCrossShenwuBossSelectBossID() { return m_param.cross_shenwu_boss_enter_bossid; }
	void SendCrossShenwuBossInfo();

	// 普通boss
	bool OnEnterCrossCommonBoss(int enter_type, int scene_id, int boss_id);
	bool GetCrossCommonBossEnterInfo(Protocol::CSEnterBossFamily *ebf);

	// 跨服水晶
	void OnCrossShuijingDayChagne();
	const int GetCrossShuijingGatherTimes() { return m_param.cross_shuijing_gather_times; }
	const int GetCrossShuijingRemainGatherTimes() { return m_param.cross_shuijing_lastday_remain_gather_times; }
	void AddCrossShuijingGatherTimes(const short add_times);
	void AddCrossShuijingGatherBuffTime(unsigned int add_time);
	unsigned int GetCrossShuijingGatherBuffTimestamp() { return m_param.cross_shuijing_gather_buff_end_timestamp; }
	void SendCrossShuijingInfo();

private:
	void CheckCreateCrossRecord();

	Role *m_role;

	time_t m_last_cross_req_time;
	RoleCrossParam m_param;

	UniqueUserID m_cross_original_unique_user_id;
	int m_allow_to_cross_flag;
};

#endif

