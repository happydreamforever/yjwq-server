#include "zhuaguiconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"
#include "world.h"
#include "monster/drop/droppool.hpp"

ZhuaGuiConfig::ZhuaGuiConfig() 	
	: m_limit_lv(0), m_scene_id(0), m_enter_pos(0, 0), m_married_hunli_add_per(0),m_married_add_boss_per(0), m_drop_time_limit(0), m_couple_drop_time_limit(0),m_kick_delay_time(0),
	m_mojing_reward_time(0), m_mojing_reward(0)
{
}

ZhuaGuiConfig::~ZhuaGuiConfig()
{

}

bool ZhuaGuiConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load ZhuaGuiConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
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
		TiXmlElement *nf_element = RootElement->FirstChildElement("npc_flush_cfg");
		if (NULL == nf_element)
		{
			*err = configname + ": no [npc_flush_cfg].";
			return false;
		}

		iRet = this->InitNpcFlushCfg(nf_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitNpcFlushCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *np_element = RootElement->FirstChildElement("npc_pos_cfg");
		if (NULL == np_element)
		{
			*err = configname + ": no [npc_pos_cfg].";
			return false;
		}

		iRet = this->InitNpcPosCfg(np_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitNpcPosCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *ms_element = RootElement->FirstChildElement("monster_cfg");
		if (NULL == ms_element)
		{
			*err = configname + ": no [monster_cfg].";
			return false;
		}

		iRet = this->InitMonsterCfg(ms_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitMonsterCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *rd_element = RootElement->FirstChildElement("reward_dec");
		if (NULL == rd_element)
		{
			*err = configname + ": no [reward_dec].";
			return false;
		}

		iRet = this->InitRewardDecCfg(rd_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitRewardDecCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *rd_element = RootElement->FirstChildElement("team_add_per");
		if (NULL == rd_element)
		{
			*err = configname + ": no [team_add_per].";
			return false;
		}

		iRet = this->InitTeamAddCfg(rd_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitTeamAddCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int ZhuaGuiConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "scene_id", m_scene_id) || m_scene_id <= 0)
	{
		return -11;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_scene_id);

	if (!GetSubNodeValue(dataElement, "enter_pos_x", m_enter_pos.x) || m_enter_pos.x <= 0)
	{
		return -12;
	}
	if (!GetSubNodeValue(dataElement, "enter_pos_y", m_enter_pos.y) || m_enter_pos.y <= 0)
	{
		return -13;
	}
	if (!GetSubNodeValue(dataElement, "m_limit_lv", m_limit_lv) || m_limit_lv <= 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "married_hunli_add_per", m_married_hunli_add_per) || m_married_hunli_add_per < 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "married_add_boss_per", m_married_add_boss_per) || m_married_add_boss_per < 0)
	{
		return -16;
	}

	if (!GetSubNodeValue(dataElement, "drop_time_limit", m_drop_time_limit) || m_drop_time_limit < 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(dataElement, "kick_delay_time", m_kick_delay_time))
	{
		return -18;
	}

	if (!GetSubNodeValue(dataElement, "couple_drop_time_limit", m_couple_drop_time_limit) || m_couple_drop_time_limit < 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "mojing_reward_time", m_mojing_reward_time))
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "mojing_reward", m_mojing_reward))
	{
		return -21;
	}

	return 0;
}

int ZhuaGuiConfig::InitNpcFlushCfg(TiXmlElement *RootElement)
{
	int idx = 0;
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (idx >= ZHUAGUI_SCENE_COUNT)
		{
			return -1;
		}

		ZhuaGuiNpcSceneCfg *npc_cfg = &m_scene_npc_list[idx];

		if (!GetSubNodeValue(dataElement, "scene_id", npc_cfg->scene_id) || npc_cfg->scene_id <= 0)
		{
			return - 2;
		}

		if (!GetSubNodeValue(dataElement, "npc_count", npc_cfg->npc_count) || npc_cfg->npc_count > ZHUAGUI_SCENE_POS_COUNT ||npc_cfg->npc_count <= 0)
		{
			return - 3;
		}

		if (!GetSubNodeValue(dataElement, "flush_min_count", npc_cfg->flush_min_count) || npc_cfg->flush_min_count <= 0 || npc_cfg->flush_min_count > npc_cfg->npc_count)
		{
			return - 4;
		}

		++ idx;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}	

int ZhuaGuiConfig::InitNpcPosCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int scene_id = 0;
		if (!GetSubNodeValue(dataElement, "scene_id", scene_id) || scene_id <= 0)
		{
			return - 1;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(scene_id);

		ZhuaGuiNpcSceneCfg *npc_cfg = this->GetZhuaGuiNpcSceneCfgBySceneId(scene_id);
		if (NULL != npc_cfg)
		{
			Posi &npc_pos = npc_cfg->pos_list[npc_cfg->pos_count];

			if (!GetSubNodeValue(dataElement, "pos_x", npc_pos.x) || npc_pos.x <= 0)
			{
				return - 2;
			}
			if (!GetSubNodeValue(dataElement, "pos_y", npc_pos.y) || npc_pos.y <= 0)
			{
				return - 3;
			}

			npc_cfg->pos_count ++;
		}
		
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int ZhuaGuiConfig::InitMonsterCfg(TiXmlElement *RootElement)
{
	int idx = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (idx >= ZHUAGUI_MONSTER_FLUSH_COUNT)
		{
			return -1;
		}

		ZhuaGuiMonsterFlushCfg *monster_cfg = &m_monster_flush_list[idx];

		if (!GetSubNodeValue(dataElement, "monster_id", monster_cfg->monster_id) || monster_cfg->monster_id <= 0)
		{
			return - 2;
		}
		if (!MONSTERPOOL->IsMonsterExist(monster_cfg->monster_id))
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "flush_pos_x", monster_cfg->flush_pos.x) || monster_cfg->flush_pos.x <= 0)
		{
			return - 3;
		}

		if (!GetSubNodeValue(dataElement, "flush_pos_y", monster_cfg->flush_pos.y) || monster_cfg->flush_pos.y <= 0)
		{
			return - 4;
		}
		if (!GetSubNodeValue(dataElement, "flush_num", monster_cfg->flush_num) || monster_cfg->flush_num <= 0)
		{
			return - 5;
		}

		if (!GetSubNodeValue(dataElement, "flush_range", monster_cfg->flush_range) || monster_cfg->flush_range <= 0)
		{
			return - 6;
		}

		if (!GetSubNodeValue(dataElement, "flush_prob", monster_cfg->flush_prob) || monster_cfg->flush_prob <= 0 || monster_cfg->flush_prob > 100)
		{
			return - 7;
		}

		if (!GetSubNodeValue(dataElement, "is_boss", monster_cfg->is_boss) || monster_cfg->is_boss > 1 || monster_cfg->is_boss < 0)
		{
			return - 8;
		}

		if (!GetSubNodeValue(dataElement, "give_hunli", monster_cfg->give_hunli) || monster_cfg->give_hunli <= 0)
		{
			return - 9;
		}

		if (!GetSubNodeValue(dataElement, "team_level_min", monster_cfg->team_level_min) || monster_cfg->team_level_min < 0)
		{
			return - 12;
		}

		if (!GetSubNodeValue(dataElement, "team_level_max", monster_cfg->team_level_max) || monster_cfg->team_level_max < 0 || monster_cfg->team_level_max < monster_cfg->team_level_min)
		{
			return - 13;
		}

		{
			monster_cfg->drop_id_list.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("drop_id_list");
			if (NULL == dropid_list_element)
			{
				return -104;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) return false;

				if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
				{
					monster_cfg->drop_id_list.push_back(dropid);
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}

		{
			monster_cfg->couple_drop_id_list.clear();

			TiXmlElement *dropid_list_element = dataElement->FirstChildElement("couple_drop_id_list");
			if (NULL == dropid_list_element)
			{
				return -104;
			}

			TiXmlElement *dropid_element = dropid_list_element->FirstChildElement("dropid");
			while (NULL != dropid_element)
			{
				UInt16 dropid = 0;
				if (!GetNodeValue(dropid_element, dropid)) return false;

				if (0 != dropid && NULL != DROPPOOL->GetDropConfig(dropid))
				{
					monster_cfg->couple_drop_id_list.push_back(dropid);
				}

				dropid_element = dropid_element->NextSiblingElement();
			}
		}

		++ idx;

		dataElement = dataElement->NextSiblingElement();

	}

	return 0;
}

int ZhuaGuiConfig::InitRewardDecCfg(TiXmlElement *RootElement)
{
	int idx = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		if (idx >= ZHUAGUI_REWARD_DEC_COUNT)
		{
			return -1;
		}

		ZhuaGuiRewardDecCfg *reward_dec_cfg = &m_reward_dec_list[idx];

		if (!GetSubNodeValue(dataElement, "kill_monster", reward_dec_cfg->kill_monster) || reward_dec_cfg->kill_monster <= 0)
		{
			return - 2;
		}

		if (!GetSubNodeValue(dataElement, "reward_per", reward_dec_cfg->reward_per) || reward_dec_cfg->reward_per <= 0)
		{
			return - 3;
		}

		++ idx;

		dataElement = dataElement->NextSiblingElement();

	}

	return 0;
}

int ZhuaGuiConfig::InitTeamAddCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int team_player_num = 0;

		if (!GetSubNodeValue(dataElement, "team_player_num", team_player_num) || team_player_num <= 0 || team_player_num > MAX_TEAM_MEMBER_NUM)
		{
			return - 1;
		}

		ZhuaGuiTeamAdd &cfg = m_team_add_list[team_player_num - 1];
		cfg.team_player_num = team_player_num;

		if (!GetSubNodeValue(dataElement, "hunli_add_per", cfg.hunli_add_per) || cfg.hunli_add_per < 0)
		{
			return - 2;
		}

		if (!GetSubNodeValue(dataElement, "add_boss_per", cfg.add_boss_per) || cfg.add_boss_per < 0)
		{
			return - 3;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

ZhuaGuiNpcSceneCfg * ZhuaGuiConfig::GetZhuaGuiNpcSceneCfgByIdx(int idx)
{
	if (idx < 0 || idx >= ZHUAGUI_SCENE_COUNT)
	{
		return NULL;
	}

	if (m_scene_npc_list[idx].scene_id <=0)
	{
		return NULL;
	}

	return &m_scene_npc_list[idx];
}

ZhuaGuiNpcSceneCfg * ZhuaGuiConfig::GetZhuaGuiNpcSceneCfgBySceneId(int scene_id)
{
	for (int i = 0; i < ZHUAGUI_SCENE_COUNT; i++)
	{
		if (m_scene_npc_list[i].scene_id == scene_id)
		{
			return &m_scene_npc_list[i];
		}
	}

	return NULL;
}

bool ZhuaGuiConfig::IsNeedFlush(int scene_id, int curr_count)
{
	ZhuaGuiNpcSceneCfg *npc_cfg = this->GetZhuaGuiNpcSceneCfgBySceneId(scene_id);
	if (NULL != npc_cfg && curr_count <= npc_cfg->flush_min_count)
	{
		return true;
	}
	
	return false;
}

bool ZhuaGuiConfig::GetRandomFlushInfo(int scene_id, int *npc_count, Posi randpos_list[ZHUAGUI_SCENE_POS_COUNT])
{
	ZhuaGuiNpcSceneCfg *npc_cfg = this->GetZhuaGuiNpcSceneCfgBySceneId(scene_id);
	if (NULL != npc_cfg && npc_cfg->npc_count < npc_cfg->pos_count) // npc的个数肯定要少于点的个数
	{
		if (NULL != npc_count) *npc_count = npc_cfg->npc_count;

		std::vector<Posi> pos_vec;
		for (int i = 0; i < npc_cfg->pos_count; i++)
		{
			pos_vec.push_back(npc_cfg->pos_list[i]);
		}

		for (int rand_i = 0; rand_i < npc_cfg->npc_count; rand_i++)
		{
			if (!pos_vec.empty())
			{
				int idx = rand() % (int)pos_vec.size();

				std::vector<Posi>::iterator it = pos_vec.begin();
				std::advance(it, idx);

				randpos_list[rand_i] = *it;

				pos_vec.erase(it);
			}
		}

		return true;
	}

	return false;
}

bool ZhuaGuiConfig::GetEnterFbInfo(int *scene_id, Posi *enter_pos)
{
	if (NULL != scene_id && NULL != enter_pos)
	{
		*scene_id = m_scene_id;
		*enter_pos = m_enter_pos;

		return true;
	}

	return false;
}

bool ZhuaGuiConfig::IsBoss(int monster_id)
{
	if (monster_id <= 0)
	{
		return false;
	}

	for (int i = 0; i < ZHUAGUI_MONSTER_FLUSH_COUNT; i++)
	{
		if (m_monster_flush_list[i].IsBoss() && m_monster_flush_list[i].monster_id == monster_id)
		{
			return true;
		}
	}

	return false;
}

const ZhuaGuiTeamAdd * ZhuaGuiConfig::GetTeamAddPer(int team_num)
{
	if (team_num <= 0 || team_num > MAX_TEAM_MEMBER_NUM)
	{
		return NULL;
	}

	return &m_team_add_list[team_num - 1];
}

ZhuaGuiMonsterFlushCfg * ZhuaGuiConfig::GetFlushMonsterInfoByIdx(int idx)
{
	if (idx < 0 || idx >= ZHUAGUI_MONSTER_FLUSH_COUNT)
	{
		return NULL;
	}

	if (m_monster_flush_list[idx].monster_id <= 0)
	{
		return NULL;
	}

	return &m_monster_flush_list[idx];
}

ZhuaGuiMonsterFlushCfg * ZhuaGuiConfig::GetFlushMonsterInfoByMonsterId(int monster_id)
{
	for (int i = 0; i < ZHUAGUI_MONSTER_FLUSH_COUNT; i++)
	{
		if (m_monster_flush_list[i].monster_id == monster_id)
		{
			return &m_monster_flush_list[i];
		}
	}

	return NULL;
}

int ZhuaGuiConfig::GetHunliByMonsterID(int monster_id)
{
	for (int i = 0; i < ZHUAGUI_MONSTER_FLUSH_COUNT; i++)
	{
		if (m_monster_flush_list[i].monster_id == monster_id)
		{
			return m_monster_flush_list[i].give_hunli;
		}
	}

	return 0;
}

int ZhuaGuiConfig::GetHunliFix(int fetch_guicount, int give_huoli ,int team_player_num, bool is_has_couple)
{
	float reward_huoli = (float)give_huoli;
	float reward_add_per = 100;

	if (team_player_num > 0 && team_player_num <= MAX_TEAM_MEMBER_NUM)
	{
		reward_add_per += m_team_add_list[team_player_num - 1].hunli_add_per;
	}

	if (is_has_couple)
	{
		reward_add_per += m_married_hunli_add_per;
	}
	
	for (int i = 0; i < ZHUAGUI_REWARD_DEC_COUNT; i++)
	{
		if (fetch_guicount <= m_reward_dec_list[i].kill_monster)
		{
			return static_cast<int>(reward_huoli * (reward_add_per / 100.f) * (m_reward_dec_list[i].reward_per / 100.0f));
		}
	}

	return 0;
}


