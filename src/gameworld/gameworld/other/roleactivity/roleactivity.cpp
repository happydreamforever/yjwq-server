#include "roleactivity.hpp"
#include "world.h"
#include "engineadapter.h"
#include "obj/character/role.h"
#include "obj/otherobj/gatherobj.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "monster/monsterpool.h"
#include "scene/scene.h"
#include "scene/speciallogic/worldspecial/specialshuijing.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "task/taskpool.h"
#include "other/event/eventhandler.hpp"
#include "other/route/mailroute.hpp"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/randactivityconfig.hpp"
#include "config/activityconfig/closedbetaconfig.hpp"
#include "global/combineserveractivity/combineserveractivityconfig.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "protocal/msgactivity.hpp"
#include "protocal/msgserver.h"
#include "gameworld/gamelog.h"
#include "item/itempool.h"
#include "item/other/otheritem.hpp"
#include "global/guild/roleguild.hpp"
#include "global/worldstatus/worldstatus.hpp"
#include "gameworld/gameworld/global/guild/guild.hpp"
#include "gameworld/gameworld/global/usercache/usercache.hpp"
#include "config/activityconfig/chongzhiconfig.hpp"
#include "global/combineserveractivity/combineserveractivitymanager.hpp"
#include "config/activityconfig/opengameactivityconfig.hpp"
#include "config/updatenoticeconfig.hpp"
#include "item/knapsack.h"
#include "other/vip/vip.hpp"
#include "other/capability/capability.hpp"


RoleActivity::RoleActivity()
	: m_role(NULL), m_temp_zhanzhang_side(-1), m_xianmengzhan_defend_area(-1), m_is_first_update(true),
	m_yizhandaodi_jisha_count(0), m_guild_xianci_tongbi_gather_type(0)
{

}

RoleActivity::~RoleActivity()
{

}

void RoleActivity::Init(Role *role, const RoleActivityParam &p)
{
	m_role = role;

	memcpy(&m_activity_info, &p, sizeof(RoleActivityParam));

	if (m_activity_info.has_clear_chongzhi_reward_fetch_flag <= 0)
	{
		m_activity_info.has_clear_chongzhi_reward_fetch_flag = 1;
		m_activity_info.chongzhi_reward_fetch_flag = 0;
	}

	if (0 == m_activity_info.ra_promoting_position_start_pos.move_data)
	{
		m_activity_info.ra_promoting_position_start_pos.circle_type = m_activity_info.ra_promoting_position_start_pos_not_use.circle_type;
		m_activity_info.ra_promoting_position_start_pos.position = m_activity_info.ra_promoting_position_start_pos_not_use.position;

		m_activity_info.ra_promoting_position_start_pos.move_data = 1;
	}

	if (0 == m_activity_info.ra_personal_panic_buy_is_use_new_data)
	{
		m_activity_info.ra_personal_panic_buy_is_use_new_data = 1;

		UNSTD_STATIC_CHECK(sizeof(m_activity_info.ra_personal_panic_buy_numlist) >= sizeof(m_activity_info.ra_personal_panic_buy_numlist_old));
		memcpy(m_activity_info.ra_personal_panic_buy_numlist, m_activity_info.ra_personal_panic_buy_numlist_old, sizeof(m_activity_info.ra_personal_panic_buy_numlist_old));
	}

	// 判断合服活动攻城战胜利次数
	if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_COMBINE_SERVER) && ActivityShadow::Instance().IsCSASubActivityOpen(CSA_SUB_TYPE_GONGCHENGZHAN))
	{
		int winner_id = CombineServerActivityManager::Instance().GetCSAGongchengzhanChengzhuUID();
		int winner_lover_id = CombineServerActivityManager::Instance().GetCSAGongchengzhanChengzhuLoverUID();

		if (winner_id == m_role->GetUID() || winner_lover_id == m_role->GetUID())
		{
			if (0 == m_activity_info.csa_had_add_gongchengzhan_win_times)
			{
				++m_activity_info.csa_gongchengzhan_win_times;
				m_activity_info.csa_had_add_gongchengzhan_win_times = 1;
			}
		}
	}
}

void RoleActivity::GetInitParam(RoleActivityParam *p)
{
	memcpy(p, &m_activity_info, sizeof(RoleActivityParam));
}

/*
 * 写此函数时要考虑跨服里面执行这个函数时的情况！在跨服里，随机活动是不开启的
 * 所以要求：新加的活动，除非策划要求，否则默认不在清理数据之前判断活动是否开启
 */
void RoleActivity::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid) return;

	{
		// 普通数据
		m_activity_info.guild_monster_finish_seq = 0;

		m_activity_info.day_consume_coin = 0;
		m_activity_info.day_consume_gold = 0;

		this->SendGuildMonsterInfo();
		this->SendServerTime();
	}

	{
		// 仙盟副本 重置后可进其它仙盟打仙盟副本
		m_activity_info.guildfb_first_enter_guild_id = 0;
	}

	{
		//活跃奖励活动活跃度度
		m_activity_info.ra_day_active_degree_active_count = 0;
		m_activity_info.ra_day_active_degree_fetch_reward_flag = 0;
	}

	{
		//随机活动
		this->RACheckDayActiveDegreeGiveReward();
	}

	ClockReturnDayItem *old_day = (ClockReturnDayItem*)&old_dayid;
	ClockReturnDayItem *now_day = (ClockReturnDayItem*)&now_dayid;
	if (NULL == old_day || NULL == now_day)
	{
		return;
	}

	int day_change_count = CalcDayIndexWithClockDayItem(old_day, now_day); // 切天数

	{
		// 充值相关

// 		// 检查日常累计充值阶段
// 		{
// 			this->CheckDailyTotalChongzhiStage();
// 		}
// 
// 		// 每日充值奖励相关的逻辑
// 		if (m_activity_info.day_chongzhi > 0)
// 		{
// 			if (0 != m_activity_info.is_daily_first_chongzhi_open && 0 == m_activity_info.is_daily_first_chongzhi_fetch_reward)
// 			{
// 				int week_dayidx = m_activity_info.daily_chongzhi_week_day_idx;
// 				const ChongzhiDailyFirstRewardConfig::ConfigItem *daily_cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetDailyFirstReward(week_dayidx);
// 				if (NULL != daily_cfg_item)
// 				{
// 					const ItemBase *item_base = ITEMPOOL->GetItem(daily_cfg_item->first_recharge_reward_item.item_id);
// 					if (NULL != item_base)
// 					{
// 						// 发送每日首冲奖励
// 						static MailContentParam contentparam; contentparam.Reset();
// 						contentparam.item_list[0].item_id = daily_cfg_item->first_recharge_reward_item.item_id;
// 						contentparam.item_list[0].num = daily_cfg_item->first_recharge_reward_item.num;
// 						contentparam.item_list[0].is_bind = (daily_cfg_item->first_recharge_reward_item.is_bind) ? 1 : 0;
// 						contentparam.item_list[0].invalid_time = item_base->CalInvalidTime();	
// 
// 						// 额外奖励
// 						const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();
// 						if (m_activity_info.daily_first_chongzhi_times >= other_cfg.daily_first_recharge_extra_reward_need_times)
// 						{
// 							const ItemBase *extra_item_base = ITEMPOOL->GetItem(other_cfg.daily_first_recharge_extra_reward_item.item_id);
// 							if (NULL != extra_item_base)
// 							{
// 								contentparam.item_list[1].item_id = other_cfg.daily_first_recharge_extra_reward_item.item_id;
// 								contentparam.item_list[1].num = other_cfg.daily_first_recharge_extra_reward_item.num;
// 								contentparam.item_list[1].is_bind = (other_cfg.daily_first_recharge_extra_reward_item.is_bind) ? 1 : 0;
// 								contentparam.item_list[1].invalid_time = extra_item_base->CalInvalidTime();
// 							}
// 						}
// 
// 						int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_daily_first_recharge_reward_content);
// 						if (length > 0)
// 						{
// 							MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
// 							m_activity_info.is_daily_first_chongzhi_fetch_reward = 1;
// 
// 							if (m_activity_info.daily_first_chongzhi_times >= other_cfg.daily_first_recharge_extra_reward_need_times)
// 							{
// 								m_activity_info.daily_first_chongzhi_times -= other_cfg.daily_first_recharge_extra_reward_need_times;
// 							}
// 						}
// 					}
// 				}
// 			}
// 		}
// 
// 		// 特殊首冲相关逻辑
// 		{
// 			bool all_reward_fetch = true; 
// 			{
// 				int total_reward_count = LOGIC_CONFIG->GetChongzhiCfg().GetSpecialFirstRechargeRewardCount();
// 				for (int i = 0; i < total_reward_count; ++ i)
// 				{
// 					if (0 == (m_activity_info.special_first_chongzhi_fetch_reward_flag & (1 << i)))
// 					{
// 						all_reward_fetch = false;
// 					}
// 				}
// 			}
// 		}
// 
// 		if (0 != m_activity_info.special_first_chongzhi_timestamp)
// 		{
// 			m_activity_info.is_daily_first_chongzhi_open  = 1;
// 			m_activity_info.diff_wd_chongzhi_is_open = 1;
// 		}
// 
// 		{
// 			//每日累充检查邮件发放奖励并重置数据
// 			this->CheckDiffWeekdayTotalChongzhiRewrad();
// 
// 			m_activity_info.diff_wd_chongzhi_stage_fetch_flag = 0;
// 			m_activity_info.diff_wd_chongzhi_value = 0;
// 		}

		// 完成了首充才清理每日充值数据
		if (m_activity_info.first_chongzhi_fetch_reward_flag > 0)
		{
			if (m_activity_info.daily_activity_chongzhi > 0)
			{
				static MailContentParam contentparam; contentparam.Reset();
				for(int i = 0; i < MAX_DAILY_CHONGZHI_REWARD_COUNT; i++)
				{
					const DailyChongzhiRewradConfig *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiRewradConfig(m_role->GetLevel(), i);
					if (NULL == cfg)
					{
						break;;
					}

					if (m_activity_info.daily_activity_chongzhi >= cfg->need_total_chongzhi && (m_activity_info.daily_chongzhi_fetch_reward_flag & (1 << i)) == 0)
					{
						contentparam.AddItem(cfg->reward_item.item_id, cfg->reward_item.num, cfg->reward_item.is_bind);
					}
				}

				if (contentparam.item_count > 0)
				{
					SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_daily_first_recharge_reward_content);
					MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
			m_activity_info.daily_chongzhi_fetch_reward_flag = 0;
			m_activity_info.daily_activity_chongzhi = 0;
		}

		{
			// 每日充值2
			if (m_activity_info.day_chongzhi > 0)
			{
				// 补发领取的是上一次充值时候的奖励
				int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), m_activity_info.day_chongzhi_lastchongzhi_timestamp);

				static MailContentParam contentparam; contentparam.Reset();
				for(int i = 0; i < DAILY_CHONGZHI_REWRAD2_REQ_MAX; i++)
				{
					const DailyChongzhiRewrad2Config *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiRewrad2Config(m_role->GetLevel(), i, opengame_day);
					if (NULL == cfg)
					{
						break;;
					}

					if (m_activity_info.day_chongzhi >= cfg->need_chongzhi && (m_activity_info.daily_chongzhi_fetch_reward2_flag & (1 << i)) == 0)
					{
						for (int k = 0; k < cfg->reward_item_count && k < DAILY_CHONGZHI_REWRAD2_ITEM_COUNT_MAX; k++)
						{
							contentparam.AddItem(cfg->reward_item_list[k].item_id, cfg->reward_item_list[k].num, cfg->reward_item_list[k].is_bind);
							if (contentparam.item_count >= MAX_ATTACHMENT_ITEM_NUM)
							{
								SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_daily_recharge_reward2_content);
								MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, contentparam);
								contentparam.Reset();
							}
						}
					}
				}

				if (contentparam.item_count > 0)
				{
					SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_daily_recharge_reward2_content);
					MailRoute::MailToRole(m_role, SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
			m_activity_info.daily_chongzhi_fetch_reward2_flag = 0;
		}

		m_activity_info.daily_chongzhi_week_day_idx = -1;
		m_activity_info.is_daily_first_chongzhi_fetch_reward = 0;
		m_activity_info.ra_charge_reward_is_first = 1;

		// 七日返利领取标记
		m_activity_info.chongzhi_7day_reward_is_fetch = 0;
	}

	{
		memset(m_activity_info.collection_exchange_times, 0, sizeof(m_activity_info.collection_exchange_times));
		this->SendCollectExchangeInfo();
	}

	{
		// 水晶幻境
		m_activity_info.shuijing_gather_count = 0;
		m_activity_info.shuijing_free_relive_count = 0;
		m_activity_info.shuijing_day_bind_gold = 0;
		m_activity_info.shuijing_day_mojing = 0;
		m_activity_info.shuijing_day_shengwang = 0;
		SpecialShuiJing *shuijing_logic = (SpecialShuiJing *)m_role->GetScene()->GetSpecialLogic();
		if (NULL != shuijing_logic && Scene::SCENE_TYPE_SHUIJING == m_role->GetScene()->GetSceneType())
		{
			shuijing_logic->SendPlayerInfoToPlayer(m_role);
		}
	}

	{
		// 封测活动相关
		m_activity_info.cba_fetch_online_reward_flag = 0;
		m_activity_info.cba_has_fetch_login_reward = 0;
		m_activity_info.cba_join_activity_flag = 0;
		m_activity_info.cba_fetch_activity_reward_flag = 0;
		this->SendCloseBetaActivityInfo();
	}

	{
		// 随机活动
		this->RACheckDayChongZhiFanLiReward();
		this->RACheckDayConsumeGoldReward();
		this->RACheckShakeMoneyGiveReward();
		// 每日补发
		this->RACheckLoginGiftGiveReward_0();
		this->RACheckLoginGiftGiveReward_1();
		this->RACheckLoginGiftGiveReward_2();
		this->OnRALoginGiftLogin();
		this->OnRALoginGiftLogin_0();
		this->OnRALoginGiftLogin_1();
		this->OnRALoginGiftLogin_2();
		this->OnCSALoginGiftLogin();
		this->OnRAShouYouYuXiangOnDayChange();
		
		m_activity_info.ra_today_has_send_bipin_mail = 0;
		this->OnRABipinSendForenotice();

		{
			// 金银塔
			m_activity_info.ra_level_lottery_free_buy_times = 0;
		}

		{
			// 单笔充值随机活动
			m_activity_info.ra_danbi_chongzhi_reward_can_fetch_flag = 0;
			m_activity_info.ra_danbi_chongzhi_reward_has_fetch_flag = 0;
			SendRADanbiChongzhiInfo();
		}

		{
			this->RAResetDayChongzhiRankGoldNum();
			this->RAResetDayConsumeRankGoldNum();
		}

		{
			m_activity_info.ra_charge_repayment_reward_fetch_flag = 0;      // 充值反馈清理每日领取标记
			this->SendChargeRepaymentInfo();
		}

		{
			// 累计充值（天数）活动，每天重置充值状态
			m_activity_info.ra_total_charge_day_today_has_charged = 0;
		}

		{
			//限时兑换活动,每天重置兑换次数
			this->RAResetExchangTimes();
		}

		{	
			//每日爱一次
			m_activity_info.ra_daily_love_daily_first_flag = 1;
		}

		{
			// 累计充值3活动，切换阶段，重置总充值额度
			bool too_long = (day_change_count > 1); // 说明相隔上次登录差了1天以上，需要强制清理一下数据
			int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_3), EngineAdapter::Instance().Time());
			if (too_long || LOGIC_CONFIG->GetRandActivityCfg().CheckIsResetTotalCharge3Day(day_index))
			{
				m_activity_info.ra_total_charge_3_cur_total_charge = 0;
				m_activity_info.ra_total_charge_3_cur_has_fetch_flag = 0;

				this->OnSendTotalCharge3Info();
			}
		}

		// 怪物掉落活动
		m_activity_info.ra_any_monster_drop_today_add_rate = 0;


		{
			// 累计充值4活动，切换阶段，重置总充值额度
			bool too_long = (day_change_count > 1); // 说明相隔上次登录差了1天以上，需要强制清理一下数据
			int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_4), EngineAdapter::Instance().Time());
			if (too_long || LOGIC_CONFIG->GetRandActivityCfg().CheckIsResetTotalCharge4Day(day_index))
			{
				m_activity_info.ra_total_charge_4_cur_total_charge = 0;
				m_activity_info.ra_total_charge_4_cur_has_fetch_flag = 0;

				this->OnSendTotalCharge4Info();
			}
		}

		{
			// 挖矿重置免费挖次数
			m_activity_info.ra_mine_free_gather_times = LOGIC_CONFIG->GetRandActivityCfg().GetMineFreeGatherTimes();

			// 若全服换矿次数前一天清零了，则清空玩家领取标记
			//RandActivityMine *mine_activity = (RandActivityMine*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_MINE);
			//if (NULL == mine_activity)
			//{
			//	return;
			//}

			//if (mine_activity->IsPreDayClearRefreshTimes() && m_activity_info.ra_mine_cur_reward_fetch_flag != 0)
			//{
			//	m_activity_info.ra_mine_cur_reward_fetch_flag = 0;
			//}
		}

		// 天命卜卦每日免费卜卦次数
		m_activity_info.ra_tianming_free_chou_times = 0;

		// 翻翻转重置免费翻次数
		m_activity_info.ra_fanfan_cur_free_times = LOGIC_CONFIG->GetRandActivityCfg().GetFanFanFreeTimesPerDay();

		// 连续充值
		int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CHONGZHI), EngineAdapter::Instance().Time());
		if (m_activity_info.ra_continue_chongzhi_days != day_index)
		{
			m_activity_info.ra_continue_chongzhi_is_activity_over = 1;
		}

		m_activity_info.ra_continue_chongzhi_today_chongzhi = 0;

		this->SendRAContinueChongzhiActivityInfo();

		// 连充特惠初
		m_activity_info.ra_is_lei_chongzhi_chu = 0;
		m_activity_info.ra_continue_chongzhi_today_chongzhi_chu = 0;
		this->SendRAContinueChongzhiActivityInfoChu();

		// 连充特惠高
		m_activity_info.ra_is_lei_chongzhi_gao = 0;
		m_activity_info.ra_continue_chongzhi_today_chongzhi_gao = 0;
		this->SendRAContinueChongzhiActivityInfoGao();


		// 连续消费
		const RandActivityContinueConsumeRewardConfig * continue_consume_reward_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetContinueConsumeRewardInfoWithdayindex(m_activity_info.ra_continue_consume_the_last_time_consume_day_index);
		if (NULL != continue_consume_reward_cfg)
		{
			this->RACheckContinueConsumeGiveReward(false);

			int day_index = GetDayIndex(
				ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_CONTINUE_CONSUME),
				EngineAdapter::Instance().Time()) + 1;

			// 消费中断
			if (day_index - m_activity_info.ra_continue_consume_the_last_time_consume_day_index > 1)
			{
				m_activity_info.ra_continue_consume_days = 0;
			}
			else
			{
				if (m_activity_info.ra_continue_consume_today_consume_gold_total < continue_consume_reward_cfg->need_consume_gold)
				{
					m_activity_info.ra_continue_consume_days = 0;
				}
			}

			m_activity_info.ra_continue_consume_today_consume_gold_total = 0;
			m_activity_info.ra_continue_consume_cur_consume_gold = 0;

			this->SendRAContinueConsumeActivityInfo();
		}

		// 军歌嘹亮
		m_activity_info.ra_army_day_active_degree_exchange_flag = 0;
		this->SendArmyDayInfo();

		// 个人抢购
		memset(m_activity_info.ra_personal_panic_buy_numlist, 0, sizeof(m_activity_info.ra_personal_panic_buy_numlist));
		this->SendRAPersonalPanicBuyInfo();
		
		// 至尊幸运
		m_activity_info.ra_extreme_lucky_day_free_draw_times = 0;
		m_activity_info.ra_extreme_lucky_flush_times = 0;
		this->SendRAExtremeLuckyAllInfo();
	
		// 首充团购
		{
			int index = RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN - RAND_ACTIVITY_TYPE_OPEN_SERVER_BEGIN;
			if (index >= 0 && index < OPEN_SERVER_ACTIVITY_COUNT)
			{
				OpenServerSubActivityInfo &info = m_activity_info.open_server_sub_info_list[index];
				if (0 != info.join_timestamp)
				{
					const RandActivityOpenServerRewardItemConfig *cfg = NULL;

					for (int i = 1; i < RAND_ACTIVITY_OPEN_SERVER_REWARD_COUNT_MAX; i++)
					{
						if (0 == (info.reward_flag & (1 << i)))
						{
							cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityOpenServerRewardConfig(RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN, i, true);
							if (NULL == cfg)
							{
								break;
							}

							if (m_activity_info.day_chongzhi < cfg->cond1 || WorldStatus::Instance().GetCommonData().yesterday_chongzhi_role_count < cfg->cond2)
								continue;

							info.reward_flag |= (1 << i);

							static MailContentParam contentparam; contentparam.Reset();

							for (int k = 0; k < cfg->reward_item_count && k < MAX_ATTACHMENT_ITEM_NUM; k++)
							{
								const ItemBase *item_base = ITEMPOOL->GetItem(cfg->reward_item_list[k].item_id);
								if (NULL != item_base)
								{
									contentparam.item_list[contentparam.item_count].item_id = cfg->reward_item_list[k].item_id;
									contentparam.item_list[contentparam.item_count].num = cfg->reward_item_list[k].num;
									contentparam.item_list[contentparam.item_count].is_bind = cfg->reward_item_list[k].is_bind;
									contentparam.item_list[contentparam.item_count].invalid_time = item_base->CalInvalidTime();
									contentparam.item_count++;
								}
							}

							int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_first_charge_tuan_content);

							if (length > 0)
							{
								MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
							}
						}
					}
				}

				info.reward_flag = 0;
			}
		}

		{
			// 每日累计充值
			int index = RAND_ACTIVITY_TYPE_DAY_TOTAL_CHARGE - RAND_ACTIVITY_TYPE_OPEN_SERVER_BEGIN;
			if (index >= 0 && index < OPEN_SERVER_ACTIVITY_COUNT)
			{
				m_activity_info.open_server_sub_info_list[index].reward_flag = 0;
			}
		}

		{
			//疯狂摇钱树
			m_activity_info.ra_shakemoney_fetched_num = 0;
			m_activity_info.ra_shakemoney_history_chongzhi_num = 0;
		}

		{
			// 新聚宝盆
			if (m_activity_info.new_cornucopia_value > 0)
			{
				this->NewCornucopiaUpdateTaskInfo();

				int percent = LOGIC_CONFIG->GetRandActivityCfg().GetNewCornucopiaPercent();
				const RandActivityNewCornucopiaConfig *cfg = LOGIC_CONFIG->GetRandActivityCfg().GetRandActivityNewCornucopiaConfig(m_activity_info.new_cornucopia_day_index);
				if (NULL != cfg)
				{
					for (int i = 0; i < RA_NEW_CORNUCOPIA_TASK_TYPE_MAX; i++)
					{
						if (cfg->item_list[i].task_value > 0 && m_activity_info.new_cornucopia_task_value_list[i] >= cfg->item_list[i].task_value)
						{
							percent += cfg->item_list[i].add_percent;
						}
					}
				}

				int reward_bind_gold = m_activity_info.new_cornucopia_value * percent / 100;

				static MailContentParam contentparam; contentparam.Reset();
				contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = reward_bind_gold;
				int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_new_cornucopia_reward_content);
				if (length > 0)
				{
					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}

				m_activity_info.new_cornucopia_value = 0;
				m_activity_info.new_cornucopia_total_reward_flag = 0;
				memset(m_activity_info.new_cornucopia_task_value_list, 0, sizeof(m_activity_info.new_cornucopia_task_value_list));
				this->NewCornucopiaUpdateTaskInfo();

				this->SendRANewCornucopiaInfo();
			}
		}
	}

	{
		// 经验炼制
		m_activity_info.refine_today_buy_time = 0;
		this->SendRAExpRefineInfo();
	}

	{
		// 开服投资
		this->AddOpenServerInvestFinishParam(RandActivityOpenServerInvestOtherCfg::INVEST_TPYE_BIPIN, 0);
		m_activity_info.ra_open_server_invest_is_add_active_param = 0;
	}

	{
		memset(m_activity_info.xingzuoyiji_gather_box_num, 0, sizeof(m_activity_info.xingzuoyiji_gather_box_num));
	}

	// 限时秒杀
	m_activity_info.ra_rush_buying_cur_pahse = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingPhase(EngineAdapter::Instance().Time());
	memset(m_activity_info.ra_rush_buying_item_buying_times, 0, sizeof(m_activity_info.ra_rush_buying_item_buying_times));

	this->SendRARushBuyingAllInfo();

	//合服boss
	m_activity_info.csa_boss_daily_kill_count = 0;

	// 幻装商店
	this->RACheckMagicShopGiveReward();
	m_activity_info.ra_magic_shop_buy_flag = 0;
	m_activity_info.ra_magic_shop_fetch_reward_flag = 0;
	m_activity_info.ra_magic_shop_chongzhi_value = 0;

	this->SendRAMagicShopAllInfo();

	{
		// 限时反馈
		m_activity_info.ra_limit_time_rebate_cur_day_is_chongzhi = 0;
		m_activity_info.ra_limit_time_rebate_cur_day_chongzhi = 0;
		this->SendLimitTimeRebateInfo();
	}

	// 限时礼包
	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIME_LIMIT_GIFT))
	{
		this->RACheckTimeLimitGiftReward();
		m_activity_info.ra_time_limit_gift_open_flag = 1;
		m_activity_info.ra_time_limit_gift_begin_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		this->SendRATimeLimitGiftInfo();
	}

	// 限时豪礼
	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LIMIT_LUXURY_GIFT_BAG_GIFT))
	{
		m_activity_info.ra_time_limit_luxury_gift_open_flag = 1;
		m_activity_info.ra_time_limit_luxury_gift_bag_begin_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		this->SendRATimeLimitLuxuryGiftBagInfo();
	}

	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MIJINGXUNBAO3))
	{
		m_activity_info.ra_mijingxunbao3_next_free_tao_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		m_activity_info.ra_mijingxunbao3_daily_free_times = LOGIC_CONFIG->GetRandActivityCfg().GetMiJingXunBao3FreeTimes();
		this->SendRAMiJingXunBao3Info();
	}

	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HUANLE_ZADAN))
	{
		m_activity_info.ra_huanlezadan_next_free_tao_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		m_activity_info.ra_huanlezadan_daily_free_times = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeZaDanFreeTimes();
		this->SendRAHuanLeZaDanInfo();
	}

	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_HUANLE_YAOJIANG))
	{
		m_activity_info.ra_huanleyaojiang_next_free_tao_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		m_activity_info.ra_huanleyaojiang_daily_free_times = LOGIC_CONFIG->GetRandActivityCfg().GetHuanLeYaoJiangFreeTimes();
		this->SendRAHuanLeYaoJiangInfo();
	}

	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CIRCULATION_CHONGZHI_2))
	{
		this->RACheckCirculationChongzhiSecondReward();
	}

	// 消费返利
	{
		this->RACheckConsumeGoldRewardAutoFetch();
		m_activity_info.ra_consume_gold_reward_consume_gold = 0;
		m_activity_info.ra_consume_gold_reward_activity_day = 0;
		m_activity_info.ra_consume_gold_reward_fetch_flag = 0;
		m_activity_info.ra_consume_gold_reward_today_vip_level = m_role->GetVip()->GetVipLevel();
		this->SendRAConsumeGoldRewardInfo();
	}

	{
		// 狂返元宝
		m_activity_info.ra_chongzhi_crazy_rebate_day_chongzhi_total_count = 0;
		m_activity_info.ra_chongzhi_crazy_rebate_had_rebete_count = 0;
		this->SendRaCrazyRebateChongzhiInfo();
	}

	{
		++m_activity_info.csa_touzjihua_login_day;
		this->SendCSATouzijihuaInfo();
	}

	{
		memset(m_activity_info.collection_exchange_2_times, 0, sizeof(m_activity_info.collection_exchange_2_times));
		this->SendCollectSecondExchangeInfo();
	}

	{
		m_activity_info.day_chongzhi = 0;
		m_activity_info.day_chongzhi_lastchongzhi_timestamp = 0;
	}

	//if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_VERSIONS_CONTINUE_CHARGE))
	{
		// 版本连续充值
		m_activity_info.ra_version_is_lei_chongzhi = 0;
		m_activity_info.ra_version_continue_chongzhi_today_chongzhi = 0;
		this->SendRAVersionContinueChargeActivityInfo();
	}

	{
		// 消费好礼
		m_activity_info.ra_expense_nice_gift_consume_gold_num = 0;
		m_activity_info.ra_expense_nice_gift_daily_consume_gold_num = 0;
		m_activity_info.ra_expense_nice_gift_residue_consume_gold_num = 0;
		m_activity_info.ra_expense_nice_gift_yaojiang_num = 0;
		m_activity_info.ra_expense_nice_gift_can_choujiang_times = 0;
		this->OnRAExpenseNiceGiftCheckGiveReward();
	}

	{
		// 消费好礼2
		this->OnRAExpenseNiceGift2CheckGiveReward();
		m_activity_info.ra_expense_nice_gift2_consume_gold_num = 0;
		m_activity_info.ra_expense_nice_gift_join_timestamp = 0;
		m_activity_info.ra_expense_nice_gift2_rest_consume_gold_num = 0;
		m_activity_info.ra_expense_nice_gift2_rest_choujiang_times = 0;
		m_activity_info.ra_expense_nice_gift2_grand_total_has_fetch_flag = 0;
		m_activity_info.ra_expense_nice_gift2_grand_total_can_fetch_flag = 0;
		m_activity_info.ra_expense_nice_gift2_get_choujiang_times = 0;
		m_activity_info.ra_expense_nice_gift2_reward_seq = 0;
		m_activity_info.ra_expense_nice_gift2_reward_num = 0;
	}

	{
		// 登录活跃有礼
		m_activity_info.ra_login_active_gift_today_is_login = 0;
		m_activity_info.ra_login_active_gift_login_fetch_flag = 0;
		m_activity_info.ra_login_active_gift_vip_fetch_flag = 0;

		this->OnRALoginActiveGiftLogin();
	}

	{
		// 累计充值5活动，切换阶段，重置总充值额度
		bool too_long = (day_change_count > 1); // 说明相隔上次登录差了1天以上，需要强制清理一下数据
		int day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_TOTAL_CHARGE_FIVE), EngineAdapter::Instance().Time());
		if (too_long || LOGIC_CONFIG->GetRandActivityCfg().CheckIsResetTotalCharge5Day(day_index))
		{
			m_activity_info.ra_total_charge_5_cur_total_charge = 0;
			m_activity_info.ra_total_charge_5_cur_has_fetch_flag = 0;

			this->OnSendTotalCharge5Info();
		}

		m_activity_info.ra_total_charge_5_cur_total_charge = 0;
	}

	this->SendChongZhiInfo();
}

void RoleActivity::OnWeekChange()
{
	
}

void RoleActivity::OnDie(ObjID killer_objid)
{
	
}

void RoleActivity::OnRoleLogin()
{
	this->RandActivityOnRoleLogin();
	this->OnRALoginGiftLogin();
	this->OnCSALoginGiftLogin();

// 	this->SyncGuildBeastInfo();

	this->SyncGuildFbStatus();
	this->SyncGuildBonfireStatus();

	if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_COMBINE_SERVER))
	{
		this->OnCombineServerActivityOpen();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GOLDEN_PIG))
	{
		this->RAGoldenPigSendBossState();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OPEN_SERVER_INVEST))
	{
		this->SendRAOpenServerInvestInfo();
	}

	this->CheckRAMountUpgradeReward();
	this->CheckRAWingUpgradeReward();
	this->CheckRAHaloUpgradeReward();
	this->CheckRAFootPrintUpgradeReward();
	this->CheckRAFightMountUpgradeReward();
	this->CheckRAShengongUpgradeReward();
	this->CheckRAShenyiUpgradeReward();
	this->CheckRAYaoShiUpgradeReward();
	this->CheckRATouShiUpgradeReward();
	this->CheckRAQiLinBiUpgradeReward();
	this->CheckRAMaskUpgradeReward();
	this->CheckRAXianBaoUpgradeReward();
	this->CheckRALingZhuUpgradeReward();
	this->CheckRALingChongUpgradeReward();	
	this->CheckRALingGongUpgradeReward();
	this->CheckRALingQiUpgradeReward();
}

void RoleActivity::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		const RandActivityAnyMonsterDropConfig *drop_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetAndyMonsterDropCfg();
		if (NULL != drop_cfg)
		{
			int rate = m_activity_info.ra_any_monster_drop_total_add_rate;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += drop_cfg->maxhp * rate;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += drop_cfg->gongji * rate;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += drop_cfg->fangyu * rate;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += drop_cfg->mingzhong * rate;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += drop_cfg->shanbi * rate;
		}

		m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_ACTIVITY, m_attrs_add);
	}

	base_add.Add(m_attrs_add.m_attrs);
}


void RoleActivity::Update(unsigned int now_second)
{
	if (m_is_first_update)
	{
		m_is_first_update = false;

		this->CheckDailyTotalChongzhiStage();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ZHENBAOGE))
	{
		if (m_activity_info.ra_zhenbaoge_next_free_flush_timestamp > 0 && now_second > m_activity_info.ra_zhenbaoge_next_free_flush_timestamp)
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ZHENBAOGE);
			this->OnRaZhenbaogeFlush(true, false);
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MINE))
	{
		if (m_activity_info.ra_mine_next_refresh_time > 0 && now_second > m_activity_info.ra_mine_next_refresh_time)
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_MINE);
			this->OnRAMineRefresh(false);
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_FANFAN))
	{
		if (m_activity_info.ra_fanfan_next_refresh_time > 0 && now_second > m_activity_info.ra_fanfan_next_refresh_time)
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_FANFAN);
			this->OnRAFanFanRefresh(false);
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_EXTREME_LUCKY))
	{
		if (m_activity_info.ra_extreme_lucky_next_flush_timestamp > 0 && now_second > m_activity_info.ra_extreme_lucky_next_flush_timestamp)
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_EXTREME_LUCKY);
			this->OnRAExtremeLuckyFlush(true);
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ZHENBAOGE2))
	{
		if (m_activity_info.ra_zhenbaoge2_next_free_flush_timestamp > 0 && now_second > m_activity_info.ra_zhenbaoge2_next_free_flush_timestamp)
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_ZHENBAOGE2);
			this->OnRaZhenbaoge2Flush(true, false);
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_RUSH_BUYING))
	{
		int cur_phase = LOGIC_CONFIG->GetRandActivityCfg().GetRushBuyingPhase(now_second);

		if (m_activity_info.ra_rush_buying_cur_pahse != cur_phase)
		{
			m_activity_info.ra_rush_buying_cur_pahse = cur_phase;
			memset(m_activity_info.ra_rush_buying_item_buying_times, 0, sizeof(m_activity_info.ra_rush_buying_item_buying_times));

			this->SendRARushBuyingAllInfo();
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MAP_HUNT))
	{
		if (now_second > m_activity_info.ra_map_hunt_next_flush_timestamp && m_activity_info.ra_map_hunt_next_flush_timestamp > 0)
		{
			bool is_get = true;
			this->OnRaMapHuntFlush(true, is_get);
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_TIME_LIMIT_GIFT) && m_activity_info.ra_time_limit_gift_open_flag > 0)
	{
		const int vip_level = m_activity_info.ra_time_limit_gift_join_vip_level;
		int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_time_limit_gift_begin_timestamp) + 1;

		const RandActivityLimitTimeGiftCfg::SubItemCfg *tlg_sub_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeGiftRewardCfg(opengame_day, vip_level);
		if (nullptr != tlg_sub_cfg)
		{
			const int interval = now_second - m_activity_info.ra_time_limit_gift_begin_timestamp;
			if (interval > tlg_sub_cfg->limit_time)
			{
				this->RACheckTimeLimitGiftReward();
			}
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_LIMIT_LUXURY_GIFT_BAG_GIFT) && m_activity_info.ra_time_limit_luxury_gift_open_flag > 0)
	{
		const int vip_level = m_activity_info.ra_time_limit_luxury_gift_bag_join_vip_level;
		int opengame_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetOpenServerZeroTime(), m_activity_info.ra_time_limit_luxury_gift_bag_begin_timestamp) + 1;
		const RandActivityLimitTimeLuxuryGiftBagCfg::SubItemCfg *tlg_sub_cfg = LOGIC_CONFIG->GetRandActivityCfg().GetLimitTimeLuxuryGiftBagRewardCfg(opengame_day, vip_level);

		if(nullptr != tlg_sub_cfg)
		{
			const int interval = now_second - m_activity_info.ra_time_limit_luxury_gift_bag_begin_timestamp;

			if (interval > tlg_sub_cfg->limit_time)
			{
				m_activity_info.ra_time_limit_luxury_gift_open_flag = 0;
				this->SendRATimeLimitLuxuryGiftBagInfo();
			}
		}
	}

}
// --------------------------------------------------------------------------------------------------------
// 充值
// --------------------------------------------------------------------------------------------------------

void RoleActivity::CheckChongzhiExtraRewardByNum(int chongzhi_num)
{
	if (SHAREDCONFIG->GetOpenServerConfig().IsIosExamine())
	{
		return;
	}

	// 每种充值金额额外奖励
	UNSTD_STATIC_CHECK(CHONGZHI_REWARD_CONFIG_MAX_NUM <= (int)sizeof(m_activity_info.chongzhi_reward_fetch_flag) * 8);

	const ChongzhiReward *reward_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetExtraRewardByNum(chongzhi_num);
	if (NULL != reward_cfg)
	{
		int chongzhi_flag = (1 << reward_cfg->seq);

		this->CheckChongzhiExtraRewardByFlag(chongzhi_flag);
	}
}

void RoleActivity::CheckChongzhiExtraRewardByFlag(int chongzhi_flag)
{
	bool need_send = false;

	for (int seq = 0; seq < LOGIC_CONFIG->GetChongzhiCfg().GetExtraRewardCfgCount(); ++ seq)
	{
		if (0 == (chongzhi_flag & (1 << seq)))
		{
			continue;
		}

		const ChongzhiReward *reward_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetExtraRewardBySeq(seq);
		if (NULL == reward_cfg)
		{
			continue;
		}

		// 充值-七日返利
		if (0 == m_activity_info.chongzhi_7day_reward_timestamp && LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg().chongzhi_seven_day_need_gold == reward_cfg->chongzhi)
		{
			m_activity_info.chongzhi_7day_reward_timestamp = (unsigned int)EngineAdapter::Instance().Time();
			need_send = true;

			if (this->CheckOpenServerExtraGoldReward(reward_cfg))
			{
				m_activity_info.chongzhi_reward_fetch_flag |= (1 << reward_cfg->seq);
			}

			continue;
		}

		{
			// 单笔充值活动
			OnRADanbiChongzhiCheckChongzhi(reward_cfg->chongzhi);
		}

		if (0 != (m_activity_info.chongzhi_reward_fetch_flag & (1 << seq)))
		{
			continue;
		}

		if (CHONGZHI_EXTRA_REWARD_TYPE_COIN_BIND == reward_cfg->reward_type)
		{
			if (reward_cfg->extra_bind_coin > 0)
			{
				// 发额外绑定元宝奖励
				static MailContentParam contentparam; contentparam.Reset();
				contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_COIN] = reward_cfg->extra_bind_coin;

				int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_chongzhi_reward_subject);
				int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_reward_coin_content, reward_cfg->chongzhi, reward_cfg->extra_bind_coin);

				if (length1 > 0 && length2 > 0)
				{
					m_activity_info.chongzhi_reward_fetch_flag |= (1 << reward_cfg->seq);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}
		else if (CHONGZHI_EXTRA_REWARD_TYPE_GOLD_BIND == reward_cfg->reward_type)
		{
			if (this->CheckOpenServerExtraGoldReward(reward_cfg))
			{
				m_activity_info.chongzhi_reward_fetch_flag |= (1 << reward_cfg->seq);
			}
			//else if (reward_cfg->extra_bind_gold > 0)			//只有开服前七天可以返还奖励
			//{
			//	// 发额外绑定元宝奖励
			//	static MailContentParam contentparam; contentparam.Reset();
			//	contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = reward_cfg->extra_bind_gold;

			//	int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_chongzhi_reward_subject);
			//	int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_reward_content, reward_cfg->chongzhi, reward_cfg->extra_bind_gold);

			//	if (length1 > 0 && length2 > 0)
			//	{
			//		m_activity_info.chongzhi_reward_fetch_flag |= (1 << reward_cfg->seq);

			//		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			//	}
			//}
		}
		else if (CHONGZHI_EXTRA_REWARD_TYPE_MONTH_CARD == reward_cfg->reward_type)
		{
			m_activity_info.chongzhi_reward_fetch_flag |= (1 << reward_cfg->seq);

			EventHandler::Instance().OnBuyMonthCard(m_role);
		}
		else if (CHONGZHI_EXTRA_REWARD_TYPE_GOLD == reward_cfg->reward_type)
		{
			if (reward_cfg->extra_gold > 0)
			{
				// 发额外元宝奖励
				static MailContentParam contentparam; contentparam.Reset();
				contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_GOLD] = reward_cfg->extra_gold;

				int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_chongzhi_reward_subject);
				int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_reward_content, reward_cfg->chongzhi, reward_cfg->extra_gold);

				if (length1 > 0 && length2 > 0)
				{
					m_activity_info.chongzhi_reward_fetch_flag |= (1 << reward_cfg->seq);

					MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
				}
			}
		}

		need_send = true;
	}

	if (need_send)
	{
		this->SendChongZhiInfo();
	}
}

void RoleActivity::OnAddChongZhi(long long chongzhi)
{
	if (chongzhi <= 0) return;

	int open_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;

	{
		// 日常累计充值相关
		{
			if (LOGIC_CONFIG->GetChongzhiCfg().IsVaildDailyTotalChongzhiStage(m_activity_info.daily_total_chongzhi_stage) &&
				LOGIC_CONFIG->GetChongzhiCfg().IsValidDailyTotalChongzhiDay(open_day))
			{
				m_activity_info.daily_total_chongzhi_stage_chongzhi += static_cast<int>(chongzhi);
			}
		}

		// 特殊首冲
		if (0 == m_activity_info.is_daily_first_chongzhi_open && 0 == m_activity_info.special_first_chongzhi_timestamp)
		{
			m_activity_info.special_first_chongzhi_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

			{
				// 首次充值传闻
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_chongzhi_first_chongzhi_reward_content,
					m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
				if (length > 0)
				{
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
				}
			}
		}
	}

	if (0 != m_activity_info.is_daily_first_chongzhi_open)
	{
		// 计算充值当天是星期几
		if (m_activity_info.daily_chongzhi_week_day_idx < 0)
		{
			const tm *local_time = EngineAdapter::Instance().LocalTime();
			m_activity_info.daily_chongzhi_week_day_idx = static_cast<char>(local_time->tm_wday);
		}

		// 增加首冲次数
		if (m_activity_info.day_chongzhi <= 0)
		{
			++m_activity_info.daily_first_chongzhi_times;
		}
	}

	//每日累充
	if (1 == m_activity_info.diff_wd_chongzhi_is_open)
	{
		m_activity_info.diff_wd_chongzhi_value += static_cast<int>(chongzhi);
	}

	{
		// 再充值奖励，再充达到目标，不对三充做检查
		if (!this->CheckZaiChongzhiRewardState(chongzhi))
		{
			this->CheckThirdChongzhiRewardState(chongzhi);
		}
	}

	{
		// 随机活动 - 充值回馈
		this->OnRAChargeRewardActive(chongzhi);

		// 随机活动 - 单笔充值
		this->OnRASingleChargeCheckCharge(chongzhi);

		// 随机活动 - 单笔充值(主界面特殊显示、极速冲战)
		this->OnRASingleChargeCheckCharge2(chongzhi);

		// 随机活动 - 单笔充值3(主界面特殊显示、极速冲战2)
		this->OnRASingleChargeCheckCharge3(chongzhi);

		// 随机活动 - 单笔充值4(主界面特殊显示、 极速冲战3)
		this->OnRASingleChargeCheckCharge4(chongzhi);

		// 随机活动 - 单笔充值5(主界面特殊显示、 极速冲战4)
		this->OnRASingleChargeCheckCharge5(chongzhi);

		// 随机活动 - 双倍充值
		this->OnRADoubleCharge(chongzhi);

		// 随机活动 - 累计充值（天数）
		this->OnRATotalChargeDayCheckChongzhi(chongzhi);

		// 随机活动 - 每日充值
		this->OnRADayChongzhiRankAddChongzhi((int)chongzhi);

		// 随机活动 - 累计充值
		this->OnRATotalChargeCheckChongzhi((int)chongzhi);

		// 随机活动 - 每日爱一次
		this->OnRADailyLoveChongzhi((int)chongzhi);

		// 随机活动 - 累计充值3
		this->OnRATotalCharge3CheckChongzhi((int)chongzhi);

		// 随机活动 - 连续充值
		this->OnRAContinueChongzhiAddChongzhi((int)chongzhi);

		// 随机活动 - 连充特惠初
		this->OnRAContinueChongzhiAddChongzhiChu((int)chongzhi);

		// 随机活动 - 连充特惠高
		this->OnRAContinueChongzhiAddChongzhiGao((int)chongzhi);

		// 随机活动 - 循环充值
		this->OnRACirculationChongzhiChongzhiGold((int)chongzhi);

		// 随机活动 - 步步高升
		this->OnRAPromotingPositionChongzhiGold((int)chongzhi);

		// 随机活动 - 新累计充值
		this->OnRANewTotalChargeCheckChongzhi((int)chongzhi);

		// 随机活动 - 幻装商店
		this->OnRAMagicShopCheckChongzhi((int)chongzhi);

		// 限时反馈
		this->OnRaLimitTimeRebateAddchongzhi((int)chongzhi);

		// 限时礼包
		this->OnRATimeLimitGiftCheckChongzhi((int)chongzhi);

		// 循环充值2
		this->OnRACirculationChongzhiSecondAddchongzhi((int)chongzhi);

		// 随机活动 - 疯狂摇钱树充值金额
		this->OnRAShakeMoneyCheckChongzhi((int)chongzhi);

		// 狂返元宝
		this->OnRAChongzhiCrazyRebate(chongzhi);

		// 普天同庆
		this->OnRADoubleChongzhiChongzhi((int)chongzhi);

		// 线下单笔充值0
		this->OnRAOfflineSingleChargeCheckCharge0(chongzhi);
		// 线下单笔充值1
		this->OnRAOfflineSingleChargeCheckCharge1(chongzhi);
		// 线下单笔充值2
		this->OnRAOfflineSingleChargeCheckCharge2(chongzhi);
		// 线下累计充值0
		this->OnRAOfflineTotalChargeCheckChongzhi0((int)chongzhi);
		// 线下累计充值1
		this->OnRAOfflineTotalChargeCheckChongzhi1((int)chongzhi);
		// 线下累计充值2
		this->OnRAOfflineTotalChargeCheckChongzhi2((int)chongzhi);
	}

	if (m_activity_info.day_chongzhi <= 0)
	{
		// 今日充值人数加1
		WorldStatus::Instance().GetCommonData().today_chongzhi_role_count++;

		// 发送数据给客户端
		OpenServerSubActivityInfo &info = m_activity_info.open_server_sub_info_list[RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN - RAND_ACTIVITY_TYPE_OPEN_SERVER_BEGIN];
		this->SendRAOpenServerInfo(RAND_ACTIVITY_TYPE_FIRST_CHARGE_TUAN, info.reward_flag);
	}

	{
		m_activity_info.day_chongzhi += (int)chongzhi;
		m_activity_info.day_chongzhi_lastchongzhi_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

		m_activity_info.history_chongzhi += chongzhi;
		++m_activity_info.history_chongzhi_count;
	}

	{
		// 我要元宝充值后达到领取要求，通知客户端【要放在history_chongzhi值更新后，不然发过去的数据是旧的】
		const TotalChongzhiWantMoneyConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetWantMoneyCfg(m_activity_info.total_chongzhi_want_money_state);
		if (NULL != cfg_item)
		{
			this->GetTotalChongzhiWantMoneyInfo();
		}
	}

	{
		// 聚宝盆活动
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CORNUCOPIA))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CORNUCOPIA);

			m_activity_info.ra_cornucopia_history_charge += (int)chongzhi;
			this->SendRACornucopiaInfo();
		}

		// 新聚宝盆活动
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_NEW_CORNUCOPIA))
		{
			m_activity_info.new_cornucopia_value += (int)chongzhi;
			WorldStatus::Instance().GetCommonData().new_cornucopia_total_value += (int)chongzhi;
			m_activity_info.new_cornucopia_day_index = GetDayIndex(ActivityShadow::Instance().GetRandActivityBeginTime(RAND_ACTIVITY_TYPE_NEW_CORNUCOPIA), EngineAdapter::Instance().Time());
			this->SendRANewCornucopiaInfo();
		}
	}

	{
		//充值扭蛋活动--可扭蛋额度
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_NIU_EGG))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_CHONGZHI_NIU_EGG);

			m_activity_info.ra_niu_egg_cur_chongzhi_value += (int)chongzhi;
			this->SendRANiuEggInfo();
		}
	}

	this->SendChongZhiInfo();
	this->SendOpenGameActivityInfo();

	{
		// 随机活动
		this->OnRAChongzhiRankChongzhi((int)chongzhi);
		this->OnRADayChongZhiFanLiAddChongZhi(chongzhi);
	}

	{
		//急速冲战
		this->OnRaJiSuChongZhanGiveReward((int)chongzhi);
	}

	{
		//累计充值4(新三件套)
		this->OnRATotalCharge4CheckChongzhi((int)chongzhi);
	}

	{
		// 合服活动
		if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_COMBINE_SERVER))
		{
			if (ActivityShadow::Instance().IsCSASubActivityOpen(CSA_SUB_TYPE_ROLL))
			{
				m_activity_info.csa_roll_chongzhi_num += static_cast<int>(chongzhi);
				m_activity_info.csa_roll_total_chongzhi += static_cast<int>(chongzhi);
				this->SendCSARoleInfo();
			}

			if (ActivityShadow::Instance().IsCSASubActivityOpen(CSA_SUB_TYPE_CHONGZHI_RANK))
			{
				m_activity_info.csa_chongzhi_rank_chongzhi_num += static_cast<int>(chongzhi);
				this->SendCSARoleInfo();

				int rank_type = LOGIC_CONFIG->GetCombineServerActivityConfig().GetRelatedRankType(CSA_SUB_TYPE_CHONGZHI_RANK);

				CombineServerActivityManager::Instance().OnCombineServerActivitySyncValue(rank_type, m_role->GetUID(),
					m_activity_info.csa_chongzhi_rank_chongzhi_num, static_cast<long long>(LLONG_MAX - EngineAdapter::Instance().Time()));
			}
		}

		this->OnCSASingleChargeCheckCharge(chongzhi);
		this->ONCSAChargeRewardDoubleCheckCharge(chongzhi);
	}

	{
		// 每日充值 
		// 修改为不需要领取前面的奖励也能累计
		//if (0 != m_activity_info.first_chongzhi_active_flag)
		{
			int old_daily_chongzhi = m_activity_info.daily_activity_chongzhi;
			if (m_activity_info.daily_activity_chongzhi + chongzhi >= INT_MAX16)
			{
				m_activity_info.daily_activity_chongzhi = INT_MAX16;
			}
			else
			{
				m_activity_info.daily_activity_chongzhi += static_cast<short>(chongzhi);
			}

			int min_chongzhi = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiMinChongzhi();
			if (old_daily_chongzhi < min_chongzhi && m_activity_info.daily_activity_chongzhi >= min_chongzhi)
			{
				m_activity_info.daily_chongzhi_complete_days++;
			}

			this->SendChongZhiInfo();
		}
	}

	{
		// 首冲奖励
		bool is_send_first_chongzhi = false;
		int max_seq = LOGIC_CONFIG->GetChongzhiCfg().GetFirstChongzhiFirstMaxCount();
		for (int seq = 0; seq < max_seq && seq < MAX_FIRST_CHONGZHI_REWARD_COUNT; seq++)
		{
			const FirstChongzhiRewradConfig *first_chongzhi_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetFirstChongzhiRewradConfig(seq);
			if (NULL == first_chongzhi_cfg) continue;

			if (0 != (m_activity_info.first_chongzhi_active_flag & (1 << seq))) continue;

			if (m_activity_info.history_chongzhi >= first_chongzhi_cfg->need_total_chongzhi)
			{
				m_activity_info.first_chongzhi_active_flag |= (1 << seq);
				is_send_first_chongzhi = true;
			}
		}

		if (is_send_first_chongzhi)
		{
			this->SendChongZhiInfo();
		}
	}

	{
		//金猪召唤
		if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_GOLDEN_PIG))
		{
			this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_GOLDEN_PIG);

			m_activity_info.ra_golden_pig_chongzhi += static_cast<int>(chongzhi);
			m_activity_info.ra_golden_pig_summon_credit += static_cast<int>(chongzhi);
			this->SendRAGoldenPigSummonInfo();
		}
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_SINGLE_CHONGZHI))
	{
		this->OnRASingleChongZhiAddChongZhi((int)chongzhi);
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DAILY_LOVE_2))
	{
		this->OnRADailyLove2Chongzhi((int)chongzhi);
	}

	{
		// 版本累计充值
		this->OnRAVersionTotalChargeCheckChongzhi((int)chongzhi);

		// 版本连续充值
		this->OnRAVersionContinueChargeAddChongzhi((int)chongzhi);

		// 版本活动 累计充值5
		this->OnRATotalCharge5CheckChongzhi((int)chongzhi);

		this->OnRAChongzhiRank2Chongzhi((int)chongzhi);
	}
}

void RoleActivity::SendChongZhiInfo()
{
	Protocol::SCChongZhiInfo czi;
	czi.history_chongzhi = m_activity_info.history_chongzhi;
	czi.history_chongzhi_count = m_activity_info.history_chongzhi_count;
	czi.today_chongzhi = m_activity_info.day_chongzhi;
	czi.chongzhi_reward_fetch_flag = m_activity_info.chongzhi_reward_fetch_flag;

	czi.special_first_chongzhi_timestamp = m_activity_info.special_first_chongzhi_timestamp;
	czi.is_daily_first_chongzhi_open = m_activity_info.is_daily_first_chongzhi_open;
	czi.is_daily_first_chongzhi_fetch_reward = m_activity_info.is_daily_first_chongzhi_fetch_reward;
	czi.daily_first_chongzhi_times = m_activity_info.daily_first_chongzhi_times;
	czi.daily_total_chongzhi_fetch_reward_flag = m_activity_info.daily_total_chongzhi_fetch_reward_flag;
	czi.daily_total_chongzhi_stage = m_activity_info.daily_total_chongzhi_stage;
	czi.daily_total_chongzhi_stage_chongzhi = m_activity_info.daily_total_chongzhi_stage_chongzhi;
	czi.special_first_chongzhi_fetch_reward_flag = m_activity_info.special_first_chongzhi_fetch_reward_flag;
	czi.zai_chongzhi_reward_flag = m_activity_info.zai_chongzhi_reward_state ;
	czi.third_chongzhi_reward_flag = m_activity_info.third_chongzhi_reward_state;
	czi.diff_weekday_chongzhi_is_open = m_activity_info.diff_wd_chongzhi_is_open;
	czi.diff_weekday_chongzhi_stage_fetch_flag = static_cast<short>(m_activity_info.diff_wd_chongzhi_stage_fetch_flag);
	czi.diff_wd_chongzhi_value = m_activity_info.diff_wd_chongzhi_value;
	czi.daily_chongzhi_value = m_activity_info.daily_activity_chongzhi;
	czi.first_chongzhi_active_reward_flag = m_activity_info.first_chongzhi_active_flag;
	czi.first_chongzhi_fetch_reward_flag = m_activity_info.first_chongzhi_fetch_reward_flag;
	czi.daily_chongzhi_fetch_reward_flag = m_activity_info.daily_chongzhi_fetch_reward_flag;
	czi.daily_chongzhi_complete_days = m_activity_info.daily_chongzhi_complete_days;
	czi.daily_chongzhi_times_fetch_reward_flag = m_activity_info.daily_chongzhi_times_fetch_reward_flag;
	czi.chongzhi_7day_reward_timestamp = m_activity_info.chongzhi_7day_reward_timestamp;
	czi.chongzhi_7day_reward_fetch_day = m_activity_info.chongzhi_7day_reward_fetch_day;
	czi.chongzhi_7day_reward_is_fetch = m_activity_info.chongzhi_7day_reward_is_fetch;
	czi.daily_chongzhi_fetch_reward2_flag = m_activity_info.daily_chongzhi_fetch_reward2_flag;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&czi, sizeof(czi));
}

void RoleActivity::FetchSpecialFirstChongzhiReward(int index)
{
	if (0 == m_activity_info.special_first_chongzhi_timestamp)
	{
		return;
	}

	UNSTD_STATIC_CHECK(ChongzhiSpecialFirstRechargeConfig::CONFIG_ITEM_MAX_COUNT <= 8);

	if (index < 0 || index >= (int)sizeof(m_activity_info.special_first_chongzhi_fetch_reward_flag) * 8)
	{
		return;
	}

	if (0 != (m_activity_info.special_first_chongzhi_fetch_reward_flag & (1 << index)))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH_REWARD);
		return;
	}

	int chongzhi_pass_day = GetDayIndex(m_activity_info.special_first_chongzhi_timestamp, EngineAdapter::Instance().Time());
	if (index > chongzhi_pass_day)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_CAN_NOT_FETCH_REWARD);
		return;
	}

	const ChongzhiSpecialFirstRechargeConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetSpecialFirstRechargeReward(index);
	if (NULL == cfg_item)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.special_first_chongzhi_fetch_reward_flag |= (1 << index);

	m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_CHONGZHI_REWARD);

	this->SendChongZhiInfo();
}

void RoleActivity::FetchDailyTotalChongzhiReward(int seq)
{
	UNSTD_STATIC_CHECK(ChongzhiDailyTotalStageConfig::REWARD_ITEM_MAX_COUNT <= ((int)sizeof(m_activity_info.daily_total_chongzhi_fetch_reward_flag) * 8));

	if (seq < 0 || seq >= (int)sizeof(m_activity_info.daily_total_chongzhi_fetch_reward_flag) * 8)
	{
		return;
	}

	if (0 != (m_activity_info.daily_total_chongzhi_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH_REWARD);
		return;
	}

	if (!LOGIC_CONFIG->GetChongzhiCfg().IsVaildDailyTotalChongzhiStage(m_activity_info.daily_total_chongzhi_stage))
	{
		return;
	}

	const ChongzhiDailyTotalStageConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetDailyTotalStageByStage(m_activity_info.daily_total_chongzhi_stage);
	if (NULL == cfg_item)
	{
		return;
	}

	if (seq < 0 || seq >= cfg_item->total_recharge_reward_item_count)
	{
		return;
	}

	if (m_activity_info.daily_total_chongzhi_stage_chongzhi < cfg_item->total_recharge_reward_need_chongzhi[seq])
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_TOTAL_RECHARGE_LIMIT);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.daily_total_chongzhi_fetch_reward_flag |= (1 << seq);

	m_role->GetKnapsack()->Put(cfg_item->total_recharge_reward_item_list[seq], PUT_REASON_CHONGZHI_REWARD);

	gamelog::g_log_other.printf(LL_INFO, "FetchDailyTotalChongzhiReward user[%d, %s], level[%d], fetch_flag[%d], seq[%d], reward_item[%s]", 
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), m_activity_info.daily_total_chongzhi_fetch_reward_flag, seq, ItemConfigDataLog(&cfg_item->total_recharge_reward_item_list[seq], NULL));

	ROLE_LOG_QUICK6(LOG_TYPE_DAILY_TOTAL_CHONGZHI_REWARD, m_role, seq, m_activity_info.daily_total_chongzhi_fetch_reward_flag, NULL, NULL);

	this->SendChongZhiInfo();
}

void RoleActivity::FetchDailyFirstChongzhiReward()
{
	if (0 == m_activity_info.is_daily_first_chongzhi_open)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_FIRST_RECHARGE_NOT_OPEN);
		return;
	}

	if (m_activity_info.day_chongzhi <= 0)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_NOT_RECHARGE_TODAY);
		return;
	}

	if (0 != m_activity_info.is_daily_first_chongzhi_fetch_reward)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH_REWARD);
		return;
	}

	const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();

	int need_space = 1; bool give_extra_reward = false;
	if (m_activity_info.daily_first_chongzhi_times >= other_cfg.daily_first_recharge_extra_reward_need_times)
	{
		need_space += 1;
		give_extra_reward = true;
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(need_space))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const ChongzhiDailyFirstRewardConfig::ConfigItem *daily_cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetDailyFirstReward(m_activity_info.daily_chongzhi_week_day_idx);
	if (NULL == daily_cfg_item) 
	{
		return;
	}

	// 消耗
	m_activity_info.is_daily_first_chongzhi_fetch_reward = 1;

	if (give_extra_reward)
	{
		m_activity_info.daily_first_chongzhi_times -= other_cfg.daily_first_recharge_extra_reward_need_times;
	}

	// 给予
	m_role->GetKnapsack()->Put(daily_cfg_item->first_recharge_reward_item, PUT_REASON_CHONGZHI_REWARD);

	if (give_extra_reward)
	{
		m_role->GetKnapsack()->Put(other_cfg.daily_first_recharge_extra_reward_item, PUT_REASON_CHONGZHI_REWARD);
	}

	this->SendChongZhiInfo();
}

// 充值-我要变元宝-获取玩家当前充值状态数据
void RoleActivity::GetTotalChongzhiWantMoneyInfo()
{
	/*
	Protocol::SCTotalChongzhiWantMoneyFetchInfo cwmfmi;
	cwmfmi.history_chongzhi = m_activity_info.history_chongzhi;
	cwmfmi.reward_state = m_activity_info.total_chongzhi_want_money_state;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cwmfmi, sizeof(cwmfmi));
	*/
}

// 充值-我要变元宝-获取玩家当前随机出来的奖励
void RoleActivity::FetchTotalChongzhiWantMoneyReward()
{
	/*
	const TotalChongzhiWantMoneyConfig::ConfigItem *cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetWantMoneyCfg(m_activity_info.total_chongzhi_want_money_state);
	if (NULL == cfg_item) // 所有奖励都已领完
	{
		m_role->NoticeNum(errornum::EN_ALL_REWARD_HAS_FETCHED);
		return;
	}

	if (cfg_item->need_chongzhi > m_activity_info.history_chongzhi) // 当前充值额度未达到下级奖励要求
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_WANT_MONEY_HAS_NOT_ENOUGH_CHARGE);
		return;
	}

	if (m_role->GetKnapsack()->GetMoney()->GetGold() < cfg_item->need_chongzhi) // 当前剩余元宝数未达到下级奖励要求
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_WANT_MONEY_HAS_NOT_ENOUGH);
		return;
	}

	int rand_base = cfg_item->random_max - cfg_item->random_min + 1;
	if (rand_base <= 0) 
	{
		return;
	}

	++ m_activity_info.total_chongzhi_want_money_state;

	int rand_gold_bind = rand() % rand_base + cfg_item->random_min;

	m_role->GetKnapsack()->GetMoney()->AddGoldBind(rand_gold_bind,"TotalChongzhiWantMoneyReward");


	Protocol::SCTotalChongzhiWantMoneyFetchReward msg;
	msg.get_gold_bind = rand_gold_bind;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&msg, sizeof(msg));

	this->GetTotalChongzhiWantMoneyInfo();
	*/
}


void RoleActivity::FetchZaiChongzhiReward()
{
	if (Protocol::ZAI_CHONGZHI_STATE_HAS_FETCH == m_activity_info.zai_chongzhi_reward_state)
	{
		m_role->NoticeNum(errornum::EN_ZAI_CHONGZHI_HAS_FETCH);
		return;
	}

	if (Protocol::ZAI_CHONGZHI_STATE_CAN_FETCH != m_activity_info.zai_chongzhi_reward_state)
	{
		m_role->NoticeNum(errornum::EN_ZAI_CHONGZHI_FETCH_LIMIT);
		return;
	}

	const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();
	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(other_cfg.zai_chongzhi_reward_item.num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.zai_chongzhi_reward_state = Protocol::ZAI_CHONGZHI_STATE_HAS_FETCH;
	m_role->GetKnapsack()->Put(other_cfg.zai_chongzhi_reward_item, PUT_REASON_ZAI_CHONGZHI_REWARD);

	gamelog::g_log_rand_activity.printf(LL_INFO, "FetchZaiChongzhiReward::user[%d, %s], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(),ItemConfigDataLog(&other_cfg.zai_chongzhi_reward_item, NULL));

	this->SendChongZhiInfo();
}

void RoleActivity::FetchThirdChongzhiReward()
{
	if (Protocol::ZAI_CHONGZHI_STATE_HAS_FETCH == m_activity_info.third_chongzhi_reward_state)
	{
		m_role->NoticeNum(errornum::EN_ZAI_CHONGZHI_HAS_FETCH);
		return;
	}

	if (Protocol::ZAI_CHONGZHI_STATE_CAN_FETCH != m_activity_info.third_chongzhi_reward_state)
	{
		m_role->NoticeNum(errornum::EN_ZAI_CHONGZHI_FETCH_LIMIT);
		return;
	}

	const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();
	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(other_cfg.third_chongzhi_reward_item.num))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.third_chongzhi_reward_state = Protocol::ZAI_CHONGZHI_STATE_HAS_FETCH;
	m_role->GetKnapsack()->Put(other_cfg.third_chongzhi_reward_item, PUT_REASON_ZAI_CHONGZHI_REWARD);

	gamelog::g_log_rand_activity.printf(LL_INFO, "FetchThirdChongzhiReward::user[%d, %s], reward_item[%s]",
		m_role->GetUID(), m_role->GetName(),ItemConfigDataLog(&other_cfg.third_chongzhi_reward_item, NULL));

	this->SendChongZhiInfo();
}

bool RoleActivity::CheckZaiChongzhiRewardState(long long gold_num)
{
	if (Protocol::ZAI_CHONGZHI_STATE_INVALID == this->m_activity_info.zai_chongzhi_reward_state &&
		m_activity_info.history_chongzhi > 0)
	{
		const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();
		if (gold_num >= other_cfg.zai_chongzhi_need_chongzhi)
		{
			m_activity_info.zai_chongzhi_reward_state = Protocol::ZAI_CHONGZHI_STATE_CAN_FETCH;

			// 再冲传闻
// 			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_chongzhi_zai_chongzhi_reward_content, 
// 				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
// 			if (length > 0) 
// 			{
// 				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
// 			}

			return true;
		}
	}

	return false;
}

bool RoleActivity::CheckThirdChongzhiRewardState(long long gold_num)
{
	if (Protocol::ZAI_CHONGZHI_STATE_INVALID == this->m_activity_info.third_chongzhi_reward_state &&
		m_activity_info.history_chongzhi > 0)
	{
		const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();
		if (gold_num >= other_cfg.third_chongzhi_need_chongzhi)
		{
			m_activity_info.third_chongzhi_reward_state = Protocol::ZAI_CHONGZHI_STATE_CAN_FETCH;

			// 再冲传闻
// 			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_chongzhi_san_chongzhi_reward_content, 
// 				m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
// 			if (length > 0) 
// 			{
// 				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_ROLL);
// 			}

			return true;
		}
	}

	return false;
}

void RoleActivity::CheckDailyTotalChongzhiStage()
{
	int open_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;
	int min_start_day = LOGIC_CONFIG->GetChongzhiCfg().GetDailyTotalChongzhiMinStartDay();

	if (open_day < min_start_day)													// 日常累计充值阶段还没开启，完全不用理会
	{
		return;
	}
	// 这个角色的阶段已经不合法了，无需理会了
	if (m_activity_info.daily_total_chongzhi_stage > 0 &&							
		!LOGIC_CONFIG->GetChongzhiCfg().IsVaildDailyTotalChongzhiStage(m_activity_info.daily_total_chongzhi_stage)) 
	{
		return;
	}

	bool need_send = false;

	if (m_activity_info.daily_total_chongzhi_stage <= 0) // stage <= 0的情况下，仅仅需要设置stage的值
	{
		need_send = true;

		if (LOGIC_CONFIG->GetChongzhiCfg().IsValidDailyTotalChongzhiDay(open_day))
		{
			const ChongzhiDailyTotalStageConfig::ConfigItem *today_stage_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyTotalStageByDay(open_day);
			if (NULL != today_stage_cfg)				// 不可能为空
			{
				m_activity_info.daily_total_chongzhi_stage = today_stage_cfg->stage;
			}
		}
		else
		{
			m_activity_info.daily_total_chongzhi_stage = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiMaxStage() + 1;
		}
	}
	else
	{
		int today_stage = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiMaxStage() + 1;
		{
			if (LOGIC_CONFIG->GetChongzhiCfg().IsValidDailyTotalChongzhiDay(open_day))
			{
				const ChongzhiDailyTotalStageConfig::ConfigItem *today_stage_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyTotalStageByDay(open_day);
				if (NULL != today_stage_cfg)				// 不可能为空
				{
					today_stage = today_stage_cfg->stage;
				}
			}
		}

		if (today_stage > m_activity_info.daily_total_chongzhi_stage) // 阶段改变了，检查发奖励
		{
			need_send = true;

			const ChongzhiDailyTotalStageConfig::ConfigItem *old_stage_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyTotalStageByStage(m_activity_info.daily_total_chongzhi_stage);
			if (NULL != old_stage_cfg)
			{
				for (int i = 0; i < old_stage_cfg->total_recharge_reward_item_count; ++ i)
				{
					if (0 != (m_activity_info.daily_total_chongzhi_fetch_reward_flag & (1 << i)))
					{
						continue;
					}

					if (m_activity_info.daily_total_chongzhi_stage_chongzhi < old_stage_cfg->total_recharge_reward_need_chongzhi[i])
					{
						break;
					}

					const ItemConfigData &item_data = old_stage_cfg->total_recharge_reward_item_list[i];
					const ItemBase *item_base = ITEMPOOL->GetItem(item_data.item_id);

					if (NULL != item_base)
					{
						static MailContentParam contentparam; contentparam.Reset();
						contentparam.item_list[0].item_id = item_data.item_id;
						contentparam.item_list[0].num = item_data.num;
						contentparam.item_list[0].is_bind = (item_data.is_bind) ? 1 : 0;
						contentparam.item_list[0].invalid_time = item_base->CalInvalidTime();	

						int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_daily_total_recharge_reward_content);
						if (length > 0)
						{
							MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

							m_activity_info.daily_total_chongzhi_fetch_reward_flag |= (1 << i);	

							gamelog::g_log_other.printf(LL_INFO, "CheckDailyTotalChongzhiStage user[%d, %s], level[%d], fetch_flag[%d], seq[%d], reward_item[%s]", 
								m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), m_activity_info.daily_total_chongzhi_fetch_reward_flag, 
								i, ItemConfigDataLog(&old_stage_cfg->total_recharge_reward_item_list[i], NULL));

							ROLE_LOG_QUICK6(LOG_TYPE_DAILY_TOTAL_CHONGZHI_REWARD, m_role, i, m_activity_info.daily_total_chongzhi_fetch_reward_flag, NULL, NULL);
						}
					}
				}
			}

			m_activity_info.daily_total_chongzhi_stage = today_stage;
			m_activity_info.daily_total_chongzhi_fetch_reward_flag = 0;
			m_activity_info.daily_total_chongzhi_stage_chongzhi = 0;
		}
	}

	if (need_send)
	{
		this->SendChongZhiInfo();
	}
}

void RoleActivity::FetchDiffWeekdayTotalChongzhiRewad(int stage)
{
	if (0 == m_activity_info.diff_wd_chongzhi_is_open)
	{
		return;
	}

	if (stage < 0 || stage >= DIFF_WD_CHONGZHI_MAX_STAGE)
	{
		return;
	}

	if (m_activity_info.diff_wd_chongzhi_stage_fetch_flag & (1 << stage))
	{
		m_role->NoticeNum(errornum::EN_DIFF_WEEKDAY_TOTAL_CHONGZHI_HAS_FETCH);
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	const DiffWeekdayChongzhiConfig::RewardItemCfg *cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetDiffWeekdayChongzhiCfg(EngineAdapter::Instance().LocalTime()->tm_wday, stage);
	if (NULL == cfg_item)
	{
		return;
	}

	if (m_activity_info.diff_wd_chongzhi_value < cfg_item->need_chongzhi)
	{
		m_role->NoticeNum(errornum::EN_DIFF_WEEKDAY_TOTAL_CHONGZHI_NOT_ENOUGH);
		return;
	}

	m_activity_info.diff_wd_chongzhi_stage_fetch_flag |= (1 << stage);

	if (!m_role->GetKnapsack()->Put(cfg_item->reward_item, PUT_REASON_DIFF_WEEKDAY_CHONGZHI_REWARD))
	{
		return;
	}

	gamelog::g_log_other.printf(LL_INFO, "FetchDiffWeekdayTotalChongzhiRewad user[%d, %s], fetch_flag[%d], stage[%d], reward_item[%s]", 
		m_role->GetUID(), m_role->GetName(), m_activity_info.diff_wd_chongzhi_stage_fetch_flag, 
		stage, ItemConfigDataLog(&(cfg_item->reward_item), NULL));

	this->SendChongZhiInfo();
}

void RoleActivity::CheckDiffWeekdayTotalChongzhiRewrad()
{
	if (0 == m_activity_info.diff_wd_chongzhi_is_open)
	{
		return;
	}

	if (m_activity_info.diff_wd_chongzhi_value <= 0)
	{
		return;
	}

	int weekday = EngineAdapter::Instance().LocalTime()->tm_wday - 1;
	if (-1 == weekday)
	{
		weekday = 6;
	}

	const DiffWeekdayChongzhiConfig *cfg_item = LOGIC_CONFIG->GetChongzhiCfg().GetDiffWeekdayChongzhiCfgList(weekday);
	if (NULL == cfg_item)
	{
		return;
	}

	const int count = cfg_item->stage_cfg_count;

	for (int i = 0; i < count && i < DIFF_WD_CHONGZHI_MAX_STAGE; ++ i)
	{
		int is_fetched = m_activity_info.diff_wd_chongzhi_stage_fetch_flag & (1 << i);

		if (0 == is_fetched &&
			m_activity_info.diff_wd_chongzhi_value - cfg_item->stage_item_list[i].need_chongzhi >= 0)
		{
			m_activity_info.diff_wd_chongzhi_stage_fetch_flag |= (1 << i);

			static MailContentParam contentparam;
			contentparam.Reset();
			
			const ItemConfigData &item_data = cfg_item->stage_item_list[i].reward_item;

			contentparam.item_list[0].item_id = item_data.item_id;
			contentparam.item_list[0].num = item_data.num;
			contentparam.item_list[0].is_bind = (item_data.is_bind) ? 1 : 0;

			int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_diff_weeekday_chongzhi_reward_content);
			if (length > 0)
			{
				MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

				gamelog::g_log_other.printf(LL_INFO, "CheckDiffWeekdayTotalChongzhiRewrad user[%d, %s], fetch_flag[%d], weekday[%d]", 
					m_role->GetUID(), m_role->GetName(), m_activity_info.diff_wd_chongzhi_stage_fetch_flag, weekday);
			}
		}
	}
}

void RoleActivity::FetchFirstChongzhiReward(int level, int seq)
{
	if (seq < 0 || seq >= LOGIC_CONFIG->GetChongzhiCfg().GetFirstChongzhiFirstMaxCount())
	{
		return;
	}

	if (0 == (m_activity_info.first_chongzhi_active_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_COND_LIMIT);
		return;
	}

	if (0 != (m_activity_info.first_chongzhi_fetch_reward_flag & (1 << seq)))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH);
		return;
	}

	const FirstChongzhiRewradConfig *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetFirstChongzhiRewradConfig(seq);
	if (NULL == cfg)
	{
		return;
	}

	if (cfg->first_reward_item.item_id <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->Put(cfg->first_reward_item, PUT_REASON_CHONGZHI_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.first_chongzhi_fetch_reward_flag |= (1 << seq);
	
	gamelog::g_log_roleactivity.printf(LL_INFO, "FetchFirstChongzhiReward user[%d, %s], level[%d], reward_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), (int)m_activity_info.first_chongzhi_fetch_reward_flag);

	this->SendChongZhiInfo();
	m_role->GetRoleGuild()->AddGuildRedPaperAuthority(PAPER_TYPE_DAY_FIRST_CHONGZHI, seq);
}

void RoleActivity::FetchDailyChongzhiReward(int seq, int reward_index)
{
	if (m_activity_info.first_chongzhi_active_flag <= 0)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_COND_LIMIT);
		return;
	}

	const DailyChongzhiRewradConfig *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiRewradConfig(m_role->GetLevel(), seq);
	if (NULL == cfg)
	{
		return;
	}

	if (m_activity_info.daily_activity_chongzhi < cfg->need_total_chongzhi)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_COND_LIMIT);
		return;
	}

	if (m_activity_info.daily_chongzhi_fetch_reward_flag & (1 << seq))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH);
		return;
	}

	if (cfg->reward_item.item_id <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->Put(cfg->reward_item, PUT_REASON_CHONGZHI_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.daily_chongzhi_fetch_reward_flag |= (1 << seq);

	gamelog::g_log_roleactivity.printf(LL_INFO, "FetchDailyChongzhiReward user[%d, %s], level[%d], reward_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), (int)m_activity_info.daily_chongzhi_fetch_reward_flag);

	this->SendChongZhiInfo();
}

void RoleActivity::FetchDailyChongzhiTimesReward(int seq)
{
	const DailyChongzhiTimesRewradConfig *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiTimesRewradConfig(seq);
	if (NULL == cfg)
	{
		return;
	}

	if (m_activity_info.daily_chongzhi_complete_days < cfg->complete_days)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_COND_LIMIT);
		return;
	}

	if (m_activity_info.daily_chongzhi_times_fetch_reward_flag & (1 << seq))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH);
		return;
	}

	if (!m_role->GetKnapsack()->Put(cfg->reward_item, PUT_REASON_CHONGZHI_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.daily_chongzhi_times_fetch_reward_flag |= (1 << seq);

	int daily_chongzhi_times_max_day = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiTimesMaxDay();
	if (m_activity_info.daily_chongzhi_complete_days >= daily_chongzhi_times_max_day)
	{
		bool is_total_fetch = true;
		for (int i = 0; i < daily_chongzhi_times_max_day; i++)
		{
			const DailyChongzhiTimesRewradConfig *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiTimesRewradConfig(i);
			if (NULL == cfg)
			{
				break;
			}

			if ((m_activity_info.daily_chongzhi_times_fetch_reward_flag & (1 << i)) == 0)
			{
				is_total_fetch = false;
			}
		}

		if (is_total_fetch)
		{
			m_activity_info.daily_chongzhi_complete_days -= daily_chongzhi_times_max_day;
			m_activity_info.daily_chongzhi_times_fetch_reward_flag = 0;
		}
	}

	gamelog::g_log_roleactivity.printf(LL_INFO, "FetchDailyChongzhiTimesReward user[%d, %s], level[%d], reward_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), (int)m_activity_info.daily_chongzhi_times_fetch_reward_flag);

	this->SendChongZhiInfo();
}

// 现在这部分内容改成了至尊会员，每天都能领奖励
void RoleActivity::FetchChongzhi7DayReward()
{
	if (m_activity_info.chongzhi_7day_reward_timestamp <= 0)
	{
		return;
	}

	if (0 != m_activity_info.chongzhi_7day_reward_is_fetch)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_7DAY_TODAY_FETCH);
		return;
	}

	const ChongzhiOtherConfig &other_cfg = LOGIC_CONFIG->GetChongzhiCfg().GetOtherCfg();

	m_activity_info.chongzhi_7day_reward_fetch_day++;
	m_activity_info.chongzhi_7day_reward_is_fetch = 1;

	// 领完重置		----现在是每天都可以领取，不存在领完的情况
	//if (m_activity_info.chongzhi_7day_reward_fetch_day >= other_cfg.chongzhi_seven_day_reward_day)
	//{
	//	m_activity_info.chongzhi_7day_reward_timestamp = 0;
	//	m_activity_info.chongzhi_7day_reward_fetch_day = 0;
	//	m_activity_info.chongzhi_7day_reward_is_fetch = 0;
	//}

	m_role->GetKnapsack()->GetMoney()->AddGoldBind(other_cfg.chongzhi_seven_day_reward_bind_gold, "Chongzhi7Day");

	this->SendChongZhiInfo();
}

void RoleActivity::FetchDailyChongzhiReward2(int seq)
{
	int open_day_index = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), m_activity_info.day_chongzhi_lastchongzhi_timestamp);

	const DailyChongzhiRewrad2Config *cfg = LOGIC_CONFIG->GetChongzhiCfg().GetDailyChongzhiRewrad2Config(m_role->GetLevel(), seq, open_day_index);
	if (NULL == cfg)
	{
		return;
	}

	if (m_activity_info.day_chongzhi < cfg->need_chongzhi)
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_COND_LIMIT);
		return;
	}

	if (m_activity_info.daily_chongzhi_fetch_reward2_flag & (1 << seq))
	{
		m_role->NoticeNum(errornum::EN_CHONGZHI_HAS_FETCH);
		return;
	}

	if (!m_role->GetKnapsack()->PutList(cfg->reward_item_count, cfg->reward_item_list, PUT_REASON_CHONGZHI_REWARD))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.daily_chongzhi_fetch_reward2_flag |= (1 << seq);

	{
		// 传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_chongzhi_daily_total_recharge_send_to_world,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp(), cfg->need_chongzhi);
		if (length > 0) 
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_CHAT);
		}
	}

	gamelog::g_log_roleactivity.printf(LL_INFO, "FetchDailyChongzhiReward2 user[%d, %s], level[%d], reward_flag[%d]",
		m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), (int)m_activity_info.daily_chongzhi_fetch_reward2_flag);

	this->SendChongZhiInfo();
	m_role->GetRoleGuild()->AddGuildRedPaperAuthority(PAPER_TYPE_DAY_TOTOAL_CHONGZHI, seq);
}

bool RoleActivity::CheckOpenServerExtraGoldReward(const ChongzhiReward *reward_cfg)
{
	int open_day = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;

	if (open_day <= 7 && NULL != reward_cfg && reward_cfg->openserver_extra_gold > 0)
	{
		// 开服前七天可以获得额外非绑			...改来改去，现在这个是获得绑定了！是绑定的！
		static MailContentParam contentparam; contentparam.Reset();
		contentparam.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_BIND_GOLD] = reward_cfg->openserver_extra_gold;

		int length1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_chongzhi_reward_subject);
		int length2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_chongzhi_reward_gold_content,
			reward_cfg->chongzhi, reward_cfg->openserver_extra_gold);

		if (length1 > 0 && length2 > 0)
		{
			MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
			return true;
		}
	}

	return false;
}

void RoleActivity::SendCollectExchangeInfo()
{
	Protocol::SCCollectExchangeInfo cmd;

	for (int i = 0; i < RAND_ACTIVITY_ITEM_COLLECTION_REWARD_MAX_COUNT; i++)
	{
		cmd.collection_exchange_times[i] = m_activity_info.collection_exchange_times[i];
	}

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&cmd, sizeof(cmd));
}

// --------------------------------------------------------------------------------------------------------
// 其他
// --------------------------------------------------------------------------------------------------------
void RoleActivity::SendServerTime()
{
	Protocol::SCTimeAck ta;
	ta.server_time = (unsigned int)EngineAdapter::Instance().Time();
	ta.server_real_start_time = (unsigned int)SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime();
	ta.server_real_combine_time = (unsigned int)SHAREDCONFIG->GetOpenServerConfig().GetServerRealCombineTime();

	ta.open_days = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time()) + 1;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ta, sizeof(Protocol::SCTimeAck));
}

void RoleActivity::SendUpdateNoticeInfo()
{
	Protocol::SCUpdateNoticeInfo uni;
	uni.server_version = LOGIC_CONFIG->GetUpdateNoticeCfg().GetOtherCfg().version;
	uni.fetch_reward_version = m_activity_info.update_notice_fetch_reward_version;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&uni, sizeof(uni));
}

void RoleActivity::OnFetchUpdateNoticeReward()
{
	int server_version = LOGIC_CONFIG->GetUpdateNoticeCfg().GetOtherCfg().version;

	if (m_activity_info.update_notice_fetch_reward_version >= server_version)
	{
		return;
	}
	
	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	m_activity_info.update_notice_fetch_reward_version = server_version;

	m_role->GetKnapsack()->Put(LOGIC_CONFIG->GetUpdateNoticeCfg().GetOtherCfg().reward_item, PUT_REASON_UPDATE_NOTICE);

	this->SendUpdateNoticeInfo();
}

void RoleActivity::OnConsumeGold(long long consume_gold)
{
	m_activity_info.day_consume_gold += (int)consume_gold;


	{
		// 随机活动
		this->OnRADayConsumeGoldAddConsume(consume_gold);
		this->OnRATotalConsumeGoldAddConsume(consume_gold);

		this->OnRAConsumeGoldRankConsumeGold((int)consume_gold);
		this->OnRAConsumeGoldFanliConsumeGold((int)consume_gold);
		this->OnRADayConsumeRankConsumeGold((int)consume_gold);
		this->OnRAContinueConsumeConsumeGold((int)consume_gold);
		this->OnRARedEnvelopeGiftConsumeGold((int)consume_gold);

		this->OnRAConsumeGoldRewardConsumeGold(consume_gold);
		this->OnRAConsumeForGiftConsumeGold((int)consume_gold);

		//消费好礼
		this->OnRAExpenseNiceGiftConsumeGold((int)consume_gold);

		// 消费好礼2
		this->OnRAExpenseNiceGift2ConsumeGold((int)consume_gold);

		this->OnRAConsumeGoldRank2ConsumeGold((int)consume_gold);
	}

	{
		// 合服活动
		if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_COMBINE_SERVER))
		{
			if (ActivityShadow::Instance().IsCSASubActivityOpen(CSA_SUB_TYPE_CONSUME_RANK))
			{
				m_activity_info.csa_consume_rank_consume_gold += static_cast<int>(consume_gold);

				int rank_type = LOGIC_CONFIG->GetCombineServerActivityConfig().GetRelatedRankType(CSA_SUB_TYPE_CONSUME_RANK);

				CombineServerActivityManager::Instance().OnCombineServerActivitySyncValue(rank_type, m_role->GetUID(),
					m_activity_info.csa_consume_rank_consume_gold, static_cast<long long>(LLONG_MAX - EngineAdapter::Instance().Time()));
			}
		}
	}
}

void RoleActivity::OnConsumeCoin(long long consume_coin)
{

}

void RoleActivity::OnMentalityGenguLevelUp()
{
	this->CheckRAMentalityTotalLevelReward();
}

void RoleActivity::OnMentalityBaseLevelUp()
{
	
}

void RoleActivity::OnPutonEquip()
{
	
}

void RoleActivity::OnStrengthenEquip(int equip_index, int old_level, int to_level)
{
	if (to_level > old_level)
	{
		this->CheckRAEquipStrengthenReward(to_level);
	}

	m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_STRENGTHEN]++;
	if (m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_STRENGTHEN] > 100)
	{
		m_activity_info.new_cornucopia_task_value_list[RA_NEW_CORNUCOPIA_TASK_TYPE_STRENGTHEN] = 100;
	}
}

void RoleActivity::OnChestShopXunBao(int count, bool is_free)
{
	this->RAChestshopAddXunbaoTimes(count);
}

void RoleActivity::OnStoneUplevel(int stone_slot, int old_level, int to_level)
{
	if (to_level > old_level)
	{
		this->SendOpenGameActivityInfo();
		this->CheckRAStoneUplevelReward();
	}
}

void RoleActivity::OnStrengthenMount(int strength_level)
{
	
}

void RoleActivity::OnStrengthenShiZhuang(int strength_level)
{
	
}

void RoleActivity::OnEquipUpLevel()
{
	
}

void RoleActivity::OnRoleUpgradeLevel(int ole_level, int level)
{
	{
		// 封测活动
		if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_CLOSEDBETA))
		{
			const CloseBetaVipLevelCfg::ConfigItem *cfg_item = LOGIC_CONFIG->GetCloseBetaCfg().GetVipLevelCfg(level);
			if (NULL != cfg_item)
			{
				if (m_role->GetVip()->GetVipLevel() < cfg_item->vip_level)
				{
					m_role->GetVip()->SetVipLevel(cfg_item->vip_level);
				}
			}
		}
	}

	this->OnRABipinSendForenotice();
}

void RoleActivity::OnActiveDegreeComplete(int active_degree_type)
{
	this->OnRADayActiveDegreeActiveDegreeChange();
}

void RoleActivity::OnKillWorldBoss(Role *role)
{
	{
		// 随机活动
		this->OnRAKillBossCountChange();
	}
}

void RoleActivity::OnKillBoss(int boss_id)
{
	int boss_seq = LOGIC_CONFIG->GetOpenGameActivityCfg().GetKillBossSeq(boss_id);
	if (0 < boss_seq && boss_seq < OGA_BOSS_MAX_SEQ)
	{
		if (0 == (m_activity_info.oga_kill_boss_flag & (static_cast<long long>(1) << boss_seq)))
		{
			m_activity_info.oga_kill_boss_flag |= (static_cast<long long>(1) << boss_seq);
			this->SendRAOpenServerBossInfo();
		}
	}
}

void RoleActivity::OnCombineServerKillBossActivity(int boss_level)
{
	// 合服活动
	if (ActivityShadow::Instance().IsSpecialActivityOpen(SPECIAL_ACTIVITY_TYPE_COMBINE_SERVER))
	{
		if (ActivityShadow::Instance().IsCSASubActivityOpen(CSA_SUB_TYPE_KILL_BOSS) && boss_level + 200 > m_role->GetLevel())	//策划需求
		{
			++m_activity_info.csa_kill_boss_kill_count;
			this->SendCSARoleInfo();
		}
	}
}

void RoleActivity::OnGiveFlower(int flower_num)
{
	this->OnRAShouYouYuXiangGiveFlower(flower_num);
}


void RoleActivity::OnChangeCapability(int cap_type)
{
	this->OnRACappabilityChange(cap_type);
}

void RoleActivity::SendRandActivityInfo()
{
	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_MAGIC_SHOP))
	{
		this->SendRAMagicShopAllInfo();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_DOUBLE_CHONGZHI))
	{
		this->SendRADoubleChongzhiInfo();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CHONGZHI_CRAZY_REBATE))
	{
		this->SendRaCrazyRebateChongzhiInfo();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_BUY_ONE_GET_ONE_FREE))
	{
		this->SendRABuyOneGetOneFreeInfo();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_CONSUME_FOR_GIFT))
	{
		this->SendRAConsumeForGiftAllInfo();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_ITEM_COLLECTION_2))
	{
		this->SendCollectSecondExchangeInfo();
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0))
	{
		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_0);
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1))
	{
		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_1);
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2))
	{
		this->SendRAOfflineSingleChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_SINGLE_CHARGE_2);
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0))
	{
		this->OnSendOfflineTotalChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_0);
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1))
	{
		this->OnSendOfflineTotalChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_1);
	}

	if (ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2))
	{
		this->OnSendOfflineTotalChargeInfo(RAND_ACTIVITY_TYPE_OFFLINE_TOTAL_CHARGE_2);
	}

	this->SendCSATouzijihuaInfo();
}

int RoleActivity::GetFishingScore()
{
	return m_activity_info.fish_score;
}

void RoleActivity::AddFishingScore(int score)
{
	if (score > 0)
	{
		m_activity_info.fish_score += score;

		this->SendFishingScoreInfo();

		gamelog::g_log_fishing.printf(LL_INFO, "AddFishingScore user[%d %s], add_scrore[%d], total_score[%d]",
			m_role->GetUID(), m_role->GetName(), score, m_activity_info.fish_score);
	}
}

bool RoleActivity::DecFishingScore(int score)
{
	if (score > 0)
	{
		m_activity_info.fish_score -= score;
		if (m_activity_info.fish_score < 0)
		{
			m_activity_info.fish_score = 0;
		}

		this->SendFishingScoreInfo();

		gamelog::g_log_fishing.printf(LL_INFO, "DecFishingScore user[%d %s], add_scrore[%d], total_score[%d]",
			m_role->GetUID(), m_role->GetName(), score, m_activity_info.fish_score);
	}

	return true;
}

void RoleActivity::SendFishingScoreInfo()
{
	Protocol::SCFishingScoreInfo fsi;
	fsi.fishing_score = m_activity_info.fish_score;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&fsi, sizeof(fsi));
}

void RoleActivity::SyncFishingGearNumList(int gear_num_list[FISHING_GEAR_MAX_COUNT], bool is_init)
{
	if (NULL == gear_num_list)
	{
		return;
	}

	if (is_init)
	{
		memcpy(gear_num_list, m_activity_info.fish_gear_num_list, sizeof(gear_num_list[0]) * FISHING_GEAR_MAX_COUNT);
	}
	else
	{
		memcpy(m_activity_info.fish_gear_num_list, gear_num_list, sizeof(m_activity_info.fish_gear_num_list));
	}
}
