#ifndef __ROLE_FB_PATA__
#define __ROLE_FB_PATA__

class Role;

class RolePataFB
{
public:
	RolePataFB();
	~RolePataFB();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, short pass_level, short today_level, char is_first_check_mojie_skill);
	void GetInitParam(short *pass_level, short *today_level, char *is_first_check_mojie_skill);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	bool CanEnter(int level);
	void OnFinish(int level);
	void AutoFBReq();

	int GetPassLevel() { return m_pass_level; }
	int GetTodayLevel() { return m_today_level; }

	void SendAllInfo();

	void SetPassTodayLevel(short pass, short today)
	{
		if (pass < today)
			return;
		m_pass_level = pass;
		m_today_level = today;
		SendAllInfo();
	}

private:
	Role *m_role;

	short m_pass_level;
	short m_today_level;

	char m_has_first_check_mojie_skill;
};

#endif


