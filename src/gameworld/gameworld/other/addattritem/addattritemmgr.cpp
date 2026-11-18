#include "addattritemmgr.hpp"
#include "addattritemconfig.hpp"
#include "config/logicconfigmanager.hpp"
#include "obj/character/role.h"
#include "other/capability/capability.hpp"

AddAttrItemMgr::AddAttrItemMgr() : m_role(nullptr)
{
	
}

void AddAttrItemMgr::Init(Role *role, const AddAttrItemParam &param)
{
	m_role = role;
	m_param = param;
}

void AddAttrItemMgr::GetInitParam(AddAttrItemParam *param)
{
	*param = m_param;
}

void AddAttrItemMgr::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();

		int cfg_count = LOGIC_CONFIG->GetAddAttrItemConfig().GetAttrCfgCount();
		for (int i = 0; i < cfg_count && i < ADD_ATTR_ITEM_MAX_TYPE_COUNT; ++i)
		{
			if (m_param.use_count_list[i] > 0)
			{
				auto cfg = LOGIC_CONFIG->GetAddAttrItemConfig().GetAttrCfgByIndex(i);
				if (nullptr != cfg)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += cfg->maxhp * m_param.use_count_list[i];
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += cfg->gongji * m_param.use_count_list[i];
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += cfg->fangyu * m_param.use_count_list[i];
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += cfg->mingzhong * m_param.use_count_list[i];
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += cfg->shanbi * m_param.use_count_list[i];
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += cfg->baoji * m_param.use_count_list[i];
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += cfg->jianren * m_param.use_count_list[i];
				}
			}
		}

		m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_ADD_ATTR_ITEM, m_attrs_add);
	}

	base_add.Add(m_attrs_add.m_attrs);
	base_add.AddPercent(m_attrs_add.m_percent_attrs);
}

bool AddAttrItemMgr::OnUseItem(ItemID item_id, int num)
{
	if (num > 0)
	{
		auto cfg_pointer = LOGIC_CONFIG->GetAddAttrItemConfig().GetAttrCfgByItemId(item_id);
		if (nullptr != cfg_pointer)
		{
			int cfg_count = LOGIC_CONFIG->GetAddAttrItemConfig().GetAttrCfgCount();
			if (cfg_pointer->index >= 0 && cfg_pointer->index < cfg_count && cfg_pointer->index < ADD_ATTR_ITEM_MAX_TYPE_COUNT)
			{
				m_param.use_count_list[cfg_pointer->index] += num;
				m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_ADD_ATTR_ITEM);
				return true;
			}
		}
	}

	return false;
}
