#ifndef __SCENEMANAGER_H__
#define __SCENEMANAGER_H__

#include <vector>
#include <map>
#include <set>
#include <functional>
#include "inetworkmodule.h"
#include "common/raobjlist.h"
#include "messagehandler.h"
#include "config/scenemanagerconfig.h"
#include "protocal/msgother.h"

namespace Protocol
{
	class SCSystemMsg;
}

class SceneManager;

class World;
class ILogModule;
class RMIRoleSaveBackObject;
class Scene;
class Map;
class Obj;

class SpecialGuildStation;
class SpecialZhuXie;
class SpecialQunXianLuanDou;
class SpecialGongChengZhan;
class SpecialGuildBattleNew;
class SpecialXianMengZhan;
class SpecialCampStation;
class SpecialHunyan;
class SpecialNationalBoss;
class SpecialYiZhanDaoDi;
class SpecialGuildFb;
class SpecialWuXingGuaJi;
class SpecialGuildBoss;
class SpecialYaoShouGuangChang;
class SpecialSuoYaoTa;
class SpecialCrossHotspring;
class SpecialQuestion;
class SpecialTianJiangCaiBao;
class SpecialWangLingExplore;
class SpecialTerritoryWar;
class SpecialCrossXiuluoTower;
class SpecialMillionaire;
class SpecialXingzuoYiji;
class SpecialCrossMultiuserChallenge;
class SpecialShuiJing;
class SpecialCombineServerBoss;
class SpecialCrossTianjiangBoss;
class SpecialCrossShenwuBoss;
class SpecialCrossFishing;
class SpecialCrossMining;

typedef void (SceneManager::*OnCrossGameMsgHandler)(const char *data, int length);

const static int SCENE_MANAGER_RANDOM_GET_ROLE_MAX_COUNT = 16;
const static int COMMON_SCENE_KEY = 1; // 通用场景key，用于所有玩家公用一个场景的情况

struct CrossUserInfo
{
	CrossUserInfo() : uuid(0), camp(0) {}

	long long uuid;
	char camp;
};

typedef std::map<long long, CrossUserInfo> CrossUserMap;
typedef std::map<long long, CrossUserInfo>::iterator CrossUserMapIt;

class SceneManager
{
	struct FBConfig
	{
		ConfigScene config;
		int scene_type;
	};
public:
	SceneManager();
	~SceneManager();

	void SetWorld(World *world) { m_world = world; }
	int GetSceneTypeWithID(int scene_id);

	bool Init(const SceneManagerConfig &scm, int total_server, int server_index);
	bool ReInit(const SceneManagerConfig &scm, int total_server, int server_index);
	void Release();
	
	void OnRecv(const GSNetID &netid, IP userip, const char *data, int length);
	bool OnDisconnect(const GSNetID &netid, SceneIndex *p_scene_index = NULL, ObjID *p_obj_id = NULL);
	void OnGateWayDisconnect(NetID gateway_netid);

	void LogoutAllRole(NetID gateway_netid = (NetID)-1);

	void RoleTimeOut(Scene *scene, Role *role, const char *reason, int param1 = 0);
	void Update(unsigned long intervals);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void RegisterRoleLocal(const GSNetID &netid, SceneIndex sceneid, ObjID obj_id);
	void UnregisterRoleLocal(const GSNetID &netid, const UserID &user_id);

	void Logout(Scene *scene, ObjID obj_id);
	void Logout(const UserID &user_id);

	void OnRoleLogin(Role *role);

	bool GoTo(Role *role, int target_scene_id, int target_scene_key, const Posi &target_pos);
	bool FlyByShoe(Role *role, int target_scene_id, int target_scene_key, int x, int y, int is_auto_buy, int is_force = 0);						// 使用飞鞋飞到某处
	
	bool CreateFB(int fb_scene_id, int fb_scene_key, Scene **scene, bool check_key = true, unsigned int scene_timeout = 0);
	bool DestroyFB(SceneIndex scene_index);
	void DestroyTeamEquipFB(int fb_key, bool real_destroy = false);

	int GetSceneList(int *scene_list, int max_num);
	Scene * GetSceneByIndex(SceneIndex i);
	Scene * GetSceneById(int id, int key);
	bool CheckIsDelayDeleteScene(int scene_id);
	bool CheckIsTeamScene(int scene_id);
	bool CheckIsGuildScene(int scene_id);
	bool CheckIsYaoShouGuangChangScene(int scene_id);
	bool CheckIsSuoYaoTaScene(int scene_id);

	SpecialCampStation * GetCampStationSpecialLogic(int camp_type);
	SpecialGuildStation * GetGuildStationSpecialLogic(GuildID guild_id, bool is_create = false);
	SpecialZhuXie * GetSpecialZhuXie(int fb_key, bool is_create = false);
	SpecialTerritoryWar * GetSpecialTerritoryWar(int fb_key, bool is_create = false);
	SpecialQunXianLuanDou * GetSpecialQunXianLuanDou(int fb_key, bool is_create = false);
	SpecialGongChengZhan * GetSpecialGongChengZhan(int fb_key, bool is_create = false);
	SpecialGuildBattleNew * GetSpecialGuildBattle(int fb_key, bool is_create = false);
	SpecialXianMengZhan * GetSpecialXianMengZhan(int fb_key, bool is_create = false);
	SpecialHunyan * GetSpecialHunyan(int fb_key, bool is_create = false);
	SpecialNationalBoss * GetSpecialNationBoss(int fb_key, bool is_create = false);
	SpecialYiZhanDaoDi * GetSpecialYiZhanDaoDi(int fb_key, bool is_create = false);
	SpecialGuildFb * GetSpecialGuildFb(int fb_key, bool is_create = false);
	SpecialWuXingGuaJi * GetSpecialWuXingGuaJi(int fb_key, bool is_create = false);
	SpecialCrossMultiuserChallenge * GetSpecialCrossMultiuserChallenge(int fb_key, bool is_create = false);
	SpecialGuildBoss * GetSpecialGuildBoss(int scene_id, int fb_key, bool is_create = false);
	SpecialYaoShouGuangChang * GetSpecialYaoShouGuangChang(int fb_key, bool is_create = false);
	SpecialSuoYaoTa * GetSpecialSuoYaoTa(int fb_key, bool is_create = false);
	SpecialShuiJing * GetSpecialShuiJing(int fb_key, bool is_create = false);
	SpecialCrossHotspring * GetSpecialCrossHotspring(int fb_key, bool is_create);
	SpecialTianJiangCaiBao * GetSpecialTianJiangCaiBao(int fb_key, bool is_create = false);
	SpecialWangLingExplore * GetSpecialWangLingExplore(int fb_key, bool is_create = false);
	SpecialCrossXiuluoTower * GetSpecialCrossXiuluoTower(int scene_id, int fb_key, bool is_create = false);
	SpecialMillionaire * GetSpecialMillionaire(int fb_key, bool is_create = false);
	SpecialXingzuoYiji * GetSpecialXingzuoYiji(int fb_key, bool is_create = false);
	SpecialCombineServerBoss * GetSpecialCSABoss(int fb_key, bool is_create = false);
	SpecialCrossTianjiangBoss * GetSpecialCrossTianjiangBoss(int scene_id, int fb_key, bool is_create = false);
	SpecialCrossShenwuBoss * GetSpecialCrossShenwuBoss(int scene_id, int fb_key, bool is_create = false);
	SpecialCrossFishing * GetSpecialCrossFishing(int fb_key, bool is_create);
	SpecialCrossMining * GetSpecialCrossMining(int fb_key, bool is_create);

	bool IsForbidSublock() { return m_is_forbid_sublock; }
	bool IsMicroPcOpen() { return m_is_micro_pc_open; }
	bool IsMonitorAutoForbid() { return m_is_monitor_auto_forbid; }

	int GetNpcScenes(UInt16 npc_id, Scene **scene_array, int max_num);

	// not_find_sendtoL 表示如果找不到该user_id 是否发送给globalserver转发
	bool SendMessageToGameWorld(const UserID &user_id, const char *data, int len, bool not_find_sendtoG = true);
	bool SendToUser(const UserID &user_id, const char *data, int length);
	bool NoticeToUser(const UserID &user_id, int notice_num);
	bool SendToUserByGlobal(const UserID &user_id, const char *data, int length);
	void SendToAllUser(const char *msg, int length, std::function<bool(Role *role)> filter_func = nullptr);
	void SendToVipPhaseUser(const char *msg, int length, int vip_level_min, int vip_level_max);
	
	Obj * GetObj(SceneIndex scene_index, ObjID obj_id);
	Role * GetRole(SceneIndex scene_index, ObjID obj_id);
	Role * GetRole(const UserID &user_id);
	Role * GetRole(GameName role_name);
	bool UserExist(const UserID &user_id);
	
	static bool CreateSystemMsg(Protocol::SCSystemMsg *sm, int *sendlen, const char *msg, int length, int msg_type, int color = 0, int display_pos = 0);
	
	bool SystemMsgToGuild(int guild_id, const char *msg, int length, int msg_type, int color = 0, int display_pos = 0);
	bool SystemMsgToCamp(int camp_type, const char *msg, int length, int msg_type, int color = 0, int display_pos = 0);
	bool SystemMsgThread(const char *msg, int length, int msg_type, int color = 0, int display_pos = 0);
	
	void AddGS(int scene, int index);								// 其他gameserver信息
	void DeleteGS(int scene);
	bool GetGS(int scene, int *index);

	void OnCrossServerRecv(const char *msg, int length);
	void OnChatServerRecv(const char *msg, int length);

	void OnGlobalUserMsg(const char *msg, int length);
	void OnReloadConfig(const char *msg, int length);
	void OnCmdToWorldCount(const char *msg, int length);
	void OnCmdToWorldFbCount(const char *msg, int length);

	void OnSyncGuildInfo(const char *msg, int length);

	void OnSyncWorldLevel(const char *msg, int length);

	void OnForbidSublock(const char *msg, int length);
	void OnForceSetMicroPcFlag(const char *msg, int length);
	void OnForceSetAutoForbid(const char *msg, int length);

	void OnSyncMarryInfo(const char *msg, int length);

	void StartSceneStatusLog();

	void OnSyncActivityStatus(ActivityStatus *as);
	void OnRADayChongzhiRankGiveReward();
	void OnRADayConsumeRankGiveReward();

	void OnRAGoldenPigSendBossState();

	bool RandomGetRoleList(Role *role, Protocol::RoleInfo role_list[Protocol::MAX_RANDOM_ROLE_LIST_NUM], int *get_num);
	int RandomGetRoleList(int role_list[SCENE_MANAGER_RANDOM_GET_ROLE_MAX_COUNT]);
	
	int GetOnlineRoleNum();
	int GetMaxRoleNum();

	void OnCrossUserAdd(int uid);
	void OnDisconnectFromCrossServer();
	CrossUserMap & GetCrossUserMap() { return m_cross_user_map; }

	void OnCrossGuildBattleInfoSync(const char *data, int length);
	void OnCrossGuildBattleGetRankInfoResp(const char *data, int length);

	bool GotoRandomStaticScene(Role *role);
	Scene * GetRandomStaticScene();

protected:
	bool ChangeScene(Scene *scene, ObjID obj_id, int target_scene_id, int target_scene_key, const Posi &target_pos);
	bool ChangeLocalSceneHelper(Scene *old_scene, Role *role, Scene *target_scene, const Posi &target_pos);
	bool CreateScene(const ConfigScene &scene_config, int scene_key, Scene **scene_create, int scene_type, unsigned int scene_timeout, 
		bool timeout_kick);

	void EraseTimeOut();
	void EraseSpeedup();

	bool SaveRole(Role *role, int target_scene_id, const Posi &target_pos, RMIRoleSaveBackObject *rsbo);
	
	int GetSceneIDBySceneType(int scene_type);

	World *m_world;
	unsigned long m_game_time;

	typedef RAObjList<Scene*> SceneList;
	typedef std::map<int, Map*> MapList;

	SceneList m_scene_list;
	MapList m_map_list;

	struct SceneIDKey 
	{
		SceneIDKey() : scene_id(0), scene_key(0) {}
		SceneIDKey(int sid, int skey) : scene_id(sid), scene_key(skey) {}

		int scene_id;
		int scene_key;
		bool operator < (const SceneIDKey &v) const 
		{
			return (scene_id < v.scene_id) || (scene_id == v.scene_id && scene_key < v.scene_key);
		}
	};

	typedef std::map<SceneIDKey, SceneIndex> SceneIDMap;
	SceneIDMap m_sceneidmap;												// 用于映射游戏配置中的sceneid到实际运行时在m_scene_list中的下标

	typedef std::vector<SceneIndex> DestroySceneList;						// 场景的延迟删除
	DestroySceneList m_destroy_scene_list;

	void DestroyScene();

	struct RoleLocal 
	{
		RoleLocal() : scene_index(INVALID_OBJ_ID), obj_id(INVALID_OBJ_ID), last_active_time(0) {}
		RoleLocal(SceneIndex _s, ObjID _u, unsigned long lat) : scene_index(_s), obj_id(_u), last_active_time(lat) {}

		SceneIndex	scene_index;
		ObjID	obj_id;
		unsigned long last_active_time;
	};

	typedef std::map<GSNetID, RoleLocal> NetSceneMap;
	NetSceneMap m_net_to_rolelocal;

protected:
	typedef std::map<UserID, RoleLocal> UIDSceneMap;
	UIDSceneMap m_uid_to_rolelocal;
	
	MessageHandler	m_message_handler;

	typedef std::map<int, FBConfig> FBConfigList;
	FBConfigList m_fb_config_list;

	std::map<int, int> m_scene_id_to_type_map;				// 场景ID对应场景类型（方便查询）
	
	unsigned long m_last_check_timeout;						// 上次检查超时的时间
	unsigned long m_check_timeout_interval;					// 检查timeout的时间间隔
	bool m_check_timeout;									// 是否检查超时
	unsigned long m_heartbeat_dead_time;					// 多长时间后没有心跳则认为该连接死亡 果断地断开
	time_t m_last_chk_speedup_time;							// 上次检查加速时间

	bool m_is_forbid_sublock;								// 是否禁止二级锁
	bool m_is_micro_pc_open;								// 是否开放登陆器任务
	bool m_is_monitor_auto_forbid;							// 是否聊天邮件等出现异常自动封号

protected:
	struct GS
	{
		int index;
	};
	typedef std::map<int, GS> RemoteGSList;
	RemoteGSList m_remote_gs_list;

	CrossUserMap m_cross_user_map;

	/////////////////////////////////////////// 跨服相关 ////////////////////////////////////////////////////////////////////////////
protected:
	OnCrossGameMsgHandler m_on_cross_handler[1024];

	void InitCrossHandler();
	void OnSyncCrossUser(const char *data, int length);
	void OnSaveCrossRoleInfo(const char *data, int length);
	void OnStartCrossAck(const char *msg, int length);
	void OnCrossUserMsg(const char *data, int length);
	void OnCrossAllUserMsg(const char *data, int length);
	void OnCrossSyncActivityStatus(const char *data, int length);
	void OnCrossXiuluoTowerGotoScene(const char *data, int length);
	void OnSyncXiuluotaUserResult(const char *data, int length);
	void OnKickCrossUser(const char *data, int length);
	void OnCrossGetRoleInfoRequest(const char *data, int length);
	void OnCrossHello(const char *data, int length);
	void OnCrossSyncTitleInfo(const char *data, int length);
	void OnCrossGame1V1GotoScene(const char *data, int length);
	void OnSyncCross1v1MatchInfo(const char *msg, int length);

	void OnCrossMultiuserChallengeStartMatch(const char *msg, int length);
	void OnSyncCrossMultiuserChallengeMatchingState(const char *data, int length);
	void OnCrossGameMultiuserChallengeGotoScene(const char *data, int length);
	void OnCrossGlobalMultiuserChallengeScoreRankReward(const char *data, int length);

	void OnCrossGameUpdateCrossRecord(const char *msg, int length);
	void OncrossGameRankWeekRewardCommand(const char *msg, int length);

	void OnCrossTuanzhanGotoScene(const char *data, int length);

	void OnCrossBossCreateBossBroadcast(const char *data, int length);
	void OnCrossBossBossInfoReq(const char *data, int length);

	void OnSyncCrossTeamFBUserInfo(const char *data, int length);

	void OnCrossGameSyncRoleData(const char *msg, int length);
	void OnCrossGameChannelChat(const char *msg, int length);
	void OnCrossGameRankInfoReq(const char *msg, int length);
	void OnCrossActivityGotoScene(const char *data, int length);
	void OnCrossGameSendMailToUser(const char *msg, int length);
	void OnCrossGameSingleChat(const char *msg, int length);

	void OnCrossGuildBattleGetBossInfoResp(const char *data, int length);
	void OnCrossGuildBattleGetMonsterInfoResp(const char *data, int length);
	void OnCrossGuildBattleSpecialTimeNotice(const char *data, int length);

	void OnCrossGameSyncCrossRandActivityData(const char *msg, int length);

	void OnHiddenSyncToGame(const char *msg, int length);

	void OnSyncCrossTianjiangBossInfo(const char *msg, int length);
	void OnGetCrossTianjiangBossStatusInfo(const char *msg, int length);
	void OnSyncCrossShenwuBossInfo(const char *msg, int length);
	void OnGetCrossShenwuBossStatusInfo(const char *msg, int length);
	void OnCrossShenwuBossCanEnterNotice(const char *msg, int length);

	void OnCrossCommonBossInfoChange(const char *msg, int length);
	void OnSyncCrossCommonBossInfoReq(const char *msg, int length);
	void OnSyncCrossCommonBossInfo(const char *msg, int length);
	void OnCrossMiningInfoSync(const char *data, int length);
	void OnCrossFishingInfoSync(const char *data, int length);
	void OnCrossSyncWorldStutsInfo(const char *data, int length);
	void OnCrossForbidRoleTalk(const char *data, int length);
};

#endif

