#ifndef __MOJIE_SKILL_CONFIG_HPP__
#define __MOJIE_SKILL_CONFIG_HPP__

#include <string>
#include "servercommon/configbase.h"
#include "servercommon/servercommon.h"

class TiXmlElement;

struct MojieSkillActiveCfg
{
	MojieSkillActiveCfg() : skill_id(0), pata_layer(0)
	{}

	int skill_id;
	int pata_layer;
};

struct MojieSkillCfg 
{
	MojieSkillCfg() : skill_id(0)
	{
		memset(param_list, 0, sizeof(param_list));
	}

	int skill_id;

	enum SKILL_PARAM
	{
		SKILL_PARAM_0 = 0,
		SKILL_PARAM_1 = 1,
		SKILL_PARAM_2 = 2,
		SKILL_PARAM_3 = 3,

		SKILL_PARAM_COUNT,
	};
	static const int MAX_PARAM_COUNT = 4;
	UNSTD_STATIC_CHECK(SKILL_PARAM_COUNT == MAX_PARAM_COUNT)

	int param_list[MAX_PARAM_COUNT];

	static const int INVALID_PARAM = -1;
};

enum SKILL_ID
{
	SKILL_ID_0 = 0,							//每10秒回复玩家5%的生命
	SKILL_ID_1 = 1,							//攻击时20%的概率触发会心伤害，本次伤害为150%，触发CD为5秒
	SKILL_ID_2 = 2,							//受到怪物伤害减少8%，受到角色伤害减少15%
	SKILL_ID_3 = 3,							//对野外BOSS伤害增加10%
	SKILL_ID_4 = 4,							//攻击时10%概率使敌人减少50%的速度，持续3秒，内置CD8秒
	SKILL_ID_5 = 5,							//攻击的时候5%概率触发眩晕，持续2秒，内置CD 20秒
	SKILL_ID_6 = 6,							//会心伤害额外增加50%
	SKILL_ID_7 = 7,							//每40秒解除身上的异常状态
	SKILL_ID_8 = 8,							//受到暴击伤害减少20%
	SKILL_ID_9 = 9,							//受到控制效果后的10秒内，再受到其他控制效果，效果时间减半

	SKILL_ID_MAX,
};

class MojieSkillConfig : public ConfigBase
{
public:
	MojieSkillConfig();
	~MojieSkillConfig();

	static const int MOJIE_SKILL_COUNT = 10;
	UNSTD_STATIC_CHECK(SKILL_ID_MAX == MojieSkillConfig::MOJIE_SKILL_COUNT)

	bool Init(std::string path, std::string *err);

	void SetActiveSkillFlag(unsigned int &flag, int pata_layer);
	const MojieSkillCfg * GetSkillCfg(int skill_id);

private:
	int InitActiveCfg(TiXmlElement *RootElement);
	int InitSkillCfg(TiXmlElement *RootElement);

	MojieSkillActiveCfg m_active_cfg_list[MOJIE_SKILL_COUNT];
	MojieSkillCfg m_skill_cfg_list[MOJIE_SKILL_COUNT];
};

#endif // __MOJIE_SKILL_CONFIG_HPP__
