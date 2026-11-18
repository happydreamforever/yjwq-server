#include "shenzhouweapon.hpp"
#include "obj/character/role.h"
#include "config/logicconfigmanager.hpp"
#include "item/itemextern.hpp"
#include "servercommon/errornum.h"
#include "servercommon/string/gameworldstr.h"
#include "world.h"
#include "protocal/msgshenzhouweapon.h"
#include "servercommon/noticenum.h"
#include "obj/character/attribute.hpp"
#include "effect/skilleffect/effectonce.hpp"
#include "item/itemgriddata.h"
#include "scene/activityshadow/activityshadow.hpp"
#include "other/route/mailroute.hpp"
#include "protocal/msgitem.h"
#include "protocal/msgrole.h"
#include "other/shenzhouweapon/shenzhouweaponconfig.hpp"
#include "item/knapsack.h"
#include "other/shop/roleshop.hpp"
#include "other/capability/capability.hpp"
#include "other/sublock/sublock.hpp"
#include "servercommon/activedegreedef.hpp"
#include "other/activedegree/activedegree.hpp"
#include "other/event/eventhandler.hpp"
#include "item/itempool.h"
#include "other/magicalprecious/magicalpreciouscfg.hpp"
#include "other/magicalprecious/magicalprecious.hpp"

ShenzhouWeapon::ShenzhouWeapon() : m_role(NULL), m_last_gather_time(0)
{
}

ShenzhouWeapon::~ShenzhouWeapon()
{

}

void ShenzhouWeapon::InitParam(Role *role, const ShenzhouWeaponParam &param)
{
	m_role = role;
	m_param = param;

	ShenzhouBoxCfg & box_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxCfg();
	m_param.box_id = box_cfg.box_id;

	for (int i = 0; i < SHENZHOU_WEAPON_COUNT; i++)
	{
		if (0 == (m_param.xilian_data[i].xilian_slot_open_falg & (1 << 0)))
		{
			const SZXilianOpenCfg *xilian_open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianOpenCfg(i, 0);
			if (NULL != xilian_open_cfg)
			{
				if (m_role->GetLevel() >= xilian_open_cfg->open_level)
				{
					m_param.xilian_data[i].xilian_slot_open_falg |= (1 << 0);
					this->XilianOneReq(i, 0, XL_COUMME_COLOR_FREE, false);
				}
			}
		}
	}
}

void ShenzhouWeapon::GetInitParam(ShenzhouWeaponParam *param)
{
	*param = m_param;

	ShenzhouBoxCfg & box_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxCfg();
	m_param.box_id = box_cfg.box_id;
}

void ShenzhouWeapon::ReCalcAttr(CharIntAttrs &base_add, bool is_recalc)
{
	if (is_recalc)
	{
		m_attrs_add.Reset();
		CharIntAttrs identity_attrs_add; identity_attrs_add.Reset();
		CharIntAttrs slot_part_attrs_add; slot_part_attrs_add.Reset();
		CharIntAttrs suit_attrs_add; suit_attrs_add.Reset();
		int xilian_total_star[SHENZHOU_WEAPON_COUNT] = { 0 };

		// 鉴定等级加成
		const ShenzhouIdentifyLevelCfg::AttributeConfig *identigy_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyAttributeCfg(m_param.identify_level, m_param.identify_star_level);
		if (NULL != identigy_cfg)
		{
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += identigy_cfg->maxhp;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += identigy_cfg->gongji;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += identigy_cfg->fangyu;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += identigy_cfg->mingzhong;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += identigy_cfg->shanbi;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += identigy_cfg->baoji;
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += identigy_cfg->jianren;

			identity_attrs_add.AddAttrs(&m_attrs_add);
		}

		// 每个器件，每个部位等级加成
		for (int hunqi_id = 0; hunqi_id < SHENZHOU_WEAPON_COUNT; hunqi_id++)
		{
			CharIntAttrs temp_attrs_add;
			temp_attrs_add.Reset();

			int extra_add_per = 0;

			// 魂器部件属性
			for (int slot = 0; slot < SHENZHOU_WEAPON_SLOT_COUNT; slot++)
			{
				const ShenzhouSlotAttrCfg::LevelItemConfig *slot_attr_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetSlotLevelAttrCfg(hunqi_id, slot, m_param.weapon_data[hunqi_id].weapon_slot_level[slot]);
				if (NULL == slot_attr_cfg) continue;

				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += slot_attr_cfg->maxhp;
				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += slot_attr_cfg->gongji;
				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += slot_attr_cfg->fangyu;
				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += slot_attr_cfg->baoji;
				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += slot_attr_cfg->jianren;
				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += slot_attr_cfg->mingzhong;
				temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += slot_attr_cfg->shanbi;
			}

			slot_part_attrs_add.AddAttrs(&temp_attrs_add);

			// 炼魂元素属性
			for (int element = 0; element < SHENZHOU_ELEMET_MAX_TYPE; element++)
			{
				const ShenzhouElementCfg::ShenzhouElementLevelCfg *element_attr_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetElemetLevelAttrCfg(hunqi_id, element, m_param.weapon_data[hunqi_id].element_level[element]);
				if (NULL != element_attr_cfg)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += element_attr_cfg->maxhp;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += element_attr_cfg->gongji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += element_attr_cfg->fangyu;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += element_attr_cfg->baoji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += element_attr_cfg->jianren;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += element_attr_cfg->mingzhong;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += element_attr_cfg->shanbi;
					extra_add_per += element_attr_cfg->attr_add_per;
				}
			}

			// 炼魂元素万分比加成
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * (extra_add_per * ROLE_ATTR_PER));
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * (extra_add_per * ROLE_ATTR_PER));
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * (extra_add_per * ROLE_ATTR_PER));
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * (extra_add_per * ROLE_ATTR_PER));
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * (extra_add_per * ROLE_ATTR_PER));
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * (extra_add_per * ROLE_ATTR_PER));
			temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * (extra_add_per * ROLE_ATTR_PER));

			m_attrs_add.Add(temp_attrs_add.m_attrs);

			CharIntAttrs hunyin_base_attr;

			// 魂印属性
			for (int hunyin_slot = 0; hunyin_slot < SHENZHOU_HUNYIN_MAX_SLOT; hunyin_slot++)
			{
				temp_attrs_add.Reset();

				// 魂印属性
				const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(m_param.weapon_data[hunqi_id].hunyin_slot[hunyin_slot].hunyin_id);
				if (NULL != hunyin_cfg && !hunyin_cfg->special_hunyin)
				{
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += hunyin_cfg->maxhp;
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += hunyin_cfg->gongji;
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += hunyin_cfg->fangyu;
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += hunyin_cfg->baoji;
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += hunyin_cfg->jianren;
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += hunyin_cfg->mingzhong;
					temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += hunyin_cfg->shanbi;

					m_attrs_add.Add(temp_attrs_add.m_attrs);
					suit_attrs_add.Add(temp_attrs_add.m_attrs);
					hunyin_base_attr.Add(temp_attrs_add.m_attrs);
				}

				// 灵枢属性
				const ShenzhouLingshuLevelCfg::LingshuLevelCfg *hunyin_slot_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetLingshuLevelAttrCfg(hunqi_id, hunyin_slot, m_param.weapon_data[hunqi_id].hunyin_slot[hunyin_slot].lingshu_level);
				if (NULL != hunyin_slot_cfg)
				{
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += hunyin_slot_cfg->maxhp;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += hunyin_slot_cfg->gongji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += hunyin_slot_cfg->fangyu;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += hunyin_slot_cfg->baoji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += hunyin_slot_cfg->jianren;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += hunyin_slot_cfg->mingzhong;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += hunyin_slot_cfg->shanbi;

					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += hunyin_slot_cfg->maxhp;
					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += hunyin_slot_cfg->gongji;
					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += hunyin_slot_cfg->fangyu;
					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += hunyin_slot_cfg->baoji;
					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += hunyin_slot_cfg->jianren;
					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += hunyin_slot_cfg->mingzhong;
					suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += hunyin_slot_cfg->shanbi;

					if (hunyin_slot_cfg->add_per > 0)
					{
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));

						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
						suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<Attribute>(temp_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * (hunyin_slot_cfg->add_per * ROLE_ATTR_PER));
					}
				}
			}

			// 特殊魂印属性
			int special_hunyin_total_add_per = 0;
			for (int hunyin_slot = 0; hunyin_slot < SHENZHOU_SPECIAL_HUNYIN_SLOT_COUNT; hunyin_slot++)
			{
				const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(m_param.special_hunyin_slot[hunqi_id][hunyin_slot].hunyin_id);
				if (NULL != hunyin_cfg && hunyin_cfg->special_hunyin)
				{
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += hunyin_cfg->maxhp;
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += hunyin_cfg->gongji;
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += hunyin_cfg->fangyu;
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += hunyin_cfg->baoji;
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += hunyin_cfg->jianren;
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += hunyin_cfg->mingzhong;
					hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += hunyin_cfg->shanbi;

					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += hunyin_cfg->maxhp;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += hunyin_cfg->gongji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += hunyin_cfg->fangyu;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += hunyin_cfg->baoji;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += hunyin_cfg->jianren;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += hunyin_cfg->mingzhong;
					m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += hunyin_cfg->shanbi;

					special_hunyin_total_add_per += hunyin_cfg->attr_per_add;
				}
			}

			// 特殊魂印百分比加成
			if (special_hunyin_total_add_per > 0)
			{
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * ROLE_ATTR_PER * special_hunyin_total_add_per);
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * ROLE_ATTR_PER * special_hunyin_total_add_per);
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * ROLE_ATTR_PER * special_hunyin_total_add_per);
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * ROLE_ATTR_PER * special_hunyin_total_add_per);
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * ROLE_ATTR_PER * special_hunyin_total_add_per);
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * ROLE_ATTR_PER * special_hunyin_total_add_per);
				hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] =
					static_cast<Attribute>(hunyin_base_attr.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * ROLE_ATTR_PER * special_hunyin_total_add_per);

				m_attrs_add.AddAttrs(&hunyin_base_attr);

				hunyin_base_attr.Reset();
			}

			// 魂印套装属性
			const ShenzhouHunyinSuitCfg *hunyin_suit = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunyinSuitCfg(hunqi_id, m_param.weapon_data[hunqi_id].hunyin_suit_level);
			if (NULL != hunyin_suit)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += hunyin_suit->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += hunyin_suit->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += hunyin_suit->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += hunyin_suit->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += hunyin_suit->jianren;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += hunyin_suit->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += hunyin_suit->shanbi;
			}

			// 魂器洗炼属性
			for (int xilian_slot = 0; xilian_slot < SHENZHOU_HUNYIN_MAX_SLOT; xilian_slot++)
			{
				xilian_total_star[hunqi_id] += m_param.xilian_data[hunqi_id].xilian_shuxing_star[xilian_slot];
				int shuxing_type = m_param.xilian_data[hunqi_id].xilian_shuxing_type[xilian_slot];
				int shuxing_value = m_param.xilian_data[hunqi_id].xilian_shuxing_value[xilian_slot];
				int real_type = TransformXilianAttrType(shuxing_type);
				if (real_type < CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP || real_type > CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN)
				{
					continue;
				}

				if (shuxing_type >= XL_SHUXING_TYPE_MAXHP && shuxing_type <= XL_SHUXING_TYPE_JIANREN)
				{
					m_attrs_add.m_attrs[real_type] += shuxing_value;
				}
				else if (shuxing_type >= XL_SHUXING_TYPE_HUNQI_LEVEL_MAXHP_PER && shuxing_type <= XL_SHUXING_TYPE_HUNQI_LEVEL_JIANREN_PER)
				{
					slot_part_attrs_add.m_percent_attrs[real_type] += shuxing_value;
				}
				else if (shuxing_type >= XL_SHUXING_TYPE_HUNQI_IDENTIFY_MAXHP_PER && shuxing_type <= XL_SHUXING_TYPE_HUNQI_IDENTIFY_JIANREN_PER)
				{
					identity_attrs_add.m_percent_attrs[real_type] += shuxing_value;
				}
			}

			// 洗炼套装属性
			const SZXilianSuitCfg *xilian_suit_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianSuitCfg(hunqi_id, xilian_total_star[hunqi_id]);
			if (NULL != xilian_suit_cfg)
			{
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += xilian_suit_cfg->maxhp;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += xilian_suit_cfg->gongji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += xilian_suit_cfg->fangyu;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += xilian_suit_cfg->baoji;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += xilian_suit_cfg->jianren;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += xilian_suit_cfg->mingzhong;
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += xilian_suit_cfg->shanbi;

				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
				m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<Attribute>(suit_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * (xilian_suit_cfg->add_per * ROLE_ATTR_PER));
			}
		}

		// 洗炼属性万分比加成
		{
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<Attribute>(identity_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * (identity_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * ROLE_ATTR_PER));

			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] * ROLE_ATTR_PER));
			m_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += static_cast<Attribute>(slot_part_attrs_add.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * (slot_part_attrs_add.m_percent_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] * ROLE_ATTR_PER));
		}
	}

	m_role->GetCapability()->ReCalcCap(CAPABILITY_TYPE_SHENZHOU_WEAPON, m_attrs_add);
	base_add.Add(m_attrs_add.m_attrs);
}

void ShenzhouWeapon::Update(unsigned int now_second)
{

}

void ShenzhouWeapon::OnDayChange(unsigned int old_dayid, unsigned int now_dayid)
{
	if (old_dayid == now_dayid)
	{
		return;
	}

	m_param.today_gather_times = 0;
	m_param.today_buy_gather_times = 0;
	m_param.today_exchange_identify_exp_times = 0;
	m_param.today_open_box_free_num = 0;
	m_param.last_free_open_box_time = 0;

	m_param.normal_item_num = 0;
	m_param.rare_item_num = 0;
	m_param.unique_item_num = 0;
	m_param.today_help_box_num = 0;
	m_param.day_free_xilian_times = 0;

	this->SendBaseInfo();
}

void ShenzhouWeapon::OnAttack(ObjID attacker, UInt16 skill_id, Attribute &delta_hp, bool from_skill)
{
	Attribute change_hp = this->PerformWeaponSkill(WEAPON_SKILL_ABSORB_HARM, attacker, NULL, skill_id, delta_hp);
	if (0 != change_hp)
	{
		delta_hp += change_hp;
	}
}

void ShenzhouWeapon::OnHurtOther(Character *target, int skill_id, int &injure, int target_index, int &passive_flag)
{
	Attribute change_hp = this->PerformWeaponSkill(WEAPON_SKILL_ADD_HARM_ON_MONSTER, 0, target, skill_id, injure);
	change_hp += this->PerformWeaponSkill(WEAPON_SKILL_ADD_HARM_ON_ROLE, 0, target, skill_id, injure);
	change_hp += this->PerformWeaponSkill(WEAPON_SKILL_CAUSE_MORE_HARM, 0, target, skill_id, injure);
	change_hp += this->PerformWeaponSkill(WEAPON_SKILL_ADD_HARM_ON_DEBUFF_ROLE, 0, target, skill_id, injure);
	change_hp += this->PerformWeaponSkill(WEAPON_SKILL_ZHANSHA, 0, target, skill_id, injure);
	if (0 != change_hp)
	{
		injure += change_hp;
	}
}

Attribute ShenzhouWeapon::PerformWeaponSkill(int skill_type, ObjID attacker, Character *target, UInt16 skill_id, Attribute hp)
{
	unsigned int now_sec = static_cast<unsigned int>(EngineAdapter::Instance().Time());
	int change_hp = 0;

	for(int i = 0; i < SHENZHOU_WEAPON_COUNT; i++)
	{
		ShenzhouWeaponParam::WeaponData &weapon_data = m_param.weapon_data[i];

		if (weapon_data.weapon_level <= 0) continue;

		ShenzhouSkillCfg *skill_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetWeaponSkillCfg(i, weapon_data.weapon_level);
		if (NULL == skill_cfg) continue;

		if (WEAPON_SKILL_INVALID_TYPE == skill_cfg->skill_type || skill_type != skill_cfg->skill_type) continue;

		if (0 != skill_cfg->param_1 && now_sec <= weapon_data.perform_skill_last_time + skill_cfg->param_1) continue;

		switch(skill_type)
		{
		case WEAPON_SKILL_ABSORB_HARM:
			{
				if (hp < 0)
				{
					int rand_num = rand() % 10000;

					if (rand_num < skill_cfg->param_2)
					{
						Attribute temp_delta_hp = static_cast<int>(-hp * (skill_cfg->param_3 * ROLE_ATTR_PER));
						change_hp -= hp;
						m_role->ChangeHp(&temp_delta_hp, true);
						weapon_data.perform_skill_last_time = now_sec;
						return change_hp;
					}
				}
			}
			break;

		case WEAPON_SKILL_ADD_HARM_ON_MONSTER:
			{
				if (NULL != target && Obj::OBJ_TYPE_MONSTER == target->GetObjType())
				{
					if(hp > 0)
					{
						change_hp = static_cast<int>(hp * (skill_cfg->param_2 * ROLE_ATTR_PER));
						return change_hp;
					}
				}
			}
			break;

		case WEAPON_SKILL_ADD_HARM_ON_ROLE:
			{
				if (NULL != target && Obj::OBJ_TYPE_ROLE == target->GetObjType())
				{
					if(hp > 0)
					{
						int target_max_hp = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
						int target_cur_hp = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
						int trigger_hp = static_cast<int>(target_max_hp * (skill_cfg->param_2 * ROLE_ATTR_PER));

						if (target_cur_hp < trigger_hp)
						{
							change_hp = static_cast<int>(hp * (skill_cfg->param_3 * ROLE_ATTR_PER));
							return change_hp;
						}
					}
				}
			}
			break;

		case WEAPON_SKILL_CAUSE_MORE_HARM:
			{
				if (hp > 0)
				{
					int rand_num = rand() % 10000;

					if (rand_num < skill_cfg->param_2)
					{
						change_hp = static_cast<int>(hp * ((skill_cfg->param_3 - 10000) * ROLE_ATTR_PER));
						weapon_data.perform_skill_last_time = now_sec;
						return change_hp;
					}
				}
			}
			break;

		case WEAPON_SKILL_ADD_HARM_ON_DEBUFF_ROLE:
			{
				if (NULL != target && Obj::OBJ_TYPE_ROLE == target->GetObjType())
				{
					if (hp > 0)
					{
						if (target->IsXuanYun() || target->IsChiHuan())
						{
							change_hp = static_cast<int>(hp * (skill_cfg->param_2 * ROLE_ATTR_PER));
							return change_hp;
						}
					}
				}
			}
			break;

		case WEAPON_SKILL_ZHANSHA:
			{
				if (NULL != target && Obj::OBJ_TYPE_ROLE == target->GetObjType())
				{
					if(hp > 0)
					{
						int target_max_hp = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
						int target_cur_hp = target->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP);
						int trigger_hp = static_cast<int>(target_max_hp * (skill_cfg->param_2 * ROLE_ATTR_PER));

						if (target_cur_hp < trigger_hp)
						{
							int rand_num = rand() % 10000;
							if (rand_num < skill_cfg->param_3)
							{
								change_hp = target_cur_hp;
								weapon_data.perform_skill_last_time = now_sec;
								return change_hp;
							}
						}
					}
				}
			}
			break;

		default:
			break;	
		}
	}

	return change_hp;
}

void ShenzhouWeapon::GMAddIdentifyExp(int exp)
{
	m_param.identify_exp += exp;
	if (m_param.identify_exp < 0)
	{
		m_param.identify_exp = 0;
	}

	this->SendBaseInfo();
}

void ShenzhouWeapon::GMAddShenzhouExp(int exp)
{
	m_param.hunqi_jinghua += exp;
	m_param.lingshu_exp += exp;
	if (m_param.hunqi_jinghua < 0)
	{
		m_param.hunqi_jinghua = 0;
	}

	if (m_param.lingshu_exp < 0)
	{
		m_param.lingshu_exp = 0;
	}

	this->SendBaseInfo();
}

void ShenzhouWeapon::OpenXilianSlot(int hunqi, int slot)
{
	if (hunqi < 0 || hunqi >= SHENZHOU_WEAPON_COUNT) return;

	if (slot < 0 || slot >= SHENZHOU_HUNYIN_MAX_SLOT) return;

	const SZXilianOpenCfg *open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianOpenCfg(hunqi, slot);
	if (NULL == open_cfg) return;

	if (slot != 0 && open_cfg->gold_cost <= 0)
	{
		return;
	}

	ShenzhouWeaponParam::XilianData &xilian_data = m_param.xilian_data[hunqi];
	if (0 != (xilian_data.xilian_slot_open_falg & (1 << slot)))
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_XILIAN_OPEN_SLOT_LIMIT);
		return;
	}

	if (m_role->GetLevel() < open_cfg->open_level)
	{
		return;
	}

	if (open_cfg->gold_cost > 0 && !m_role->GetKnapsack()->GetMoney()->UseAllGold(open_cfg->gold_cost, "SZOpenXilianSlot"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	xilian_data.xilian_slot_open_falg |= (1 << slot);
	this->XilianOneReq(hunqi, slot, XL_COUMME_COLOR_FREE);
}

void ShenzhouWeapon::XilianReq(int hunqi, int lock_flag, int xilian_comsume_color, bool is_auto_buy, bool is_free)
{
	if (hunqi < 0 || hunqi >= SHENZHOU_WEAPON_COUNT) return;

	if (xilian_comsume_color <= XL_COUMME_COLOR_INVALID || xilian_comsume_color >= XL_COUMME_COLOR_MAX) return;

	if (m_param.xilian_data[hunqi].xilian_slot_open_falg == 0)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_XILIAN_NOT_OPEN);
		return;
	}

	if (is_free)
	{
		const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
		if (m_param.day_free_xilian_times >= other_cfg.free_xilian_times)
		{
			m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_XILIAN_FREE_TIMES_LIMIT);
			return;
		}

		xilian_comsume_color = XL_COUMME_COLOR_FREE;
	}

	// 计算锁定属性条数
	int lock_num = 0;
	for (int i = 0; i < SHENZHOU_HUNYIN_MAX_SLOT; i++)
	{
		if (0 != (lock_flag & (1 << i)))
		{
			++lock_num;
		}
	}

	const SZXilianLockCfg *lock_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianLockCfg(lock_num);
	if (NULL == lock_cfg) return;

	const int star_count_total_weight = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianConsuemeTotalWeight(xilian_comsume_color);
	if (star_count_total_weight <= 0) return;

	const int default_star_total_weight = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianConsuemeTotalWeight(XL_COUMME_COLOR_FREE);
	if (default_star_total_weight <= 0) return;

	const SZXilianComsumeCfg *comsume_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianConsumeCfg(xilian_comsume_color);
	if (NULL == comsume_cfg) return;

	const SZXilianComsumeCfg *default_comsume_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianConsumeCfg(XL_COUMME_COLOR_FREE);
	if (NULL == default_comsume_cfg) return;

	const int shuxing_total_weight = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianShuxingTotalWeight(hunqi);
	if (shuxing_total_weight <= 0) return;

	std::map<int, std::map<int, SZXilianShuxingCfg> > &shuxing_map = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianShuxingMap();
	if (shuxing_map.find(hunqi) == shuxing_map.end()) return;

	std::map<int, SZXilianShuxingCfg> &hunqi_shuxing_map = shuxing_map[hunqi];

	static ItemExtern::ItemConsumeList consume_list; consume_list.Reset();
	if (!is_free)
	{
		// 获取可消耗的背包材料列表
		short stuff_count = 0;
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[stuff_count].item_id = comsume_cfg->consume_item.item_id;
		stuff_list[stuff_count].num = comsume_cfg->consume_item.num;
		stuff_list[stuff_count].buyable = is_auto_buy;
		++stuff_count;

		if (lock_num > 0)
		{
			stuff_list[stuff_count].item_id = lock_cfg->lock_comsume_item.item_id;
			stuff_list[stuff_count].num = lock_cfg->lock_comsume_item.num;
			stuff_list[stuff_count].buyable = is_auto_buy;
			++stuff_count;
		}

		if (!ItemExtern::NewGetConsumeListByOrder(m_role, false, stuff_count, stuff_list, &consume_list, true))
		{
			return;
		}
	}

	int notic_num = 0;
	int notic_star_list[SHENZHOU_HUNYIN_MAX_SLOT] = { 0 };
	static ShenzhouWeaponParam::XilianData temp_xilian_data;
	temp_xilian_data.Reset();
	temp_xilian_data.xilian_slot_open_falg = m_param.xilian_data[hunqi].xilian_slot_open_falg;

	// 保底星数的slot_idx
	int rand_baodi_slot_idx = -1;

	{
		int xilian_slot_idx_num = 0;
		int xilian_slot_idx_list[SHENZHOU_HUNYIN_MAX_SLOT] = { 0 };

		for (int i = 0; i < SHENZHOU_HUNYIN_MAX_SLOT; ++i)
		{
			if (0 != (temp_xilian_data.xilian_slot_open_falg & (1 << i)))
			{
				if (0 == (lock_flag & (1 << i)))
				{
					xilian_slot_idx_list[xilian_slot_idx_num] = i;
					++xilian_slot_idx_num;
				}
			}
		}
		// 随机一个保底slot_idx
		if (xilian_slot_idx_num > 0)
		{
			int index = RandomNum(xilian_slot_idx_num);
			rand_baodi_slot_idx = xilian_slot_idx_list[index];
		}
	}

	for (int xilian_times = 0; xilian_times < SHENZHOU_HUNYIN_MAX_SLOT; xilian_times++)
	{
		if (0 == (temp_xilian_data.xilian_slot_open_falg & (1 << xilian_times)))
		{
			continue;
		}

		if (0 != (lock_flag & (1 << xilian_times)))
		{
			temp_xilian_data.xilian_shuxing_type[xilian_times] = m_param.xilian_data[hunqi].xilian_shuxing_type[xilian_times];
			temp_xilian_data.xilian_shuxing_star[xilian_times] = m_param.xilian_data[hunqi].xilian_shuxing_star[xilian_times];
			temp_xilian_data.xilian_shuxing_value[xilian_times] = m_param.xilian_data[hunqi].xilian_shuxing_value[xilian_times];
		}
		else
		{
			// 随机一种类型属性
			std::map<int, SZXilianShuxingCfg>::iterator iter = hunqi_shuxing_map.begin();
			int rand_shuxing_weight_value = rand() % shuxing_total_weight;
			int rand_shuxing_type = XL_SHUXING_TYPE_INVALID;
			for (; iter != hunqi_shuxing_map.end(); iter++)
			{
				if (rand_shuxing_weight_value < iter->second.type_weight)
				{
					rand_shuxing_type = iter->second.shuxing_type;
					break;
				}
				else
				{
					rand_shuxing_weight_value -= iter->second.type_weight;
				}
			}

			const SZXilianShuxingCfg *shuxing_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianShuxingCfg(hunqi, rand_shuxing_type);
			if (NULL == shuxing_cfg) return;

			// 随机属性的星数
			int rand_star = 0;

			// 保底的用消耗材料颜色的权重配置去随机星数，其他的用默认的
			if (rand_baodi_slot_idx == xilian_times)
			{
				int rand_star_value = rand() % star_count_total_weight;

				for (int j = 0; j < SHENZHOU_XILIAN_MAX_STAR_COUNT; j++)
				{
					if (rand_star_value < comsume_cfg->star_weight[j])
					{
						rand_star = j + 1;
						break;
					}
					else
					{
						rand_star_value -= comsume_cfg->star_weight[j];
					}
				}
			}
			else 
			{
				int rand_star_value = rand() % default_star_total_weight;

				for (int j = 0; j < SHENZHOU_XILIAN_MAX_STAR_COUNT; j++)
				{
					if (rand_star_value < default_comsume_cfg->star_weight[j])
					{
						rand_star = j + 1;
						break;
					}
					else
					{
						rand_star_value -= default_comsume_cfg->star_weight[j];
					}
				}
			}

			if (rand_star <= 0 || rand_star > SHENZHOU_XILIAN_MAX_STAR_COUNT) return;

			int rand_shuxing_value = RandomNum(shuxing_cfg->star_min[rand_star - 1], shuxing_cfg->star_max[rand_star - 1] + 1);
			if (rand_shuxing_value <= 0) return;

			temp_xilian_data.xilian_shuxing_type[xilian_times] = rand_shuxing_type;
			temp_xilian_data.xilian_shuxing_star[xilian_times] = rand_star;
			temp_xilian_data.xilian_shuxing_value[xilian_times] = rand_shuxing_value;

			if (rand_star >= 7 && notic_num >= 0 && notic_num < SHENZHOU_HUNYIN_MAX_SLOT)
			{
				notic_star_list[notic_num++] = rand_star;
			}
		}
	}

	if (!is_free)
	{
		// 消耗
		if (consume_list.need_gold_num > 0 || consume_list.need_bind_gold_num > 0)
		{
			long long consume_gold = consume_list.need_gold_num, consume_gold_bind = consume_list.need_bind_gold_num;
			//if (xilian_comsume_color > XL_COUMME_COLOR_BLUE)
			//{
			//	if (!m_role->GetKnapsack()->GetMoney()->UseGold(consume_list.need_gold_num, "PromoteXingHun", true))
			//	{
			//		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			//		return;
			//	}
			//}
			//else
			//{
			//	if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_gold_num, "PromoteXingHun", true))
			//	{
			//		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			//		return;
			//	}
			//}

			if (consume_list.need_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->UseGold(consume_list.need_gold_num, "ShenzhouWeapon::XilianReq"))
			{
				return;
			}

			if (consume_list.need_bind_gold_num > 0 && !m_role->GetKnapsack()->GetMoney()->UseAllGold(consume_list.need_bind_gold_num, "ShenzhouWeapon::XilianReq"))
			{
					return;
				}

			EventHandler::Instance().OnShopBuyItem(m_role, consume_list.buy_count, consume_list.buy_list, consume_gold, consume_gold_bind);
		}

		if (consume_list.count > 0)
		{
			if (!m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "ShenzhouWeapon::XilianReq"))
			{
				return;
			}
		}
			}
	else
	{
		++m_param.day_free_xilian_times;
	}

	memcpy(m_param.xilian_data[hunqi].xilian_shuxing_type, temp_xilian_data.xilian_shuxing_type, sizeof(m_param.xilian_data[hunqi].xilian_shuxing_type));
	memcpy(m_param.xilian_data[hunqi].xilian_shuxing_star, temp_xilian_data.xilian_shuxing_star, sizeof(m_param.xilian_data[hunqi].xilian_shuxing_star));
	memcpy(m_param.xilian_data[hunqi].xilian_shuxing_value, temp_xilian_data.xilian_shuxing_value, sizeof(m_param.xilian_data[hunqi].xilian_shuxing_value));

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);
	this->SendBaseInfo();

	for (int i = 0; i < notic_num && i < SHENZHOU_HUNYIN_MAX_SLOT; i++)
	{
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_xilian, m_role->GetUID(),
			m_role->GetName(), (int)m_role->GetCamp(), notic_star_list[i]);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}
}

int ShenzhouWeapon::TransformXilianAttrType(int type)
{
	switch (type)
	{
	case XL_SHUXING_TYPE_MAXHP:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_MAXHP_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_MAXHP_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP;
	}
	break;

	case XL_SHUXING_TYPE_GONGJI:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_GONGJI_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_GONGJI_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI;
	}
	break;

	case XL_SHUXING_TYPE_FANGYU:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_FANGYU_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_FANGYU_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU;
	}
	break;

	case XL_SHUXING_TYPE_MINGZHONG:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_MINGZHONG_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_MINGZHONG_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG;
	}
	break;

	case XL_SHUXING_TYPE_SHANBI:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_SHANBI_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_SHANBI_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI;
	}
	break;

	case XL_SHUXING_TYPE_BAOJI:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_BAOJI_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_BAOJI_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI;
	}
	break;

	case XL_SHUXING_TYPE_JIANREN:
	case XL_SHUXING_TYPE_HUNQI_LEVEL_JIANREN_PER:
	case XL_SHUXING_TYPE_HUNQI_IDENTIFY_JIANREN_PER:
	{
		return CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN;
	}
	break;
	}

	return CharIntAttrs::CHARINTATTR_TYPE_INVALID;
}

void ShenzhouWeapon::XilianOneReq(int hunqi, int slot, int xilian_comsume_color, bool is_recal)
{
	if (hunqi < 0 || hunqi >= SHENZHOU_WEAPON_COUNT) return;

	if (xilian_comsume_color <= XL_COUMME_COLOR_INVALID || xilian_comsume_color >= XL_COUMME_COLOR_MAX) return;

	if (slot < 0 || slot >= SHENZHOU_HUNYIN_MAX_SLOT) return;

	if (0 == (m_param.xilian_data[hunqi].xilian_slot_open_falg & (1 << slot)))
	{
		return;
	}

	const int star_count_total_weight = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianConsuemeTotalWeight(xilian_comsume_color);
	if (star_count_total_weight <= 0) return;

	const SZXilianComsumeCfg *comsume_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianConsumeCfg(xilian_comsume_color);
	if (NULL == comsume_cfg) return;

	const int shuxing_total_weight = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianShuxingTotalWeight(hunqi);
	if (shuxing_total_weight <= 0) return;

	std::map<int, std::map<int, SZXilianShuxingCfg> > &shuxing_map = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianShuxingMap();
	if (shuxing_map.find(hunqi) == shuxing_map.end()) return;

	std::map<int, SZXilianShuxingCfg> &hunqi_shuxing_map = shuxing_map[hunqi];

	// 随机一种类型属性
	std::map<int, SZXilianShuxingCfg>::iterator iter = hunqi_shuxing_map.begin();
	int rand_shuxing_weight_value = rand() % shuxing_total_weight;
	int rand_shuxing_type = XL_SHUXING_TYPE_INVALID;
	for (; iter != hunqi_shuxing_map.end(); iter++)
	{
		if (rand_shuxing_weight_value < iter->second.type_weight)
		{
			rand_shuxing_type = iter->second.shuxing_type;
			break;
		}
		else
		{
			rand_shuxing_weight_value -= iter->second.type_weight;
		}
	}

	const SZXilianShuxingCfg *shuxing_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianShuxingCfg(hunqi, rand_shuxing_type);
	if (NULL == shuxing_cfg) return;

	// 默认开启的插槽随机属性随机星数
	int rand_star = 0;
	if (slot == 0)
	{
		// 随机属性的星数
		int rand_star_value = rand() % star_count_total_weight;
		for (int j = 0; j < SHENZHOU_XILIAN_MAX_STAR_COUNT; j++)
		{
			if (rand_star_value < comsume_cfg->star_weight[j])
			{
				rand_star = j + 1;
				break;
			}
			else
			{
				rand_star_value -= comsume_cfg->star_weight[j];
			}
		}
	}
	else
	{
		const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
		rand_star = other_cfg.xilian_unlock_star;
	}

	if (rand_star <= 0 || rand_star > SHENZHOU_XILIAN_MAX_STAR_COUNT) return;

	int rand_shuxing_value = RandomNum(shuxing_cfg->star_min[rand_star - 1], shuxing_cfg->star_max[rand_star - 1] + 1);
	if (rand_shuxing_value <= 0) return;

	m_param.xilian_data[hunqi].xilian_shuxing_type[slot] = rand_shuxing_type;
	m_param.xilian_data[hunqi].xilian_shuxing_star[slot] = rand_star;
	m_param.xilian_data[hunqi].xilian_shuxing_value[slot] = rand_shuxing_value;

	if (is_recal)
	{
		m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);
	}

	this->SendBaseInfo();
}

void ShenzhouWeapon::SendBaseInfo()
{
	static Protocol::SCShenzhouWeapondAllInfo all_info;
	all_info.today_gather_times = m_param.today_gather_times;
	all_info.today_buy_gather_times = m_param.today_buy_gather_times;
	all_info.today_exchange_identify_exp_times = m_param.today_exchange_identify_exp_times;
	all_info.identify_level = m_param.identify_level;
	all_info.identify_star_level = m_param.identify_star_level;
	all_info.identify_exp = m_param.identify_exp;
	all_info.hunqi_jinghua = m_param.hunqi_jinghua;
	all_info.lingshu_exp = m_param.lingshu_exp;
	all_info.day_free_xilian_times = m_param.day_free_xilian_times;

	memcpy(all_info.weapon_data, m_param.weapon_data, sizeof(all_info.weapon_data));
	memcpy(all_info.xilian_data, m_param.xilian_data, sizeof(all_info.xilian_data));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&all_info, sizeof(all_info));
}

void ShenzhouWeapon::SendGatherInfo()
{
	static Protocol::SCShenzhouWeapondGatherInfo gather_info;
	gather_info.today_gather_times = m_param.today_gather_times;
	gather_info.today_buy_gather_times = m_param.today_buy_gather_times;
	gather_info.scene_leave_num = ActivityShadow::Instance().GetShenzhouGatherNum();
	gather_info.normal_item_num = m_param.normal_item_num;
	gather_info.rare_item_num = m_param.rare_item_num;
	gather_info.unique_item_num = m_param.unique_item_num;
	gather_info.next_refresh_time = ActivityShadow::Instance().GetShenzhouGatherNextRefreshTime();

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&gather_info, sizeof(gather_info));
}

void ShenzhouWeapon::SlotUpLevel(int hunqi_id, int slot)
{
	if (hunqi_id < 0 || hunqi_id >= SHENZHOU_WEAPON_COUNT) return;

	if (slot < 0 || slot >= SHENZHOU_WEAPON_SLOT_COUNT) return;

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ShenzhouWeaponParam::WeaponData &hunqi = m_param.weapon_data[hunqi_id];

	const ShenzhouSlotAttrCfg::LevelItemConfig *cur_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetSlotLevelAttrCfg(hunqi_id, slot, hunqi.weapon_slot_level[slot]);
	if (NULL == cur_level_cfg)
	{
		return;
	}

	const ShenzhouSlotAttrCfg::LevelItemConfig *next_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetSlotLevelAttrCfg(hunqi_id, slot, hunqi.weapon_slot_level[slot] + 1);
	if (NULL == next_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_SLOT_LEVEL_MAX);
		return;
	}

	if (m_param.hunqi_jinghua < cur_level_cfg->up_level_jinghua)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_JINGHUA_NOT_ENOUGH);
		return;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	if (cur_level_cfg->up_level_item.item_id > 0)
	{
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = cur_level_cfg->up_level_item.item_id;
		stuff_list[0].num = cur_level_cfg->up_level_item.num;
		stuff_list[0].buyable = false;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
		{
			return;
		}
	}

	// 消耗
	m_param.hunqi_jinghua -= cur_level_cfg->up_level_jinghua;
	if (consume_list.count > 0 && !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "HunqiSlotUpLevel")) return;

	// 给予
	int old_slot_level = hunqi.weapon_slot_level[slot];
	++hunqi.weapon_slot_level[slot];
	m_role->SendOperateResult(Protocol::SCOperateResult::OP_SHENZHOU_WEAPON, 1);

	this->RefreshWeaponLevel(hunqi_id);
	this->SendBaseInfo();

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::SlotUpLevel user %d %s, hunqi %d, slot %d,old_level %d , new_level %d",
		m_role->GetUID(), m_role->GetName(), hunqi_id, slot, old_slot_level, m_param.weapon_data[hunqi_id].weapon_slot_level[slot]);
}

void ShenzhouWeapon::RefreshWeaponLevel(int hunqi_id)
{
	if (hunqi_id < 0 || hunqi_id >= SHENZHOU_WEAPON_COUNT) return;

	ShenzhouWeaponParam::WeaponData &hunqi = m_param.weapon_data[hunqi_id];

	int old_level = hunqi.weapon_level;
	int slot_min_level = hunqi.weapon_slot_level[0];
	for (int i = 1; i < SHENZHOU_WEAPON_SLOT_COUNT; i++)
	{
		if (hunqi.weapon_slot_level[i] < slot_min_level)
		{
			slot_min_level = hunqi.weapon_slot_level[i];
		}
	}

	if (slot_min_level > hunqi.weapon_level)
	{
		hunqi.weapon_level = slot_min_level;
	}

	if (hunqi.weapon_level > 0)
	{
		if (0 == old_level && 1 == hunqi.weapon_level)
		{
			ShenzhouSkillCfg *skill_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetWeaponSkillCfg(hunqi_id, 1);
			if (NULL != skill_cfg)
			{
				if (0 != skill_cfg->is_notice)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_weapon_active,
						UidToInt(m_role->GetUserId()), m_role->GetName(), (int)m_role->GetCamp(), hunqi_id, hunqi_id);
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}

			m_role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_ACTIVE_SHENGZHOU_WEAPON);
		}
		else if (old_level != hunqi.weapon_level)
		{
			ShenzhouSkillCfg *skill_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetWeaponSkillCfg(hunqi_id, hunqi.weapon_level);
			if (NULL != skill_cfg)
			{
				if (0 != skill_cfg->is_notice)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_skill_up_level,
						UidToInt(m_role->GetUserId()), m_role->GetName(), (int)m_role->GetCamp(), hunqi_id, hunqi.weapon_level, hunqi_id);
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}
		}
	}

	if (0 == (m_param.xilian_data[hunqi_id].xilian_slot_open_falg & (1 << 0)))
	{
		const SZXilianOpenCfg *xilian_open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianOpenCfg(hunqi_id, 0);
		if (NULL != xilian_open_cfg)
		{
			if (m_role->GetLevel() >= xilian_open_cfg->open_level)
			{
				m_param.xilian_data[hunqi_id].xilian_slot_open_falg |= (1 << 0);
				this->XilianOneReq(hunqi_id, 0, XL_COUMME_COLOR_FREE, false);
			}
		}
	}
}

void ShenzhouWeapon::ElementUpLevel(int hunqi_id, int element_type)
{
	if (hunqi_id < 0 || hunqi_id >= SHENZHOU_WEAPON_COUNT) return;

	if (element_type < 0 || element_type >= SHENZHOU_ELEMET_MAX_TYPE) return;

	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ShenzhouWeaponParam::WeaponData &hunqi = m_param.weapon_data[hunqi_id];

	const ShenzhouElementCfg::ShenzhouElementLevelCfg *cur_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetElemetLevelAttrCfg(hunqi_id, element_type, hunqi.element_level[element_type]);
	if (NULL == cur_level_cfg)
	{
		return;
	}

	const ShenzhouElementCfg::ShenzhouElementLevelCfg *next_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetElemetLevelAttrCfg(hunqi_id, element_type, hunqi.element_level[element_type] + 1);
	if (NULL == next_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_ELEMENT_LEVEL_MAX);
		return;
	}

	if (hunqi.weapon_level < cur_level_cfg->huqi_level_limit)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_HUNQI_LEVEL_LIMIT);
		return;
	}

	static ItemExtern::ItemConsumeList consume_list;
	consume_list.Reset();

	if (cur_level_cfg->up_level_item.item_id > 0)
	{
		ItemExtern::ItemConsumeConfig stuff_list[ItemNamespace::MAX_BATCH_CONSUME_ITEM_NUM];
		stuff_list[0].item_id = cur_level_cfg->up_level_item.item_id;
		stuff_list[0].num = cur_level_cfg->up_level_item.num;
		stuff_list[0].buyable = false;

		if (!ItemExtern::GetConsumeListByOrder(m_role, false, 1, stuff_list, &consume_list, true))
		{
			return;
		}
	}

	if (consume_list.count <= 0 || !m_role->GetKnapsack()->ConsumeItemByIndexList(consume_list.count, consume_list.index_list, consume_list.num_list, "HunqiElementUpLevel")) return;

	// 给予
	int old_element_level = hunqi.element_level[element_type];
	++hunqi.element_level[element_type];

	this->SendBaseInfo();

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);

	if (1 == hunqi.element_level[element_type])
	{
		bool is_notice_active = true;

		for (int i = 0; i < SHENZHOU_ELEMET_MAX_TYPE; i++)
		{
			if (1 != hunqi.element_level[i])
			{
				is_notice_active = false;
				break;
			}
		}

		if (is_notice_active)
		{
			int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_lianhun_active, UidToInt(m_role->GetUserId()),
				m_role->GetName(), (int)m_role->GetCamp(), hunqi_id);
			if (length > 0)
			{
				World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
			}
		}
	}

	if (0 != cur_level_cfg->is_notice)
	{
		int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_lianhun_level_up, UidToInt(m_role->GetUserId()),
			m_role->GetName(), (int)m_role->GetCamp(), hunqi_id, element_type, hunqi.element_level[element_type]);
		if (length > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::ElementUpLevel user %d %s, hunqi %d, element_type %d, old_level %d , new_level %d",
		m_role->GetUID(), m_role->GetName(), hunqi_id, element_type, old_element_level, hunqi.element_level[element_type]);
}

void ShenzhouWeapon::IdentifyBatchItem(int index, int num)
{
	if (index < 0 || index >= ItemNamespace::MAX_KNAPSACK_GRID_NUM || num <= 0 || num > MAX_IDENTIFY_BATCH_ITEM_COUNT)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (!knapsack->CheckEmptyGridNoLessThan(MAX_ATTACHMENT_ITEM_NUM))
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	ItemGridData item_data;
	if (!knapsack->GetItemGridData(index, &item_data))
	{
		return;
	}

	if (item_data.num < num)
	{
		return;
	}

	ShenzhouIdentifyItemCfg *identify_item_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyItemById(item_data.item_id);
	if (NULL == identify_item_cfg) return;

	int identify_reward_item_total_pro = 0;
	std::vector<ShenzhouIdentifyRewardCfg> temp_identify_reward;
	for (std::map<int, ShenzhouIdentifyRewardCfg>::iterator it = identify_item_cfg->reward_pool_map.begin(); it != identify_item_cfg->reward_pool_map.end(); it++)
	{
		ShenzhouIdentifyRewardCfg &temp_cfg = it->second;
		if (temp_cfg.identify_level <= m_param.identify_level)
		{
			temp_identify_reward.push_back(temp_cfg);
			identify_reward_item_total_pro += temp_cfg.weight;
		}
	}

	int index_count = 0;
	static ItemConfigData item_cfg_list[ItemNamespace::MAX_KNAPSACK_GRID_NUM];
	memset(item_cfg_list, 0, sizeof(item_cfg_list));

	int consume_num = 0;
	int add_total_exp = 0;
	int add_hunqi_jinghua = 0;
	for (; consume_num < num && consume_num < MAX_IDENTIFY_BATCH_ITEM_COUNT; consume_num++)
	{
		if (!knapsack->CheckEmptyGridNoLessThan(MAX_ATTACHMENT_ITEM_NUM))
		{
			break;
		}

		int rand_num = rand() % 10000;

		if (rand_num < identify_item_cfg->identify_suc_pro && static_cast<int>(temp_identify_reward.size()) > 0 && identify_reward_item_total_pro > 0)
		{
			int rand_item_pro = rand() % identify_reward_item_total_pro;
			for (std::vector<ShenzhouIdentifyRewardCfg>::iterator reward_item_it = temp_identify_reward.begin(); rand_item_pro > 0 && reward_item_it != temp_identify_reward.end(); reward_item_it++)
			{
				if (rand_item_pro < reward_item_it->weight)
				{
					knapsack->PutListOrMail(reward_item_it->reward_item, PUT_REASON_SHENZHOU_WEAPON_IDENTIFY);
					add_total_exp += identify_item_cfg->identify_exp;

					for (int reward_num = 0; reward_num < MAX_ATTACHMENT_ITEM_NUM; reward_num++)
					{
						ItemExtern::PutInItemConfigList(ItemNamespace::MAX_KNAPSACK_GRID_NUM, item_cfg_list, &index_count,
							reward_item_it->reward_item[reward_num].item_id, reward_item_it->reward_item[reward_num].num, reward_item_it->reward_item[reward_num].is_bind);
					}

					gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::IdentityItem user %d %s, identity_item_id %d, get_item_1 %s, get_itme_2 %s, get_item_3 %s",
						m_role->GetUID(), m_role->GetName(), item_data.item_id, ItemConfigDataLog(&reward_item_it->reward_item[0], NULL),
						ItemConfigDataLog(&reward_item_it->reward_item[1], NULL), ItemConfigDataLog(&reward_item_it->reward_item[2], NULL));
					break;
				}
				else
				{
					rand_item_pro -= reward_item_it->weight;
				}
			}
		}
		else
		{
			add_hunqi_jinghua += identify_item_cfg->fail_jinghua;
			add_total_exp += identify_item_cfg->identify_exp;
		}
	}

	if (consume_num > 0)
	{
		// 消耗物品
		knapsack->ConsumeItemByIndex(index, consume_num, "shenzhouidentify");

		if (add_total_exp > 0)
		{
			this->AddIdentifyExp(add_total_exp, false);
		}

		if (add_hunqi_jinghua > 0)
		{
			m_role->GetRoleShop()->AddChestShopMojing(add_hunqi_jinghua, "ShenzhouIdentifyFail");
		}

		this->SendBaseInfo();

		gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::IdentifyItem user %d %s, add_identify_exp %d, add_hunqi_jinhua %d",
			m_role->GetUID(), m_role->GetName(), add_total_exp, add_hunqi_jinghua);
	}

	if (index_count > 0 || add_hunqi_jinghua > 0)
	{
		ItemExtern::SendRewardListInfo(m_role, item_cfg_list, index_count, Protocol::SCRewardListInfo::NOTICE_TYPE_SHENZHOU_WEAPON, add_hunqi_jinghua);
	}
}

void ShenzhouWeapon::OneKeyIdentifyItem()
{
	if (m_role->GetKnapsack()->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
	}

	// 这堆变量是发送奖励列表用的
	int total_add_jinghua = 0;
	int index_count = 0;
	static ItemConfigData item_cfg_list[ItemNamespace::MAX_KNAPSACK_GRID_NUM];
	memset(item_cfg_list, 0, sizeof(item_cfg_list));

	int cur_valid_gird_num = m_role->GetKnapsack()->GetCurrKnapsackValidNum();
	for (int cur_index = 0; cur_index < cur_valid_gird_num && cur_index < ItemNamespace::MAX_KNAPSACK_GRID_NUM; cur_index++)
	{
		if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(MAX_ATTACHMENT_ITEM_NUM))
		{
			m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		}

		ItemGridData item_data;
		if (!m_role->GetKnapsack()->GetItemGridData(cur_index, &item_data))
		{
			continue;
		}

		ShenzhouIdentifyItemCfg *identify_item_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyItemById(item_data.item_id);
		if (NULL == identify_item_cfg) continue;

		int identify_reward_item_total_pro = 0;
		std::vector<ShenzhouIdentifyRewardCfg> temp_identify_reward_pool;
		for (std::map<int, ShenzhouIdentifyRewardCfg>::iterator it = identify_item_cfg->reward_pool_map.begin(); it != identify_item_cfg->reward_pool_map.end(); it++)
		{
			ShenzhouIdentifyRewardCfg &temp_cfg = it->second;
			if (temp_cfg.identify_level <= m_param.identify_level)
			{
				temp_identify_reward_pool.push_back(temp_cfg);
				identify_reward_item_total_pro += temp_cfg.weight;
			}
		}

		int index_num = item_data.num;
		int consume_num = 0;
		int add_total_exp = 0;
		int add_hunqi_jinghua = 0;

		for (; consume_num < index_num && consume_num < MAX_IDENTIFY_BATCH_ITEM_COUNT; consume_num++)
		{
			if (!m_role->GetKnapsack()->CheckEmptyGridNoLessThan(MAX_ATTACHMENT_ITEM_NUM))
			{
				break;
			}

			int rand_num = rand() % 10000;
			if (rand_num < identify_item_cfg->identify_suc_pro && static_cast<int>(temp_identify_reward_pool.size()) > 0 && identify_reward_item_total_pro > 0)
			{
				int rand_item_pro = rand() % identify_reward_item_total_pro;

				for (std::vector<ShenzhouIdentifyRewardCfg>::iterator reward_item_it = temp_identify_reward_pool.begin(); reward_item_it != temp_identify_reward_pool.end(); reward_item_it++)
				{
					if (rand_item_pro < reward_item_it->weight)
					{
						m_role->GetKnapsack()->PutListOrMail(reward_item_it->reward_item, PUT_REASON_SHENZHOU_WEAPON_IDENTIFY);
						add_total_exp += identify_item_cfg->identify_exp;

						for (int reward_num = 0; reward_num < MAX_ATTACHMENT_ITEM_NUM; reward_num++)
						{
							ItemExtern::PutInItemConfigList(ItemNamespace::MAX_KNAPSACK_GRID_NUM, item_cfg_list, &index_count,
								reward_item_it->reward_item[reward_num].item_id, reward_item_it->reward_item[reward_num].num, reward_item_it->reward_item[reward_num].is_bind);
						}

						gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::IdentityItem user %d %s, identity_item_id %d, get_item_1 %s, get_itme_2 %s, get_item_3 %s",
							m_role->GetUID(), m_role->GetName(), item_data.item_id, ItemConfigDataLog(&reward_item_it->reward_item[0], NULL),
							ItemConfigDataLog(&reward_item_it->reward_item[1], NULL), ItemConfigDataLog(&reward_item_it->reward_item[2], NULL));
						break;
					}
					else
					{
						rand_item_pro -= reward_item_it->weight;
					}
				}
			}
			else
			{
				add_hunqi_jinghua += identify_item_cfg->fail_jinghua;
				total_add_jinghua += identify_item_cfg->fail_jinghua;
				add_total_exp += identify_item_cfg->identify_exp;
			}
		}

		if (consume_num > 0)
		{
			// 消耗物品
			m_role->GetKnapsack()->ConsumeItemByIndex(cur_index, consume_num, "shenzhouidentify");

			if (add_total_exp > 0)
			{
				this->AddIdentifyExp(add_total_exp, false);
			}

			if (add_hunqi_jinghua > 0)
			{
				m_role->GetRoleShop()->AddChestShopMojing(add_hunqi_jinghua, "ShenzhouIdentifyFail");
			}

			gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::IdentifyItem user %d %s, add_identify_exp %d, add_hunqi_jinhua %d",
				m_role->GetUID(), m_role->GetName(), add_total_exp, add_hunqi_jinghua);
		}
	}

	if (index_count > 0 || total_add_jinghua > 0)
	{
		this->SendBaseInfo();

		ItemExtern::SendRewardListInfo(m_role, item_cfg_list, index_count, Protocol::SCRewardListInfo::NOTICE_TYPE_SHENZHOU_WEAPON, total_add_jinghua);
	}
}

void ShenzhouWeapon::ExchangeIdentifyExp()
{
	if (m_param.identify_level == LOGIC_CONFIG->GetShenzhouWeaponCfg().GetMaxIdentifyLevel() && m_param.identify_star_level == SHENZHOU_IDENTIFY_STAR_LEVEL_COUNT)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_IDENTIFY_LEVEL_ALEADY_MAX);
		return;
	}

	const ShenzhouExchangeIdentifyExpCfg *exp_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetExchangeIdentifyExpCfg(m_param.today_exchange_identify_exp_times);
	if (NULL == exp_cfg)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_EXCHANGE_TIME_MAX);
		return;
	}

	if (exp_cfg->consume_gold <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseGold(exp_cfg->consume_gold, "ShenzhouWeapon::ExchangeIdentifyExp"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	int old_exchange_times = m_param.today_exchange_identify_exp_times;
	++m_param.today_exchange_identify_exp_times;

	// 给予
	this->AddIdentifyExp(exp_cfg->reward_exp);

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::ExchangeIdentifyExp user %d %s, old_exchange_times %d, consume_gold %d reward_exp %d, current_identify_exp %d",
		m_role->GetUID(), m_role->GetName(), old_exchange_times, exp_cfg->consume_gold, exp_cfg->reward_exp, m_param.identify_exp);
}

void ShenzhouWeapon::AddIdentifyExp(int add_identify_exp, bool is_notice_client)
{
	if (add_identify_exp <= 0) return;

	if (m_param.identify_level >= LOGIC_CONFIG->GetShenzhouWeaponCfg().GetMaxIdentifyLevel() && m_param.identify_star_level >= SHENZHOU_IDENTIFY_STAR_LEVEL_COUNT)
	{
		if (m_param.identify_level > LOGIC_CONFIG->GetShenzhouWeaponCfg().GetMaxIdentifyLevel())
		{
			m_param.identify_level = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetMaxIdentifyLevel();
		}

		if (m_param.identify_star_level > SHENZHOU_IDENTIFY_STAR_LEVEL_COUNT)
		{
			m_param.identify_star_level = SHENZHOU_IDENTIFY_STAR_LEVEL_COUNT;
		}

		return;
	}

	const ShenzhouIdentifyLevelCfg::AttributeConfig *level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyAttributeCfg(m_param.identify_level, m_param.identify_star_level);
	if (NULL == level_cfg) return;


	const ShenzhouIdentifyLevelCfg::AttributeConfig *next_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyNextAttributeCfg(m_param.identify_level, m_param.identify_star_level);
	if (NULL == next_level_cfg) return;


	int old_exp = m_param.identify_exp;
	m_param.identify_exp += add_identify_exp;

	// 升级
	if (level_cfg->upgrade_need_exp > 0 && m_param.identify_exp >= level_cfg->upgrade_need_exp)
	{
		for (int i = 0; i < SHENZHOU_IDENTIFY_LEVEL_CFG_COUNT * SHENZHOU_IDENTIFY_STAR_LEVEL_COUNT; i++)
		{
			if (m_param.identify_exp < level_cfg->upgrade_need_exp)
			{
				break;
			}

			m_param.identify_exp -= level_cfg->upgrade_need_exp;

			++m_param.identify_star_level;

			// 给予
			if (m_param.identify_star_level > SHENZHOU_IDENTIFY_STAR_LEVEL_COUNT)
			{
				++m_param.identify_level;
				m_param.identify_star_level = 0;

				if (0 != next_level_cfg->is_notice)
				{
					int length = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_identify_up_level,
						UidToInt(m_role->GetUserId()), m_role->GetName(), (int)m_role->GetCamp(), m_param.identify_level, m_param.identify_star_level);
					World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, length, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
				}
			}

			level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyAttributeCfg(m_param.identify_level, m_param.identify_star_level);
			if (NULL == level_cfg) break;;


			next_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetIdentifyNextAttributeCfg(m_param.identify_level, m_param.identify_star_level);
			if (NULL == next_level_cfg) break;
		}
	}

	if (is_notice_client)
	{
		this->SendBaseInfo();
	}

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);
	m_role->NoticeNum(noticenum::NT_SHENZHOU_WEAPON_UPGRADE_IDENTIFY_SUCC);

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::AddIdentifyExp user %d %s, old_exp %d, new_exp %d, new_level %d, new_star_level %d",
		m_role->GetUID(), m_role->GetName(), old_exp, m_param.identify_exp, m_param.identify_level, m_param.identify_star_level);
}

bool ShenzhouWeapon::CanGather(int gather_id)
{
	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	if (other_cfg.gather_id == gather_id && m_param.today_gather_times >= other_cfg.role_day_gather_num + m_param.today_buy_gather_times)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_TODAY_GATHER_TIME_MAX);
		return false;
	}

	return true;
}

void ShenzhouWeapon::BuyGatherTimes()
{
	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	if (m_param.today_buy_gather_times >= other_cfg.buy_day_gather_num_limit)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_BUY_TODAY_GATHER_TIME_LIMIT);
		return;
	}

	if (other_cfg.buy_day_gather_num_cost <= 0)
	{
		return;
	}

	if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(other_cfg.buy_day_gather_num_cost, "BuyShenzhouWeaponGatherTimes"))
	{
		m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
		return;
	}

	m_param.today_buy_gather_times++;
	this->SendBaseInfo();
	this->SendGatherInfo();
}

void ShenzhouWeapon::OnStartGather(int gather_id)
{
	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	if (other_cfg.gather_id != gather_id)
	{
		return;
	}

	time_t now = EngineAdapter::Instance().Time();
	if (now > (m_last_gather_time + SHENZHOU_WEAPON_GATHER_BROADCAST_INTERVAL))
	{
		m_last_gather_time = now;

		// 发传闻
		int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_weapon_gather_content,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
		if (len > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}
}

void ShenzhouWeapon::OnGather(int gather_id)
{
	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	if (other_cfg.gather_id != gather_id)
	{
		return;
	}

	if (!m_role->GetKnapsack()->HaveSpace())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_NO_SAPCE);
		return;
	}

	if (m_param.today_gather_times >= other_cfg.role_day_gather_num + m_param.today_buy_gather_times)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_TODAY_GATHER_TIME_MAX);
		return;
	}

	ShenzhouGatherRewardCfg *gather_reward_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetGatherRandReward();
	if (NULL == gather_reward_cfg) return;

	if (NORMAL_GAHTER_REWARD == gather_reward_cfg->reward_type)
	{
		m_param.normal_item_num++;
	}
	else if (RARE_GATHER_REWARD == gather_reward_cfg->reward_type)
	{
		m_param.rare_item_num++;
	}
	else if (UNIQUE_GATHER_REWARD == gather_reward_cfg->reward_type)
	{
		m_param.unique_item_num++;

		// 发传闻
		int len = SNPRINTF(gamestring::GAMESTRING_BUF, sizeof(gamestring::GAMESTRING_BUF), gamestring::g_shenzhou_gather_top_class_stone,
			m_role->GetUID(), m_role->GetName(), (int)m_role->GetCamp());
		if (len > 0)
		{
			World::GetInstWorld()->GetSceneManager()->SystemMsgThread(gamestring::GAMESTRING_BUF, len, SYS_MSG_CENTER_NOTICE_NOT_CHAT);
		}
	}

	++m_param.today_gather_times;
	m_role->GetActiveDegree()->AddActiveDegreeHelper(ACTIVEDEGREE_TYPE_ANCIENT_YIJI_GATHER);
	m_role->GetKnapsack()->PutListOrMail(gather_reward_cfg->gather_reward, PUT_REASON_SHENZHOU_WEAPON_GATHER);
	this->SendBaseInfo();

	ActivityShadow::Instance().SynceShenzhouGatherInfoToAll();

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::OnGather user %d %s, gather_id %d, today_gather_times %d, get_item_1 %s, get_itme_2 %s, get_item_3 %s",
		m_role->GetUID(), m_role->GetName(), gather_id, m_param.today_gather_times, ItemConfigDataLog(&gather_reward_cfg->gather_reward[0], NULL),
		ItemConfigDataLog(&gather_reward_cfg->gather_reward[1], NULL), ItemConfigDataLog(&gather_reward_cfg->gather_reward[2], NULL));
}

void ShenzhouWeapon::SkipGather()
{
	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	if (m_role->GetLevel() < other_cfg.skip_gather_level_limit)
	{
		return;
	}

	int times = other_cfg.role_day_gather_num + m_param.today_buy_gather_times - m_param.today_gather_times;
	if (times > 0)
	{
		if (!m_role->GetKnapsack()->GetMoney()->UseAllGold(other_cfg.skip_gather_consume * times, "Shenzhouweapon skip gather"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}

		for (int i = 0; i < times; ++i)
		{
			this->OnGather(other_cfg.gather_id);
		}
	}
}

void ShenzhouWeapon::InviteHelpOtherBox()
{
	int help_num = 0;
	for (int i = 0; i < SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT; i++)
	{
		if (m_param.box_help_uid_list[i] != 0)
		{
			help_num++;
		}
	}

	if (SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT == help_num)
	{
		return;
	}

	static int rand_role_list[SCENE_MANAGER_RANDOM_GET_ROLE_MAX_COUNT]; memset(rand_role_list, 0, sizeof(rand_role_list));
	int rand_role_count = World::GetInstWorld()->GetSceneManager()->RandomGetRoleList(rand_role_list);

	if (0 == rand_role_count)
	{
		//m_role->NoticeNum(errornum::EN_SHEN_ZHOU_INVITE_HELP_BOX_FAIL);
		return;
	}

	int uid = 0;
	for (int i = 0; i < rand_role_count && i < SCENE_MANAGER_RANDOM_GET_ROLE_MAX_COUNT; i++)
	{
		for (int j = 0; j < SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT; j++)
		{
			if (rand_role_list[i] == m_param.box_help_uid_list[j] || rand_role_list[i] == m_role->GetUID())
			{
				break;
			}

			if (j == SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT - 1)
			{
				uid = rand_role_list[i];
				break;
			}
		}

		if (i == rand_role_count - 1 && 0 == uid)
		{
			//m_role->NoticeNum(errornum::EN_SHEN_ZHOU_INVITE_HELP_BOX_FAIL);
			return;
		}
	}

	for (int i = 0; i < SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT; i++)
	{
		if (0 == m_param.box_help_uid_list[i])
		{
			m_param.box_help_uid_list[i] = uid;
			//m_role->NoticeNum(errornum::EN_SHEN_ZHOU_INVITE_HELP_BOX_SUCC);
			break;
		}
	}

	this->SendBoxInfo();
}

void ShenzhouWeapon::HelpOtherBox(int uid)
{
	// 	const ShenzhouOtherCfg &other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
	// 	if (m_param.today_help_box_num >= other_cfg.box_help_num_limit)
	// 	{
	// 		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_HELP_BOX_LIMIT);
	// 		return;
	// 	}
	// 
	// 	Role *other_role = World::GetInstWorld()->GetSceneManager()->GetRole(IntToUid(uid));
	// 	if (NULL == other_role)
	// 	{
	// 		m_role->NoticeNum(errornum::EN_ROLE_NOT_ONLINE);
	// 		return;
	// 	}
	// 
	// 	ShenzhouWeapon * other_shenzhou = other_role->GetShenzhouWeapon();
	// 	if (NULL == other_shenzhou) return;
	// 
	// 	ShenzhouBoxCfg & box_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxCfg();
	// 	if (box_cfg.box_id != other_shenzhou->GetShenZhouParam().box_id)
	// 	{
	// 		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_OTHER_BOX_YET_OPEN);
	// 		return;
	// 	}
	// 
	// 	if (m_role->GetUID() == uid)
	// 	{
	// 		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_CANT_HELP_SELF_BOX);
	// 		return;
	// 	}
	// 	
	// 	for (int i = 0; i < SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT; i++)
	// 	{
	// 		if (m_role->GetUID() == other_shenzhou->GetShenZhouParam().box_help_uid_list[i])
	// 		{
	// 			m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_CANT_BOUBLE_HELP_SELF_BOX);
	// 			return;
	// 		}
	// 	}
	// 	
	// 	bool is_help_succ = false;
	// 	for (int i = 0; i < SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT; i++)
	// 	{
	// 		if (0 == other_shenzhou->GetShenZhouParam().box_help_uid_list[i])
	// 		{
	// 			other_shenzhou->GetShenZhouParam().box_help_uid_list[i] = m_role->GetUID();
	// 			is_help_succ = true;
	// 			break;
	// 		}
	// 	}
	// 
	// 	Knapsack *knapsack = m_role->GetKnapsack();
	// 	if (knapsack->IsLock())
	// 	{
	// 		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
	// 		return;
	// 	}
	// 
	// 	if (is_help_succ)
	// 	{
	// 		knapsack->PutOrMail(box_cfg.help_reward_item, PUT_REASON_SZLQ_HELP_BOX_REWARD);
	// 
	// 		m_param.today_help_box_num++;
	// 		m_role->NoticeNum(noticenum::NT_SHEN_ZHOU_HELP_BOX_SUCCESS);
	// 	}
	// 	else
	// 	{
	// 		m_role->NoticeNum(errornum::EN_SHEN_ZHOU_HELP_BOX_FAIL);
	// 	}
	// 
	// 	other_role->GetShenzhouWeapon()->SendBoxInfo();
	// 	this->SendBoxInfo();
}

void ShenzhouWeapon::PutBox()
{
	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ShenzhouBoxCfg & box_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxCfg();
	if (!knapsack->ConsumeItem(box_cfg.box_id, 1, "ChineseZodiac::PromoteEquip"))
	{
		return;
	}

	m_param.box_id = box_cfg.box_id;
	this->SendBoxInfo();
}

void ShenzhouWeapon::OpenBox(int times)
{
	if (1 != times && 10 != times)
	{
		return;
	}

	Knapsack *knapsack = m_role->GetKnapsack();
	if (knapsack->IsLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ShenzhouBoxCfg & box_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxCfg();
	if (box_cfg.box_id != m_param.box_id)
	{
		return;
	}

	//现在没有这个协助操作了，直接拿最多人的奖励
	int help_num = SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT;
	//for (int i = 0; i < SHENZHOU_WEAPON_BOX_HELP_MAX_CONUT; i++)
	//{
	//	if (m_param.box_help_uid_list[i] != 0)
	//	{
	//		help_num++;
	//	}
	//}

	int item_num = 0;
	ItemConfigData item_list[SHENZHOU_HUNYIN_MAX_BOX_REWARD_COUNT];

	//计算消耗
	long long consume = 0;
	if (1 == times)
	{
		//单抽可以使用免费次数
		const ShenzhouOtherCfg & shenzhou_other_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetOtherCfg();
		if (EngineAdapter::Instance().Time() > m_param.last_free_open_box_time + shenzhou_other_cfg.box_free_times_cd &&  m_param.today_open_box_free_num < shenzhou_other_cfg.box_free_times)
		{
			m_param.last_free_open_box_time = (unsigned int)(EngineAdapter::Instance().Time());
			m_param.today_open_box_free_num++;
		}
		else
		{
			consume = box_cfg.cousume_diamond;
		}
	}
	else
	{
		consume = 10 * box_cfg.cousume_diamond;
	}

	if (consume > 0)
	{
		if (!knapsack->GetMoney()->UseGold(consume, "ShenzhouWeapon::OpenBox"))
		{
			m_role->NoticeNum(errornum::EN_GOLD_NOT_ENOUGH);
			return;
		}
	}

	//随机结果
	for (int i = 0; i < times; ++i)
	{
		int all_weight = 0;
		std::vector<ShenzhouBoxRewardCfg> box_reward_vec;
		LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxRandRewardByLevel(m_role->GetLevel(), box_reward_vec, all_weight);
		int reward_num = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetBoxRewardCountByLevel(m_role->GetLevel(), help_num);
		for (int i = 0; i < reward_num; i++)
		{
			if (all_weight <= 0) return;
			int rand_item_pro = rand() % all_weight;

			for (int j = 0; j < static_cast<int>(box_reward_vec.size()); j++)
			{
				if (rand_item_pro < box_reward_vec[j].weight && item_num < SHENZHOU_HUNYIN_MAX_BOX_REWARD_COUNT)
				{
					knapsack->PutOrMail(box_reward_vec[j].reward_item, PUT_REASON_SZLQ_OPEN_BOX_REWARD);
					item_list[item_num] = box_reward_vec[j].reward_item;
					item_num++;
					break;
				}

				rand_item_pro -= box_reward_vec[j].weight;
			}
		}
	}

	if (item_num > 0)
	{
		ItemExtern::SendRewardListInfo(m_role, item_list, item_num, Protocol::SCRewardListInfo::NOTICE_TYPE_SHENZHOU_WEAPON_OPEN_BOX);
	}

	this->SendBoxInfo();
}

void ShenzhouWeapon::RemoveBoxHelp()
{
	memset(m_param.box_help_uid_list, 0, sizeof(m_param.box_help_uid_list));

	this->SendBoxInfo();
}

void ShenzhouWeapon::SendBoxInfo()
{
	static Protocol::SCShenzhouBoxInfo box_info;
	box_info.box_id = m_param.box_id;
	box_info.today_open_box_free_num = m_param.today_open_box_free_num;
	box_info.last_free_ggl_time = m_param.last_free_open_box_time;
	box_info.today_help_box_num = m_param.today_help_box_num;
	memcpy(box_info.box_help_uid_list, m_param.box_help_uid_list, sizeof(box_info.box_help_uid_list));

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char *)&box_info, sizeof(box_info));
}

void ShenzhouWeapon::HunyinInlay(int hunqi_id, int hunyin_slot, int index_in_bag)
{
	if (m_role->GetKnapsack()->IsLock() || m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	if (hunqi_id < 0 || hunqi_id >= SHENZHOU_WEAPON_COUNT) return;

	if (hunyin_slot < 0 || hunyin_slot >= SHENZHOU_HUNYIN_MAX_SLOT) return;

	const ShenzhouHunyinSoltOpenCfg *slot_open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunyinSlotOpenCfg(hunqi_id, hunyin_slot);
	if (NULL == slot_open_cfg) return;

	if (m_param.weapon_data[hunqi_id].weapon_level < slot_open_cfg->open_hunqi_level)
	{
		return;
	}

	ItemGridData grid_data;
	if (!m_role->GetKnapsack()->GetItemGridData(index_in_bag, &grid_data) || grid_data.Invalid()) return;

	const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(grid_data.item_id);
	if (NULL == hunyin_cfg || hunyin_cfg->special_hunyin) return;

	if (hunyin_cfg->inlay_slot != hunyin_slot && hunyin_cfg->inlay_slot != ShenzhouHunYinCfg::HUNYIN_VALID_FOR_ALL_SLOT)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_HUNYIN_TYPE_LIMIT);
		return;
	}

	ShenzhouHunyinSlot &hunyin_item = m_param.weapon_data[hunqi_id].hunyin_slot[hunyin_slot];

	ItemConfigData old_hunyin;
	old_hunyin.item_id = hunyin_item.hunyin_id;
	old_hunyin.is_bind = hunyin_item.is_bind > 0 ? true : false;
	old_hunyin.num = 1;

	if (!m_role->GetKnapsack()->ConsumeItemByIndex(index_in_bag, 1, "HunyinInlay")) return;

	hunyin_item.hunyin_id = grid_data.item_id;
	hunyin_item.is_bind = grid_data.is_bind ? 1 : 0;

	this->RefreshHunyinSuitColor(hunqi_id);

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);

	this->SendBaseInfo();

	m_role->GetMagicalPreciousManager()->SendMagicalPreciousConditionChange(CONDITION_TYPE_SHENGZHOU_WEAPON_HUNYIN);

	// 返还被替换的魂印
	if (old_hunyin.item_id > 0 && NULL != ITEMPOOL->GetItem(old_hunyin.item_id))
	{
		m_role->GetKnapsack()->PutOrMail(old_hunyin, PUT_REASON_SHENZHOU_HUNYIN_INLAY);
	}

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "HunyinInlay role(%d,%s) inlay_hunyin(%d), replace_hunyin(%d)",
		m_role->GetUID(), m_role->GetName(), grid_data.item_id, old_hunyin.item_id);
}

void ShenzhouWeapon::RefreshHunyinSuitColor(int hunqi_id)
{
	ShenzhouWeaponParam::WeaponData &hunqi = m_param.weapon_data[hunqi_id];
	const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(hunqi.hunyin_slot[0].hunyin_id);
	if (NULL == hunyin_cfg || hunyin_cfg->special_hunyin)
	{
		hunqi.hunyin_suit_level = HUNYIN_COLOR_COLOR_INVALID;
		return;
	}

	hunqi.hunyin_suit_level = hunyin_cfg->hunyin_color;

	for (int i = 1; i < SHENZHOU_HUNYIN_MAX_SLOT; i++)
	{
		const ShenzhouHunYinCfg *temp_hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(hunqi.hunyin_slot[i].hunyin_id);
		if (NULL == temp_hunyin_cfg || hunyin_cfg->special_hunyin)
		{
			hunqi.hunyin_suit_level = HUNYIN_COLOR_COLOR_INVALID;
			return;
		}

		if (temp_hunyin_cfg->hunyin_color < hunqi.hunyin_suit_level)
		{
			hunqi.hunyin_suit_level = temp_hunyin_cfg->hunyin_color;
		}
	}
}

void ShenzhouWeapon::HunyinResolve(Protocol::CSShenzhouHunyinResolveReq *cmd)
{
	if (NULL == cmd) return;

	for (int i = 0; i < cmd->index_count && i < Protocol::CSShenzhouHunyinResolveReq::HUNYIN_RESOLVE_MAX_INDEX_NUM; i++)
	{
		ItemGridData grid_data;
		if (!m_role->GetKnapsack()->GetItemGridData(cmd->index_in_bag_list[i], &grid_data) || grid_data.Invalid()) return;

		const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(grid_data.item_id);
		if (NULL == hunyin_cfg || hunyin_cfg->special_hunyin) return;

		if (!m_role->GetKnapsack()->ConsumeItemByIndex(cmd->index_in_bag_list[i], grid_data.num, "HunyinResolve")) return;

		m_param.lingshu_exp += hunyin_cfg->discard_exp * grid_data.num;
		m_role->GetRoleShop()->AddChestShopHunyinLingzhi(hunyin_cfg->blue_lingzhi * grid_data.num, hunyin_cfg->purple_lingzhi * grid_data.num, hunyin_cfg->orange_lingzhi * grid_data.num, "HunyinResolve");

		gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "HunyinResolve role(%d,%s) inlay_hunyin(%d), add_exp(%d)",
			m_role->GetUID(), m_role->GetName(), grid_data.item_id, hunyin_cfg->discard_exp * grid_data.num);
	}

	this->SendBaseInfo();
}

void ShenzhouWeapon::LingshuUplevel(int hunqi_id, int hunyin_slot)
{
	if (hunqi_id < 0 || hunqi_id >= SHENZHOU_WEAPON_COUNT) return;

	if (hunyin_slot < 0 || hunyin_slot >= SHENZHOU_HUNYIN_MAX_SLOT) return;

	if (m_role->GetKnapsack()->IsLock() || m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	ShenzhouHunyinSlot &hunyin_slot_data = m_param.weapon_data[hunqi_id].hunyin_slot[hunyin_slot];

	const ShenzhouLingshuLevelCfg::LingshuLevelCfg *cur_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetLingshuLevelAttrCfg(hunqi_id, hunyin_slot, hunyin_slot_data.lingshu_level);
	if (NULL == cur_level_cfg) return;


	const ShenzhouLingshuLevelCfg::LingshuLevelCfg *next_level_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetLingshuLevelAttrCfg(hunqi_id, hunyin_slot, hunyin_slot_data.lingshu_level + 1);
	if (NULL == next_level_cfg)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_LINGSHU_LEVEL_MAX);
		return;
	}

	if (hunyin_slot_data.hunyin_id <= 0)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_LINGSHU_NOT_INLAY_LIMIT);
		return;
	}

	const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(hunyin_slot_data.hunyin_id);
	if (NULL == hunyin_cfg || hunyin_cfg->special_hunyin) return;

	if (next_level_cfg->lingshu_color > hunyin_cfg->hunyin_color)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_LINGSHU_COLOR_LIMIT);
		return;
	}

	if (m_param.lingshu_exp < cur_level_cfg->up_level_exp)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_LINGSHU_EXP_NOT_ENOUGH);
		return;
	}

	m_param.lingshu_exp -= cur_level_cfg->up_level_exp;

	// 给予
	int old_lingshu_level = hunyin_slot_data.lingshu_level;
	++hunyin_slot_data.lingshu_level;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);

	this->SendBaseInfo();

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "ShenzhouWeapon::LingshuUpLevel user %d %s, hunqi %d, hunyin_slot %d, old_level %d , new_level %d",
		m_role->GetUID(), m_role->GetName(), hunqi_id, hunyin_slot, old_lingshu_level, hunyin_slot_data.lingshu_level);
}

void ShenzhouWeapon::OnRoleUpLevel(int level)
{
	for (int i = 0; i < SHENZHOU_WEAPON_COUNT; i++)
	{
		if (0 == (m_param.xilian_data[i].xilian_slot_open_falg & (1 << 0)))
		{
			const SZXilianOpenCfg *xilian_open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetXilianOpenCfg(i, 0);
			if (NULL != xilian_open_cfg)
			{
				if (level >= xilian_open_cfg->open_level)
				{
					m_param.xilian_data[i].xilian_slot_open_falg |= (1 << 0);
					this->XilianOneReq(i, 0, XL_COUMME_COLOR_FREE, false);
				}
			}
		}
	}
}

int ShenzhouWeapon::GetActiveCount()
{
	int count = 0;
	for (const auto &data : m_param.weapon_data)
	{
		if (data.weapon_level > 0)
		{
			++count;
		}
	}

	return count;
}

int ShenzhouWeapon::GetSatisfyMagicalPreciousHunyinCount(int order)
{
	int suit_count = 0;
	for (const auto &data : m_param.weapon_data)
	{
		for (const auto &hunyin_data : data.hunyin_slot)
		{
			int hunyin_id = hunyin_data.hunyin_id;
			const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(hunyin_id);
			if (nullptr != hunyin_cfg && !hunyin_cfg->special_hunyin && hunyin_cfg->hunyin_color >= order)
			{
				++suit_count;
			}
		}
	}

	return suit_count;
}

void ShenzhouWeapon::SpecialHunyinInlay(int hunqi_id, int hunyin_slot, int index_in_bag)
{
	if (hunqi_id < 0 || hunqi_id >= SHENZHOU_WEAPON_COUNT) return;

	if (hunyin_slot < 0 || hunyin_slot >= SHENZHOU_SPECIAL_HUNYIN_SLOT_COUNT) return;

	if (m_role->GetKnapsack()->IsLock() || m_role->GetSublock()->CheckHasLock())
	{
		m_role->NoticeNum(errornum::EN_KNAPSACK_IS_LOCK);
		return;
	}

	// 人物等级限制
	const SZSpecialHunyinOpenCfg *open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetSpecialHunyingOpenCfg(hunqi_id, hunyin_slot);
	if (nullptr == open_cfg || m_role->GetLevel() < open_cfg->role_level)
	{
		return;
	}

	// 魂器等级限制
	const ShenzhouHunyinSoltOpenCfg *slot_open_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetSpecialHunyinSlotOpenCfg(hunqi_id, hunyin_slot);
	if (NULL == slot_open_cfg) return;

	if (m_param.weapon_data[hunqi_id].weapon_level < slot_open_cfg->open_hunqi_level)
	{
		return;
	}

	ItemGridData grid_data;
	if (!m_role->GetKnapsack()->GetItemGridData(index_in_bag, &grid_data) || grid_data.Invalid()) return;

	const ShenzhouHunYinCfg *hunyin_cfg = LOGIC_CONFIG->GetShenzhouWeaponCfg().GetHunYinCfg(grid_data.item_id);
	if (NULL == hunyin_cfg || !hunyin_cfg->special_hunyin) return;

	if (hunyin_cfg->inlay_slot != hunyin_slot && hunyin_cfg->inlay_slot != ShenzhouHunYinCfg::SPECIAL_HUNYIN_VALID_FOR_ALL_SLOT)
	{
		m_role->NoticeNum(errornum::EN_SHENZHOU_WEAPON_HUNYIN_TYPE_LIMIT);
		return;
	}

	ShenzhouHunyinSlot &hunyin_item = m_param.special_hunyin_slot[hunqi_id][hunyin_slot];

	if (!m_role->GetKnapsack()->ConsumeItemByIndex(index_in_bag, 1, "SpecialHunyinInlay")) return;

	const ItemConfigData old_hunyin(hunyin_item.hunyin_id, hunyin_item.is_bind > 0, 1);

	hunyin_item.hunyin_id = grid_data.item_id;
	hunyin_item.is_bind = grid_data.is_bind ? 1 : 0;

	m_role->ReCalcAttr(CharIntAttrs::RECALC_REASON_SHENZHOU_WEAPON);

	this->SendSpecialHunyinInfo();

	// 返还被替换的魂印
	if (nullptr != ITEMPOOL->GetItem(old_hunyin.item_id))
	{
		m_role->GetKnapsack()->PutOrMail(old_hunyin, PUT_REASON_SHENZHOU_HUNYIN_INLAY);
	}

	gamelog::g_log_shenzhou_weapon.printf(LL_INFO, "SpecialHunyinInlay role(%d,%s) inlay_hunyin(%d), replace_hunyin(%d)",
		m_role->GetUID(), m_role->GetName(), grid_data.item_id, old_hunyin.item_id);
}

void ShenzhouWeapon::SendSpecialHunyinInfo()
{
	static Protocol::SCShenzhouSpecialHunyinInfo pro;

	UNSTD_STATIC_CHECK(sizeof(pro.special_hunyin_slot) == sizeof(m_param.special_hunyin_slot));

	memcpy(pro.special_hunyin_slot, m_param.special_hunyin_slot, sizeof(m_param.special_hunyin_slot));

	SEND_TO_ROLE(m_role, pro);
}
