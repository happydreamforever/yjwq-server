#ifndef __ROLE_OTHER_FUNC_HPP__
#define __ROLE_OTHER_FUNC_HPP__
class Role;

class RoleOtherFunc
{
public:
	
	static void CheckTeamFbAssistReward(Role *team_leader_role, int team_fb_type, int mode);

private:
	RoleOtherFunc();
	~RoleOtherFunc();
};

#endif