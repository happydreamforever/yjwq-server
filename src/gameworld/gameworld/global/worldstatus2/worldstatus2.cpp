#include "worldstatus2.hpp"

#include "global/rmibackobjdef.h"
#include "internalcomm.h"
#include "engineadapter.h"
#include "world.h"
#include "global/usercache/usercache.hpp"
#include "config/logicconfigmanager.hpp"
#include "global/randactivity/randactivitymanager.hpp"
#include "global/crossrandactivity/crossramanagerlocal.hpp"
#include "global/droplog/droplogmanager.hpp"


WorldStatus2::WorldStatus2()
	: m_data_state(WORLDSTATE2_DATA_STATUS_INVALID)
{

}

WorldStatus2::~WorldStatus2()
{

}

void WorldStatus2::Init(const WorldStatus2Param &worldstatus2_param)
{
	memcpy(&m_param, &worldstatus2_param, sizeof(WorldStatus2Param));

	CrossRAManagerLocal::Instance().Init(m_param.cross_rand_activity_param, m_param.cross_rand_activity_big_param);

	DropLogManager::Instance().Init(m_param.drop_log_list_param);
	RandActivityManager::Instance().Init2(m_param.rand_activity_param2);

	this->LoadWorldStatus2Succ();
}

void WorldStatus2::OnServerStart()
{
	this->LoadWorldStatus2(0);
}

void WorldStatus2::OnServerStop()
{
	this->SaveWorldStatus2();
}

void WorldStatus2::Update(unsigned long interval, time_t now_second)
{
	if (WORLDSTATE2_DATA_STATUS_LOAD_FINISH != m_data_state) return;

	static time_t last_save_time = now_second;

	if (now_second >= last_save_time + WORLDSTATE2_SAVE_INTERVAL)
	{
		this->SaveWorldStatus2(); 

		last_save_time = now_second;
	}
}

void WorldStatus2::OnEnterScene(Role *role)
{

}

void WorldStatus2::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid) return;

	m_param.wedding_param.wedding_yuyue_flag = 0;
	memset(m_param.wedding_param.yuyue_info, 0, sizeof(m_param.wedding_param.yuyue_info));
}

void WorldStatus2::OnResetData(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid) return;
}

bool WorldStatus2::LoadWorldStatus2(long long id_from)
{
	if (WORLDSTATE2_DATA_STATUS_LOAD_FINISH == m_data_state) return false;

	m_data_state = WORLDSTATE2_DATA_STATUS_LOADING;

	RMIInitWorldStatus2BackObjectImpl *impl = new RMIInitWorldStatus2BackObjectImpl();

	RMIGlobalClient gc;
	gc.__bind_session(InternalComm::Instance().GetDBHandler().GetGlobalDB());
	return gc.InitWorldStatus2Asyn(id_from, impl);
}

void RMIInitWorldStatus2BackObjectImpl::InitWorldStatus2Ret(int ret, const WorldStatus2Param &worldstatus2_param)
{
	if (ret < 0)
	{
		printf(" RMIInitWorldStatus2BackObjectImpl::InitWorldStatus2Ret Failed \n");
		EngineAdapter::Instance().StopGame();
		return;
	}

	WorldStatus2::Instance().Init(worldstatus2_param);
}

void WorldStatus2::LoadWorldStatus2Succ()
{
	m_data_state = WORLDSTATE2_DATA_STATUS_LOAD_FINISH;
}

bool WorldStatus2::SaveWorldStatus2()
{
	CrossRAManagerLocal::Instance().GetInitParam(&m_param.cross_rand_activity_param, &m_param.cross_rand_activity_big_param);

	DropLogManager::Instance().GetInitParam(&m_param.drop_log_list_param);
	RandActivityManager::Instance().GetInitParam2(&m_param.rand_activity_param2);

	RMISaveWorldStatus2BackObjectImpl *impl = new RMISaveWorldStatus2BackObjectImpl();

	RMIGlobalClient gc;
	gc.__bind_session(InternalComm::Instance().GetDBHandler().GetGlobalDB());
	return gc.SaveWorldStatus2Asyn(m_param, impl);
}

WorldStatus2 & WorldStatus2::Instance()
{
	static WorldStatus2 ws;
	return ws;
}

bool WorldStatus2::IsLoadFinish() const
{
	return (WORLDSTATE2_DATA_STATUS_LOAD_FINISH == m_data_state);
}

char WorldStatus2::GetWeedingYuYueSeqByUID(int uid)
{
	for (int i = WEDDING_YUYUE_TIME_MAX - 1; i >= 0; --i)
	{
		if (uid == m_param.wedding_param.yuyue_info[i].role_id || uid == m_param.wedding_param.yuyue_info[i].lover_role_id)
		{
			return m_param.wedding_param.yuyue_info[i].wedding_yuyue_seq;
		}
	}

	return -1;
}