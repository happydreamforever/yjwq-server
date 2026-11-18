#ifndef __FIGHT_MOUNTPARAM_HPP__
#define __FIGHT_MOUNTPARAM_HPP__

#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)

struct FightMountParam
{
	static const int MAX_GRADE = 30;						// 最大阶数
	static const int MAX_IMAGE_ID = 20;						// 最大形象ID
	static const int MAX_STAR_LEVEL = MAX_IMAGE_ID * 10;	// 最大星级
	static const int MAX_UP_STAR_ITEM_COUNT = 10;			// 升星物品最大数量
	static const int MAX_LEVEL = 1000;						// 最大等级
	static const int MAX_SPECIAL_IMAGE_ID = 63;				// 最大特殊形象ID
	static const int MAX_UPGRADE_LIMIT = 150;				// 特殊形象进阶最大等级
	static const int EQUIP_COUNT = 4;						// 装备数量
	static const int EQUIP_MAX_LEVEL = 100;					// 装备最大等级
	static const int SKILL_COUNT = 4;						// 技能数量
	static const int SKILL_MAX_LEVEL = 100;					// 技能最大等级

	FightMountParam()
	{
		this->Reset();
	}

	enum MOUNTFLAG
	{
		MOUNTFLAG_ON = 1,
	};

	void Reset()
	{
		mount_flag = 0;
		reserved = 0;
		level = 0;
		grade = 0;
		old_grade_bless_val = 0;
		used_imageid = 0;
		shuxingdan_count = 0;
		chengzhangdan_count = 0;
	
		active_image_flag = 0;
		active_special_image_flag = 0;
		clear_upgrade_time = 0;

		memset(old_equip_level_list, 0, sizeof(old_equip_level_list)); 
		memset(equip_level_list, 0, sizeof(equip_level_list));
		memset(skill_level_list, 0, sizeof(skill_level_list));
		memset(special_img_grade_list, 0, sizeof(special_img_grade_list));
		star_level = 0;
		reserved_1 = 0;
		grade_bless_val = 0;
		equip_skill_level = 0;
		capability = 0;
	}

	bool IsFightMountActived()
	{
		return active_image_flag != 0;
	}

	bool IsImageActive(int attr_id) 
	{
		return 0 != (active_image_flag & (1 << attr_id));
	}

	void ActiveImage(int attr_id) 
	{
		active_image_flag |= (1 << attr_id);
	}

	bool IsAnySpecialImageActive()
	{
		return 0 != active_special_image_flag;
	}

	bool IsSpecialImageActive(int attr_id) 
	{
		return 0 != (active_special_image_flag & (LL_ONE_BIT << attr_id));
	}

	void ActiveSpecialImage(int attr_id) 
	{
		active_special_image_flag |= (LL_ONE_BIT << attr_id);
	}

	bool IsOnFightMount()
	{
		return 0 != (mount_flag & MOUNTFLAG_ON);
	}

	void OnFightMount()
	{
		mount_flag |= MOUNTFLAG_ON;
	}

	void OffFightMount()
	{
		mount_flag &= ~MOUNTFLAG_ON;
	}

	short mount_flag;
	short reserved;
	short level;											// 等级
	short grade;											// 阶
	short old_grade_bless_val;								// 进阶祝福值
	short used_imageid;										// 使用的形象
	short shuxingdan_count;									// 属性丹数量
	short chengzhangdan_count;								// 成长丹数量
	
	int active_image_flag;									// 激活的形象列表
	unsigned long long active_special_image_flag;			// 特殊形象
	unsigned int clear_upgrade_time;						// 清空祝福值的时间

	short old_equip_level_list[EQUIP_COUNT];				// 装备信息【旧】
	short skill_level_list[SKILL_COUNT];					// 技能等级

	short star_level;										// 星级
	short reserved_1;
	int grade_bless_val;									// 进阶祝福值
	int equip_skill_level;									// 装备技能等级

	int capability;											// 战斗力

	char special_img_grade_list[MAX_SPECIAL_IMAGE_ID + 1];	// 特殊形象阶数

	short equip_level_list[EQUIP_COUNT];					// 装备信息【新】
};

#pragma pack(pop)

typedef char FightMountParamHex[sizeof(FightMountParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(FightMountParamHex) < 512);

#endif



