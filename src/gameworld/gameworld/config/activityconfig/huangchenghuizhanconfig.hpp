#ifndef _HUANGCHENGHUIZHAN_CONFIG_HPP_
#define _HUANGCHENGHUIZHAN_CONFIG_HPP_

#include "servercommon/configbase.h"
#include <vector>
#include <map>

class TiXmlElement;

struct HchzOtherCfg
{
	HchzOtherCfg() : sceneid(0), time(0), leave_scene_id(0), leave_pos(0, 0)
	{
		for (int i = 0; i < ENTER_POS_COUNT; ++i)
		{
			enter_pos_list[i] = Posi(0, 0);
		}
	}

	int sceneid;
	int time;

	static const int ENTER_POS_COUNT = 6;
	Posi enter_pos_list[ENTER_POS_COUNT];

	int leave_scene_id;
	Posi leave_pos;
};

struct HchzRefreshCfg
{
	HchzRefreshCfg() : monsterid(0), num(0), drop_equipment(0) {}

	int monsterid;
	int num;

	int drop_equipment;
};

class HuangchenghuizhanConfig : public ConfigBase
{
public:
	HuangchenghuizhanConfig();
	~HuangchenghuizhanConfig();

	bool Init(const std::string &configname, std::string *err);

	const HchzOtherCfg & GetOtherCfg() { return m_other_cfg; }
	const std::vector<HchzRefreshCfg> & GetRefreshCfg() { return m_refresh_vec; }
	const HchzRefreshCfg * GetMonsterRefreshCfg(int monster_id);
	const std::vector<Posi> * GetPosCfg(int monster_id);
	bool IsHuangchenghuizhanMonsterId(int monsterid);
	long long GetMonsterExp(int monster_id);
	int GetEnterInfo(Posi *posi);
	bool NeedLogItem(ItemID item_id);

private:
	int InitOtherCfg(TiXmlElement *RootElement);
	int InitRefreshCfg(TiXmlElement *RootElement);
	int InitPosCfg(TiXmlElement *RootElement);
	int InitExpCfg(TiXmlElement *RootElement);
	int InitLogItemCfg(TiXmlElement *RootElement);
	
	HchzOtherCfg m_other_cfg;

	typedef std::vector<HchzRefreshCfg> HchzRefreshVec;
	HchzRefreshVec m_refresh_vec;

	typedef std::vector<Posi> HchzPosVec;
	typedef std::map<int, HchzPosVec> HchzPosMonsterMap;
	HchzPosMonsterMap m_pos_map;

	std::map<int, long long> m_monster_exp_map;
	std::set<ItemID> m_need_drop_item_id_set;
};

#endif



