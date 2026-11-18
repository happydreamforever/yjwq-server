#include "jinjiesysfunchelper.hpp"
#include "obj/character/role.h"
#include "other/cloak/cloakmanager.hpp"
#include "other/mount/mountmanager.hpp"
#include "other/wing/wingmanager.hpp"
#include "other/halo/halomanager.hpp"
#include "other/footprint/footprint.hpp"
#include "other/fightmount/fightmountmanager.hpp"
#include "other/shengong/shengongmanager.hpp"
#include "other/shenyi/shenyimanager.hpp"
#include "other/yaoshi/yaoshimanager.hpp"
#include "other/toushi/toushimanager.hpp"
#include "other/qilinbi/qilinbimanager.hpp"
#include "other/mask/maskmanager.hpp"
#include "other/xianbao/xianbaomanager.hpp"
#include "other/lingzhu/lingzhumanager.hpp"
#include "other/lingchong/lingchongmanager.hpp"
#include "other/linggong/linggongmanager.hpp"
#include "other/lingqi/lingqimanager.hpp"
#include "other/jinjiesysreward/jinjiesysrewardmgr.hpp"

#define INIT_GET_GRADE_FUNC(sys_type, func)\
{\
	m_func_list[sys_type].get_grade_func = [](Role *role)->int\
	{\
		if (nullptr == role) \
		{ \
			return 0; \
		} \
		return func;\
	};\
}

#define INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(sys_type, func) \
{ \
	m_func_list[sys_type].check_special_img_func = [](Role *role, int img_id) -> bool \
	{ \
		if (nullptr == role) \
		{ \
			return false; \
		} \
		return func(img_id); \
	}; \
}

#define INIT_ACTIVE_SPECIAL_IMG_FUNC(sys_type, func) \
{ \
	m_func_list[sys_type].active_special_img_func = [](Role *role, int img_id) -> bool \
	{ \
		if (nullptr == role) \
		{ \
			return false; \
		} \
		return func(img_id); \
	}; \
}

JinjiesysFuncHelper::JinjiesysFuncHelper()
{
	this->InitGetGradeFunc();
	this->InitCheckSpecialImgActiveFunc();
	this->InitActiveSpecialImgFunc();
}

const JinjiesysFuncStruct * JinjiesysFuncHelper::GetFuncStruct(int jinjie_type)
{
	if (jinjie_type < JINJIE_TYPE_CLOAK || jinjie_type >= JINJIE_TYPE_MAX)
	{
		return nullptr;
	}

	return &m_func_list[jinjie_type];
}

void JinjiesysFuncHelper::OnActiveSpecialImg(Role *role, int jinjie_type, int special_img_id)
{
	if (nullptr == role)
	{
		return;
	}

	if (jinjie_type < JINJIE_TYPE_CLOAK || jinjie_type >= JINJIE_TYPE_MAX)
	{
		return;
	}

	JinjieSysRewardMgr::Instance().CheckJinjieSysReward(role, jinjie_type, special_img_id);
}

void JinjiesysFuncHelper::OnUpgrade(Role *role, int jinjie_type, int old_grade, int new_grade)
{
	if (nullptr == role)
	{
		return;
	}

	if (jinjie_type < JINJIE_TYPE_CLOAK || jinjie_type >= JINJIE_TYPE_MAX)
	{
		return;
	}

	JinjieSysRewardMgr::Instance().OnJinjieSysRewardUpgrade(role, jinjie_type, new_grade);
}

void JinjiesysFuncHelper::InitGetGradeFunc()
{
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_CLOAK, role->GetCloakManager()->GetCloakParam()->level);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_FIGHT_MOUNT, role->GetFightMountManager()->GetFightMountParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_FOOTPRINT, role->GetFootPrint()->GetFootprintParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_HALO, role->GetHalo()->GetHaloParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_LINGZHU, role->GetLingZhuManager()->GetLingZhuParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_MASK, role->GetMaskManager()->GetMaskParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_MOUNT, role->GetMountManager()->GetMountParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_QILINBI, role->GetQiLinBiManager()->GetQiLinBiParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_SHENGONG, role->GetShengong()->GetShengongParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_SHENYI, role->GetShenyi()->GetShenyiParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_TOUSHI, role->GetTouShiManager()->GetTouShiParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_WING, role->GetWing()->GetWingParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_XIANBAO, role->GetXianBaoManager()->GetXianBaoParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_YAOSHI, role->GetYaoShiManager()->GetYaoShiParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_LINGGONG, role->GetLingGongManager()->GetLingGongParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_LINGQI, role->GetLingQiManager()->GetLingQiParam()->grade);
	INIT_GET_GRADE_FUNC(JINJIE_TYPE_LINGCHONG, role->GetLingChongManager()->GetParam()->grade);
	//INIT_GET_GRADE_FUNC(JINJIE_TYPE_WEIYAN, role->GetWeiYan()->GetParam()->grade);
}

void JinjiesysFuncHelper::InitCheckSpecialImgActiveFunc()
{
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_CLOAK, role->GetCloakManager()->GetCloakParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_FIGHT_MOUNT, role->GetFightMountManager()->GetFightMountParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_FOOTPRINT, role->GetFootPrint()->GetFootprintParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_HALO, role->GetHalo()->GetHaloParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGZHU, role->GetLingZhuManager()->GetLingZhuParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_MASK, role->GetMaskManager()->GetMaskParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_MOUNT, role->GetMountManager()->GetMountParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_QILINBI, role->GetQiLinBiManager()->GetQiLinBiParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_SHENGONG, role->GetShengong()->GetShengongParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_SHENYI, role->GetShenyi()->GetShenyiParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_TOUSHI, role->GetTouShiManager()->GetTouShiParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_WING, role->GetWing()->GetWingParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_XIANBAO, role->GetXianBaoManager()->GetXianBaoParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_YAOSHI, role->GetYaoShiManager()->GetYaoShiParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGGONG, role->GetLingGongManager()->GetLingGongParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGQI, role->GetLingQiManager()->GetLingQiParam()->IsSpecialImageActive);
	INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGCHONG, role->GetLingChongManager()->GetParam()->IsSpecialImageActive);
	//INIT_CHECK_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_WEIYAN, role->GetWeiYan()->GetParam()->IsSpecialImageActive);
}

void JinjiesysFuncHelper::InitActiveSpecialImgFunc()
{
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_CLOAK, role->GetCloakManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_FIGHT_MOUNT, role->GetFightMountManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_FOOTPRINT, role->GetFootPrint()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_HALO, role->GetHalo()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGZHU, role->GetLingZhuManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_MASK, role->GetMaskManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_MOUNT, role->GetMountManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_QILINBI, role->GetQiLinBiManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_SHENGONG, role->GetShengong()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_SHENYI, role->GetShenyi()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_TOUSHI, role->GetTouShiManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_WING, role->GetWing()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_XIANBAO, role->GetXianBaoManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_YAOSHI, role->GetYaoShiManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGGONG, role->GetLingGongManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGQI, role->GetLingQiManager()->ActiveSpecialImage);
	INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_LINGCHONG, role->GetLingChongManager()->ActiveSpecialImage);
	//INIT_ACTIVE_SPECIAL_IMG_FUNC(JINJIE_TYPE_WEIYAN, role->GetWeiYan()->ActiveSpecialImage);
}