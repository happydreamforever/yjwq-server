#ifndef __SHU_XING_DAN_CONFIG_H__
#define __SHU_XING_DAN_CONFIG_H__

#include <map>
#include "servercommon/configcommon.h"
#include "servercommon/configbase.h"

enum SHUXINGDAN_TYPE
{
	SHUXINGDAN_TYPE_INVALID = 0,
	SHUXINGDAN_TYPE_JINGLING,
	SHUXINGDAN_TYPE_XIULIAN,	
	SHUXINGDAN_TYPE_CHENGJIU,
	SHUXINGDAN_TYPE_SHENGWANG,
	SHUXINGDAN_TYPE_MOUNT,
	SHUXINGDAN_TYPE_WING,
	SHUXINGDAN_TYPE_HALO,
	SHUXINGDAN_TYPE_SHENGONG,
	SHUXINGDAN_TYPE_SHENYI,
	SHUXINGDAN_TYPE_FIGHTMOUNT,
	SHUXINGDAN_TYPE_SHENBING,
	SHUXINGDAN_TYPE_FOOTPRINT,
	SHUXINGDAN_TYPE_CLOAK,
	SHUXINGDAN_TYPE_GREATE_SOLDIER_GUANGWU,
	SHUXINGDAN_TYPE_GREATE_SOLDIER_FAZHEN,
	SHUXINGDAN_TYPE_YAOSHI,
	SHUXINGDAN_TYPE_TOUSHI,
	SHUXINGDAN_TYPE_QILINBI,
	SHUXINGDAN_TYPE_MASK,
	SHUXINGDAN_TYPE_XIANBAO,
	SHUXINGDAN_TYPE_LINGZHU,
	SHUXINGDAN_TYPE_LINGCHONG,
	SHUXINGDAN_TYPE_LINGGONG,
	SHUXINGDAN_TYPE_LINGQI,

	SHUXINGDAN_TYPE_MAX,
};

struct ShuxingdanItemConfig
{
	ShuxingdanItemConfig() : type(0), slot_idx(0), use_limit_num(0), gongji(0), fangyu(0), maxhp(0), mingzhong(0), shanbi(0), baoji(0), jianren(0) {}

	int type;
	int slot_idx;
	int use_limit_num;

	int gongji;													
	int fangyu;													
	int maxhp;													
	int mingzhong;												
	int shanbi;													
	int baoji;													
	int jianren;	
};

class ShuxingdanConfig : public ConfigBase
{
public:
	ShuxingdanConfig();
	~ShuxingdanConfig();

	bool Init(std::string path, std::string *err);

	const ShuxingdanItemConfig * GetShuxingdanItem(int type, int slot_idx);

private:
	int InitShuxingdanCfg(TiXmlElement *RootElement);

	typedef std::map<long long, ShuxingdanItemConfig> ShuxingdanItemMap;
	typedef std::map<long long, ShuxingdanItemConfig>::iterator ShuxingdanItemMapIt;

	ShuxingdanItemMap m_shuxingdan_cfglist;
};


#endif