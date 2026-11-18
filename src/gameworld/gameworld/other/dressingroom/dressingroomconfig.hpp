#ifndef __DRESSING_ROOM_CONFIG_HPP__
#define __DRESSING_ROOM_CONFIG_HPP__

#include "servercommon/configbase.h"
#include <vector>
#include <functional>
#include <set>

class TiXmlElement;
class Role;

struct SuitIDCfg
{
	bool operator< (const SuitIDCfg &rhs) const
	{
		if (suit_system_type != rhs.suit_system_type)
		{
			return suit_system_type < rhs.suit_system_type;
		}

		return img_id < rhs.img_id;
	}

	int suit_system_type = -1;
	int img_id = 0;
	int suit_index = -1;
	int sub_index = -1;
};

struct DressingRoomSuitCfg
{
	struct SuitAttrCfg
	{
		int img_count = 0;
		int hp = 0;
		int gongji = 0;
		int fangyu = 0;
		int mingzhong = 0;
		int shanbi = 0;
		int baoji = 0;
		int jianren = 0;

		int hp_per = 0;
		int gongji_per = 0;
		int fangyu_per = 0;
		int mingzhong_per = 0;
		int shanbi_per = 0;
		int baoji_per = 0;
		int jianren_per = 0;
	};

	int suit_index = -1;
	std::vector<SuitIDCfg> id_cfg_vec;
	std::vector<SuitAttrCfg> attr_cfg_vec;
};

struct SystemFuncHelper
{
	SystemFuncHelper() : check_special_img_func(nullptr)
	{}

	using CheckSystemSpecialImgActiveFunc = std::function<bool(Role *role, int img_id)>;
	CheckSystemSpecialImgActiveFunc check_special_img_func;
};

class DressingRoomConfig : public ConfigBase
{
public:
	DressingRoomConfig();
	~DressingRoomConfig();

	enum SPECIAL_IMG_TYPE
	{
		SPECIAL_IMG_TYPE_CLOAK = 0,										// 披风
		SPECIAL_IMG_TYPE_FIGHT_MOUNT = 1,								// 战斗坐骑
		SPECIAL_IMG_TYPE_FOOTPRINT = 2,									// 足迹
		SPECIAL_IMG_TYPE_HALO = 3,										// 光环
		SPECIAL_IMG_TYPE_LINGZHU = 4,									// 灵珠
		SPECIAL_IMG_TYPE_MASK = 5,										// 面饰
		SPECIAL_IMG_TYPE_MOUNT = 6,										// 坐骑
		SPECIAL_IMG_TYPE_QILINBI = 7,									// 麒麟臂
		SPECIAL_IMG_TYPE_SHENGONG = 8,									// 神弓
		SPECIAL_IMG_TYPE_SHENYI = 9,									// 神翼
		SPECIAL_IMG_TYPE_TOUSHI = 10,									// 头饰
		SPECIAL_IMG_TYPE_WING = 11,										// 羽翼
		SPECIAL_IMG_TYPE_XIANBAO = 12,									// 仙宝
		SPECIAL_IMG_TYPE_YAOSHI = 13,									// 腰饰
		SPECIAL_IMG_TYPE_JINGLING = 14,									// 精灵
		SPECIAL_IMG_TYPE_XIANNV = 15,									// 仙女
		SPECIAL_IMG_TYPE_SHIZHUANG_PART_0 = 16,							// 时装-部位0
		SPECIAL_IMG_TYPE_SHIZHUANG_PART_1 = 17,							// 时装-部位1
		SPECIAL_IMG_TYPE_MULIT_MOUNT = 18,								// 双骑
		SPECIAL_IMG_TYPE_LINGGONG = 19,									// 灵弓
		SPECIAL_IMG_TYPE_LINGQI = 20,									// 灵骑
		SPECIAL_IMG_TYPE_LINGCHONG = 21,								// 灵宠

		SPECIAL_IMG_TYPE_MAX
	};

	bool Init(const std::string &configname, std::string *err);

	int GetSuitCount() { return static_cast<int>(m_suit_cfg_vec.size()); }
	const DressingRoomSuitCfg::SuitAttrCfg * GetSuitAttrCfg(int suit_index, int suit_count);
	const std::vector<SuitIDCfg> * GetSuitIDCfgVec(int suit_index);
	const SystemFuncHelper * GetFuncHelper(int type);
	const SuitIDCfg * GetSuitInfo(int system_type, int img_id);

private:
	int InitSuitIDCfg(TiXmlElement *root_element);
	int InitSuitAttrCfg(TiXmlElement *root_element);

	void InitFuncHelper();

	std::set<SuitIDCfg> m_suit_id_cfg_set;
	std::vector<DressingRoomSuitCfg> m_suit_cfg_vec;

	SystemFuncHelper m_func_list[SPECIAL_IMG_TYPE_MAX];
};

#endif //__DRESSING_ROOM_CONFIG_HPP__
