#include "roleglobalconfig.h"
#include "servercommon/configcommon.h"
#include "skill/skillpool.hpp"

namespace globalconfig
{
	RoleGlobalConfig::RoleGlobalConfig()
		: m_cooldown(0), m_xinshuo_protected_level(0), m_upgrade_log_level(0), m_peace_mode_interval(0), m_realive_interval(0),
		m_in_fight_ms(0), m_in_team_distance(0, 0), m_recover_hp_interval(0), m_recover_hp_per(0), m_recover_hp_fight_per(0), m_fly_increase_speed_percent(0), m_forbid_neiwan_action(false),
		m_trigger_continue_kill_interval_max(0)
	{
	}

	RoleGlobalConfig::~RoleGlobalConfig()
	{

	}

	bool RoleGlobalConfig::Init(const std::string &configname, std::string *err)
	{
		char errinfo[1024] = { 0 };
		int iRet = 0;

		TiXmlDocument document;
		if (configname == "" || !document.LoadFile(configname))
		{
			*err = configname + " Load fail: " + document.ErrorDesc();
			return false;
		}

		TiXmlElement *RootElement = document.RootElement();
		if (NULL == RootElement)
		{
			*err = configname + ": xml node error in root";
			return false;
		}

		{
			// 通用配置
			TiXmlElement *common_element = RootElement->FirstChildElement("common_cfg");
			if (NULL == common_element)
			{
				*err = configname + ": no [common_cfg].";
				return false;
			}

			iRet = this->InitCommonCfg(common_element);
			if (iRet)
			{
				sprintf(errinfo, "%s: InitCommonCfg failed %d", configname.c_str(), iRet);
				*err = errinfo;
				return false;
			}
		}

		{
			// 角色配置
			TiXmlElement *prof_element = RootElement->FirstChildElement("prof_cfg");
			if (NULL == prof_element)
			{
				*err = configname + ": no [prof_cfg].";
				return false;
			}

			iRet = this->InitProfCfg(prof_element);
			if (iRet)
			{
				sprintf(errinfo, "%s: InitProfCfg failed %d", configname.c_str(), iRet);
				*err = errinfo;
				return false;
			}
		}

		{
			// 内玩配置
			TiXmlElement *neiwan_element = RootElement->FirstChildElement("neiwan_cfg");
			if (NULL == neiwan_element)
			{
				*err = configname + ": no [neiwan_cfg].";
				return false;
			}

			iRet = this->InitNeiwanCfg(neiwan_element);
			if (iRet)
			{
				sprintf(errinfo, "%s: InitNeiwanCfg failed %d", configname.c_str(), iRet);
				*err = errinfo;
				return false;
			}
		}

		{
			// 禁言配置
			TiXmlElement *talk_element = RootElement->FirstChildElement("talk_cfg");
			if (NULL == talk_element)
			{
				*err = configname + ": no [talk_cfg].";
				return false;
			}

			iRet = this->InitForbidTalkCfg(talk_element);
			if (iRet)
			{
				sprintf(errinfo, "%s: InitForbidTalkCfg failed %d", configname.c_str(), iRet);
				*err = errinfo;
				return false;
			}
		}

		{
			// 连斩配置
			TiXmlElement *continue_kill_element = RootElement->FirstChildElement("continue_kill");
			if (NULL == continue_kill_element)
			{
				*err = configname + ": no [continue_kill].";
				return false;
			}

			iRet = this->InitContinueKillCfg(continue_kill_element);
			if (iRet)
			{
				sprintf(errinfo, "%s: InitContinueKillCfg failed %d", configname.c_str(), iRet);
				*err = errinfo;
				return false;
			}
		}

		return true;
	}

	int RoleGlobalConfig::GetDefaultSkillID(int prof, int default_skill_id_list[MAX_DEFAULT_SKILL_COUNT])
	{
		if (prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_MAX) return 0;
		for (int i = 0; i < MAX_DEFAULT_SKILL_COUNT; i++)
		{
			default_skill_id_list[i] = m_prof_cfg_list[prof].default_skill_id_list[i];
		}
		return m_prof_cfg_list[prof].default_skill_id_count;
	}

	int RoleGlobalConfig::GetFlyIncreaseSpeedPercent()
	{
		return m_fly_increase_speed_percent;
	}

	bool RoleGlobalConfig::GetIsForbidNeiwanAction()
	{
		return m_forbid_neiwan_action;
	}

	RoleGlobalConfig::ProfCfg * RoleGlobalConfig::GetProfCfg(int prof)
	{
		if (prof < PROF_TYPE_INVALID || prof >= PROF_TYPE_MAX) return NULL;
		return &m_prof_cfg_list[prof];
	}

	RoleContinueKillCfg * RoleGlobalConfig::GetContinueKillCfg(int kill_count)
	{
		if (kill_count < 0) return NULL;

		std::map<int, RoleContinueKillCfg>::reverse_iterator iter = m_continue_kill_cfg_map.rbegin();
		for (; iter != m_continue_kill_cfg_map.rend(); ++iter)
		{
			if (kill_count >= iter->second.kill_count)
			{
				return &iter->second;
			}
		}

		return NULL;
	}

	int RoleGlobalConfig::InitCommonCfg(TiXmlElement *RootElement)
	{
		TiXmlElement *dataElement = RootElement->FirstChildElement("data");
		if (NULL == dataElement)
		{
			return -10000;
		}

		if (!GetSubNodeValue(dataElement, "cooldown", m_cooldown) || m_cooldown <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "xinshuo_protected_level", m_xinshuo_protected_level) || m_xinshuo_protected_level <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "upgrade_log_level", m_upgrade_log_level) || m_upgrade_log_level <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "in_fight_ms", m_in_fight_ms) || m_in_fight_ms <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "peace_mode_interval", m_peace_mode_interval) || m_peace_mode_interval <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "realive_interval", m_realive_interval) || m_realive_interval <= 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "in_team_distance_x", m_in_team_distance.x) || m_in_team_distance.x <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "in_team_distance_y", m_in_team_distance.y) || m_in_team_distance.y <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "recover_hp_interval", m_recover_hp_interval) || m_recover_hp_interval < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "recover_hp_per", m_recover_hp_per) || m_recover_hp_per < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "recover_hp_fight_per", m_recover_hp_fight_per) || m_recover_hp_fight_per < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "fly_increase_speed_percent", m_fly_increase_speed_percent) || m_fly_increase_speed_percent <= 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "trigger_continue_kill_interval_max", m_trigger_continue_kill_interval_max))
		{
			return -13;
		}

		return 0;
	}

	int RoleGlobalConfig::InitProfCfg(TiXmlElement *RootElement)
	{
		TiXmlElement *dataElement = RootElement->FirstChildElement("data");

		// 职业配置，支持创建角色时可以学习多个默认技能
		memset(m_prof_cfg_list, 0, sizeof(m_prof_cfg_list));
		while (NULL != dataElement)
		{

			int prof = -1;
			if (!GetSubNodeValue(dataElement, "prof", prof) || prof < PROF_TYPE_INVALID || prof >= PROF_TYPE_MAX)
			{
				return -1;
			}

			ProfCfg *prof_cfg = &m_prof_cfg_list[prof];

			if (prof_cfg->default_skill_id_count >= MAX_DEFAULT_SKILL_COUNT)
			{
				return -2;
			}

			int skill_id = -1;
			if (!GetSubNodeValue(dataElement, "default_skill_id", skill_id) || skill_id < 0)
			{
				return -3;
			}

			if (skill_id > 0 && NULL == SKILLPOOL->GetSkill(skill_id))
			{
				return -4;
			}

			prof_cfg->default_skill_id_list[prof_cfg->default_skill_id_count++] = skill_id;

			dataElement = dataElement->NextSiblingElement();
		}

		for (int i = PROF_TYPE_PROF_1; i <= PROF_TYPE_PROF_4; i++)
		{
			if (0 == m_prof_cfg_list[i].default_skill_id_count)
			{
				return -2000;
			}
		}

		return 0;
	}

	int RoleGlobalConfig::InitNeiwanCfg(TiXmlElement *RootElement)
	{
		TiXmlElement *dataElement = RootElement->FirstChildElement("data");
		if (NULL == dataElement)
		{
			return -10000;
		}

		int forbid_neiwan_action = 0;
		if (!GetSubNodeValue(dataElement, "forbid_neiwan_action", forbid_neiwan_action) || forbid_neiwan_action < 0 || forbid_neiwan_action > 1)
		{
			return -1;
		}
		m_forbid_neiwan_action = (0 != forbid_neiwan_action);

		int is_forbid = 0;
		if (!GetSubNodeValue(dataElement, "is_forbid", is_forbid) || is_forbid < 0 || is_forbid > 1)
		{
			return -2;
		}
		m_forbid_neiwan_account.is_forbid = (0 != is_forbid);

		int no_login_day = 0;
		if (!GetSubNodeValue(dataElement, "no_login_day", no_login_day) || no_login_day < 0)
		{
			return -3;
		}
		m_forbid_neiwan_account.no_login_sec = (unsigned int)(no_login_day * SECOND_PER_DAY);

		if (!GetSubNodeValue(dataElement, "chongzhi_max", m_forbid_neiwan_account.chongzhi_max) || m_forbid_neiwan_account.chongzhi_max < 0)
		{
			return -4;
		}

		return 0;
	}

	int RoleGlobalConfig::InitForbidTalkCfg(TiXmlElement *RootElement)
	{
		TiXmlElement *dataElement = RootElement->FirstChildElement("data");
		if (NULL == dataElement)
		{
			return -10000;
		}

		if (!GetSubNodeValue(dataElement, "role_level_limit", m_forbid_channel.role_level_limit) || m_forbid_channel.role_level_limit <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "max_world_chat_count1", m_forbid_channel.max_world_chat_count1) || m_forbid_channel.max_world_chat_count1 < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "max_world_chat_count2", m_forbid_channel.max_world_chat_count2) || m_forbid_channel.max_world_chat_count2 < 0)
		{
			return -3;
		}

		return 0;
	}

	int RoleGlobalConfig::InitContinueKillCfg(TiXmlElement *RootElement)
	{
		TiXmlElement *dataElement = RootElement->FirstChildElement("data");
		if (NULL == dataElement)
		{
			return -10000;
		}

		m_continue_kill_cfg_map.clear();

		while (NULL != dataElement)
		{
			int kill_count = 0;
			if (!GetSubNodeValue(dataElement, "kill_count", kill_count) || kill_count <= 0)
			{
				return -1;
			}

			if (m_continue_kill_cfg_map.find(kill_count) != m_continue_kill_cfg_map.end())
			{
				return -2;
			}

			RoleContinueKillCfg &cfg = m_continue_kill_cfg_map[kill_count];
			cfg.kill_count = kill_count;

			if (!GetSubNodeValue(dataElement, "buff_time", cfg.buff_time) || cfg.buff_time <= 0)
			{
				return -3;
			}

			if (!GetSubNodeValue(dataElement, "gongji_add_per", cfg.gongji_add_per) || cfg.gongji_add_per <= 0)
			{
				return -4;
			}

			dataElement = dataElement->NextSiblingElement();
		}

		return 0;
	}

}

