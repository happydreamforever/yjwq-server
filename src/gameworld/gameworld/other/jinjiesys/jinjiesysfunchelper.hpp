#ifndef __JINJIE_SYS_FUNC_HELPER_HPP__
#define __JINJIE_SYS_FUNC_HELPER_HPP__

#include <functional>

class Role;

enum JingjieType
{
	JINJIE_TYPE_CLOAK = 0,										// ≈˚∑Á
	JINJIE_TYPE_FIGHT_MOUNT = 1,								// ’Ω∂∑◊¯∆Ô
	JINJIE_TYPE_FOOTPRINT = 2,									// ◊„º£
	JINJIE_TYPE_HALO = 3,										// π‚ª∑
	JINJIE_TYPE_LINGZHU = 4,									// ¡È÷È
	JINJIE_TYPE_MASK = 5,										// √Ê Œ
	JINJIE_TYPE_MOUNT = 6,										// ◊¯∆Ô
	JINJIE_TYPE_QILINBI = 7,									// ˜Ë˜Î±€
	JINJIE_TYPE_SHENGONG = 8,									// …Òπ≠
	JINJIE_TYPE_SHENYI = 9,										// …Ò“Ì
	JINJIE_TYPE_TOUSHI = 10,									// Õ∑ Œ
	JINJIE_TYPE_WING = 11,										// ”“Ì
	JINJIE_TYPE_XIANBAO = 12,									// œ…±¶
	JINJIE_TYPE_YAOSHI = 13,									// —¸ Œ
	JINJIE_TYPE_LINGGONG = 14,									// ¡Èπ≠
	JINJIE_TYPE_LINGQI = 15,									// ¡È∆Ô
	JINJIE_TYPE_LINGCHONG = 16,									// ¡È≥Ë
//	JINJIE_TYPE_WEIYAN = 17,									// Œ≤—Ê

	JINJIE_TYPE_MAX,
};

struct JinjiesysFuncStruct
{
	using GetGradeFunc = std::function<int(Role *)>;
	using CheckSpecialImgActiveFunc = std::function<bool(Role *, int)>;
	using ActiveSpecialImgFunc = std::function<void(Role *, int)>;

	GetGradeFunc get_grade_func = nullptr;
	CheckSpecialImgActiveFunc check_special_img_func = nullptr;
	ActiveSpecialImgFunc active_special_img_func = nullptr;
};

class JinjiesysFuncHelper
{
public:
	static JinjiesysFuncHelper & Instance()
	{
		static JinjiesysFuncHelper _instance;
		return _instance;
	}

	const JinjiesysFuncStruct * GetFuncStruct(int jinjie_type);
	void OnActiveSpecialImg(Role *role, int jinjie_type, int special_img_id);
	void OnUpgrade(Role *role, int jinjie_type, int old_grade, int new_grade);

private:
	JinjiesysFuncHelper();
	~JinjiesysFuncHelper() = default;

	void InitGetGradeFunc();
	void InitCheckSpecialImgActiveFunc();
	void InitActiveSpecialImgFunc();

	JinjiesysFuncStruct m_func_list[JINJIE_TYPE_MAX];
};

#endif // !__JINJIE_SYS_FUNC_HPP__
