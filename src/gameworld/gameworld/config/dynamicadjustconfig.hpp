#ifndef __DYNAMIC_ADJUST_CONFIG_HPP__
#define __DYNAMIC_ADJUST_CONFIG_HPP__

#include "servercommon/configbase.h"
#include "servercommon/servercommon.h"
#include <string>
#include <vector>
#include <map>

class TiXmlElement;

struct RefreshAdjustKeyObj 
{
	RefreshAdjustKeyObj() : scene_id(0), refresh_type(-1), refresh_id(0)
	{}

	RefreshAdjustKeyObj(int _scene_id, short _refresh_type, unsigned short _refresh_obj_id) :
		scene_id(_scene_id), refresh_type(_refresh_type), refresh_id(_refresh_obj_id)
	{}

	enum REFRESH_OBJ_TYPE
	{
		REFRESH_OBJ_TYPE_GATHER = 0,				//采集物
		REFRESH_OBJ_TYPE_COMMON_MONSTER = 1,		//小怪

		REFRESH_OBJ_TYPE_MAX_COUNT,
	};

	bool operator <(const RefreshAdjustKeyObj &rhs) const
	{
		return ConvertParamToLongLong(scene_id, refresh_type, refresh_id) < ConvertParamToLongLong(rhs.scene_id, rhs.refresh_type, rhs.refresh_id);
	}

	int scene_id;
	short refresh_type;
	unsigned short refresh_id;
};

struct RefreshAdjustRoleNumToTimeCfg
{
	RefreshAdjustRoleNumToTimeCfg() : scene_role_num(0), refresh_interval_ms(0)
	{}

	int scene_role_num;
	int refresh_interval_ms;
};

class DynamicAdjustConfig : public ConfigBase
{
public:
	DynamicAdjustConfig();
	~DynamicAdjustConfig();

	bool Init(const std::string &path, std::string *err);

	bool IsAdjustRefreshTime(const RefreshAdjustKeyObj &obj);
	int GetRefreshAdjustInterval(const RefreshAdjustKeyObj &obj, int role_num);

private:
	int InitRefreshAdjustCfg(TiXmlElement *root_element);

	using RefreshAdjustRoleNumToTimeCfgVec = std::vector<RefreshAdjustRoleNumToTimeCfg>;
	std::map<RefreshAdjustKeyObj, RefreshAdjustRoleNumToTimeCfgVec> m_refresh_adjust_cfg_map;
};

#endif // __DYNAMIC_ADJUST_CONFIG_HPP__

