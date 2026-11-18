#include "capability.hpp"
#include "obj/character/role.h"
#include "protocal/msgrole.h"
#include "engineadapter.h"
#include "other/event/eventhandler.hpp"
#include "servercommon/struct/historycapparam.hpp"

Capability::Capability() : m_role(NULL), m_total_cap(0), m_gm_total_cap(0), m_max_cap(0), m_other_cap(0)
{
	memset(m_cap_list, 0, sizeof(m_cap_list));
}

Capability::~Capability()
{

}

void Capability::Init(Role *role, int max_cap)
{
	m_role = role;
	m_max_cap = max_cap;
}

void Capability::OnRoleReCalcAttrBegin(bool recalc_all)
{
	m_total_cap = 0;
	m_other_cap = 0;

	if (recalc_all) 
	{
		memset(m_cap_list, 0, sizeof(m_cap_list));
	}
}

void Capability::OnRoleReCalcAttrEnd(bool notify)
{
	int old_total_cap = m_total_cap;

// 	for (int i = CAPABILITY_TYPE_INVALID + 1; i < CAPABILITY_TYPE_MAX; i++)
// 	{
// 		m_total_cap += m_cap_list[i];
// 	}
	//战力改为统一计算
	m_cap_list[CAPABILITY_TYPE_TOTAL] += m_other_cap;
	m_total_cap = m_cap_list[CAPABILITY_TYPE_TOTAL];

	if (m_total_cap > m_max_cap)
	{
		m_max_cap = m_total_cap;
	}

	if (old_total_cap != m_total_cap)
	{
		m_role->OnRoleBaseInfoChange();
	}

	if (notify) this->SendRoleCapability();

	EventHandler::Instance().OnChangeCapability(m_role, CAPABILITY_TYPE_INVALID);
}

void Capability::OnGetRoleCapa()
{
	this->SendRoleCapability();
}

void Capability::ReCalcCap(int cap_type, const CharIntAttrs &diff_int_attrs)
{
	if (cap_type <= CAPABILITY_TYPE_INVALID || cap_type >= CAPABILITY_TYPE_MAX) return;

	m_cap_list[cap_type] = Capability::GetCapByAttr(diff_int_attrs);

	EventHandler::Instance().OnChangeCapability(m_role, cap_type);
}

void Capability::AddCap(int cap_type, int cap)
{
	if (cap_type <= CAPABILITY_TYPE_INVALID || cap_type >= CAPABILITY_TYPE_MAX) return;

	m_cap_list[cap_type] += cap;
	m_other_cap += cap;

	EventHandler::Instance().OnChangeCapability(m_role, cap_type);
}

void Capability::SetCap(int cap_type, int cap)
{
	if (cap_type <= CAPABILITY_TYPE_INVALID || cap_type >= CAPABILITY_TYPE_MAX) return;

	m_cap_list[cap_type] = cap;

	EventHandler::Instance().OnChangeCapability(m_role, cap_type);
}

int Capability::GetRoleCapability(int cap_type)
{
	if (cap_type <= CAPABILITY_TYPE_INVALID || cap_type >= CAPABILITY_TYPE_MAX) return 0;

	return m_cap_list[cap_type];
}

int Capability::GetTotalCapability()
{
	if (m_gm_total_cap > 0)
	{
		return m_gm_total_cap;
	}

	return m_total_cap;
}

int Capability::GetCapByAttr(const CharIntAttrs &diff_int_attrs)
{
	double jingzhun_per = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_JINGZHUN] * ROLE_ATTR_PER;
	double baoji_per = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_BAOJI] * ROLE_ATTR_PER;
	double pofang_per = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_POFANG] * ROLE_ATTR_PER;
	double mianshang_per = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_PER_MIANSHANG] * ROLE_ATTR_PER;
	double huixinyiji_per = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_HUIXINYIJI] * ROLE_ATTR_PER;

	int max_hp = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MAXHP];
	int gongji = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_GONGJI];
	int fangyu = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FANGYU];
	int mingzhong = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_MINGZHONG];
	int shanbi = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_SHANBI];
	int baoji = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_BAOJI];
	int jianren = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_JIANREN];
	int fujia_shanghai = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_FUJIA_SHANGHAI];
	int constant_zengshang = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_ZENGSHANG];
	int constant_mianshang = diff_int_attrs.m_attrs[CharIntAttrs::BASE_CHARINTATTR_TYPE_CONSTANT_MIANSHANG];

	// 战力 = (生命 * 0.2 * (1 + 免伤 * 1) + 攻击 * 4.1 * (1 + 会心一击率 * 0.6) * (1 + 暴伤 * 0.3) * (1 + 破甲 * 0.8) * (1 + 增伤 *1.3) + 防御 * 3.4 + 命中 * 1.5 + 闪避 * 1.8 + 暴击 * 2.4 + 抗暴 * 1.9 + 女神攻击 * 1.6) * 0.625
	double cap = (max_hp * 0.2 * (1 + mianshang_per));
	cap += (gongji * 4.1 * (1 + huixinyiji_per * 0.6) * (1.0 + baoji_per * 0.3) * (1.0 + jingzhun_per * 0.8) * (1.0 + pofang_per * 1.3));
	cap += (fangyu * 3.4);
	cap += (mingzhong * 1.5);
	cap += (shanbi * 1.8);
	cap += (baoji * 2.4);
	cap += (jianren * 1.9);
	cap += (fujia_shanghai * 1.6);
	cap += (constant_zengshang * 3.0);
	cap += (constant_mianshang * 3.0);
	cap *= 0.625 * 3;

	return static_cast<int>(cap);
}


void Capability::GmSetCapability(int capability)
{
	if (capability < 0) return;

	m_gm_total_cap = capability;

	CharIntAttrs temp_attrs;

	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP] = static_cast<Attribute>(m_gm_total_cap * 2.01320501432999);
	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI] = static_cast<Attribute>(m_gm_total_cap * 0.160063891074335);
	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU] = static_cast<Attribute>(m_gm_total_cap * 0.0640255564297339);
	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG] = static_cast<Attribute>(m_gm_total_cap * 0.032012778214867);
	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI] = static_cast<Attribute>(m_gm_total_cap * 0.0256103836282947);
	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI] = static_cast<Attribute>(m_gm_total_cap * 0.0480193686428019);
	temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN] = static_cast<Attribute>(m_gm_total_cap * 0.0600241101432516);
	
	Attribute delta_maxhp = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP, delta_maxhp);
	m_role->ChangeHp(&temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MAXHP]);
	m_role->AddGmChangeMaxHp(delta_maxhp);

	Attribute delta_gongji = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_GONGJI, delta_gongji);
	m_role->AddGmChangeGongji(delta_gongji);

	Attribute delta_fangyu = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_FANGYU, delta_fangyu);
	m_role->AddGmChangeFangYu(delta_fangyu);

	Attribute delta_mingzhong = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_MINGZHONG, delta_mingzhong);
	m_role->AddGmChangeMingZhong(delta_mingzhong);

	Attribute delta_shanbi = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_SHANBI, delta_shanbi);
	m_role->AddGmChangeShanBi(delta_shanbi);

	Attribute delta_baoji = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_BAOJI, delta_baoji);
	m_role->AddGmChangeBaoJi(delta_baoji);

	Attribute delta_jianren = temp_attrs.m_attrs[CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN] - m_role->GetCharaIntAttr(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN);
	m_role->ChangeCharAttrHelper(CharIntAttrs::FIGHT_CHARINTATTR_TYPE_JIANREN, delta_jianren);
	m_role->AddGmChangeJianRen(delta_jianren);

	this->SendRoleCapability();
	m_role->SendAttributeInfo();

	EventHandler::Instance().OnChangeCapability(m_role, CAPABILITY_TYPE_INVALID);
}

void Capability::SendRoleCapability()
{
//	if (m_role->IsInCross()) 
//	{
//		return;
//	}

	static Protocol::SCRoleCapability rc;

	for (int i = CAPABILITY_TYPE_INVALID; i < CAPABILITY_TYPE_MAX; i++)
	{
		rc.capability_list[i] = m_cap_list[i];
	}

	rc.total_capability = this->GetTotalCapability();
	rc.other_capability = m_other_cap;

	EngineAdapter::Instance().NetSend(m_role->GetNetId(), (const char*)&rc, sizeof(rc));
}

int Capability::GetHistoryType(int cap_type)
{
	int history_cap_type = HISTORY_CAPABILITY_TYPE_MAX;

	switch(cap_type)
	{
	case CAPABILITY_TYPE_TOTAL:
		history_cap_type = HISTORY_CAPABILITY_TYPE_TAOTAL;
		break;

	case CAPABILITY_TYPE_MENTALITY:
	case CAPABILITY_TYPE_GEM:
	case CAPABILITY_TYPE_WASH:
		history_cap_type = HISTORY_CAPABILITY_TYPE_WASH;
		break;

	case CAPABILITY_TYPE_EQUIPMENT:
		history_cap_type = HISTORY_CAPABILITY_TYPE_EQUIPMENT;
		break;

	case CAPABILITY_TYPE_WING:
		history_cap_type = HISTORY_CAPABILITY_TYPE_WING;
		break;

	case CAPABILITY_TYPE_MOUNT:
		history_cap_type = HISTORY_CAPABILITY_TYPE_MOUNT;
		break;

	case CAPABILITY_TYPE_JINGLING:
		history_cap_type = HISTORY_CAPABILITY_TYPE_JINGLING;
		break;

	case CAPABILITY_TYPE_SHENZHUANG:
		history_cap_type = HISTORY_CAPABILITY_TYPE_SHENZHUANG;
		break;

	case CAPABILITY_TYPE_XIANNV:
		history_cap_type = HISTORY_CAPABILITY_TYPE_XIANNV;
		break;
	}

	return history_cap_type;
}

