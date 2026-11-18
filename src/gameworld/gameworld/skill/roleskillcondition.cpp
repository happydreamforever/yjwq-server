#include "roleskillcondition.hpp"
#include "skill/skillpool.hpp"
#include "servercommon/configcommon.h"
#include "skilldef.hpp"

RoleSkillCondition::RoleSkillCondition()
{
	
}

RoleSkillCondition::~RoleSkillCondition()
{
	
}

bool RoleSkillCondition::Init(const std::string &path, std::string *err)
{
	TiXmlDocument m_document;

	if (path == "" || !m_document.LoadFile(path))
	{	
		*err = path + ": Load Config Error : " + m_document.ErrorDesc();
		return false;
	}

	TiXmlElement *RootElement = m_document.RootElement();
	if (!RootElement)
	{
		*err = path + ": xml root node error.";
		return false;
	}

	TiXmlElement *CondElement = RootElement->FirstChildElement("cond");
	if (NULL == CondElement)
	{
		*err = path + ": xml root->cond node error.";
		return false;
	}

	TiXmlElement *dataElement = CondElement->FirstChildElement("data");

	while (NULL != dataElement)
	{
		UInt16 skill_id = 0;
		if (!GetSubNodeValue(dataElement, "skill_id", skill_id) || 0 == skill_id || NULL == SKILLPOOL->GetSkill(skill_id))
		{
			*err = path + ": xml node error in [config->cond->data->skill]";
			return false;
		}

		CondInfo &info = m_roleskill_cond_map[skill_id];

		if (!GetSubNodeValue(dataElement, "type", info.type) || info.type < 0 || info.type >= ROLE_SHADOW_SKILL_COND_MAX)
		{
			*err = path + ": xml node error in [config->cond->data->type]";
			return false;
		}

		if (!GetSubNodeValue(dataElement, "global_cd", info.global_cd) || info.global_cd < 0)
		{
			*err = path + ": xml node error in [config->cond->data->global_cd]";
			return false;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return true;
}

int RoleSkillCondition::GetSkillCondType(unsigned short skill_id)
{
	SkillCondMarkMapIt it = m_roleskill_cond_map.find(skill_id);
	if (it != m_roleskill_cond_map.end())
	{
		return (it->second).type;
	}

	return ROLE_SHADOW_SKILL_COND_2;
}

int RoleSkillCondition::GetGlobalCD(unsigned short skill_id)
{
	SkillCondMarkMapIt it = m_roleskill_cond_map.find(skill_id);
	if (it != m_roleskill_cond_map.end())
	{
		return (it->second).global_cd;
	}

	return 500;
}

