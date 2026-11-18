#ifndef __CROSS_COMMON_BOSS_CONFIG_HPP__
#define __CROSS_COMMON_BOSS_CONFIG_HPP__

#include "servercommon/crossdef.hpp"
#include "servercommon/struct/itemlistparam.h"
#include "servercommon/serverdef.h"

struct CrossCommonBossOtherCfg
{
	CrossCommonBossOtherCfg() : is_open(false) {}

	bool is_open;															// 是否开放本功能-总开关
};

class CrossCommonBossConfig
{
public:
	CrossCommonBossConfig();
	~CrossCommonBossConfig();

	static CrossCommonBossConfig & Instance();
	bool Init(const std::string &path, std::string *err);

	const CrossCommonBossOtherCfg & GetOtherCfg() { return m_other_cfg; }

private:
	int InitOtherCfg(TiXmlElement *RootElement);

	CrossCommonBossOtherCfg m_other_cfg;
};

#endif // __CROSS_COMMON_BOSS_CONFIG_HPP__

