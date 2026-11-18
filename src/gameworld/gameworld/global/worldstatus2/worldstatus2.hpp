// 此模块用于管理跨服gs全局数据

#ifndef __WORLD_STATUS2_HPP__
#define __WORLD_STATUS2_HPP__

class Role;

#include "iclockmodule.h"
#include "inetworkmodule.h"
#include "servercommon/struct/global/worldstatus2param.hpp"

enum WORLDSTATE2_DATA_STATUS
{			
	WORLDSTATE2_DATA_STATUS_INVALID = 0,						// 初始状态
	WORLDSTATE2_DATA_STATUS_LOADING,							// 数据加载中
	WORLDSTATE2_DATA_STATUS_LOAD_FINISH,						// 数据加载完成
	WORLDSTATE2_DATA_STATUS_MAX,
};

static const int WORLDSTATE2_SAVE_INTERVAL = 30;				// 半分钟回写一次

class WorldStatus2
{
	friend class RMIInitWorldStatus2BackObjectImpl;

public:
	static WorldStatus2 & Instance();

	void Init(const WorldStatus2Param &worldstatus2_param);

	void OnServerStart();
	void OnServerStop();

	void Update(unsigned long interval, time_t now_second);

	void OnEnterScene(Role *role);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void OnResetData(unsigned int old_dayid, unsigned int now_dayid);

	bool IsLoadFinish() const;

	//-------------------------------------------------------------------------------------------
	WeddingParam &GetWeddingParam() { return m_param.wedding_param; }
	char GetWeedingYuYueSeqByUID(int uid);

	CrossCloudPurchaseParam & GetCrossCloudPurchaseParam() { return m_param.cross_cloudpurchase_param; }

private:
	WorldStatus2();
	~WorldStatus2();

	bool LoadWorldStatus2(long long id_from);
	void LoadWorldStatus2Succ();

	bool SaveWorldStatus2(); 

	int m_data_state; 

	WorldStatus2Param m_param;
};

#endif // __WORLD_STATUS2_HPP__

