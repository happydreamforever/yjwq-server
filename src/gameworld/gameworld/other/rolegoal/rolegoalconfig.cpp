#include "rolegoalconfig.hpp"
#include "config/sharedconfig/sharedconfig.h"
#include "engineadapter.h"

RoleGoalConfig::RoleGoalConfig()
{

}

RoleGoalConfig::~RoleGoalConfig()
{

}


bool RoleGoalConfig::Init(std::string path, std::string *err)
{
	int iRet = 0;
	char err_info[1024] = {0};

	TiXmlDocument document;
	if ("" == path || !document.LoadFile(path))
	{
		sprintf(err_info, "%s load RoleGoalConfig fail !\n %s", path.c_str(), document.ErrorDesc());
		*err = err_info;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		*err = path + " xml root node error";
		return false;
	}

// 	{
// 		// 个人目标配置
// 		TiXmlElement *root_element = RootElement->FirstChildElement("personal_goal");
// 		if (NULL == root_element)
// 		{
// 			*err = path + " xml not personal_goal node ";
// 			return false;
// 		}
// 
// 		iRet = this->InitPersonalGoalChapterCfg(root_element);
// 		if (0 != iRet)
// 		{
// 			sprintf(err_info, "%s InitPersonalGoalChapterCfg fail %d ", path.c_str(), iRet);
// 			*err = err_info;
// 			return false;
// 		}
// 	}
// 
// 	{
// 		// 战场目标配置
// 		TiXmlElement *root_element = RootElement->FirstChildElement("battlefield_goal");
// 		if (NULL == root_element)
// 		{
// 			*err = path + " xml not battlefield_goal node ";
// 			return false;
// 		}
// 
// 		iRet = this->InitBattleFieldCfg(root_element);
// 		if (0 != iRet)
// 		{
// 			sprintf(err_info, "%s InitBattleFieldCfg fail %d ", path.c_str(), iRet);
// 			*err = err_info;
// 			return false;
// 		}
// 	}

	{
		// 战场目标技能配置
		TiXmlElement *root_element = RootElement->FirstChildElement("skill");
		if (NULL == root_element)
		{
			*err = path + " xml not skill node ";
			return false;
		}

		iRet = this->InitBattleFieldSkillCfg(root_element);
		if (0 != iRet)
		{
			sprintf(err_info, "%s InitBattleFieldSkillCfg fail %d ", path.c_str(), iRet);
			*err = err_info;
			return false;
		}
	}

	return true;
}

const PersonalGoalChapterCfg * RoleGoalConfig::GetPersonalGoalChapterCfg(int chapter) const
{
	if (chapter <= 0 || chapter >= PERSONAL_GOAL_CHAPTER_MAX || m_personal_goal_chapter_cfg[chapter].chapter <= 0)
	{
		return NULL;
	}

	if (m_personal_goal_chapter_cfg[chapter].chapter <= 0)
	{
		return NULL;
	}

	return &m_personal_goal_chapter_cfg[chapter];
}

int RoleGoalConfig::GetChapterCfgByPersonalGoal(int cond_type)
{
	for (int i = 0; i < PERSONAL_GOAL_CHAPTER_MAX + 1; i++)
	{
		for (int j = 0; j < PERSONAL_GOAL_COND_MAX; j++)
		{
			if (m_personal_goal_chapter_cfg[i].cond_list[j].cond_type == cond_type)
			{
				return i;
			}
		}
	}
	return -1;
}

const BattleFieldGoalCfg * RoleGoalConfig::GetBattleFieldGoalCfg(int field_type)
{
	if (field_type <= ACTIVITY_TYPE_INVALID || field_type >= ACTIVITY_TYPE_MAX)
	{
		return NULL;
	}

	std::map<int, BattleFieldGoalCfg>::iterator iter = m_field_type_goal_cfg_map.find(field_type);
	if (iter == m_field_type_goal_cfg_map.end())
	{
		return NULL;
	}

	if (iter->second.field_type != field_type || iter->second.field_type == 0)
	{
		return NULL;
	}

	int open_day_index = GetDayIndex(SHAREDCONFIG->GetOpenServerConfig().GetServerRealStartTime(), EngineAdapter::Instance().Time());
	if (open_day_index >= iter->second.open_server_day)
	{
		return NULL;
	}

	return &iter->second;
}

BattleFieldGoalSkillCfg::ConfigItem *RoleGoalConfig::GetBattleFieldGoalSkillCfg(int skill_type, int skill_level)
{
	if (skill_type <= 0 || skill_type >= FIELD_GOAL_MAX_SKILL_TYPE
		|| skill_level < 0 || skill_level > BATTLE_FIELD_GOAL_SKILL_LEVEL_MAX
		|| skill_type != m_skill_cfg.cfg_list[skill_type][skill_level].skill_type)
	{
		return NULL;
	}

	return &m_skill_cfg.cfg_list[skill_type][skill_level];
}

int RoleGoalConfig::InitPersonalGoalChapterCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int chapter = -1;
		if (!GetSubNodeValue(dataElement, "chapter", chapter) || chapter <= 0 || chapter > PERSONAL_GOAL_CHAPTER_MAX)
		{
			return -1;
		}

		PersonalGoalChapterCfg &chapter_cfg = m_personal_goal_chapter_cfg[chapter];
		chapter_cfg.chapter = chapter;

		char temp_str[32] = {0};
		for (int i = 0; i < PERSONAL_GOAL_COND_MAX; i++)
		{
			sprintf(temp_str, "cond_type%d", i + 1);
			if (!GetSubNodeValue(dataElement, temp_str, chapter_cfg.cond_list[i].cond_type) || chapter_cfg.cond_list[i].cond_type < 0)
			{
				return -100 - i;
			}

			sprintf(temp_str, "cond_param%d_1", i + 1);
			if (!GetSubNodeValue(dataElement, temp_str, chapter_cfg.cond_list[i].cond_param1) || chapter_cfg.cond_list[i].cond_param1 < 0)
			{
				return -200 - i;
			}

			sprintf(temp_str, "cond_param%d_2", i + 1);
			if (!GetSubNodeValue(dataElement, temp_str, chapter_cfg.cond_list[i].cond_param2) || chapter_cfg.cond_list[i].cond_param2 < 0)
			{
				return -300 - i;
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("prof_reward1_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("prof_reward1");
			while (NULL != item_element)
			{
				if (i >= MAX_REWARD_LIST_COUNT)
				{
					return -100 - i;
				}

				if (!chapter_cfg.prof_reward_1[i].ReadConfig(item_element))
				{
					if (chapter_cfg.prof_reward_1[i].item_id == 0)
					{
						break;
					}

					return - 150 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}

			element = dataElement->FirstChildElement("prof_reward2_list");
			if (NULL == element)
			{
				return -200;
			}

			i = 0;
			item_element = element->FirstChildElement("prof_reward2");
			while (NULL != item_element)
			{
				if (i >= MAX_REWARD_LIST_COUNT)
				{
					return -200 - i;
				}

				if (!chapter_cfg.prof_reward_2[i].ReadConfig(item_element))
				{
					if (chapter_cfg.prof_reward_2[i].item_id == 0)
					{
						break;
					}

					return - 250 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}

			element = dataElement->FirstChildElement("prof_reward3_list");
			if (NULL == element)
			{
				return -300;
			}

			i = 0;
			item_element = element->FirstChildElement("prof_reward3");
			while (NULL != item_element)
			{
				if (i >= MAX_REWARD_LIST_COUNT)
				{
					return -300 - i;
				}

				if (!chapter_cfg.prof_reward_3[i].ReadConfig(item_element))
				{
					if (chapter_cfg.prof_reward_3[i].item_id == 0)
					{
						break;
					}
					return - 350 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}

			element = dataElement->FirstChildElement("prof_reward4_list");
			if (NULL == element)
			{
				return -400;
			}

			i = 0;
			item_element = element->FirstChildElement("prof_reward4");
			while (NULL != item_element)
			{
				if (i >= MAX_REWARD_LIST_COUNT)
				{
					return -400 - i;
				}

				if (!chapter_cfg.prof_reward_4[i].ReadConfig(item_element))
				{
					if (chapter_cfg.prof_reward_4[i].item_id == 0)
					{
						break;
					}
					return - 450 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int RoleGoalConfig::InitBattleFieldCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int field_type = -1;
		if (!GetSubNodeValue(dataElement, "field_type", field_type) || field_type <= ACTIVITY_TYPE_INVALID || field_type >= ACTIVITY_TYPE_MAX)
		{
			return -2;
		}

		if (m_field_type_goal_cfg_map.find(field_type) != m_field_type_goal_cfg_map.end())
		{
			return -3;
		}

		BattleFieldGoalCfg field_goal_cfg;
		field_goal_cfg.field_type = field_type;

		if (!GetSubNodeValue(dataElement, "open_server_day", field_goal_cfg.open_server_day) || field_goal_cfg.open_server_day <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "complete_score", field_goal_cfg.complete_score) || field_goal_cfg.complete_score <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "is_has_reward", field_goal_cfg.is_has_reward) || (field_goal_cfg.is_has_reward != 0 && field_goal_cfg.is_has_reward != 1))
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "skill_type", field_goal_cfg.skill_type) || field_goal_cfg.skill_type < FIELD_GOAL_INVALID_SKILL_TYPE || field_goal_cfg.skill_type >= FIELD_GOAL_MAX_SKILL_TYPE)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "param_1", field_goal_cfg.param_1) || field_goal_cfg.param_1 < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "param_2", field_goal_cfg.param_2) || field_goal_cfg.param_2 < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "param_3", field_goal_cfg.param_3) || field_goal_cfg.param_3 < 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "param_4", field_goal_cfg.param_4) || field_goal_cfg.param_4 < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "level_limit", field_goal_cfg.level_limit) || field_goal_cfg.level_limit <= 0 || field_goal_cfg.level_limit > MAX_ROLE_LEVEL)
		{
			return -12;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("item_reward_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("item_reward");
			while (NULL != item_element)
			{
				if (i >= MAX_REWARD_LIST_COUNT)
				{
					return -100 - i;
				}

				if (!field_goal_cfg.item_reward[i].ReadConfig(item_element))
				{
					if (field_goal_cfg.item_reward[i].item_id == 0)
					{
						break;
					}
					return - 150 - i;
				}

				i++;
				item_element = item_element->NextSiblingElement();
			}
		}
		
		m_field_type_goal_cfg_map[field_type] = field_goal_cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int RoleGoalConfig::InitBattleFieldSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -10000;
	}

	while (NULL != dataElement)
	{
		int skill_type = 0;
		if (!GetSubNodeValue(dataElement, "skill_type", skill_type) || skill_type < FIELD_GOAL_INVALID_SKILL_TYPE || skill_type >= FIELD_GOAL_MAX_SKILL_TYPE)
		{
			return -1;
		}

		int skill_level = 0;
		if (!GetSubNodeValue(dataElement, "skill_level", skill_level) || skill_level < 0 || skill_level > BATTLE_FIELD_GOAL_SKILL_LEVEL_MAX)
		{
			return -2;
		}

		BattleFieldGoalSkillCfg::ConfigItem &cfg = m_skill_cfg.cfg_list[skill_type][skill_level];
		cfg.skill_type = skill_type;
		cfg.skill_level = skill_level;

		if (!GetSubNodeValue(dataElement, "level_limit", cfg.level_limit) || cfg.level_limit <= 0 || cfg.level_limit > MAX_ROLE_LEVEL)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "param_1", cfg.param_1) || cfg.param_1 < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "param_2", cfg.param_2) || cfg.param_2 < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "param_3", cfg.param_3) || cfg.param_3 < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "param_4", cfg.param_4) || cfg.param_4 < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "capability", cfg.capability) || cfg.capability < 0)
		{
			return -8;
		}

		{
			TiXmlElement *itemelement = dataElement->FirstChildElement("uplevel_stuff_prof1");
			if (NULL == itemelement || !cfg.uplevel_stuff_prof1.ReadConfig(itemelement))
			{
				return -9;
			}
		}

		{
			TiXmlElement *itemelement = dataElement->FirstChildElement("uplevel_stuff_prof2");
			if (NULL == itemelement || !cfg.uplevel_stuff_prof2.ReadConfig(itemelement))
			{
				return -10;
			}
		}

		{
			TiXmlElement *itemelement = dataElement->FirstChildElement("uplevel_stuff_prof3");
			if (NULL == itemelement || !cfg.uplevel_stuff_prof3.ReadConfig(itemelement))
			{
				return -11;
			}
		}

		{
			TiXmlElement *itemelement = dataElement->FirstChildElement("uplevel_stuff_prof4");
			if (NULL == itemelement || !cfg.uplevel_stuff_prof4.ReadConfig(itemelement))
			{
				return -12;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

