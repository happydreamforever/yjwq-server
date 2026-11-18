#ifndef __ROLE_FB_SUOYAOTA_H__
#define __ROLE_FB_SUOYAOTA_H__

#include "servercommon/fbdef.hpp"

class Role;

namespace Protocol 
{
	class CSSuoyaotaFbOperaReq;
}

const static int SUOYAOTA_HARD_FB_PASS_STAR = 3;				// 锁妖塔副本精英本通关星数

class RoleSuoyaotaFb
{
public:
	RoleSuoyaotaFb();
	~RoleSuoyaotaFb();

	void SetRole(Role *role) { m_role = role; }
	void Init(Role *role, const SuoyaotaFbParam &param);
	void GetInitParam(SuoyaotaFbParam *param);
	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	void Update(time_t now_second, unsigned long interval);
	void OnRoleLogin();

	bool CanEnterFb(int fb_type, int chapter, int level);
	void OnEnterFb(int fb_type, int chapter, int level);
	void OnFbFinish(int fb_type, int chapter, int level, int star);
	void GetEnterFbParam(int &fb_type, int &chapter, int &level, int &star);
	bool GetNextLayerParam(int &fb_type, int &chapter, int &level);
	bool IsPassFb(int fb_type, int chapter, int level);

	void OnSuoyaotaOperaReq(Protocol::CSSuoyaotaFbOperaReq *tfor);
	void OnBuyPower(int fb_type, int buy_times);
	void OnFetchStarReward(int chapter, int seq);
	void OnSaodangFb(int fb_type, int chapter, int level);
	void OnSendTitleInfo();

	void SendFbInfo();
	void SendSingleLayerInfo(int fb_type, int chapter, int level);
	void ReducePower(int reduce_power);
	void AddPower(int add_power);
	void SendPowerInfo();

	bool AddPowerNotLimit(int add_power);

	time_t GetNextRecoverTimestamp(time_t timestamp);

private:

	Role *m_role;
	SuoyaotaFbParam m_param;
};

#endif