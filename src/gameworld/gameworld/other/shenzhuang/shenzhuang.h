#ifndef __SHENZHUANG_H__
#define __SHENZHUANG_H__

#include "obj/character/attribute.hpp"
#include "servercommon/shenzhuangdef.hpp"

class Role;
class ShenZhuang
{
public:
	ShenZhuang();
	~ShenZhuang();

	void SetRole(Role *role);

	void Init(Role *role, const ShenZhuangParam &szparam);
	void GetInitParam(ShenZhuangParam *szparam);
	void ReCalcAttr(CharIntAttrs &base_add, bool is_recalc);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	void OnUplevel(int part_index);
	void OnDie(Role *killer, ItemID *sz_drop_item_id, short *sz_drop_num);

	int GetRedRatio(int part_index, int red_star);
	int GetPinkRatio(int part_index);
	int GetDayGainTimes() { return m_szparam.day_gain_times; }
	int GetTotalLevel();
	void AddDayGainTiems(int times);

	void SyncShenZhuangInfo();

protected:
	enum DOWN_LEVEL_PER
	{
		DOWN_LEVEL_PER_NONE = 0,						//不强制掉级
		DOWN_LEVEL_PER_COMMON = 10000,					//强制掉级，不改变倍率
		//DOWN_LEVEL_PER_HUANGCHENG_HUIZHAN = 20000,	//强制掉级，皇城会战掉级概率为2倍
	};

	int GetForceDownLevelPer();

	Role *m_role;

	CharIntAttrs	m_attrs_add;
	ShenZhuangParam m_szparam;
};

#endif

