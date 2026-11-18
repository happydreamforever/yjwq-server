#ifndef __WORLD_STATUS_HPP__
#define __WORLD_STATUS_HPP__

#include "servercommon/struct/global/worldstatusparam.hpp"

class Role;

enum WORLDSTATE_DATA_STATUS
{			
	WORLDSTATE_DATA_STATUS_INVALID = 0,						// 初始状态
	WORLDSTATE_DATA_STATUS_LOADING,							// 数据加载中 
	WORLDSTATE_DATA_STATUS_LOAD_FINISH,						// 数据加载完成 
	WORLDSTATE_DATA_STATUS_MAX,
};

static const int WORLDSTATUS_SAVE_INTERVAL = 30;			// 半分钟回写一次

static const unsigned int WORLDSTATUS_FAKE_CHONGZHI_MSG_MIN_INTERVAL = 30;	// 假首冲传闻最小时间间隔
static const int WORLDSTATUS_FAKE_CHONGZHI_MSG_ROLE_NUM = 15;				// 假首冲传闻每隔多少个新增发送
static const int WORLDSTATUS_QUESTION_RECORD_NUM = 3;						// 世界答题N名玩家

struct OtherServerWorldStatusInfo
{
	OtherServerWorldStatusInfo() : plat_id(0), server_id(0), opengame_day(0) {}

	int plat_id;
	int server_id;
	int opengame_day;
};

namespace crossgameprotocal
{
	struct CrossGameWorldStatusInfo;
}

class WorldStatus
{
	friend class RMIInitWorldStatusBackObjectImpl;

public:
	static WorldStatus & Instance();

	void Init(const WorldStatusParam &worldstatus_param);

	void OnServerStart();
	void OnServerStop();

	void OnEnterScene(Role *role);
	void Update(unsigned long interval, time_t now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	bool IsLoadFinish() const;

	unsigned int GetLastUpdateDayId();
	void SetLastUpdateDayId(unsigned int dayid);

	unsigned int GetLastResetRoleModuleDataDayId() { return m_common_data.last_reset_role_module_dayid; }
	void SetLastResetRoleModuleDataDayId(unsigned int dayid) { m_common_data.last_reset_role_module_dayid = dayid; }
	unsigned int GetLastResetRoleModuleDataTimestamp() { return m_common_data.last_reset_role_modlue_timestamp; }
	void SetLastResetRoleModuleDataTimestamp(unsigned int timestamp) { m_common_data.last_reset_role_modlue_timestamp = timestamp; }

	unsigned int GetStartTime() { return m_start_time; }

	void OnActivityFinish(int activity_find_type);
	ActivityOpenRecords & GetActivityOpenRecords() { return m_activity_open_record; }

	void SetChallengeFieldKingUserId(int king_userid);
	int GetChallengeFieldKingUserId() { return m_challengefield_king_userid; }

	void SetXianmengzhanMengzhu(int mengzhu_id);
	int GetXianmengzhanMengZhu() { return m_xianmengzhan_mengzhu_id; }

	void SetYiZhanDaoDiKingUserId(int user_id, int rank);
	int GetYiZhanDaoDiKingUserId() { return m_common_data.yizhandaodi_win_user_id; }
	void SendYizhanDaoDiKingUserId(Role *role);

	void SetQunxianlundouSideFirstUser(int side_first_user_list[], int list_len);
	void SendQuanxianLuandouSideFirstUser(Role *role);

	WorldStatusCommonDataParam & GetCommonData() { return m_common_data; }
	void OnXunbao(int xunbao_times);
	void OnUpgradeVipLevel(int vip_level);
	void OnBuyMonthCard();

	void OnSyncGBMenzhuInfo(GuildID guild_id);
	GuildID GetGBMengzhuGuildID() { return m_common_data.guildbattle_mengzhu_guild_id; }

	void OnSyncGCZInfo(int wing_guild, int chengzhu_id);
	int GetGCZWinGuild() { return m_common_data.gcz_win_guild; }
	int GetGCZChengzhuID() { return m_common_data.gcz_chengzhu_id; }
	int GetGCZSeriesWinTimes() { return m_common_data.gcz_series_win; }

	void SendGongChengZhangOwnerInfo(Role *role = NULL);
	void SynActivityTitleInfo(Role *role, int reason);

	void SynOtherTitleInfo(Role *role, int reason);

	int GetCampExistsDiaoXiangNum(int camp);
	int GetCampDiaoXiangStatus(int index);
	void SetCampDiaoXiangStatus(int index, int result);
	void ResetCampDiaoXiangStatus(int camp);

	int GetOpenServerQunxianID() { return m_common_data.open_server_qunxian_uid; }
	int GetOpenServerGuildBattelID() { return m_common_data.open_server_guildbatte_uid; }
	int GetOpenServerGCZID() { return m_common_data.open_server_gongchengzhan_uid; }
	int GetOpenServerTerritoryWarID() { return m_common_data.open_server_territorywar_uid; }

	void SetOpenServerQunxianID(int uid) { m_common_data.open_server_qunxian_uid = uid; }
	void SetOpenServerGuildBattelID(int uid) { m_common_data.open_server_guildbatte_uid = uid; }
	void SetOpenServerGCZID(int uid) { m_common_data.open_server_gongchengzhan_uid = uid; }
	void SetOpenServerTerritoryWarID(int uid) { m_common_data.open_server_territorywar_uid = uid; }

	int GetFamousManID(int famous_type);
	void SetFamousManID(int famous_type, int uid);

	int GetFreeCreateGuildTimes(){return m_common_data.free_create_guild_times;}
	void OnFakeFirstChongzhiSystemMsg();
	
	void AddChestShopRecord(Role *role , ItemID item_id, int chest_shop_type);
	void SendChestShopRecord(Role *role, int chest_shop_type);

	void OnSyncQingyuanCapTop(int male_uid, int female_uid);
	void OnSyncBabyCapTop(int male_uid, int female_uid);
	void OnSyncLittePetCapTop(int male_uid, int female_uid);

	void OnGMNextQuestion();
	void CalcNextQuestionTime();
	void BrocastWorldQuestion(Role *role);
	void OnAnswerWorldQuestion(Role *role, int choose);
	long long GetGoldTurntablePool() { return m_common_data.gold_turntable_pool; }
	void SetGoldTurntablePool(long long gold_turntable_pool) { m_common_data.gold_turntable_pool = gold_turntable_pool; }
	void AddGoldTurntablePool(long long gold_turntable_pool) { m_common_data.gold_turntable_pool += gold_turntable_pool; }

	void GetCrossGuildBattleInfo(CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM]);
	void GetCrossGuildBattleTuanzhangInfo(CrossGuildBattleTuanzhangInfo cross_guildbattle_tuanzhang_info_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM]);
	int GetCrossGuildBattleAverageLevel();
	void SetCrossGuildBattleAverageLevel(int level);
	int GetCrossGuildBattleRewardCalctime();
	void ResetCrossGuildBattleInfo();
	void SetCrossGuildBattleInfo(CrossGuildBattleGuildItem cross_guildbattle_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM]);
	void SetCrossGuildBattleTuanzhangInfo(CrossGuildBattleTuanzhangInfo cross_guildbattle_tuanzhang_info_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM]);
	void SetCrossMiningTopRankUid(Int32 rank, Int32 uid);

	const short GetChannelVipLevelLimit(short channel_type);
	bool GetChannelVipLevelLimit(short *vip_level_list, int list_len);
	bool CmdSetChannelVipLevelLimit(short channel_type, short vip_level);

	int GetFirst3StarPassTuituUid(int chapter);
	int GetFirst3StarPassSuoyaotaUid(int chapter);
	void SetFirst3StarPassTuituUid(int chapter, int uid);
	void SetFirst3StarPassSuoyaotaUid(int chapter, int uid);
	void SetCrossFishingTopRankUid(Int32 rank, Int32 uid);

	int GetAudioChatForbidFlag() { return m_common_data.is_forbid_audio_chat; }
	void CmdSetAudioChatForbidFlag(int audio_chat_forbit_flag) { m_common_data.is_forbid_audio_chat = audio_chat_forbit_flag; }

	void OnCrossSyncWorldStatusInfo(crossgameprotocal::CrossGameWorldStatusInfo *cgwsi);
	const int GetHiddenServerOpenGameDay() { return m_hidden_server_opengame_day; }

	const int GetChatLimitConditionType() { return m_common_data.chat_limit_condition_type; }
	void CmdSetChatLimitConditionType(const int condition_type) { m_common_data.chat_limit_condition_type = condition_type; }

private:
	WorldStatus();
	~WorldStatus();

	bool LoadWorldStatus(long long id_fram);
	void LoadWorldStatusSucc();

	bool SaveWorldStatus();

	void ChangeYizhanDaodiRankUser(int rank, int old_userid, int new_userid);

	int m_data_state; 

	unsigned int m_start_time;							
	int m_world_time;									
	unsigned int m_last_update_dayid;	

	ActivityOpenRecords m_activity_open_record;
	WorldStatusCommonDataParam m_common_data;

	int m_xianmengzhan_mengzhu_id;
	int m_challengefield_king_userid;					// 不存档

	int m_question_id;									// 世界答题-题目id
	int m_question_answer;								// 世界答题-题目答案
	unsigned int m_question_cur_begin;					// 世界答题-当前题开始时间
	unsigned int m_question_cur_end;					// 世界答题-当前题结束时间
	unsigned int m_question_next_begin;					// 世界答题-下一题开始时间
	int m_question_cur_right_num;						// 世界答题-当前回答正确人数
	int m_question_fast_uid[WORLDSTATUS_QUESTION_RECORD_NUM];				// 世界答题-前3名玩家

	CrossGuildBattleParam m_cross_guildbattle_param;

	// hidden gameworld
	std::map<long long, OtherServerWorldStatusInfo> m_other_server_worldstatus_info_map;		// 其他服务器全局信息 --不存档
	int m_hidden_server_opengame_day;				// 隐藏服中的开服天数 战区中开服最早的服的开服天数
};

#endif // __WORLD_STATUS_HPP__

