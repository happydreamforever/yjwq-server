#ifndef __SPECIAL_GUILD_BATTLE_NEW_HPP__
#define __SPECIAL_GUILD_BATTLE_NEW_HPP__

#include "scene/speciallogic/speciallogic.hpp"
#include "protocal/msgactivity.hpp"
#include "servercommon/activitydef.hpp"
#include <map>
#include <vector>

class SpecialGuildBattleNew : public SpecialLogic
{
public:

	// 据点
	struct PointItem
	{
		PointItem() : hold_guild_id(0), is_live(false), boss_id(0), realive_pos(0, 0), blood(0), max_blood(0), boss_notice_lasttime(0), last_warning_attack_time(0),
			has_be_hit_broadcast_flag(0), low_hp_broadcast_flag(0)
		{}

		int hold_guild_id;
		bool is_live;
		int boss_id;
		Posi realive_pos;
		int blood;
		int max_blood;
		int boss_notice_lasttime;
		unsigned int last_warning_attack_time;
		int has_be_hit_broadcast_flag;
		int low_hp_broadcast_flag;
	};

	// 参与仙盟
	struct GuildItem
	{
		GuildItem() : guild_id(0), guild_credit(0), credit_change_time(0), is_hold_big_point(0) {}

		bool Invalid() { return 0 == guild_id; }

		int guild_id;
		int guild_credit;
		unsigned int credit_change_time;
		int is_hold_big_point;
	};

	//参与者
	struct JoinerItem
	{
		JoinerItem () 
		{
			this->Reset();
		}

		void Reset()
		{
			uid = 0;
			guild_id = 0;
			kill_role_num = 0;
			assist = 0;
			history_get_person_credit = 0;
			personal_credit_reward_flag = 0;
			fetch_last_personal_reward_index = 0;
			lianzhan = 0;
			is_addhudun = false;
			sos_times = 0;
		}

		bool IsFetchPersonalCreditReward(int reward_index)
		{
			return 0 != (personal_credit_reward_flag & (1 << reward_index)); 
		}

		void SetFetchPersonalRewardFlag(int reward_index) 
		{
			personal_credit_reward_flag |= (1 << reward_index); 
		}

		int uid;
		GuildID guild_id;
		int kill_role_num;
		int assist;
		int history_get_person_credit;
		int personal_credit_reward_flag;
		int lianzhan;
		short fetch_last_personal_reward_index;
		bool is_addhudun;
		char sos_times;
		std::map<UserID, time_t> hurt_map;												// 伤害我的 用户列表	
	};

	SpecialGuildBattleNew(Scene *scene);
	virtual ~SpecialGuildBattleNew();

	void OnActivityStatusChange(int status);

	virtual bool CanDestroy();
	virtual void Update(unsigned long interval, time_t now_second);

	void CheckBornPointBoss(time_t now_second);

	virtual bool SpecialCanMountOn(Role *role) { return false; }

	virtual void OnRoleEnterScene(Role *role);
	virtual void OnRoleLeaveScene(Role *role, bool is_logout);

	virtual void OnCharacterDie(Character *dead, ObjID killer_id);

	virtual bool SpecialRelive(Role *role, int realive_type);
	virtual bool SpecialIsEnemy(Role *role, Obj *obj);

	virtual void OnAttackCalcHurt(Character *cha, ObjID enemy_id, int &delta_hp);
	virtual void OnAttack(Character *cha, ObjID enemy_id, int delta_hp);
	virtual void OnHurtOther(Character *cha, Character *target);
	virtual void PointBossNotice();
	bool OnSosCost(Protocol::CSSendGuildSosReq *, Role *role);

	GuildItem * GetGuildItem(GuildID guild_id);
	JoinerItem * GetJoinerItem(int uid);
	PointItem * GetPointItemByPos(Posi pos);
	PointItem * GetPointItemByIndex(int index);

	void OnAddHuDun(Role *role);

protected:

	enum WARNING_TPYE
	{
		WARNING_TPYE_ATTACK = 0,
		WARNING_TPYE_HP = 1,
	};

	void OnActivityStandby();
	void OnActivityStart();
	void OnActivityClose();

	int FindGuildRank(GuildID guild_id);

	void CalcRewardOnActClose();

	void SyncGlobalInfoToAll();
	void SyncGlobalInfo(Role *role);
	void SyncRoleInfo(Role *role);
	void NotifySystemMsg(char *str_buff, int str_len, int notice_type);

	void ClearSpeedEffect(Role *role);

	void CheckPersonalScoreReward(Role *role);

	void SendLuckyInfoToUser(Role *role = NULL);
	void GaveLuckyItemToUser();

	int GetBestKiller();
	void CheckLianZhanNotice(Role *kill_role, Role *dead_role, bool is_assist = false);
	void CalcGuildRank();
	void AddGuildScore();

	void NotifyWarning(int warning_type, int guild_id, int warning_percent);
	void OnFlagMonsterBeAttacked(PointItem *point_item, Monster *monster);

	std::map<int, GuildItem *> m_guild_map;
	std::map<int, JoinerItem *> m_joiner_map;
	std::map<int, PointItem *> m_point_map;
	std::vector<GuildItem *> m_guild_rank_vec;
	std::vector<JoinerItem *> m_person_rank_vec;

	bool m_is_finish;
	bool m_credit_is_change;
	unsigned int m_next_calc_time;
	unsigned int m_last_first_guild_broadcast_time;
	unsigned int m_last_add_guild_score_time;

	unsigned int m_last_warning_attack_time[GUILD_BATTLE_NEW_POINT_NUM];

	Protocol::SCGBLuckyRewardInfo m_luck;
};

#endif // __SPECIAL_GUILD_BATTLE_NEWA_HPP__
