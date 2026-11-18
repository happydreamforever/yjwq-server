#include "gameconfigcommon.h"
#include "monster/monsterpool.h"
#include "obj/character/character.h"
#include "obj/character/attribute.hpp"
#include "gamecommon.h"
#include "scene/sceneregister/sceneregister.hpp"
#include "equipment/equipment.h"

//-------------------------------------------------------------------------------------------

void AttributesConfig::AddAttrs(CharIntAttrs &attrs, double factor) const
{
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP] += (int)(maxhp * factor);
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI] += (int)(gongji * factor);
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU] += (int)(fangyu * factor);
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG] += (int)(mingzhong * factor);
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI] += (int)(shanbi * factor);
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI] += (int)(baoji * factor);
	attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN] += (int)(jianren * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_HURT_INCREASE] += (int)(hurt_increase * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_HURT_REDUCE] += (int)(hurt_reduce * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_IGNORE_FANGYU] += (int)(ignore_fangyu * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_ICE_MASTER] += (int)(ice_master * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FIRE_MASTER] += (int)(fire_master * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_THUNDER_MASTER] += (int)(thunder_master * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_POISON_MASTER] += (int)(poison_master * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_BAOJI] += (int)(per_baoji * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_KANGBAO] += (int)(per_kangbao * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_BAOJI_HURT] += (int)(per_baoji_hurt * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_MINGZHONG] += (int)(per_mingzhong * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_SHANBI] += (int)(per_shanbi * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_POFANG] += (int)(per_pofang * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_MIANSHANG] += (int)(per_mianshang * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_PVP_HURT_INCREASE] += (int)(per_pvp_hurt_increase * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_PVP_HURT_REDUCE] += (int)(per_pvp_hurt_reduce * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_XIXUE] += (int)(per_xixue * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_STUN] += (int)(per_xuanyun * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG] += (int)(constant_zengshang * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_MIANSHANG] += (int)(constant_mianshang * factor);
	//attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MOVE_SPEED] += (int)(move_speed * factor);
}

void AttributesConfig::AddFightAttrs(CharIntAttrs &attrs, double factor /*= 1.0*/) const
{
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HP] += (int)(maxhp * factor);

	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP] += (int)(maxhp * factor);
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI] += (int)(gongji * factor);
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU] += (int)(fangyu * factor);
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG] += (int)(mingzhong * factor);
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI] += (int)(shanbi * factor);
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI] += (int)(baoji * factor);
	attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN] += (int)(jianren * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HURT_INCREASE] += (int)(hurt_increase * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_HURT_REDUCE] += (int)(hurt_reduce * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_IGNORE_FANGYU] += (int)(ignore_fangyu * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_ICE_MASTER] += (int)(ice_master * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FIRE_MASTER] += (int)(fire_master * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_THUNDER_MASTER] += (int)(thunder_master * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_POISON_MASTER] += (int)(poison_master * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_BAOJI] += (int)(per_baoji * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_KANGBAO] += (int)(per_kangbao * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_BAOJI_HURT] += (int)(per_baoji_hurt * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_MINGZHONG] += (int)(per_mingzhong * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_SHANBI] += (int)(per_shanbi * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_POFANG] += (int)(per_pofang * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_MIANSHANG] += (int)(per_mianshang * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_PVP_HURT_INCREASE] += (int)(per_pvp_hurt_increase * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_PVP_HURT_REDUCE] += (int)(per_pvp_hurt_reduce * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_XIXUE] += (int)(per_xixue * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_PER_STUN] += (int)(per_xuanyun * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG] += (int)(constant_zengshang * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_CONSTANT_MIANSHANG] += (int)(constant_mianshang * factor);
	//attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MOVE_SPEED] += (int)(move_speed * factor);
}

bool AttributesConfig::operator!=(const AttributesConfig &rhs) const
{
	return 0 != memcmp(this, &rhs, sizeof(AttributesConfig));
}

AttributesConfig operator-(const AttributesConfig &lhs, const AttributesConfig &rhs)
{
	AttributesConfig result;

	result.maxhp = lhs.maxhp - rhs.maxhp;
	result.gongji = lhs.gongji - rhs.gongji;
	result.fangyu = lhs.fangyu - rhs.fangyu;
	result.mingzhong = lhs.mingzhong - rhs.mingzhong;
	result.shanbi = lhs.shanbi - rhs.shanbi;
	result.baoji = lhs.baoji - rhs.baoji;
	result.jianren = lhs.jianren - rhs.jianren;
	result.hurt_increase = lhs.hurt_increase - rhs.hurt_increase;
	result.hurt_reduce = lhs.hurt_reduce - rhs.hurt_reduce;
	result.ignore_fangyu = lhs.ignore_fangyu - rhs.ignore_fangyu;
	result.ice_master = lhs.ice_master - rhs.ice_master;
	result.fire_master = lhs.fire_master - rhs.fire_master;
	result.thunder_master = lhs.thunder_master - rhs.thunder_master;
	result.poison_master = lhs.poison_master - rhs.poison_master;
	result.per_baoji = lhs.per_baoji - rhs.per_baoji;
	result.per_kangbao = lhs.per_kangbao - rhs.per_kangbao;
	result.per_baoji_hurt = lhs.per_baoji_hurt - rhs.per_baoji_hurt;
	result.per_mingzhong = lhs.per_mingzhong - rhs.per_mingzhong;
	result.per_shanbi = lhs.per_shanbi - rhs.per_shanbi;
	result.per_pofang = lhs.per_pofang - rhs.per_pofang;
	result.per_mianshang = lhs.per_mianshang - rhs.per_mianshang;
	result.per_pvp_hurt_increase = lhs.per_pvp_hurt_increase - rhs.per_pvp_hurt_increase;
	result.per_pvp_hurt_reduce = lhs.per_pvp_hurt_reduce - rhs.per_pvp_hurt_reduce;
	result.per_xixue = lhs.per_xixue - rhs.per_xixue;
	result.per_xuanyun = lhs.per_xuanyun - rhs.per_xuanyun;
	result.constant_mianshang = lhs.constant_mianshang - rhs.constant_mianshang;
	result.constant_zengshang = lhs.constant_zengshang - rhs.constant_zengshang;
	result.move_speed = lhs.move_speed - rhs.move_speed;

	return result;
}

AttributesConfig operator+(const AttributesConfig &lhs, const AttributesConfig &rhs)
{
	AttributesConfig result;

	result.maxhp = lhs.maxhp + rhs.maxhp;
	result.gongji = lhs.gongji + rhs.gongji;
	result.fangyu = lhs.fangyu + rhs.fangyu;
	result.mingzhong = lhs.mingzhong + rhs.mingzhong;
	result.shanbi = lhs.shanbi + rhs.shanbi;
	result.baoji = lhs.baoji + rhs.baoji;
	result.jianren = lhs.jianren + rhs.jianren;
	result.hurt_increase = lhs.hurt_increase + rhs.hurt_increase;
	result.hurt_reduce = lhs.hurt_reduce + rhs.hurt_reduce;
	result.ignore_fangyu = lhs.ignore_fangyu + rhs.ignore_fangyu;
	result.ice_master = lhs.ice_master + rhs.ice_master;
	result.fire_master = lhs.fire_master + rhs.fire_master;
	result.thunder_master = lhs.thunder_master + rhs.thunder_master;
	result.poison_master = lhs.poison_master + rhs.poison_master;
	result.per_baoji = lhs.per_baoji + rhs.per_baoji;
	result.per_kangbao = lhs.per_kangbao + rhs.per_kangbao;
	result.per_baoji_hurt = lhs.per_baoji_hurt + rhs.per_baoji_hurt;
	result.per_mingzhong = lhs.per_mingzhong + rhs.per_mingzhong;
	result.per_shanbi = lhs.per_shanbi + rhs.per_shanbi;
	result.per_pofang = lhs.per_pofang + rhs.per_pofang;
	result.per_mianshang = lhs.per_mianshang + rhs.per_mianshang;
	result.per_pvp_hurt_increase = lhs.per_pvp_hurt_increase + rhs.per_pvp_hurt_increase;
	result.per_pvp_hurt_reduce = lhs.per_pvp_hurt_reduce + rhs.per_pvp_hurt_reduce;
	result.per_xixue = lhs.per_xixue + rhs.per_xixue;
	result.per_xuanyun = lhs.per_xuanyun + rhs.per_xuanyun;
	result.constant_mianshang = lhs.constant_mianshang + rhs.constant_mianshang;
	result.constant_zengshang = lhs.constant_zengshang + rhs.constant_zengshang;
	result.move_speed = lhs.move_speed + rhs.move_speed;

	return result;
}

//-------------------------------------------------------------------------------------------

void AttributesMasterConfig::SetAttr(CharIntAttrs &attrs) const
{
	/*attrs.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_ICE_MASTER, ice_master);
	attrs.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_FIRE_MASTER, ice_master);
	attrs.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_THUNDER_MASTER, ice_master);
	attrs.SetAttr(CharIntAttrs::BASE_CHARINTATTR_TYPE_POISON_MASTER, ice_master);

	attrs.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_ICE_MASTER, ice_master);
	attrs.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FIRE_MASTER, ice_master);
	attrs.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_THUNDER_MASTER, ice_master);
	attrs.SetAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_POISON_MASTER, ice_master);*/
}

//-------------------------------------------------------------------------------------------

bool ReadSceneID(TiXmlElement *data_element, const char *name, int &scene_id)
{
	return GetSubNodeValue(data_element, name, scene_id) && SceneRegister::Instance().CheckSceneIsExist(scene_id);
}

//-------------------------------------------------------------------------------------------

bool ReadMonsterID(TiXmlElement *data_element, const char *name, UInt16 &monster_id)
{
	return GetSubNodeValue(data_element, name, monster_id) && MONSTERPOOL->GetMonsterParam(monster_id);
}

//-------------------------------------------------------------------------------------------

bool AttrPairConfig::ReadConfig(TiXmlElement *data_element, const char *type, const char *value)
{
	static const std::map<std::string, int> type_name_map = {
		{ "all_percent", SPECIAL_ATTR_TYPE_ALL_PERCENT },
		{"toukui_percent", SPECIAL_ATTR_TYPE_PERCENT_TOUKUI },
		{"yifu_percent", SPECIAL_ATTR_TYPE_PERCENT_YIFU},
		{"kuzi_percent", SPECIAL_ATTR_TYPE_PERCENT_KUZI},
		{"xiezi_percent", SPECIAL_ATTR_TYPE_PERCENT_XIEZI},
		{"hushou_percent", SPECIAL_ATTR_TYPE_PERCENT_HUSHOU},
		{"xianglian_percent", SPECIAL_ATTR_TYPE_PERCENT_XIANGLIAN},
		{"wuqi_percent", SPECIAL_ATTR_TYPE_PERCENT_WUQI},
		{"yaodai_percent", SPECIAL_ATTR_TYPE_PERCENT_YAODAI},

		{ "maxhp", CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP },
		{ "gongji", CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI },
		{ "fangyu", CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU },
		{ "mingzhong", CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG },
		{ "shanbi", CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI },
		{ "baoji", CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI },
		{ "jianren", CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN },
	};

	static std::string type_name;
	if (!GetSubNodeValue(data_element, type, type_name))
	{
		type_name = "";
		return true;  // 可以为空，代表没有属性
	}

	auto it = type_name_map.find(type_name);
	if (it == type_name_map.end())
	{
		return false;
	}

	if (!GetSubNodeValue(data_element, value, attr_value))
	{
		return false;
	}

	attr_type = it->second;

	return true;
}

void AttrPairConfig::AddAttrs(CharIntAttrs &attrs, double factor) const
{
	if (CharIntAttrs::IsRoleBaseAttr(attr_type))
	{
		attrs.m_attrs[attr_type] += (int)(attr_value * factor);
	}
}

int AttrPairConfig::GetEquipPercentAttrs(int equip_index) const
{
	static const std::map<int, int> attr_type_map = {
		{ Equipment::E_INDEX_TOUKUI, SPECIAL_ATTR_TYPE_PERCENT_TOUKUI},
		{ Equipment::E_INDEX_YIFU, SPECIAL_ATTR_TYPE_PERCENT_YIFU},
		{ Equipment::E_INDEX_KUZI, SPECIAL_ATTR_TYPE_PERCENT_KUZI},
		{ Equipment::E_INDEX_XIEZI, SPECIAL_ATTR_TYPE_PERCENT_XIEZI},
		{ Equipment::E_INDEX_HUSHOU, SPECIAL_ATTR_TYPE_PERCENT_HUSHOU},
		{ Equipment::E_INDEX_XIANGLIAN, SPECIAL_ATTR_TYPE_PERCENT_XIANGLIAN},
		{ Equipment::E_INDEX_WUQI, SPECIAL_ATTR_TYPE_PERCENT_WUQI},
		{ Equipment::E_INDEX_YAODAI, SPECIAL_ATTR_TYPE_PERCENT_YAODAI}
	};

	const auto it = attr_type_map.find(equip_index);
	if (it != attr_type_map.end() && it->second == attr_type)
	{
		return attr_value;
	}

	return 0;
}