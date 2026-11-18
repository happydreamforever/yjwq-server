#include "bossfamilyconfig.hpp"
#include <stdlib.h>
#include "engineadapter.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "scene/worldshadow/worldshadow.hpp"
#include "monster/monsterpool.h"
#include "obj/character/role.h"
#include "checkresourcecenter.hpp"
#include "scene/sceneregister/sceneregister.hpp"
#include "servercommon/errornum.h"
#include "item/itempool.h"
#include <string>
#include "scene/scene.h"
#include "scene/map.h"
#include "gameworld/monster/drop/droppool.hpp"

BossFamilyConfig::BossFamilyConfig(): m_level_suppression_cfg_count(0), m_dabao_buy_cost_count(0), m_boss_family_gather_buy_cfg_count(0)
{
}

BossFamilyConfig::~BossFamilyConfig()
{
}

bool BossFamilyConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load WorldBossBaseConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		TiXmlElement *worldboss_element = RootElement->FirstChildElement("other");
		if (NULL == worldboss_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitBossFamilyOtherCfg(worldboss_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBossFamilyOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *root_element = RootElement->FirstChildElement("level_suppression");
		if (NULL == root_element)
		{
			*err = configname + ": no [level_suppression].";
			return false;
		}

		iRet = this->InitBossLevelSuppressionCfg(root_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitBossLevelSuppressionCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// boss之家
	{
		TiXmlElement *bossfamily_element = RootElement->FirstChildElement("boss_family");
		if (NULL == bossfamily_element)
		{
			*err = configname + ": no [boss_family].";
			return false;
		}

		iRet = this->InitBossFamilyBossCfg(bossfamily_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBossFamilyBossCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 秘窟boss
	{
		TiXmlElement *miku_element = RootElement->FirstChildElement("miku_boss");
		if (NULL == miku_element)
		{
			*err = configname + ": no [miku_boss].";
			return false;
		}

		iRet = this->InitBossFamilyMikuBossCfg(miku_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBossFamilyMikuBossCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 进入条件
	{
		TiXmlElement *enter_condition_element = RootElement->FirstChildElement("enter_condition");
		if (NULL == enter_condition_element)
		{
			*err = configname + ": no [enter_condition].";
			return false;
		}

		iRet = this->InitBossFamilyEnterCfg(enter_condition_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBossFamilyEnterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 打宝购买配置
	{
		TiXmlElement *enter_dabao_element = RootElement->FirstChildElement("dabao_cost");
		if (NULL == enter_dabao_element)
		{
			*err = configname + ": no [dabao_cost].";
			return false;
		}

		iRet = this->InitDabaoBuyCostCfg(enter_dabao_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDabaoBuyCostCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 打宝boss
	{
		TiXmlElement *dabao_element = RootElement->FirstChildElement("dabao_boss");
		if (NULL == dabao_element)
		{
			*err = configname + ": no [dabao_boss].";
			return false;
		}

		iRet = this->InitDabaoBossCfg(dabao_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitDabaoBossCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 活跃boss
	{
		TiXmlElement *dabao_element = RootElement->FirstChildElement("active_boss");
		if (NULL == dabao_element)
		{
			*err = configname + ": no [active_boss].";
			return false;
		}

		iRet = this->InitActiveBossCfg(dabao_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitActiveBossCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *buy_weary_element = RootElement->FirstChildElement("miku_weary_cost");
		if (NULL == buy_weary_element)
		{
			*err = configname + ": no [miku_weary_cost].";
			return false;
		}

		iRet = this->InitMikuBuyWearyCfg(buy_weary_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMikuBuyWearyCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 秘窟小怪
	{
		TiXmlElement *mikumonster_element = RootElement->FirstChildElement("miku_monster");
		if (NULL == mikumonster_element)
		{
			*err = configname + ": no [miku_monster].";
			return false;
		}

		iRet = this->InitMikuMonsterCfg(mikumonster_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitMikuMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// boss特殊刷新
	LOAD_CONFIG("boss_special_refresh", InitBossSpecialRefreshCfg);

	// 仙戒boss
	LOAD_CONFIG("xianjie_boss_pos_cfg", InitXianjieBossCfg);

	// 仙戒boss采集配置
	LOAD_CONFIG("xianjie_boss_gather_cfg", InitXianjieBossGatherCfg);

	// 仙戒boss其他配置
	LOAD_CONFIG("xianjie_boss_other_cfg", InitXianjieBossOtherCfg);

	// 秘藏boss其他信息
	{
		TiXmlElement *mikumonster_element = RootElement->FirstChildElement("precious_boss_other");
		if (NULL == mikumonster_element)
		{
			*err = configname + ": no [precious_boss_other].";
			return false;
		}

		iRet = this->InitPreciousBossOtherCfg(mikumonster_element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitPreciousBossOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 秘藏boss信息
	{
		TiXmlElement *element = RootElement->FirstChildElement("precious_boss_monster");
		if (NULL == element)
		{
			*err = configname + ": no [precious_boss_other].";
			return false;
		}

		iRet = this->InitPreciousMonsterCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitPreciousMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 秘藏boss任务
	{
		TiXmlElement *element = RootElement->FirstChildElement("precious_boss_task");
		if (NULL == element)
		{
			*err = configname + ": no [precious_boss_task].";
			return false;
		}

		iRet = this->InitPreciousBossTaskCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitPreciousBossTaskCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 秘藏boss任务
	{
		TiXmlElement *element = RootElement->FirstChildElement("precious_boss_reward");
		if (NULL == element)
		{
			*err = configname + ": no [precious_boss_reward].";
			return false;
		}

		iRet = this->InitPreciousBossRewardCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitPreciousBossRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 秘藏boss任务
	{
		TiXmlElement *element = RootElement->FirstChildElement("precious_boss_pos");
		if (NULL == element)
		{
			*err = configname + ": no [precious_boss_pos].";
			return false;
		}

		iRet = this->InitPreciousBossPosCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitPreciousBossPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	// 跨服boss场景采集物
	//{
	//	TiXmlElement *element = RootElement->FirstChildElement("cross_bossfamily_gather");
	//	if (NULL == element)
	//	{
	//		*err = configname + ": no [cross_bossfamily_gather].";
	//		return false;
	//	}

	//	iRet = this->InitCrossBossfamilyGatherCfg(element);
	//	if (iRet)
	//	{
	//		sprintf(errinfo, "%s: InitCrossBossfamilyGatherCfg failed %d", configname.c_str(), iRet);
	//		*err = errinfo;
	//		return false;
	//	}
	//}

	// 采集购买配置
	{
		TiXmlElement *element = RootElement->FirstChildElement("boss_family_gather_buy");
		if (NULL == element)
		{
			*err = configname + ": no [boss_family_gather_buy].";
			return false;
		}

		iRet = this->InitBossFamilyGatherBuyCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitBossFamilyGatherBuyCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("active_boss_rank_reward");
		if (NULL == element)
		{
			*err = configname + ": no [active_boss_rank_reward].";
			return false;
		}

		iRet = this->InitBossHurtRankCfg(element);
		if (iRet)
		{
			sprintf(errinfo, "%s: InitBossHurtRankCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const int BossFamilyConfig::GetBossLevelSuppressionHurtIncPer(const int delta_level)
{
	if (delta_level <= 0) return 0;

	for (int i = 0; i < m_level_suppression_cfg_count && i < MAX_BOSS_LEVEL_SUPPRESSION_CFG_COUNT; ++i)
	{
		if (delta_level <= m_level_suppression_cfg_list[i].delta_level)
		{
			return m_level_suppression_cfg_list[i].hurt_inc_per;
		}
	}

	return 0;
}

const std::vector<PreciousMonsterCfg> & BossFamilyConfig::GetPreciousMonsterWorldLevelCfg()
{
	static std::vector<PreciousMonsterCfg> empty_vec;
	int world_level = WorldShadow::Instance().GetWorldLevel();
	std::vector<PreciousMonsterWorldLevelCfg>::iterator iter = m_precious_monster_world_level_cfg_vec.begin();
	for (; iter != m_precious_monster_world_level_cfg_vec.end(); ++iter)
	{
		if (world_level > iter->world_level)
		{
			continue;
		}

		return iter->world_level_cfg_vec;
	}

	return empty_vec;
}

XianjieBossCfg * BossFamilyConfig::GetXianjieBossCfgBySceneID(int scene_id)
{
	for (std::map<int, XianjieBossCfg>::iterator it = m_xianjie_boss_cfg_map.begin(); it != m_xianjie_boss_cfg_map.end(); ++it)
	{
		if (it->second.scene_id == scene_id)
		{
			return &it->second;
		}
	}

	return NULL;
}

bool BossFamilyConfig::GetXianjieGatharRandomPos(Scene *scene,  Posi curr_pos, int *get_idx, Posi *get_pos)
{
	if (NULL == scene || NULL == get_idx || NULL == get_pos)
	{
		return false;
	}

	// 位置偏移
	static Posi POS_OFFSET_LIST[] = {
		Posi(0, 0),   Posi(-1, 0),  Posi(-1, -1), Posi(0, -1),  Posi(1, -1),  Posi(1, 0),   Posi(1, 1),   Posi(0, 1),   Posi(-1, 1),
		Posi(-1, -2), Posi(0, -2),  Posi(1, -2),  Posi(2, -2),  Posi(2, -1),  Posi(2, 0),   Posi(2, 1),   Posi(2, 2),   Posi(1, 2),
		Posi(0, 2),   Posi(-1, 2),  Posi(-2, 2),  Posi(-2, 1),  Posi(-2, 0),  Posi(-2, -1), Posi(-2, -2), Posi(-2, -3), Posi(-1, -3),
		Posi(0, -3),  Posi(1, -3),  Posi(2, -3),  Posi(3, -3),  Posi(3, -2),  Posi(3, -1),  Posi(3, 0),   Posi(3, 1),   Posi(3, 2),
		Posi(3, 3),   Posi(2, 3),   Posi(1, 3),   Posi(0, 3),   Posi(-1, 3),  Posi(-2, 3),  Posi(-3, 3),  Posi(-3, 2),  Posi(-3, 1),
		Posi(-3, 0),  Posi(-3, -1), Posi(-3, -2), Posi(-3, -3), Posi(-3, -4), Posi(-2, -4), Posi(-1, -4), Posi(0, -4),  Posi(1, -4),
		Posi(2, -4),  Posi(3, -4),  Posi(4, -4),  Posi(4, -3),  Posi(4, -2),  Posi(4, -1),  Posi(4, 0),   Posi(4, 1),   Posi(4, 2),
		Posi(4, 3),   Posi(4, 4),   Posi(3, 4),   Posi(2, 4),   Posi(1, 4),   Posi(0, 4),   Posi(-1, 4),  Posi(-2, 4),  Posi(-3, 4),
		Posi(-4, 4),  Posi(-4, 3),  Posi(-4, 2),  Posi(-4, 1),  Posi(-4, 0),  Posi(-4, -1), Posi(-4, -2), Posi(-4, 3),  Posi(-4, -4)
	};

	static int MAX_POS_COUNT = sizeof(POS_OFFSET_LIST) / sizeof(POS_OFFSET_LIST[0]);

	static bool is_init = false;
	if (!is_init)
	{
		is_init = true;
		for (int i = 0; i < MAX_POS_COUNT; i++)
		{
			POS_OFFSET_LIST[i].x *= 14;
			POS_OFFSET_LIST[i].y *= 14;
		}
	}

	// 最多32次，找到一个有效位置
	for (int i = 0; i < 32; i++)
	{
		*get_idx = (*get_idx) % MAX_POS_COUNT;
		get_pos->x = curr_pos.x + POS_OFFSET_LIST[*get_idx].x;
		get_pos->y = curr_pos.y + POS_OFFSET_LIST[*get_idx].y;
		(*get_idx)++;

		if (scene->GetMap()->Validate(Obj::OBJ_TYPE_ROLE, get_pos->x, get_pos->y))
		{
			break;
		}
	}

	return true;
}

const std::map<int, PreciousBossRewardCfg> & BossFamilyConfig::GetPreciousBossRewardCfg(int level)
{
	static std::map<int, PreciousBossRewardCfg> empty_map;
	std::vector<PreciousBossRewardLevelCfg>::iterator iter = m_precious_boss_reward_level_cfg_vec.begin();
	for (; iter != m_precious_boss_reward_level_cfg_vec.end(); ++iter)
	{
		if (level > iter->level)
		{
			continue;
		}

		return iter->reward_cfg_map;
	}

	return empty_map;
}

const BossFamilyBossInfoCfg * BossFamilyConfig::GetBossFamilyBossInfo(int boss_id)
{
	std::map<int, BossFamilyBossInfoCfg>::const_iterator it = m_bossfamily_boss_map.find(boss_id);
	if(it != m_bossfamily_boss_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const BossFamilyMikuBossInfoCfg * BossFamilyConfig::GetMikuBossInfo(int boss_id)
{
	std::map<int, BossFamilyMikuBossInfoCfg>::const_iterator it = m_miku_boss_map.find(boss_id);
	if(it != m_miku_boss_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const BossFamilyEnterConditionCfg * BossFamilyConfig::GetEnterConditionInfo(Role *role, int scene_id)
{
	if (NULL == role) return NULL;

	std::map<int, BossFamilyEnterConditionCfg>::const_iterator it = m_enter_conditon_map.find(scene_id);
	if(it != m_enter_conditon_map.end())
	{
		if (role->GetLevel() < it->second.min_lv)
		{
			role->NoticeNum(errornum::EN_SCENE_TRANSPORT_LEVEL_LIMIT);
			return NULL;
		}

		return &it->second;
	}

	return NULL;
}

int BossFamilyConfig::GetDabaoBossBuyCountCost(int today_buy_count)
{
	for (int i = m_dabao_buy_cost_count - 1; i >= 0 && i < MAX_DABAO_BUY_COST_COUNT; i--)
	{
		if (today_buy_count >= m_dabao_buy_cost_list[i].times)
		{
			return m_dabao_buy_cost_list[i].cost_gold;
		}
	}

	return 0;
}

const DabaoBossInfoCfg * BossFamilyConfig::GetDabaoBossInfo(int boss_id)
{
	std::map<int, DabaoBossInfoCfg>::const_iterator it = m_dabao_boss_map.find(boss_id);
	if(it != m_dabao_boss_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const ActiveBossInfoCfg * BossFamilyConfig::GetActiveBossInfo(int boss_id)
{
	std::map<int, ActiveBossInfoCfg>::const_iterator it = m_active_boss_map.find(boss_id);
	if(it != m_active_boss_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const MikuMonsterInfoCfg * BossFamilyConfig::GetMikuMonsterInfo(int monster_id)
{
	std::map<int, MikuMonsterInfoCfg>::const_iterator it = m_miku_monster_map.find(monster_id);
	if (it != m_miku_monster_map.end())
	{
		return &it->second;
	}

	return NULL;
}

int BossFamilyConfig::GetMikuBuyTimesCost(int buy_times)
{
	std::map<int, int>::iterator iter = m_miku_buy_weary_cost_map.find(buy_times);
	if (iter != m_miku_buy_weary_cost_map.end())
	{
		return iter->second;
	}
	return 0;
}

const PreciousBossTaskCfg * BossFamilyConfig::GetPreciousBossTaskCfg(int task_param)
{
	std::map<int, PreciousBossTaskCfg>::iterator iter = m_precious_boss_task_cfg_map.find(task_param);
	if (iter != m_precious_boss_task_cfg_map.end())
	{
		return &(iter->second);
	}

	return NULL;
}

const CrossBossFamilyGatherCfg * BossFamilyConfig::GetCrossBossFamilyGatherCfg(int gather_id)
{
	auto it = m_cross_bossfamily_gather_cfg_map.find(gather_id);
	if (it != m_cross_bossfamily_gather_cfg_map.end())
	{
		return &(it->second);
	}

	return nullptr;
}

const BossFamilyGatherBuyCfg * BossFamilyConfig::GetBossFamilyGatherBuyCfg(int buy_times)
{
	for (int i = 0; i < m_boss_family_gather_buy_cfg_count && i < MAX_BOSS_FAMILY_GATHER_BUY_CFG_COUNT; ++i)
	{
		if (buy_times <= m_boss_family_gather_buy_cfg_list[i].buy_times)
		{
			return &m_boss_family_gather_buy_cfg_list[i];
		}
	}

	return nullptr;
}

const BossFamilyBossHurtRankCfg::RankItem * BossFamilyConfig::GetBossHurtRankCfg(int monster_id, int rank)
{
	BossFamilyBossHurtRankCfgMapIt it = m_boss_hurt_rank_cfg_map.find(monster_id);
	if (it != m_boss_hurt_rank_cfg_map.end())
	{
		BossFamilyBossHurtRankCfg &hurt_rank_cfg = it->second;

		for (int j = 0; j < hurt_rank_cfg.rank_cfg_count && j < MAX_BOSS_FAMILY_BOSS_RANK_CFG_COUNT; ++j)
		{
			if (rank <= hurt_rank_cfg.rank_item_list[j].rank)
			{
				return &hurt_rank_cfg.rank_item_list[j];
			}
		}
	}

	return nullptr;
}

int BossFamilyConfig::InitBossFamilyOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "refresh_interval", m_other_cfg.refresh_interval) || m_other_cfg.refresh_interval < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "weary_upper_limit", m_other_cfg.weary_upper_limit) || m_other_cfg.weary_upper_limit < 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "kill_add_weary", m_other_cfg.kill_add_weary) || m_other_cfg.kill_add_weary < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "dabao_free_times", m_other_cfg.dabao_free_times) || m_other_cfg.dabao_free_times < 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "max_value", m_other_cfg.max_value) || m_other_cfg.max_value < 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "kill_boss_value", m_other_cfg.kill_boss_value) || m_other_cfg.kill_boss_value < 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement, "kill_monster_value", m_other_cfg.kill_monster_value) || m_other_cfg.kill_monster_value < 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "leave_scene_id", m_other_cfg.leave_scene_id) || m_other_cfg.leave_scene_id < 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "leave_pos_x", m_other_cfg.leave_pos.x) || m_other_cfg.leave_pos.x < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "leave_pos_y", m_other_cfg.leave_pos.y) || m_other_cfg.leave_pos.y < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "dabao_kick_delay_time", m_other_cfg.dabao_kick_delay_time) || m_other_cfg.dabao_kick_delay_time < 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "active_kick_delay_time", m_other_cfg.active_kick_delay_time) || m_other_cfg.active_kick_delay_time < 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "active_max_weary", m_other_cfg.active_max_weary) || m_other_cfg.active_max_weary < 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "buy_give_weary", m_other_cfg.buy_give_weary) || m_other_cfg.buy_give_weary < 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "weary_card_id", m_other_cfg.weary_card_id) || NULL == ITEMPOOL->GetItem(m_other_cfg.weary_card_id))
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "boss_family_daily_free_gather_times", m_other_cfg.boss_family_daily_free_gather_times) || m_other_cfg.boss_family_daily_free_gather_times < 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "boss_family_gather_time", m_other_cfg.boss_family_gather_gather_time) || m_other_cfg.boss_family_gather_gather_time <= 0)
	{
		return -18;
	}

	if (!GetSubNodeValue(dataElement, "boss_family_gather_exist_time", m_other_cfg.boss_family_gather_exist_time) || m_other_cfg.boss_family_gather_exist_time <= 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "boss_family_gather_drop_ratio", m_other_cfg.boss_family_gather_drop_prob_ratio) || m_other_cfg.boss_family_gather_drop_prob_ratio <= 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "miku_boss_reward_times_limit", m_other_cfg.miku_boss_join_reward_times_limit) || m_other_cfg.miku_boss_join_reward_times_limit <= 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "miku_boss_join_reward_drop_prob_ratio", m_other_cfg.miku_boss_join_reward_drop_prob_ratio) || m_other_cfg.miku_boss_join_reward_drop_prob_ratio <= 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "boss_family_gather_max_times", m_other_cfg.boss_family_gather_max_times) || m_other_cfg.boss_family_gather_max_times <= 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "shield_continue_time", m_other_cfg.shield_continue_time) || m_other_cfg.shield_continue_time <= 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "shield_effective_times", m_other_cfg.shield_effective_times) || m_other_cfg.shield_effective_times <= 0)
	{
		return -25;
	}

	if (!GetSubNodeValue(dataElement, "shield_fix_hurt", m_other_cfg.shield_fix_hurt) || m_other_cfg.shield_fix_hurt <= 0)
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "first_trigger_hudun_hp_per", m_other_cfg.first_trigger_hudun_hp_per) || m_other_cfg.first_trigger_hudun_hp_per <= 0)
	{
		return -27;
	}

	if (!GetSubNodeValue(dataElement, "second_trigger_hudun_hp_per", m_other_cfg.second_trigger_hudun_hp_per) || m_other_cfg.second_trigger_hudun_hp_per <= 0)
	{
		return -28;
	}

	return 0;
}

int BossFamilyConfig::InitBossLevelSuppressionCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_delta_level = 0;
	m_level_suppression_cfg_count = 0;
	
	while (NULL != dataElement)
	{
		if (m_level_suppression_cfg_count >= MAX_BOSS_LEVEL_SUPPRESSION_CFG_COUNT)
		{
			return -100;
		}

		BossLevelSuppressionCfg &level_suppression_cfg = m_level_suppression_cfg_list[m_level_suppression_cfg_count];

		if (!GetSubNodeValue(dataElement, "delta_level", level_suppression_cfg.delta_level) || level_suppression_cfg.delta_level <= last_delta_level)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "hurt_inc_per", level_suppression_cfg.hurt_inc_per) || level_suppression_cfg.hurt_inc_per < 0)
		{
			return -2;
		}

		++m_level_suppression_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitBossFamilyBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_family_boss_scene_id_set.clear();
	while (NULL != dataElement)
	{
		BossFamilyBossInfoCfg cfg;

		if (!GetSubNodeValue(dataElement, "bossID", cfg.bossID) || cfg.bossID <= 0 || NULL == MONSTERPOOL->GetMonsterParam(cfg.bossID))
		{
			return -1;
		}

		std::map<int, BossFamilyBossInfoCfg>::iterator iter = m_bossfamily_boss_map.find(cfg.bossID);	// 没有重复的BOSSID
		if (m_bossfamily_boss_map.end() != iter)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0 || !Scene::IsBossFamilyScene(cfg.scene_id))
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);
		m_family_boss_scene_id_set.insert(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "born_x", cfg.born_pos.x) || cfg.born_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "born_y", cfg.born_pos.y) || cfg.born_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", cfg.refresh_interval) || cfg.refresh_interval < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "is_cross", cfg.is_cross_boss) || cfg.is_cross_boss < 0)
		{
			return -7;
		}

		GetSubNodeValue(dataElement, "tombstone_gather_id", cfg.tombstone_gather_id);

		m_bossfamily_boss_map[cfg.bossID] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitBossFamilyMikuBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_miku_boss_scene_id_set.clear();
	while (NULL != dataElement)
	{
		BossFamilyMikuBossInfoCfg cfg;

		if (!GetSubNodeValue(dataElement, "bossID", cfg.bossID) || cfg.bossID <= 0 || NULL == MONSTERPOOL->GetMonsterParam(cfg.bossID))
		{
			return -1;
		}

		std::map<int, BossFamilyMikuBossInfoCfg>::iterator iter = m_miku_boss_map.find(cfg.bossID);	// 没有重复的BOSSID
		if (m_miku_boss_map.end() != iter)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0 || !Scene::IsBossDongKuScene(cfg.scene_id))
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);
		m_miku_boss_scene_id_set.insert(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "born_x", cfg.born_pos.x) || cfg.born_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "born_y", cfg.born_pos.y) || cfg.born_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", cfg.refresh_interval) || cfg.refresh_interval < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "is_cross", cfg.is_cross_boss) || cfg.is_cross_boss < 0)
		{
			return -7;
		}

		m_miku_boss_map[cfg.bossID] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitBossFamilyEnterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		BossFamilyEnterConditionCfg cfg;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -1;
		}

		std::map<int, BossFamilyEnterConditionCfg>::iterator iter = m_enter_conditon_map.find(cfg.scene_id);	
		if (m_enter_conditon_map.end() != iter)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "free_vip_level", cfg.free_vip_level) || cfg.free_vip_level < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "enter_x", cfg.enter_pos.x) || cfg.enter_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "enter_y", cfg.enter_pos.y) || cfg.enter_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "need_item_id", cfg.need_item_id) || cfg.need_item_id < 0)
		{
			return -6;
		}

		if (cfg.need_item_id != 0 && NULL == ITEMPOOL->GetItem(cfg.need_item_id))
		{
			return -100001;
		}

		if (!GetSubNodeValue(dataElement, "need_item_num", cfg.need_item_num) || cfg.need_item_num < 0 )
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "cost_gold", cfg.cost_gold) || cfg.cost_gold < 0 )
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "min_lv", cfg.min_lv) || cfg.min_lv < 0 )
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "max_lv", cfg.max_lv) || cfg.max_lv < 0 )
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "vip_min", cfg.min_vip_lv) || cfg.min_vip_lv < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "vip_max", cfg.max_vip_lv) || cfg.max_vip_lv < 0)
		{
			return -12;
		}

		m_enter_conditon_map[cfg.scene_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitDabaoBuyCostCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_dabao_buy_cost_count = 0;

	while (NULL != dataElement)
	{
		if (m_dabao_buy_cost_count >= MAX_DABAO_BUY_COST_COUNT)
		{
			return -100;
		}

		DabaoBuyCostCfg &cfg = m_dabao_buy_cost_list[m_dabao_buy_cost_count];

		if (!GetSubNodeValue(dataElement, "times", cfg.times) || cfg.times < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "cost_gold", cfg.cost_gold) || cfg.cost_gold <= 0)
		{
			return -2;
		}

		m_dabao_buy_cost_count++;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitDabaoBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_dabao_boss_scene_id_set.clear();
	while (NULL != dataElement)
	{
		DabaoBossInfoCfg cfg;

		if (!GetSubNodeValue(dataElement, "bossID", cfg.bossID) || cfg.bossID <= 0 || NULL == MONSTERPOOL->GetMonsterParam(cfg.bossID))
		{
			return -1;
		}

		std::map<int, DabaoBossInfoCfg>::iterator iter = m_dabao_boss_map.find(cfg.bossID);	// 没有重复的BOSSID
		if (m_dabao_boss_map.end() != iter)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0 || !Scene::IsDabaoBossScene(cfg.scene_id))
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);
		m_dabao_boss_scene_id_set.insert(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "born_x", cfg.born_pos.x) || cfg.born_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "born_y", cfg.born_pos.y) || cfg.born_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "start_refresh_time", cfg.start_refresh_time) || cfg.start_refresh_time < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "end_refresh_time", cfg.end_refresh_time) || cfg.end_refresh_time < 0 || cfg.end_refresh_time <= cfg.start_refresh_time)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", cfg.refresh_interval) || cfg.refresh_interval <= 0)
		{
			return -8;
		}

		m_dabao_boss_map[cfg.bossID] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitActiveBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_active_boss_scene_id_set.clear();
	while (NULL != dataElement)
	{
		ActiveBossInfoCfg cfg;

		if (!GetSubNodeValue(dataElement, "bossID", cfg.bossID) || cfg.bossID <= 0 || NULL == MONSTERPOOL->GetMonsterParam(cfg.bossID))
		{
			return -1;
		}

		std::map<int, ActiveBossInfoCfg>::iterator iter = m_active_boss_map.find(cfg.bossID);	// 没有重复的BOSSID
		if (m_active_boss_map.end() != iter)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0 || !Scene::IsActiveBossScene(cfg.scene_id))
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);
		m_active_boss_scene_id_set.insert(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "born_x", cfg.born_pos.x) || cfg.born_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "born_y", cfg.born_pos.y) || cfg.born_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "add_weary", cfg.add_weary) || cfg.add_weary < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", cfg.refresh_interval) || cfg.refresh_interval <= 0)
		{
			return -7;
		}

		m_active_boss_map[cfg.bossID] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitMikuBuyWearyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	m_miku_buy_weary_cost_map.clear();
	while (NULL != dataElement)
	{
		int buy_times = 0;
		if (!GetSubNodeValue(dataElement, "buy_times", buy_times) || m_miku_buy_weary_cost_map.find(buy_times) != m_miku_buy_weary_cost_map.end())
		{
			return -1;
		}
		
		int cost = 0;
		if (!GetSubNodeValue(dataElement, "cost", cost) || cost <= 0)
		{
			return -2;
		}

		m_miku_buy_weary_cost_map[buy_times] = cost;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitMikuMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		MikuMonsterInfoCfg cfg;

		if (!GetSubNodeValue(dataElement, "monster_id", cfg.monster_id) || cfg.monster_id <= 0 || NULL == MONSTERPOOL->GetMonsterParam(cfg.monster_id))
		{
			return -1;
		}

		std::map<int, MikuMonsterInfoCfg>::iterator iter = m_miku_monster_map.find(cfg.monster_id);	// 没有重复的Monster
		if (m_miku_monster_map.end() != iter)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0 || !Scene::IsBossDongKuScene(cfg.scene_id))
		{
			return -3;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		if (!GetSubNodeValue(dataElement, "born_x", cfg.born_pos.x) || cfg.born_pos.x < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "born_y", cfg.born_pos.y) || cfg.born_pos.y < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "start_refresh_time", cfg.start_refresh_time) || cfg.start_refresh_time < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "end_refresh_time", cfg.end_refresh_time) || cfg.end_refresh_time < 0 || cfg.end_refresh_time <= cfg.start_refresh_time)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", cfg.refresh_interval) || cfg.refresh_interval <= 0)
		{
			return -8;
		}

		m_miku_monster_map[cfg.monster_id] = cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitBossSpecialRefreshCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int boss_id;
		if (!GetSubNodeValue(dataElement, "boss_id", boss_id) || boss_id <= 0)
		{
			return -1;
		}

		BossSpecialRefreshCfg &cfg = m_boss_special_refresh_cfg_map[boss_id];
		cfg.boss_id = boss_id;

		if (!GetSubNodeValue(dataElement, "min_role_level", cfg.min_role_level) || cfg.min_role_level <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "max_role_level", cfg.max_role_level) || cfg.max_role_level < cfg.min_role_level)
		{
			return -3;
		}

		if (cfg.item_count >= BossSpecialRefreshCfg::ITEM_COUNT_MAX)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "role_num", cfg.item_list[cfg.item_count].role_num) || cfg.item_list[cfg.item_count].role_num <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "flush_time_s", cfg.item_list[cfg.item_count].flush_time_s) || cfg.item_list[cfg.item_count].flush_time_s <= 0)
		{
			return -6;
		}

		cfg.item_count++;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitXianjieBossCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int boss_id = 0;
		if (!GetSubNodeValue(dataElement, "boss_id", boss_id) || boss_id <= 0)
		{
			return -1;
		}

		XianjieBossCfg &cfg = m_xianjie_boss_cfg_map[boss_id];
		cfg.boss_id = boss_id;

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id) || cfg.scene_id <= 0)
		{
			return -2;
		}

		Posi pos(0, 0);

		char temp_str[64] = { 0 };

		for (int i = 1; i <= XianjieBossCfg::XIANJIE_BOSS_POS_LIST_LEN; i++)
		{
			sprintf(temp_str, "pos_x%d", i);

			if (!GetSubNodeValue(dataElement, temp_str, pos.x) || pos.x < 0)
			{
				return -3;
			}

			sprintf(temp_str, "pos_y%d", i);
			if (!GetSubNodeValue(dataElement, temp_str, pos.y) || pos.y < 0)
			{
				return -4;
			}

			if (pos.x != 0 || pos.y != 0)
			{
				cfg.randompos_list.push_back(pos);
				cfg.valid_pos_count++;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitXianjieBossGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int boss_id = 0;
		if (!GetSubNodeValue(dataElement, "boss_id", boss_id) || boss_id <= 0)
		{
			return -1;
		}

		XianjieBossCfg &cfg = m_xianjie_boss_cfg_map[boss_id];

		{ 
			if (!GetSubNodeValue(dataElement, "gold_box_gather_id", cfg.gold_box_gather_id) || cfg.gold_box_gather_id <= 0)
			{
				return -2;
			}

			if (!GetSubNodeValue(dataElement, "gold_box_num", cfg.gold_box_num) || cfg.gold_box_num <= 0)
			{
				return -3;
			}

			TiXmlElement *gold_item_element = dataElement->FirstChildElement("gold_box_reward");
			if (NULL == gold_item_element)
			{
				return -4;
			}

			if (!cfg.gold_box_reward.ReadConfig(gold_item_element))
			{
				return -5;
			}
		}

		{
			if (!GetSubNodeValue(dataElement, "wood_box_gather_id", cfg.wood_box_gather_id) || cfg.wood_box_gather_id <= 0)
			{
				return -6;
			}

			if (!GetSubNodeValue(dataElement, "wood_box_num", cfg.wood_box_num) || cfg.wood_box_num <= 0)
			{
				return -7;
			}

			TiXmlElement *wood_item_element = dataElement->FirstChildElement("wood_box_reward");
			if (NULL == wood_item_element)
			{
				return -8;
			}

			if (!cfg.wood_box_reward.ReadConfig(wood_item_element))
			{
				return -9;
			}
		}

		if (!GetSubNodeValue(dataElement, "box_drop_rads", cfg.box_drop_rads) || cfg.box_drop_rads <= 0)
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitXianjieBossOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "refresh_time", m_xianjie_other_cfg.refresh_interval) || m_xianjie_other_cfg.refresh_interval <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "begin_time", m_xianjie_other_cfg.start_refresh_time) || m_xianjie_other_cfg.start_refresh_time <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "end_time", m_xianjie_other_cfg.end_refresh_time) || m_xianjie_other_cfg.end_refresh_time <= 0 || 
		m_xianjie_other_cfg.end_refresh_time <= m_xianjie_other_cfg.start_refresh_time)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "role_reward_limit", m_xianjie_other_cfg.role_reward_limit) || m_xianjie_other_cfg.role_reward_limit <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "gold_box_gather_time", m_xianjie_other_cfg.gold_box_gather_time) || m_xianjie_other_cfg.gold_box_gather_time <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "wood_box_gather_time", m_xianjie_other_cfg.wood_box_gather_time) || m_xianjie_other_cfg.wood_box_gather_time <= 0)
	{
		return -6;
	}

	TiXmlElement *join_item_element = dataElement->FirstChildElement("join_reward");
	if (NULL == join_item_element)
	{
		return -7;
	}
	if (!m_xianjie_other_cfg.join_reward.ReadConfig(join_item_element))
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "total_box_num_limit", m_xianjie_other_cfg.total_box_num_limit) || m_xianjie_other_cfg.total_box_num_limit <= 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "drop_box_num_one_role", m_xianjie_other_cfg.drop_box_num_one_role) || m_xianjie_other_cfg.drop_box_num_one_role <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "gold_box_num_per", m_xianjie_other_cfg.gold_box_num_per) || m_xianjie_other_cfg.gold_box_num_per <= 0 || m_xianjie_other_cfg.gold_box_num_per > 100)
	{
		return -11;
	}

	return 0;
}

int BossFamilyConfig::InitPreciousBossOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	if (!GetSubNodeValue(dataElement, "precious_boss_limit_level", m_precious_boss_other_cfg.precious_boss_limit_level) || m_precious_boss_other_cfg.precious_boss_limit_level <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "precious_boss_scene_id", m_precious_boss_other_cfg.precious_boss_scene_id) || m_precious_boss_other_cfg.precious_boss_scene_id <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "team_member_reward_precent", m_precious_boss_other_cfg.team_member_reward_precent) || m_precious_boss_other_cfg.team_member_reward_precent < 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "boss_type_count", m_precious_boss_other_cfg.boss_type_count) || m_precious_boss_other_cfg.boss_type_count <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "monster_type_count", m_precious_boss_other_cfg.monster_type_count) || m_precious_boss_other_cfg.monster_type_count <= 0)
	{
		return -5;
	}

	if (!GetSubNodeValue(dataElement, "gather_refresh_interval", m_precious_boss_other_cfg.gather_refresh_interval) || m_precious_boss_other_cfg.gather_refresh_interval <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(dataElement, "gather_id", m_precious_boss_other_cfg.gather_id) || m_precious_boss_other_cfg.gather_id <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "gather_cost_time", m_precious_boss_other_cfg.gather_cost_time) || m_precious_boss_other_cfg.gather_cost_time <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "gather_pos_start_seq", m_precious_boss_other_cfg.gather_pos_start_seq) || m_precious_boss_other_cfg.gather_pos_start_seq < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "gather_pos_end_seq", m_precious_boss_other_cfg.gather_pos_end_seq) || m_precious_boss_other_cfg.gather_pos_end_seq < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "monster_pos_start_seq", m_precious_boss_other_cfg.monster_pos_start_seq) || m_precious_boss_other_cfg.monster_pos_start_seq < 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "monster_pos_end_seq", m_precious_boss_other_cfg.monster_pos_end_seq) || m_precious_boss_other_cfg.monster_pos_end_seq < 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "boss_pos_start_seq", m_precious_boss_other_cfg.boss_pos_start_seq) || m_precious_boss_other_cfg.boss_pos_start_seq < 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "boss_pos_end_seq", m_precious_boss_other_cfg.boss_pos_end_seq) || m_precious_boss_other_cfg.boss_pos_end_seq < 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "forbid_pk_pos_x", m_precious_boss_other_cfg.forbid_pk_pos.x) || m_precious_boss_other_cfg.forbid_pk_pos.x <= 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "forbid_pk_pos_y", m_precious_boss_other_cfg.forbid_pk_pos.y) || m_precious_boss_other_cfg.forbid_pk_pos.y <= 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "forbid_pk_radius", m_precious_boss_other_cfg.forbid_pk_radius) || m_precious_boss_other_cfg.forbid_pk_radius <= 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(dataElement, "gather_num", m_precious_boss_other_cfg.gather_num) || m_precious_boss_other_cfg.gather_num <= 0)
	{
		return -18;
	}

	if (!GetSubNodeValue(dataElement, "skip_task_consume", m_precious_boss_other_cfg.skip_task_consume) || m_precious_boss_other_cfg.skip_task_consume <= 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "skip_task_limit_level", m_precious_boss_other_cfg.skip_task_limit_level) || m_precious_boss_other_cfg.skip_task_limit_level <= 0)
	{
		return -20;
	}

	return 0;
}

int BossFamilyConfig::InitPreciousMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_world_level = 0;
	int stage = 0;

	while (NULL != dataElement)
	{
		PreciousMonsterWorldLevelCfg level_cfg;
		PreciousMonsterCfg monster_cfg;

		if (!GetSubNodeValue(dataElement, "world_level", level_cfg.world_level) || level_cfg.world_level <= 0)
		{
			return -1;
		}

		if (last_world_level != level_cfg.world_level)
		{
			last_world_level = level_cfg.world_level;
			++stage;
		}

		if (last_world_level > level_cfg.world_level)
		{
			return -100;
		}

		if (!GetSubNodeValue(dataElement, "monster_type", monster_cfg.monster_type) || monster_cfg.monster_type < PreciousMonsterCfg::PRECIOUS_MONSTER_TYPE_BOSS
			|| monster_cfg.monster_type >= PreciousMonsterCfg::PRECIOUS_MONSTER_TYPE_MAX_TYPE)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "monster_id", monster_cfg.monster_id) || monster_cfg.monster_id <= 0 || NULL == MONSTERPOOL->GetMonsterParam(monster_cfg.monster_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "seq", monster_cfg.seq) || monster_cfg.seq < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", monster_cfg.refresh_interval) || monster_cfg.refresh_interval <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "refresh_max_count", monster_cfg.refresh_max_count) || monster_cfg.refresh_max_count <= 0)
		{
			return -6;
		}
		
		int size = static_cast<int>(m_precious_monster_world_level_cfg_vec.size());
		if (stage > size)
		{
			m_precious_monster_world_level_cfg_vec.push_back(level_cfg);
		}

		m_precious_monster_world_level_cfg_vec[m_precious_monster_world_level_cfg_vec.size() - 1].world_level_cfg_vec.push_back(monster_cfg);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitPreciousBossTaskCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		PreciousBossTaskCfg task_cfg;

		if (!GetSubNodeValue(dataElement, "task_id", task_cfg.task_id) || task_cfg.task_id < 0)
		{
			return -1000;
		}
		
		if (!GetSubNodeValue(dataElement, "task_type", task_cfg.task_type) || task_cfg.task_type < PreciousBossTaskCfg::PRECIOUS_BOSS_TASK_TYPE_BOSS
			|| task_cfg.task_type >= PreciousBossTaskCfg::PRECIOUS_BOSS_TASK_TYPE_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "task_condition", task_cfg.task_condition) || task_cfg.task_condition <= 0)
		{
			return -2;
		}
		
		if (m_precious_boss_task_cfg_map.find(task_cfg.task_type) == m_precious_boss_task_cfg_map.end())
		{
			m_precious_boss_task_cfg_map[task_cfg.task_type] = task_cfg;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitPreciousBossRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	int last_level = 0;
	int stage = 0;

	while (NULL != dataElement)
	{
		PreciousBossRewardLevelCfg level_cfg;
		PreciousBossRewardCfg reward_cfg;

		if (!GetSubNodeValue(dataElement, "level", level_cfg.level) || level_cfg.level <= 0)
		{
			return -1;
		}

		if (last_level != level_cfg.level)
		{
			last_level = level_cfg.level;
			++stage;
		}

		if (last_level > level_cfg.level)
		{
			return -100;
		}

		if (!GetSubNodeValue(dataElement, "reward_type", reward_cfg.reward_type) || reward_cfg.reward_type < PreciousBossRewardCfg::PRECIOUS_BOSS_REWARD_TYPE_TASK
			|| reward_cfg.reward_type >= PreciousBossRewardCfg::PRECIOUS_BOSS_REWARD_TYPE_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "reward_param", reward_cfg.reward_param) || reward_cfg.reward_param < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "reward_score", reward_cfg.reward_score) || reward_cfg.reward_score < 0)
		{
			return -4;
		}

		int size = static_cast<int>(m_precious_boss_reward_level_cfg_vec.size());
		if (stage > size)
		{
			m_precious_boss_reward_level_cfg_vec.push_back(level_cfg);
		}

		m_precious_boss_reward_level_cfg_vec[m_precious_boss_reward_level_cfg_vec.size() - 1].reward_cfg_map[reward_cfg.reward_param] = reward_cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitPreciousBossPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		PreciousBossRefreshPosCfg pos_cfg;

		if (!GetSubNodeValue(dataElement, "pos_type", pos_cfg.pos_type) || pos_cfg.pos_type < PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_BOSS
			|| pos_cfg.pos_type >= PreciousBossRefreshPosCfg::PRECIOUS_BOSS_POS_TYPE_MAX)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", pos_cfg.pos.x) || pos_cfg.pos.x < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", pos_cfg.pos.y) || pos_cfg.pos.y <= 0)
		{
			return -3;
		}
		
		std::vector<Posi> &pos_vec = m_precious_boss_pos_cfg[pos_cfg.pos_type];
		pos_vec.push_back(pos_cfg.pos);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitBossFamilyGatherBuyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");

	if (nullptr == data_element)
	{
		return -1000;
	}

	int last_buy_times = 0;
	m_boss_family_gather_buy_cfg_count = 0;

	while (nullptr != data_element)
	{
		if (m_boss_family_gather_buy_cfg_count >= MAX_BOSS_FAMILY_GATHER_BUY_CFG_COUNT)
		{
			return -100;
		}

		BossFamilyGatherBuyCfg &buy_cfg = m_boss_family_gather_buy_cfg_list[m_boss_family_gather_buy_cfg_count];

		if (!GetSubNodeValue(data_element, "buy_times", buy_cfg.buy_times) || buy_cfg.buy_times <= last_buy_times)
		{
			return -1;
		}
		last_buy_times = buy_cfg.buy_times;

		if (!GetSubNodeValue(data_element, "need_gold", buy_cfg.need_gold) || buy_cfg.need_gold <= 0)
		{
			return -2;
		}

		++m_boss_family_gather_buy_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitCrossBossfamilyGatherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		CrossBossFamilyGatherCfg gather_cfg;

		if (!GetSubNodeValue(dataElement, "gather_id", gather_cfg.gather_id) || gather_cfg.gather_id <= 0)
		{
			return -1;
		}

		// 不允许重复配置
		if (m_cross_bossfamily_gather_cfg_map.find(gather_cfg.gather_id) != m_cross_bossfamily_gather_cfg_map.end())
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", gather_cfg.scene_id) || gather_cfg.scene_id <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", gather_cfg.pos.x) || gather_cfg.pos.x <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", gather_cfg.pos.y) || gather_cfg.pos.y <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "gather_time", gather_cfg.gather_time) || gather_cfg.gather_time <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "refresh_interval", gather_cfg.refresh_interval) || gather_cfg.refresh_interval <= 0)
		{
			return -7;
		}

		TiXmlElement *drop_id_list_element = dataElement->FirstChildElement("dropid_list");
		if (nullptr == drop_id_list_element)
		{
			return -8;
		}

		TiXmlElement *drop_id_element = drop_id_list_element->FirstChildElement("dropid");
		if (nullptr == drop_id_element)
		{
			return -9;
		}

		UInt16 drop_id = 0;
		while (nullptr != drop_id_element)
		{
			if (!GetNodeValue(drop_id_element, drop_id) || nullptr == DROPPOOL->GetDropConfig(drop_id))
			{
				return -10;
			}

			drop_id_element = drop_id_element->NextSiblingElement();
		}

		m_cross_bossfamily_gather_cfg_map.emplace(std::make_pair(gather_cfg.gather_id, gather_cfg));

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int BossFamilyConfig::InitBossHurtRankCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -1000;
	}

	int monster_id = 0;
	int last_rank = 0;

	while (data_element != nullptr)
	{
		if (!GetSubNodeValue(data_element, "bossid", monster_id) || monster_id <= 0)
		{
			return -1;
		}

		BossFamilyBossHurtRankCfg &hurt_rank_cfg = m_boss_hurt_rank_cfg_map[monster_id];

		if (hurt_rank_cfg.monster_id != monster_id)
		{
			last_rank = 0;
		}
		hurt_rank_cfg.monster_id = monster_id;

		if (hurt_rank_cfg.rank_cfg_count >= MAX_BOSS_FAMILY_BOSS_RANK_CFG_COUNT)
		{
			return -100;
		}

		BossFamilyBossHurtRankCfg::RankItem &rank_item = hurt_rank_cfg.rank_item_list[hurt_rank_cfg.rank_cfg_count];

		if (!GetSubNodeValue(data_element, "rank", rank_item.rank) || rank_item.rank <= 0 || rank_item.rank <= last_rank)
		{
			return -2;
		}
		last_rank = rank_item.rank;

		char temp_str[64] = { 0 };

		for (int i = 1; i < PROF_TYPE_PROF_NO_LIMIT; ++i)
		{
			sprintf(temp_str, "reward_item_%d", i);
			rank_item.item_count_list[i] = ItemConfigData::ReadConfigList(data_element, temp_str, rank_item.item_list[i], MAX_ATTACHMENT_ITEM_NUM);
			if (rank_item.item_count_list[i] <= 0)
			{
				return -3;
			}
		}

		++hurt_rank_cfg.rank_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

bool BossFamilyConfig::GetXianjieRandomPos(int boss_id, Posi *get_pos)
{
	if (boss_id > 0 && NULL != get_pos)
	{
		std::map<int, XianjieBossCfg>::iterator it = m_xianjie_boss_cfg_map.find(boss_id);
		if (it != m_xianjie_boss_cfg_map.end())
		{
			XianjieBossCfg &xianjie_bosscfg = it->second;

			int random_idx = RandomNum(0, xianjie_bosscfg.valid_pos_count);
			if (random_idx >= 0 && random_idx < static_cast<int>(xianjie_bosscfg.randompos_list.size()))
			{
				*get_pos = xianjie_bosscfg.randompos_list[random_idx];
				
				return true;
			}
		}
	}

	return false;
}
