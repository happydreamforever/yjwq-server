#include "gameworld/monster/monsterpool.h"
#include "specialcrossmining.hpp"
#include "obj/character/role.h"
#include "obj/character/monster.h"
#include "obj/otherobj/effectobj.h"
#include "engineadapter.h"
#include "internalcomm.h"
#include "world.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "servercommon/serverconfig/crossminingconfig.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "servercommon/string/globalstr.h"
#include "servercommon/internalprotocal/crossgameprotocal.h"
#include "other/route/mailroute.hpp"
#include "other/cross/rolecross.h"
#include "other/specialappearance/specialappearance.hpp"
#include "obj/otherobj/gatherobj.h"
#include "servercommon/string/crossstr.h"
#include "item/itempool.h"
#include "item/knapsack.h"
#include "protocal/msgmining.h"
#include "protocal/msgfb.h"
#include "effect/skilleffect/effectspecialstate.hpp"
#include "effect/skilleffect/effectotherbuff.hpp"
#include "other/welfare/welfare.hpp"
#include "servercommon/userprotocal/msgsystem.h"
#include <algorithm>

SpecialCrossMining::SpecialCrossMining(Scene *scene) : SpecialLogic(scene), m_activity_status(0), m_now_second(0), m_had_update(false), 
		m_gm_next_event_type(0), m_gm_set_event_valid(false), m_activity_end_time(0), m_broadcast_times(0), m_next_broadcast_time(0)
{
}

SpecialCrossMining::~SpecialCrossMining()
{
}

void SpecialCrossMining::Update(unsigned long interval, time_t now_second)
{
	if (m_activity_status != CROSS_ACTIVITY_MINING_STATUS_OPEN)
	{
		return;
	}

	SpecialLogic::Update(interval, now_second);

	//本场景逻辑每秒更新
	if (m_now_second == now_second)
	{
		return;
	}
	m_now_second = static_cast<unsigned int>(now_second);

	if (!m_had_update)
	{
		const auto &gather_map = CrossMiningConfig::Instance().GetAllGatherCfg();
		for (const auto &cfg : gather_map)
		{
			m_next_refresh_gather_timestamp_map.insert(std::make_pair(cfg.first, now_second));
		}

		m_had_update = true;
	}

	for (auto &refresh : m_next_refresh_gather_timestamp_map)
	{
		if (m_now_second >= refresh.second)
		{
			auto *cfg = CrossMiningConfig::Instance().GetGatherCfg(refresh.first);
			if (nullptr != cfg)
			{
				refresh.second = now_second + cfg->gather_refresh_interval;
			}
			this->RefreshGahter(refresh.first);
		}
	}

	do 
	{
		if (m_broadcast_times < CrossMiningConfig::Instance().GetBroadCastTimes() && 0 != m_next_broadcast_time && m_now_second > m_next_broadcast_time)
		{
			unsigned int to_end_interval_s = m_activity_end_time - m_next_broadcast_time;
			int to_end_interval_min = to_end_interval_s / 60;

			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_mining_end_notice, to_end_interval_min);
			if (length > 0)
			{
				static Protocol::SCSystemMsg sm;
				int sendlen = 0;
				if (World::GetInstWorld()->GetSceneManager()->CreateSystemMsg(&sm, &sendlen, gamestring::GAMESTRING_BUF, length, SYS_MSG_ACTIVE_NOTICE, 0, 0))
				{
					m_scene->SendToRole((const char *)&sm, sendlen);
				}
			}

			++m_broadcast_times;

			unsigned int interval = CrossMiningConfig::Instance().GetBroadCastInterval(m_broadcast_times);
			if (0 == interval)
			{
				break;
			}

			m_next_broadcast_time += interval;
		}

	} while (false);

	this->FreshRoleAutoMiningInfo();
}

void SpecialCrossMining::OnRoleEnterScene(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &user_info = m_role_info_map[uuid];
	user_info.uuid = uuid;
	user_info.prof = role->GetProf();
	role->GetName(user_info.name);
	user_info.enter_scene_timestamp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	this->SendRoleInfo(role);
	this->SendGatherPosInfo(role);
	this->SendRankInfo(role);

	role->GetWelfare()->OnJoinActivity(ACTIVITY_FIND_TYPE_MINING);
	role->GetSpecialAppearance()->SetFbAppearance(SPECIAL_APPEARANCE_TYPE_CROSS_MINING, role->GetSex(), 0, true);
}

void SpecialCrossMining::OnRoleLeaveScene(Role *role, bool is_logout)
{
	if (NULL == role) return;

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	m_role_info_map[uuid].status = SPECIAL_CROSS_MINING_ROLE_STATUS_MINING;
	m_role_info_map[uuid].buff_end_time = 0;

	role->GetSpecialAppearance()->SetFbAppearance(0, 0, 0, true);

	role->BackToOriginalServer();
}

void SpecialCrossMining::OnAddObj(Obj *obj)
{
	//if (Obj::OBJ_TYPE_GATHER == obj->GetObjType())
	//{
	//	GatherObj *gather = (GatherObj *)obj;

	//	int gather_id = gather->GatherId();

	//	const CrossMiningGatherCfg *cfg = CrossMiningConfig::Instance().GetGatherCfg(gather_id);
	//	if (nullptr != cfg)
	//	{
	//		m_gather_pos_map[obj->GetId()] = Protocol::SCCrossMiningGatherPosInfo::PosCfg(cfg->gather_id, obj->GetPos());
	//	}

	//	const auto &gather_cfg_map = CrossMiningConfig::Instance().GetAllGatherCfg();
	//	for (const auto &cfg : gather_cfg_map)
	//	{
	//		if (cfg.second.box_gather_id == gather_id)
	//		{
	//			this->SendGatherPosInfo();
	//		}
	//	}
	//}
}

void SpecialCrossMining::OnRemoveObj(Obj *obj)
{
	if (Obj::OBJ_TYPE_GATHER == obj->GetObjType())
	{
		GatherObj *gather = (GatherObj *)obj;
		const CrossMiningGatherCfg *cfg = CrossMiningConfig::Instance().GetGatherCfg(gather->GatherId());
		if (nullptr != cfg)
		{
			if (m_gather_pos_map.find(gather->GetId()) != m_gather_pos_map.end())
			{
				m_gather_pos_map.erase(gather->GetId());

				this->SendGatherPosInfo();
			}
		}
	}
}

void SpecialCrossMining::OnCharacterDie(Character *dead, ObjID killer_id)
{
	if (dead != nullptr && Obj::OBJ_TYPE_MONSTER == dead->GetObjType())
	{
		Obj *killer_obj = m_scene->GetObj(killer_id);
		if (nullptr == killer_obj || killer_obj->GetObjType() != Obj::OBJ_TYPE_ROLE)
		{
			return;
		}

		Monster *monster = reinterpret_cast<Monster *>(dead);
		//Role *killer_role = reinterpret_cast<Role *>(killer_obj);
		//long long uuid = UniqueUserIDToLongLong(killer_role->GetUniqueUserID());
		//RoleInfo &role_info = m_role_info_map[uuid];

		const CrossMiningGatherCfg *gather_cfg = CrossMiningConfig::Instance().GetGatherCfgByMonsterID(monster->GetMonsterId());
		if (gather_cfg != nullptr)
		{
			Posi gather_pos(0, 0);
			int get_index = 0;
			for (int i = 0; i < gather_cfg->box_num; ++i)
			{
				// 最多32次，找到一个有效位置
				for (int i = 0; i < 32; ++i)
				{
					if (CrossMiningConfig::Instance().GetBoxRandomPos(m_scene, dead->GetPos(), gather_cfg->box_pos_range, &get_index, &gather_pos))
					{
						if (m_scene->GetMap()->Validate(Obj::OBJ_TYPE_ROLE, gather_pos.x, gather_pos.y))
						{
							GatherObj *gather_obj = new GatherObj();
							gather_obj->Init(nullptr, gather_cfg->box_gather_id, gather_cfg->box_gather_time * 1000, 0, true);
							gather_obj->SetPos(gather_pos);
							gather_obj->SetSpecialGatherType(SPECIAL_GATHER_TYPE_CROSS_MINING);
							gather_obj->SetCanGatherMultUser(false);
							m_scene->AddObj(gather_obj);

							//m_gather_pos_map[gather_obj->GetId()] = Protocol::SCCrossMiningGatherPosInfo::PosCfg(gather_cfg->box_gather_id, gather_pos);

							break;
						}
					}
				}
			}

			//this->SendGatherPosInfo();
			//this->SendRoleInfo(killer_role);
		}
	}
}

bool SpecialCrossMining::SpecialCanGather(Role *role, GatherObj *gather)
{
	if (nullptr == role || nullptr == gather) return false;

	// 必须是矿石才会限制采集
	if (nullptr == CrossMiningConfig::Instance().GetGatherCfg(gather->GatherId()))
	{
		return true;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	const CrossMiningOtherCfg &other_cfg = CrossMiningConfig::Instance().GetOtherCfg();

	if (role_info.used_mining_times >= other_cfg.free_mining_times + role_info.add_mining_times)
	{
		role->NoticeNum(errornum::EN_MINING_HAVE_NO_CHANCE);
		return false;
	}

	return true;
}

void SpecialCrossMining::OnStartGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	//Obj *obj = m_scene->GetObj(obj_id);
	//if (nullptr != obj && obj->GetObjType() == Obj::OBJ_TYPE_GATHER)
	//{
	//	GatherObj *gather = (GatherObj *)obj;
	//	gather->OnGatherChange();
	//}
}

void SpecialCrossMining::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	//Obj *obj = m_scene->GetObj(obj_id);
	//if (nullptr != obj && obj->GetObjType() == Obj::OBJ_TYPE_GATHER)
	//{
	//	GatherObj *gather = (GatherObj *)obj;
	//	gather->OnGatherChange();
	//}

	const auto &gather_cfg_map = CrossMiningConfig::Instance().GetAllGatherCfg();
	for (const auto &cfg : gather_cfg_map)
	{
		if (cfg.second.box_gather_id == gather_id)
		{
			role->GetKnapsack()->PutOrMail(cfg.second.box_reward_item, PUT_REASON_CROSS_MINING_REWARD);
			break;
		}
	}
}

int SpecialCrossMining::GetSpecialParam(Role *role)
{
	if (nullptr == role)
	{
		return 0;
	}
	return role->GetEffectList()->FindOtherEffectBuff(EffectBase::PRODUCT_ID_GATHER_NOT_STOP) != nullptr ? 1 : 0;
}

void SpecialCrossMining::OnActivityOpen()
{
	m_activity_status = CROSS_ACTIVITY_MINING_STATUS_OPEN;

	m_broadcast_times = 0;
	m_next_broadcast_time = 0;

	unsigned int interval = CrossMiningConfig::Instance().GetBroadCastInterval(m_broadcast_times);
	if (interval > 0)
	{
		m_next_broadcast_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + interval;
	}
}

void SpecialCrossMining::OnActivityClose()
{
	m_activity_status = CROSS_ACTIVITY_MINING_STATUS_CLOSE;

	m_next_broadcast_time = 0;
	m_broadcast_times = 0;
	m_activity_end_time = 0;

	this->RewardOnActivityClose();

	m_role_info_map.clear();
	memset(m_rank_info, 0, sizeof(m_rank_info));

	for (int i = 0; i < (int)m_scene->RoleNum(); i++)
	{
		Role *role = m_scene->GetRoleByIndex(i);
		if (NULL != role)
		{
			role->BackToOriginalServer();
		}
	}

	for (UInt32 i = 0; i < m_scene->MonsterNum(); i++)
	{
		Monster *monster = m_scene->GetMonsterByIndex(i);
		if (NULL != monster)
		{
			monster->ForceSetDead();
		}
	}
}

void SpecialCrossMining::OnActivityStandy()
{
	m_activity_status = CROSS_ACTIVITY_MINING_STATUS_STANDY;
}

void SpecialCrossMining::OperaMining(Role *role, int area_index)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	if (NULL == role || area_index < 0 || area_index >= CROSS_MINING_AREA_TYPE_MAX)
	{
		return;
	}

	if (role->GetRoleStatus() != Role::ROLE_STATUS_GATHER)
	{
		role->NoticeNum(errornum::EN_CROSS_MINING_MINE_BE_GRABBED);
		return;
	}

	Obj *obj = m_scene->GetObj(role->GetGatheringObjID());
	if (nullptr == obj || obj->GetObjType() != Obj::OBJ_TYPE_GATHER)
	{
		return;
	}

	GatherObj *gather = (GatherObj *)obj;
	int gather_id = gather->GatherId();

	const CrossMiningGatherCfg *gather_cfg = CrossMiningConfig::Instance().GetGatherCfg(gather_id);
	if (nullptr == gather_cfg)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	const CrossMiningOtherCfg &other_cfg = CrossMiningConfig::Instance().GetOtherCfg();

	if (role_info.used_mining_times >= other_cfg.free_mining_times + role_info.add_mining_times)
	{
		return;
	}
	
	//消耗
	++role_info.used_mining_times;

	//奖励
	const CrossMiningAreaCfg::RewardConfig *reward_cfg = nullptr;
	if (m_gm_set_event_valid)
	{
		reward_cfg = CrossMiningConfig::Instance().GmGetMiningRewardCfg(area_index, m_gm_next_event_type);
		m_gm_set_event_valid = false;
	}
	else
	{
		reward_cfg = CrossMiningConfig::Instance().GetMiningRewardCfg(area_index);
	}

	if (nullptr == reward_cfg)
	{
		return;
	}

	// 区域积分奖励
	const int area_score = CrossMiningConfig::Instance().GetAreaScore(area_index);
	this->AddScore(role, area_score);

	//连击
	if (CROSS_MINING_AREA_TYPE_RED == area_index)
	{
		if ((role_info.combo_times != 0 && role_info.last_mining_area_index == area_index) || (0 == role_info.combo_times))
		{
			++role_info.combo_times;

			const CrossMiningComboCfg *combo_cfg = CrossMiningConfig::Instance().GetMiningComboRewardCfg(role_info.combo_times);
			if (combo_cfg != nullptr)
			{
				if (0 == (role_info.combo_reward_flag & (1 << combo_cfg->seq)))
				{
					role_info.combo_reward_flag |= (1 << combo_cfg->seq);
					this->AddScore(role, combo_cfg->reward_score);

					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_mining_combos_content,
						role->GetUID(), role->GetName(), role->GetCamp(), role_info.combo_times, combo_cfg->reward_score);

					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}

			if (role_info.combo_times > role_info.max_combo_times)
			{
				role_info.max_combo_times = role_info.combo_times;
			}
		}
		else
		{
			role_info.combo_times = 0;
		}

		role_info.last_mining_area_index = area_index;
	}
	else
	{
		role_info.combo_times = 0;
	}

	//挖中区域+1
	++role_info.hit_area_times_list[area_index];

	//检查奖励次数
	int reward_times = 1;
	if (reward_cfg->can_extra_reward)
	{
		reward_times += gather_cfg->extra_reward_times;
	}


	//给予
	for (int i = 0; i < reward_times; ++i)
	{
		if (CROSS_MINING_EVENT_TYPE_REWARD_MINE == reward_cfg->evnet_type)
		{
			if (reward_cfg->param_1 >= 0 && reward_cfg->param_1 < CROSS_MINING_MINE_TYPE_MAX)
			{
				role_info.mine_num_list[reward_cfg->param_1] += reward_cfg->param_2;

				const CrossMiningMineCfg *mine_cfg = CrossMiningConfig::Instance().GetMineCfg(reward_cfg->param_1);
				if (mine_cfg != nullptr)
				{
					this->AddScore(role, mine_cfg->reward_score);
				}
			}
		}
		else if (CROSS_MINING_EVENT_TYPE_REWARD_ITEM == reward_cfg->evnet_type)
		{
			const ItemBase* item_base = ITEMPOOL->GetItem(reward_cfg->param_1);
			if (item_base != nullptr && reward_cfg->param_2 > 0)
			{
				static ItemConfigData reward_item;
				reward_item.item_id = reward_cfg->param_1;
				reward_item.num = reward_cfg->param_2;
				reward_item.is_bind = reward_cfg->param_3 > 0 ? true : false;

				role->GetKnapsack()->PutOrMail(reward_item, PUT_REASON_CROSS_MINING_REWARD);
				this->AddRewardItem(uuid, &reward_item, 1);

				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_mining_reward_item_content,
						role->GetUID(), role->GetName(), role->GetCamp(), reward_item.item_id, reward_item.num);

					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
		else if (CROSS_MINING_EVENT_TYPE_MONSTER == reward_cfg->evnet_type)
		{
			this->CreateMonster(role, gather_id);
		}
		else if (CROSS_MINING_EVENT_TYPE_BESTEAL == reward_cfg->evnet_type)
		{
			this->BeStolen(role, reward_cfg->param_1);
		}
		else if (CROSS_MINING_EVENT_TYPE_ADD_CHANCE == reward_cfg->evnet_type)
		{
			role_info.add_mining_times += reward_cfg->param_1;

			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_mining_double_reward_content,
				role->GetUID(), role->GetName(), role->GetCamp(), reward_cfg->param_1);

			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	role->ForceGatherNow();

	Protocol::SCCrossMiningResultInfo cmri;

	cmri.result_type = reward_cfg->evnet_type;
	cmri.mining_area = area_index;
	cmri.param_1 = reward_cfg->param_1;
	cmri.param_2 = reward_cfg->param_2;
	cmri.param_3 = reward_cfg->param_3;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmri, sizeof(cmri));

	this->SendRoleInfo(role);
}

void SpecialCrossMining::OperaAutoMining(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	if (CROSS_ACTIVITY_MINING_STATUS_CLOSE == m_activity_status)
	{
		role->NoticeNum(noticenum::NT_CROSS_MINING_CLOSE);
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	if (!role_info.has_buy_auto_mining)
	{
		role_info.has_buy_auto_mining = true;
	}

	role_info.status = SPECIAL_CROSS_MINING_ROLE_STATUS_AUTO_MINING;
	role_info.start_mining_timestamp = m_now_second;

	this->SendRoleInfo(role);
}

void SpecialCrossMining::OperaCancelAutoMining(Role *role)
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	if (NULL == role)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	if (role_info.status != SPECIAL_CROSS_MINING_ROLE_STATUS_AUTO_MINING)
	{
		return;
	}

	role_info.status = SPECIAL_CROSS_MINING_ROLE_STATUS_MINING;
	//role->ResetRoleStatus();

	this->SendRoleInfo(role);
}

void SpecialCrossMining::AddScore(Role *role, int score)
{
	if (NULL == role || score <= 0)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	role_info.score += score;

	this->CheckFetchScoreReward(role);
	this->UpdateRankInfo(uuid);
}

void SpecialCrossMining::OperaExchange(Role *role, int seq)
{
	if (nullptr == role)
	{
		return;
	}

	const CrossMiningExchangeCfg *exchange_cfg = CrossMiningConfig::Instance().GetMiningExchangeCfg(seq);
	if (nullptr == exchange_cfg)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetUniqueUserID());
	RoleInfo &user_info = m_role_info_map[uuid];

	bool is_satify = true;
	for (int i = 0; i < CROSS_MINING_MINE_TYPE_MAX; ++i)
	{
		if (user_info.mine_num_list[i] < exchange_cfg->mine_type_num[i])
		{
			is_satify = false;
			break;
		}
	}

	if (!is_satify)
	{
		role->NoticeNum(errornum::EN_CROSS_MINING_MINE_NUM_NOT_ENGOUH);
		return;
	}

	for (int i = 0; i < CROSS_MINING_MINE_TYPE_MAX; ++i)
	{
		user_info.mine_num_list[i] -= exchange_cfg->mine_type_num[i];
	}

	this->AddScore(role, exchange_cfg->reward_score);
	role->GetKnapsack()->PutOrMail(exchange_cfg->reward_item, PUT_REASON_CROSS_MINING_EXCHANGE);
	this->AddRewardItem(uuid, &exchange_cfg->reward_item, 1);

	this->SendRoleInfo(role);
}

void SpecialCrossMining::StopGather(Role *role)
{
	if (nullptr == role)
	{
		return;
	}

	role->ResetRoleStatus();
}

void SpecialCrossMining::CheckFetchScoreReward(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	const CrossMiningScoreRewardCfg *score_reward_cfg = CrossMiningConfig::Instance().GetMiningScoreRewardCfg(role_info.cur_score_stage);
	if (nullptr == score_reward_cfg)
	{
		return;
	}

	if (role_info.score < score_reward_cfg->need_score)
	{
		return;
	}

	if ((role_info.score_reward_flag & (1 << score_reward_cfg->seq)) != 0)
	{
		return;
	}

	role_info.score_reward_flag |= (1 << score_reward_cfg->seq);
	++role_info.cur_score_stage;

	role->GetKnapsack()->PutListOrMail(score_reward_cfg->reward_item, PUT_REASON_MINE_SCORE_REWARD);
	role->AddExp(role->RecalcExp(score_reward_cfg->exp), __FUNCTION__);

	for (int i = 0; i < MAX_ATTACHMENT_ITEM_NUM; ++i)
	{
		if (score_reward_cfg->reward_item[i].item_id > 0)
		{
			this->AddRewardItem(uuid, &score_reward_cfg->reward_item[i], 1);
		}
	}
}

void SpecialCrossMining::OnUseSkill(Role *role, ObjID target_obj_id)
{
	Obj *target_obj = m_scene->GetObj(target_obj_id);
	if (nullptr == target_obj || Obj::OBJ_TYPE_ROLE != target_obj->GetObjType()) return;

	const CrossMiningOtherCfg &other_cfg = CrossMiningConfig::Instance().GetOtherCfg();
	if ((target_obj->GetPos() - role->GetPos()).IsLongerThan(other_cfg.skill_distance))
	{
		role->NoticeNum(errornum::EN_ROLE_FIGHT_DISTANCE_NOT_ENOUGH);
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &user_info = m_role_info_map[uuid];

	if (user_info.next_skill_perfrom_timestamp > EngineAdapter::Instance().Time())
	{
		return;
	}

	if (user_info.use_skill_times >= other_cfg.skill_limit_times)
	{
		role->NoticeNum(errornum::EN_CROSS_MINING_SKILL_TIMES_LIMIT);
		return;
	}

	user_info.next_skill_perfrom_timestamp = EngineAdapter::Instance().Time();
	++user_info.use_skill_times;

	Role *target_role = (Role *)target_obj;
	EffectSpecialState *effect_special_xuanyun = new EffectSpecialState(INVALID_OBJ_ID, 0, other_cfg.skill_duration_time * 1000, EBT_XUANYUN, 1);
	effect_special_xuanyun->SetSave(false);
	effect_special_xuanyun->SetClientEffectType(EffectBase::ECT_SKILL_CROSS_MINING_XUANYUN);
	target_role->AddEffect(effect_special_xuanyun);

	this->SendRoleInfo(role);
}

void SpecialCrossMining::OnBuyBuff(Role *role)
{
	if (nullptr == role)
	{
		return;
	}

	const CrossMiningOtherCfg &other_cfg = CrossMiningConfig::Instance().GetOtherCfg();

	if (!role->GetKnapsack()->GetMoney()->UseGold(other_cfg.buy_buff_cost, __FUNCTION__))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &user_info = m_role_info_map[uuid];
	if (user_info.buy_buff_times >= other_cfg.buy_buff_limit)
	{
		role->NoticeNum(errornum::EN_CROSS_MINING_BUY_BUFF_TIMES_LIMIT);
		return;
	}

	++user_info.buy_buff_times;

	EffectSpecialState *effect_special_xuanyun = new EffectSpecialState(INVALID_OBJ_ID, 0, other_cfg.buff_duration_time * 1000, EBT_MIANYI_XUANYUN, 1);
	effect_special_xuanyun->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_4);
	//effect_special_xuanyun->SetClientEffectType(EffectBase::ECT_BUFF_GATHER_NO_STOP);
	effect_special_xuanyun->SetSave(false);
	role->AddEffect(effect_special_xuanyun);

	EffectOtherBuff *effect_other = new EffectOtherBuff(INVALID_OBJ_ID, EffectBase::PRODUCT_ID_GATHER_NOT_STOP, other_cfg.buff_duration_time * 1000, 1);
	effect_other->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_4);
	//effect_other->SetClientEffectType(EffectBase::ECT_BUFF_GATHER_NO_STOP);
	effect_other->SetSave(false);
	role->AddEffect(effect_other);

	user_info.buff_end_time = static_cast<unsigned int>(EngineAdapter::Instance().Time() + other_cfg.buff_duration_time);

	this->SendRoleInfo(role);
}

void SpecialCrossMining::SendRoleInfo(Role *role)
{
	if (nullptr == role)
	{
		return;
	}
	
	long long uuid = UniqueUserIDToLongLong(role->GetUniqueUserID());

	RoleInfo &user_info = m_role_info_map[uuid];

	Protocol::SCCrossMiningRoleInfo cmri;

	cmri.uuid = uuid;
	role->GetName(cmri.name);
	cmri.status = user_info.status;
	cmri.combo_times = user_info.combo_times;
	cmri.max_combo_times = user_info.max_combo_times;
	cmri.used_mining_times = user_info.used_mining_times;
	cmri.add_mining_times = user_info.add_mining_times;
	cmri.score = user_info.score;
	cmri.start_mining_timestamp = user_info.start_mining_timestamp;
	cmri.enter_scene_timestamp = user_info.enter_scene_timestamp;
	cmri.buy_buff_times = user_info.buy_buff_times;
	cmri.buff_end_time = user_info.buff_end_time;
	cmri.use_skill_times = user_info.use_skill_times;
	cmri.next_skill_perfrom_timestamp = static_cast<unsigned int>(user_info.next_skill_perfrom_timestamp);
	UNSTD_STATIC_CHECK(sizeof(cmri.hit_area_times_list) == sizeof(user_info.hit_area_times_list));
	memcpy(cmri.hit_area_times_list, user_info.hit_area_times_list, sizeof(cmri.hit_area_times_list));
	UNSTD_STATIC_CHECK(sizeof(cmri.mine_num_list) == sizeof(user_info.mine_num_list));
	memcpy(cmri.mine_num_list, user_info.mine_num_list, sizeof(cmri.mine_num_list));

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmri, sizeof(cmri));
}

void SpecialCrossMining::SendRankInfo(Role *role)
{
	Protocol::SCCrossMiningRankInfo cmri;

	cmri.rank_item_count = 0;

	for (auto &it : m_rank_info)
	{
		if (0 == it.uuid || cmri.rank_item_count >= Protocol::SCCrossMiningRankInfo::RANK_ITEM_NUM_MAX)
		{
			break;
		}

		cmri.rank_item_list[cmri.rank_item_count].uuid = it.uuid;
		UNSTD_STATIC_CHECK(sizeof(cmri.rank_item_list[cmri.rank_item_count].name) == sizeof(it.name));
		memcpy(cmri.rank_item_list[cmri.rank_item_count].name, it.name, sizeof(it.name));
		cmri.rank_item_list[cmri.rank_item_count].score = it.score;

		++cmri.rank_item_count;
	}

	if (role != nullptr)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmri, sizeof(cmri));
	}
	else
	{
		m_scene->SendToRole((const char *)&cmri, sizeof(cmri));
	}
}

void SpecialCrossMining::SendGatherPosInfo(Role *role)
{
	Protocol::SCCrossMiningGatherPosInfo cmgpi;

	cmgpi.pos_count = 0;
	for (auto &it : m_gather_pos_map)
	{
		cmgpi.gather_pos_cfg[cmgpi.pos_count] = it.second;
		++cmgpi.pos_count;
		if (cmgpi.pos_count >= Protocol::SCCrossMiningGatherPosInfo::MAX_GATHER_POS_NUM)
		{
			break;
		}
	}

	if (role != nullptr)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmgpi, sizeof(cmgpi));
	}
	else
	{
		m_scene->SendToRole((const char*)&cmgpi, sizeof(cmgpi) - (Protocol::SCCrossMiningGatherPosInfo::MAX_GATHER_POS_NUM - cmgpi.pos_count) * sizeof(cmgpi.gather_pos_cfg[0]));

	}
}

void SpecialCrossMining::UpdateRankInfo(long long uuid)
{
	RoleInfo &role_info = m_role_info_map[uuid];

	const int end_index = CROSS_ACTIVITY_MINING_MAX_RANK_NUM - 1;

	if (role_info.score <= m_rank_info[end_index].score)
	{
		return;
	}

	bool is_new_role = true;
	for (int i = end_index; i >= 0; --i)
	{
		RankItemInfo &rank_tmp = m_rank_info[i];
		if (rank_tmp.uuid == role_info.uuid)
		{
			rank_tmp.score = role_info.score;
			is_new_role = false;
			break;
		}
	}

	if (is_new_role)
	{
		m_rank_info[end_index].uuid = role_info.uuid;
		m_rank_info[end_index].score = role_info.score;
		memcpy(m_rank_info[end_index].name, role_info.name, sizeof(m_rank_info[end_index].name));
	}

	for (int i = end_index; i > 0; --i)
	{
		if (m_rank_info[i].score > m_rank_info[i - 1].score)
		{
			RankItemInfo rank_tmp = m_rank_info[i - 1];
			m_rank_info[i - 1] = m_rank_info[i];
			m_rank_info[i] = rank_tmp;
		}
	}

	this->SendRankInfo();
}

void SpecialCrossMining::CreateMonster(Role *role, int gather_id)
{
	if (NULL == role)
	{
		return;
	}

	const CrossMiningGatherCfg *cfg = CrossMiningConfig::Instance().GetGatherCfg(gather_id);
	if (nullptr != cfg)
	{
		Posi pos = role->GetPos();
		pos.x += RandomNum(10) - 5;
		pos.y += RandomNum(10) - 5;

		Monster *monster = MONSTERPOOL->CreateMonster(cfg->monster_id, m_scene, pos);
		if (monster != nullptr)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_mining_create_monster_content,
				role->GetUID(), role->GetName(), (int)role->GetCamp(), cfg->monster_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}
}

void SpecialCrossMining::BeStolen(Role *role, int be_stolen_times)
{
	if (nullptr == role)
	{
		return;
	}

	long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	RoleInfo &role_info = m_role_info_map[uuid];

	Protocol::SCCrossMiningBeStealedInfo cmbsi;
	cmbsi.item_count = 0;

	for (int i = 0; i < be_stolen_times; ++i)
	{
		int be_robbed_mine_type = CrossMiningConfig::Instance().GetRandomStealMineType(role_info.mine_num_list);
		const CrossMiningMineCfg *mine_cfg = CrossMiningConfig::Instance().GetMineCfg(be_robbed_mine_type);
		if (nullptr == mine_cfg)
		{
			role->NoticeNum(errornum::EN_MINING_NOTHING_TO_BE_STEAL);
			break;
		}

		if (be_robbed_mine_type < 0 || be_robbed_mine_type >= CROSS_MINING_MINE_TYPE_MAX)
		{
			role->NoticeNum(errornum::EN_MINING_NOTHING_TO_BE_STEAL);
			break;
		}

		--role_info.mine_num_list[be_robbed_mine_type];
		if (role_info.score >= mine_cfg->reward_score)
		{
			this->AddScore(role, -mine_cfg->reward_score);
		}

		//协议
		bool is_new = true;
		for (int j = 0; j < cmbsi.item_count && j < CROSS_MINING_MINE_TYPE_MAX; ++j)
		{
			if (cmbsi.item_list[j].mineral_type == be_robbed_mine_type)
			{
				++cmbsi.item_list[j].num;
				is_new = false;
				break;
			}
		}

		if (is_new && cmbsi.item_count < CROSS_MINING_MINE_TYPE_MAX)
		{
			cmbsi.item_list[cmbsi.item_count].mineral_type = be_robbed_mine_type;
			cmbsi.item_list[cmbsi.item_count].num = 1;
			++cmbsi.item_count;
		}
	}

	int send_length = UNSTD_OFFSETOFF(Protocol::SCCrossMiningBeStealedInfo, item_list) + sizeof(cmbsi.item_list[0]) * cmbsi.item_count;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&cmbsi, send_length);

	for (int i = 0; i < cmbsi.item_count && i < CROSS_MINING_MINE_TYPE_MAX; ++i)
	{
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_mining_be_stolen_content,
			role->GetUID(), role->GetName(), role->GetCamp(), cmbsi.item_list[i].mineral_type, cmbsi.item_list[i].num);

		World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_ONLY_CHAT_WORLD);
	}
}


void SpecialCrossMining::FreshRoleAutoMiningInfo()
{
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	const CrossMiningOtherCfg &other_cfg = CrossMiningConfig::Instance().GetOtherCfg();

	for (int i = 0; i < (int)m_scene->RoleNum(); ++i)
	{
		Role *role = m_scene->GetRoleByIndex(i);
		if (NULL == role)
		{
			continue;
		}

		long long uuid = UniqueUserIDToLongLong(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
		RoleInfo &role_info = m_role_info_map[uuid];

		if (SPECIAL_CROSS_MINING_ROLE_STATUS_AUTO_MINING == role_info.status)
		{
			if (role_info.used_mining_times >= other_cfg.free_mining_times + role_info.add_mining_times)
			{
				role_info.status = SPECIAL_CROSS_MINING_ROLE_STATUS_MINING;
				
				this->SendRoleInfo(role);
			}
		}
	}
}

void SpecialCrossMining::RefreshGahter(int gather_id)
{
	CrossMiningGatherCfg *cfg = CrossMiningConfig::Instance().GetGatherCfg(gather_id);
	if (nullptr == cfg)
	{
		return;
	}

	//把之前的删除
	int gather_num = m_scene->GatherObjNum();
	for (int i = 0; i < gather_num; ++i)
	{
		GatherObj *gather_obj = m_scene->GetGatherObjByIndex(i);
		if (nullptr != gather_obj && gather_obj->GatherId() == gather_id)
		{
			m_scene->DeleteObj(gather_obj->GetId());
			m_gather_pos_map.erase(gather_obj->GetId());
		}
	}

	bool is_disappear = cfg->gather_disappear > 0;

	//重新随机坐标生成
	std::vector<Posi> &pos_vec = cfg->gather_pos_vec;
	std::random_shuffle(pos_vec.begin(), pos_vec.end());

	std::vector<Posi>::iterator it = pos_vec.begin();

	int refresh_gather_num = cfg->gather_num;
	for (int i = 0; i < refresh_gather_num; ++i)
	{
		if (pos_vec.end() == it)
		{
			break;
		}

		if (!m_scene->GetMap()->IsValidatePos(Obj::OBJ_TYPE_GATHER, it->x, it->y))
		{
			++it;
			continue;
		}

		GatherObj *gather_obj = new GatherObj();
		gather_obj->Init(nullptr, cfg->gather_id, cfg->gather_time * 1000, 0, is_disappear);
		gather_obj->SetPos(*it);
		gather_obj->SetSpecialGatherType(SPECIAL_GATHER_TYPE_CROSS_MINING);
		gather_obj->SetCanGatherMultUser(false);
		m_scene->AddObj(gather_obj);

		m_gather_pos_map[gather_obj->GetId()] = Protocol::SCCrossMiningGatherPosInfo::PosCfg(cfg->gather_id, *it);

		++it;
	}

	Protocol::SCCrossMiningRefreshNotiy cmrn;

	m_scene->SendToRole((const char *)&cmrn, sizeof(cmrn));

	this->SendGatherPosInfo();
}

void SpecialCrossMining::RewardOnActivityClose()
{
	crossgameprotocal::GameCrossMiningInfoSync gcmis;

	//发放已在排行榜的玩家
	std::set<long long> rank_set;
	for (int i = 0; i < CROSS_ACTIVITY_MINING_MAX_RANK_NUM; ++i)
	{
		if (m_rank_info[i].uuid <= 0)
		{
			continue;
		}

		rank_set.insert(m_rank_info[i].uuid);

		gcmis.unique_user_id = m_rank_info[i].uuid;
		gcmis.get_score = m_rank_info[i].score;
		gcmis.rank = i + 1;

		InternalComm::Instance().SendToCross((const char *)&gcmis, sizeof(gcmis));
	}

	//发放不在排行的玩家
	for (RoleInfoMapIt it = m_role_info_map.begin(); it != m_role_info_map.end(); ++it)
	{
		if (rank_set.find(it->second.uuid) == rank_set.end())
		{
			gcmis.unique_user_id = it->second.uuid;
			gcmis.get_score = it->second.score;
			gcmis.rank = -1;

			InternalComm::Instance().SendToCross((const char *)&gcmis, sizeof(gcmis));
		}
	}

	//static MailContentParam content_param; content_param.Reset();

	//积分奖励
	//{
	//	for (auto &it : m_role_info_map)
	//	{
	//		RoleInfo &user_info = it.second;

	//		content_param.Reset();
	//		SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_cross_mining_score_item_reward_content,
	//			CROSS_ACTIVITY_TYPE_MINING);

	//		bool is_put = false;

	//		for (int i = 0; i < CROSS_MINING_SCORE_REWARD_CFG_MAX_NUM; ++i)
	//		{
	//			const CrossMiningScoreRewardCfg *score_reward_cfg = CrossMiningConfig::Instance().GetMiningScoreRewardCfg(i);
	//			if (nullptr == score_reward_cfg)
	//			{
	//				break;
	//			}

	//			if (user_info.score < score_reward_cfg->need_score)
	//			{
	//				break;
	//			}

	//			if ((user_info.score_reward_flag & (1 << score_reward_cfg->seq)) != 0)
	//			{
	//				continue;
	//			}

	//			// 积分阶段奖励合并发送
	//			is_put = false;
	//			for (int j = 0; j < MAX_ATTACHMENT_ITEM_NUM; ++j)
	//			{
	//				if (content_param.item_list[j].item_id == score_reward_cfg->reward_item.item_id)
	//				{
	//					content_param.item_list[j].num += score_reward_cfg->reward_item.num;
	//					is_put = true;
	//				}

	//				if (!is_put && content_param.item_list[j].Invalid())
	//				{
	//					content_param.AddItem(score_reward_cfg->reward_item.item_id, score_reward_cfg->reward_item.num, score_reward_cfg->reward_item.is_bind);
	//					is_put = true;
	//				}

	//				if (is_put)
	//				{
	//					this->AddRewardItem(user_info.uuid, &score_reward_cfg->reward_item, 1);
	//					break;
	//				}
	//			}

	//			if (!is_put)
	//			{
	//				MailRoute::MailToCrossUser(LongLongToUniqueUserID(user_info.uuid), SYSTEM_MAIL_REASON_INVALID, content_param);
	//				content_param.Reset();

	//				SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_cross_mining_score_item_reward_content,
	//					CROSS_ACTIVITY_TYPE_MINING);

	//				content_param.AddItem(score_reward_cfg->reward_item.item_id, score_reward_cfg->reward_item.num, score_reward_cfg->reward_item.is_bind);
	//				this->AddRewardItem(user_info.uuid, &score_reward_cfg->reward_item, 1);
	//			}

	//			user_info.score_reward_flag |= (1 << score_reward_cfg->seq);
	//		}

	//		if (content_param.item_count > 0)
	//		{
	//			MailRoute::MailToCrossUser(LongLongToUniqueUserID(user_info.uuid), SYSTEM_MAIL_REASON_INVALID, content_param);
	//		}

	//		Role *temp_role = m_scene->GetRoleByUUID(LongLongToUniqueUserID(user_info.uuid));
	//		if (temp_role != nullptr)
	//		{
	//			Protocol::SCCommonFbGetRewardInfo cmd;

	//			cmd.fb_type = Protocol::COMMON_FB_GET_REWARD_TYPE_CROSS_MINING;
	//			cmd.param_1 = user_info.score;
	//			cmd.param_2 = 0;

	//			cmd.item_count = 0;
	//			for (auto &item : user_info.get_reward_item_vec)
	//			{
	//				cmd.item_list[cmd.item_count].item_id = item.item_id;
	//				cmd.item_list[cmd.item_count].num = item.num;
	//				cmd.item_list[cmd.item_count].is_bind = item.is_bind;
	//				++cmd.item_count;
	//				if (cmd.item_count >= Protocol::SCCommonFbGetRewardInfo::MAX_ITEM_COUNT)
	//				{
	//					break;
	//				}
	//			}

	//			for (int i = 0; i < CROSS_MINING_TOP_RANK_COUNT_MAX && cmd.item_count < Protocol::SCCommonFbGetRewardInfo::MAX_ITEM_COUNT; ++i)
	//			{
	//				if (user_info.uuid == m_rank_info[i].uuid)
	//				{
	//					cmd.item_list[cmd.item_count].item_id = CrossMiningConfig::Instance().GetOtherCfg().rank_title_item_id;
	//					cmd.item_list[cmd.item_count].num = 1;
	//					cmd.item_list[cmd.item_count].is_bind = 1;
	//					++cmd.item_count;
	//					break;
	//				}
	//			}

	//			int send_len = UNSTD_OFFSETOFF(Protocol::SCCommonFbGetRewardInfo, item_list) + sizeof(cmd.item_list[0]) * cmd.item_count;
	//			EngineAdapter::Instance().NetSend(temp_role->GetNetId(), (const char *)&cmd, send_len);
	//		}
	//	}
	//}
}

void SpecialCrossMining::AddRewardItem(long long uuid, const ItemConfigData *reward_item_list, int put_count)
{
	RoleInfo &role_info = m_role_info_map[uuid];

	bool is_put = false;
	for (int i = 0; i < put_count && i < 100; ++i)
	{
		is_put = false;

		for (auto &item_it : role_info.get_reward_item_vec)
		{
			if (item_it.item_id == reward_item_list[i].item_id)
			{
				is_put = true;
				item_it.num += reward_item_list[i].num;
				break;
			}
		}

		if (!is_put)
		{
			role_info.get_reward_item_vec.push_back(reward_item_list[i]);
		}
	}
	
}


