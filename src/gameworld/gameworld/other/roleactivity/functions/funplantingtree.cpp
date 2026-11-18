#include "other/roleactivity/roleactivity.hpp"
#include "protocal/msgactivity.hpp"
#include "global/rank/rankmanager.hpp"
#include "obj/character/role.h"
#include "obj/otherobj/gatherobj.h"
#include "world.h"
#include "scene/scene.h"
#include "scene/map.h"
#include "config/logicconfigmanager.hpp"
#include "scene/activityshadow/activityshadow.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "global/randactivity/impl/randactivityplantingtree.hpp"
#include "other/rank/rankshadow.h"
#include "item/itempool.h"
#include "other/route/mailroute.hpp"

#include "servercommon/errornum.h"
#include "servercommon/noticenum.h"
#include "servercommon/activitydef.hpp"
#include "servercommon/string/gameworldstr.h"

void RoleActivity::OnRAPlantingTreeOperaReq(int opera_type, int param1, int param2)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PLANTING_TREE))
	{
		m_role->NoticeNum(errornum::EN_RAND_ACTIVITY_NOT_OPEN);
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);

	switch (opera_type)
	{
	case Protocol::RA_PLANTING_TREE_OPERA_TYPE_RANK_INFO:
	{
		this->SendRAPlantingTreeRankInfo(param1);
	}
	break;

	case Protocol::RA_PLANTING_TREE_OPERA_TYPE_TREE_INFO:
	{
		this->SendRAPlantingTreeTreeInfo(param1, param2);
	}
	break;

	case Protocol::RA_PLANTING_TREE_OPERA_MINI_TYPE_MAP_INFO:
	{
		this->SendRAPlantingTreeMiniMapInfo(param1);
	}
	break;
	}
}

void RoleActivity::SendRAPlantingTreeRankInfo(int rank_type)
{
	static Protocol::SCPlantingTreeRankInfo ptai;

	static PersonRankItem planting_rank_list[RA_TREE_PLANTING_RANK_MAX_COUNT];
	int count = 0;

	switch (rank_type)
	{
	case PERSON_RANK_TYPE_PLANTING_TREE_PLANTING:
	{
		count = RankManager::Instance().GetPersonRank()->GetRankList(PERSON_RANK_TYPE_PLANTING_TREE_PLANTING, RA_TREE_PLANTING_RANK_MAX_COUNT, planting_rank_list);

		ptai.rank_type = PERSON_RANK_TYPE_PLANTING_TREE_PLANTING;
		ptai.opera_times = m_activity_info.ra_planting_tree_planting_times;
	}
	break;

	case PERSON_RANK_TYPE_PLANTING_TREE_WATERING:
	{
		count = RankManager::Instance().GetPersonRank()->GetRankList(PERSON_RANK_TYPE_PLANTING_TREE_WATERING, RA_TREE_PLANTING_RANK_MAX_COUNT, planting_rank_list);

		ptai.rank_type = PERSON_RANK_TYPE_PLANTING_TREE_WATERING;
		ptai.opera_times = m_activity_info.ra_planting_tree_watering_times;
	}
	break;

	default:
		break;
	}

	ptai.rank_list_count = count;

	for (int index = 0; index < count && index < RA_TREE_PLANTING_RANK_MAX_COUNT; ++index)
	{
		ptai.rank_list[index].uid = UidToInt(planting_rank_list[index].user_id);
		F_STRNCPY(ptai.rank_list[index].name, planting_rank_list[index].user_name, sizeof(GameName));
		ptai.rank_list[index].opera_items = (int)planting_rank_list[index].rank_value;
		ptai.rank_list[index].prof = planting_rank_list[index].prof;
		ptai.rank_list[index].sex = planting_rank_list[index].sex;
	}

	int send_len = sizeof(ptai) - (RA_TREE_PLANTING_RANK_MAX_COUNT - ptai.rank_list_count) * sizeof(ptai.rank_list[0]);
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ptai, send_len);
}

void RoleActivity::SendRAPlantingTreeTreeInfo(int scene_id, ObjID obj_id)
{
	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene)
	{
		return;
	}

	Obj *obj = scene->GetObj(obj_id);
	if (NULL == obj)
	{
		return;
	}

	if (Obj::OBJ_TYPE_GATHER != obj->GetObjType())
	{
		return;
	}

	GatherObj *tree = (GatherObj*)obj;
	if (tree->GatherId() != LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeGatherID())
	{
		return;
	}

	RandActivityPlantingTree *planting_tree_act = (RandActivityPlantingTree*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);
	if (NULL == planting_tree_act)
	{
		return;
	}

	const RandActivityPlantingTree::TreeInfo *tree_info = planting_tree_act->GetTreeInfo(ConvertParamToLongLong(scene->GetSceneID(), tree->GetId()));
	if (NULL == tree_info)
	{
		return;
	}

	static Protocol::SCPlantingTreeTreeInfo ptti;
	F_STRNCPY(ptti.owner_name, tree_info->owner_name, sizeof(GameName));
	ptti.vanish_time = tree_info->vanish_time;
	ptti.watering_times = tree_info->watering_times;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ptti, sizeof(ptti));
}

void RoleActivity::SendRAPlantingTreeMiniMapInfo(int scene_id)
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PLANTING_TREE))
	{
		return;
	}

	Scene *scene = World::GetInstWorld()->GetSceneManager()->GetSceneById(scene_id, 0);
	if (NULL == scene)
	{
		return;
	}

	if (!Scene::IsStaticScene(scene->GetSceneType()))
	{
		return;
	}

	static Protocol::SCPlantingTreeMiniMapInfo ptmmi;

	Axis rang_x = 0;
	Axis rang_y = 0;
	scene->GetMap()->GetArea(&rang_x, &rang_y);

	static ObjID obj_list[256] = { 0 };
	int count = scene->GetZoneMatrix()->GetObjByArea(Posi(0, 0), rang_x, rang_y, obj_list, 256);

	int tree_count = 0;
	for (int i = 0; tree_count < Protocol::SCPlantingTreeMiniMapInfo::PLANTING_TREE_MINI_MAP_MAX_TREE_COUNT && i < count; ++i)
	{
		Obj *obj = scene->GetObj(obj_list[i]);
		if (NULL != obj && Obj::OBJ_TYPE_GATHER == obj->GetObjType())
		{
			GatherObj *gather_obj = (GatherObj*)obj;
			if (LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeGatherID() == gather_obj->GatherId())
			{
				ptmmi.tree_info_list[tree_count].obj_id = obj->GetId();
				ptmmi.tree_info_list[tree_count].pos_x = obj->GetPos().x;
				ptmmi.tree_info_list[tree_count].pos_y = obj->GetPos().y;

				++tree_count;
			}
		}
	}

	if (tree_count > 0)
	{
		ptmmi.tree_count = tree_count;

		int send_len = sizeof(ptmmi) - (Protocol::SCPlantingTreeMiniMapInfo::PLANTING_TREE_MINI_MAP_MAX_TREE_COUNT - ptmmi.tree_count) * sizeof(ptmmi.tree_info_list[0]);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&ptmmi, send_len);
	}
}

bool RoleActivity::OnRAPlantingTreePlanting()
{
	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PLANTING_TREE))
	{
		if (m_role->IsInCross())
		{
			m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_NOT_SUIT_SCENE);
		}
		else
		{
			m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_ACTIVITY_NOT_BEGIN);
		}

		return false;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);

	// 检查玩家状态
	if (Role::MOVE_MODE_FLY == m_role->GetMoveMode())
	{
		m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_CANT_PLANTING);
		return false;
	}

	// 检查场景
	Scene *scene = m_role->GetScene();
	if (NULL == scene)
	{
		return false;
	}

	if (scene->GetSceneID() != LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeSceneid())
	{
		m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_NOT_SUIT_SCENE);
		return false;
	}

	RandActivityPlantingTree *planting_tree_act = (RandActivityPlantingTree*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);
	if (NULL == planting_tree_act)
	{
		return false;
	}

	// 限制个人当前种的树的数目
	const static int MAX_PLANTING_COUNT = 30;
	if (planting_tree_act->GetRolePlantingTreeCount(m_role->GetUID()) >= MAX_PLANTING_COUNT)
	{
		m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_PLANTING_COUNT_FULL);
		return false;
	}

	// 计算欲种树的坐标
	int pos_x = 0;
	int pos_y = 0;
	{
		int offset_x = 0;
		int offset_y = 0;
		static const int offset_val = 3;

		Dir dir = m_role->GetDir();
		static const float angle_45_to_redian = Dir_Max / 4;
		static const float angle_135_to_redian = Dir_Max / 4 * 3;

		if (dir >= -angle_45_to_redian && dir < angle_45_to_redian)				// 面朝右
		{
			offset_x = offset_val;
		}
		else if (dir > angle_45_to_redian && dir <= angle_135_to_redian)		// 面朝上
		{
			offset_y = offset_val;
		}
		else if (dir > angle_135_to_redian && dir <= Dir_Max)					// 面朝左
		{
			offset_x = -offset_val;
		}
		else if (dir > -Dir_Max && dir <= -angle_135_to_redian)
		{
			offset_x = -offset_val;
		}
		else if (dir > -angle_135_to_redian && dir < -angle_45_to_redian)		// 面朝下
		{
			offset_y = -offset_val;
		}

		pos_x = m_role->GetPos().x + offset_x;
		pos_y = m_role->GetPos().y + offset_y;

		// 不能种植在非法区域
		if ((!scene->GetMap()->Validate(m_role->GetObjType(), pos_x, pos_y)) || (dir != Dir_S && fabs(dir) > Dir_Max) /* _dir >= Dir_Count*/)
		{
			m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_CANT_PLANTING);
			return false;
		}
	}

	// 检查种树位置是否有已经有其它采集物了，避免重叠
	{
		static ObjID obj_list[256] = { 0 };
		const static int TREE_AOI_RANGE = 3;
		int count = scene->GetZoneMatrix()->GetObjByArea(Posi(pos_x, pos_y), TREE_AOI_RANGE, TREE_AOI_RANGE, obj_list, sizeof(obj_list) / sizeof(obj_list[0]));
		for (int i = 0; i < count; i++)
		{
			Obj *obj = scene->GetObj(obj_list[i]);
			if (NULL != obj && Obj::OBJ_TYPE_GATHER == obj->GetObjType())
			{
				m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_CANT_PLANTING);
				return false;
			}
		}
	}

	// 种下一棵树
	{
		const int watering_time_s = LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeWaterTime();

		ObjID gather_id = LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeGatherID();
		const int gather_time = watering_time_s * 1000;
		unsigned int living_time = LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeTreeLivingTime() * SECOND_PER_MIN;
		int max_watering_times = LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeMaxWateringTimes();

		GatherObj *gather_obj = new GatherObj();
		gather_obj->Init(NULL, gather_id, gather_time, 0, true, living_time, max_watering_times);
		gather_obj->SetPos(Posi(pos_x, pos_y));
		scene->AddObj(gather_obj);

		GameName owner_name; m_role->GetName(owner_name);
		planting_tree_act->OnPlantingTree(scene->GetSceneID(), gather_obj->GetId(), owner_name, m_role->GetUID());

		++m_activity_info.ra_planting_tree_planting_times;
	}

	// 刷新排行榜
	{
		m_role->GetRankShadow()->ForceSyncData();

		PersonRank *person_rank = RankManager::Instance().GetPersonRank();
		if (NULL != person_rank)
		{
			person_rank->ForceSnapshot();
		}
	}

	m_role->NoticeNum(noticenum::NT_PLANTING_TREE_PLANTING_SUCC);

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRAPlantingTreePlanting user[%d %s], scene_id[%d], pos[(%d, %d)], planting_times[%d]", m_role->GetUID(), m_role->GetName(),
		scene->GetSceneID(), pos_x, pos_y, m_activity_info.ra_planting_tree_planting_times);

	return true;
}

void RoleActivity::OnRAPlantingTreeWatering(int gather_id, ObjID obj_id)
{
	// 检查
	if (gather_id != LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeGatherID())
	{
		return;
	}

	if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PLANTING_TREE))
	{
		return;
	}

	this->CheckInitRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);

	RandActivityPlantingTree *planting_tree_act = (RandActivityPlantingTree*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);
	if (NULL == planting_tree_act)
	{
		return;
	}

	Scene *scene = m_role->GetScene();
	if (NULL == scene)
	{
		return;
	}

	if (!planting_tree_act->OnWateringTree(scene->GetSceneID(), obj_id, m_role->GetUID()))
	{
		return;
	}

	// 给予
	++m_activity_info.ra_planting_tree_watering_times;

	// 刷新排行榜
	{
		m_role->GetRankShadow()->ForceSyncData();

		PersonRank *person_rank = RankManager::Instance().GetPersonRank();
		if (NULL != person_rank)
		{
			person_rank->ForceSnapshot();
		}
	}

	m_role->NoticeNum(noticenum::NT_PLANTING_TREE_WATERING_SUCC);

	// 日志
	gamelog::g_log_roleactivity.printf(LL_INFO, "OnRAPlantingTreeWatering user[%d %s], watering_times[%d]", m_role->GetUID(), m_role->GetName(), m_activity_info.ra_planting_tree_watering_times);
}

bool RoleActivity::CanRAPlantingTreeWatering(int gather_id, int obj_id)
{
	// 浇水（采集）对象必须是树
	if (gather_id == LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeGatherID())
	{
		// 活动必须开启
		if (!ActivityShadow::Instance().IsRandActivityOpen(RAND_ACTIVITY_TYPE_PLANTING_TREE))
		{
			m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_ACTIVITY_NOT_BEGIN);
			return false;
		}

		Scene *scene = m_role->GetScene();
		if (NULL == scene)
		{
			return false;
		}

		RandActivityPlantingTree *planting_tree_act = (RandActivityPlantingTree*)RandActivityManager::Instance().ForceGetRandActivity(RAND_ACTIVITY_TYPE_PLANTING_TREE);
		if (NULL == planting_tree_act)
		{
			return false;
		}

		// 玩家对此树浇过水，则不能再浇（采集）
		if (planting_tree_act->HasRoleWateredTree(m_role->GetUID(), ConvertParamToLongLong(scene->GetSceneID(), obj_id)))
		{
			m_role->NoticeNum(errornum::EN_RA_PLANTING_TREE_CANT_WATERING);
			return false;
		}
	}

	return true;
}

void RoleActivity::RACheckPlantingTreeCanyuReward()
{
	if (m_activity_info.ra_planting_tree_planting_times <= 0 && m_activity_info.ra_planting_tree_watering_times <= 0)
	{
		return;
	}

	ItemConfigData canyu_reward = LOGIC_CONFIG->GetRandActivityCfg().GetPlantingTreeCanyuReward();

	static MailContentParam contentparam; contentparam.Reset();

	const ItemBase *reward_item_base = ITEMPOOL->GetItem(canyu_reward.item_id);
	if (NULL == reward_item_base)
	{
		return;
	}

	contentparam.item_list[0].item_id = canyu_reward.item_id;
	contentparam.item_list[0].num = canyu_reward.num;
	contentparam.item_list[0].is_bind = (canyu_reward.is_bind) ? 1 : 0;
	contentparam.item_list[0].invalid_time = reward_item_base->CalInvalidTime();

	int length = SNPRINTF(contentparam.contenttxt, sizeof(contentparam.contenttxt), gamestring::g_rand_activity_planting_tree_canyu_reward, RAND_ACTIVITY_TYPE_PLANTING_TREE);
	if (length > 0)
	{
		MailRoute::MailToUser(m_role->GetUserId(), SYSTEM_MAIL_REASON_INVALID, contentparam);

		// 发送完奖励清零活动数据
		m_activity_info.ra_planting_tree_planting_times = 0;
		m_activity_info.ra_planting_tree_watering_times = 0;

		gamelog::g_log_roleactivity.printf(LL_INFO, "RACheckPlantingTreeCanyuReward::user[%d %s], reward[%s]", m_role->GetUID(), m_role->GetName(), ItemConfigDataLog(&canyu_reward, NULL));
	}
}