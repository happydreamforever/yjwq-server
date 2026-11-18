#ifndef __SPECIAL_HUNYAN_HPP__
#define __SPECIAL_HUNYAN_HPP__

#include <set>
#include <unordered_map>
#include "scene/speciallogic/speciallogic.hpp"
#include "servercommon/marrydef.hpp"
#include "protocal/msgother.h"

enum HUNYAN_STATE_TYPE
{
	HUNYAN_STATE_TYPE_INVALID,

	HUNYAN_STATE_TYPE_STANDBY,						// 婚宴准备中
	HUNYAN_STATE_TYPE_START,						// 婚宴开始中
	HUNYAN_STATE_TYPE_STOP,							// 婚宴已结束

	HUNYAN_STATE_TYPE_MAX,
};

enum HUNYAN_OPERA_TYPE
{
	HUNYAN_OPERA_TYPE_INVALID = 0,	

	HUNYAN_OPERA_TYPE_INVITE,						// 婚宴邀请
	HUNYAN_OPERA_TYPE_HONGBAO,						// 婚宴发红包
	HUNYAN_OPERA_TYPE_HUAYU,						// 浪漫花雨
	HUNYAN_OPERA_TYPE_YANHUA,						// 婚宴燃放烟花
	HUNYAN_OPERA_TYPE_PAOHUAQIU,					// 婚宴抛花球
	HUNYAN_OPERA_TYPE_SAXIANHUA,					// 婚宴撒鲜花
	HUNYAN_OPERA_TYPE_INVITE_INFO,					// 婚宴信息

	HUNYAN_OPERA_TYPE_BAITANG_REQ = 8,				// 请求拜堂
	HUNUAN_OPERA_TYPE_BAITANG_RET,					// 收到拜堂 param1 1:同意 0:拒绝
	HUNYAN_OPERA_TYPE_APPLY,						// 申请参加婚礼
	HUNYAN_OPERA_TYPE_IS_AGREE_APPLY,				// 是否同意请求 param1 目标uid param2 1:同意 0:拒绝
	HUNYAN_GET_BLESS_RECORD_INFO,					// 获取祝福历史
	HUNYAN_GET_APPLICANT_INFO,						// 获取申请者信息
	HUNYAN_GET_WEDDING_INFO,						// 获取婚礼信息
	HUNYAN_GET_WEDDING_ROLE_INFO,					// 获取婚礼个人信息
	HUNYAN_OPERA_APPLICANT_OPERA,					// 申请者操作 param1 目标uid param2 1:同意 0:拒绝
	HUNYAN_OPERA_ANSWER_QUESTION,					// 答题操作 param1 答案id
	HUNYAN_OPERA_GUEST_BLESS,						// 宾客祝福

	HUNYAN_OPERA_TYPE_MAX,	
};

enum HUNYAN_INVITE_TYPE
{
	HUNYAN_INVITE_TYPEID = 0,
	HUNYAN_INVITE_TYPE_All_FRIEND = HUNYAN_INVITE_TYPEID,
	HUNYAN_INVITE_TYPE_FRIEND,
	HUNYAN_INVITE_TYPE_All_GUILD,
	HUNYAN_INVITE_TYPE_GUILD,
	HUNYAN_INVITE_TYPE_MAX,
};

enum HUNYAN_INVITE_LIST_INFO_TYPE
{
	HUNYAN_INVITE_LIST_INFO_ADD = 1,
	HUNYAN_INVITE_LIST_INFO_DEL = 2
};

const static int MAX_YANHUI_INVITE_NUMBER = 150;

class SpecialHunyan : public SpecialLogic
{
public:
	SpecialHunyan(Scene *scene);
	virtual ~SpecialHunyan();

	virtual bool CanDestroy() { return this->HunyanIsStop(); }

	virtual void Update(unsigned long interval, time_t now_second);

	virtual void OnRemoveObj(Obj *obj);
	virtual void OnRoleEnterScene(Role *role);
	virtual void OnRoleLeaveScene(Role *role, bool is_logout);
	virtual bool SpecialCanMountOn(Role *role) { return false; }

	virtual void OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos);
	virtual bool SpecialCanGather(Role *role, GatherObj *gather);

	virtual bool SpecialIsEnemy(Role *role, Obj *obj);
	virtual bool SpecialIsFriend(Role *role, Obj *obj, bool check_alive = true);

	virtual int GetSpecialParam(Role *role);

	void ZhuFuHelper(Role *role, Protocol::CSMarryHunyanBless *mhb);
	void OnHunyanOpera(Role *role, char *msg, int length);								// 婚宴操作
	
	bool HunyanIsStop() { return m_state >= HUNYAN_STATE_TYPE_STOP; }
	void SendHunyanInfo(Role *role, int notify_reason, Role *leave_role = NULL);
	void SendYanhuiInviteInfo(Role *role);

	void GMForceStopHunyan() { this->OnHunyanStop(); }

	bool IsBeInvited(Role *role);
	bool IsMarryUser(int uid, int *user_index);

	int GetYanHuiType() { return m_yanhui_type; }
	void GetMenName(GameName name) { F_STRNCPY(name, m_mem_name, sizeof(GameName)); }
	void GetWomenNmae(GameName name) { F_STRNCPY(name, m_women_name, sizeof(GameName)); }

	int GetGatherByUid(int uid);

	void OnBaiTangReq(Role *role);											// 拜堂请求
	void OnBaiTangRet(Role *role, int is_accept);							// 拜堂回应
	void SendWeddingRoleInfo(Role *role);

	void OnAnswerQuestion(Role *role, int answer_id);						// 答题
	void SendQuestionUserInfo(Role *role);									// 答题个人信息
	void SendQuestionRankInfo(Role *role = nullptr);						// 答题排行信息
	void UpdateQuestionScoreRank(Role *role, const int total_score);		// 更新答题排行榜

	bool GuestBlessHelper(Role *role, char *msg, int length);				// 宾客祝福
	void SendBlessRecordInfo(Role *role);

	void SendCurWeddingAllInfo(Role *role);
	int GetCurWeddingSeq();													// 获取当前婚宴活动场数索引

	bool IsCanEnterHunYanSence(Role *role);						// 判断是否能进入副本(OnJoinHunyan)

	void OnHunyanStandBy();
	void OnHunyanStart();
	void OnHunyanStop();

protected:
	
	void PackHunYanInfo(Protocol::SCHunyanInfo *hi, Role *role = NULL);

	void InviteFriendHelper(Role *role);
	void InviteFriendByUid(Role *role, int invited_uid);
	void InviteGuildMemberHelper(Role *role);
	void InviteGuildMemberByUid(Role *role, int invited_uid);
	bool GiveHongbaoHelper(Role *role);
	bool HuaYuHelper(Role *role);

	bool SaXianHuaHelper(Role *role);
	bool PaoHuaQiuHelper(Role *role);
	bool YanHuaHelper(Role *role);
	void SendRoleYanhuaInfo(Role *role);
	void NotifySystemMsg(char *str_buff, int str_len, int notice_type);

	void SendPaoHuaQiuTs(Role * role);
	void CheckPaoHuaQiu();

	int m_state;
	int m_yanhui_type;
	GameName m_mem_name;
	GameName m_women_name;

	char m_is_first_role_enter;
	char m_is_first_gold_yanhui;

	unsigned int m_next_state_time;

	unsigned int m_paohuoqiu_timestmp;
	int m_paohuoqiu_times;

	Protocol::HunyanMarryUserInfo m_marryuser_list[Protocol::HUNYAN_MARRY_USER_COUNT];

	std::map<int, int> m_yanhua_num_map;
	std::map<int, int> m_gathar_num_map;
	std::map<int, int> m_paohuaqiu_num_map;
	std::map<int, int> m_zhufu_num_map;
	std::map<int, int> m_saxianhua_num_map;
	std::set<int> m_invited_role_set;
	std::set<int> m_enter_role_set;
	std::map<int, std::set<ObjID> > m_role_gather_record;

	std::map<int, int> m_guest_bless_num_map;

	std::unordered_map<int, HunYanUserInfo> m_user_info_map;
	std::vector<HunyanQuestionRankUserInfo> m_question_rank_vec;

	int m_cur_wedding_seq;												// 当前婚宴场次索引
	char m_is_bai_tang;													// 是否拜堂
	unsigned int m_baitang_end_time;									// 拜堂结束时间戳
	std::map<int, long long> m_wedding_role_exp_map;					// 所有玩家挂机经验记录

	WeddingBlessingRecordInfo m_bless_record_info;						// 玩家祝福记录

};

#endif // __SPECIAL_HUNYAN_HPP__




