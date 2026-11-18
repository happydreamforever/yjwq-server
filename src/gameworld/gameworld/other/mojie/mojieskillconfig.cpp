#include "mojieskillconfig.hpp"
#include "servercommon/configcommon.h"

MojieSkillConfig::MojieSkillConfig()
{

}

MojieSkillConfig::~MojieSkillConfig()
{

}

bool MojieSkillConfig::Init(std::string configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("active_cfg", InitActiveCfg);
	LOAD_CONFIG("skill_cfg", InitSkillCfg);

	return true;
}

void MojieSkillConfig::SetActiveSkillFlag(unsigned int &flag, int pata_layer)
{
	for (const auto &skill : m_active_cfg_list)
	{
		if (pata_layer >= skill.pata_layer)
		{
			flag |= (1 << skill.skill_id);
		}
	}
}

const MojieSkillCfg * MojieSkillConfig::GetSkillCfg(int skill_id)
{
	if (skill_id < 0 || skill_id >= MOJIE_SKILL_COUNT)
	{
		return nullptr;
	}

	return &m_skill_cfg_list[skill_id];
}

int MojieSkillConfig::InitActiveCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -100000;
	}

	int last_skill_id = -1;
	while (nullptr != dataElement)
	{
		int skill_id = -1;
		if (!GetSubNodeValue(dataElement, "skill_id", skill_id) || skill_id < 0 || skill_id >= MOJIE_SKILL_COUNT || last_skill_id + 1 != skill_id)
		{
			return -1;
		}

		MojieSkillActiveCfg &active_cfg = m_active_cfg_list[skill_id];
		active_cfg.skill_id = skill_id;

		last_skill_id = active_cfg.skill_id;

		if (!GetSubNodeValue(dataElement, "pata_layer", active_cfg.pata_layer) || active_cfg.pata_layer <= 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int MojieSkillConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (nullptr == dataElement)
	{
		return -100000;
	}

	int last_skill_id = -1;
	while (nullptr != dataElement)
	{
		int skill_id = -1;
		if (!GetSubNodeValue(dataElement, "skill_id", skill_id) || skill_id < 0 || skill_id >= MOJIE_SKILL_COUNT || last_skill_id + 1 != skill_id)
		{
			return -1;
		}

		MojieSkillCfg &skill_cfg = m_skill_cfg_list[skill_id];
		skill_cfg.skill_id = skill_id;

		last_skill_id = skill_cfg.skill_id;

		for (int i = 0; i < MojieSkillCfg::MAX_PARAM_COUNT; ++i)
		{
			char cfg_string[32] = { 0 };

			SNPRINTF(cfg_string, sizeof(cfg_string), "param_%d", i);

			if (!GetSubNodeValue(dataElement, cfg_string, skill_cfg.param_list[i]) || 
				(skill_cfg.param_list[i] < 0 && skill_cfg.param_list[i] != MojieSkillCfg::INVALID_PARAM))
			{
				return -100 - i;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	// 这个两个技能都是减伤效果，如果大于100%，暴击时会出现给人加血的情况，直接在配置处屏蔽
	if (m_skill_cfg_list[SKILL_ID_2].param_list[MojieSkillCfg::SKILL_PARAM_0] + m_skill_cfg_list[SKILL_ID_8].param_list[MojieSkillCfg::SKILL_PARAM_0] > 100 || 
		m_skill_cfg_list[SKILL_ID_2].param_list[MojieSkillCfg::SKILL_PARAM_1] + m_skill_cfg_list[SKILL_ID_8].param_list[MojieSkillCfg::SKILL_PARAM_0] > 100)
	{
		return -1000;
	}

	return 0;
}
