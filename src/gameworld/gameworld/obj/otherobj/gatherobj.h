#ifndef GATHEROBJ_H
#define GATHEROBJ_H

#include "obj/obj.h"
#include <map>
#include <unordered_map>

class Role;
class GatherGenerater;
struct LingMaiItem;

// 特殊采集物类型，可用于发协议时带的带数有不同的函义
enum SPECIAL_GATHER_TYPE
{
	SPECIAL_GATHER_TYPE_JINGHUA = 1,		// 精华采集
	SPECIAL_GATHER_TYPE_GUILDBATTLE = 2,	// 公会争霸采集物
	SPECIAL_GATHER_TYPE_BIGCOIN = 3,		// 天赐铜币大铜币
	SPECIAL_GATHER_TYPE_RESERVE_2 = 4,		// 
	SPECIAL_GATHER_TYPE_GUILD_BONFIRE = 5,	// 仙盟篝火
	SPECIAL_GATHER_TYPE_GUILD_STATION_BOSS_GATHER = 6,	// 仙盟驻地boss采集物
	SPECIAL_GATHER_TYPE_CROSS_MINING = 7,	// 跨服挖矿
	SPEICAL_GATHER_TYPE_CROSS_FISHING = 8,	// 跨服钓鱼鱼篓
	SPECIAL_GATHER_TYPE_BOSS_TOMBSTONE = 9,	// boss墓碑
};

class GatherObj : public Obj
{
public:
	GatherObj();
	virtual ~GatherObj();

	void Init(GatherGenerater *gather_generater, int gather_id, int gather_time, int evil_add, bool disappear_after_gather,
		int disappear_s = 0, int disappear_gather_max = 0);

	int GatherId() { return m_gather_id; }
	int GatherTime(const UserID &user_id) { return m_gather_time; }
	bool HasGather() { return m_has_gather; }

	void Gather(Role *gathar_role);
	bool CanGather(Role *gather_role);

	virtual void Update(unsigned long interval, time_t now_second, unsigned int now_dayid);

	bool HasGenerater() { return NULL != m_gather_generater; }
	GatherGenerater *GetGatherGenerater() { return m_gather_generater; }
	void SetGenerater(GatherGenerater *g) { m_gather_generater = g; }

	void SetCanGatherMultUser(bool can_gather_mult_user) { m_can_gather_mult_user = can_gather_mult_user; }
	bool CanGatherMultUser() const { return m_can_gather_mult_user; }

	void SetSomeoneGathering(bool someone_gathering, Role *role);
	bool IsSomeoneGathering() { return m_is_someone_gathering; }
	ObjID GetGatheringRoleObjID() { return m_gathering_role_obj_id; }

	void *			operator new(size_t c);
	void			operator delete(void *m);

	void InitBonfire(GuildID guild_id, GuildName guild_name);

	GuildID GetBelongGuildID() { return m_belong_guildid; }
	void GetBelongGuildName(GuildName guild_name) { F_STRNCPY(guild_name, m_belong_guildname, sizeof(GuildName)); }
	bool IsBonfire();
	bool IsMillionaireBox();
	bool IsShenzhouGather();

	void SetSpecialGatherType(int special_gather_type) { m_special_gather_type = special_gather_type; }
	int GetSpecialGatherType() { return m_special_gather_type; }

	void OnGatherChange();

	long long GetData() { return m_data; }
	void SetData(long long data) { m_data = data; }

	void InitCrossFishingGather(Int64 unique_user_id, const GameName name);
	void GetBelongName(GameName own_name) { F_STRNCPY(own_name, m_own_name, sizeof(GameName)); }

	bool IsGatherMoreThan(Role *role, const int max_gather_times);

	const unsigned int GetDisappearTimestamp() { return m_disappear_timestamp; }
	const int GetLeftGatherTimes() { return m_disappear_gather_max - m_cur_gather_count; }
	
private:
	void RemoveOnGather(Role *gathar_role);
	bool CanGatherBonfire(Role *gathar_role, bool notice = true);
	void OnGatharBonfire(Role *gathar_role);
	void UpdateBonfire(unsigned long interval, time_t now_second, unsigned int now_dayid);
	
	int m_gather_id;															// 采集ID
	int m_gather_time;															// 采集时间
	GatherGenerater *m_gather_generater;										// 采集管理器 可以为NULL
	int m_evil_add;																// 罪恶值
	
	bool m_disappear_after_gather;												// 采集后是否消失
	bool m_has_gather;															// 是否已经被采集

	unsigned int m_disappear_timestamp;											// 消失时间戳
	int m_disappear_gather_max;													// 最大采集次数
	int m_cur_gather_count;														// 当前采集次数
	long long m_data;

	unsigned int m_bonfire_next_reward_time;									// 篝火下次时间奖励
	GuildID m_belong_guildid;													// 所属仙盟ID
	GuildName m_belong_guildname;												// 所属仙盟名字

	int m_special_gather_type;													// 特殊采集物类型

	bool m_can_gather_mult_user;												// 能否同时被多人采集
	GameName m_own_name;														// 采集物归属者名字
	bool m_is_someone_gathering;												// 是否有人正在采集
	ObjID m_gathering_role_obj_id;												// 不能被多人采集时，采集者的obj_id

	std::unordered_map<long long, int> m_gather_times_map;						// 玩家采集次数集合							
};

#endif

