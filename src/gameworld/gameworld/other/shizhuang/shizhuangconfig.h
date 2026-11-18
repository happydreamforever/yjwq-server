#ifndef __SHIZHUANG_CONFIG_H__
#define __SHIZHUANG_CONFIG_H__

#include <vector>
#include "servercommon/configcommon.h"
#include "servercommon/struct/shizhuangparam.hpp"
#include "servercommon/configbase.h"

struct ShizhuangItemConfig
{
	ShizhuangItemConfig() : part_type(0), index(0), maxhp(0), gongji(0), fangyu(0), valid_timestamp(0) {}

	bool IsValid() { return 0 != index; }

	int part_type;
	int index;
	int maxhp;
	int gongji;
	int fangyu;
	unsigned int valid_timestamp;
};

struct ShizhaungUpgradeConfig
{
	ShizhaungUpgradeConfig() { this->Reset(); }
	
	void Reset()
	{
		part_type = 0;
		index = 0;
		grade = 0;
		stuff_id = 0;
		stuff_num = 0;
		max_hp = 0;
		gongji = 0;
		fangyu = 0;
		mingzhong = 0;
	}

	int part_type;
	int index;
	int grade;
	ItemID stuff_id;
	int stuff_num;
	int max_hp;
	int gongji;
	int fangyu;
	int mingzhong;
};

class ShizhuangConfig : public ConfigBase
{
public:
	ShizhuangConfig();
	~ShizhuangConfig();

	bool Init(std::string path, std::string *err);
	
	ShizhuangItemConfig * GetItemCfg(int part, int index);

	const ShizhaungUpgradeConfig * GetUpgradeCfg(int part_type, int index, int grade);

private:
	int InitItemCfg(TiXmlElement *RootElement);
	int InitUpgradeCfg(TiXmlElement *RootElement);

	ShizhuangItemConfig m_item_cfglist[SHIZHUANG_TYPE_MAX][SHIZHUANG_MAX_INDEX + 1];

	typedef std::vector<ShizhaungUpgradeConfig> UpGradeVec;
	UpGradeVec m_upgrade_cfg_vec;
};

#endif

