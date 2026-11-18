#include "specialcrossshuijing.hpp"
#include "obj/character/role.h"
#include "obj/otherobj/gatherobj.h"
#include "protocal/msgactivity.hpp"
#include "protocal/msgfight.h"
#include "engineadapter.h"
#include "servercommon/errornum.h"
#include "config/logicconfigmanager.hpp"
#include "globalconfig/otherconfig.h"
#include "scene/scenemanager.h"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "internalcomm.h"
#include "gamelog.h"
#include "item/knapsack.h"
#include "other/shop/roleshop.hpp"
#include "other/cross/rolecross.h"
#include "servercommon/serverconfig/crossshuijingconfig.hpp"
#include "gameworld/monster/drop/droppool.hpp"
#include "gameworld/global/worldstatus/worldstatus.hpp"
#include "gameworld/scene/generater/gathergenerater.h"
#include "servercommon/string/crossstr.h"
#include "servercommon/userprotocal/msgsystem.h"
#include "gameworld/effect/skilleffect/effectspecialstate.hpp"
#include "gameworld/scene/activityshadow/activityshadow.hpp"
#include "gameworld/world.h"
#include <algorithm>

SpecialCrossShuiJing::SpecialCrossShuiJing(Scene *scene) : SpecialLogic(scene), m_big_shuijing_num(0)
{
}

SpecialCrossShuiJing::~SpecialCrossShuiJing()
{

}

void SpecialCrossShuiJing::Update(unsigned long interval, time_t now_second)
{
	SpecialLogic::Update(interval, now_second);

	std::set<unsigned int>::iterator iter = m_big_shuijing_next_flush_timestamp_list.begin();
	for (; m_big_shuijing_next_flush_timestamp_list.end() != iter;)
	{
		int refresh_notice_time = CrossShuiJingConfig::Instance().GetOtherCfg().before_refresh_notice_time;
		if (0 < refresh_notice_time && now_second >= *iter - refresh_notice_time)
		{
			int str_len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_shuijing_before_refresh_notice,
				refresh_notice_time);
			if (str_len > 0)
			{
				this->NotifySystemMsg(gamestring::GAMESTRING_BUF, str_len, SYS_MSG_ACTIVE_NOTICE);
			}

			iter = m_big_shuijing_next_flush_timestamp_list.erase(iter);
		}
		else
		{
			++iter;
		}
	}
}

void SpecialCrossShuiJing::OnAddObj(Obj *obj)
{
	if (NULL == obj) return;

	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	if (Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		Role *add_role = (Role *)obj;
		UniqueUserID uuid = add_role->GetRoleCross()->GetCrossOriginalUniqueUserID();

		CrossShuijingPlayerInfo *player_info = this->GetPlayerInfo(uuid);
		if (NULL == player_info) // 新来的玩家
		{
			player_info = &m_user_info_cache[uuid];
			player_info->uuid = uuid;
			F_STRNCPY(player_info->name, add_role->GetName(), sizeof(player_info->name));
			player_info->cur_limit_gather_times = CrossShuiJingConfig::Instance().GetOtherCfg().gather_max_times;

			gamelog::g_log_cross.printf(LL_INFO, "SpecialCrossShuiJing First Join user[%d,%s] uuid[%lld] plat_name[%s]",
				add_role->GetUID(), add_role->GetName(), UniqueUserIDToLongLong(uuid), add_role->GetPlatName());
		}
		
		//this->SendPlayerInfoToPlayer(add_role);
	}
	else if (Obj::OBJ_TYPE_GATHER == obj->GetObjType())
	{
		GatherObj *gather = (GatherObj *)obj;
		if (CrossShuiJingConfig::Instance().IsBigShuiJing(gather->GatherId()))
		{
			++m_big_shuijing_num;
		}

		const Posi &gather_pos = gather->GetPos();
		long long gather_key = ConvertParamInt(gather_pos.x, gather_pos.y);

		ShuijingInfo &shuijing_state = m_shuijing_info_map[gather_key];
		shuijing_state.pos_x = gather_pos.x;
		shuijing_state.pos_y = gather_pos.y;
		shuijing_state.is_exist = 1;
		shuijing_state.gather_id = gather->GatherId();

		this->SendGatherInfo();
	}
}

void SpecialCrossShuiJing::OnRoleEnterScene(Role *role)
{
	if (nullptr == role) return;

	{
		unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		int duration_ms = (role->GetRoleCross()->GetCrossShuijingGatherBuffTimestamp() - now_sec) * 1000;

		if (duration_ms > 0)
		{
			EffectSpecialState *gather_buff = new EffectSpecialState(INVALID_OBJ_ID, EffectBase::PRODUCT_ID_GATHER_NOT_STOP, duration_ms, EBT_GATHER_NOT_STOP, 1);
			gather_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_4);
			gather_buff->SetClientEffectType(EffectBase::ECT_BUFF_GATHER_NO_STOP);
			gather_buff->SetSave(false);
			role->AddEffect(gather_buff);
		}
	}


	role->GetRoleCross()->SendCrossShuijingInfo();
	this->SendGatherInfo(role);
}

void SpecialCrossShuiJing::OnRemoveObj(Obj *obj)
{
	if (nullptr != obj && Obj::OBJ_TYPE_GATHER == obj->GetObjType())
	{
		GatherObj *gather = (GatherObj *)obj;
		if (CrossShuiJingConfig::Instance().IsBigShuiJing(gather->GatherId()) && m_big_shuijing_num > 0)
		{
			--m_big_shuijing_num;

			GatherGenerater *gather_generater = gather->GetGatherGenerater();
			if (NULL != gather_generater)
			{
				if (!ActivityShadow::Instance().IsCrossActivityOpen(CROSS_ACTIVITY_TYPE_SHUIJING))
				{
					gather_generater->SetPause(true);
				}
				else
				{
					int next_flush_time = gather_generater->GetGatherNextFlushTime();
					if (next_flush_time > 0)
					{
						m_big_shuijing_next_flush_timestamp_list.insert(next_flush_time);
					}
				}
			}
		}

		const Posi &gather_pos = gather->GetPos();
		long long gather_key = ConvertParamInt(gather_pos.x, gather_pos.y);

		std::map<long long, ShuijingInfo>::iterator it = m_shuijing_info_map.find(gather_key);
		if (it != m_shuijing_info_map.end())
		{
			it->second.is_exist = 0;
			this->SendGatherInfo();
		}
	}
}

bool SpecialCrossShuiJing::SpecialCanGather(Role *role, GatherObj *gather)
{
	if (NULL == role || NULL == gather)
	{
		return false;
	}

	if (CrossShuiJingConfig::Instance().IsBigShuiJing(gather->GatherId()))
	{
		return true;
	}

	int cur_gather_times = role->GetRoleCross()->GetCrossShuijingGatherTimes();
	int remain_gather_times = role->GetRoleCross()->GetCrossShuijingRemainGatherTimes();

	const CrossShuiJingOtherCfg &other_cfg = CrossShuiJingConfig::Instance().GetOtherCfg();

	if (cur_gather_times >= remain_gather_times + other_cfg.gather_max_times)
	{
		role->NoticeNum(errornum::EN_CROSS_SHUIJING_GATHER_TIMES_LIMIT);
		return false;
	}

	return true;
}

void SpecialCrossShuiJing::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	const int opengame_day = WorldStatus::Instance().GetHiddenServerOpenGameDay();

	const CrossShuijingGatherDropCfg::GatherCfg *gather_cfg = CrossShuiJingConfig::Instance().GetGatherCfg(opengame_day, gather_id);
	if (NULL == gather_cfg) return;

	if (!CrossShuiJingConfig::Instance().IsBigShuiJing(gather_id))
	{
		role->GetRoleCross()->AddCrossShuijingGatherTimes(1);
	}

	int drop_index = 0;
	for (int i = 0; i < gather_cfg->drop_id_count && i < CROSS_SHUIJING_GATHER_DROP_COUNT_MAX; ++i)
	{
		DROPPOOL->DropHelper(gather_cfg->drop_id_list[i], m_scene, pos, role->GetUserId(), role->GetProf(), 0, false, false, &drop_index);
	}

	this->AutoPickFallingItem(role);

	if (gather_cfg->is_broadcast > 0)
	{
		int send_len = 0;
		Protocol::SCSystemMsg sm;

		int content_len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_cross_shuijing_gather_notice_content,
			role->GetUID(), role->GetName(), role->GetCamp(), gather_cfg->gather_id);

		if (World::GetInstWorld()->GetSceneManager()->CreateSystemMsg(&sm, &send_len, gamestring::GAMESTRING_BUF, content_len, SYS_MSG_CENTER_PERSONAL_NOTICE))
		{
			m_scene->SendToRole((const char *)&sm, send_len);
		}
	}
}

//bool SpecialCrossShuiJing::SpecialRelive(Role *role, int realive_type)
//{
//	if (NULL == role)
//	{
//		return true;
//	}
//
//	CrossShuijingPlayerInfo *p_info = this->GetPlayerInfo(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
//	if (NULL == p_info)
//	{
//		return true;
//	}
//
//	if (Protocol::CSRoleReAliveReq::REALIVE_TYPE_BACK_HOME == realive_type)
//	{
//		// 免费复活，有倒计时限制
//		const CrossShuiJingOtherCfg &other_cfg = CrossShuiJingConfig::Instance().GetOtherCfg();
//		if (role->GetDeadTime() < other_cfg.relive_time * 1000 - 1000)
//		{
//			return true;
//		}
//
//		role->ReAlive(100, 100, other_cfg.realive_pos);
//	}
//	else
//	{
//		// 消耗次数复活
//		if (role->GetRoleCross()->GetCrossBossReliveTimes() > 0)
//		{
//			if (!role->ReAlive(100, 100))
//			{
//				return true;
//			}
//
//			role->GetRoleCross()->AddCrossBossReliveTimes(-1, "CrossShuiJing", false);
//			//this->SendPlayerInfoToPlayer(role);
//		}
//		else
//		{
//			UniqueUserID uuid = role->GetRoleCross()->GetCrossOriginalUniqueUserID();
//			CrossShuijingPlayerInfo *p_info = this->GetPlayerInfo(uuid);
//			if (NULL == p_info) return true;
//
//			int relive_need_gold = LOGIC_CONFIG->GetOtherCfg().GetOtherCfg().cross_relive_gold;
//			if (!role->GetKnapsack()->GetMoney()->UseAllGold(relive_need_gold, "SpecialCrossShuiJing::SpecialRelive"))
//			{
//				role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
//				return true;
//			}
//
//			role->ReAlive(100, 100);
//		}
//	}
//
//	return true;
//}

void SpecialCrossShuiJing::OnRoleLeaveScene(Role *role, bool is_logout)
{
	if (NULL == role) return;

	if (!CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	role->BackToOriginalServer();
}
	
bool SpecialCrossShuiJing::SpecialIsEnemy(Role *role, Obj *obj)
{
	if (NULL == role || NULL == obj)
	{
		return false;
	}

	if (role->GetId() == obj->GetId())
	{
		return false;
	}

	return true;
}

bool SpecialCrossShuiJing::SpecialStopGahterOnAttack(Role *role)
{
	if (nullptr == role)
	{
		return true;
	}

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	if (role->GetRoleCross()->GetCrossShuijingGatherBuffTimestamp() > now_sec)
	{
		return false;
	}
	
	return true;
}

void SpecialCrossShuiJing::OnActivityOpen()
{
	SceneMonsterLogic::GatherGeneraterList &generater_list = m_scene->GetMonsterLogic()->GetGatherGeneraterList();
	for (SceneMonsterLogic::GatherGeneraterList::iterator it = generater_list.begin(); it != generater_list.end(); it++)
	{
		if (CrossShuiJingConfig::Instance().IsBigShuiJing((*it)->GetGatherId()))
		{
			(*it)->SetPause(false);
			(*it)->RefreshNow();
		}
	}
}

void SpecialCrossShuiJing::OnActivityClose()
{
	this->PauseRefreshBigShuiJing();
	this->DelayKickOutAllRole();
	m_user_info_cache.clear();
	m_big_shuijing_next_flush_timestamp_list.clear();
}

void SpecialCrossShuiJing::OnBuyGatherBuff(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	if (!role->GetKnapsack()->GetMoney()->UseGold(CrossShuiJingConfig::Instance().GetOtherCfg().gather_buff_gold, "CrossShuiJingBuyBuff"))
	{
		role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int buff_time = CrossShuiJingConfig::Instance().GetOtherCfg().gather_buff_time;

	role->GetRoleCross()->AddCrossShuijingGatherBuffTime(buff_time);

	{
		unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
		int duration_ms = (role->GetRoleCross()->GetCrossShuijingGatherBuffTimestamp() - now_sec) * 1000;

		if (duration_ms > 0)
		{
			EffectSpecialState *gather_buff = new EffectSpecialState(INVALID_OBJ_ID, EffectBase::PRODUCT_ID_GATHER_NOT_STOP, duration_ms, EBT_GATHER_NOT_STOP, 1);
			gather_buff->SetMergeRule(EffectBase::MERGE_RULE_NOMERGE_4);
			gather_buff->SetClientEffectType(EffectBase::ECT_BUFF_GATHER_NO_STOP);
			gather_buff->SetSave(false);
			role->AddEffect(gather_buff);
		}
	}

	//this->SendPlayerInfoToPlayer(role);
}

Role *SpecialCrossShuiJing::GetRole(ObjID obj_id)
{
	Obj *obj = m_scene->GetObj(obj_id);
	if (NULL != obj && Obj::OBJ_TYPE_ROLE == obj->GetObjType())
	{
		return  (Role *)obj;
	}

	return NULL;
}

CrossShuijingPlayerInfo *SpecialCrossShuiJing::GetPlayerInfo(UniqueUserID uuid)
{
	UserInfoMap::iterator it = m_user_info_cache.find(uuid);
	if (it != m_user_info_cache.end())
	{
		return &it->second;
	}

	return NULL;
}

void SpecialCrossShuiJing::SendPlayerInfoToPlayer(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	CrossShuijingPlayerInfo *player_info = this->GetPlayerInfo(role->GetRoleCross()->GetCrossOriginalUniqueUserID());
	if (NULL != player_info)
	{
		static Protocol::SCCrossShuijingPlayerInfo spi;
		spi.total_bind_gold = player_info->total_bind_gold;
		spi.total_mojing = player_info->total_mojing;
		spi.total_cross_honor = player_info->total_cross_honor;
		spi.total_relive_times = role->GetRoleCross()->GetCrossBossReliveTimes();
		spi.cur_limit_gather_times = player_info->cur_limit_gather_times;
		spi.gather_buff_time = player_info->gather_buff_time;
		spi.big_shuijing_num = m_big_shuijing_num;
		EngineAdapter::Instance().NetSend(role->GetNetId(), (char*)&spi, sizeof(spi));
	}
}

void SpecialCrossShuiJing::PauseRefreshBigShuiJing()
{
	SceneMonsterLogic::GatherGeneraterList &generater_list = m_scene->GetMonsterLogic()->GetGatherGeneraterList();
	for (SceneMonsterLogic::GatherGeneraterList::iterator it = generater_list.begin(); it != generater_list.end(); it++)
	{
		if (CrossShuiJingConfig::Instance().IsBigShuiJing((*it)->GetGatherId()))
		{
			(*it)->SetPause(true);
		}
	}
}

void SpecialCrossShuiJing::NotifySystemMsg(char *str_buff, int str_len, int notice_type)
{
	if (NULL != str_buff && str_len > 0)
	{
		int sendlen = 0;
		static Protocol::SCSystemMsg sm;

		if (SceneManager::CreateSystemMsg(&sm, &sendlen, str_buff, str_len, notice_type))
		{
			m_scene->SendToRole((const char*)&sm, sendlen);
		}
	}
}

void SpecialCrossShuiJing::SendGatherInfo(Role* role)
{
	static Protocol::SCCrossShuijingGatherInfo sjgi;

	sjgi.big_shuijing_num = m_big_shuijing_num;
	if (m_big_shuijing_num <= 0 && !m_big_shuijing_next_flush_timestamp_list.empty())
	{
		sjgi.next_big_shuijing_refresh_timestamp = *m_big_shuijing_next_flush_timestamp_list.begin();
	}
	else
	{
		sjgi.next_big_shuijing_refresh_timestamp = 0;
	}

	sjgi.shuijing_count = 0;
	for (auto &it : m_shuijing_info_map)
	{
		if (it.second.is_exist && sjgi.shuijing_count < Protocol::SCCrossShuijingGatherInfo::SHUIJING_LIST_MAX_NUM)
		{
			sjgi.shuijing_list[sjgi.shuijing_count].gather_id = it.second.gather_id;
			sjgi.shuijing_list[sjgi.shuijing_count].pos_x = it.second.pos_x;
			sjgi.shuijing_list[sjgi.shuijing_count].pos_y = it.second.pos_y;
			++sjgi.shuijing_count;
		}
	}

	if (role != nullptr)
	{
		SEND_TO_ROLE(role, sjgi);
	}
	else
	{
		m_scene->SendToRole((const char*)&sjgi, sizeof(sjgi));
	}
}