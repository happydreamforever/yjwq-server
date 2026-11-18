#include "rolefbtowerdefend.hpp"
#include "protocal/msgfb.h"
#include "obj/character/role.h"
#include "engineadapter.h"
#include "config/logicconfigmanager.hpp"
#include "other/vip/vipconfig.hpp"
#include "servercommon/errornum.h"
#include "monster/monsterpool.h"
#include "other/event/eventhandler.hpp"
#include "scene/scene.h"
#include "global/team/team.hpp"
#include "npc/transmit/fbmanager.hpp"
#include "item/knapsack.h"
#include "task/newtaskmanager.h"
#include "other/vip/vip.hpp"
#include "other/rolestatus/rolestatusmanager.hpp"
#include "other/sublock/sublock.hpp"
#include "other/roleactivity/roleactivity.hpp"
#include "gameworld/friend/teaminfo.hpp"
#include "gameworld/world.h"

RoleFBTowerDefend::RoleFBTowerDefend() : m_role(NULL)
{

}

RoleFBTowerDefend::~RoleFBTowerDefend()
{

}

void RoleFBTowerDefend::Init(Role *role, const TowerDefendFBParam &param)
{
	m_role = role;
	m_td_param = param;
}

void RoleFBTowerDefend::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		m_td_param.OnResetData();
		this->SendInfo();
	}
}

void RoleFBTowerDefend::GetInitParam(TowerDefendFBParam *param)
{
	*param = m_td_param;
}

void RoleFBTowerDefend::SendInfo()
{
	Protocol::SCTowerDefendRoleInfo tdri;
	tdri.personal_join_times = m_td_param.personal_join_times;
	tdri.personal_buy_join_times = m_td_param.personal_buy_join_times;
	tdri.personal_max_pass_level = m_td_param.personal_max_pass_level;
	tdri.personal_auto_fb_free_times = m_td_param.personal_auto_fb_free_times;
	tdri.personal_item_buy_join_times = m_td_param.personal_item_buy_join_time;
	tdri.personal_last_level_star = m_td_param.personal_last_level_star;
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&tdri, sizeof(tdri));
}

bool RoleFBTowerDefend::PersonalFBCanEnter(int level)
{
	int free_join_times = LOGIC_CONFIG->GetTowerDefendConfig().GetOtherCfg().free_join_times;
	if (m_td_param.personal_join_times >= m_td_param.personal_buy_join_times + free_join_times + m_td_param.personal_item_buy_join_time)
	{
		return false;
	}

	const TowerDefendLevelCfg::ConfigItem *lvl_cfg = LOGIC_CONFIG->GetTowerDefendConfig().GetLevelCfg(level);
	if (NULL == lvl_cfg)
	{
		return false;
	}

	if (m_role->GetLevel() < lvl_cfg->role_level)
	{
		return false;
	}

	if (level > m_td_param.personal_max_pass_level + 1)
	{
		return false;
	}

	if (!m_role->GetRoleStatusManager()->CanEnterFB())
	{
		return false;
	}

	return true;
}

void RoleFBTowerDefend::PersonalFBAutoFB(int level)
{
	int free_join_times = LOGIC_CONFIG->GetTowerDefendConfig().GetOtherCfg().free_join_times;
	if (m_td_param.personal_join_times >= m_td_param.personal_buy_join_times + free_join_times + m_td_param.personal_item_buy_join_time)
	{
		return;
	}

	const TowerDefendLevelCfg::ConfigItem *lvl_cfg = LOGIC_CONFIG->GetTowerDefendConfig().GetLevelCfg(level);
	if (NULL == lvl_cfg)
	{
		return;
	}

	if (m_role->GetLevel() < lvl_cfg->role_level)
	{
		return;
	}

	if (level > m_td_param.personal_max_pass_level)
	{
		return;
	}

	if (m_role->GetSublock()->CheckHasLock())
	{
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		return;
	}

	const TowerDefendOtherCfg& other_cfg = LOGIC_CONFIG->GetTowerDefendConfig().GetOtherCfg();

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(other_cfg.auto_fb_empty_grid))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	bool is_level_free = (m_role->GetLevel() >= AUTO_FB_FREE_WITH_LEVEL);
	bool is_free = false;
	int free_autofb_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(m_role->GetVip()->GetVipLevel(), VAT_TOWERDEFEND_FB_FREE_AUTO_TIMES);

	if (!is_level_free)
	{
		if (m_td_param.personal_auto_fb_free_times < free_autofb_times)
		{
			is_free = true;
		}
		else
		{
			if (!m_role->GetKnapsack()->GetMoney()->GoldMoreThan(other_cfg.auto_cost))
			{
				m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
				return;
			}
		}
	}

	// 计算掉落
	int index_count = 0;
	int reward_coin = 0;
	int reward_exp = 0;
	int reward_yuanli = 0;
	static ItemConfigData reward_item_list[MonsterInitParam::MAX_DROP_ITEM_COUNT];
	memset(reward_item_list, 0, sizeof(reward_item_list));

	for (int i = 0; i < lvl_cfg->wave_count && i < PERSONAL_TOWERDEFEND_MAX_WAVE_PER_LEVEL; ++i)
	{
		this->AutoFbDrophelper(lvl_cfg->wave_list[i], reward_item_list, &index_count, &reward_exp, &reward_coin, &reward_yuanli);
	}

	if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(index_count))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (!is_level_free)
	{
		// 消耗
		if (!is_free)
		{
			if (m_role->GetSublock()->CheckHasLock())
			{
				return;
			}

			if (!m_role->GetKnapsack()->GetMoney()->UseGold(other_cfg.auto_cost, "TwoerDefendAutoFB"))
			{
				return;
			}
		}
		else
		{
			++m_td_param.personal_auto_fb_free_times;
		}
	}

	++m_td_param.personal_join_times;

	// 给予
	if (index_count > 0)
	{
		m_role->GetKnapsack()->PutList(index_count, reward_item_list, PUT_REASON_FB_TOWERDEFEND_TEAM);
	}

	if (reward_coin > 0)
	{
		m_role->GetKnapsack()->GetMoney()->AddCoinBind(reward_coin, "PassAutoFB_TowerDefend");
	}

	if (reward_exp > 0)
	{
		m_role->AddExp(reward_exp, "PassAutoFB_TowerDefend");
	}

	if (reward_yuanli > 0)
	{
		m_role->AddYuanli(reward_yuanli, "PassAutoFB_TowerDefend");
	}

	{
		Protocol::SCAutoFBRewardDetail afrd;
		afrd.fb_type = FBManager::FBCT_TOWERDEFEND_PERSONAL;
		afrd.reward_coin = reward_coin;
		afrd.reward_exp = reward_exp;
		afrd.reward_yuanli = reward_yuanli;
		afrd.reward_xianhun = 0;
		afrd.reserve_sh = 0;

		for (int i = 0; i < index_count && afrd.item_count < Protocol::SCAutoFBRewardDetail::REWARD_ITEM_MAX_COUNT; ++i)
		{
			afrd.item_list[afrd.item_count].item_id = reward_item_list[i].item_id;
			afrd.item_list[afrd.item_count].num = reward_item_list[i].num;
			afrd.item_list[afrd.item_count].is_bind = reward_item_list[i].is_bind;

			++afrd.item_count;
		}

		int send_len = sizeof(afrd) - sizeof(afrd.item_list[0]) * (Protocol::SCAutoFBRewardDetail::REWARD_ITEM_MAX_COUNT - afrd.item_count);
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&afrd, send_len);
	}

	this->SendInfo();

	EventHandler::Instance().OnEnterFBTowerDefendPerson(m_role, true);
	EventHandler::Instance().OnPassTowerDefendFB(m_role, lvl_cfg->level);

	m_role->GetTaskManager()->OnEnterSceneType(Scene::SCENE_TYPE_PERSONAL_TOWERDEFEND);
}

void RoleFBTowerDefend::OnPersonalFBEnter()
{
	++ m_td_param.personal_join_times;
	this->SendInfo();
}

void RoleFBTowerDefend::OnPersonalFBFinish(bool is_pass, int scene_id, int star_level)
{
	const TowerDefendLevelCfg::ConfigItem *lvl_cfg = LOGIC_CONFIG->GetTowerDefendConfig().GetLevelCfgBySceneID(scene_id);
	if (NULL != lvl_cfg)
	{
		if (is_pass)
		{
			if (m_td_param.personal_max_pass_level < lvl_cfg->level)
			{
				m_td_param.personal_last_level_star = star_level;
			}
			
			short pass_star = LOGIC_CONFIG->GetTowerDefendConfig().GetPassStar();
			if (lvl_cfg->level > m_td_param.personal_max_pass_level && star_level == pass_star)
			{

				m_td_param.personal_max_pass_level = lvl_cfg->level;
				m_td_param.personal_last_level_star = 0;

				EventHandler::Instance().OnPassTowerDefendFB(m_role, lvl_cfg->level);
			}
		}

		this->SendInfo();

		// 日志
		gamelog::g_log_fb.printf(LL_INFO, "Towerdefend::OnFinish user[%d, %s] role_level[%d], is_pass[%d], level[%d], star_level[%d]",
			m_role->GetUID(), m_role->GetName(), m_role->GetLevel(), (is_pass ? 1 : 0), lvl_cfg->level, star_level);
	}
}

void RoleFBTowerDefend::PersonalBuyJoinTimes()
{
	int can_buy_times = LOGIC_CONFIG->GetVipConfig().GetAuthParam(m_role->GetVip()->GetVipLevel(), VAT_TOWERDEFEND_FB_BUY_TIMES);
	if (m_td_param.personal_buy_join_times >= can_buy_times)
	{
		m_role->NoticeNum(errornum::EN_TOWERDEFEND_FB_BUY_LIMIT_TIMES);
		return;
	}

	if (m_role->GetSublock()->CheckHasLock())
	{
		return;
	}

	if (m_role->GetKnapsack()->IsLock())
	{
		return;
	}

	int need_gold = LOGIC_CONFIG->GetTowerDefendConfig().GetBuyJoinTimesCfg(m_td_param.personal_buy_join_times + 1);
	if (need_gold <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(need_gold, "TowerDefendBuyJoinTimes"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_role->GetRoleActivity()->AddTurntableScore(need_gold);

	++m_td_param.personal_buy_join_times;
	this->SendInfo();
}

bool RoleFBTowerDefend::PersonalItemAddJoinTimes(int times)
{
	if (times <= 0 || (m_td_param.personal_item_buy_join_time + times) >= SHRT_MAX) return false;

	m_td_param.personal_item_buy_join_time += times;

	this->SendInfo();

	return true;
}

void RoleFBTowerDefend::LeaderSetAttrType(int uid, char type)
{
	if (0 == uid) // 客户端发0的意思是查询 
	{
		this->BroadcastAttrType();
	}
	else if (type >= TEAM_TOWERDEFEND_ATTRTYPE_INVALID && type < TEAM_TOWERDEFEND_ATTRTYPE_MAX)
	{
		if (!m_role->GetTeamInfo()->InTeam())
		{
			return;
		}

		Team *team = m_role->GetTeamInfo()->GetMyTeam();
		if (NULL == team)
		{
			return;
		}

		if (!team->IsLeader(m_role->GetUserId()))
		{
			m_role->NoticeNum(errornum::EN_TEAM_TOWERDEFEND_MUST_BE_TEAM_LEADER);
			return;
		}

		if (NULL == team->GetTeamMember(IntToUid(uid)))
		{
			return;
		}

		Role *target_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(uid));
		if (NULL == target_role)
		{
			return;
		}

		target_role->GetFBTowerDefend()->SetTeamAttrType(type);
	}
}

void RoleFBTowerDefend::BroadcastAttrType()
{
	if (m_role->GetTeamInfo()->InTeam())
	{
		Team *team = m_role->GetTeamInfo()->GetMyTeam();
		if (NULL != team)
		{
			int join_user_list[MAX_TEAM_MEMBER_NUM]; memset(join_user_list, 0, sizeof(join_user_list));
			int join_user_count = team->GetMemberUidList(join_user_list, MAX_TEAM_MEMBER_NUM);

			for (int i = 0; i < join_user_count; ++i)
			{
				Role *join_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(join_user_list[i]));
				if (NULL != join_role)
				{
					static Protocol::SCTeamTowerDefendAttrType ttdat;
					ttdat.uid = join_role->GetUID();
					ttdat.attr_type = join_role->GetFBTowerDefend()->GetTeamAttrType();
					team->BroadcastToAllMember((const char *)&ttdat, sizeof(ttdat));
				}
			}
		}
	}
	else
	{
		static Protocol::SCTeamTowerDefendAttrType ttdat;
		ttdat.uid = m_role->GetUID();
		ttdat.attr_type = m_td_param.team_attrtype;
		EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&ttdat, sizeof(ttdat));
	}
}

void RoleFBTowerDefend::OnJoinTeam()
{
	m_td_param.team_attrtype = TEAM_TOWERDEFEND_ATTRTYPE_INVALID;

	this->BroadcastAttrType();
}

void RoleFBTowerDefend::OnLeaveTeam()
{
	m_td_param.team_attrtype = TEAM_TOWERDEFEND_ATTRTYPE_INVALID;

	this->BroadcastAttrType();
}

void RoleFBTowerDefend::SetTeamAttrType(char type)
{
	if (type >= TEAM_TOWERDEFEND_ATTRTYPE_INVALID && type < TEAM_TOWERDEFEND_ATTRTYPE_MAX)
	{
		m_td_param.team_attrtype = type;
	}

	this->BroadcastAttrType();
}

const TowerDefendFBParam* RoleFBTowerDefend::GetTowerDefFBParam(int level) const
{
	int free_join_times = LOGIC_CONFIG->GetTowerDefendConfig().GetOtherCfg().free_join_times;
	if (m_td_param.personal_join_times >= m_td_param.personal_buy_join_times + free_join_times + m_td_param.personal_item_buy_join_time)
	{
		return NULL;
	}

	const TowerDefendLevelCfg::ConfigItem *lvl_cfg = LOGIC_CONFIG->GetTowerDefendConfig().GetLevelCfg(level);
	if (NULL == lvl_cfg || m_role->GetLevel() < lvl_cfg->role_level) return NULL;

	if (level > m_td_param.personal_max_pass_level || m_role->GetSublock()->CheckHasLock() || m_role->GetKnapsack()->IsLock())
	{
		return NULL;
	}


	return &m_td_param;
}


void RoleFBTowerDefend::OnLogin()
{
	
}

void RoleFBTowerDefend::AutoFbDrophelper(const TowerDefendWaveCfg &wave_cfg, ItemConfigData reward_item_list[MonsterInitParam::MAX_DROP_ITEM_COUNT], 
										 int *index_count, int *reward_exp, int *reward_coin, int *reward_yuanli)
{
	if (NULL == index_count)
	{
		return;
	}

	for (int i = 0; i < TOWERDEFEND_PATH_MAX; ++i)
	{
		int monster_count = wave_cfg.monster_count_list[i];

		for (int j = 0; j < monster_count; ++j)
		{
			if (wave_cfg.monster_id_list[i] > 0)
			{
				MONSTERPOOL->GetMonsterDrop(wave_cfg.monster_id_list[i], reward_item_list, index_count, reward_exp, reward_coin, reward_yuanli);
			}
		}
	}
}

