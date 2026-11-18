#ifndef __ROLE_CONVERT_SHOP_HPP__
#define __ROLE_CONVERT_SHOP_HPP__

#include "servercommon/struct/converrecordparam.hpp"

class Role;

class RoleConvertRecord
{
public:
	RoleConvertRecord();
	~RoleConvertRecord();

	void SetRole(Role *role);

	void Init(Role *role, const ConvertRecordParam &record_param);
	void GetParam(ConvertRecordParam *record_param);

	void OnDayChange(unsigned int old_dayid, unsigned int now_dayid);

	int GetRecordCount(int type, short seq);
	int GetRedEquipConvertRecordCount(int seq);
	int GetLifetimeRecordCount(int type, short seq);
	bool AddRecordCount(int convert_type, short seq, short convert_count, bool is_lifetime_limit_item);
	void AddRedEquipConvertCount(int seq);

	void SendInfo();
	void SendRedEquipConvertInfo();

private:
	Role *m_role;
	ConvertRecordParam m_record_param;
};

#endif // __ROLE_CONVERT_SHOP_HPP__


