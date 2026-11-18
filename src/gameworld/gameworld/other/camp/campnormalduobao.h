#ifndef __CAMPNORMALDUOBAO_H__
#define __CAMPNORMALDUOBAO_H__

class Role;

class CampNormalDuobao
{
public:
	static CampNormalDuobao & Instance();

	void OnEnter(Role *role, int sceneid);
	void OnExist(Role *role);

protected:
	CampNormalDuobao();
	~CampNormalDuobao();
};

#endif

