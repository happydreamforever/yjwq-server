#ifndef __MONSTER_HURT_MAX_HP_
#define __MONSTER_HURT_MAX_HP_

#include <map>
#include "gamedef.h"
#include "servercommon/configbase.h"
#include "servercommon/configcommon.h"


struct HurtConfig
{
	HurtConfig() 
	{
		monster_id = 0;
		percent = 0;
	}
	UInt16 monster_id;
	unsigned int percent;
};

class MonsterHurtHpConfig : public ConfigBase
{
public:
	MonsterHurtHpConfig() {};
	~MonsterHurtHpConfig() {};

	bool Init(const std::string &path, std::string *err);
	int initHurtCfg(TiXmlElement*);
	HurtConfig* getConfig(UInt16 monster_id);

private:
	std::map<UInt16, HurtConfig> hurt_cfg_map;
	typedef std::map<UInt16, HurtConfig>::iterator hurt_cfg_iter;
};



#endif