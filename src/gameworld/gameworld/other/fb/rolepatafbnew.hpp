#ifndef __ROLE_FB_PATA_NEW__
#define __ROLE_FB_PATA_NEW__

class Role;

static const int PATA_FB_NEW_RANK_NUM = 10;

class RolePataFBNew
{
public:
	RolePataFBNew();
	~RolePataFBNew();

	void SetRole(Role *role) { m_role = role; }

	void Init(Role *role, short pass_level, short today_level, short shenqi_level, unsigned int last_flush_exp_timestamp, long long store_exp);
	void GetInitParam(short *pass_level, short *today_level, short *shenqi_level, unsigned int *last_flush_exp_timestamp, long long *store_exp);

	void OnRoleLogin();

	void Update(unsigned int now);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);
	bool CanEnter(int level);
	void OnFinish(int level);
	void AutoFBReq();

	int GetPassLevel() { return m_pass_level; }
	int GetTodayLevel() { return m_today_level; }

	void SendAllInfo();

	bool ActiveShenqiLevel(int pata_level);

	void ReCalcAttr(CharIntAttrs & base_add, bool is_recalc);

	void GetShenqiExp();

	void SendPataNewShenqiInfo();

	int GetAddExpPer();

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

	CharIntAttrs m_attrs_add;												// 各属性加成数值

	short m_pass_level;
	short m_today_level;
	short m_pata_shenqi_level;

	unsigned int m_next_flush_exp_timestamp;

	long long m_shenqi_store_exp;
	
};

#endif


