#ifndef __XIANNV_PARAM_HPP__
#define __XIANNV_PARAM_HPP__

#include "servercommon/servercommon.h"

#pragma pack(push) 
#pragma pack(4)

static const int MAX_XIANNV_COUNT = 7;
static const int MAX_XIANNV_POS = 4;
static const int OLD_MAX_XIANNV_HUANHUA_COUNT = 15;						// 最大仙女幻化数量【旧】
static const int MAX_XIANNV_HUANHUA_COUNT = 64;							// 最大仙女幻化数量

const static int XIANNV_SHENGWU_MAX_ID = 3;								// 圣物最大ID
const static int XIANNV_SHENGWU_CHOU_COMSUEM_MAX_COUNT= 20;				// 圣物抽经验消耗最大行数
const static int XIANNV_SHENGWU_GONGMING_MAX_GRID_ID = 28;				// 圣物共鸣格子最大ID
const static int XIANNV_SHENGWU_MILING_TYPE_COUNT = 5;					// 灵液觅灵类型个数
const static int XIANNV_SHENGWU_MILING_FONT_COUNT = 6;					// 灵液觅灵结果数字个数
const static int XIANNV_SHENGWU_CHOU_EXP_COUNT = 6;						// 抽经验（回忆）抽出来的经验碎片个数

enum XiannvShengwuSkillType
{
	XIANNV_SHENGWU_SKILL_TYPE_1 = 1,									// 1）攻击时有X%概率触发，对目标造成Y点伤害，冷却Z秒
	XIANNV_SHENGWU_SKILL_TYPE_2,										// 2）攻击时有X%概率触发，回复自身Y点生命，冷却Z秒
	XIANNV_SHENGWU_SKILL_TYPE_3,										// 3）攻击时有X%概率触发，提升自身Y点防御，持续Z秒，冷却A秒
	XIANNV_SHENGWU_SKILL_TYPE_4,										// 4）受到伤害时X%概率触发，对攻击目标造成Y点伤害，持续Z秒，冷却A秒

	XIANNV_SHENGWU_SKILL_TYPE_COUNT
};

struct XiannvItem
{
	XiannvItem() { this->Reset(); }

	void Reset()
	{
		xn_level = 0;
		xn_zizhi = 0;
	}

	short xn_level;
	short xn_zizhi;
};

struct NvshenShengwuItem
{
	NvshenShengwuItem() { this->Reset(); }

	void Reset()
	{
		level = 0;
		reserve_sh = 0;
		exp = 0;
	}

	short level;
	short reserve_sh;
	int exp;
};

struct XiannvParam
{
	bool IsXnActived()
	{
		return active_xiannv_flag != 0;
	}

	bool IsXiannvActive(int xiannv_id) 
	{
		return 0 != (active_xiannv_flag & (1 << xiannv_id));
	}

	void ActiveXiannv(int xiannv_id) 
	{
		active_xiannv_flag |= (1 << xiannv_id); 
	}

	bool IsHuanHuaActive(int huanhua_id) 
	{
		return 0 != (active_huanhua_flag & (LL_ONE_BIT << huanhua_id));
	}

	void ActiveHuanHua(int huanhua_id) 
	{
		active_huanhua_flag |= (LL_ONE_BIT << huanhua_id);
	}

	void Reset()
	{
		active_xiannv_flag = 0;
		old_active_huanhua_flag = 0;
		active_huanhua_flag = 0;
		huanhua_id = -1;
		reserved = 0;
		memset(xiannv_name, 0, sizeof(xiannv_name));
		reserve_1 = 0;
		reserve_2 = 0;

		for (int i = 0; i < OLD_MAX_XIANNV_HUANHUA_COUNT; ++i)
		{
			old_xiannv_huanhua_level[i] = 0;
		}

		for (int i = 0; i < MAX_XIANNV_HUANHUA_COUNT; ++i)
		{
			xiannv_huanhua_level[i] = 0;			
		}

		for (int i = 0; i < MAX_XIANNV_COUNT; ++i)
		{
			xn_item_list[i].Reset();
		}

		memset(pos_list, -1, sizeof(pos_list));

		shengwu_lingye = 0;
		cur_gold_miling_times = 0;
		shengwu_chou_id = -1;
		memset(shengwu_chou_exp_list, 0, sizeof(shengwu_chou_exp_list));
		memset(all_shengwu_list, 0, sizeof(all_shengwu_list));
		memset(grid_level_list, 0, sizeof(grid_level_list));
		day_free_miling_times = 0;
		day_fetch_ling_time = 0;
		for (int i = 0; i < XIANNV_SHENGWU_MILING_FONT_COUNT; ++i)
		{
			miling_list[i] = -1; // 初始化成无效类型
		}
		is_used_new_huanhua_level = 0;
		is_use_new_active_huanhua_flag = 0;
		active_special_xiannv_time_stamp = 0; 		

		special_xiannv_level = 0;							
		active_special_xiannv_flag = 0;					

		is_new_player_active_special_xiannv = 0;			
		special_xiannv_open_flag = 0;
		can_get_special_xiannv_active_card = 0;
		has_got_special_xiannv_active_card = 0;

		active_xiannv_small_target_flag = 0;
		can_get_xiannv_small_target_title_card = 0;
		has_got_xiannv_small_target_title_card = 0;
		reserve_c_w = 0;
	}

	short active_xiannv_flag;							// 激活的仙女列表
	short old_active_huanhua_flag;						// 激活的幻化列表
	short huanhua_id;									// 幻化id
	short reserved;
	GameName xiannv_name[MAX_XIANNV_COUNT];				// 名字
	int reserve_1;										// 保留1
	int reserve_2;										// 保留2
	int old_xiannv_huanhua_level[OLD_MAX_XIANNV_HUANHUA_COUNT];	// 仙女幻化等级

	XiannvItem xn_item_list[MAX_XIANNV_COUNT];
	char pos_list[MAX_XIANNV_POS];						// 仙女阵形位置 0为主战位

	int shengwu_lingye;									// 圣物灵液
	short cur_gold_miling_times;						// 当前次元宝觅灵次数（领取奖励后清零）
	short shengwu_chou_id;								// 未领取的抽奖exp所属圣物id
	short shengwu_chou_exp_list[XIANNV_SHENGWU_CHOU_EXP_COUNT];		// 未领取的抽奖exp奖励
	NvshenShengwuItem all_shengwu_list[XIANNV_SHENGWU_MAX_ID + 1];

	short grid_level_list[XIANNV_SHENGWU_GONGMING_MAX_GRID_ID + 1];
	char day_free_miling_times;							// 当天免费觅灵次数
	char day_fetch_ling_time;							// 当天获取灵液次数

	char miling_list[XIANNV_SHENGWU_MILING_FONT_COUNT];	// 当前抽到的灵类型列表

	short is_used_new_huanhua_level;					// 是否启动新字段	
	int xiannv_huanhua_level[MAX_XIANNV_HUANHUA_COUNT];	// 仙女幻化等级

	int is_use_new_active_huanhua_flag;					// 是否启动新字段
	long long active_huanhua_flag;						// 幻化flag
	unsigned int active_special_xiannv_time_stamp; 		// 激活特殊伙伴时间戳

	short special_xiannv_level;							// 特殊伙伴等级
	short active_special_xiannv_flag;					// 激活特殊伙伴标记

	char is_new_player_active_special_xiannv;			// 是否是新玩家激活特殊伙伴
	char special_xiannv_open_flag;						// 特殊伙伴功能是否已开启
	char can_get_special_xiannv_active_card;			// 能否领取特殊伙伴激活卡
	char has_got_special_xiannv_active_card;			// 是否已领取特殊伙伴激活卡

	unsigned char active_xiannv_small_target_flag;				//  小目标是否已经激活称号卡
	unsigned char can_get_xiannv_small_target_title_card;		//  小目标是否可以领取称号卡
	unsigned char has_got_xiannv_small_target_title_card;		//	小目标称号卡是否已领取
	char reserve_c_w;
};

#pragma pack(pop)

typedef char XiannvParamHex[sizeof(XiannvParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(XiannvParamHex) < 2048);

#endif // __XIANNV_PARAM_HPP__
