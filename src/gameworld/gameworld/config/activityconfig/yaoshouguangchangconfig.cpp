#include "yaoshouguangchangconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "world.h"
#include "item/itempool.h"

YaoShouGuangChangConfig::YaoShouGuangChangConfig() 	
	: m_scene_id(0), m_enter_pos(0, 0), m_juanzhou_itemid(0), m_room_max_user(0), m_free_join_times(0), m_buy_times_cost(0), 
	m_guwu_coin_cost(0), m_guwu_gold_cost(0), m_guwu_dur_time(0), m_guwu_gongji_addpercent(0),
	m_reward_double_cost(0), m_reward_three_cost(0)
{
}

YaoShouGuangChangConfig::~YaoShouGuangChangConfig()
{

}

bool YaoShouGuangChangConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load YaoShouGuangChangConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *wl_element = RootElement->FirstChildElement("wave_list");
		if (NULL == wl_element)
		{
			*err = configname + ": no [wave_list].";
			return false;
		}

		iRet = this->InitWaveCfg(wl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitWaveCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int YaoShouGuangChangConfig::GetEnterInfo(Posi *pos)
{
	if (NULL != pos) *pos = m_enter_pos;

	return m_scene_id;
}

unsigned int YaoShouGuangChangConfig::GetNextStatusTime(int curr_status)
{
	int next_status = YAOSHOUGUANGCHANG_STATUS_TYPE_INVALID;

	if (YAOSHOUGUANGCHANG_STATUS_TYPE_STOP == curr_status)
	{
		next_status = YAOSHOUGUANGCHANG_STATUS_TYPE_STANDBY;
	}
	else 
	{
		next_status = (curr_status + 1) % YAOSHOUGUANGCHANG_STATUS_TYPE_MAX;
	}

	int index = -1;
	int min_interval = 60 * 60;

	for (int i = 0; i < YAOSHOUGUANGCHANG_HOUR_OPEN_TIME; i++)
	{
		int temp = EngineAdapter::Instance().NextHourInterval(m_activity_time_list[i].minute_list[next_status], 0);
		if (temp < min_interval)	
		{
			min_interval = temp;
			index = i;
		}
	}

	if (index >= 0 && index < YAOSHOUGUANGCHANG_HOUR_OPEN_TIME)
	{
		return static_cast<unsigned int>(EngineAdapter::Instance().Time()) + min_interval;
	}

	return 60 * 60;
}

unsigned int YaoShouGuangChangConfig::GetNextStandbyTime()
{
	return this->GetNextStatusTime(YAOSHOUGUANGCHANG_STATUS_TYPE_INVALID);
}

unsigned int YaoShouGuangChangConfig::GetNextStopTime()
{
	return this->GetNextStatusTime(YAOSHOUGUANGCHANG_STATUS_TYPE_START);
}

int YaoShouGuangChangConfig::GetLvIntervalIdxByRoleLv(int role_lv)
{
	for (int i = 0; i < YAOSHOUGUANGCHANG_LEVEL_INTERVAL_MAX; i++)
	{
		if (role_lv >= m_logic_cfg_list[i].min_lv && role_lv <= m_logic_cfg_list[i].max_lv)
		{
			return i;
		}
	}

	return 0;
}


YaoShouGuangChangLogicCfg * YaoShouGuangChangConfig::GetYaoShouGuangChangLogicCfgByLv(int role_lv)
{
	int idx = this->GetLvIntervalIdxByRoleLv(role_lv);
	if (idx >= 0 && idx < YAOSHOUGUANGCHANG_LEVEL_INTERVAL_MAX)
	{
		return &m_logic_cfg_list[idx];
	}

	return NULL;
}

void YaoShouGuangChangConfig::GetDailyFindReward(int role_level, int *bind_coin, int *exp)
{
	if (NULL == bind_coin || NULL == exp) return;

	YaoShouGuangChangLogicCfg *item_cfg = this->GetYaoShouGuangChangLogicCfgByLv(role_level);
	if (NULL != item_cfg)
	{
		*bind_coin = item_cfg->reward_base_coin;
		*exp = item_cfg->reward_base_exp;
	}
}

int YaoShouGuangChangConfig::InitOtherCfg(TiXmlElement *RootElement)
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

int YaoShouGuangChangConfig::InitActivityTimeCfg(TiXmlElement *RootElement)
{
	int time_count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (time_count >= YAOSHOUGUANGCHANG_HOUR_OPEN_TIME)
		{
			return -1;
		}

		YaoShouGuangChangTimeCfg *time_cfg = &m_activity_time_list[time_count];

		if (!GetSubNodeValue(dataElement, "standby_min", time_cfg->minute_list[YAOSHOUGUANGCHANG_STATUS_TYPE_STANDBY]) || time_cfg->minute_list[YAOSHOUGUANGCHANG_STATUS_TYPE_STANDBY] < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "start_min", time_cfg->minute_list[YAOSHOUGUANGCHANG_STATUS_TYPE_START]) || time_cfg->minute_list[YAOSHOUGUANGCHANG_STATUS_TYPE_START] < 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "stop_min", time_cfg->minute_list[YAOSHOUGUANGCHANG_STATUS_TYPE_STOP]) || time_cfg->minute_list[YAOSHOUGUANGCHANG_STATUS_TYPE_STOP] < 0)
		{
			return -4;
		}

		++ time_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}	

int YaoShouGuangChangConfig::InitLvIntervalCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int lv_idx = 0;
		if (!GetSubNodeValue(dataElement, "lv_idx", lv_idx) || lv_idx < 0 || lv_idx >= YAOSHOUGUANGCHANG_LEVEL_INTERVAL_MAX)
		{
			return -16;
		}

		YaoShouGuangChangLogicCfg *logic_cfg = &m_logic_cfg_list[lv_idx];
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

int YaoShouGuangChangConfig::InitWaveCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int lv_idx = 0;
		if (!GetSubNodeValue(dataElement, "lv_idx", lv_idx) || lv_idx < 0 || lv_idx >= YAOSHOUGUANGCHANG_LEVEL_INTERVAL_MAX)
		{
			return -16;
		}

		YaoShouGuangChangLogicCfg *logic_cfg = &m_logic_cfg_list[lv_idx];
		
		int wave_idx = 0;
		if (!GetSubNodeValue(dataElement, "wave_idx", wave_idx) || wave_idx < 0 || wave_idx >= YaoShouGuangChangLogicCfg::YAOSHOUGUANGCHANG_WAVE_MAX)
		{
			return -17;
		}
		if (wave_idx >= logic_cfg->wave_count)
		{
			logic_cfg->wave_count = wave_idx + 1;
		}

		YaoShouGuangChangLogicCfg::WaveCfg *wave_cfg = &logic_cfg->wave_list[wave_idx];
		if (wave_cfg->pt_count >= YaoShouGuangChangLogicCfg::YAOSHOUGUANGCHANG_WAVE_POINT_MAX)
		{
			return -18;
		}

		YaoShouGuangChangLogicCfg::WavePointCfg *pt_cfg = &wave_cfg->pt_list[wave_cfg->pt_count];
	
		if (!GetSubNodeValue(dataElement, "monster_id", pt_cfg->monster_id) || pt_cfg->monster_id <= 0)
		{
			return -19;
		}
		if (!MONSTERPOOL->IsMonsterExist(pt_cfg->monster_id))
		{
			return -20;
		}

		if (!GetSubNodeValue(dataElement, "monster_num", pt_cfg->monster_num) || pt_cfg->monster_num <= 0)
		{
			return -21;
		}
		if (!GetSubNodeValue(dataElement, "flush_pos_x", pt_cfg->flush_pos.x) || pt_cfg->flush_pos.x <= 0)
		{
			return -22;
		}
		if (!GetSubNodeValue(dataElement, "flush_pos_y", pt_cfg->flush_pos.y) || pt_cfg->flush_pos.y <= 0)
		{
			return -23;
		}
		if (!GetSubNodeValue(dataElement, "flush_range", pt_cfg->flush_range) || pt_cfg->flush_range <= 0)
		{
			return -24;
		}

		++ wave_cfg->pt_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}




















