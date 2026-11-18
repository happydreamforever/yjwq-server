#ifndef __ROLE_ACTIVITY_HPP__
#define __ROLE_ACTIVITY_HPP__

#include "servercommon/roleactivitydef.hpp"
#include "servercommon/activitydef.hpp"
#include "servercommon/internalprotocal/ggprotocal.h"
#include "gamedef.h"
#include "protocal/msgactivity.hpp"

class Role;
class GatherObj;
struct ChongzhiReward;
struct RandActivityOpenServerRewardItemConfig;

class RoleActivity
{
public:
	RoleActivity();
	~RoleActivity();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, const RoleActivityParam &p);
	void GetInitParam(RoleActivityParam *p);
	RoleActivityParam * GetParam() { return &m_activity_info; }

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void OnWeekChange();

	void OnDie(ObjID killer_objid);
	void OnRoleLogin();
	void Update(unsigned int now_second);

	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);

	// --------------------------------------------------------------------------------------------------------
	// 场景活动
	// --------------------------------------------------------------------------------------------------------
	void OnActivityEnterReq(Protocol::CSActivityEnterReq *aer);
	int GetActivityEnterInfoHelper(int activity_type, Posi *enterpos, int *limit_level);
	void CheckZhanChangParam();
	void OnSendGuildSosReq(int sos_type);
	void OnZhuXieFetchReward(int task_id);
	ZhanchangRoomInfo & GetZhanchangRoomInfo() { return m_activity_info.zhanchang_room_info; }
	void SetZhanchangRoomInfo(unsigned int leave_time, int room_index) { m_activity_info.zhanchang_room_info.SetRoomInfo(leave_time, room_index); }
	int GetTempZhanchangSide() { return m_temp_zhanzhang_side; }
	void SetTempZhanchangSide(int _side) { m_temp_zhanzhang_side = _side; }
	void OnXianMengZhanEnterReq();
	void XianMengZhanGuildCall(bool use_gold);
	void XianMengZhanGuildFollow();
	void OnBattleFieldPickUpShenShiReq(int shenshi_objid);
	int GetBattleFieldHonor() { return m_activity_info.battlefield_honor; }
	void AddBattleFieldHonor(int honor_val, const char *type, bool notify_client = false);
	void OnGetBattleFieldHonorReq(int delta_honor = 0);
	void SetXianMengZhanDefendArea(int defend_area) { m_xianmengzhan_defend_area = defend_area; }
	int  GetXianMengZhanDefendArea() { return m_xianmengzhan_defend_area; }
	void OnEnterGongchengzhan();
	void OnEnterGuildBattle();
	void OnEnterQuestion_2();

	void SendGuildFbInfo();
	void SyncGuildFbStatus();
	void SyncGuildBeastInfo();
	void SyncGuildBonfireStatus();

	unsigned int GetZhuxieRewardNextTime() { return m_activity_info.zhuxie_reward_next_time; }
	void SetZhuxieRewardNextTime(unsigned int next_time) { m_activity_info.zhuxie_reward_next_time = next_time; }
	short GetGuildMonsterFinishSeq() { return m_activity_info.guild_monster_finish_seq; }
	void SetGuildMonsterFinishSeq(short seq) { m_activity_info.guild_monster_finish_seq = seq; }
	void SendGuildMonsterInfo();
	void OnNationalBossBuyBuffReq();

	void SetYiZhanDaoDiJiShaCount(int title_id) { m_yizhandaodi_jisha_count = title_id; }
	int  GetYiZhanDaoDiJiShaCount() { return m_yizhandaodi_jisha_count; }
	void SetYiZhanDaoDiDeadTimes(int times) { m_activity_info.yizhandaodi_dead_times = times; }
	void SetYiZhanDaoDiLeaveInfo(unsigned int leave_time, int room_index);
	void CheckInitYiZhanDaoDiLeaveInfo();
	void YiZhanDaoDiGuWu(Protocol::CSYiZhanDaoDiGuwu *yzddgw);
	void WuXingGuaJiGetReward(Protocol::CSWuXingGuaJiGetReward *wxgjgr);
	void SetFirstEnterGuildFb(GuildID guild_id);
	bool CanEnterGuildFb();
	void OnCSGCZFetchDailyRewardReq();
	void OnEnterZhuXieZhanChang();
	void OnEnterXianmengzhan();
	void OnEnterTianJiangCaiBao();
	void OnEnterWangLingExplore();
	void SetGuildTianCiTongBiGatherType(int gather_type) { m_guild_xianci_tongbi_gather_type = gather_type; }
	int GetGuildTianCiTongBiGatherType() { return m_guild_xianci_tongbi_gather_type; }
	// --------------------------------------------------------------------------------------------------------
	// 封测活动
	// --------------------------------------------------------------------------------------------------------
	bool OnCBAFetchMarryReward();
	bool OnCBAFetchGuildReward();
	bool OnCBAFetchJoinActivityReward(int seq);
	bool OnCBAFetchOnlineReward(int seq);
	bool OnCBAFetchUplevelReward(int seq);
	bool OnCBAFetchLoginReward();
	void OnCloseBetaActivityOperaReq(int opera_type, int param_1, int param_2, int param_3);
	void SendCloseBetaActivityInfo();

	// --------------------------------------------------------------------------------------------------------
	// 合服活动
	// --------------------------------------------------------------------------------------------------------
	void OnCombineServerActivityOpen();
	void SendCSARoleInfo();
	bool OnCSARankQianggou(int item_idx);
	bool OnCSARollReq();
	void OnCSARollBroadcast(int item_id);
	bool OnCSAFetchKillBossReward();
	void OnCSASingleChargeCheckCharge(long long gold_num);
	void ONCSAChargeRewardDoubleCheckCharge(long long gold_num);
	bool OnCSALoginGiftFetchCommonReward(int seq);
	bool OnCSALoginGiftFetchVipReward(int seq);
	bool OnCSALoginGiftFetchAccumulateReward();
	bool OnCSAServerPanicBuyReq(int item_idx);
	bool OnCSAPersonalPanicBuyReq(int item_idx);
	void OnCSAOperaReq(int sub_type, int param_1, int param_2);
	void OnCSALoginGiftLogin();
	void OnCSABossEnter();
	void OnAddCSAGongChengZhanWinTimes();
	void SendCSABossInfo();
	void SendCSABossRankInfo();
	void SendCSABossRoleInfo();

	void OnCSATouzijihuaOpera(int opera_type, int param);
	bool OnCSATouzijihuaBuy(int chongzhi_num);
	void OnCSATouzijihuaFetch(int index);
	void CheckTouzijihuaFetch();
	void SendCSATouzijihuaInfo();

	void OnCSAFoundationOpera(int opera_type, int param);
	bool OnCSAFoundationBuy(int chongzhi_num);
	void OnCSAFoundationFetch(int index);
	void SendCSAFoundationInfo();
	void SendCSAGongChengZhanInfo();

	// --------------------------------------------------------------------------------------------------------
	// 开服活动
	// --------------------------------------------------------------------------------------------------------
	void SendOpenGameActivityInfo();
	void OnFetchOpenGameActivityReward(int reward_type, int reward_seq);
	bool OnFetchOGAPutonEquipmentReward(int seq);
	bool OnFetchOGACapabilityReward(int seq);
	bool OnFetchOGARoleLevelReward(int seq);
	void OnOGABuyEquipmentGift(int seq);
	void SendBaiBeiFanLiInfo();
	void OnBaiBeiFanLiBuy();
	void OnFetchOpenGameKillBossReward(int seq);
	void OnOpenGameGiftShopBuy(int seq);

	// --------------------------------------------------------------------------------------------------------
	// 充值
	// --------------------------------------------------------------------------------------------------------
	void CheckChongzhiExtraRewardByNum(int chongzhi_num);
	void CheckChongzhiExtraRewardByFlag(int chongzhi_flag);
	void OnAddChongZhi(long long chongzhi);
	long long GetHistoryChongZhi() { return m_activity_info.history_chongzhi; }
	void SendChongZhiInfo();
	int GetHistoryChongzhiCount() { return m_activity_info.history_chongzhi_count; }
	int GetDayChongzhi() { return m_activity_info.day_chongzhi; }
	void FetchSpecialFirstChongzhiReward(int index);
	void FetchDailyTotalChongzhiReward(int seq);
	void FetchDailyFirstChongzhiReward();
	void GetTotalChongzhiWantMoneyInfo();
	void FetchTotalChongzhiWantMoneyReward();
	void FetchZaiChongzhiReward();
	void FetchThirdChongzhiReward();
	bool CheckZaiChongzhiRewardState(long long gold_num);
	bool CheckThirdChongzhiRewardState(long long gold_num);
	void CheckDailyTotalChongzhiStage();
	void FetchDiffWeekdayTotalChongzhiRewad(int stage);
	void CheckDiffWeekdayTotalChongzhiRewrad();
	void FetchFirstChongzhiReward(int level, int seq);
	void FetchDailyChongzhiReward(int seq, int reward_index);
	void FetchDailyChongzhiTimesReward(int seq);
	void FetchChongzhi7DayReward();
	void FetchDailyChongzhiReward2(int seq);
	bool CheckOpenServerExtraGoldReward(const ChongzhiReward *reward_cfg);

	// --------------------------------------------------------------------------------------------------------
	// 随机活动
	// --------------------------------------------------------------------------------------------------------

	void SendCollectExchangeInfo();
	// ------------------------------
	// 巡游
	// ------------------------------
	void OnMarryReserveReq(int reserve_index, int marry_level, int rune_index);
	void OnMarryXunyouOpera(int opera_type);
	void OnMarryHunyanInvite(int be_invite_uid, int rune_index, bool is_free_invite);
	int GetMarryXunyouMeiguiUseTimes() { return m_activity_info.hunyan_meigui_use_times; }
	int GetMarryXunyouMeiguiBuyTimes() { return m_activity_info.hunyan_meigui_buy_times; }
	void AddMarryXunyouMeiguiUseTimes(int times);
	void OnBuyXunyouOpera(int op_type);
	void SendXunyouOperaInfo();

	// ------------------------------
	// 约会
	// ------------------------------
	void OnDatingInviteReq(const UserID &target_user_id, bool is_specific_invite);
	void OnDatingInviteCheckTarget(const UserID &req_usr_id, bool is_specific_invite);
	void OnDatingInviteAck(const UserID &req_user_id, bool is_agree);
	void OnDatingConsume(ggprotocal::DatingConsume *dc);
	void OnDatingReward(ggprotocal::DatingReward *dr);
	void OnDatingUpdateAddExp(ggprotocal::DatingUpdateAddExp *duae);
	void OnDatingDaycountCheck(ggprotocal::DatingDaycountCheck *ddc);

	// ------------------------------
	// 幸运转盘
	// ------------------------------
	void OnRALuckyRollOperaReq(int opera_type);
	void OnRALuckyRollRoll();
	void OnRALuckyRollFetchExtralReward();
	void SendRALuckyRollActivityInfo();
	void SendRALuckyRollRollResult(int reward_index);

	// ------------------------------
	// 全服疯狂抢购
	// ------------------------------
	void OnRAServerPanicBuyOperaReq(int opera_type, int param);
	void SendRAServerPanicBuyInfo();
	void OnRAServerPanicBuyReq(int item_idx);

	// ------------------------------
	// 个人疯狂抢购
	// ------------------------------
	void OnRAPersonalPanicBuyOperaReq(int opera_type, int param);
	void SendRAPersonalPanicBuyInfo();
	void OnRAPersonalPanicBuyReq(int item_idx);

	// ------------------------------
	// 单日充值返利
	// ------------------------------
	void OnRADayChongZhiFanLiOperaReq(int opera_type, int param);
	void OnRADayChongZhiFanLiFetchReward(int reward_seq);
	void RACheckDayChongZhiFanLiReward();
	void SendRADayChongZhiFanLiInfo();
	void OnRADayChongZhiFanLiAddChongZhi(long long chongzhi);

	// ------------------------------
	// 单日消费
	// ------------------------------
	void OnRADayConsumeGoldOperaReq(int opera_type, int param);
	void OnRADayConsumeGoldFetchReward(int reward_seq);
	void SendRADayConsumeGoldInfo();
	void OnRADayConsumeGoldAddConsume(long long consume_gold);
	void RACheckDayConsumeGoldReward();

	// ------------------------------
	// 奇珍异宝
	// ------------------------------
	void OnRAChestshopOperaReq(int opera_type, int param);
	void SendRAChestshopInfo();
	void OnRAChestshopFetchReward(int reward_seq);
	void RAChestshopAddXunbaoTimes(int times);

	// ------------------------------
	// 单日活跃奖励
	// ------------------------------
	void OnRADayActiveDegreeOperaReq(int opera_type, int param);
	void OnRADayActiveDegreeFetchReward(int reward_seq);
	void SendRADayActiveDegreeInfo();
	void OnRADayActiveDegreeActiveDegreeChange();
	void RACheckDayActiveDegreeGiveReward();
	void SetRADayActivityDegree(int degree);

	// ------------------------------
	// 宝石升级
	// ------------------------------
	void OnRAStoneUplevelOperaReq(int opera_type, int param);
	void SendRAStoneUplevelInfo();
	void OnRAStoneUplevelFetchReward(int reward_seq);
	void CheckRAStoneUplevelReward();

	// ------------------------------
	// 坐骑进阶
	// ------------------------------
	void OnRAMountUpgradeOperaReq(int opera_type, int param);
	void SendRAMountUpgradeInfo();
	void OnRAMountUpgradeFetchReward(int reward_seq);
	void CheckRAMountUpgradeReward();

	// ------------------------------
	// 根骨全身等级
	// ------------------------------
	void OnRAMentalityTotalLevelOperaReq(int opera_type, int param);
	void SendRAMentalityTotalLevelInfo();
	void OnRAMentalityTotalLevelFetchReward(int reward_seq);
	void CheckRAMentalityTotalLevelReward();

	// ------------------------------
	// 羽翼进化
	// ------------------------------
	void OnRAWingUpgradeOperaReq(int opera_type, int param);
	void SendRAWingUpgradeInfo();
	void OnRAWingUpgradeFetchReward(int reward_seq);
	void CheckRAWingUpgradeReward();

	// ------------------------------
	// Boss击杀
	// ------------------------------
	void OnRAKillBossOperaReq(int opera_type);
	void OnRAKillBossFetchReward();
	void SendRAKillBossInfo();
	void OnRAKillBossCountChange();

	// ------------------------------
	// 全民祈福
	// ------------------------------
	void OnRAQuanminQifuOperaReq(int opera_type, int param);
	void SendRAQuanminQifuInfo();
	void OnRAQuanminQifuFetchReward(int reward_seq);
	void RAQuanminQifuAddQifuTimes(int qifu_times);

	// ------------------------------
	// 手有余香
	// ------------------------------
	void OnRAShouYouYuXiangOperaReq(int opera_type, int param);
	void OnRAShouYouYuXiangFetchReward(int reward_seq);
	void SendRAShouYouYuXiangInfo();
	void OnRAShouYouYuXiangGiveFlower(int flower_num);
	void OnRAShouYouYuXiangOnDayChange();

	// ------------------------------
	// 比拼各种战力
	// ------------------------------
	void OnRABipinSendForenotice();
	void OnRABipinCapTotalOperaReq(int opera_type, int param);
	void OnRABipinCapEquipOperaReq(int opera_type, int param);
	void OnRABipinCapXianNvOperaReq(int opera_type, int param);
	void OnRABipinCapJingMaiOperaReq(int opera_type, int param);
	void OnRABipinCapMountOperaReq(int opera_type, int param);
	void OnRABipinCapWingOperaReq(int opera_type, int param);
	void SendRABipinCapabilityInfo(int activity_type);
	void OnRABipinCapTotalFetchReward(int seq);
	void OnRABipinCapEquipFetchReward(int seq);
	void OnRABipinCapXianNvFetchReward(int seq);
	void OnRABipinCapJingmaiFetchReward(int seq);
	void OnRABipinCapWingFetchReward(int seq);
	void OnRABipinCapMountFetchReward(int seq);
	void OnRACappabilityChange(int cap_type);
	void OnRABipinCapShenzhuangOperaReq(int opera_type, int param);
	void OnRABipinCapJinglingOperaReq(int opera_type, int param);
	void OnRABipinCapWashlOperaReq(int opera_type, int param);
	void OnRABipinCapShenzhuangFetchReward(int seq);
	void OnRABipinCapJinglingFetchReward(int seq);
	void OnRABipinCapWashlFetchReward(int seq);

	void GmResetBipinData();
	void GetBipinTopUserInfo(int rank_type, int max_user, Protocol::TopUserInfo user_list[Protocol::TOP_COUNT]);

	// ------------------------------
	// 充值回馈
	// ------------------------------
	void OnRAChargeRepaymentOperaReq(int opera_type, int param);
	void OnRAChargeRepaymentFetchReward(int seq);
	void OnRAChargeRewardActive(long long gold_num);
	void SendChargeRepaymentInfo();

	// ------------------------------
	// 聚宝盆
	// ------------------------------
	void OnRACornucopiaOperaReq(int opera_type);
	void SendRACornucopiaInfo();
	void OnRAFetchCornucopiaReward();
	void OnRAFetchCornucopiaRewardInfo();

	// ------------------------------
	// 新聚宝盆
	// ------------------------------
	void OnRANewCornucopiaOperaReq(int opera_type, int param);
	void SendRANewCornucopiaInfo();
	void OnRAFetchNewCornucopiaReward(int seq);
	void NewCornucopiaUpdateTaskInfo();
	void OnAttackWorldBoss();
	void OnCompleteDailyTask(int complete_times);
	void OnCompleteGuildTask();
	void OnEnterCrossTeamFb();
	void OnAcceptHusongTask();
	void OnEnterCross1v1();
	void OnEnterPhaseFB();
	void GmSetNewCornucopiaTaskValue(int cornucopia_task_type, int value);

	// ------------------------------
	// 单笔充值（不同天数奖励不同）
	// ------------------------------
	void OnRADanbiChongzhiOperaReq(int opera_type, int param);
	void OnRADanbiChongzhiCheckChongzhi(int chongzhi);
	void SendRADanbiChongzhiInfo();
	void OnRADanbiChongzhiFetchReward(int seq);

	// ------------------------------
	// 累计充值（天数）活动
	// ------------------------------
	void OnRATotalChargeDayOperaReq(int opera_type, int param);
	void OnRATotalChargeDayCheckChongzhi(long long chongzhi);
	void SendRATotalChargeDayInfo();
	void OnRATotalChargeDayFetchReward(int seq);

	// ------------------------------
	// 次日福利活动
	// ------------------------------
	void OnRATomorrwRewardOperaReq(int opera_type);
	void SendRATomorrowRewardInfo(int reward_index = 0);
	void OnRATomorrowRewardFetchReward();

	// ------------------------------
	// 充值双倍奖励
	// ------------------------------
	void OnRADoubleCharge(long long gold_num);

	// ------------------------------
	// 充值排行
	// ------------------------------
	void OnRAChongzhiRankChongzhi(int gold_num);
	void SendRAChongzhiRankInfo();
	int GetRAChongzhiRankChongzhiNum() { return m_activity_info.ra_chongzhi_rank_chongzhi_num; }
	unsigned int GetRAChongzhiRankChongzhiTime() { return m_activity_info.ra_chongzhi_rank_chongzhi_last_timestamp; }

	// ------------------------------
	// 消费排行
	// ------------------------------
	void OnRAConsumeGoldRankConsumeGold(int consume_gold);
	void SendRAConsumeGoldRankInfo();
	int GetRAConsumeGoldRankConsumeGoldNum() { return m_activity_info.ra_consume_gold_rank_consume_gold_num; }
	unsigned int GetRAConsumeGoldRankConsumeGoldConsumeTime() { return m_activity_info.ra_consume_gold_rank_consume_last_timestamp; }

	// ------------------------------
	// 每日消费排行
	// ------------------------------
	void OnRADayConsumeRankConsumeGold(int gold_num);
	void SendRADayConsumeRankInfo();
	void RAResetDayConsumeRankGoldNum();
	int GetRADayConsumeRankGoldNum() { return m_activity_info.ra_day_consume_rank_gold_num; }
	int GetRADayConsumeRankLastConsumeTimestamp() { return m_activity_info.ra_day_consume_rank_consume_last_timestamp; }

	// ------------------------------
	// 消费返利
	// ------------------------------
	void OnRAConsumeGoldFanliConsumeGold(int consume_gold);
	void SendRAConsumeGoldFanliInfo();

	// ------------------------------
	// 登录奖励
	// ------------------------------
	void OnRALoginGiftOperaReq(int opera_type, int param);
	void OnRALoginGiftLogin();
	void SendRALoginGiftInfo();
	void OnRALoginGiftFetchCommonReward(int seq);
	void OnRALoginGiftFetchVipReward(int seq);
	void OnRALoginGiftFetchAccumulateReward();

	void OnRALoginGiftOperaReq_0(int opera_type, int param);
	void OnRALoginGiftLogin_0();
	void SendRALoginGiftInfo_0();
	void OnRALoginGiftFetchCommonReward_0(int seq);
	void OnRALoginGiftFetchVipReward_0(int seq);

	void OnRALoginGiftOperaReq_1(int opera_type, int param);
	void OnRALoginGiftLogin_1();
	void SendRALoginGiftInfo_1();
	void OnRALoginGiftFetchCommonReward_1(int seq);
	void OnRALoginGiftFetchVipReward_1(int seq);

	void OnRALoginGiftOperaReq_2(int opera_type, int param);
	void OnRALoginGiftLogin_2();
	void SendRALoginGiftInfo_2();
	void OnRALoginGiftFetchCommonReward_2(int seq);
	void OnRALoginGiftFetchVipReward_2(int seq);

	// ------------------------------
	// 仙盟比拼
	// ------------------------------
	void SendRAXianMengBiPinInfo();

	// ------------------------------
	// 仙盟崛起
	// ------------------------------
	void SendRAXianMengJueQiInfo();

	// ------------------------------
	// 累计消费
	// ------------------------------
	void OnRATotalConsumeGoldOperaReq(int opera_type, int param);
	void OnRATotalConsumeGoldFetchReward(int reward_seq);
	void SendRATotalConsumeGoldInfo();
	void OnRATotalConsumeGoldAddConsume(long long consume_gold);

	// ------------------------------
	// 单笔充值（充值某个固定额度就给）
	// ------------------------------
	void OnRASingleChargeCheckCharge(long long gold_num);
	void OnRASingleChargeCheckCharge2(long long gold_num);
	void OnRASingleChargeCheckCharge3(long long gold_num);
	void OnRASingleChargeCheckCharge4(long long gold_num);
	void OnRASingleChargeCheckCharge5(long long gold_num);

	// ------------------------------
	// 累计充值 (区分前7天，7-15天等）
	// ------------------------------
	void OnRATotalChargeOperaReq(int opera_type, int param);
	void OnRATotalChargeCheckChongzhi(int chongzhi);
	void RACheckTotalChargeGiveReward();
	void SendRATotalChargeInfo();
	void OnRATotalChargeFetchReward(int seq);

	// ------------------------------
	// 每日充值排行榜
	// ------------------------------
	void OnRADayChongzhiRankAddChongzhi(int gold_num);
	void SendRADayChongzhiRankInfo();
	void RAResetDayChongzhiRankGoldNum();
	int GetRADayChongzhiRankGoldNum() { return m_activity_info.ra_day_chongzhi_rank_gold_num; }
	int GetRADayChongzhiRankLastChongzhiTimestamp() { return m_activity_info.ra_day_chongzhi_rank_chongzhi_last_timestamp; }

	//--------------------------------
	// 限时积分兑换装备
	//--------------------------------
	void OnRATimeLimitExchangeEquiOperaReq(int oper_type, int seq);
	void SendRATimeLimitExchangeEquiInfo();

	void OnRATimeLimitExchangeJLOperaReq(int oper_type, int seq);
	void SendRATimeLimitExchangeJLInfo();

	void RAResetExchangTimes();

	// ------------------------------
	// 装备强化
	// ------------------------------
	void CheckRAEquipStrengthenReward(int strengthen_level);

	//--------------------------------
	// 金银塔抽奖活动
	//--------------------------------
	void OnRALevelLotteryOperaReq(int opera_type, int param);
	void SendRALevelLotteryInfo();
	void OnRALevelLotteryDoLottery(int times);
	void OnRALevelLotteryFetchTotalTimesReward(int times);
	void SendRALevelLotteryActivityInfo();

	//-------------------------------
	// 充值扭蛋
	//-------------------------------
	void OnRAChongZhiNiuEggOperaReq(int opera_type, int param);
	void SendRANiuEggInfo();
	void OnRANiuEggChou(int times);
	void OnRANiuEggFetchReward(int seq);

	//-------------------------------
	// 珍宝阁
	//-------------------------------
	void OnRaZhenbaogeOperReq(int opera, int param);
	void SendRaZhenbaogeInfo();
	void OnRaZhenbaogeBuy(int index);
	void OnRaZhenbaogeBuyAll();
	bool OnRaZhenbaogeFlush(bool is_free, bool is_rare_flush);
	void OnRaZhenbaogeRareFlush();
	void OnRazhenbaogeFetchReward(int seq);
	void OnRaZhenbaogeCheckAllBuyGift();
	void OnRaZhenbaogeAddWeight();
	void OnRaZhenbaogeCheckResetWeight();
	void OnRaZhenbageResetflushtimestamp() { m_activity_info.ra_zhenbaoge_next_free_flush_timestamp = 0; }

	//-------------------------------
	// 秘境寻宝
	//-------------------------------

	void OnRaMiJingXunBaoOperReq(int opera, int param);										// 秘境寻宝活动请求
	void OnRAMiJingXunBaoTao(int type);
	void OnRAMiJingXunBaoFetchPersonalReward(int seq);
	void SendRAMiJingXunBaoInfo();

	//-------------------------------
	// 急速冲战
	//-------------------------------
	void OnRaJiSuChongZhanGiveReward(const int charge_value);

	//-------------------------------
	// 摇钱树
	//-------------------------------
	void OnRAChongzhiMoneyTreeOperReq(int opera_type, int param);							// 摇钱树活动请求
	void SendRaMoneyTreeInfo();
	void OnRaMoneyTreeChou(int times);
	void OnRaMoneyTreeFetchReward(int seq);

	//-------------------------------
	// 每日爱一次
	//-------------------------------
	void OnRADailyLoveChongzhi(const int charge_value);

	//-------------------------------
	// 陛下请翻牌
	//-------------------------------
	void OnRAKingDrawOperaReq(int opera_type, int param1, int param2);						// 陛下请翻牌活动请求
	void SendKingDrawInfo();
	void OnKingDrawPlayOnce(int level, int index);
	void OnKingDrawPlayTimes(int level, int times);
	void OnKingDrawRefreshCard(int level);
	void OnKingDrawFetchReward(int level, int seq);
	void KingDrawAddWeight(int level);
	void KingDrawResetWeight(int level);

	//-------------------------------
	// 累计充值3 -- 三件套
	//-------------------------------
	void OnRATotalCharge3CheckChongzhi(int chongzhi);
	void RACheckTotalCharge3RewardCheck();
	void OnSendTotalCharge3Info();

	//-------------------------------
	// 变身排行榜
	//-------------------------------
	void OnPassiveUseSpecialAppearanceCard();
	void OnUseSpecialAppearanceCard();
	void SendRASpecialAppearancePassiveInfo();
	void SendRASpecialAppearanceInfo();
	void RACheckSpecialAppearacePassiveJoinReward();
	void RACheckSpecialAppearaceJoinReward();

	//-------------------------------
	// 全场怪物掉落
	//-------------------------------
	void OnKillAnyMonster(UInt16 monster_id);
	bool OnUseAnyMonsterDropActivityItem(ItemID item_id, int num);

	//-------------------------------
	// 累计充值4(新三件套)
	//-------------------------------
	void RACheckTotalCharge4RewardCheck();
	void OnRATotalCharge4CheckChongzhi(int chongzhi);
	void OnSendTotalCharge4Info();

	//-------------------------------
	// 趣味挖矿
	//-------------------------------
	void OnRAMineOperaReq(int opera_type, int param1, int praram2);
	void SendRAMineAllInfo();
	bool OnRAMineRefresh(bool is_use_gold = true, int target_seq = -1, int *is_get_target = nullptr);
	void OnRAGatherMine(int index);
	void OnRAMineFetchReward(int index);
	void OnRAMineExchangeReward(int index);

	//-------------------------------
	// 刮刮乐
	//-------------------------------
	void OnRAGuaGuaOperaReq(int opera_type, int param1);											// 顶刮刮活动请求
	void SendGuaGuaInfo();
	void OnGuaGuaPlayTimes(int type);
	void OnGuaGuaFetchReward(unsigned int reward_index);												// 领取累计抽奖奖励
	void RACheckGuaGuaAccReward();

	//-------------------------------
	// 天命卜卦
	//-------------------------------
	void OnRATianMingDivinationOperaReq(int opera_type, int param1);						// 天命卜卦活动请求
	int  GetRATianMingDivinationTotalAddLotTimes();					// 计算竹签总加注次数
	void SendRATianMingDivinationActivityInfo();
	void OnRATianMingDivinationAddLotTimes(int lot_index);
	void OnRATianMingDivinationResetAddLotTimes();
	void OnRATianMingDivinationStartChou(int roll_times);
	//void SendRATianMingDivinationStartChouResult(int reward_index);


	//-------------------------------
	// 翻翻转
	//-------------------------------
	void OnRAFanFanOperaReq(int opera_type, int param1, int param2);					// 翻翻转活动请求
	void SendRAFanFanAllInfo();
	void OnRAFanFanPlayOnce(int index);
	void OnRAFanFanGetAll();
	bool OnRAFanFanRefresh(bool is_use_gold, int target = -1, int *is_get_target = nullptr);
	void OnRAFanFanWordExchange(int index);
	void OnRAFanFanLeichouExchange(int index);

	//-------------------------------
	// 连续充值
	//-------------------------------
	void OnRAContinueChongzhiOperaReq(int opera_type, int param1);							// 连续充值活动请求	
	void OnRAContinueChongzhiAddChongzhi(int chongzhi);
	void SendRAContinueChongzhiActivityInfo();
	void OnRAContinueChongzhiFetchReward(int day_index);
	void OnRAContinueChongzhiFetchExtraReward();

	//-------------------------------
	// 连充特惠初
	//-------------------------------
	void OnRAContinueChongzhiOperaReqChu(int opera_type, int param1);							// 连续充值活动请求	
	void OnRAContinueChongzhiAddChongzhiChu(int chongzhi);
	void SendRAContinueChongzhiActivityInfoChu();
	void OnRAContinueChongzhiFetchRewardChu(int day_index);

	//-------------------------------
	// 连充特惠高
	//-------------------------------
	void OnRAContinueChongzhiOperaReqGao(int opera_type, int param1);							// 连续充值活动请求	
	void OnRAContinueChongzhiAddChongzhiGao(int chongzhi);
	void SendRAContinueChongzhiActivityInfoGao();
	void OnRAContinueChongzhiFetchRewardGao(int day_index);

	//-------------------------------
	// 连续消费
	//-------------------------------
	void OnRAContinueConsumeOperaReq(int opera_type, int param1);							// 连续消费活动请求
	void OnRAContinueConsumeConsumeGold(int consume_gold);
	void SendRAContinueConsumeActivityInfo();
	void OnRAContinueConsumeFetchTodayReward();
	void OnRAContinueConsumeFetchExtraReward();

	//-------------------------------
	// 军歌嘹亮
	//-------------------------------
	void OnRaArmyDayOperaReq(int opera_type, int param1);
	void SendArmyDayInfo();
	void OnRaArmyDayExchangeFlag(int seq);
	void OnRaArmyDayExchangeItem(int army_side);
	void OnRaArmyDayCalBelongSide();

	//-------------------------------
	// 循环充值
	//-------------------------------
	void OnRACirculationChongzhiOperaReq(int opera_type, int param1);						// 循环充值活动请求
	void OnRACirculationChongzhiChongzhiGold(int chongzhi_gold);
	void SendRACirculationChongzhiActivityInfo();
	void OnRACirculationChongzhiFetchReward(int reward_seq);

	//-------------------------------
	// 至尊幸运
	//-------------------------------
	void OnRAExtremeLuckyOperaReq(int opera_type, int param1);
	void SendRAExtremeLuckyAllInfo();
	void SendRAExtremeLuckySingleInfo(int index);
	void OnRAExtremeLuckyFlush(bool is_free);				// 元宝刷新或时间到自动刷新	
	void OnRAExtremeLuckyForceFlush();
	void ExtremeLuckyCheckAndFlush();						// 抽完10次自动刷
	void OnRAExtremeLuckyDraw();
	void RAExtremeLuckyCheckReturnReward(int seq);

	//-------------------------------
	// 秘境寻宝2
	//-------------------------------
	void OnRaMiJingXunBao2OperReq(int opera, int param);										// 秘境寻宝活动请求
	void OnRAMiJingXunBao2Tao(int type);
	void SendRAMiJingXunBao2Info();

	//-------------------------------
	// 摇钱树2
	//-------------------------------
	void OnRAChongzhiMoneyTree2OperReq(int opera_type, int param);							// 摇钱树活动请求
	void SendRaMoneyTree2Info();
	void OnRaMoneyTree2Chou(int times);
	void OnRaMoneyTree2FetchReward(int seq);

	//-------------------------------
	//欢度国庆
	//-------------------------------
	void OnRaNationalDayOpeReq(int oprea, int param);
	void OnRaNationalDayExchange(int seq);													// 欢度国庆兑换奖品

	//-------------------------------
	// 珍宝阁2
	//-------------------------------
	void OnRaZhenbaoge2OperReq(int opera, int param);
	void SendRaZhenbaoge2Info();
	void OnRaZhenbaoge2Buy(int index);
	void OnRaZhenbaoge2BuyAll();
	bool OnRaZhenbaoge2Flush(bool is_free, bool is_rare_flush);
	void OnRaZhenbaoge2RareFlush();
	void OnRazhenbaoge2FetchReward(int seq);
	void OnRaZhenbaoge2CheckAllBuyGift();
	void OnRaZhenbaoge2AddWeight();
	void OnRaZhenbaoge2CheckResetWeight();
	void OnRaZhenbage2Resetflushtimestamp() { m_activity_info.ra_zhenbaoge2_next_free_flush_timestamp = 0; }

	//-------------------------------
	// 步步高升
	//-------------------------------
	void OnRAPromotingPositionOperaReq(int opera_type, int param1);							// 步步高升活动请求
	void SendRAPromotingPositionAllInfo();
	void OnRAPromotingPositionPlay(int times);
	void RAPromotingPositionGiveRewardHelper(int seq, int circle_type, RAPromotingPositionRewardInfo reward_info_list[RA_PROMOTION_POSITION_MULTIPLAY_TIMES * 2], int &reward_count);
	void OnRAPromotingPositionChongzhiGold(int chongzhi_gold);
	void OnRAPromotingPositionFetchReward(int seq);

	//-------------------------------
	// 黑市竞拍
	//-------------------------------
	void OnRABlackMarketOperaReq(int opera_type, int param1, int param2);					// 黑市拍卖活动请求
	void SendRABlackMarketAllInfo();
	void OnRABlackMarketOfferItem(int index, int price);

	//-------------------------------
	// 珍宝商城
	//-------------------------------
	void OnRaTreasuresMallOperaReq(int opera_type, int param1, int param2);
	void OnRaTreasuresMallBuy(int item_index);
	void OnRaTreasuresMallExchange(int exchange_index);
	void SendTreasuresMallAllInfo();

	//-------------------------------
	// 开服活动
	//-------------------------------
	void OnRAOpenServerOperaReq(int ra_type, int opera_type, int param1, int param2);
	void SendRAOpenServerInfo(int ra_type, int reward_flag);
	void SendRAOpenServerBossInfo();
	void SendOpenGameGiftShopBuyInfo();
	void SendRAOpenServerBattleInfo();
	bool RACheckOpenServerFetchCond(int ra_type, const RandActivityOpenServerRewardItemConfig *cfg);
	void RACheckOpenServerGiveReweard(int ra_type);
	void RACheckOpenServerBossKillerGiveReweard(int ra_type);

	// 集字
	void OnRAItemCollectionOperaReq(int opera_type, int param1);
	void OnRAItemCollectionExchange(int seq);

	// 经验炼制
	void OnRaRefineOperaReq(int opera_type);
	void OnRARefineExpReq();
	void OnRAFetchRewardGold();
	void SendRAExpRefineInfo();

	// 红包好礼
	void OnRARedEnvelopeGiftConsumeGold(int consume_gold);
	void FetchRedEnvelopeGiftDiamond(int day_index);
	void SendRARedEnvelopeGiftInfo();

	//我们结婚吧
	void OnRAMarryMeOperaReq(int opera_type);
	void SendRAMarryMeAllInfo();
	void OnMarry(Role *target, int hunli_type);

	// 元宝转盘
	void AddTurntableScore(long long consume_gold);
	void SendGoldTurntableInfo();
	void GoldTurntableChouJiang();

	// 金猪召唤
	void OnRAGoldenPigOperateReq(int opera_type, int param);
	void SendRAGoldenPigSummonInfo();
	void RAGoldenPigSendBossState();
	void OnRASummonGoldenPigReq(int param);
	void OnKillGoldenPigBoss(int summon_type);

	// 开服投资
	void OnRAOpenServerInvestOperateReq(int opera_type, int param1, int param2);
	void SendRAOpenServerInvestInfo();
	void OnRAInvest(int type);
	void OnRAOpenServerInvestFetchReward(int type, int seq);
	void AddOpenServerInvestFinishParam(int type, int param);

	// 单返豪礼
	void OnRASingleChongZhiOperaReq(int opera_type, int param1);
	void OnRASingleChongZhiFetchReward(int seq);
	void OnRASingleChongZhiGiveReward();
	void SendSingleChongZhiAllInfo();
	void OnRASingleChongZhiAddChongZhi(int gold_num);

	// 聚划算
	void OnRaXianyuanTreasOperReq(int opera, int param);
	void SendRaXianyuanTreasInfo();
	void OnRaXianyuanTreasBuy(int seq);
	void OnRaXianyuanTreasBuyAll();
	void OnRaXianyuanTreasFetchReward(int seq);
	void OnRaXianyuanTreasFetchAllBuyGift();

	// 限时秒杀
	void OnRARushBuyingOperaReq(int opera_type, int param1);
	void SendRARushBuyingAllInfo();
	void OnRARushBuyingBuyItem(int index);

	//------------------------------------------
	// 地图寻宝
	//------------------------------------------
	void OnRaMapHuntOperaReq(int opera_type, int param1, int param2);
	void SendRAMapHuntInfo(int extern_reward_route_id = 0);
	bool OnRaMapHuntFlush(bool is_free, bool &is_get, const int city_id = -1);
	bool OnRaMapHuntQuicklyFlush(const int city_id, bool &is_get);
	void OnRaMapHuntXunbao(const int city_id);												// 寻宝
	void OnRaMapHuntFetchReturnReward(int index);

	//-------------------------------
	// 灯塔寻宝
	//-------------------------------
	void OnRaLightTowerExploreOperaReq(int opera_type, int param1);
	void OnRALightTowerExploreDraw(int times);
	void OnRALightTowerExploreFetchExternReward(int layer);
	void OnRALightTowerExploreFetchReturnReward(int index);
	bool CheckCanFetchLightTowerExploreExternReward(int layer);
	void SendLightTowerExploreInfo();

	// ------------------------------
	// 新累计充值
	// ------------------------------
	void OnRANewTotalChargeOperaReq(int opera_type, int param);
	void OnRANewTotalChargeCheckChongzhi(int chongzhi);
	void RACheckNewTotalChargeGiveReward();
	void SendRANewTotalChargeInfo();
	void OnRANewTotalChargeFetchReward(int seq);

	// ------------------------------
	// 幻装商店
	// ------------------------------
	void OnRAMagicShopOperaReq(int opera_type, int param_1, int param_2);
	void OnRAMagicShopBuyOrFetchOpera(int type, int index);
	void SendRAMagicShopAllInfo();
	void OnRAMagicShopCheckChongzhi(int chongzhi);
	void RACheckMagicShopGiveReward();

	//----------------------------------
	// 限时反馈
	//----------------------------------
	void SendLimitTimeRebateInfo();
	void OnRALimitTimeRebateOperaReq(int opera_type, int param);
	void OnRaLimitTimeRebateFetchReward(int seq);
	void OnRaLimitTimeRebateAddchongzhi(int chongzhi_count);

	//-----------------------------
	// 限时礼包
	//-----------------------------
	void OnRATimeLimitGiftCheckChongzhi(int chongzhi);
	void OnRATimeLimitGiftOperaReq(int opera_type, int param);
	void OnRATimeLimitGiftFetchReward(int seq);
	void SendRATimeLimitGiftInfo();
	void RACheckTimeLimitGiftReward();

	// ------------------------------
	// 光环、足迹、战骑、神弓、神翼进阶
	// ------------------------------
	void OnRAHaloUpgradeOperaReq(int opera_type, int param);
	void SendRAHaloUpgradeInfo();
	void OnRAHaloUpgradeFetchReward(int seq);
	void CheckRAHaloUpgradeReward();

	void OnRAFootprintUpgradeOperaReq(int opera_type, int param);
	void SendRAFootprintUpgradeInfo();
	void OnRAFootPrintUpgradeFetchReward(int seq);
	void CheckRAFootPrintUpgradeReward();

	void OnRAFightMountUpgradeOperaReq(int opera_type, int param);
	void SendRAFightMountUpgradeInfo();
	void OnRAFightmountUpgradeFetchReward(int seq);
	void CheckRAFightMountUpgradeReward();

	void OnRAShengongUpgradeOperaReq(int opera_type, int param);
	void SendRAShengongUpgradeInfo();
	void OnRAShengongUpgradeFetchReward(int seq);
	void CheckRAShengongUpgradeReward();

	void OnRAShenyiUpgradeOperaReq(int opera_type, int param);
	void SendRAShenyiUpgradeInfo();
	void OnRAShenyiUpgradeFetchReward(int seq);
	void CheckRAShenyiUpgradeReward();

	// ------------------------------
	// 疯狂摇钱树
	// ------------------------------
	void OnRAShakeMoneyOperaReq(int opera_type, int param);
	void OnRAShakeMoneyCheckChongzhi(int chongzhi);
	void OnRAShakeMoneyFetchGold();
	void SendRAShakeMoneyInfo();

	//循环充值
	void OnRACirculationChongzhiSecondOperaReq(int opera_type);
	void OnRACirculationChongzhiSecondAddchongzhi(int chongzhi_gold);
	void SendCirculationChongzhiSecondInfo();
	void OnCirculationChongzhiSecondFetchReward();
	void RACheckCirculationChongzhiSecondReward();	// 这个在跨天的时候也要给奖励，在这里处理一下

	// 钓鱼活动
	// --------------------------------------------------------------------------------------------------------
	void SyncFishingGearNumList(int gear_num_list[FISHING_GEAR_MAX_COUNT], bool is_init = false);
	int GetFishingScore();
	void AddFishingScore(int score);
	bool DecFishingScore(int score);
	void SendFishingScoreInfo();

	// 每日一爱2
	void OnRADailyLove2Chongzhi(const int chongzhi_num);

	//普天同庆
	void OnRADoubleChongzhiOpera(int opera_type);
	void OnRADoubleChongzhiChongzhi(int chongzhi);
	void SendRADoubleChongzhiInfo();

	// ------------------------------
	// RMB购买
	// ------------------------------
	void OnRARmbBugChestShopReq();
	bool OnRARmbBugChestShopChongzhi(const int chongzhi_num);
	void SendRARmbBugChestShopInfo();

	// ------------------------------
	// 腰饰进阶
	// ------------------------------
	void OnRAYaoShiUpgradeOperaReq(int opera_type, int param);
	void SendRAYaoShiUpgradeInfo();
	void OnRAYaoShiUpgradeFetchReward(int reward_seq);
	void CheckRAYaoShiUpgradeReward();

	// ------------------------------
	// 头饰进阶
	// ------------------------------
	void OnRATouShiUpgradeOperaReq(int opera_type, int param);
	void SendRATouShiUpgradeInfo();
	void OnRATouShiUpgradeFetchReward(int reward_seq);
	void CheckRATouShiUpgradeReward();

	// ------------------------------
	// 麒麟臂进阶
	// ------------------------------
	void OnRAQiLinBiUpgradeOperaReq(int opera_type, int param);
	void SendRAQiLinBiUpgradeInfo();
	void OnRAQiLinBiUpgradeFetchReward(int reward_seq);
	void CheckRAQiLinBiUpgradeReward();

	// 消费返利
	void OnRAConsumeGoldRewardOpera(int opera_type);
	void OnRAConsumeGoldRewardConsumeGold(long long consume_gold);
	void SendRAConsumeGoldRewardInfo();
	void OnConsumeGoldRewardFetchReward();
	void RACheckConsumeGoldRewardAutoFetch();

	//-----------------------------
	// 狂返元宝
	//-----------------------------
	void OnRAChongzhiCrazyRebate(long long gold_num);
	void SendRaCrazyRebateChongzhiInfo();

	//-----------------------------
	// 买一送一
	//-----------------------------
	void OnRABuyOneGetOneFreeOperaReq(int opera_type, int param);
	void SendRABuyOneGetOneFreeInfo();
	void RABuyOneGetOneFreeBuy(int item_index);
	void RABuyOneGetOneFreeFetchReward(int item_index);

	// ------------------------------
	// 面具进阶
	// ------------------------------
	void OnRAMaskUpgradeOperaReq(int opera_type, int param);
	void SendRAMaskUpgradeInfo();
	void OnRAMaskUpgradeFetchReward(int reward_seq);
	void CheckRAMaskUpgradeReward();

	// ------------------------------
	// 仙宝进阶
	// ------------------------------
	void OnRAXianBaoUpgradeOperaReq(int opera_type, int param);
	void SendRAXianBaoUpgradeInfo();
	void OnRAXianBaoUpgradeFetchReward(int reward_seq);
	void CheckRAXianBaoUpgradeReward();

	// ------------------------------
	// 灵珠进阶
	// ------------------------------
	void OnRALingZhuUpgradeOperaReq(int opera_type, int param);
	void SendRALingZhuUpgradeInfo();
	void OnRALingZhuUpgradeFetchReward(int reward_seq);
	void CheckRALingZhuUpgradeReward();

	// --------------------------------------------------------------------------------------------------------
	// 消费送礼
	// --------------------------------------------------------------------------------------------------------
	void OnRAConsumeForGiftOperaReq(int opera_type, int param1);
	void SendRAConsumeForGiftAllInfo();
	void OnRAConsumeForGiftExchangeItem(int index);
	void OnRAConsumeForGiftConsumeGold(int consume_gold);

	// 集字2
	void OnRAItemCollectionSecondOperaReq(int opera_type, int param1);
	void OnRAItemCollectionSecondExchange(int seq);
	void SendCollectSecondExchangeInfo();

	// --------------------------------------------------------------------------------------------------------
	// 随机活动结束时补发奖励
	// --------------------------------------------------------------------------------------------------------
	void RACheckBipinCapTotalGiveReweard();
	void RACheckBipinCapEquipGiveReweard();
	void RACheckBipinCapXiaNvGiveReweard();
	void RACheckBipinCapJingMaiGiveReweard();
	void RACheckBipinCapMountGiveReweard();
	void RACheckBipinCapWingGiveReweard();
	void RACheckKillBossReward();
	void RACheckConsumeGoldFanliGiveReward();
	void RACheckTotalConsumeGoldGiveReward();
	void RACheckQuanminQifuGiveReward();
	void RACheckChestshopGiveReward();
	void RACheckTotalChargeDayGiveReward();
	void RACheckLoginGiftGiveReward();
	void RACheckLoginGiftGiveReward_0();
	void RACheckLoginGiftGiveReward_1();
	void RACheckLoginGiftGiveReward_2();
	void RACheckStoneTotalLevelGiveReward();
	void RACheckMountUpgradeGiveReward();
	void RACheckMentalityTotalLevelGiveReward();
	void RACheckWingUpgradeGiveReward();
	void RACheckBipinCapShenzhuangGiveReweard();
	void RACheckBipinCapJinglingGiveReweard();
	void RACheckBipinCapWashGiveReweard();
	void RACheckFanFanGiveReward();
	void RACheckContinueChongzhiGiveReward();
	void RACheckContinueChongzhiGiveRewardChu();
	void RACheckContinueChongzhiGiveRewardGao();
	void RACheckContinueConsumeGiveReward(bool is_activity_over = true);
	void OnRaCheckArmyDayWinnerGiveReward();
	void RACheckCirculationChongzhiGiveReward();
	void RACheckXianyuanTreasMailReward();
	void RACheckKingdrawReturnReward();
	void RACheckLevelLotteryReward();
	void RACheckZhenbaogeReward();
	void RACheckMoneyTreeReward();
	void RACheckLimitTimeRebateReward();

	void RACheckHaloUpgradeGiveReward();
	void RACheckFootPrintUpgradeGiveReward();
	void RACheckFightMountUpgradeGiveReward();
	void RACheckShengongUpgradeGiveReward();
	void RACheckShenyiUpgradeGiveReward();
	void RACheckShakeMoneyGiveReward();
	void RACheckBuyOneGetOneFreeReward();
	void RACheckVersionContinueChongzhiGiveReward();

	// 开服活动
	void RACheckRoleUplevelGiveReweard();
	void RACheckPataGiveReweard();
	void RACheckExpFbGiveReweard();
	void RACheckUpgradeMountGiveReweard();
	void RACheckUpgradeFootprintGiveReweard();
	void RACheckUpgradeWingGiveReweard();
	void RACheckUpgradeShengongGiveReweard();
	void RACheckUpgradeShenyiGiveReweard();
	void RACheckFirstChargeTuanUpgradeGiveReweard();
	void RACheckDayTotalChargeUpgradeGiveReweard();
	void RACheckMountUpgradeTotalGiveReweard();
	void RACheckFootprintUpgradeTotalGiveReweard();
	void RACheckWingUpgradeTotalGiveReweard();
	void RACheckShengongUpgradeTotalGiveReweard();
	void RACheckShenyiUpgradeTotalGiveReweard();
	void RACheckMountUpgradeRankGiveReweard();
	void RACheckFootprintUpgradeRankGiveReweard();
	void RACheckWingUpgradeRankGiveReweard();
	void RACheckShengongUpgradeRankGiveReweard();
	void RACheckShenyiUpgradeRankGiveReweard();
	void RACheckEquipStrengthTotalLevelGiveReweard();
	void RACheckStoneTotalLevelGiveReweard();
	void RACheckHaloCapabilityRankGiveReweard();
	void RACheckStoneTotalLevelRankGiveReweard();
	void RACheckBossKillerGiveReweard();
	void RACheckXianNvTotalRankGiveReweard();
	void RACheckJingLingTotalRankGiveReweard();
	void RACheckFightMountTotalRankGiveReweard();
	void RACheckRoleTotalCapRankGiveReweard();
	void RACheckYaoShiUpgradeGiveReward();
	void RACheckTouShiUpgradeGiveReward();
	void RACheckQiLinBiUpgradeGiveReward();
	void RACheckMaskUpgradeGiveReward();
	void RACheckXianBaoUpgradeGiveReward();
	void RACheckLingZhuUpgradeGiveReward();

	void AddXingzuoYijiGatherBox(int type);

	// --------------------------------------------------------------------------------------------------------
	// 其他
	// --------------------------------------------------------------------------------------------------------
	void SendServerTime();
	void SendUpdateNoticeInfo();
	void OnFetchUpdateNoticeReward();

	void OnConsumeGold(long long consume_gold);
	void OnConsumeCoin(long long consume_coin);
	void OnMentalityGenguLevelUp();
	void OnMentalityBaseLevelUp();
	void OnPutonEquip();
	void OnStrengthenEquip(int equip_index, int old_level, int to_level);
	void OnChestShopXunBao(int count, bool is_free);
	void OnStoneUplevel(int stone_slot, int old_level, int to_level);
	void OnStrengthenMount(int strength_level);
	void OnStrengthenShiZhuang(int strength_level);
	void OnEquipUpLevel();
	void OnRoleUpgradeLevel(int ole_level, int level);
	void OnMountUpgrade(int old_grade, int to_grade);
	void OnWingUpgrade(int old_grade, int to_grade);
	void OnVipQifu(int qifu_type, int qifu_times);
	void OnJoinGuild(GuildID guild_id);
	void OnHaloUpgrade(int old_grade, int to_grade);
	void OnFootPrintUpgrade(int old_grade, int to_grade);
	void OnFightMountUpgrade(int old_grade, int to_grade);
	void OnShengongUpgrade(int old_grade, int to_grade);
	void OnShenyiUpgrade(int old_grade, int to_grade);
	void OnLingChongUpgrade(int old_grade, int to_grade);
	void OnLingGongUpgrade(int old_grade, int to_grade);
	void OnLingQiUpgrade(int old_grade, int to_grade);

	void OnActiveDegreeComplete(int active_degree_type);
	void OnKillWorldBoss(Role *role);
	void OnKillBoss(int boss_id);
	void OnCombineServerKillBossActivity(int boss_level);
	void OnGiveFlower(int flower_num);
	void OnChangeCapability(int cap_type);
	void OnGetTitleOwnerInfo();

	void OnYaoShiUpgrade(int old_grade, int to_grade);
	void OnTouShiUpgrade(int old_grade, int to_grade);
	void OnQiLinBiUpgrade(int old_grade, int to_grade);
	void OnMaskUpgrade(int old_grade, int to_grade);
	void OnXianBaoUpgrade(int old_grade, int to_grade);
	void OnLingZhuUpgrade(int old_grade, int to_grade);

	// 限时豪礼（购买）
	void OnRATimeLimitLuxuryGiftBagOperaReq(int opera_type, int param);
	void OnRATimeLimitLuxuryGiftBagBuy(int seq);
	void SendRATimeLimitLuxuryGiftBagInfo();

	// 秘境寻宝3 
	void OnRaMiJingXunBao3OperReq(int opera_type, int param);
	void OnRAMiJingXunBao3Tao(int type);
	void SendRAMiJingXunBao3Info();
	void ReissueMiJingXunBao3FetchPersonalReward();
	void OnRAMiJingXunBao3FetchPersonalReward(int seq);

	// 欢乐砸蛋
	void OnRaHuanLeZaDanOperReq(int opera_type, int param);
	void OnRAHuanLeZaDanTao(int type);
	void SendRAHuanLeZaDanInfo();
	void ReissueHuanLeZaDanFetchPersonalReward();
	void OnRAHuanLeZaDanFetchPersonalReward(int seq);

	// 欢乐摇奖
	void OnRaHuanLeYaoJiangOperReq(int opera_type, int param);
	void OnRAHuanLeYaoJiangTao(int type);
	void SendRAHuanLeYaoJiangInfo();
	void ReissueHuanLeYaoJiangFetchPersonalReward();
	void OnRAHuanLeYaoJiangFetchPersonalReward(int seq);

	// 角色上线需要发送随机活动信息入口
	void SendRandActivityInfo();

	// 消费好礼
	void OnRAExpenseNiceGiftOperReq(int opera_type, int param);
	void SendRAExpenseNiceGiftInfo();
	void OnRAExpenseNiceGiftYaoJiang();
	void OnRAExpenseNiceGiftFetchReward();
	void OnRAExpenseNiceGiftFetchGrandTotalReward(int seq);
	void OnRAExpenseNiceGiftConsumeGold(int consume_gold);
	void OnRAExpenseNiceGiftCheckGiveReward();

	// 版本累计充值
	void OnRAVersionTotalChargeOperaReq(int opera_type, int param);
	void OnRAVersionTotalChargeCheckChongzhi(int chongzhi);
	void RACheckVersionTotalChargeGiveReward();
	void SendRAVersionTotalChargeInfo();
	void OnRAVersionTotalChargeFetchReward(int seq);

	// 版本连续充值
	void OnRAVersionContinueGhargeOperaReq(int opera_type, int param1);							// 连续充值活动请求	
	void OnRAVersionContinueChargeAddChongzhi(int chongzhi);
	void SendRAVersionContinueChargeActivityInfo();
	void OnRAVersionContinueChargeFetchReward(int day_index);


	// 累计充值5(新三件套)
	void RACheckTotalCharge5RewardCheck();
	void OnRATotalCharge5CheckChongzhi(int chongzhi);
	void OnSendTotalCharge5Info();

	// 欢乐摇奖2
	void OnRaHuanLeYaoJiang2OperReq(int opera_type, int param);
	void OnRAHuanLeYaoJiang2Tao(int type);
	void SendRAHuanLeYaoJiang2Info();
	void ReissueHuanLeYaoJiang2FetchPersonalReward();
	void OnRAHuanLeYaoJiang2FetchPersonalReward(int seq);

	//  灵宠进阶
	void OnRALingChongUpgradeOperaReq(int opera_type, int param);
	void SendRALingChongUpgradeInfo();
	void OnRALingChongUpgradeFetchReward(int seq);
	void CheckRALingChongUpgradeReward();

	// 灵弓
	void OnRALingGongUpgradeOperaReq(int opera_type, int param);
	void SendRALingGongUpgradeInfo();
	void OnRALingGongUpgradeFetchReward(int seq);
	void CheckRALingGongUpgradeReward();

	// 灵骑
	void OnRALingQiUpgradeOperaReq(int opera_type, int param);
	void SendRALingQiUpgradeInfo();
	void OnRALingQiUpgradeFetchReward(int seq);
	void CheckRALingQiUpgradeReward();

	// 线下单笔充值0
	void SendRAOfflineSingleChargeInfo(int activity_type);
	void OnRAOfflineSingleChargeCheckCharge0(long long gold_num);
	void CheckRAOfflineSingleChargeReward0();

	// 线下单笔充值1
	void OnRAOfflineSingleChargeCheckCharge1(long long gold_num);
	void CheckRAOfflineSingleChargeReward1();
	// 线下单笔充值2
	void OnRAOfflineSingleChargeCheckCharge2(long long gold_num);
	void CheckRAOfflineSingleChargeReward2();

	// 线下累计充值0
	void OnSendOfflineTotalChargeInfo(int activity_type);
	void RACheckOfflineTotalChargeRewardCheck0();
	void OnRAOfflineTotalChargeCheckChongzhi0(int chongzhi);
	void CheckRAOfflineTotalChargeReward0();

	// 线下累计充值1
	void RACheckOfflineTotalChargeRewardCheck1();
	void OnRAOfflineTotalChargeCheckChongzhi1(int chongzhi);
	void CheckRAOfflineTotalChargeReward1();

	// 线下累计充值2
	void RACheckOfflineTotalChargeRewardCheck2();
	void OnRAOfflineTotalChargeCheckChongzhi2(int chongzhi);
	void CheckRAOfflineTotalChargeReward2();

	// ------------------------------
	// 植树
	// ------------------------------
	int GetRAPlantingTreePlantingTimes() { return m_activity_info.ra_planting_tree_planting_times; }
	int GetRAPlantingTreeWateringTimes() { return m_activity_info.ra_planting_tree_watering_times; }
	void SendRAPlantingTreeRankInfo(int rank_type);
	void SendRAPlantingTreeTreeInfo(int scene_id, ObjID obj_id);
	void SendRAPlantingTreeMiniMapInfo(int scene_id);
	void OnRAPlantingTreeOperaReq(int opera_type, int param1, int param2);					// 植树活动请求
	bool OnRAPlantingTreePlanting();
	void OnRAPlantingTreeWatering(int gather_id, ObjID obj_id);
	bool CanRAPlantingTreeWatering(int gather_id, int obj_id);
	void RACheckPlantingTreeCanyuReward();

	// ------------------------------
	// 消费好礼2
	// ------------------------------
	void OnRAExpenseNiceGift2OperReq(int opera_type, int param);
	void SendRAExpenseNiceGift2Info();
	void OnRAExpenseNiceGift2YaoJiang();
	void OnRAExpenseNiceGift2FetchReward();
	void OnRAExpenseNiceGift2FetchGrandTotalReward(int seq);
	void OnRAExpenseNiceGift2ConsumeGold(int consume_gold);
	void OnRAExpenseNiceGift2CheckGiveReward();

	// ------------------------------
	// 充值排行2
	// ------------------------------
	void OnRAChongzhiRank2Chongzhi(int gold_num);
	void SendRAChongzhiRank2Info();
	int GetRAChongzhiRank2ChongzhiNum() { return m_activity_info.ra_chongzhi_rank2_chongzhi_num; }
	unsigned int GetRAChongzhiRank2ChongzhiTimestamp() { return m_activity_info.ra_chongzhi_rank2_chongzhi_last_timestamp; }

	// ------------------------------
	// 消费排行2
	// ------------------------------
	void OnRAConsumeGoldRank2ConsumeGold(int consume_gold);
	void SendRAConsumeGoldRank2Info();
	int GetRAConsumeGoldRank2ConsumeGoldNum() { return m_activity_info.ra_consume_gold_rank2_consume_gold_num; }
	unsigned int GetRAConsumeGoldRank2ConsumeTimestamp() { return m_activity_info.ra_consume_gold_rank2_consume_last_timestamp; }

	// ------------------------------
	// 登录活跃有礼
	// ------------------------------
	void OnRALoginActiveGiftReq(int opera_type, int param1, int param2);
	void OnRALoginActiveGiftFetchLoginReward(int gift_type, int seq);
	void OnRALoginActiveGiftLogin();
	void SendRALoginActiveGiftInfo();

	// ------------------------------
	// 疯狂礼包
	// ------------------------------
	void OnRACrazyGiftReq(int opera_type, int param1, int param2);
	void OnRACrazyGiftBuyGift(int gift_type, int seq);
	void SendRACrazyGiftInfo();

private:
	void RandActivityOnRoleLogin();
	void CheckInitRandActivity(int rand_act_type, bool is_force = false);

	Role *m_role;
	CharIntAttrs m_attrs_add;																// 各属性加成数值
	int m_temp_zhanzhang_side;																// 战场那一边 仅仅用户判定敌我关系使用 不保存
	RoleActivityParam m_activity_info;
	int m_xianmengzhan_defend_area;															// 仙盟战 - 守卫据点(不保存)
	bool m_is_first_update;																	// 是否第一次update
	int m_yizhandaodi_jisha_count;															// 一站到底 击杀数（不保存）

	int m_guild_xianci_tongbi_gather_type;													// 天赐铜币 采集物类型(不保存)


};

#define RAND_CHECKINIT_AND_GIVE_REWRAD(rand_activity_type, give_rewared_fun)\
{\
	this->CheckInitRandActivity(rand_activity_type);\
	if (!ActivityShadow::Instance().IsRandActivityOpen(rand_activity_type))\
	{\
		this->give_rewared_fun();\
	}\
}

#define TRY_GIVE_REWRAD_ON_OPEN_RAND_ACT(rand_activity_type, as, give_rewared_fun)\
{\
	if (rand_activity_type == as->activity_type && ACTIVITY_STATUS_CLOSE == as->status)\
	{\
		for (SceneList::Iterator i = m_scene_list.Beg(); i != m_scene_list.End(); ++i)\
		{\
			Scene *scene = *i;\
			if (NULL == scene) continue;\
			for (int j = 0; j < (int)scene->RoleNum(); ++ j)\
			{\
				Role *temp_role = scene->GetRoleByIndex(j);\
				if (NULL != temp_role && Obj::OBJ_TYPE_ROLE == temp_role->GetObjType())\
				{\
					temp_role->GetRoleActivity()->give_rewared_fun();\
				}\
			}\
		}\
	}\
}\

#endif // __ROLE_ACTIVITY_HPP__


