#ifndef _HUANGCHENGHUIZHAN_MGR_HPP_
#define _HUANGCHENGHUIZHAN_MGR_HPP_

#include "obj/character/monster.h"

class Role;

class HuangchenghuizhanMgr
{
public:

	struct JoinerItem
	{
		JoinerItem() : uid(0), add_exp(0)
		{}

		int uid;
		long long add_exp;
		std::map<ItemID, int> drop_item_count_map;
	};

	static HuangchenghuizhanMgr & Instance();

	void OnRoleLogin(Role *role);
	void OnRoleEnterScene(Role *role);

	JoinerItem * GetJoinerItem(int uid);

	void Update(unsigned long interval, time_t now_second);
	void OnActivityStatusChange(int status);
	void OnMonsterDie(Monster *monster, Role *killer_role);
	void KillAllMonster();
	bool IsInHuangChengHuizhan(Role *role);
	void CheckLogDropItem(Role *role, ItemID item_id);

	void OnRoleLeave(Role *role);
	void SyncHuangChengInfoToAll();
	void SyncHuangChengInfoToRole(Role *role);

private:
	HuangchenghuizhanMgr();
	~HuangchenghuizhanMgr();

	void SendJoinerInfo(Role *role, const JoinerItem *joiner);
	void RefreshMonster(int monster_id);

	unsigned int m_next_refresh_time;
	int m_monster_num;

	bool m_had_refresh_first_wave_monster;

	std::map<unsigned short, int> m_monster_count_map;
	std::map<int, JoinerItem> m_joiner_item_map;
};

#endif




