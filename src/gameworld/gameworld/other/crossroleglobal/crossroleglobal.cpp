#include "crossroleglobal.hpp"
#include "obj/character/role.h"
#include "global/globalrole/globalrolemanager.hpp"
#include "global/globalrole/globalrole.hpp"
#include "config/dynamiccapadjustconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "servercommon/serverconfig/crossconfig.hpp"
#include "global/guild/roleguild.hpp"

CrossRoleGlobal::CrossRoleGlobal() : m_role(NULL)
{
}

CrossRoleGlobal::~CrossRoleGlobal()
{
}

void CrossRoleGlobal::InitParam(Role *role, const RoleCrossGlobalData &cross_role_global_data)
{
	m_role = role;
	m_cross_role_global_data = cross_role_global_data;
}

void CrossRoleGlobal::GetInitParam(RoleCrossGlobalData *cross_role_global_data)
{
	GlobalRole *g_role = GLOBAL_ROLE_MGR.GetGlobalRole(m_role->GetUID());
	if (NULL == g_role)
	{
		return;
	}

	// 隐藏服不改变全局属性
	if (!CrossConfig::Instance().IsHiddenServer())
	{
		m_cross_role_global_data.ResetGlobalRole();

		g_role->GetCrossData(m_cross_role_global_data, m_role);
		m_role->GetRoleGuild()->GetCrossDate(m_cross_role_global_data);
	}

	*cross_role_global_data = m_cross_role_global_data;
}

void CrossRoleGlobal::ReCalcAttr(CharIntAttrs &base_add)
{
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_HP];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_GONGJI];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_FANGYU];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FUJIA_SHANGHAI] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_FUJIASHANGHAI];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_DIKANG_SHANGHAI] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_DIKANG_SHANGHAI];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_MINGZHONG];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_SHANBI];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_BAOJI];
	base_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += m_cross_role_global_data.attrs[CROSS_GLOBAL_ATTR_VALUE_TYPE_JIANREN];
}

int CrossRoleGlobal::GetUsingPetId()
{
	return m_cross_role_global_data.little_pet_cur_id;
}

void CrossRoleGlobal::SetSaveInWorldStatusModule(int type, int param_0, int param_1)
{
	// 跨服不改变
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	if (type >= ADJUST_CAP_TYPE_TITLE && type < ADJUST_CAP_TYPE_COUNT)
	{
		const int index = LOGIC_CONFIG->GetDynamicCapAdjustConfig().GetSubIndex({ type, param_0, param_1 });
		if (index >= 0)
		{
			const int flag_list_index = index / 32, sub_index = index % 32;
			const int flag_index = type * ADJUST_CAP_TYPE_FLAG_LENGTH + flag_list_index;
			if (flag_list_index >= 0 && flag_list_index < ADJUST_CAP_TYPE_FLAG_LENGTH)
			{
				unsigned int &flag = m_cross_role_global_data.adjust_cap_flag_list[flag_index];
				flag |= 1 << sub_index;
			}
		}
	}
}

void CrossRoleGlobal::ClearSaveInWorldStatusModule(int type, int param_0, int param_1)
{
	// 跨服不清除
	if (CrossConfig::Instance().IsHiddenServer())
	{
		return;
	}

	if (type >= ADJUST_CAP_TYPE_TITLE && type < ADJUST_CAP_TYPE_COUNT)
	{
		const int index = LOGIC_CONFIG->GetDynamicCapAdjustConfig().GetSubIndex({ type, param_0, param_1 });
		if (index >= 0)
		{
			const int flag_list_index = index / 32, sub_index = index % 32;
			const int flag_index = type * ADJUST_CAP_TYPE_FLAG_LENGTH + flag_list_index;
			if (flag_list_index >= 0 && flag_list_index < ADJUST_CAP_TYPE_FLAG_LENGTH)
			{
				unsigned int &flag = m_cross_role_global_data.adjust_cap_flag_list[flag_index];
				if (0 != (flag & (1 << sub_index)))
				{
					flag &= ~(1 << sub_index);
				}
			}
		}
	}
}

bool CrossRoleGlobal::CheckHaveSaveInWorldStatusModule(int type, int param_0, int param_1)
{
	if (type >= ADJUST_CAP_TYPE_TITLE && type < ADJUST_CAP_TYPE_COUNT)
	{
		const int index = LOGIC_CONFIG->GetDynamicCapAdjustConfig().GetSubIndex({ type, param_0, param_1 });
		if (index >= 0)
		{
			const int flag_list_index = index / 32, sub_index = index % 32;
			const int flag_index = type * ADJUST_CAP_TYPE_FLAG_LENGTH + flag_list_index;
			if (flag_list_index >= 0 && flag_list_index < ADJUST_CAP_TYPE_FLAG_LENGTH)
			{
				const unsigned int &flag = m_cross_role_global_data.adjust_cap_flag_list[flag_index];
				return 0 != (flag & (1 << sub_index));
			}
		}
	}

	return false;
}

void CrossRoleGlobal::ClearSaveInWorldStatueModule(int type)
{
	if (type >= ADJUST_CAP_TYPE_TITLE && type < ADJUST_CAP_TYPE_COUNT)
	{
		for (int i = 0; i < ADJUST_CAP_TYPE_FLAG_LENGTH; ++i)
		{
			m_cross_role_global_data.adjust_cap_flag_list[i] = 0;
		}
	}
}

const std::vector<CapAdjustKeyObj> & CrossRoleGlobal::GetKeyObj(int type)
{
	m_role_have_cap_vec_cache.clear();

	const std::map<CapAdjustKeyObj, int> &cfg_map = LOGIC_CONFIG->GetDynamicCapAdjustConfig().GetAdjustMap();
	for (auto iter = cfg_map.begin(); iter != cfg_map.end(); ++iter)
	{
		if (iter->first.cap_type == type)
		{
			const int index = iter->second;
			const int flag_list_index = index / 32, sub_index = index % 32;
			const int flag_index = type * ADJUST_CAP_TYPE_FLAG_LENGTH + flag_list_index;
			if (flag_list_index >= 0 && flag_list_index < ADJUST_CAP_TYPE_FLAG_LENGTH)
			{
				const unsigned int &flag = m_cross_role_global_data.adjust_cap_flag_list[flag_index];
				if (0 != (flag & (1 << sub_index)))
				{
					m_role_have_cap_vec_cache.push_back(iter->first);
				}
			}
		}
	}

	return m_role_have_cap_vec_cache;
}
