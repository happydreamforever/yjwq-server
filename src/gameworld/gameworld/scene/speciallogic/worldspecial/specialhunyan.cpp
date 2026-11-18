#include <algorithm>
#include "specialhunyan.hpp"
#include "obj/character/role.h"
#include "obj/otherobj/gatherobj.h"
#include "engineadapter.h"
#include "scene/scene.h"
#include "scene/scenemanager.h"
#include "config/marryconfig.hpp"
#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "servercommon/string/gameworldstr.h"
#include "servercommon/userprotocal/msgsystem.h"
#include "other/route/mailroute.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "config/logicconfigmanager.hpp"
#include "other/qingyuan/qingyuanconfig.hpp"
#include "world.h"
#include "global/guild/guild.hpp"
#include "global/guild/guildmanager.hpp"
#include "gameworld/protocal/msgscguild.hpp"
#include "item/knapsack.h"
#include "friend/friendmanager.h"
#include "servercommon/struct/friendparam.h"
#include "other/qingyuan/qingyuan.hpp"
#include "other/daycounter/daycounter.hpp"
#include "global/worldstatus2/worldstatus2.hpp"
#include "global/usercache/usercache.hpp"
#include "global/activity/activitymanager.hpp"
#include "global/activity/impl/activitywedding.hpp"
#include "servercommon/commondata.hpp"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/globalrole/qingyuanglobal/qingyuanglobal.hpp"

SpecialHunyan::SpecialHunyan(Scene *scene)
	: SpecialLogic(scene), m_state(HUNYAN_STATE_TYPE_INVALID), m_yanhui_type(0), m_is_first_role_enter(0), m_is_first_gold_yanhui(0),
		m_next_state_time(0), m_paohuoqiu_timestmp(0), m_paohuoqiu_times(0), m_cur_wedding_seq(0),m_is_bai_tang(0), m_baitang_end_time(0)
{
	memset(m_mem_name, 0, sizeof(m_mem_name));
	memset(m_women_name, 0, sizeof(m_women_name));
}

SpecialHunyan::~SpecialHunyan()
{
}

void SpecialHunyan::Update(unsigned long interval, time_t now_second)
{
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();

	if (HUNYAN_STATE_TYPE_INVALID == m_state)
	{
		m_state = HUNYAN_STATE_TYPE_START;
		m_next_state_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + hunyan_cfg.start_s;
		this->OnHunyanStart();
	}
	else if (HUNYAN_STATE_TYPE_START == m_state && now_second >= m_next_state_time)
	{
		m_state = HUNYAN_STATE_TYPE_STOP;
		this->OnHunyanStop();
	}

	//// 2分钟一次花球
	//if (HUNYAN_STATE_TYPE_START == m_state)
	//{
	//	CheckPaoHuaQiu();
	//}

	// 拜堂
	if (HUNYAN_STATE_TYPE_START == m_state && m_is_bai_tang == 1)
	{
		if (now_second >= m_baitang_end_time)
		{
			m_is_bai_tang = 2;
			for (int i = 0; i < (int)m_scene->RoleNum(); i++)
			{
				Role *role = m_scene->GetRoleByIndex(i);
				if (NULL != role)
				{
					this->SendWeddingRoleInfo(role);
				}
			}
		}
	}
}

void SpecialHunyan::CheckPaoHuaQiu()
{
	//if (m_paohuoqiu_timestmp == 0)
	//{
	//	m_paohuoqiu_timestmp = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	//	return;
	//}
	//const QingyuanHunyanActiviryConfig *hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
	//if (NULL != hunyan_act_cfg && (EngineAdapter::Instance().Time() > m_paohuoqiu_timestmp + hunyan_act_cfg->paohuaqiu_cd_s))
	//{
	//	this->PaoHuaQiuHelper();
	//}
	return;
}

void SpecialHunyan::OnRoleEnterScene(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	this->SendCurWeddingAllInfo(role);

	std::set<int>::iterator it = m_enter_role_set.find(role->GetUID());
	if(it == m_enter_role_set.end())
	{
		role->GetQingyuan()->AddTodayHunyanJoinTimes();
	}

	m_enter_role_set.insert(role->GetUID());
	
	if (!m_is_first_role_enter)
	{
		FBManager::Instance().SaveHunYanInviteInfo(role, m_scene->GetSceneKey());
		//m_is_first_gold_yanhui = (char)role->GetQingyuan()->GetOpenHunyanFB();
		//m_yanhui_type = role->GetQingyuan()->GetYanhuiFBType();
	}

	if (m_is_first_gold_yanhui)
	{
// 		if (0 == m_marryuser_list[0].marry_uid || 0 == m_marryuser_list[1].marry_uid)
// 		{
// 			UNSTD_STATIC_CHECK(2 == sizeof(m_marryuser_list) / sizeof(m_marryuser_list[0]));
// 
// 			int slot_index = -1;
// 
// 			bool is_find = false;
// 			for (int i = 0; i < Protocol::HUNYAN_MARRY_USER_COUNT; ++ i)
// 			{
// 				if (0 == m_marryuser_list[i].marry_uid)
// 				{
// 					slot_index = i;
// 				}
// 
// 				if (m_marryuser_list[i].marry_uid == role->GetUID())
// 				{
// 					is_find = true;
// 					break;
// 				}
// 			}
// 
// 			if (!is_find && slot_index >= 0 && slot_index < Protocol::HUNYAN_MARRY_USER_COUNT)
// 			{
// 				m_marryuser_list[slot_index].marry_uid = role->GetUID();
// 				role->GetName(m_marryuser_list[slot_index].marry_name);
// 				m_marryuser_list[slot_index].prof = role->GetProf();
// 				m_marryuser_list[slot_index].sex = role->GetSex();
// 				m_marryuser_list[slot_index].camp = role->GetCamp();
// 				m_marryuser_list[slot_index].hongbao_count = 0;
// 				m_marryuser_list[slot_index].avator_timestamp = role->GetAvatarTimeStamp();
// 
// 				Protocol::SCSpecialParamChange spc;
// 				spc.obj_id = role->GetId();
// 				spc.reserve_sh = 0;
// 				spc.param = 1;
// 				role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(role->GetObserHandle(), (void*)&spc, sizeof(spc));
// 			}
// 
// 			if (0 != m_marryuser_list[0].marry_uid && 0 != m_marryuser_list[1].marry_uid)
// 			{
// 				this->SendHunyanInfo(NULL, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE);
// 			}
// 		}
// 
// 		if (0 != m_marryuser_list[0].marry_uid && 0 != m_marryuser_list[1].marry_uid)
// 		{
// 			this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_ENTER_HUNYAN);
// 		}
// 
// 		if (!this->IsMarryUser(role->GetUID(), NULL))
// 		{
// 			this->SendRoleYanhuaInfo(role);
// 		}
	}
	else
	{
		if (0 == m_marryuser_list[0].marry_uid)
		{
			UNSTD_STATIC_CHECK(2 == sizeof(m_marryuser_list) / sizeof(m_marryuser_list[0]));
			m_marryuser_list[0].marry_uid = role->GetUID();
			role->GetName(m_marryuser_list[0].marry_name);
			m_marryuser_list[0].prof = role->GetProf();
			m_marryuser_list[0].sex = role->GetSex();
			m_marryuser_list[0].camp = role->GetCamp();
			m_marryuser_list[0].hongbao_count = 0;
			m_marryuser_list[0].avator_timestamp = role->GetAvatarTimeStamp();

			Role *role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_marryuser_list[0].marry_uid));
			if(NULL != role)
			{
				if(FEMALE == m_marryuser_list[0].sex)
				{
					F_STRNCPY(m_women_name, m_marryuser_list[0].marry_name, sizeof(m_women_name));
					role->GetLoverName(m_mem_name);
				}
				else if(MALE == m_marryuser_list[0].sex)
				{
					F_STRNCPY(m_mem_name, m_marryuser_list[0].marry_name, sizeof(m_mem_name));
					role->GetLoverName(m_women_name);
				}

				role->GetLoverName(m_marryuser_list[1].marry_name);
				m_marryuser_list[1].marry_uid = role->GetLoverUid();

				Protocol::SCSpecialParamChange spc;
				spc.obj_id = role->GetId();
				spc.reserve_sh = 0;
				spc.param = 1;
				role->GetScene()->GetZoneMatrix()->NotifyAreaMsg(role->GetObserHandle(), (void*)&spc, sizeof(spc));
			}
		}
	}

	this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_ENTER_HUNYAN);
	this->SendRoleYanhuaInfo(role);
	this->SendPaoHuaQiuTs(role);

	if (!m_is_first_role_enter)
	{
		FBManager::Instance().SendHunYanFbInviteInfoToWorld(HUNYAN_INVITE_LIST_INFO_ADD, this->GetSceneKey());
		m_is_first_role_enter = true;
	}

	HunYanUserInfo &user_info = m_user_info_map[role->GetUID()];

	if (user_info.question_count <= 0)
	{
		static short question_id_list[HUNYAN_QUESTION_COUNT_PER_PERSON_MAX];
		static int npc_seq_list[HUNYAN_QUESTION_COUNT_PER_PERSON_MAX];
		int question_num = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg().question_num;
		if (question_num > HUNYAN_QUESTION_COUNT_PER_PERSON_MAX)
		{
			question_num = HUNYAN_QUESTION_COUNT_PER_PERSON_MAX;
		}

		int get_npc_count = LOGIC_CONFIG->GetQingyuanCfg().GetQuestionNpcPosSeq(npc_seq_list, question_num);
		int get_question_count = LOGIC_CONFIG->GetQingyuanCfg().GetQuestionIdList(question_id_list, question_num);

		for (int i = 0; i < get_npc_count && i < get_question_count&& i < HUNYAN_QUESTION_COUNT_PER_PERSON_MAX; ++i)
		{
			user_info.question_list[i].npc_pos_seq = npc_seq_list[i];
			user_info.question_list[i].question_id = question_id_list[i];
		}
		user_info.question_count = (std::min)(get_npc_count, get_question_count);
	}

	this->SendQuestionUserInfo(role);
	this->SendQuestionRankInfo(role);
}

void SpecialHunyan::OnRoleLeaveScene(Role *role, bool is_logout)
{
	if (NULL == role)
	{
		return;
	}

	//this->SendHunyanInfo(NULL, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE, role);
	this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_LEAVE);
// 	for (int i = 0; i < Protocol::HUNYAN_MARRY_USER_COUNT; ++i)
// 	{
// 		Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_marryuser_list[i].marry_uid));
// 		if (NULL != lover_role)
// 		{
// 			this->SendHunyanInfo(lover_role, Protocol::HUNYAN_NOTIFY_REASON_GIVE_HONGBAO);
// 		}
// 	}
}

int SpecialHunyan::GetGatherByUid(int uid)
{
	std::map<int, int>::iterator it = m_gathar_num_map.find(uid);
	if (it != m_gathar_num_map.end())
	{
		const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
		if (YANHUI_TYPE_BIND_DIAMONDS == m_yanhui_type)
		{
			if (it->second > hunyan_cfg.bind_diamonds_hy_gather_max)
			{
				return 0; 
			}
		}
		else
		{
			if (it->second > hunyan_cfg.diamonds_hy_gather_max)
			{
				return 0; 
			}
		}

		return it->second;
	}
	return 0;
}

void SpecialHunyan::OnGather(Role *role, int gather_id, ObjID obj_id, const Posi &pos)
{
	if (NULL == role)
	{
		return;
	}

	if (HUNYAN_STATE_TYPE_START != m_state)
	{
		role->NoticeNum(errornum::EN_HUNYAN_NOT_START);
		return;
	}

	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	const QingyuanHunyanActiviryConfig * hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
	if (NULL == hunyan_act_cfg && gather_id != hunyan_cfg.gathar_id 
		&& gather_id != hunyan_act_cfg->paohuaqui_gather_id && gather_id != hunyan_cfg.hongbao_gather_id)
	{
		return;
	}

	if (gather_id == hunyan_cfg.gathar_id)	//酒席食物
	{
		m_role_gather_record[role->GetUID()].insert(obj_id);

//		bool bind_gold_succ = rand() % 100 <= hunyan_act_cfg->food_get_diamonds_per;
//		bool other_stuff_succ = rand() % 100 <= hunyan_act_cfg->food_other_reward_item_per;

		int need_space_num = 1;
// 		if (other_stuff_succ)
// 		{
// 			need_space_num += 1;
// 		}

		if (!role->GetKnapsack()->CheckEmptyGridNoLessThan(need_space_num))
		{
			role->NoticeNum(errornum::EN_HAS_NO_SPACING);
			return;
		}

		std::map<int, int>::iterator it = m_gathar_num_map.find(role->GetUID());
		if (it != m_gathar_num_map.end())
		{
			if (YANHUI_TYPE_BIND_DIAMONDS == m_yanhui_type)
			{
				if (it->second >= hunyan_cfg.bind_diamonds_hy_gather_max)
				{
					role->NoticeNum(errornum::EN_HUNYAN_GATHAR_FOOD_TOO_MUCH);
					return; 
				}
			}
			else
			{
				if (it->second >= hunyan_cfg.diamonds_hy_gather_max)
				{
					role->NoticeNum(errornum::EN_HUNYAN_GATHAR_FOOD_TOO_MUCH);
					return; 
				}
			}

			++ it->second;
			FBManager::Instance().SendHunYanFbInviteInfoToRole(role);
		}
		else 
		{
			m_gathar_num_map[role->GetUID()] = 1;
		}

// 		if (role->GetQingyuan()->GetMaxGetExps() >= hunyan_act_cfg->per_day_max_exp)
// 		{
// 			role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX_EXP);
// 		}
// 		else
// 		{
// 			if (role->GetQingyuan()->GetMaxGetExps() + hunyan_act_cfg->food_get_exp > hunyan_act_cfg->per_day_max_exp)
// 			{
// 				int add_exp = hunyan_act_cfg->per_day_max_exp - role->GetQingyuan()->GetMaxGetExps();
// 
// 				role->GetQingyuan()->AddMaxGetExps(add_exp);
// 				role->AddExp(add_exp, "hunyan_food_reward");
// 			}
// 			else
// 			{
// 				role->GetQingyuan()->AddMaxGetExps(hunyan_act_cfg->food_get_exp);
// 				role->AddExp(hunyan_act_cfg->food_get_exp, "hunyan_food_reward");
// 			}
// 		}

		if (role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs() >= hunyan_act_cfg->hunyan_gather_day_max_stuff_num)
		{
			role->NoticeNum(errornum::EN_HUNYAN_GATHER_XIANHUAN_LIMIT);
		}
		else
		{
			ItemConfigData stuff;
			stuff.item_id = hunyan_act_cfg->uplevel_stuff_id;
			stuff.is_bind = true;
			stuff.num = hunyan_act_cfg->food_get_hunjie_stuf_num;

			if (role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs() + hunyan_act_cfg->food_get_hunjie_stuf_num > hunyan_act_cfg->hunyan_gather_day_max_stuff_num)
			{
				stuff.num = hunyan_act_cfg->hunyan_gather_day_max_stuff_num - role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs();

				role->GetQingyuan()->AddMaxGetGatherDayMaxStuffs(stuff.num);
				role->GetKnapsack()->Put(stuff, PUT_REASON_HUNYAN_GATHER);
			}
			else
			{
				role->GetQingyuan()->AddMaxGetGatherDayMaxStuffs(stuff.num);
				role->GetKnapsack()->Put(stuff, PUT_REASON_HUNYAN_GATHER);
			}
		}

// 		if (bind_gold_succ)
// 		{
// 			if (role->GetQingyuan()->GetMaxGetDiamonds() >= hunyan_act_cfg->per_day_max_bind_diamonds)
// 			{
// 				role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX_BIND_GOLD);
// 			}
// 			else
// 			{
// 				int add_diamond_num;
// 				if (role->GetQingyuan()->GetMaxGetDiamonds() + hunyan_act_cfg->food_get_diamonds > hunyan_act_cfg->per_day_max_bind_diamonds)
// 				{
// 					add_diamond_num = hunyan_act_cfg->per_day_max_bind_diamonds - role->GetQingyuan()->GetMaxGetDiamonds();
// 
// 					role->GetQingyuan()->AddMaxGetDiamonds(add_diamond_num);
// 					role->GetKnapsack()->GetMoney()->AddGoldBind(add_diamond_num, "hunyan_gather");
// 				}
// 				else
// 				{
// 					role->GetQingyuan()->AddMaxGetDiamonds(hunyan_act_cfg->food_get_diamonds);
// 					role->GetKnapsack()->GetMoney()->AddGoldBind(hunyan_act_cfg->food_get_diamonds, "hunyan_gather");
// 				}
// 			}
// 
// 		}

// 		if (other_stuff_succ)
// 		{
// 			if (role->GetQingyuan()->GetMaxGetOtherStuffs() >= hunyan_act_cfg->per_day_max_other_stuff_num)
// 			{
// 				role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX);
// 			}
// 			else
// 			{
// 				ItemConfigData stuff;
// 				stuff.item_id = hunyan_act_cfg->food_other_reward_item.item_id;
// 				stuff.is_bind = hunyan_act_cfg->food_other_reward_item.is_bind;
// 				stuff.num = hunyan_act_cfg->food_other_reward_item.num;
// 
// 				if (role->GetQingyuan()->GetMaxGetOtherStuffs() + hunyan_act_cfg->food_other_reward_item.num > hunyan_act_cfg->per_day_max_other_stuff_num)
// 				{
// 					stuff.num = hunyan_act_cfg->per_day_max_other_stuff_num - role->GetQingyuan()->GetMaxGetOtherStuffs();
// 
// 					role->GetQingyuan()->AddMaxGetOtherStuffs(stuff.num);
// 					role->GetKnapsack()->Put(stuff, PUT_REASON_HUNYAN_GATHER);
// 				}
// 				else
// 				{
// 					role->GetQingyuan()->AddMaxGetOtherStuffs(hunyan_act_cfg->food_other_reward_item.num);
// 					role->GetKnapsack()->Put(hunyan_act_cfg->food_other_reward_item, PUT_REASON_HUNYAN_GATHER);
// 				}
// 			}
// 		}

		role->NoticeNum(noticenum::NT_HUNYAN_GATHAR_SUCC);
		this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_GATHER);
		this->SendRoleYanhuaInfo(role);
	}

	//检花球
	if (gather_id == hunyan_act_cfg->paohuaqui_gather_id)
	{
		if (!role->GetKnapsack()->HaveSpace())
		{
			role->NoticeNum(errornum::EN_HAS_NO_SPACING);
			return;
		}

		std::map<int, int>::iterator it = m_paohuaqiu_num_map.find(role->GetUID());
		if (it != m_paohuaqiu_num_map.end())
		{
			if (it->second >= hunyan_act_cfg->phq_gather_max_count)
			{
				role->NoticeNum(errornum::EN_HUNYAN_GATHAR_TOO_MUCH);
				return; 
			}

			++ it->second;
		}
		else 
		{
			m_paohuaqiu_num_map[role->GetUID()] = 1;
		}

		if (!role->GetDayCounter()->DayCountCheck(DayCounter::DAYCOUNT_ID_HUNYAN_HUAQIU_GATHER, hunyan_act_cfg->per_day_max_gather_huaqiu_num))
		{
			role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX_ROSES);
		}

		else
		{
			role->GetKnapsack()->Put(hunyan_act_cfg->gather_hq_reward_item, PUT_REASON_HUNYAN_GATHER);
			role->GetDayCounter()->DayCountIncrease(DayCounter::DAYCOUNT_ID_HUNYAN_HUAQIU_GATHER);
		}

		//if (role->GetQingyuan()->GetMaxGetDiamonds() >= hunyan_act_cfg->per_day_max_bind_diamonds)
		//{
		//	role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX_BIND_GOLD);
		//}
		//else
		//{
		//	int add_diamond_num = 0;
		//	if (role->GetQingyuan()->GetMaxGetDiamonds() + hunyan_act_cfg->phq_reward_diamonds > hunyan_act_cfg->per_day_max_bind_diamonds)
		//	{
		//		add_diamond_num = hunyan_act_cfg->per_day_max_bind_diamonds - role->GetQingyuan()->GetMaxGetDiamonds();

		//		role->GetQingyuan()->AddMaxGetDiamonds(add_diamond_num);
		//		role->GetKnapsack()->GetMoney()->AddGoldBind(add_diamond_num, "HunyanGather");
		//	}
		//	else
		//	{
		//		role->GetQingyuan()->AddMaxGetDiamonds(hunyan_act_cfg->phq_reward_diamonds);
		//		role->GetKnapsack()->GetMoney()->AddGoldBind(hunyan_act_cfg->phq_reward_diamonds, "HunyanGather");
		//	}
		//}

		role->NoticeNum(noticenum::NT_HUNYAN_GATHAR_SUCC);	
	}

	// 捡红包
	if (gather_id == hunyan_cfg.hongbao_gather_id)
	{
		if (!role->GetKnapsack()->HaveSpace())
		{
			role->NoticeNum(errornum::EN_HAS_NO_SPACING);
			return;
		}


		role->GetKnapsack()->GetMoney()->AddGoldBind(hunyan_cfg.hongbao_reward_bind_gold, "HunyanGather");

		role->NoticeNum(noticenum::NT_HUNYAN_GATHAR_SUCC);
	}

	this->SendWeddingRoleInfo(role);

	this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_GATHER);
}

bool SpecialHunyan::SpecialCanGather(Role *role, GatherObj *gather)
{
	if (NULL == role || NULL == gather) return false;

	if (HUNYAN_STATE_TYPE_START != m_state)
	{
		role->NoticeNum(errornum::EN_HUNYAN_NOT_START);
		return false;
	}

	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	const QingyuanHunyanActiviryConfig * hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
	if (NULL == hunyan_act_cfg) return false;

	if (gather->GatherId() == hunyan_cfg.gathar_id)
	{
		if (role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs() >= hunyan_act_cfg->hunyan_gather_day_max_stuff_num)
		{
			role->NoticeNum(errornum::EN_HUNYAN_GATHER_XIANHUAN_LIMIT);
			return false;
		}

		std::map<int, std::set<ObjID> >::iterator it = m_role_gather_record.find(role->GetUID());
		if (it != m_role_gather_record.end())
		{
			if (YANHUI_TYPE_BIND_DIAMONDS == m_yanhui_type)
			{
				if ((int)it->second.size() >= hunyan_cfg.bind_diamonds_hy_gather_max)
				{
					role->NoticeNum(errornum::EN_HUNYAN_GATHAR_FOOD_TOO_MUCH);
					return false; 
				}
			}
			else
			{
				if ((int)it->second.size() >= hunyan_cfg.diamonds_hy_gather_max)
				{
					role->NoticeNum(errornum::EN_HUNYAN_GATHAR_FOOD_TOO_MUCH);
					return false; 
				}
			}

			if (it->second.find(gather->GetId()) != it->second.end())
			{
				role->NoticeNum(errornum::EN_MARRY_HUNYAN_GATHER_THIS_FOOD);
				return false; 
			}
		}
	}
	else if (gather->GatherId() == hunyan_act_cfg->paohuaqui_gather_id)
	{
		std::map<int, int>::iterator it = m_paohuaqiu_num_map.find(role->GetUID());
		if (it != m_paohuaqiu_num_map.end())
		{
			if (it->second >= hunyan_act_cfg->phq_gather_max_count)
			{
				role->NoticeNum(errornum::EN_HUNYAN_GATHAR_TOO_MUCH);
				return false; 
			}
		}
	}
	else if (gather->GatherId() == hunyan_cfg.hongbao_gather_id)
	{
	}
	else
	{
		return false;
	}
	
	return true;
}

void SpecialHunyan::OnRemoveObj(Obj *obj)
{

}

bool SpecialHunyan::SpecialIsEnemy(Role *role, Obj *obj)
{
	return false;
}

bool SpecialHunyan::SpecialIsFriend(Role *role, Obj *obj, bool check_alive)
{
	return true;
}

int SpecialHunyan::GetSpecialParam(Role *role)
{
	if (NULL != role)
	{
		if (IsMarryUser(role->GetUID(), NULL))
		{
			const int HUNYAN_MARRY_USER_FLAG = 1;

			return HUNYAN_MARRY_USER_FLAG;
		}
	}

	return 0;
}

void SpecialHunyan::ZhuFuHelper(Role *role, Protocol::CSMarryHunyanBless *mhb)
{
	if (NULL == role) return;

	if (this->IsMarryUser(role->GetUID(), NULL))
	{
		return;
	}

	std::map<int, int>::iterator it = m_zhufu_num_map.find(role->GetUID());
	if (it == m_zhufu_num_map.end())
	{
		m_zhufu_num_map[role->GetUID()] = 0;
		it = m_zhufu_num_map.find(role->GetUID());
	}

	if (it != m_zhufu_num_map.end())
	{
		const QingyuanHunyanActiviryConfig * hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
		Knapsack *knapsack = role->GetKnapsack();
		if (NULL == hunyan_act_cfg || NULL == knapsack)
		{
			return;
		}

		if (it->second >= hunyan_act_cfg->per_session_max_bless_times)
		{
			role->NoticeNum(errornum::EN_MARRY_HUNYAN_ALREADY_BLESS);
			return;
		}


// 		bool is_succ = rand() % 100 <= hunyan_act_cfg->zhufu_get_hunjie_stuff_per;
// 		if (is_succ)
// 		{
// 			if (!knapsack->HaveSpace())
// 			{
// 				role->NoticeNum(errornum::EN_HAS_NO_SPACING);
// 				return;
// 			}
// 		}

		++ it->second;

// 		if (role->GetQingyuan()->GetMaxGetDiamonds() >= hunyan_act_cfg->per_day_max_bind_diamonds)
// 		{
// 			role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX_BIND_GOLD);
// 		}
// 		else
// 		{
// 			int add_bind_diamond = 0;
// 			if (role->GetQingyuan()->GetMaxGetDiamonds() + hunyan_act_cfg->zhufu_get_diamonds > hunyan_act_cfg->per_day_max_bind_diamonds)
// 			{
// 				add_bind_diamond = hunyan_act_cfg->per_day_max_bind_diamonds - role->GetQingyuan()->GetMaxGetDiamonds();
// 
// 				role->GetQingyuan()->AddMaxGetDiamonds(add_bind_diamond);
// 				knapsack->GetMoney()->AddGoldBind(add_bind_diamond, "hunyan_zhufu");
// 
// 				//role->NoticeNum(noticenum::NT_YANHUI_BLESS_GET_BIND_GOLD);
// 			}
// 			else
// 			{
// 				role->GetQingyuan()->AddMaxGetDiamonds(hunyan_act_cfg->zhufu_get_diamonds);
// 				knapsack->GetMoney()->AddGoldBind(hunyan_act_cfg->zhufu_get_diamonds, "hunyan_zhufu");
// 
// 				//role->NoticeNum(noticenum::NT_YANHUI_BLESS_GET_BIND_GOLD);
// 			}
// 		}

		//if (is_succ)
		//{
		ItemConfigData stuff;
		stuff.is_bind = true;
		stuff.item_id = hunyan_act_cfg->uplevel_stuff_id;
		stuff.num = hunyan_act_cfg->zhufu_get_hunjie_stuff_count;

		if (role->GetQingyuan()->GetMaxZhufuMaxStuffs() >= hunyan_act_cfg->zhufu_get_hunjie_stuff_limit)
		{
			role->NoticeNum(errornum::EN_HUNYAN_GATHER_XIANHUAN_LIMIT);
		}
		else
		{
			if (role->GetQingyuan()->GetMaxZhufuMaxStuffs() + hunyan_act_cfg->zhufu_get_hunjie_stuff_count > hunyan_act_cfg->zhufu_get_hunjie_stuff_limit)
			{
				stuff.num = hunyan_act_cfg->zhufu_get_hunjie_stuff_limit - role->GetQingyuan()->GetMaxZhufuMaxStuffs();
				role->GetQingyuan()->AddMaxZhufuMaxStuffs(stuff.num);
				knapsack->Put(stuff, PUT_REASON_HUNYAN_ZHUFU);
			}
			else
			{
				role->GetQingyuan()->AddMaxZhufuMaxStuffs(stuff.num);
				knapsack->Put(stuff, PUT_REASON_HUNYAN_ZHUFU);
			}
		}

		int length = 0;
		int rand_zhufu_content = rand() % 3;
		if (0 == rand_zhufu_content)
		{
			length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_zhufu1, role->GetUID(), role->GetName(), (int)role->GetCamp());
		}
		else if (1 == rand_zhufu_content)
		{
			length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_zhufu2, role->GetUID(), role->GetName(), (int)role->GetCamp());
		}
		else if (2 == rand_zhufu_content)
		{
			length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_zhufu3, role->GetUID(), role->GetName(), (int)role->GetCamp());
		}
		
		if (length > 0)
		{
			this->NotifySystemMsg(gamestring::GAMESTRING_BUF, length, SYS_MSG_ACTIVE_NOTICE);
		}

		//}

		// 发给结婚双方
		{
			for (int i = 0; i < Protocol::HUNYAN_MARRY_USER_COUNT; ++i)
			{	
				Role * role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_marryuser_list[i].marry_uid));
				if (NULL != role)
				{
					Knapsack *knapsack = role->GetKnapsack();
					if (NULL != knapsack)
					{
						ItemConfigData stuff;
						stuff.is_bind = true;
						stuff.item_id = hunyan_act_cfg->uplevel_stuff_id;
						stuff.num = hunyan_act_cfg->be_zhufu_get_hunjie_stuff_count;

						if (role->GetQingyuan()->GetMaxBeZhufuMaxStuffs() >= hunyan_act_cfg->be_zhufu_get_hunjie_stuff_limit)
						{
							role->NoticeNum(errornum::EN_HUNYAN_GATHER_XIANHUAN_LIMIT);
						}
						else
						{
							if (role->GetQingyuan()->GetMaxBeZhufuMaxStuffs() + hunyan_act_cfg->be_zhufu_get_hunjie_stuff_count > hunyan_act_cfg->be_zhufu_get_hunjie_stuff_limit)
							{
								stuff.num = hunyan_act_cfg->be_zhufu_get_hunjie_stuff_limit - role->GetQingyuan()->GetMaxBeZhufuMaxStuffs();
								role->GetQingyuan()->AddMaxBeZhufuMaxStuffs(stuff.num);
								knapsack->Put(stuff, PUT_REASON_HUNYAN_ZHUFU);
							}
							else
							{
								role->GetQingyuan()->AddMaxBeZhufuMaxStuffs(stuff.num);
								knapsack->Put(stuff, PUT_REASON_HUNYAN_ZHUFU);
							}
						}
					}
				}
			}
		}

		// 发祝福的时候 免费放烟花
		this->YanHuaHelper(role);

		//role->NoticeNum(noticenum::NT_HUNYAN_ZHUFU_SUCC);

// 		int user_index =0;
// 		if (user_index >= 0 && user_index < Protocol::HUNYAN_MARRY_USER_COUNT)
// 		{
// 			UNSTD_STATIC_CHECK(2 == sizeof(m_marryuser_list) / sizeof(m_marryuser_list[0]));
// 
// 			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_zhufu_notice, role->GetUID(), role->GetName(),
// 				(int)role->GetCamp(), m_marryuser_list[0].marry_uid, m_marryuser_list[0].marry_name, (int)m_marryuser_list[0].camp, m_marryuser_list[1].marry_uid, m_marryuser_list[1].marry_name, (int)m_marryuser_list[1].camp);
// 			if (length > 0) 
// 			{
// 				int sendlen = 0;
// 				static Protocol::SCSystemMsg sm;
// 
// 				if (SceneManager::CreateSystemMsg(&sm, &sendlen, gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE))
// 				{
// 					m_scene->SendToRole((const char*)&sm, sendlen);
// 				}
// 			}
// 		}
	}
}

void SpecialHunyan::OnHunyanOpera(Role *role, char *msg, int length)
{
	if (NULL == role) return;

	Protocol::CSMarryHunyanOpera *mho = (Protocol::CSMarryHunyanOpera *)msg;
	auto opera_type = mho->opera_type;
	auto opera_param = mho->opera_param;

	auto invited_uid = mho->invited_uid;

	if (opera_type <= HUNYAN_OPERA_TYPE_INVALID || opera_type >= HUNYAN_OPERA_TYPE_MAX) return;

	bool oper_succ = false;

	switch (opera_type)
	{
	case HUNYAN_OPERA_TYPE_INVITE:
		{
			int user_index = -1;
			if (this->IsMarryUser(role->GetUID(), &user_index))
			{
				if (user_index >= 0 && user_index < Protocol::HUNYAN_MARRY_USER_COUNT)
				{
					if (HUNYAN_INVITE_TYPE_All_FRIEND == opera_param)
					{
						this->InviteFriendHelper(role);
					}
					else if (HUNYAN_INVITE_TYPE_FRIEND == opera_param)
					{
						this->InviteFriendByUid(role, invited_uid);
					}
					else if (HUNYAN_INVITE_TYPE_All_GUILD == opera_param)
					{
						this->InviteGuildMemberHelper(role);
					}
					else if (HUNYAN_INVITE_TYPE_GUILD == opera_param)
					{
						this->InviteGuildMemberByUid(role, invited_uid);
					}
				}
			}
		}
		break;

	case HUNYAN_OPERA_TYPE_HONGBAO:
		{
			this->GiveHongbaoHelper(role);
		}
		break;

	case HUNYAN_OPERA_TYPE_HUAYU:
		{
			oper_succ = this->HuaYuHelper(role);
		}
		break;

	case HUNYAN_OPERA_TYPE_YANHUA:
		{
			oper_succ = this->YanHuaHelper(role);
		}
		break;

	case HUNYAN_OPERA_TYPE_PAOHUAQIU:
		{
			oper_succ = this->PaoHuaQiuHelper(role);
		}
		break;

	case HUNYAN_OPERA_TYPE_SAXIANHUA:
		{
			oper_succ = this->SaXianHuaHelper(role);
		}
		break;


	case HUNYAN_OPERA_TYPE_BAITANG_REQ:
		{
			this->OnBaiTangReq(role);
		}
	break;

	case HUNUAN_OPERA_TYPE_BAITANG_RET:
		{
			this->OnBaiTangRet(role, opera_param);
		}
	break;

	case HUNYAN_OPERA_ANSWER_QUESTION:
		{
			this->OnAnswerQuestion(role, opera_param);
		}
		break;

	case HUNYAN_OPERA_GUEST_BLESS:
		{
			oper_succ = this->GuestBlessHelper(role, msg, length);
		}
		break;

	case HUNYAN_GET_WEDDING_INFO:
		{
			this->SendCurWeddingAllInfo(role);
		}
		break;

	case HUNYAN_GET_WEDDING_ROLE_INFO:
		{
			this->SendWeddingRoleInfo(role);
		}
		break;
	case HUNYAN_GET_BLESS_RECORD_INFO:
		{
			this->SendBlessRecordInfo(role);
		}
		break;

	}


	if (oper_succ)
	{
		if (HUNYAN_OPERA_TYPE_HUAYU == opera_type || HUNYAN_OPERA_TYPE_YANHUA == opera_type || HUNYAN_OPERA_TYPE_SAXIANHUA == opera_type)
		{
			static Protocol::SCMarryHunyanOpera mho;
			mho.obj_id = role->GetId();
			mho.opera_type = opera_type;
			mho.opera_param = opera_param;
			m_scene->SendToRole((const char*)&mho, sizeof(mho));
		}
	}
}

void SpecialHunyan::PackHunYanInfo(Protocol::SCHunyanInfo *hi, Role *role)
{
	hi->hunyan_state = m_state;
	hi->next_state_timestmp = m_next_state_time;
	hi->fb_key = m_scene->GetSceneKey();
	hi->yanhui_type = m_yanhui_type;
	hi->is_first_diamonds = m_is_first_gold_yanhui;

	UNSTD_STATIC_CHECK(sizeof(hi->marryuser_list) == sizeof(m_marryuser_list));
	memcpy(&hi->marryuser_list, &m_marryuser_list, sizeof(hi->marryuser_list));

	hi->roleuid_count = 0;
	int role_num = m_scene->RoleNum();
	for (int i = 0; i < role_num; i++)
	{
		Role *scene_role = m_scene->GetRoleByIndex(i);
		if (NULL != scene_role)
		{
			if (NULL != role && role->GetUID() == scene_role->GetUID())
			{
				continue;
			}

			hi->roleuid_list[hi->roleuid_count++] = scene_role->GetUID();
		}
	}
}

void SpecialHunyan::SendHunyanInfo(Role *role, int notify_reason, Role *leave_role)
{
	static Protocol::SCHunyanInfo hi;
	hi.paohuoqiu_timestmp = 0;
	hi.is_self_hunyan = 0;
	hi.notify_reason = notify_reason;
	this->PackHunYanInfo(&hi, leave_role);
	int lengh = sizeof(hi) - (MAX_ROLE_IN_YANHUI - hi.roleuid_count) * sizeof(hi.roleuid_list[0]);

	if (NULL != role)
	{
		int &gather_num = m_gathar_num_map[role->GetUID()];

		const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
		if (YANHUI_TYPE_BIND_DIAMONDS == m_yanhui_type)
		{
			hi.remainder_eat_food_num = hunyan_cfg.bind_diamonds_hy_gather_max - gather_num;
		}
		else
		{
			hi.remainder_eat_food_num = hunyan_cfg.diamonds_hy_gather_max - gather_num;
		}

		if (role->GetUID() == m_marryuser_list[0].marry_uid || role->GetUID() == m_marryuser_list[1].marry_uid)
		{	
			hi.is_self_hunyan = 1;
			hi.paohuoqiu_timestmp = m_paohuoqiu_timestmp;
		}

		hi.guest_bless_free_times = (short)(LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg()->guest_bless_free_times - role->GetCommonDataParam()->hunyan_bless_free_times);
		if (hi.guest_bless_free_times < 0)
		{
			hi.guest_bless_free_times = 0;
		}

		hi.total_gather_times = role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs();
		hi.paohuaqiu_times = static_cast<char>(m_paohuoqiu_times);
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&hi, lengh);
	}
	else
	{
		m_scene->SendToRole((const char*)&hi, lengh);
	}
		
	if (Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE == notify_reason)
	{
		for (int i = 0; i < Protocol::HUNYAN_MARRY_USER_COUNT; i++)
		{
			if (0 != m_marryuser_list[i].marry_uid)
			{
				Role *marry_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_marryuser_list[i].marry_uid));
				if (NULL != marry_role)
				{
					hi.is_self_hunyan = 1;
					int lengh = sizeof(hi) - (MAX_ROLE_IN_YANHUI - hi.roleuid_count) * sizeof(hi.roleuid_list[0]);
					if (NULL != role)
					{
						hi.total_gather_times = role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs();
					}

					EngineAdapter::Instance().NetSend(marry_role->GetNetId(), (const char*)&hi, lengh);
				}
			}
		}
	}
	
	if (Protocol::HUNYAN_NOTIFY_REASON_LOGIN == notify_reason && NULL != role)
	{
		if (role->GetUID() == m_marryuser_list[0].marry_uid || role->GetUID() == m_marryuser_list[1].marry_uid)
		{	
			hi.is_self_hunyan = 1;
			int lengh = sizeof(hi) - (MAX_ROLE_IN_YANHUI - hi.roleuid_count) * sizeof(hi.roleuid_list[0]);
			hi.total_gather_times = role->GetQingyuan()->GetMaxGetGatherDayMaxStuffs();

			EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&hi, lengh);
		}
	}
}

void SpecialHunyan::SendYanhuiInviteInfo(Role *role)
{
// 	if (NULL != role)
// 	{
// 		if (m_state != HUNYAN_STATE_TYPE_STOP)	// 婚宴没有结束
// 		{
// 			FBManager::Instance().SaveHunYanInviteInfo(role, m_scene->GetSceneKey());	// 保存邀请婚宴的场景key
// 		}
// 			
// 		static Protocol::SCQingyuanHunyanInviteInfo qhii;
// 	
// 		FBManager::Instance().GetHunYanFbInviteInfo(role, qhii);
// 	
// 		unsigned int sendlen = sizeof(qhii) - sizeof(qhii.scq_invite_list[0]) * (Protocol::SCQingyuanHunyanInviteInfo::INVITE_NUM - qhii.invite_count);
// 		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&qhii, sendlen);
// 	}
}

bool SpecialHunyan::IsBeInvited(Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	if (m_invited_role_set.find(role->GetUID()) == m_invited_role_set.end())
	{
		return false;
	}
	
	return true;
}

void SpecialHunyan::OnHunyanStandBy()
{
	int cur_wedding_seq = this->GetCurWeddingSeq();
	if (cur_wedding_seq < 0 || cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX)
	{
		this->OnHunyanStop();
		return;
	}

	m_state = HUNYAN_STATE_TYPE_STANDBY;
	const WeddingYuYueTimeCfg &time_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTime();
	unsigned int zero_time = static_cast<unsigned int>(GetZeroTime(EngineAdapter::Instance().Time()));
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	m_next_state_time = zero_time + time_cfg.cfg_list[m_cur_wedding_seq].begin_time + hunyan_cfg.standby_s;

	m_cur_wedding_seq = cur_wedding_seq;
	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[m_cur_wedding_seq];

	m_yanhui_type = yuyue_info.wedding_type;			// 设置当前婚宴类型

	UserCacheNode *role_node = UserCacheManager::Instance().GetUserNode(yuyue_info.role_id);
	UserCacheNode *lover_role_node = UserCacheManager::Instance().GetUserNode(yuyue_info.lover_role_id);

	if (NULL != role_node && NULL != lover_role_node)
	{
		// 设置婚宴结婚双方信息
		m_marryuser_list[0].marry_uid = role_node->uid;
		m_marryuser_list[0].prof = role_node->prof;
		m_marryuser_list[0].sex = role_node->sex;
		m_marryuser_list[0].camp = role_node->camp;
		role_node->GetName(m_marryuser_list[0].marry_name);
		m_marryuser_list[0].avator_timestamp = role_node->avatar_timestamp;
		m_marryuser_list[1].marry_uid = lover_role_node->uid;
		m_marryuser_list[1].prof = lover_role_node->prof;
		m_marryuser_list[1].sex = lover_role_node->sex;
		m_marryuser_list[1].camp = lover_role_node->camp;
		lover_role_node->GetName(m_marryuser_list[1].marry_name);
		m_marryuser_list[1].avator_timestamp = lover_role_node->avatar_timestamp;

		// 传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_qingyuan_wedding_stand_by_notice_content, yuyue_info.wedding_index,
			role_node->uid, role_node->user_name, (int)role_node->camp, lover_role_node->uid, lover_role_node->user_name, (int)lover_role_node->camp);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_ONLY_CHAT_WORLD, 0, 0);
		}
	}

	static Protocol::SCQingYuanAllInfo qyai;

	qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_WEDDING_STANDBY;

	int role_num = m_scene->RoleNum();
	for (int i = 0; i < role_num; ++i)
	{
		Role *scene_role = m_scene->GetRoleByIndex(i);
		if (NULL != scene_role)
		{
			EngineAdapter::Instance().NetSend(scene_role->GetNetId(), (const char *)&qyai, sizeof(qyai));
		}
	}

	Role *owner_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(yuyue_info.role_id));
	if (NULL != owner_role)
	{
		owner_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
	}

	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(yuyue_info.lover_role_id));
	if (NULL != lover_role)
	{
		lover_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
	}

	this->SendHunyanInfo(NULL, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE);

}

void SpecialHunyan::OnHunyanStart()
{
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	const HunyanGatherPos &gather_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanGatherCfg();

	if (YANHUI_TYPE_BIND_DIAMONDS == m_yanhui_type)
	{
		for (int i = 0; i < hunyan_cfg.bind_diamonds_hy_gather_max && i < gather_cfg.pos_count; ++i)
		{
			GatherObj *gather_obj = new GatherObj();
			gather_obj->Init(NULL, hunyan_cfg.gathar_id, hunyan_cfg.jiuxi_gather_time, 0, false);
			gather_obj->SetPos(gather_cfg.pos_list[i]);
			m_scene->AddObj(gather_obj);
		}
	}

	if (YANHUI_TYPE_NOBIND_DIAMONDS == m_yanhui_type)
	{
		for (int i = 0; i < hunyan_cfg.diamonds_hy_gather_max && i < gather_cfg.pos_count; ++i)
		{
			GatherObj *gather_obj = new GatherObj();
			gather_obj->Init(NULL, hunyan_cfg.gathar_id, hunyan_cfg.jiuxi_gather_time, 0, false);
			gather_obj->SetPos(gather_cfg.pos_list[i]);
			m_scene->AddObj(gather_obj);
		}
	}

	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[m_cur_wedding_seq];

	const WeddingYuYueTimeCfg &time_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTime();
	m_state = HUNYAN_STATE_TYPE_START;
	unsigned int zero_time = static_cast<unsigned int>(GetZeroTime(EngineAdapter::Instance().Time()));
	m_next_state_time = zero_time + time_cfg.cfg_list[m_cur_wedding_seq].end_time;

	UserCacheNode *role_node = UserCacheManager::Instance().GetUserNode(yuyue_info.role_id);
	UserCacheNode *lover_role_node = UserCacheManager::Instance().GetUserNode(yuyue_info.lover_role_id);

	if (NULL != role_node && NULL != lover_role_node)
	{
		// 传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_qingyuan_wedding_start_notice_content, yuyue_info.wedding_index,
			role_node->uid, role_node->user_name, (int)role_node->camp, lover_role_node->uid, lover_role_node->user_name, (int)lover_role_node->camp);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_ONLY_CHAT_WORLD, 0, 0);
		}
	}

	{
		// 播放特效
		Protocol::SCMarrySpecialEffect mse;
		mse.marry_type = yuyue_info.marry_type;
		World::GetInstWorld()->SendToAllGateway((const char *)&mse, sizeof(mse));
	}
	
	static Protocol::SCQingYuanAllInfo qyai;
	qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_WEDDING_BEGIN_NOTICE;

	Role *owner_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(yuyue_info.role_id));
	if (NULL != owner_role)
	{
		owner_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
		owner_role->GetQingyuan()->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_WEDDING);

		EngineAdapter::Instance().NetSend(owner_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
	}

	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(yuyue_info.lover_role_id));
	if (NULL != lover_role)
	{
		lover_role->GetQingyuan()->SetHunyanFBOpenStatue(0);
		lover_role->GetQingyuan()->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_WEDDING);
		
		EngineAdapter::Instance().NetSend(lover_role->GetNetId(), (const char*)&qyai, sizeof(qyai));
	}

	this->SendHunyanInfo(NULL, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE);
}

void SpecialHunyan::OnHunyanStop()
{
	if (m_state < HUNYAN_STATE_TYPE_STOP) m_state = HUNYAN_STATE_TYPE_STOP;

	if (m_cur_wedding_seq < 0 || m_cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX)
	{
		return;
	}

	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[m_cur_wedding_seq];

	yuyue_info.is_has_done = 1;

	Role *owner_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(yuyue_info.role_id));
	if (NULL != owner_role)
	{
		owner_role->GetQingyuan()->SetHunyanFBOpenStatue(1);
		owner_role->GetQingyuan()->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_INVAILD);
		owner_role->GetQingyuan()->SetHunyanType(static_cast<char>(-1));
	}

	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(yuyue_info.lover_role_id));
	if (NULL != lover_role)
	{
		lover_role->GetQingyuan()->SetHunyanFBOpenStatue(1);
		lover_role->GetQingyuan()->SetCurMarryStauts(QINGYUAN_MARRY_STATUS_INVAILD);
		lover_role->GetQingyuan()->SetHunyanType(static_cast<char>(-1));
	}

	FBManager::Instance().DeleteHunYanInviteInfo(0, m_scene->GetSceneKey());

	for (std::set<int>::iterator it = m_enter_role_set.begin(), end = m_enter_role_set.end(); it != end; ++it) 
	{
		if (0 != *it && *it != m_marryuser_list[0].marry_uid && *it != m_marryuser_list[1].marry_uid)
		{
			Role *enter_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(*it));
			if (NULL != enter_role)
			{
				//this->SendYanhuiInviteInfo(invited_role);
				this->SendHunyanInfo(enter_role, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE);
			}
		}
	}

	this->SendHunyanInfo(NULL, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE);

	for (int i = 0; i < Protocol::HUNYAN_MARRY_USER_COUNT; i++)
	{
		if (0 != m_marryuser_list[i].marry_uid)
		{
			FBManager::Instance().UnRegisterHunyanKey(m_marryuser_list[i].marry_uid);
		}
	}

	Role *marry_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(m_marryuser_list[0].marry_uid));
	if (NULL != marry_role)
	{
		marry_role->GetQingyuan()->SendMarryInfo();
	}


	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	int rank = 0;
	for (auto &it : m_question_rank_vec)
	{
		++rank;

		if(GLOBAL_ROLE_MGR.GetQingyuanGlobal(it.role_id)->GetAnswerRankRewardTimes() < hunyan_cfg.answer_question_rank_reward_times)
		{
			GLOBAL_ROLE_MGR.GetQingyuanGlobal(it.role_id)->AddAnswerRankRewardTimes();

			const HunyanQuestionRankConfig *rank_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanRankCfg(rank);
			if (rank_cfg != nullptr)
			{
				static MailContentParam content_param; content_param.Reset();

				for (int i = 0; i < rank_cfg->item_count && i < MAX_ATTACHMENT_ITEM_NUM; ++i)
				{
					content_param.AddItem(rank_cfg->item_list[i]);
				}

				SNPRINTF(content_param.contenttxt, sizeof(content_param.contenttxt), gamestring::g_hunyan_question_rank_reward_content, rank);

				MailRoute::Instance().MailToUser(IntToUid(it.role_id), SYSTEM_MAIL_REASON_INVALID, content_param);
			}
		}

	}

	m_user_info_map.clear();
	m_question_rank_vec.clear();

	this->SendHunyanInfo(NULL, Protocol::HUNYAN_NOTIFY_REASON_STATE_CHANGE);
	this->DelayKickOutAllRole();
}

void SpecialHunyan::InviteFriendHelper(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	if ((int)m_invited_role_set.size() >= MAX_YANHUI_INVITE_NUMBER)
	{
		role->NoticeNum(errornum::EN_YANHUI_INVITE_NUMBER_MAX);
		return;
	}

	static FriendListParam friend_list_param; 
	friend_list_param.count = 0;
	role->GetFriendManager()->GetFriendList(&friend_list_param);
	if (friend_list_param.count <= 0)
	{
		return;
	}

	int netidlist_count = 0;
	GSNetID netidlist[MAX_FRIEND_NUM];

	for (int i = 0; i < friend_list_param.count && i < MAX_FRIEND_NUM; ++ i)
	{
		UserID friend_user_id = IntToUid(friend_list_param.friend_list[i].friend_uid);

		Role *friend_role = World::GetInstWorld()->GetSceneManager()->GetRole(friend_user_id);
		if (NULL != friend_role)
		{
			if ((int)m_invited_role_set.size() >= MAX_YANHUI_INVITE_NUMBER)
			{
				role->NoticeNum(errornum::EN_YANHUI_PART_BE_INVITED);
				break;
			}

			if (netidlist_count < MAX_FRIEND_NUM)
			{
				netidlist[netidlist_count ++] = friend_role->GetNetId();
			}

			this->SendYanhuiInviteInfo(friend_role);
			m_invited_role_set.insert(friend_role->GetUID());  // 保存被邀请过的好友
		}
	}

	if (netidlist_count > 0)
	{
		static Protocol::SCHunyanInfo hi;
		hi.notify_reason = Protocol::HUNYAN_NOTIFY_REASON_INVITE_FRIEND;
		this->PackHunYanInfo(&hi);
		EngineAdapter::Instance().NetMulSend(netidlist, netidlist_count, (const char *)&hi, sizeof(hi));
	}

	role->NoticeNum(noticenum::NT_HUNYAN_INVATE_SUCC);
}

void SpecialHunyan::InviteFriendByUid(Role *role, int invited_uid)
{
	if (NULL == role || 0 == invited_uid)
	{
		return;
	}

	if ((int)m_invited_role_set.size() >= MAX_YANHUI_INVITE_NUMBER)
	{
		role->NoticeNum(errornum::EN_YANHUI_INVITE_NUMBER_MAX);
		return;
	}

	if (!role->GetFriendManager()->IsFriend(IntToUid(invited_uid)))
	{
		return;
	}

	Role *friend_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(invited_uid));
	if (NULL != friend_role)
	{
		static Protocol::SCHunyanInfo hi;
		hi.notify_reason = Protocol::HUNYAN_NOTIFY_REASON_INVITE_FRIEND;
		this->PackHunYanInfo(&hi);
		EngineAdapter::Instance().NetSend(friend_role->GetNetId(), (const char *)&hi, sizeof(hi));

		this->SendYanhuiInviteInfo(friend_role);
		m_invited_role_set.insert(invited_uid);

		role->NoticeNum(noticenum::NT_HUNYAN_INVATE_SUCC);
	}
}

void SpecialHunyan::InviteGuildMemberHelper(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	if ((int)m_invited_role_set.size() >= MAX_YANHUI_INVITE_NUMBER)
	{
		role->NoticeNum(errornum::EN_YANHUI_INVITE_NUMBER_MAX);
		return;
	}

	if (INVALID_GUILD_ID != role->GetGuildID())
	{
		Guild *guild = GuildManager::Instance().GetGuild(role->GetGuildID());
		if (NULL != guild)
		{
			static Protocol::SCHunyanInfo hi;
			hi.notify_reason = Protocol::HUNYAN_NOTIFY_REASON_INVITE_GUILD;
			this->PackHunYanInfo(&hi);
			guild->SendMessageToGuild(Protocol::GUILD_NOTIFY_TYPE_MEMBER_HUNYAN, (const char*)&hi, sizeof(hi));

			Protocol::SCGuildMemberList guild_member_list;

			guild->GetGuildMemberManager().GetMemberList(&guild_member_list);

			for(int i = 0; i < guild_member_list.count; ++i)
			{
				Role *guild_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(guild_member_list.member_list[i].uid));
				if (NULL != guild_role)
				{
					if ((int)m_invited_role_set.size() >= MAX_YANHUI_INVITE_NUMBER)
					{
						role->NoticeNum(errornum::EN_YANHUI_PART_BE_INVITED);
						break;
					}

					this->SendYanhuiInviteInfo(guild_role);
					m_invited_role_set.insert(guild_role->GetUID());
				}
			}

			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_xianmeng_invite_notice, 
				hi.marryuser_list[0].marry_uid, hi.marryuser_list[0].marry_name, (int)hi.marryuser_list[0].camp,
				hi.marryuser_list[1].marry_uid, hi.marryuser_list[1].marry_name, (int)hi.marryuser_list[1].camp, m_scene->GetSceneKey());
			if (length > 0) 
			{
				static Protocol::SCSystemMsg sm; 

				int sendlen = 0;
				if (SceneManager::CreateSystemMsg(&sm, &sendlen, gamestring::GAMESTRING_BUF, length, SYS_MSG_ONLY_CHAT_GUILD))
				{
					guild->SendMessageToGuild(Protocol::GUILD_NOTIFY_TYPE_MEMBER_HUNYAN, (const char*)&sm, sendlen);

					role->NoticeNum(noticenum::NT_HUNYAN_INVATE_SUCC);
				}
			}
		}
	}
	else
	{
		role->NoticeNum(errornum::EN_GUILD_YOU_NOT_IN_GUILD);
	}
}

void SpecialHunyan::InviteGuildMemberByUid(Role *role, int invited_uid)
{
	if (NULL == role || 0 == invited_uid)
	{
		return;
	}

	if ((int)m_invited_role_set.size() >= MAX_YANHUI_INVITE_NUMBER)
	{
		role->NoticeNum(errornum::EN_YANHUI_INVITE_NUMBER_MAX);
		return;
	}

	if (INVALID_GUILD_ID != role->GetGuildID())
	{
		Guild *invite_guild = GuildManager::Instance().GetGuild(role->GetGuildID());
		Guild *invited_guild = GuildManager::Instance().GetGuild(IntToUid(invited_uid));
		if (NULL != invite_guild && NULL != invited_guild && invite_guild->GetGuildID() == invited_guild->GetGuildID())
		{
			Role *guild_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(invited_uid));
			if (NULL != guild_role)
			{
				static Protocol::SCHunyanInfo hi;
				hi.notify_reason = Protocol::HUNYAN_NOTIFY_REASON_INVITE_GUILD;
				this->PackHunYanInfo(&hi);
				EngineAdapter::Instance().NetSend(guild_role->GetNetId(), (const char *)&hi, sizeof(hi));

				this->SendYanhuiInviteInfo(guild_role);
				m_invited_role_set.insert(invited_uid);
			}

			role->NoticeNum(noticenum::NT_HUNYAN_INVATE_SUCC);	
		}
	}
	else
	{
		role->NoticeNum(errornum::EN_HUNYAN_INVITE_FAIL);
	}
}

bool SpecialHunyan::GiveHongbaoHelper(Role *role)
{
	if (NULL == role) return false;

	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();

	int user_index = -1;
	if (this->IsMarryUser(role->GetUID(), &user_index))
	{
		if (user_index >= 0 && user_index < Protocol::HUNYAN_MARRY_USER_COUNT)
		{
			if (m_marryuser_list[user_index].hongbao_count >= hunyan_cfg.buy_max_hongbao + hunyan_cfg.free_fahongbao_num) // 达到最大的发红包数
			{
				role->NoticeNum(errornum::EN_HUNYAN_HONGBAO_BUY_TOOMUCH);
				return false;
			}

			if (m_marryuser_list[user_index].hongbao_count >= hunyan_cfg.free_fahongbao_num) // 没有免费次数 
			{
				if (!role->GetKnapsack()->GetMoney()->UseGold(hunyan_cfg.buy_hongbao_gold, "HunyanBuyHongBao"))
				{
					role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
					return false;
				}

				role->GetKnapsack()->GetMoney()->AddGoldBind(hunyan_cfg.hongbao_feedback, "HunyanBuyHongBaoFeedBack");
			}

			++ m_marryuser_list[user_index].hongbao_count;

			int count = 0;
			const std::vector<Posi> &phq_pos_vec = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHongbaoRandomVec();
			for (std::vector<Posi>::const_iterator it = phq_pos_vec.begin();
				it != phq_pos_vec.end() && count < hunyan_cfg.give_hongbao_num; ++it)
			{
				if (!m_scene->GetMap()->IsValidatePos(Obj::OBJ_TYPE_ROLE, it->x, it->y))	// 不能抛在角色不可到达处
				{
					continue;
				}

				GatherObj *gather_obj = new GatherObj();
				gather_obj->Init(NULL, hunyan_cfg.hongbao_gather_id, hunyan_cfg.hongbao_gather_time, 0, true);
				gather_obj->SetPos(*it);
				m_scene->AddObj(gather_obj);

				count++;
			}

			//for (int i = 0; i < hunyan_cfg.give_hongbao_num; i++)
			//{
			//	GatherObj *gather_obj = new GatherObj();
			//	gather_obj->Init(NULL, hunyan_cfg.hongbao_gather_id, 1500, 0, true);

			//	const Posi hongbao_pos = gamecommon::GetDisRandPos(hunyan_cfg.hongbao_pos, hunyan_cfg.random_hongbao_dis);
			//	if (m_scene->GetMap()->Validate(Obj::OBJ_TYPE_ROLE, hongbao_pos.x, hongbao_pos.y))
			//	{
			//		gather_obj->SetPos(hongbao_pos);
			//	}
			//	else
			//	{
			//		gather_obj->SetPos(role->GetPos());
			//	}

			//	m_scene->AddObj(gather_obj);
			//}

			{
				// 红包传闻
				int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_hongbao_notice, 
					role->GetUID(), role->GetName(), (int)role->GetCamp());
				if (length > 0) 
				{
					static Protocol::SCSystemMsg sm;

					int sendlen = 0;
					if (SceneManager::CreateSystemMsg(&sm, &sendlen, gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT))
					{
						m_scene->SendToRole((const char*)&sm, sendlen);
					}
				}
			}
		}
	}

	role->NoticeNum(noticenum::NT_HUNYAN_FA_HONGBAO_SUCC);

	this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_PAOHUAQIU);

	return true;
}

bool SpecialHunyan::HuaYuHelper(Role *role)
{
	return true;
}

bool SpecialHunyan::SaXianHuaHelper(Role *role)
{
	if (NULL == role) return false;

	if (this->IsMarryUser(role->GetUID(), NULL))
	{
		return false;
	}

	std::map<int, int>::iterator it = m_saxianhua_num_map.find(role->GetUID());
	if (it == m_saxianhua_num_map.end())
	{
		m_saxianhua_num_map[role->GetUID()] = 0;
	}

	it = m_saxianhua_num_map.find(role->GetUID());
	if (it != m_saxianhua_num_map.end())
	{
		const QingyuanHunyanActiviryConfig * hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
		if (NULL == hunyan_act_cfg) return false;	

		if (it->second >= hunyan_act_cfg->saxianhua_count)
		{
			role->NoticeNum(errornum::EN_HUNYAN_SAXIANHUA_MAX_COUNT);
			return false; 
		}

		if (role->GetQingyuan()->GetTodaySaxianhuaTimes() >= hunyan_act_cfg->per_day_saxianhua_count)
		{
			role->NoticeNum(errornum::EN_HUNYAN_SAXIANHUA_MAX_COUNT);
			return false; 
		}
		
		++ it->second;
		role->GetQingyuan()->AddTodaySaxianhuaTimes();

		Knapsack *knapsack = role->GetKnapsack();
		if (NULL == knapsack) return false;

		if (role->GetQingyuan()->GetMaxGetDiamonds() >= hunyan_act_cfg->per_day_max_bind_diamonds)
		{
			role->NoticeNum(errornum::EN_HUNYAN_GET_NUM_MAX_BIND_GOLD);
		}
		else
		{
			int add_bind_diamond = 0;
			if (role->GetQingyuan()->GetMaxGetDiamonds() + hunyan_act_cfg->saxianhua_reward_diamonds > hunyan_act_cfg->per_day_max_bind_diamonds)
			{
				add_bind_diamond = hunyan_act_cfg->per_day_max_bind_diamonds - role->GetQingyuan()->GetMaxGetDiamonds();

				role->GetQingyuan()->AddMaxGetDiamonds(add_bind_diamond);
				knapsack->GetMoney()->AddGoldBind(add_bind_diamond, "hunyan_saxianhua");
			}
			else
			{
				role->GetQingyuan()->AddMaxGetDiamonds(hunyan_act_cfg->saxianhua_reward_diamonds);
				knapsack->GetMoney()->AddGoldBind(hunyan_act_cfg->saxianhua_reward_diamonds, "hunyan_saxianhua");
			}
		}

		//role->NoticeNum(noticenum::NT_HUNYAN_SAHUA_SUCC);

		bool is_succ = rand() % 100 <= hunyan_act_cfg->saxianhua_get_hunjie_stuff_per;
		if (is_succ)
		{
			if (!knapsack->HaveSpace())
			{
				role->NoticeNum(errornum::EN_HAS_NO_SPACING);
				return true;
			}

			if (role->GetQingyuan()->GetMaxGetHunjieStuffs() >= hunyan_act_cfg->per_day_max_stuff_num)
			{
				role->NoticeNum(errornum::EN_HUNYAN_GATHER_XIANHUAN_LIMIT);
			}
			else
			{
				ItemConfigData stuff;
				stuff.is_bind = true;
				stuff.item_id = hunyan_act_cfg->uplevel_stuff_id;
				stuff.num = hunyan_act_cfg->saxainhua_get_stuff_num;

				if (role->GetQingyuan()->GetMaxGetHunjieStuffs() + hunyan_act_cfg->saxainhua_get_stuff_num > hunyan_act_cfg->per_day_max_stuff_num)
				{
					stuff.num = hunyan_act_cfg->per_day_max_stuff_num - role->GetQingyuan()->GetMaxGetHunjieStuffs();
					role->GetQingyuan()->AddMaxGetHunjieStuffs(stuff.num);
					knapsack->Put(stuff, PUT_REASON_HUNYAN_ZHUFU);
				}
				else
				{
					role->GetQingyuan()->AddMaxGetHunjieStuffs(stuff.num);
					knapsack->Put(stuff, PUT_REASON_HUNYAN_ZHUFU);
				}
			}

			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_hunyan_sahua, role->GetUID(), role->GetName(), (int)role->GetCamp());
			if (length > 0)
			{
				this->NotifySystemMsg(gamestring::GAMESTRING_BUF, length, SYS_MSG_ACTIVE_NOTICE);
			}
		}
	}

	this->SendRoleYanhuaInfo(role);

	return true;
}

bool SpecialHunyan::PaoHuaQiuHelper(Role *role)
{
	if (NULL == role) return false;

	const QingyuanHunyanActiviryConfig *hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
	if (NULL == hunyan_act_cfg) return false;

	if (m_yanhui_type != YANHUI_TYPE_NOBIND_DIAMONDS && 0 == hunyan_act_cfg->bind_diamonds_hy_can_phq)		//绑钻婚宴
	{
		return false;
	}

	if (m_paohuoqiu_timestmp != 0 && static_cast<unsigned int>(EngineAdapter::Instance().Time()) < (m_paohuoqiu_timestmp + hunyan_act_cfg->paohuaqiu_cd_s))
	{
		role->NoticeNum(noticenum::NT_HUNYAN_PAO_HUAQIU_LEN_QIU);
		return false;
	}

	if (m_paohuoqiu_times >= hunyan_act_cfg->paohuaqiu_times)
	{
		role->NoticeNum(noticenum::NT_HUNYAN_PAO_HUAQIU_FAIL);
		return false;
	}
	
	m_paohuoqiu_times ++;
	m_paohuoqiu_timestmp = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	int count = 0;
	const std::vector<Posi> &phq_pos_vec = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanPhqRandomVec();
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	for (std::vector<Posi>::const_iterator it = phq_pos_vec.begin();
		it != phq_pos_vec.end() && count < hunyan_act_cfg->paohuaqiu_num; ++it)
	{
		if (!m_scene->GetMap()->IsValidatePos(Obj::OBJ_TYPE_ROLE, it->x, it->y))	// 不能抛在角色不可到达处
		{
			continue;
		}

		GatherObj *gather_obj = new GatherObj();
		gather_obj->Init(NULL, hunyan_act_cfg->paohuaqui_gather_id, hunyan_cfg.paohuaqiu_gather_time, 0, true);
		gather_obj->SetPos(*it);
		m_scene->AddObj(gather_obj);

		count++;
	}

	static Protocol::SCMarryPaoHuaQiuTs mpqt;

	mpqt.next_paohuaqiu_ts = m_paohuoqiu_timestmp + hunyan_act_cfg->paohuaqiu_cd_s;

	m_scene->SendToRole((const char*)&mpqt, sizeof(mpqt));

	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(role->GetLoverUid()));
	if (NULL != lover_role)
	{
		lover_role->NoticeNum(noticenum::NT_HUNYAN_PAO_HUAQIU_SUCC);
		this->SendHunyanInfo(lover_role, Protocol::HUNYAN_NOTIFY_REASON_PAOHUAQIU);
	}

	role->NoticeNum(noticenum::NT_HUNYAN_PAO_HUAQIU_SUCC);
	this->SendHunyanInfo(role, Protocol::HUNYAN_NOTIFY_REASON_PAOHUAQIU);

// 	if (0 != hunyan_act_cfg->pao_hq_reward_item.item_id)
// 	{
// 		Knapsack *knapsack = role->GetKnapsack();
// 		if (knapsack->IsLock())
// 		{
// 			role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
// 			return true;
// 		}
// 
// 		if (!knapsack->HaveSpace())
// 		{
// 			role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
// 			return true;
// 		}
// 
// 		ItemConfigData stuff;
// 		stuff.item_id = hunyan_act_cfg->pao_hq_reward_item.item_id;
// 		stuff.is_bind = hunyan_act_cfg->pao_hq_reward_item.is_bind;
// 		stuff.num = hunyan_act_cfg->pao_hq_reward_item.num;
// 
// 		role->GetQingyuan()->AddMaxGetRoses(stuff.num);
// 		role->GetKnapsack()->Put(stuff, PUT_REASON_HUNYAN_GATHER);
// 	}

	return true;
}

bool SpecialHunyan::YanHuaHelper(Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	int user_index = -1;
	if (!this->IsMarryUser(role->GetUID(), &user_index))  // 只有宾客可以用
	{
		// 祝福的时候免费放烟花

		//std::map<int, int>::iterator it = m_yanhua_num_map.find(role->GetUID());
		//if (it != m_yanhua_num_map.end())
		//{
		//	if (it->second >= hunyan_cfg.free_yanhua_num)
		//	{
		//		if (!role->GetKnapsack()->GetMoney()->UseGold(hunyan_cfg.buy_yanhua_gold, "BuyHunyanYanhua"))
		//		{
		//			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		//			return false;
		//		}
		//	}

		//	++ it->second;
		//}
		//else
		//{
		//	m_yanhua_num_map[role->GetUID()] = 1;
		//}

		this->SendRoleYanhuaInfo(role);
	}

	return true;
}

void SpecialHunyan::SendRoleYanhuaInfo(Role *role)
{
	if (NULL == role) return;

	int yanhua_count = 0, zhufu_count = 0, saxianhua_count = 0;

	std::map<int, int>::iterator it = m_yanhua_num_map.find(role->GetUID());
	if (it != m_yanhua_num_map.end())
	{
		yanhua_count = it->second;
	}

	std::map<int, int>::iterator it2 = m_zhufu_num_map.find(role->GetUID());
	if (it2 != m_zhufu_num_map.end())
	{
		zhufu_count = it2->second;
	}

	std::map<int, int>::iterator it3 = m_saxianhua_num_map.find(role->GetUID());
	if (it3 != m_saxianhua_num_map.end())
	{
		saxianhua_count = it3->second;
	}

	Protocol::SCHunyanGuestInfo hgi;
	hgi.yanhua_count = yanhua_count;
	hgi.hunyan_food_id_count = 0;
	hgi.zhufu_count = zhufu_count;
	hgi.saxianhua_count = saxianhua_count;

	std::map<int, std::set<ObjID> >::iterator iter = m_role_gather_record.find(role->GetUID());
	if (iter != m_role_gather_record.end())
	{
		std::set<ObjID>::iterator gather_obj_iter = iter->second.begin();
		for (; gather_obj_iter != iter->second.end() && hgi.hunyan_food_id_count < Protocol::SCHunyanGuestInfo::MAX_GATHR_FOOD_COUNT; ++gather_obj_iter)
		{
			hgi.hunyan_food_id_list[hgi.hunyan_food_id_count++] = *gather_obj_iter;
		}
	}

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&hgi, sizeof(hgi) - sizeof(hgi.hunyan_food_id_list[0]) * (Protocol::SCHunyanGuestInfo::MAX_GATHR_FOOD_COUNT - hgi.hunyan_food_id_count));
}

bool SpecialHunyan::IsMarryUser(int uid, int *user_index)
{
	for (int i = 0; i < Protocol::HUNYAN_MARRY_USER_COUNT; i++)
	{
		if (m_marryuser_list[i].marry_uid == uid)
		{
			if (NULL != user_index) *user_index = i;

			return true;
		}
	}

	return false;
}

void SpecialHunyan::NotifySystemMsg(char *str_buff, int str_len, int notice_type)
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

void SpecialHunyan::SendPaoHuaQiuTs(Role *role) 
{
	const QingyuanHunyanActiviryConfig *hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();
	if (hunyan_act_cfg != NULL)
	{
		static Protocol::SCMarryPaoHuaQiuTs mpqt;
		mpqt.next_paohuaqiu_ts = m_paohuoqiu_timestmp + hunyan_act_cfg->paohuaqiu_cd_s;
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&mpqt, sizeof(mpqt));
	}
}

void SpecialHunyan::OnAnswerQuestion(Role *role, int answer_id)
{
	if (nullptr == role) return;

	HunYanUserInfo &user_info = m_user_info_map[role->GetUID()];

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	if (now_sec < user_info.next_answer_timestamp)
	{
		role->NoticeNum(errornum::EN_QUESTION_TIME_LIMIT);
		return;
	}

	const int answer_question_idx = user_info.cur_question_idx;
	if (answer_question_idx >= user_info.question_count || answer_question_idx >= HUNYAN_QUESTION_COUNT_PER_PERSON_MAX)
	{
		role->NoticeNum(errornum::EN_QUESTION_FETCH_QUESTION_TIMES_LIMIT);
		return;
	}

	++user_info.cur_question_idx;
	user_info.question_list[answer_question_idx].answer_status = 1;

	const QingyuanOtherConfig &other_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetOtherCfg();
	const int question_id = user_info.question_list[answer_question_idx].question_id;
	bool is_right = LOGIC_CONFIG->GetQingyuanCfg().IsRightQustionAnswer(question_id, answer_id);
	if (is_right)
	{
		role->AddExp(other_cfg.question_right_answer_exp, __FUNCTION__);
		role->GetKnapsack()->GetMoney()->AddCoin(other_cfg.question_right_answer_coin, __FUNCTION__);

		user_info.question_score += other_cfg.question_right_answer_score;
		user_info.next_answer_timestamp = now_sec;
	}
	else
	{
		role->AddExp(other_cfg.question_wrong_answer_exp, __FUNCTION__);
		role->GetKnapsack()->GetMoney()->AddCoin(other_cfg.question_wrong_answer_coin, __FUNCTION__);

		user_info.question_score += other_cfg.question_wrong_answer_score;
		user_info.next_answer_timestamp = now_sec;
	}

	Protocol::SCHunyanAnswerResult hyar;

	hyar.npc_seq = user_info.question_list[answer_question_idx].npc_pos_seq;
	hyar.is_right = is_right ? 1 : 0;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&hyar, sizeof(hyar));

	this->UpdateQuestionScoreRank(role, user_info.question_score);

	this->SendQuestionUserInfo(role);
}

void SpecialHunyan::SendQuestionUserInfo(Role *role)
{
	if (nullptr == role) return;

	Protocol::SCHunyanQuestionUserInfo hyqui;

	hyqui.user_info = m_user_info_map[role->GetUID()];

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&hyqui, sizeof(hyqui));
}

void SpecialHunyan::SendQuestionRankInfo(Role *role)
{
	Protocol::SCHunyanQuestionRankInfo hyqri;

	hyqri.rank_count = 0;

	for (auto &it : m_question_rank_vec)
	{
		if (hyqri.rank_count >= Protocol::SCHunyanQuestionRankInfo::MAX_RANK_COUNT)
		{
			break;
		}

		hyqri.rank_list[hyqri.rank_count++] = it;
	}

	int send_len = UNSTD_OFFSETOFF(Protocol::SCHunyanQuestionRankInfo, rank_list) + hyqri.rank_count * sizeof(hyqri.rank_list[0]);

	if (role != nullptr)
	{
		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&hyqri, send_len);
	}
	else
	{
		m_scene->SendToRole((const char *)&hyqri, send_len);
	}
}

void SpecialHunyan::UpdateQuestionScoreRank(Role *role, const int total_score)
{
	if(nullptr == role)
	{
		return;
	}

	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());

	bool is_new = true;
	for (auto &it : m_question_rank_vec)
	{
		if (it.role_id == role->GetUID())
		{
			is_new = false;
			it.score = total_score;
			it.timestamp = now_sec;
			break;
		}
	}

	if (is_new)
	{
		HunyanQuestionRankUserInfo rank_user_info;

		rank_user_info.role_id = role->GetUID();
		role->GetName(rank_user_info.name);
		rank_user_info.score = total_score;
		rank_user_info.timestamp = now_sec;

		m_question_rank_vec.emplace_back(rank_user_info);
	}

	std::sort(m_question_rank_vec.begin(), m_question_rank_vec.end(), [](const HunyanQuestionRankUserInfo &l, const HunyanQuestionRankUserInfo &r)->bool {
		if (l.score > r.score)
		{
			return true;
		}
		else if (l.score == r.score && l.timestamp < r.timestamp)
		{
			return true;
		}

		return false;
	});

	this->SendQuestionRankInfo();
}

bool SpecialHunyan::GuestBlessHelper(Role *role, char *msg, int length)
{
	/*
	* 协议检查
	*/

	// CSMarryHunyanOpera real_msg.......
	// [           length               ]
	//                    [ real length ]

	if (nullptr == role || nullptr == msg)
	{
		return false;
	}

	if (length <= (int)sizeof(Protocol::CSMarryHunyanOpera))
	{
		return false;
	}

	auto cs = (Protocol::CSMarryHunyanOpera*)msg;

	auto real_length = cs->opera_param;
	if (real_length <= 0 || real_length >= MAX_CHAT_LENGTH)
	{
		return false;
	}

	if (length - real_length != sizeof(Protocol::CSMarryHunyanOpera))
	{
		return false;
	}

	auto chat_msg = (const char*)(msg + sizeof(Protocol::CSMarryHunyanOpera));

	/*
	* 宾客祝福：
	* 前X次免费
	* 之后消耗元宝且次数无上限
	* 优先绑元
	*/

	const char *func_name = "SpecialHunyan::GuestBlessHelper";

	auto &cur_times = role->GetCommonDataParam()->hunyan_bless_free_times;
	auto func_can_opera = [func_name](Role *role, int cur_times) -> bool {

		if (cur_times < LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg()->guest_bless_free_times)
		{
			return true;
		}

		if (!role->GetKnapsack()->GetMoney()->UseAllGold(LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg()->guest_bless_need_gold, func_name))
		{
			role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return false;
		}

		return true;
	};

	if (!func_can_opera(role, cur_times))
	{
		return false;
	}

	// 消耗
	++cur_times;

	// 广播给在场的玩家
	{
		static Protocol::SCHunyanGuestBless sc;
		sc.uid = role->GetUID();
		role->GetName(sc.name);
		sc.length = real_length;
		memcpy(sc.chat_msg, chat_msg, real_length);
		sc.chat_msg[real_length] = '\0';

		int sendlen = sizeof(sc) - (MAX_CHAT_LENGTH - sc.length) * sizeof(char);
		m_scene->SendToRole((const char*)&sc, sendlen);
	}

	{
		// 发祝福奖励
		const QingyuanHunyanActiviryConfig * hunyan_act_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetQingyuanHunyanActivityCfg();

		if(NULL != hunyan_act_cfg)
		{
			role->GetKnapsack()->PutOrMail(hunyan_act_cfg->guest_bless_reward_item, PUT_REASON_QINGYUAN_BLESS_REWARD);
		}
	}

	this->SendHunyanInfo(role, Protocol::HUNYAN_NOTYFY_REASON_GUESTBLESS);

	return true;
}


void SpecialHunyan::OnBaiTangReq(Role *role)
{
	if (NULL == role || m_cur_wedding_seq < 0 || m_cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX || m_is_bai_tang != 0)
	{
		return;
	}

	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[m_cur_wedding_seq];
	const HunyanConfig &hunyan_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetHunyanConfig();
	if (role->GetUID() != yuyue_info.role_id && role->GetUID() != yuyue_info.lover_role_id)
	{
		return;
	}

	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(role->GetLoverUid()));
	if (NULL == lover_role)
	{
		role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	static Protocol::SCQingYuanAllInfo qyai;

	if (lover_role->GetScene()->GetSceneID() != hunyan_cfg.hunyan_scene_id)
	{
		qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_BAITANG_RET;
		qyai.param_ch1 = 1;

		EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&qyai, sizeof(qyai));
	}
	else
	{
		qyai.info_type = Protocol::QINGYUAN_INFO_TYPE_BAITANG_RET;
		qyai.param_ch1 = 0;

		EngineAdapter::Instance().NetSend(lover_role->GetNetId(), (const char *)&qyai, sizeof(qyai));
	}
}

void SpecialHunyan::OnBaiTangRet(Role *role, int is_accept)
{
	if (NULL == role || m_cur_wedding_seq < 0 || m_cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX || m_is_bai_tang != 0)
	{
		return;
	}

	Role *lover_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(role->GetLoverUid()));
	if (NULL == lover_role)
	{
		role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
		return;
	}

	if (1 != is_accept)
	{
		lover_role->NoticeNum(errornum::EN_WEDDING_BAITANG_DISAGREE);
		return;
	}

	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[m_cur_wedding_seq];
	if (role->GetUID() != yuyue_info.role_id
		&& role->GetUID() != yuyue_info.lover_role_id)
	{
		return;
	}

	m_is_bai_tang = 1;
	m_baitang_end_time = static_cast<unsigned int>(EngineAdapter::Instance().Time()) + 6;

	int role_num = m_scene->RoleNum();
	for (int i = 0; i < role_num; ++i)
	{
		Role *scene_role = m_scene->GetRoleByIndex(i);
		if (NULL != scene_role)
		{
			this->SendWeddingRoleInfo(scene_role);
		}
	}

	{
		// 传闻
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_qingyuan_wedding_baitang_content);
		if (length > 0)
		{
			static Protocol::SCSystemMsg sm;

			int sendlen = 0;
			if (SceneManager::CreateSystemMsg(&sm, &sendlen, gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT))
			{
				m_scene->SendToRole((const char*)&sm, sendlen);
			}
		}
	}
}

void SpecialHunyan::SendWeddingRoleInfo(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	static Protocol::SCWeddingRoleInfo wri;
	std::map<int, long long>::iterator it = m_wedding_role_exp_map.find(role->GetUID());
	if (it == m_wedding_role_exp_map.end())
	{
		m_wedding_role_exp_map[role->GetUID()] = 0;

		wri.total_exp = 0;
	}
	else
	{
		wri.total_exp = it->second;
	}

	std::map<int, int>::iterator it_gather = m_gathar_num_map.find(role->GetUID());
	if (it_gather == m_gathar_num_map.end())
	{
		wri.banquet_has_gather_num = 0;
	}
	else
	{
		wri.banquet_has_gather_num = it_gather->second;
	}

	wri.is_baitang = m_is_bai_tang;

	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&wri, sizeof(wri));
}

void SpecialHunyan::SendCurWeddingAllInfo(Role *role)
{
	if (NULL == role || m_cur_wedding_seq < 0 || m_cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX)
	{
		return;
	}

	WeddingYuYueInfo &yuyue_info = WorldStatus2::Instance().GetWeddingParam().yuyue_info[m_cur_wedding_seq];

	static Protocol::SCHunYanCurWeddingAllInfo hycwai;

	hycwai.marryuser_list[0].marry_uid = yuyue_info.role_id;
	hycwai.cur_wedding_seq = m_cur_wedding_seq;
	UserCacheNode *role_node = UserCacheManager::Instance().GetUserNode(yuyue_info.role_id);
	if (NULL != role_node)
	{
		role_node->GetName(hycwai.marryuser_list[0].marry_name);
		hycwai.marryuser_list[0].prof = role_node->prof;
		hycwai.marryuser_list[0].sex = role_node->sex;
		hycwai.marryuser_list[0].camp = role_node->camp;
		hycwai.marryuser_list[0].hongbao_count = m_marryuser_list[0].hongbao_count;
		hycwai.marryuser_list[0].avator_timestamp = role_node->avatar_timestamp;
	}

	hycwai.marryuser_list[1].marry_uid = yuyue_info.lover_role_id;
	UserCacheNode *lover_role_node = UserCacheManager::Instance().GetUserNode(yuyue_info.lover_role_id);
	if (NULL != lover_role_node)
	{
		lover_role_node->GetName(hycwai.marryuser_list[1].marry_name);
		hycwai.marryuser_list[1].prof = lover_role_node->prof;
		hycwai.marryuser_list[1].sex = lover_role_node->sex;
		hycwai.marryuser_list[1].camp = lover_role_node->camp;
		hycwai.marryuser_list[1].hongbao_count = m_marryuser_list[1].hongbao_count;
		hycwai.marryuser_list[1].avator_timestamp = lover_role_node->avatar_timestamp;
	}

	hycwai.wedding_index = yuyue_info.wedding_index;

	//// 遍历宾客列表，发送id给客户端
	//int count = 0;
	//auto activity_wedding = dynamic_cast<ActivityWedding *>(ActivityManager::Instance().GetActivity(ACTIVITY_TYPE_WEDDING));
	//if (!activity_wedding)
	//{
	//	return;
	//}
	//auto guest_list = activity_wedding->GetGuestListByIdx(yuyue_info.wedding_yuyue_seq);
	//for (auto uid : guest_list)
	//{
	//	hycwai.guests_uid[count] = uid;
	//	count++;
	//}

	hycwai.count = WEDDING_GUESTS_MAX_NUM;

	int length = sizeof(hycwai) - sizeof(hycwai.guests_uid[0]) * (WEDDING_GUESTS_MAX_NUM - WEDDING_GUESTS_MAX_NUM);
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char*)&hycwai, length);
}


void SpecialHunyan::SendBlessRecordInfo(Role *role)
{
	if (NULL == role)
	{
		return;
	}

	static Protocol::SCWeddingBlessingRecordInfo wbri;

	wbri.count = m_bless_record_info.record_count;
	if (wbri.count < 0 || wbri.count > WEDDING_BLESSSING_MAX_RECORD_NUM)
	{
		wbri.count = WEDDING_BLESSSING_MAX_RECORD_NUM;
	}

	memcpy(wbri.record_info_list, m_bless_record_info.bless_record_list, sizeof(wbri.record_info_list));

	int length = sizeof(wbri) - sizeof(wbri.record_info_list[0]) * (WEDDING_BLESSSING_MAX_RECORD_NUM - wbri.count);
	EngineAdapter::Instance().NetSend(role->GetNetId(), (const char *)&wbri, length);
}

int SpecialHunyan::GetCurWeddingSeq()
{
	unsigned int now = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	unsigned int zero_time = static_cast<unsigned int>(GetZeroTime(now));

	const WeddingYuYueTimeCfg &time_cfg = LOGIC_CONFIG->GetQingyuanCfg().GetWeddingYuYueTime();

	for (int i = WEDDING_YUYUE_TIME_MAX - 1; i >= 0; --i)
	{
		if (now >= zero_time + time_cfg.cfg_list[i].apply_time)
		{
			return time_cfg.cfg_list[i].seq;
		}
	}

	return -1;
}

bool SpecialHunyan::IsCanEnterHunYanSence(Role *role)
{
	if (NULL == role)
	{
		return false;
	}

	if (m_state == HUNYAN_STATE_TYPE_STANDBY)
	{
		role->NoticeNum(noticenum::NT_WEDDING_PREPARE);
		return false;
	}

	if (m_state != HUNYAN_STATE_TYPE_START)
	{
		role->NoticeNum(noticenum::NT_WEDDING_NOT_BEGIN);
		return false;
	}

	if (m_cur_wedding_seq < 0 || m_cur_wedding_seq >= WEDDING_YUYUE_TIME_MAX)
	{
		return false;
	}

	//WeddingParam &wedding_param = WorldStatus2::Instance().GetWeddingParam();

	auto *wedding_activity = static_cast<ActivityWedding *>(ActivityManager::Instance().GetActivity(ACTIVITY_TYPE_WEDDING));
	if (!wedding_activity)
	{
		return false;
	}

	return true;
}
