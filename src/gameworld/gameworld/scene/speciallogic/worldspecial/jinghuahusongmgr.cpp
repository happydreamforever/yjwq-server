#include "jinghuahusongmgr.hpp"
#include "obj/character/role.h"
#include "servercommon/commondata.hpp"
#include "world.h"
#include "other/event/eventhandler.hpp"
#include "effect/skilleffect/effectbuff.hpp"
#include "other/route/mailroute.hpp"
#include "config/logicconfigmanager.hpp"
#include "config/activityconfig/jinghuahusongconfig.hpp"
#include "obj/otherobj/gatherobj.h"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "task/other/husongtask.hpp"
#include "other/daycounter/daycounter.hpp"
#include "npc/npc.h"
#include "other/mount/mountmanager.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "other/multimount/multimount.hpp"
#include "config/joinlimitconfig.hpp"
#include "protocal/msgrole.h"
#include "item/knapsack.h"
#include "effect/skilleffect/effectmovespeed.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "scene/changescenedelayer.h"
#include "scene/scene.h"

JingHuaHuSongMgr::JingHuaHuSongMgr() : last_dayid(0), m_next_try_refresh_time(0), m_isopen(false), m_is_finish(false)
{

}

JingHuaHuSongMgr::~JingHuaHuSongMgr()
{

}

JingHuaHuSongMgr & JingHuaHuSongMgr::Instance()
{
	static JingHuaHuSongMgr ysgcm;
	return ysgcm;
}

void JingHuaHuSongMgr::OnServerStart()
{
	int gather_type_count = LOGIC_CONFIG->GetJingHuaHusongCfg().GetGatherTypeCount();
	for (int i = 0; i < gather_type_count; i++)
	{
		const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(i);
		if (nullptr != other_cfg)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->gather_scene_id, 0);
			if (nullptr != scene)
			{
				GatherObj *gather_obj = new GatherObj();
				gather_obj->Init(NULL, other_cfg->gather_id, other_cfg->gather_time * 1000, 0, false);
				gather_obj->SetPos(other_cfg->gather_pos);
				gather_obj->SetSpecialGatherType(SPECIAL_GATHER_TYPE_JINGHUA);
				scene->AddObj(gather_obj);

				JingHuaHuSongControlParam param;
				param.gather_objid = gather_obj->GetId();
				m_refresh_control_vec.push_back(param);
			}
		}
	}
}

void JingHuaHuSongMgr::OnRoleLogin(Role *role)
{
	this->CheckJingHuaHusongTime(role, static_cast<unsigned int>(EngineAdapter::Instance().Time()));
}

void JingHuaHuSongMgr::Update(unsigned long interval, time_t now_second)
{
	if (last_dayid != EngineAdapter::Instance().DayID())
	{
		last_dayid = EngineAdapter::Instance().DayID();
		for (auto &param : m_refresh_control_vec)
		{
			param.cur_remain_gather_times = 0;
			param.last_refresh_gather_times = 0;
		}
	}

	UInt32 now_time = static_cast<UInt32>(EngineAdapter::Instance().Time());

	if (ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_JINGHUA_HUSONG))
	{
		for (int i = 0; i < LOGIC_CONFIG->GetJingHuaHusongCfg().GetGatherTypeCount() && i < static_cast<int>(m_refresh_control_vec.size()); i++)
		{
			const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(i);
			if (0 != m_refresh_control_vec[i].next_try_refresh_time && now_time >= m_refresh_control_vec[i].next_try_refresh_time)
			{
				if (nullptr != other_cfg)
				{
					m_refresh_control_vec[i].next_try_refresh_time += other_cfg->refresh_interval_s;

					if (0 == m_refresh_control_vec[i].last_refresh_gather_times)
					{
						m_refresh_control_vec[i].cur_remain_gather_times = other_cfg->gather_min_times;
					}
					else if (0 == m_refresh_control_vec[i].cur_remain_gather_times)
					{
						m_refresh_control_vec[i].cur_remain_gather_times = m_refresh_control_vec[i].last_refresh_gather_times + other_cfg->gather_change_times;
					}
					else
					{
						m_refresh_control_vec[i].cur_remain_gather_times = m_refresh_control_vec[i].last_refresh_gather_times - other_cfg->gather_change_times;
					}

					{
						if (m_refresh_control_vec[i].cur_remain_gather_times < other_cfg->gather_min_times)
						{
							m_refresh_control_vec[i].cur_remain_gather_times = other_cfg->gather_min_times;
						}

						if (m_refresh_control_vec[i].cur_remain_gather_times > other_cfg->gather_max_times)
						{
							m_refresh_control_vec[i].cur_remain_gather_times = other_cfg->gather_max_times;
						}
					}

					m_refresh_control_vec[i].last_refresh_gather_times = m_refresh_control_vec[i].cur_remain_gather_times;

					this->JinghuaRefreshNotice(i);

					// 传闻
					{
						Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->gather_scene_id, 0);
						if (nullptr != scene)
						{
							int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_jinghua_refresh_notice,
								i, scene->GetSceneName(), other_cfg->gather_pos.x, other_cfg->gather_pos.y, other_cfg->gather_scene_id, 0);
							if (len > 0)
							{
								World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_ROLL);
							}
						}
					}

					{
						Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->gather_scene_id, 0);
						if (nullptr != scene)
						{
							GatherObj *gather_obj = scene->GetGatherObj(m_refresh_control_vec[i].gather_objid);
							if (nullptr != gather_obj)
							{
								gather_obj->OnGatherChange();
							}
						}
					}
				}
			}
		}
	}
}

void JingHuaHuSongMgr::CheckJingHuaHusongTime(Role *role, time_t now_second)
{
	if (nullptr == role) return;

	if (JH_HUSONG_STATUS_NONE != role->GetCommonDataParam()->jinghua_husong_status)
	{
		if (static_cast<UInt32>(now_second) >= role->GetCommonDataParam()->jinghua_husong_invalid_time ||
			!ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_JINGHUA_HUSONG))
		{
			this->OnHusongTimeout(role);
		}
	}

	//活动结束了，踢人
	if (!ActivityShadow::Instance().IsActivtyOpen(ACTIVITY_TYPE_JINGHUA_HUSONG))
	{
		int gather_type_count = LOGIC_CONFIG->GetJingHuaHusongCfg().GetGatherTypeCount();
		for (int i = 0; i < gather_type_count && i < static_cast<int>(m_refresh_control_vec.size()); i++)
		{
			const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(i);
			if (nullptr != other_cfg && other_cfg->gather_scene_id == role->GetScene()->GetSceneID())
			{
				Posi target_pos(0, 0);
				int target_scene_id = role->GetLastScene(&target_pos);
				World::GetInstWorld()->GetSceneManager()->GoTo(role, target_scene_id, -1, target_pos);
				return;
			}
		}
	}
}

void JingHuaHuSongMgr::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	if (nullptr == role || nullptr == role->GetScene())
	{
		return;
	}

	if (role->GetHusongTask()->IsHusongStatus())
	{
		role->NoticeNum(errornum::EN_JINGHUA_HUSONG_TASK_LIMIT);
		return;
	}

	if (Role::MOVE_MODE_FLY == role->GetMoveMode())
	{
		role->NoticeNum(errornum::EN_JINGHUA_GATHER_FLY_LIMIT);
		return;
	}

	if (JH_HUSONG_STATUS_NONE != role->GetCommonDataParam()->jinghua_husong_status)
	{
		role->NoticeNum(errornum::EN_JINGHUA_ALREADY_HAVE);
		return;
	}

	Obj *obj = role->GetScene()->GetObj(obj_id);
	if (nullptr == obj || Obj::OBJ_TYPE_GATHER != obj->GetObjType())
	{
		return;
	}

	const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfgByGatherID(gather_id);
	if (nullptr == other_cfg)
	{
		return;
	}

	if (other_cfg->gather_type < 0 || other_cfg->gather_type >= static_cast<int>(m_refresh_control_vec.size()))
	{
		return;
	}

	GatherObj *gather_obj = (GatherObj*)obj;
	if (other_cfg->gather_id != gather_obj->GatherId() || role->GetScene()->GetSceneID() != other_cfg->gather_scene_id)
	{
		return;
	}

	if (this->IsLevelLimit(role))
	{
		role->NoticeNum(errornum::EN_ITEM_LEVEL_LIMIT);
		return;
	}

	if (m_refresh_control_vec[other_cfg->gather_type].cur_remain_gather_times <= 0)
	{
		role->NoticeNum(errornum::EN_JINGHUA_GATHER_NONE);
		return;
	}

	int day_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);
	if (day_count >= other_cfg->gather_day_count + role->GetCommonDataParam()->jinghua_husong_vip_buy_times)
	{
		role->NoticeNum(errornum::EN_JINGHUA_GATHER_DAYCOUNT_NOT_ENOUGH);
		return;
	}
	role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);

	--m_refresh_control_vec[other_cfg->gather_type].cur_remain_gather_times;
	gather_obj->OnGatherChange();

	this->OnRoleHusongStatusChange(role, JH_HUSONG_STATUS_HS_FULL, other_cfg->gather_type);

	// 传闻
	{
		int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_jinghua_gather,
			role->GetUID(), role->GetName(), role->GetCamp(), other_cfg->gather_scene_id);
		if (len > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_ROLL);
		}
	}

	gamelog::g_log_jinghua_husong.printf(LL_INFO, "OnGather user %d %s, m_cur_remain_gather_times %d",
		role->GetUID(), role->GetName(), m_refresh_control_vec[other_cfg->gather_type].cur_remain_gather_times);
}

void JingHuaHuSongMgr::OnRoleDie(Role *die_role, Role *killer_role)
{
	if (nullptr == die_role || nullptr == killer_role || die_role == killer_role)
	{
		return;
	}

	if (killer_role->GetHusongTask()->IsHusongStatus())
	{
		return;
	}

	if (Role::MOVE_MODE_FLY == killer_role->GetMoveMode())
	{
		return;
	}

	if (this->IsLevelLimit(killer_role))
	{
		return;
	}

	int die_type = die_role->GetCommonDataParam()->jinghua_husong_type;
	int killer_type = killer_role->GetCommonDataParam()->jinghua_husong_type;
	if (die_type >= 0 && killer_type >= 0 && die_type != killer_type)
	{
		return;
	}

	// 看击杀规则
	if (JH_HUSONG_STATUS_HS_FULL == die_role->GetCommonDataParam()->jinghua_husong_status &&
		JH_HUSONG_STATUS_NONE == killer_role->GetCommonDataParam()->jinghua_husong_status)
	{
		//this->BeRobbed(die_role, killer_role);
		this->OnRoleHusongStatusChange(die_role, JH_HUSONG_STATUS_HS_LOST, die_type);
		this->OnRoleHusongStatusChange(killer_role, JH_HUSONG_STATUS_HS_LOST, die_type);
	}
	else if (JH_HUSONG_STATUS_HS_FULL == die_role->GetCommonDataParam()->jinghua_husong_status &&
		JH_HUSONG_STATUS_HS_LOST == killer_role->GetCommonDataParam()->jinghua_husong_status)
	{
		//this->BeRobbed(die_role, killer_role);
		this->OnRoleHusongStatusChange(die_role, JH_HUSONG_STATUS_HS_LOST, die_type);
		this->OnRoleHusongStatusChange(killer_role, JH_HUSONG_STATUS_HS_FULL, die_type);
	}

	killer_role->GetCommonDataParam()->jinghua_husong_rob_count++;
}

void JingHuaHuSongMgr::OnCommit(Role *role)
{
	if (nullptr == role) return;

	const int husong_status = role->GetCommonDataParam()->jinghua_husong_status;

	if (husong_status <= JH_HUSONG_STATUS_NONE || husong_status >= JH_HUSONG_STATUS_MAX)
	{
		role->NoticeNum(errornum::EN_JINGHUA_NOT_IN_ROLE);
		return;
	}

	const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(role->GetCommonDataParam()->jinghua_husong_type);
	if (nullptr == other_cfg)
	{
		return;
	}

	NPC *npc = role->GetScene()->GetNPCList()->GetNpc(other_cfg->commit_npcid);
	if (nullptr == npc)
	{
		return;
	}

	if (!npc->CanTouch(role))
	{
		return;
	}

	++role->GetCommonDataParam()->jinghua_husong_commit_count;

	const JHHusongRewardCfg *reward_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetJingHuaRewardCfg(role->GetCommonDataParam()->jinghua_husong_type,
		role->GetCommonDataParam()->jinghua_husong_commit_count);
	if (nullptr != reward_cfg)
	{
		this->OnRoleHusongStatusChange(role, JH_HUSONG_STATUS_NONE, -1);

		const ItemConfigData *reward_item_list = nullptr;
		if (JH_HUSONG_STATUS_HS_FULL == husong_status)
		{
			reward_item_list = reward_cfg->total_reward_item_list;
		}
		else if (JH_HUSONG_STATUS_HS_LOST == husong_status)
		{
			reward_item_list = reward_cfg->be_robbed_reward_item_list;
		}
		else
		{
			return;
		}

		if (nullptr != reward_item_list)
		{
			role->GetKnapsack()->PutListOrMail(reward_item_list, PUT_REASON_JH_HUSONG);
			this->SyncRoleHusongInfo(role);

			role->NoticeNum(noticenum::NT_COMMIT_SUCC);

			gamelog::g_log_jinghua_husong.printf(LL_INFO, "OnCommit user %d %s, commit_count %d, husong_status %d",
				role->GetUID(), role->GetName(), role->GetCommonDataParam()->jinghua_husong_commit_count, husong_status);
		}
	}
}

void JingHuaHuSongMgr::OnHusongTimeout(Role *role)
{
	if (nullptr == role) return;

	++role->GetCommonDataParam()->jinghua_husong_commit_count;
	this->SyncRoleHusongInfo(role);

	const JHHusongRewardCfg *reward_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetJingHuaRewardCfg(role->GetCommonDataParam()->jinghua_husong_type,
		role->GetCommonDataParam()->jinghua_husong_commit_count);
	if (nullptr == reward_cfg)
	{
		return;
	}

	this->OnRoleHusongStatusChange(role, JH_HUSONG_STATUS_NONE, -1);

	static MailContentParam contentparam; contentparam.Reset();
	for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM && i < reward_cfg->be_robbed_reward_item_count; ++i)
	{
		contentparam.AddItem(reward_cfg->be_robbed_reward_item_list[i]);
	}

	int length_1 = SNPRINTF(contentparam.subject, sizeof(contentparam.subject), gamestring::g_jinghua_husong_timeout_subject);
	int length_2 = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_jinghua_husong_timeout_content);
	if (length_1 > 0 && length_2 > 0)
	{
		MailRoute::MailToUser(role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);
	}

	gamelog::g_log_jinghua_husong.printf(LL_INFO, "OnHusongTimeout user %d %s, commit_count %d",
		role->GetUID(), role->GetName(), role->GetCommonDataParam()->jinghua_husong_commit_count);
}

void JingHuaHuSongMgr::CheckBuffStatus(Role *role, bool is_add)
{
	if (nullptr == role) return;

	if (is_add)
	{
		if (this->IsHusongStatus(role))
		{
			const int HUSONG_BUFF_LAST_TIMES_MS = 7200 * 1000;
			int dec_speed_percent = 7000;

			EffectMoveSpeed *effect_speed = new EffectMoveSpeed(role->GetId(), EffectBase::PRODUCT_ID_JINGHUAHUSONG, HUSONG_BUFF_LAST_TIMES_MS, EBT_CHIHUAN, 1, EffectBase::PRODUCT_METHOD_JINGHUA_HUSONG);
			effect_speed->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_2);
			int value = static_cast<int>(role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED) * (dec_speed_percent * ROLE_ATTR_PER));
			effect_speed->SetMoveSpeed(-value, -dec_speed_percent / 100);
			role->AddEffect(effect_speed);
		}
	}
	else
	{
		role->GetEffectList()->FindAndRemoveEffect(EffectBase::EFFECT_TYPE_MOVESPEED, EBT_CHIHUAN, INVALID_OBJ_ID, EffectBase::PRODUCT_METHOD_JINGHUA_HUSONG, EffectBase::PRODUCT_ID_JINGHUAHUSONG);
	}
}

void JingHuaHuSongMgr::OnRoleHusongStatusChange(Role *role, int status, int type)
{
	if (nullptr == role) return;

	const int old_status = role->GetCommonDataParam()->jinghua_husong_status;
	role->GetCommonDataParam()->jinghua_husong_status = status;
	role->GetCommonDataParam()->jinghua_husong_type = type;

	if (JH_HUSONG_STATUS_NONE == old_status && JH_HUSONG_STATUS_NONE != status)
	{
		//下坐骑
		role->GetMountManager()->GoonMount(false, false);
		role->GetFightMountManager()->GoonFightMount(false, false);
		role->GetMultiMount()->MountOn(false);

		this->CheckBuffStatus(role, true);

		const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(type);
		if (nullptr != other_cfg)
		{
			role->GetCommonDataParam()->jinghua_husong_invalid_time = static_cast<UInt32>(EngineAdapter::Instance().Time()) + other_cfg->husong_timeout;
		}
	}
	else if (JH_HUSONG_STATUS_NONE != old_status && JH_HUSONG_STATUS_NONE == status)
	{
		//role->GetMountManager()->GoonMount(true, false, true);
		this->CheckBuffStatus(role, false);
		role->GetCommonDataParam()->jinghua_husong_invalid_time = 0;
	}

	this->BroadcastHusongInfo(role);
}

bool JingHuaHuSongMgr::IsLevelLimit(Role *role)
{
	if (nullptr == role) return true;

	JoinLimitUnit limit_unit;
	bool is_limit = LOGIC_CONFIG->GetJoinLimitConfig().GetOtherJoinLimit(JLMT_OTHER_JH_HUSONG_JOIN, &limit_unit);

	if (is_limit && role->GetLevel() < limit_unit.level)
	{
		return true;
	}

	return false;
}

bool JingHuaHuSongMgr::IsHusongStatus(Role *role)
{
	if (nullptr == role) return false;

	return role->GetCommonDataParam()->jinghua_husong_status != JH_HUSONG_STATUS_NONE;
}

int JingHuaHuSongMgr::GetRemainGatherTimes(ObjID obj_id)
{
	for (const auto &cfg : m_refresh_control_vec)
	{
		if (cfg.gather_objid == obj_id)
		{
			return cfg.cur_remain_gather_times;
		}
	}

	return -1;
}

unsigned int JingHuaHuSongMgr::GetNextRefreshTime(ObjID obj_id)
{
	for (const auto &cfg : m_refresh_control_vec)
	{
		if (cfg.gather_objid == obj_id)
		{
			return cfg.next_try_refresh_time;
		}
	}

	return 0;
}

void JingHuaHuSongMgr::SyncRoleHusongInfo(Role *role)
{
	if (nullptr == role) return;

	int commit_count = role->GetCommonDataParam()->jinghua_husong_commit_count;
	int husong_invalid_time = role->GetCommonDataParam()->jinghua_husong_invalid_time;

	int can_gather_times = 0;
	const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(0);
	if (nullptr != other_cfg)
	{
		can_gather_times = other_cfg->gather_day_count + role->GetCommonDataParam()->jinghua_husong_vip_buy_times -
			role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);
	}

	int rob_count = role->GetCommonDataParam()->jinghua_husong_rob_count;

	role->SyncCommonInfo(Protocol::SCIT_JINGHUA_HUSONG_INFO, commit_count, husong_invalid_time, can_gather_times, rob_count);
}

void JingHuaHuSongMgr::BroadcastHusongInfo(Role *role)
{
	if (nullptr == role || nullptr == role->GetScene()) return;

	static Protocol::SCJinghuaHusongViewChange cmd;
	cmd.obj_id = role->GetId();
	cmd.jinghua_husong_status = role->GetCommonDataParam()->jinghua_husong_status;
	cmd.jinghua_husong_type = role->GetCommonDataParam()->jinghua_husong_type;
	cmd.reserve_ch = 0;
	cmd.reserve_sh = 0;

	role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(role->GetObserHandle(), (void*)&cmd, sizeof(cmd));
}

void JingHuaHuSongMgr::JinghuaRefreshNotice(int type)
{
		static Protocol::SCCommonInfo cmd;
		cmd.info_type = Protocol::SCIT_JINGHUA_HUSONG_INFO;
		cmd.param1 = -1;									//告诉客户端刷新
		cmd.param2 = 0;
		cmd.param3 = 0;
		cmd.param4 = 0;

		World::GetInstWorld()->SendToAllGateway((char *)&cmd, sizeof(cmd));
}

void JingHuaHuSongMgr::BuyGatherTimes(Role *role)
{
	//if (nullptr == role) return;

	//int vip_max_buy_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(role->GetVip()->GetVipLevel(), VAT_JINGHUA_HUSONG_BUY_TIMES);
	//if (role->GetCommonDataParam()->jinghua_husong_vip_buy_times >= vip_max_buy_times)
	//{
	//	role->NoticeNum(errornum::EN_FIGHTING_VIP_BUY_LIMIT);
	//	return;
	//}

	//// 消耗
	//int cost = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg().buy_cost;
	//if (!role->GetKnapsack()->GetMoney()->UseGold(cost, __FUNCTION__))
	//{
	//	role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
	//	return;
	//}

	//// 给予
	//++role->GetCommonDataParam()->jinghua_husong_vip_buy_times;

	//this->SyncRoleHusongInfo(role);

	//gamelog::g_log_jinghua_husong.printf(LL_INFO, "JingHuaHuSongMgr::BuyGatherTimes user[%d %s] consume_gold[%d]", role->GetUID(), role->GetName(), cost);
}

void JingHuaHuSongMgr::GmRefresh()
{
	for (auto &param : m_refresh_control_vec)
	{
		param.next_try_refresh_time = static_cast<UInt32>(EngineAdapter::Instance().Time());
	}
}

void JingHuaHuSongMgr::SendGatherInfo(Role *role)
{
	int gather_type_count = LOGIC_CONFIG->GetJingHuaHusongCfg().GetGatherTypeCount();
	for (int i = 0; i < gather_type_count && i < static_cast<int>(m_refresh_control_vec.size()); i++)
	{
		const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(i);
		if (nullptr != other_cfg)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->gather_scene_id, 0);
			if (nullptr != scene)
			{
				GatherObj *gather_obj = scene->GetGatherObj(m_refresh_control_vec[i].gather_objid);
				if (nullptr != gather_obj)
				{
					gather_obj->OnGatherChange();
				}
			}
		}
	}
}

bool JingHuaHuSongMgr::IsInJingHuaHusongScene(Role *role)
{
	if (nullptr == role)
	{
		return false;
	}

	int role_scene_id = role->GetScene()->GetSceneID();
	int gather_type_count = LOGIC_CONFIG->GetJingHuaHusongCfg().GetGatherTypeCount();
	for (int i = 0; i < gather_type_count; ++i)
	{
		const JHHusongOtherCfg * cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(i);
		if (nullptr != cfg && cfg->gather_scene_id == role_scene_id)
		{
			return true;
		}
	}

	return false;
}

void JingHuaHuSongMgr::SetNextRefreshTime(UInt32 next_refresh_time)
{
	for (auto &cfg : m_refresh_control_vec)
	{
		cfg.next_try_refresh_time = next_refresh_time;
	}
}

void JingHuaHuSongMgr::BeRobbed(Role* die_role, Role* killer)
{
	//if (NULL == die_role || NULL == killer) return;

	//const JHHusongOtherCfg &other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg();

	//static MailContentParam content_param; content_param.Reset();

	//{
	//	// 被劫直接半状态完成任务
	//	this->OnRoleHusongStatusChange(die_role, JH_HUSONG_STATUS_NONE);

	//	++die_role->GetCommonDataParam()->jinghua_husong_commit_count;

	//	int get_jinghua = other_cfg->gather_get_jinghua;
	//	get_jinghua = get_jinghua - static_cast<int>(get_jinghua * other_cfg->lost_jinghua_per * 0.01);

	//	int reward_per = LOGIC_CONFIG->GetJingHuaHusongCfg().GetJingHuaRewardPer(die_role->GetCommonDataParam()->jinghua_husong_commit_count);
	//	get_jinghua = static_cast<int>(get_jinghua * reward_per * 0.01);
	//	if (get_jinghua > 0)
	//	{
	//		content_param.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_YUANLI] = get_jinghua;
	//		int length = SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_jinghua_husong_be_robbed_content);
	//		if (length > 0)
	//		{
	//			MailRoute::Instance().MailToUser(die_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, content_param);
	//		}
	//	}

	//	this->SyncRoleHusongInfo(die_role);

	//	gamelog::g_log_jinhua_husong.printf(LL_INFO, "BeRobbed user %d %s, reward_per %d get_jinghua %d, commit_count %d, robber[%d %s]",
	//		die_role->GetUID(), die_role->GetName(), reward_per, get_jinghua, die_role->GetCommonDataParam()->jinghua_husong_commit_count,
	//		killer->GetUID(), killer->GetName());
	//}

	//{
	//	content_param.Reset();

	//	if (killer->GetCommonDataParam()->jinghuahusong_rob_count >= other_cfg->rob_count)
	//	{
	//		return;
	//	}

	//	int robber_get_jinghua = static_cast<int>(other_cfg->gather_get_jinghua * (other_cfg->lost_jinghua_per * 0.01));

	//	content_param.virtual_item_list.virtual_item[MAIL_VIRTUAL_ITEM_YUANLI] = robber_get_jinghua;
	//	int length = SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_jinghua_husong_rob_other_content, robber_get_jinghua);
	//	if (length > 0)
	//	{
	//		MailRoute::Instance().MailToUser(killer->GetUserId(), SYSTEM_MAIL_REASON_INVALID, content_param);
	//	}

	//	++killer->GetCommonDataParam()->jinghuahusong_rob_count;
	//}
}

bool JingHuaHuSongMgr::CanSweep(Role* role)
{
	//if (NULL == role) return false;

	//const JHHusongOtherCfg &other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg();

	//int day_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);
	//if (day_count >= other_cfg->gather_day_count)
	//{
	//	role->NoticeNum(errornum::EN_JINGHUA_GATHER_DAYCOUNT_NOT_ENOUGH);
	//	return false;
	//}

	return true;
}

void JingHuaHuSongMgr::Sweep(Role* role)
{
	//if (NULL == role) return;

	//const JHHusongOtherCfg &other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg();

	//int day_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);
	//const int left_times = other_cfg->gather_day_count - day_count;

	//int get_jinghua = other_cfg->gather_get_jinghua;

	//for (int i = 0; i < left_times; ++i)
	//{
	//	role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);
	//	++role->GetCommonDataParam()->jinghua_husong_commit_count;

	//	int reward_per = LOGIC_CONFIG->GetJingHuaHusongCfg().GetJingHuaRewardPer(role->GetCommonDataParam()->jinghua_husong_commit_count);
	//	get_jinghua = static_cast<int>(get_jinghua * reward_per * 0.01);

	//	if (get_jinghua > 0)
	//	{
	//		role->AddYuanli(get_jinghua, "JingHuaHuSong");
	//	}
	//}

	//this->SyncRoleHusongInfo(role);
}

short JingHuaHuSongMgr::GetSweepLeftTimes(Role* role)
{
	//if (NULL == role) return 0;

	//const JHHusongOtherCfg &other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg();
	//int day_count = role->GetDayCounter()->GetDayCount(DayCounter::DAYCOUNT_ID_JINGHUA_GATHER_COUNT);

	//return other_cfg->gather_day_count - day_count;
	return 0;
}

void JingHuaHuSongMgr::OnFinish()
{
	//	m_next_try_refresh_time = static_cast<UInt32>(EngineAdapter::Instance().NextDayInterval(0, 0, 0) + EngineAdapter::Instance().Time() + other_cfg->open_time_s);

	int gather_type_count = LOGIC_CONFIG->GetJingHuaHusongCfg().GetGatherTypeCount();

	std::set<Scene *> kick_out_scene_set;

	for (int i = 0; i < gather_type_count && i < static_cast<int>(m_refresh_control_vec.size()); i++)
	{
		m_refresh_control_vec[i].last_refresh_gather_times = 0;
		m_refresh_control_vec[i].cur_remain_gather_times = 0;
		const JHHusongOtherCfg *other_cfg = LOGIC_CONFIG->GetJingHuaHusongCfg().GetOtherCfg(i);
		if (nullptr != other_cfg)
		{
			Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(other_cfg->gather_scene_id, 0);
			if (nullptr != scene)
			{
				kick_out_scene_set.insert(scene);
				GatherObj *gather_obj = scene->GetGatherObj(m_refresh_control_vec[i].gather_objid);
				if (nullptr != gather_obj)
				{
					gather_obj->OnGatherChange();
				}
			}
		}
	}

	//踢人
	for (Scene *scene : kick_out_scene_set)
	{
		if (nullptr != scene)
		{
			for (int i = 0; i < static_cast<int>(scene->RoleNum()); ++i)
			{
				Role *role = scene->GetRoleByIndex(i);
				this->OnHusongTimeout(role);
				if (NULL != role)
				{
					Posi target_pos(0, 0);
					int target_scene_id = role->GetLastScene(&target_pos);
					ChangeSceneDelayer *timer = new ChangeSceneDelayer(World::GetInstWorld()->GetSceneManager(), scene->GetIndex(), role->GetId(),
						role->GetUserId(), target_scene_id, 0, target_pos, CHANGE_SCENE_REASON_INVALID);

					EngineAdapter::Instance().CreateTimer(1, timer);
				}
			}
		}
	}
}
