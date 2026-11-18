#ifndef __ROLE_PHASE_FB_HPP__
#define __ROLE_PHASE_FB_HPP__

#include "servercommon/fbdef.hpp"

class Role;

class RolePhaseFB
{
public:
	RolePhaseFB();
	~RolePhaseFB();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, const PhaseFbParam &phase_fb_param);
	void GetInitParam(PhaseFbParam *phase_fb_param);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	bool CanEnter(int fb_index);
	void OnEnterFB(int fb_index);
	void AddFBTodayTimes(int fb_index);

	void AutoFBReq(int fb_index);
	void SendInfo();

	int GetCurrFbIndex() { return m_param.curr_fb_index; }
	void OnPassLevel(int fb_index);
	bool IsPassLevel(int fb_index);

private:
	void OnJoinFb(int fb_type);

	Role *m_role;

	PhaseFbParam m_param;
};

#endif // __ROLE_PHASE_FB_HPP__


