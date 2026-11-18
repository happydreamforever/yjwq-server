#ifndef __QING_YUAN_HPP__
#define __QING_YUAN_HPP__

#include "servercommon/qingyuandef.hpp"
#include "obj/character/attribute.hpp"

struct RoleCrossGlobalData;
class Role;
class ItemGridData;

enum QINGYUAN_SHICI_TYPE
{
	SHICI_INVALID = 0,

	SHICI_ONE,
	SHICI_TWO,
	SHICI_THREE,

	SHICI_MAX,
};

enum QINGYUAN_MARRY_TYPE
{
	MARRY_INVALID = -1,

	MARRY_COMMON,
	MARRY_MIDDLE,
	MARRY_TOP_GRADE,

	MARRY_MAX,
};

class Qingyuan
{
public:
	Qingyuan();
	~Qingyuan();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const QingyuanParam &qy_param);
	void GetInitParam(QingyuanParam *qy_param);

	void Update(unsigned int second);

	void MarryReq(int marry_type, int target_uid);
	void MarryRet(int marry_type, int req_uid, bool is_accept);

	void MarryNotice(Role * marry_target);
	void SendMarryZhuhe(int uid, int type);
	
	void DivorceReq(int is_forced_divorce);
	void DivorceRet(int req_uid, bool is_accept);
	void OnDivorce(unsigned int divorce_time);

	void SetHunyanFBOpenStatue(int is_open);		//宴会和婚宴
	bool IsHunyanFBAlreadyOpen() { return (0 != m_param.is_hunyan_fb_already_open); }
	bool CanJoinHunyanFB();

	void BuyFBTimesReq();
	bool CanJoinFB(bool is_leader);
	void SendBaseFBInfo();

	void AddEnterTimes() { ++ m_param.join_fb_times; }
	int GetQingyuanValue() { return m_param.qingyuan_value; }
	void AddQingyuanValue(int add_value = 1);

	bool IsSkipFBWaves() { return 0 != m_param.is_skip_fb_waves; }
	void SetSkipFBWaves(bool is_skip);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	void QueryMateQingyuanValue();

	void GMResetHunyan();

	int PutOn(const ItemDataWrapper &item_wrapper);
	int TakeOff();
	bool HunjieEquipUpLevel(ItemID stuff_id, short repeat_times, bool is_auto_buy);
	void AddUpLevelExp(int add_val);
	void SendHunjieEquipInfo();

	void CoupleHaloUse(int halo_type);
	void UplevelCoupleHalo(int halo_type, bool is_auto_buy = false);

	bool IsInCoupleHaloEffect() { return m_is_in_couple_halo_effect; }
	
	int GetBlessDays() { return m_param.bless_days; }
	void SetBlessDays(int days) { m_param.bless_days = days; }
	void FetchBlessReward();
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void AddBlessDays();													//购买祝福天数
	void SendBlessInfo();

	//bool IsHunyan() { return 0 == m_param.is_first_diamond_yanhui; } // 以前是第一次进入钻石婚宴是免费，并且要同时拉伴侣进副本的，现在不需要了。
	bool IsFirstDiamondHunyan() { return false; }
	void SetHunyanFlag(int flag) { m_param.is_first_diamond_yanhui = (char)flag; }

	int GetMaxGetDiamonds() { return m_param.today_yanhui_get_diamonds; }
	int GetMaxGetExps() { return m_param.today_yanhui_get_exps; }
	int GetMaxGetHunjieStuffs() { return m_param.today_yanhui_get_hunjie_stuffs; }
	int GetMaxGetOtherStuffs() { return m_param.today_yanhui_get_other_stuffs; }
	int GetMaxGetGatherDayMaxStuffs() { return m_param.today_hunyan_gather_day_max_stuff_num; }
	int GetTodayTuodanTimes() { return m_param.today_tuodan_times; }
	int GetTodayHunyanJoinTimes(){ return m_param.today_hunyan_join_times; }
	int GetTodaySaxianhuaTimes() { return m_param.today_saxianhua_times; }
	int GetMaxBeZhufuMaxStuffs() { return m_param.today_hunyan_be_zhufu_max_stuff_num; }
	int GetMaxZhufuMaxStuffs() { return m_param.today_hunyan_zhufu_max_stuff_num; }

	void AddMaxGetDiamonds(int number) { m_param.today_yanhui_get_diamonds += number; }
	void AddMaxGetExps(int number) { m_param.today_yanhui_get_exps += number; }
	void AddMaxGetHunjieStuffs(int number) { m_param.today_yanhui_get_hunjie_stuffs += number; }
	void AddMaxGetOtherStuffs(int number) { m_param.today_yanhui_get_other_stuffs += number; }
	void AddMaxGetGatherDayMaxStuffs(int number) { m_param.today_hunyan_gather_day_max_stuff_num += number; }
	void AddTodayTuodanTimes() { m_param.today_tuodan_times ++; }
	void AddTodayHunyanJoinTimes(){ m_param.today_hunyan_join_times ++; }
	void AddTodaySaxianhuaTimes(){ m_param.today_saxianhua_times ++; }
	void AddMaxBeZhufuMaxStuffs(int number) { m_param.today_hunyan_be_zhufu_max_stuff_num += number; }
	void AddMaxZhufuMaxStuffs(int number) { m_param.today_hunyan_zhufu_max_stuff_num += number; }

	void SetOpenHunyanFB(int flag) { m_param.is_hunyan_fb_open = flag; }
	int GetOpenHunyanFB() {  return m_param.is_hunyan_fb_open; }

	void SetYanhuiFBType(int type) { m_param.yanhui_fb_type = type; }
	int GetYanhuiFBType() {  return m_param.yanhui_fb_type; }
	void SetYanHuiFBKey(int fb_key) { m_param.yanhui_fb_key = fb_key; }
	
	int GetMarryCount() {  return m_param.marry_count; }
	void AddMarryCount() { m_param.marry_count++; }

	int GetHunjieStarLevel();

	void SendYanhuiFBKey();

	QingyuanParam GetQingyuanParam(){return m_param;}

	void SetMarrReqUid(int uid){m_param.marry_req_uid = uid;}
	
	void GiveMarryReward(int hunli_type);

	char GetTodayHunyanTimes () { return m_param.today_hunyan_open_times; }
	void AddTodayHunyanTimes() { m_param.today_hunyan_open_times ++; }
	void SetCanHunyanOpen(char flag = 1) { m_param.can_open_hunyan = flag; }
	void SendMarryInfo();
	void OnRoleLogin();
	
	void SendQingYuanShengDiInfo();
	void ResetQingYuanShengDi(bool is_init = false);
	void OnQingYuanShengDiFecthTaskReward(int task_index);
	void OnQingYuanShengDiFecthOtherReward();
	void OnQingYuanShengDiKillMonster(int task_type, int monster_id);
	void OnQingYuanShengDiGether(int gather_id);
	void OnQingYuanShengDiSkipTask();

	//-------------------------------------------------------------------------------------------
	// 预约婚宴相关逻辑
	void QingYuanOperaReq(int opera_type, int param1, int param2);	// 新婚宴操作请求
	void MakeAnAppointmantMarryTimeReq(int seq, int hunyan_type);	// 向伴侣确认预约时间及类型
	void AppointmantMarryTimeRet(int seq, int is_agree);			// 伴侣预约时间确认回应（回应后消耗）
	bool IsValidYuyueSeq(char seq);
	void WeddingInviteGuest(int uid);								// 邀请宾客
	void WeddingRemoveGuest(int uid);								// 将宾客从邀请名单中移除
	void BuyWeddingInviteGuestNum();								// 购买邀请宾客上限

	void SendWeddingYuYueInfo();
	void SendWeddingRoleInfo(bool is_popup = false);
	void SendWeddingYuYueFlag();
	void SendQingyuanLoverInfo();

	char GetHunyanType() { return m_param.hunyan_type; }
	void SetHunyanType(char hunyan_type) { m_param.hunyan_type = hunyan_type; }

	char GetHunyanMarryType() { return m_param.marry_type; }
	void SetHunyanMarryType(char marry_type) { m_param.marry_type = marry_type; }				// 设置结婚类型(婚宴开启播放特效用)

	void OnQingyuanOpe(int ope_type, int param);
	bool ChoseShici(int shici_type);
	void OnPressFinger();													// 按手印(此处是真正的消耗)
	void SyncHaloType(int halo_type);
	void SendMarryOpeRet(Role* role, int ret_type, int ret_val);
	void ResetAllData();
	void SetLoverId(int role_id) { m_lover_id = role_id; }
	void SetMarryReqId(int role_id) { m_marry_req_id = role_id; }
	void SetMarryType(int marry_type) { m_marry_type = marry_type; }
	void SetShiciType(int shici_type) { m_shici_type = shici_type; }
	bool IsSureMarry() { return m_is_sure; }

	void SetTodayMarryReqStauts(char is_succ) { m_param.is_today_marry_req_succ = is_succ; }
	void SetCurMarryStauts(int cur_stauts) { m_param.cur_marry_stauts = cur_stauts; }
	void SetIsHaveHunYanTimes(char is_have_times) { m_param.is_have_hunyan_times = is_have_times; }
	void SetWeddingYuYueSeq(char seq) { m_param.wedding_yuyue_seq = seq; }
	void SetWeddingIndex(int index) { m_param.wedding_index = index; }		// 设置全服结婚第几场

	void OnBuyTimeLimitGift();												// 购买限时礼包
	void SendTimeLimitGiftInfo();											// 限时礼包信息

	void OnBuyMarryTypeGift(int marry_type);

private:
	void CheckCoupleHaloEffect(unsigned int now_second);
	bool IsCoupleHaloTrigger();
	void BroadcastCoupleHaloTrigger(int halo_type);
	bool CheckTeamInformationCorrect(int uid);
	Role *m_role;

	QingyuanParam m_param;
	CharIntAttrs m_attrs_add;
	bool m_is_in_couple_halo_effect;
	unsigned int m_next_check_couple_halo_effect_time;

	int m_halo_level_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];

	//-------------------------------------------------------------------------------------------
	int m_marry_type;						// 结婚类型
	int m_lover_id;							// 爱人id
	int m_shici_type;						// 誓词类型
	int m_marry_req_id;						// 结婚请求发起者的id（用来最后判断消耗的时候用）
	bool m_is_sure;							// 是否有按手印

	//-------------------------------------------------------------------------------------------
	int m_yuyue_hunyan_type;				// 预约的婚宴类型

};
#endif

