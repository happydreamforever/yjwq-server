#include "roleconvertshop.hpp"
#include "convertshop.hpp"
#include "obj/character/role.h"
#include "engineadapter.h"

RoleConvertRecord::RoleConvertRecord() : m_role(NULL)
{

}

RoleConvertRecord::~RoleConvertRecord()
{

}

void RoleConvertRecord::SetRole(Role *role)
{
	m_role = role;
}

void RoleConvertRecord::Init(Role *role, const ConvertRecordParam &record_param)
{
	m_role = role;
	m_record_param = record_param;
}

void RoleConvertRecord::GetParam(ConvertRecordParam *record_param)
{
	if (NULL != record_param)
	{
		*record_param = m_record_param;
	}
}

void RoleConvertRecord::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid != now_dayid)
	{
		m_record_param.OnResetData();
		this->SendInfo();
	}
}

int RoleConvertRecord::GetRecordCount(int type, short seq)
{
	for (int i = 0; i < m_record_param.record_count && i < MAX_CONVERT_RECORD_ITEM_COUNT; ++ i)
	{
		const ConvertRecordItem &record_item = m_record_param.record_list[i];

		if (type == record_item.convert_type && seq == record_item.seq)
		{
			return record_item.convert_count;
		}
	}

	return 0;
}

int RoleConvertRecord::GetRedEquipConvertRecordCount(int seq)
{
	if (seq < 0 || seq >= MAX_RED_EQUIP_CONVERT_COUNT) return 0;

	return m_record_param.red_equip_convert_list[seq];
}

int RoleConvertRecord::GetLifetimeRecordCount(int type, short seq)
{
	if (type == ConvertShop::SCORE_TO_ITEM_TYPE_GOUYU && seq >= 0 && seq < MAX_GOUYU_CONVERT_TYPE)
	{
		return m_record_param.gouyu_convert[seq];
	}

	for (int i =0; i < m_record_param.lifetime_record_count && i < MAX_CONVERT_RECORD_ITEM_COUNT; ++ i)
	{
		const ConvertRecordItem &record_item = m_record_param.lifetime_record_list[i];

		if (type == record_item.convert_type && seq == record_item.seq)
		{
			return record_item.convert_count;
		}
	}

	return 0;
}

bool RoleConvertRecord::AddRecordCount(int convert_type, short seq, short convert_count, bool is_lifetime_limit_item)
{
	if (convert_type <= ConvertShop::SCORE_TO_ITEM_TYPE_INVALID || convert_type >= ConvertShop::SCORE_TO_ITEM_TYPE_MAX)
	{
		return false;
	}

	if (seq < 0 || seq >= Protocol::MAX_CONVERT_SCORE_TO_ITEM_NUM)
	{
		return false;
	}

	if (convert_type == ConvertShop::SCORE_TO_ITEM_TYPE_GOUYU)
	{
		if (seq < 0 || seq >= MAX_GOUYU_CONVERT_TYPE)
			return false;

		m_record_param.gouyu_convert[seq] += convert_count;

		this->SendInfo();
		return true;
	}

	if (is_lifetime_limit_item)
	{
		int lifetime_record_index = -1;

		for (int i = 0; i < m_record_param.lifetime_record_count && i < MAX_CONVERT_RECORD_ITEM_COUNT; ++ i)
		{
			const ConvertRecordItem &record_item = m_record_param.lifetime_record_list[i];

			if (convert_type == record_item.convert_type && seq == record_item.seq)
			{
				lifetime_record_index = i;
				break;
			}
		}

		if (-1 == lifetime_record_index)
		{
			if (m_record_param.lifetime_record_count < MAX_CONVERT_RECORD_ITEM_COUNT)
			{
				lifetime_record_index = m_record_param.lifetime_record_count;
				++ m_record_param.lifetime_record_count;
			}
		}

		if (lifetime_record_index >= 0 && lifetime_record_index < MAX_CONVERT_RECORD_ITEM_COUNT && lifetime_record_index < m_record_param.lifetime_record_count)
		{
			m_record_param.lifetime_record_list[lifetime_record_index].convert_type = static_cast<char>(convert_type);
			m_record_param.lifetime_record_list[lifetime_record_index].seq = seq;
			m_record_param.lifetime_record_list[lifetime_record_index].convert_count += convert_count;
		}
	}

	int record_index = -1;

	for (int i = 0; i < m_record_param.record_count && i < MAX_CONVERT_RECORD_ITEM_COUNT; ++ i)
	{
		const ConvertRecordItem &record_item = m_record_param.record_list[i];

		if (convert_type == record_item.convert_type && seq == record_item.seq)
		{
			record_index = i;
			break;
		}
	}

	if (-1 == record_index)
	{
		if (m_record_param.record_count >= MAX_CONVERT_RECORD_ITEM_COUNT)
		{
			return false;
		}
		else
		{
			record_index = m_record_param.record_count;
			++ m_record_param.record_count;
		}
	}

	if (record_index < 0 || record_index >= MAX_CONVERT_RECORD_ITEM_COUNT || record_index >= m_record_param.record_count)
	{
		return false;
	}

	m_record_param.record_list[record_index].convert_type = static_cast<char>(convert_type);
	m_record_param.record_list[record_index].seq = seq;
	m_record_param.record_list[record_index].convert_count += convert_count;

	this->SendInfo();

	return true;
}

void RoleConvertRecord::AddRedEquipConvertCount(int seq)
{
	if (seq < 0 || seq >= MAX_RED_EQUIP_CONVERT_COUNT) return;

	++m_record_param.red_equip_convert_list[seq];

	Protocol::SCRedEquipItemConvertSingleInfo reicsi;

	reicsi.seq = seq;
	reicsi.convert_count = m_record_param.red_equip_convert_list[seq];

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&reicsi, sizeof(reicsi));
}

void RoleConvertRecord::SendInfo()
{
	Protocol::SCConvertRecordInfo cri;
	cri.record_count = 0;
	cri.lifetime_record_count = 0;

	memcpy(cri.gouyu_convert_times, m_record_param.gouyu_convert, sizeof(cri.gouyu_convert_times));
	for (int i = 0; i < m_record_param.record_count && i < MAX_CONVERT_RECORD_ITEM_COUNT; ++ i)
	{
		cri.record_list[i] = m_record_param.record_list[i];
		++ cri.record_count;
	}

	for (int j = 0; j < m_record_param.lifetime_record_count && j < MAX_CONVERT_RECORD_ITEM_COUNT; ++ j)
	{
		cri.record_list[cri.record_count + j] = m_record_param.lifetime_record_list[j];
		++ cri.lifetime_record_count;
	}

	int send_len = sizeof(cri) - sizeof(cri.record_list[0]) * (MAX_CONVERT_RECORD_ITEM_COUNT * 2 - (cri.record_count + cri.lifetime_record_count));
	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&cri, send_len);
}

void RoleConvertRecord::SendRedEquipConvertInfo()
{
	Protocol::SCRedEquipItemConvertInfo reici;
	
	UNSTD_STATIC_CHECK(sizeof(reici.convert_count_list) == sizeof(m_record_param.red_equip_convert_list));
	memcpy(reici.convert_count_list, m_record_param.red_equip_convert_list, sizeof(reici.convert_count_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&reici, sizeof(reici));
}


