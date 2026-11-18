#include "suoyaotaconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "world.h"
#include "item/itempool.h"

SuoYaoTaConfig::SuoYaoTaConfig() 
	: m_scene_id(0), m_enter_pos(0, 0), m_juanzhou_itemid(0), m_room_max_user(0), m_free_join_times(0), m_buy_times_cost(0),
	m_guwu_coin_cost(0), m_guwu_gold_cost(0), m_guwu_dur_time(0), m_guwu_gongji_addpercent(0),
	m_reward_double_cost(0), m_reward_three_cost(0)
{
}

SuoYaoTaConfig::~SuoYaoTaConfig()
{

}

bool SuoYaoTaConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load SuoYaoTaConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *other_element = RootElement->FirstChildElement("other_cfg");
		if (NULL == other_element)
		{
			*err = configname + ": no [other_cfg].";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *atl_element = RootElement->FirstChildElement("activity_time_list");
		if (NULL == atl_element)
		{
			*err = configname + ": no [activity_time_list].";
			return false;
		}

		iRet = this->InitActivityTimeCfg(atl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitActivityTimeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *ll_element = RootElement->FirstChildElement("lv_list");
		if (NULL == ll_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitLvIntervalCfg(ll_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLvIntervalCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *monster_element = RootElement->FirstChildElement("monster_list");
		if (NULL == monster_element)
		{
			*err = configname + ": no [monster_list].";
			return false;
		}

		iRet = this->InitMonsterCfg(monster_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *task_element = RootElement->FirstChildElement("task_list");
		if (NULL == task_element)
		{
			*err = configname + ": no [task_list].";
			return false;
		}

		iRet = this->InitTaskCfg(task_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTaskCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int SuoYaoTaConfig::GetEnterInfo(Posi *pos)
{
	if (NULL != pos) *pos = m_enter_pos;

	return m_scene_id;
}

unsigned int SuoYaoTaConfig::GetNextStatusTime(int curr_status)
{
	int next_status = SUOYAOTA_STATUS_TYPE_INVALID;

	if (SUOYAOTA_STATUS_TYPE_STOP == curr_status)
	{
		next_status = SUOYAOTA_STATUS_TYPE_STANDBY;
	}
	else 
	{
		next_status = (curr_status + 1) % SUOYAOTA_STATUS_TYPE_MAX;
	}

	int index = -1;
	int min_interval = 60 * 60;

	for (int i = 0; i < SUOYAOTA_HOUR_OPEN_TIME; i++)
	{
		int temp = EngineAdapter::Instance().NextHourInterval(m_activity_time_list[i].minute_list[next_status], 0);
		if (temp < min_interval)	
		{
			min_interval = temp;
			index = i;
		}
	}

	if (index >= 0 && index < SUOYAOTA_HOUR_OPEN_TIME)
	{
		return static_cast<unsigned int>(EngineAdapter::Instance().Time()) + min_interval;
	}

	return 60 * 60;
}

unsigned int SuoYaoTaConfig::GetNextStandbyTime()
{
	return this->GetNextStatusTime(SUOYAOTA_STATUS_TYPE_INVALID);
}

unsigned int SuoYaoTaConfig::GetNextStopTime()
{
	return this->GetNextStatusTime(SUOYAOTA_STATUS_TYPE_START);
}

int SuoYaoTaConfig::GetLvIntervalIdxByRoleLv(int role_lv)
{
	for (int i = 0; i < SUOYAOTA_LEVEL_INTERVAL_MAX; i++)
	{
		if (role_lv >= m_logic_cfg_list[i].min_lv && role_lv <= m_logic_cfg_list[i].max_lv)
		{
			return i;
		}
	}

	return 0;
}

SuoYaoTaLogicCfg * SuoYaoTaConfig::GetSuoYaoTaLogicCfgByLv(int role_lv)
{
	int idx = this->GetLvIntervalIdxByRoleLv(role_lv);
	if (idx >= 0 && idx < SUOYAOTA_LEVEL_INTERVAL_MAX)
	{
		return &m_logic_cfg_list[idx];
	}

	return NULL;
}

void SuoYaoTaConfig::GetDailyFindReward(int role_level, int *bind_coin, int *exp)
{
	if (NULL == bind_coin || NULL == exp) return;

	SuoYaoTaLogicCfg *item_cfg = this->GetSuoYaoTaLogicCfgByLv(role_level);
	if (NULL != item_cfg)
	{
		*bind_coin = item_cfg->reward_base_coin;
		*exp = item_cfg->reward_base_exp;
	}
}

int SuoYaoTaConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "scene_id", m_scene_id) || m_scene_id <= 0)
	{
		return -10;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_scene_id);

	if (!GetSubNodeValue(dataElement, "enter_pos_x", m_enter_pos.x) || m_enter_pos.x <= 0)
	{
		return -11;
	}
	if (!GetSubNodeValue(dataElement, "enter_pos_y", m_enter_pos.y) || m_enter_pos.y <= 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "juanzhou_itemid", m_juanzhou_itemid) || m_juanzhou_itemid <= 0)
	{
		return -12;
	}
	if (NULL == ITEMPOOL->GetItem(m_juanzhou_itemid))
	{
		return -122;
	}

	if (!GetSubNodeValue(dataElement, "room_max_user", m_room_max_user) || m_room_max_user <= 0)
	{
		return -13;
	}
	if (!GetSubNodeValue(dataElement, "free_join_times", m_free_join_times) || m_free_join_times <= 0)
	{
		return -14;
	}
	if (!GetSubNodeValue(dataElement, "buy_times_cost", m_buy_times_cost) || m_buy_times_cost <= 0)
	{
		return -15;
	}
	if (!GetSubNodeValue(dataElement, "guwu_coin_cost", m_guwu_coin_cost) || m_guwu_coin_cost <= 0)
	{
		return -16;
	}
	if (!GetSubNodeValue(dataElement, "guwu_gold_cost", m_guwu_gold_cost) || m_guwu_gold_cost <= 0)
	{
		return -17;
	}
	if (!GetSubNodeValue(dataElement, "guwu_dur_time", m_guwu_dur_time) || m_guwu_dur_time <= 0)
	{
		return -18;
	}
	if (!GetSubNodeValue(dataElement, "guwu_gongji_addpercent", m_guwu_gongji_addpercent) || m_guwu_gongji_addpercent <= 0)
	{
		return -19;
	}
	if (!GetSubNodeValue(dataElement, "reward_double_cost", m_reward_double_cost) || m_reward_double_cost <= 0)
	{
		return -21;
	}
	if (!GetSubNodeValue(dataElement, "reward_three_cost", m_reward_three_cost) || m_reward_three_cost <= 0)
	{
		return -22;
	}

	return 0;
}

int SuoYaoTaConfig::InitActivityTimeCfg(TiXmlElement *RootElement)
{
	int time_count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (time_count >= SUOYAOTA_HOUR_OPEN_TIME)
		{
			return -1;
		}

		SuoYaoTaTimeCfg *time_cfg = &m_activity_time_list[time_count];

		if (!GetSubNodeValue(dataElement, "standby_min", time_cfg->minute_list[SUOYAOTA_STATUS_TYPE_STANDBY]) || time_cfg->minute_list[SUOYAOTA_STATUS_TYPE_STANDBY] < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "start_min", time_cfg->minute_list[SUOYAOTA_STATUS_TYPE_START]) || time_cfg->minute_list[SUOYAOTA_STATUS_TYPE_START] < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "stop_min", time_cfg->minute_list[SUOYAOTA_STATUS_TYPE_STOP]) || time_cfg->minute_list[SUOYAOTA_STATUS_TYPE_STOP] < 0)
		{
			return -4;
		}

		++ time_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}	


int SuoYaoTaConfig::InitLvIntervalCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int lv_idx = 0;
		if (!GetSubNodeValue(dataElement, "lv_idx", lv_idx) || lv_idx < 0 || lv_idx >= SUOYAOTA_LEVEL_INTERVAL_MAX)
		{
			return -16;
		}

		SuoYaoTaLogicCfg *logic_cfg = &m_logic_cfg_list[lv_idx];
		if (0 != logic_cfg->min_lv)
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "min_lv", logic_cfg->min_lv) || logic_cfg->min_lv <= 0)
		{
			return -17;
		}
		if (!GetSubNodeValue(dataElement, "max_lv", logic_cfg->max_lv) || logic_cfg->max_lv <= 0)
		{
			return -18;
		}
		if (!GetSubNodeValue(dataElement, "kill_monster_score", logic_cfg->kill_monster_score) || logic_cfg->kill_monster_score <= 0)
		{
			return -19;
		}
		if (!GetSubNodeValue(dataElement, "kill_boss_score", logic_cfg->kill_boss_score) || logic_cfg->kill_boss_score <= 0)
		{
			return -27;
		}
		if (!GetSubNodeValue(dataElement, "gathar_score", logic_cfg->gathar_score) || logic_cfg->gathar_score <= 0)
		{
			return -27;
		}
		if (!GetSubNodeValue(dataElement, "reward_base_exp", logic_cfg->reward_base_exp) || logic_cfg->reward_base_exp <= 0)
		{
			return -28;
		}
		if (!GetSubNodeValue(dataElement, "reward_base_coin", logic_cfg->reward_base_coin) || logic_cfg->reward_base_coin <= 0)
		{
			return -29;
		}
		if (!GetSubNodeValue(dataElement, "total_score", logic_cfg->total_score) || logic_cfg->total_score <= 0)
		{
			return -31;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int SuoYaoTaConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int lv_idx = 0;
		if (!GetSubNodeValue(dataElement, "lv_idx", lv_idx) || lv_idx < 0 || lv_idx >= SUOYAOTA_LEVEL_INTERVAL_MAX)
		{
			return -16;
		}

		SuoYaoTaLogicCfg *logic_cfg = &m_logic_cfg_list[lv_idx];

		if (logic_cfg->monster_pt_count >= SUOYAOTA_GEN_MONTER_PT_MAX)
		{
			return -18;
		}

		SuoYaoTaLogicCfg::MonsterPt *pt_cfg = &logic_cfg->monster_list[logic_cfg->monster_pt_count];

		if (!GetSubNodeValue(dataElement, "monster_id", pt_cfg->monster_id) || pt_cfg->monster_id <= 0)
		{
			return -19;
		}
		if (!MONSTERPOOL->IsMonsterExist(pt_cfg->monster_id))
		{
			return -20;
		}

		if (!GetSubNodeValue(dataElement, "flush_pos_x", pt_cfg->flush_pos.x) || pt_cfg->flush_pos.x <= 0)
		{
			return -22;
		}
		if (!GetSubNodeValue(dataElement, "flush_pos_y", pt_cfg->flush_pos.y) || pt_cfg->flush_pos.y <= 0)
		{
			return -23;
		}

		if (!GetSubNodeValue(dataElement, "flush_interval", pt_cfg->flush_interval) || pt_cfg->flush_interval <= 0)
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "flush_range", pt_cfg->rand_range) || pt_cfg->rand_range <= 0)
		{
			return -24;
		}

		++ logic_cfg->monster_pt_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int SuoYaoTaConfig::InitTaskCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int lv_idx = 0;
		if (!GetSubNodeValue(dataElement, "lv_idx", lv_idx) || lv_idx < 0 || lv_idx >= SUOYAOTA_LEVEL_INTERVAL_MAX)
		{
			return -16;
		}

		SuoYaoTaLogicCfg *logic_cfg = &m_logic_cfg_list[lv_idx];
		if (logic_cfg->task_count >= SUOYAOTA_TASK_MAX)
		{
			return -18;
		}
			
		SuoYaoTaTask *task_cfg = &logic_cfg->task_list[logic_cfg->task_count];

		if (!GetSubNodeValue(dataElement, "task_type", task_cfg->task_type) || task_cfg->task_type <= SUOYAOTA_TASK_TYPE_INVALID || task_cfg->task_type >= SUOYAOTA_TASK_TYPE_MAX)
		{
			return -21;
		}
		if (!GetSubNodeValue(dataElement, "param_id", task_cfg->param_id) || task_cfg->param_id <= 0)
		{
			return -21;
		}
		if (!GetSubNodeValue(dataElement, "param_max", task_cfg->param_max) || task_cfg->param_max <= 0)
		{
			return -21;
		}

		++ logic_cfg->task_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}



















