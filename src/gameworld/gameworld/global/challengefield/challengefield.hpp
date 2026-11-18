#ifndef __CHALLENGE_FIELD_HPP__
#define __CHALLENGE_FIELD_HPP__

#include <map>
#include "servercommon/struct/global/challengeuserparam.hpp"
#include "protocal/msgactivity.hpp"

class GlobalUser;
class ChallengeUser;

class ChallengeUserListParam;

enum CHALLENGE_FIELD_DATA_STATE
{	
	CHALLENGE_FIELD_DATA_STATE_INVALID = 0,						// 初始状态
	CHALLENGE_FIELD_DATA_STATE_LOADING,							// 数据加载中 
	CHALLENGE_FIELD_DATA_STATE_LOAD_FINISH,						// 数据加载完成
	CHALLENGE_FIELD_DATA_STATE_MAX,
};

enum RANDOM_CAPABILITY											// 匹配战力限制倍数
{
	CAPABILITY_MULTIPE_1 = 2,								
	CAPABILITY_MULTIPE_2 = 3,
	CAPABILITY_MULTIPE_3 = 4,
	CAPABILITY_MULTIPE_4 = 5,

	CAPABILITY_NUM = CAPABILITY_MULTIPE_4 - CAPABILITY_MULTIPE_1 + 1,
};


class ChallengeField
{
	friend class RMIInitChallengeUserObjectImpl;

public:
	static ChallengeField & Instance();

	bool OnServerStart();
	void OnServerStop();

	void Init(const ChallengeFieldDataParam &data_param);
	void GetInitParam(ChallengeFieldDataParam *data_param);

	bool IsLoadFinish() const { return (CHALLENGE_FIELD_DATA_STATE_LOAD_FINISH == m_data_state); }

	void Update(unsigned long interval, time_t now_second);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void SetDirty(int rankpos);

	ChallengeUser * GetChallengeUser(const UserID &user_id, int *rankpos = NULL);
	ChallengeUser * GetChallengeUserByPos(int pos);
	ChallengeParam ConstructChallengeParam(Role *role);

	void OnUserLevelChange(Role *role);
	void OnUserLogin(Role *role);
	void OnUserLogout(Role *role);
	void OnSyncChallengeParam(Role *role);
	void OnChallengeResult(UserID sponsor_userid, UserID opponent_userid, bool is_sponsor_win);
	void OnGetChallengeUserInfo(Role *role);
	void OnResetOpponentReq(Role *role);
	void OnFightReq(Role *role, int opponent_idx, bool ignore_rank_pos, int rank_pos, bool buy_join_times);
	void OnBuyJoinTimes(Role *role);
	void OnFetchJifenReq(Role *role, int seq);
	void OnGetRankInfo(Role *role);
	void OnGetLuckyInfo(Role *role);
	void OnFetchGuangHui(Role *role);
	void OnGetOpponentDetailInfo(Role *role, bool is_get_top);
	void OnChallengeFieldBuyBuff(Role *role);
	void RandOpponentHelper(UserID user_id);

	int GetRoleRewardRankPos(int uid);

	void GMSetEmemySelf(Role *role, int percent);

private: 
	ChallengeField();
	~ChallengeField();

	bool LoadChallengeUser(int rank_from);
	void LoadChallengeUserSucc();
	bool InitChallengeUser(const ChallengeUserListParam::ChallengeUserAttr &user_attr);

	void ResizeUserList(int size);
	void GetChangeList(ChallengeUserListParam *p, int rank_begin, int *rank_end) const;
	void ClearDirtyMark(int rank_begin, int rank_end);
	
	void CheckSave(time_t now_second);

	int GetFreeRankPosSlot();
	
	ChallengeUser * CreateChallengeUser(const UserID &user_id, const ChallengeParam &challenge_p);
	void SetChallengeUser(int rankpos, ChallengeUser *challenge_user, bool is_init = false, bool need_reset_opponen = false);

	void OnRankPosChange(UserID user_id, int rank_pos);
	void CheckGiveLuckyReward(time_t now_second);
	void CheckGiveRankReward(time_t now_second);
	void GenrateLuckyRankPos();
	bool randLimitCap(int rand_interval, int begin_pos, int challenge_cap, int& get_pos);

	int m_data_state;

	bool m_is_first;
	
	int m_rankuser_num;
	ChallengeUser **m_rankuser_list;
	bool *m_dirty_mark;
	bool *m_old_state;
	bool m_is_change;

	time_t m_last_save_time;
	
	typedef std::map<UserID, int> RankPosMap;
	typedef std::map<UserID, int>::iterator RankPosMapIt;
	RankPosMap m_rankpos_map;

	ChallengeFieldDataParam m_challenge_field_data;
	time_t m_last_check_give_lucky_reward_timestamp;
	time_t m_last_check_give_rank_reward_timestamp;

	Protocol::SCChallengeFieldRankInfo m_msg_rank_info;
};

#endif // __CHALLENGE_FIELD_HPP__

