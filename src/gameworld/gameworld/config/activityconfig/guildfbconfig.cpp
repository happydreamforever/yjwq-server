#include "guildfbconfig.hpp"
#include "gamecommon.h"
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "checkresourcecenter.hpp"
#include "obj/character/monster.h"
#include "monster/monsterpool.h"

GuildFbConfig::GuildFbConfig()
	: m_sceneid(0), m_enter_pos(0, 0), m_guildexp_cost(0), m_guildlv_limit(0), m_guard_bossid(0), m_next_wave_wait_time(0), m_wave_count(0), m_delay_kick_time(0)
{

}

GuildFbConfig::~GuildFbConfig()
{

}

bool GuildFbConfig::Init(const std::string &path, std::string *err)
{
	TiXmlDocument document;
	if (path == "" || !document.LoadFile(path))
	{
		*err = path + "：Load guild fb Config Error, " + document.ErrorDesc();
		return false;
	}  

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	{
		// 其他配置
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = path + ": xml no other node->other";
			return false;
		}

		TiXmlElement *data_element = other_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml no other node->other->data";
			return false;
		}

		if (!GetSubNodeValue(data_element, "sceneid", m_sceneid) || m_sceneid <= 0)
		{
			*err = path + ": xml no other node->other->data->sceneid";
			return false;
		}
		CheckResourceCenter::Instance().GetSceneCheck()->Add(m_sceneid);

		if (!GetSubNodeValue(data_element, "enterpos_x", m_enter_pos.x) || m_enter_pos.x <= 0)
		{
			*err = path + ": xml no other node->other->data->enterpos_x";
			return false;
		}
		if (!GetSubNodeValue(data_element, "enterpos_y", m_enter_pos.y) || m_enter_pos.y <= 0)
		{
			*err = path + ": xml no other node->other->data->enterpos_y";
			return false;
		}

		if (!GetSubNodeValue(data_element, "guildexp_cost", m_guildexp_cost) || m_guildexp_cost < 0)
		{
			*err = path + ": xml no other node->other->data->m_guildexp_cost";
			return false;
		}
		if (!GetSubNodeValue(data_element, "guildlv_limit", m_guildlv_limit) || m_guildlv_limit <= 0)
		{
			*err = path + ": xml no other node->other->data->guildlv_limit";
			return false;
		}

		if (!GetSubNodeValue(data_element, "guard_boss_id", m_guard_bossid) || m_guard_bossid <= 0)
		{
			*err = path + ": xml no other node->other->data->guard_boss_id";
			return false;
		}
		if (!MONSTERPOOL->IsMonsterExist(m_guard_bossid))
		{
			*err = path + ": xml no other node->other->data->m_guard_bossid not exist";
			return false;
		}

		if (!GetSubNodeValue(data_element, "next_wave_wait_time", m_next_wave_wait_time) || m_next_wave_wait_time <= 0)
		{
			*err = path + ": xml no other node->other->data->m_next_wave_wait_time";
			return false;
		}

		if (!GetSubNodeValue(data_element, "delay_kick_time", m_delay_kick_time))
		{
			*err = path + ": xml no other node->other->data->delay_kick_time";
			return false;
		}
	}

	{
		// 波次 血量配置
		TiXmlElement *wave_element = RootElement->FirstChildElement("wave_cfg");
		if (NULL == wave_element)
		{
			*err = path + ": xml no wave_cfg ";
			return false;
		}

		TiXmlElement *data_element = wave_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml no other wave_cfg->data";
			return false;
		}

		int last_wave_idx = -1;
		while (NULL != data_element)
		{
			int wave_idx = 0;
			if (!GetSubNodeValue(data_element, "wave", wave_idx) || wave_idx != last_wave_idx + 1 || wave_idx < 0 || wave_idx >= GUILD_FB_WAVE_MAX)
			{
				*err = path + ": xml no wave_cfg->data wave";
				return false;
			}
			last_wave_idx = wave_idx;

			++ m_wave_count;
			if (m_wave_count > GUILD_FB_WAVE_MAX)
			{
				*err = path + ": xml no wave_cfg->data wave too much GUILD_FB_WAVE_MAX";
				return false;
			}

			GuildFbWaveCfg &wave_cfg = m_wave_list[wave_idx];

			if (!GetSubNodeValue(data_element, "guard_maxhp", wave_cfg.guard_boss_maxhp) || wave_cfg.guard_boss_maxhp <= 0)
			{
				*err = path + ": xml no other wave_cfg->data guard_maxhp";
				return false;
			}
	
			data_element = data_element->NextSiblingElement();
		}
	}

	{
		// 波次 怪物配置
		TiXmlElement *monster_element = RootElement->FirstChildElement("monster_cfg");
		if (NULL == monster_element)
		{
			*err = path + ": xml no monster_cfg";
			return false;
		}

		TiXmlElement *data_element = monster_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml no monster_cfg -> data";
			return false;
		}

		while (NULL != data_element)
		{
			int wave_idx = 0;
			if (!GetSubNodeValue(data_element, "wave", wave_idx) || wave_idx >= m_wave_count || wave_idx < 0 || wave_idx >= GUILD_FB_WAVE_MAX)
			{
				*err = path + ": xml no other monster_cfg -> data -> wave";
				return false;
			}

			GuildFbWaveCfg &wave_cfg = m_wave_list[wave_idx];

			int monster_id = 0;
			if (!GetSubNodeValue(data_element, "monster_id", monster_id) || monster_id <= 0)
			{
				*err = path + ": xml no other monster_cfg -> data -> monster_id";
				return false;
			}
			if (!MONSTERPOOL->IsMonsterExist(monster_id))
			{
				*err = path + ": xml no other monster_cfg -> data -> monster_id no exist";
				return false;
			}

			int pos_x = 0;
			if (!GetSubNodeValue(data_element, "pos_x", pos_x) || pos_x <= 0)
			{
				*err = path + ": xml no other monster_cfg -> data -> pos_x";
				return false;
			}
			int pos_y = 0;
			if (!GetSubNodeValue(data_element, "pos_y", pos_y) || pos_y <= 0)
			{
				*err = path + ": xml no other monster_cfg -> data -> pos_y";
				return false;
			}

			if (wave_cfg.enemy_count >= GUILD_FB_ENEMY_POINT_MAX)
			{
				*err = path + ": xml no other monster_cfg -> data -> wave_cfg->enemy_count >= GUILD_FB_ENEMY_POINT_MAX";
				return false;
			}
			
			wave_cfg.enemy_list[wave_cfg.enemy_count].enemy_monster_id = monster_id;
			wave_cfg.enemy_list[wave_cfg.enemy_count].birth_pos = Posi(pos_x, pos_y);

			++ wave_cfg.enemy_count;

			data_element = data_element->NextSiblingElement();
		}
	}

	{
		// 波次 守卫点的坐标
		TiXmlElement *guard_pos_element = RootElement->FirstChildElement("guard_pos_cfg");
		if (NULL == guard_pos_element)
		{
			*err = path + ": xml no other guard_pos_element";
			return false;
		}

		TiXmlElement *data_element = guard_pos_element->FirstChildElement("data");
		if (NULL == data_element)
		{
			*err = path + ": xml no other guard_pos_element data";
			return false;
		}

		while (NULL != data_element)
		{
			int wave_idx = 0;
			if (!GetSubNodeValue(data_element, "wave", wave_idx) || wave_idx >= m_wave_count || wave_idx < 0 || wave_idx >= GUILD_FB_WAVE_MAX)
			{
				*err = path + ": xml no other guard_pos_element wave";
				return false;
			}

			GuildFbWaveCfg &wave_cfg = m_wave_list[wave_idx];

			int pos_x = 0;
			if (!GetSubNodeValue(data_element, "pos_x", pos_x) || pos_x <= 0)
			{
				*err = path + ": xml no other guard_pos_element pos_x";
				return false;
			}
			int pos_y = 0;
			if (!GetSubNodeValue(data_element, "pos_y", pos_y) || pos_y <= 0)
			{
				*err = path + ": xml no other guard_pos_element pos_y";
				return false;
			}

			if (wave_cfg.guard_pt_count >= GUILD_FB_GUARD_PATH_POINT_MAX)
			{
				*err = path + ": xml no other guard_pos_element wave_cfg->guard_pt_count >= GUILD_FB_GUARD_PATH_POINT_MAX";
				return false;
			}

			wave_cfg.guard_path_ptlist[wave_cfg.guard_pt_count] = Posi(pos_x, pos_y);
			++ wave_cfg.guard_pt_count;

			data_element = data_element->NextSiblingElement();
		}
	}

	return true;
}

int GuildFbConfig::GetEnterInfo(Posi *enter_pos)
{
	if (NULL != enter_pos) *enter_pos = m_enter_pos;
	return m_sceneid;
}

int GuildFbConfig::GetGuardBossMaxHp(int wave_idx)
{
	if (wave_idx < 0 || wave_idx >= m_wave_count || wave_idx >= GUILD_FB_WAVE_MAX) 
	{
		return 0;
	}

	GuildFbWaveCfg *wave_cfg = &m_wave_list[wave_idx];

	return wave_cfg->guard_boss_maxhp;
}

bool GuildFbConfig::GetGuardPathPos(int wave_idx, int pos_idx, Posi *pos)
{
	if (wave_idx < 0 || wave_idx >= m_wave_count || wave_idx >= GUILD_FB_WAVE_MAX) 
	{
		return false;
	}
	
	GuildFbWaveCfg *wave_cfg = &m_wave_list[wave_idx];

	if (pos_idx < 0 || pos_idx >= wave_cfg->guard_pt_count || pos_idx >= GUILD_FB_GUARD_PATH_POINT_MAX)
	{
		return false;
	}

	if (NULL != pos)
	{
		*pos = wave_cfg->guard_path_ptlist[pos_idx];
		return true;
	}

	return false;
}

GuildFbWaveCfg * GuildFbConfig::GetGuildFbWaveCfg(int wave_idx)
{
	if (wave_idx < 0 || wave_idx >= m_wave_count || wave_idx >= GUILD_FB_WAVE_MAX) 
	{
		return NULL;
	}

	return &m_wave_list[wave_idx];
}









