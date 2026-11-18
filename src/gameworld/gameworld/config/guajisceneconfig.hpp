#ifndef __GUAJI_CONFIG_HPP__
#define __GUAJI_CONFIG_HPP__

#include "servercommon/struct/itemlistparam.h"
#include "servercommon/configbase.h"


static const int MAX_ROLE_SAVE_AREA_COUNT_ONE_SCENE = 2;					// 一个场景最大角色安全区个数

struct GuajiSceneOtherCfg
{
	GuajiSceneOtherCfg() : kill_limit(0), boss_refresh_begin_hour(0), boss_refresh_end_hour(0),
		activity_level_limit(0), activity_add_exp_per(0), activity_add_drop_times(0)
	{}

	int kill_limit;
	int boss_refresh_begin_hour;
	int boss_refresh_end_hour;

	int activity_level_limit;
	int activity_add_exp_per;
	int activity_add_drop_times;
};

struct GuajiScenePosCfg
{
	GuajiScenePosCfg() : min_level(0), max_level(0), scene_id(0)
	{}

	int min_level;
	int max_level;
	int scene_id;
};

struct GuajiRoleSaveAreaCfg
{
	struct SaveAreaInfo
	{
		SaveAreaInfo() : center_pos(0, 0), border_len(0) {}

		Posi center_pos;
		int border_len;
	};

	GuajiRoleSaveAreaCfg() : scene_id(0), save_area_count(0) {}

	int scene_id;
	int save_area_count;
	SaveAreaInfo save_area_list[MAX_ROLE_SAVE_AREA_COUNT_ONE_SCENE];
};

class GuajiSceneConfig : public ConfigBase
{
public:
	GuajiSceneConfig();
	~GuajiSceneConfig();

	bool Init(const std::string &path, std::string *err);
	
	const GuajiSceneOtherCfg & GetOtherCfg() { return m_other_cfg; }

	const GuajiScenePosCfg * GetSuitableGuajiSceneCfg(int level);

	bool IsInRoleSaveArea(int scene_id, const Posi &pos);

private:
	int InitOtherCfg(TiXmlElement *root_element);
	int InitScenePosCfg(TiXmlElement *root_element);
	int InitRoleSaveAreaCfg(TiXmlElement *root_element);

	GuajiSceneOtherCfg m_other_cfg;
	std::vector<GuajiScenePosCfg> m_guaji_scene_pos_cfg_vec;
	std::map<int, GuajiRoleSaveAreaCfg> m_role_save_area_map;			// 角色安全区
};

#endif // __GUAJI_CONFIG_HPP__

