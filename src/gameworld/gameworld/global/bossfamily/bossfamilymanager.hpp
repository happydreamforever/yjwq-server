#ifndef _BOSSFAMILYMANAGER_HPP_
#define _BOSSFAMILYMANAGER_HPP_

#include "bossfamilyconfig.hpp"
#include <map>
#include <unordered_map>
#include "protocal/msgfb.h"
#include <vector>
#include "servercommon/struct/global/worldstatusparam.hpp"

class Role;

const static int KILLER_LIST_MAX_COUNT = 5;

namespace crossgameprotocal
{
	struct CrossGameCrossCommonBossInfoChange;
	struct CrossGameSyncCrossCommonBossInfo;
}

class BossFamilyManager
{
public:

	enum ENBOSSSTATUS
	{
		ENBOSSSTATUS_NONEXIST = 0,										// 不存在
		ENBOSSSTATUS_EXIST,												// 存在
	};

	struct KillerInfo
	{
		KillerInfo() :killer_uid(0), killier_time(0)
		{
			memset(killer_name, 0, sizeof(killer_name));
		}

		int killer_uid;
		unsigned int killier_time;
		GameName killer_name;
	};

	struct BossInfo
	{
		BossInfo() : boss_id(0), scene_id(0), born_pos(0, 0), next_refresh_time(0), boss_status(0),refresh_interval(0),
			begin_refresh_time(0), end_refresh_time(0), seq(0), boss_shield_status(0), tombstone_gather_disappear_timestamp(0), tombstone_gather_remain_times(0)
		{
		}

		int boss_id;
		int scene_id;
		Posi born_pos;
		unsigned int next_refresh_time;
		short boss_status;
		unsigned int refresh_interval;
		int begin_refresh_time;
		int end_refresh_time;
		int seq;
		int boss_shield_status;
		unsigned int tombstone_gather_disappear_timestamp;		// 墓碑消失时间戳
		int tombstone_gather_remain_times;						// 墓碑采集剩余次数

		KillerInfo killer_info_list[KILLER_LIST_MAX_COUNT];
	};

	struct BossHurtInfo
	{
		bool operator()(const BossHurtInfo &l_hurt_info, const BossHurtInfo &r_hurt_info)
		{
			return l_hurt_info.hurt > r_hurt_info.hurt;
		}

		BossHurtInfo() : uid(0), hurt(0)
		{
			memset(name, 0, sizeof(name));
		}

		int uid;
		int hurt;
		GameName name;
	};

	struct BossHurtRankInfo
	{
		BossHurtRankInfo() : rank_data_dirty_flag(0) {}

		int rank_data_dirty_flag;
		std::vector<BossHurtInfo> hurt_info_list;
	};

	struct MonsterInfo
	{
		MonsterInfo() : monster_id(0), scene_id(0), born_pos(0, 0), next_refresh_time(0), monster_status(0), refresh_interval(0),
			begin_refresh_time(0), end_refresh_time(0), seq(0), is_great_monster(0)
		{
		}

		int monster_id;
		int scene_id;
		Posi born_pos;
		unsigned int next_refresh_time;
		short monster_status;
		unsigned int refresh_interval;
		int begin_refresh_time;
		int end_refresh_time;
		int seq;
		bool is_great_monster;
	};

	struct PerciousMonster
	{
		PerciousMonster() : monster_type(0), refresh_interval(0)
		{}

		enum PERCIOUS_MONSTER_TYPE
		{
			TYPE_BOSS = 0,
			TYPE_COMMON_MONSTER,

			TYPE_MAX,
		};

		int monster_type;
		int refresh_interval;
	};

	struct FamilyBossInfo
	{
		FamilyBossInfo()
		{
			boss_info_map.clear();
		}

		std::map<int, BossInfo> boss_info_map;
	};

	struct CrossGatherInfo
	{
		CrossGatherInfo() : scene_id(0), gather_id(0), status(0), refresh_interval(0), next_refresh_timestamp(0) {}

		int scene_id;
		unsigned short gather_id;
		short status;
		int refresh_interval;
		unsigned int next_refresh_timestamp;
		Posi pos;
	};

	struct MikuBossInfo
	{
		MikuBossInfo()
		{
			boss_info_map.clear();
		}

		std::map<int, BossInfo> boss_info_map;
	};

	struct DabaoBossInfo
	{
		DabaoBossInfo()
		{
			next_notice_time = 0;
			scene_id = 0;
			boss_info_map.clear();
		}

		unsigned int next_notice_time;
		int scene_id;
		std::map<int, BossInfo> boss_info_map;
	};

	struct MikuMonsterInfo
	{
		MikuMonsterInfo()
		{
			monster_info_map.clear();
		}

		std::map<int, MonsterInfo> monster_info_map;
	};

	struct ActiveBossInfo
	{
		ActiveBossInfo()
		{
			boss_info_map.clear();
			hurt_rank_info_map.clear();
		}

		std::map<int, BossInfo> boss_info_map;
		std::map<int, BossHurtRankInfo> hurt_rank_info_map;
	};

	struct XianjieBossInfo
	{
		XianjieBossInfo() : scene_id(0)
		{
			boss_info_map.clear();
		}

		int scene_id;

		std::map<int, BossInfo> boss_info_map;
	};

	struct PreciousGatherInfo
	{
		PreciousGatherInfo() : is_exist(0), next_refresh_time(0), pos(0, 0)
		{}

		char is_exist;
		unsigned int next_refresh_time;
		Posi pos;
	};

	struct WeekendEquipBossInfo
	{
		struct BossInfo
		{
			enum WEEKENDEQUIPBOSS_STATUS
			{
				WEEKENDEQUIPBOSS_NOT_EXIT,
				WEEKENDEQUIPBOSS_EXIT,
			};

			BossInfo() : pos(0, 0)
			{ 
			}

			BossInfo(Monster *monster, int monster_id, int status, const Posi &pos_i):
				boss_monster(monster), boss_id(monster_id), boss_status(status), pos(pos_i)
			{
			}

			Monster *boss_monster = nullptr;
			int boss_id = 0;
			int boss_status = WEEKENDEQUIPBOSS_NOT_EXIT;
			Posi pos;
		};

		int scene_id = 0;
		int next_refresh_time = 0;
		std::vector<BossInfo> boss_vec;
	};

	static BossFamilyManager &Instance();

	void Init(const BossSpecialRefreshParam &param);
	void GetInitParam(BossSpecialRefreshParam *param);

	void OnRoleLogin(Role *role);

	void OnServerStart();
	void OnStopServer();

	void GMRefreshFamilyBossNow();
	void GMRefreshMikuBossNow();
	void GMRefreshXianjieBossNow();
	void GMRefreshPreciousBossNow();

	void Update(unsigned long interval, time_t now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void MonsterDie(Role* killer, Monster *monster);
	void HiddenServerMonsterDie(Role *killer, Monster *monster);
	void OnDabaoMonsterDie(Monster *monster, Role *role);
	void OnXianjieMonsterDie(Monster *monster, Role *role);
	void OnActiveMonsterDie(Monster *monster, Role *role);
	void OnMikuMonsterDie(Monster *monster, Role *killer_role);
	void OnAttack(Role *attacker, Monster *monster, int &delta_hp);

	bool CanFlyByShoe(Role *role, int target_scene_id);
	//void CheckDabaoBossTime(Role *role);

	void OnEnterBossFamily(Role *role, Protocol::CSEnterBossFamily *msg);
	void OnGetBossInfoReq(Role *role, int enter_type);
	void OnFamilyBossInfoReq(Role *role);
	void OnMikuBossInfoReq(Role *role);
	void OnDabaoBossInfoReq(Role *role);
	void OnActiveBossInfoReq(Role *role);
	void OnXianjieBossInfoReq(Role *role);
	void OnGuajiBossInfoReq(Role *role);
	void OnBossKillerInfoReq(Role *role, int boss_type, int boss_id, int scene_id);
	void OnFollowBossReq(Role *role, int boss_type, int boss_id, int scene_id);
	void OnUnFollowBossReq(Role *role, int boss_type, int boss_id, int scene_id);
	void OnBossFamilyBuyGatherTimes(Role *role);
	void OnEnterActiveBossScene(Role *role, int scene_id);

	void SendDabaoBossInfo(Role *role);
	void SendXianjieAllBossInfo(Role *role);
	void SendActiveBossInfo(Role *role);
	void SendFamilyBossInfo(Role *role, int scene_id = 0);
	void SendMikuBossInfo(Role *role,int scene_id = 0);
	void SendMikuMonsterInfo(Role *role, int scene_id = 0);
	void SendFamilyBossInfoToAll(int scene_id);
	void SendMikuBossInfoToAll(int scene_id);
	void SendMikuMonsterInfoToAll(int scene_id);
	void SendBossRoleInfo(Role *role);
	void SendDabaoBossNextFlushInfo(Role *role, int scene_id = 0);
	void SendActiveBossNextFlushInfo(Role *role, int scene_id = 0);
	void SendBossInfoToAllGateway(BossInfo boss_info, int boss_type, int killer_uid = 0);
	void SendBossKillerList(Role *role, BossInfo boss_info);

	void OnBossFamilyOperate(Role *role, int operate_type);

	void RecalcMikuFlushTime();
	void RecalcMikuOnBossFlushTime(int boss_id);

	void OnPreciousMonsterDie(Monster *monster, Role *role);
	void SendPreciousBossInfoToAll();
	void SendPreciousBossInfo(Role *role);
	void SendPreciousBossPosInfo(Role *role, int param, int param_2);
	void SendXianjieBossPosInfo(Role *role, int boss_id);
	void SendPreciousBossTaskInfo(Role *role);
	void OnPreciousBossGather(Role *role, int gather_id, const Posi &gather_pos);
	void OnGather(Role *role, ObjID gather_objid, int gather_id, const Posi &gather_pos);
	bool IsInForbidPkArea(Role *role);
	void PreciousBossRewardHelper(Role *role, int reward_param, bool is_skip = false);

	void OnBabyBossOperate(Role *role, int operate_type, int param_0, int param_1);
	void OnEnterBabyBoss(Role *role, int scene_id, unsigned short boss_id);
	void OnLeaveBabyBossReq(Role *role);
	void SendBabyBossRoleInfo(Role *role);
	void SendAllBabyBossInfo(Role *role);

	// cross boss
	void OnCrossCommonBossInfoChange(crossgameprotocal::CrossGameCrossCommonBossInfoChange *sccbi);
	void UpdateBossKillerInfo(BossInfo *boss_info, KillerInfo *killer_info);
	void UpdateBossKillerInfo(BossInfo *boss_info, Role *killer);
	void OnCrossCommonBossInfoSyncReq(NetID net_id);
	void OnSyncCrossCommonBossInfo(crossgameprotocal::CrossGameSyncCrossCommonBossInfo *sccbi);

	// 周末boss
	bool IsWeekendEquipBossScene(int scene_id);
	void SendWeekendEquipBossInfo(Role *role = nullptr);
	void OnWeekendEquipBossDie(Monster *monster, Role *role);

private:
	BossFamilyManager();
	~BossFamilyManager();

	void RefreshAllFamilyBoss();
	void RefreshAllMikuBoss();
	
	void RefreshOneFamilyBoss(BossInfo &family_boss);
	void RefreshOneMikuBoss(BossInfo &miku_boss);
	void RefreshOneDabaoBoss(BossInfo &dabao_boss);
	void RefreshOneXianjieBoss(BossInfo &xianjie_boss);
	void RefreshMikuMonster(MonsterInfo &miku_monster);
	void RefreshOneActiveBoss(BossInfo &dabao_boss);
	void RefreshWeekendEquipBoss();

	void CheckKickOutDabao(int scene_id, time_t now_second);
	void CheckKickOutActive(int scene_id, time_t now_second);

	void CheckRefreshWeekendEquipBoss(time_t now_second);
	void UpdateWeekendBossNextRefreshTime(time_t now_second);

	void UpdateMikuBossRefreshInterval();

	BossSpecialRefreshParam m_special_refresh_param;

	void RefreshOnePreciousBoss(BossInfo &precious_boss);
	void RefreshPreciousMonster(MonsterInfo& precious_monster);
	void PreciousBossRefreshGather(PreciousGatherInfo &gather_info);
	void PreciousBossTeamRewardHelper(Role *role, int reward_param);
	void PreciousBossTaskHelper(Role *role, int task_param, bool is_team_task = false);
	Posi PreciousBossPosHelper(int type);
	void AddPreciousBossPos(int pos_type, const Posi &pos);

	void OnBossFamilyBossDieGenerateGather(Role *killer, Monster *monster);
	void OnGatherBossFamilyTombStone(Role *role, ObjID gather_objid, int gather_id, const Posi &gather_pos);

	void OnMikuBossDieCheckGiveJoinReward(Role *killer_role, Monster *monster);

	void OnAttackActiveBoss(Role *attacker, Monster *monster, int &delta_hp);
	void SendBossHurtRankInfo(Monster *monster, Role *role = nullptr);

	unsigned int m_next_refresh_time;
	unsigned int m_refresh_interval;
	int m_kill_mikuboss_add_weary;
	unsigned int m_dabao_kick_delay_time;
	unsigned int m_active_kick_delay_time;
	bool m_is_init_precious_boss;
	
	typedef std::map<int, FamilyBossInfo> BossFamilyBossMap;
	typedef std::map<int, FamilyBossInfo>::iterator BossFamilyBossMapIt;

	typedef std::unordered_map<int, CrossGatherInfo> CrossGatherInfoMap;
	
	typedef std::map<int, MikuBossInfo> MikuBossMap;
	typedef std::map<int, MikuBossInfo>::iterator MikuBossMapIt;

	typedef std::map<int, DabaoBossInfo> DabaoBossMap;
	typedef std::map<int, DabaoBossInfo>::iterator DabaoBossMapIt;

	typedef std::map<int, ActiveBossInfo> ActiveBossMap;
	typedef std::map<int, ActiveBossInfo>::iterator ActiveBossMapIt;

	typedef std::map<int, MikuMonsterInfo> MikuMonsterMap;
	typedef std::map<int, MikuMonsterInfo>::iterator MikuMonsterMapIt;

	typedef std::vector<MonsterInfo> PreciousMonsterInfoVector;
	typedef std::vector<MonsterInfo>::iterator PreciousMonsterInfoVectorIt;

	typedef std::map<int, XianjieBossInfo> XianjieBossMap;
	typedef std::map<int, XianjieBossInfo>::iterator XianjieBossMapIt;
	
	typedef std::set<int> XianjieBossHurtSet;
	typedef std::map<int, XianjieBossHurtSet> XianjieBossAllBossHurtMap;

	BossFamilyBossMap m_familyboss_info_map;
	MikuBossMap m_mikuboss_info_map;
	DabaoBossMap m_dabaoboss_info_map;
	ActiveBossMap m_activeboss_info_map;
	MikuMonsterMap m_miku_monster_info_map;
	XianjieBossMap m_xianjie_sceneinfo_map;

	std::map<int, int> m_miku_monster_num;

	std::set<long long> m_familyboss_set;
	std::set<long long> m_mikuboss_set;

	XianjieBossAllBossHurtMap m_xianjie_boss_hurt_user_map;

	//秘藏boss
	std::map<int, BossInfo> m_precious_boss_info_map;

	std::map<ObjID, MonsterInfo> m_precious_monster_map;
	std::vector<MonsterInfo> m_refresh_precious_monster_vec;

	std::vector<PreciousGatherInfo> m_precious_gather_vec;
	std::map<int, std::vector<Posi> > m_precious_pos_pool;

	// cross boss
	BossFamilyBossMap m_cross_familyboss_info_map;
	std::unordered_map<int, CrossGatherInfoMap> m_cross_gather_info_map;			// 跨服场景采集物信息 
	MikuBossMap m_cross_mikuboss_info_map;

	// 周末野外boss（装备boss）
	WeekendEquipBossInfo m_weekend_equip_boss_info;
};

#endif
