#ifndef __JINGLING_DEF_HPP__
#define __JINGLING_DEF_HPP__

#include "servercommon.h"
#include "servercommon/struct/itemlistparam.h"

#pragma pack(push, 4)

const static int JINGLING_MAX_LEVEL = 200;										// 精灵最大等级
const static int JINGLING_MAX_TAKEON_NUM = 4;									// 精灵穿戴最大数
const static int JINGLING_MAX_GROUP_IN_ONECE = 6;								// 一次性精灵组合最大数

const static int JINGLING_CARD_MAX_TYPE = 16;									// 精灵卡牌最大类型
const static int JINGLING_CARD_ATTR_COUNT = 3;									// 精灵卡牌增加属性数量
const static int JINGLING_CARD_MAX_LEVEL = 200;									// 精灵卡牌最大等级
const static int JINGLING_CARD_STUFF_ADD_EXP = 1;								// 精灵卡牌材料增加经验值

static const int JINGLING_SHUXINGDAN_MAX_TYPE = 3;								// 属性丹
static const int JINGLING_MAX_IMAGE_ID = 10;									// 最大形象ID
static const int JINGLING_MAX_GRADE = 10;										// 最大阶数
static const int JINGLING_EQUIP_MAX_PART = 8;									// 装备最大部位

static const int JINGLING_PTHANTOM_MAX_LEVEL = 150;								// 最大幻化等级
static const int JINGLING_SOUL_MAX_LEVEL = 10;									// 聚灵最大等级

static const int JINGLING_PTHANTOM_MAX_TYPE = 10;								// 幻化类型 
static const int NEW_JINGLING_PTHANTOM_MAX_TYPE = 22;							// 新增幻化类型 
static const int NEW_JINGLING_PTHANTOM_MAX_TYPE_2 = 32;							// 新增幻化类型 2

static const int TOTAL_JINGLING_PTHANTOM_MAX_TYPE = JINGLING_PTHANTOM_MAX_TYPE + NEW_JINGLING_PTHANTOM_MAX_TYPE + NEW_JINGLING_PTHANTOM_MAX_TYPE_2;

static const int HALO_MAX_IMAGEID = 10;											// 精灵光环最大个数
static const int JINGLING_HALO_MAX_LEVEL = 60;									// 精灵光环最大阶数

static const int JING_LING_WU_XING_LEVEL_MAX = 50;								// 精灵悟性最大等级
static const int JING_LING_XIAN_ZHEN_LEVEL_MAX = 100;							// 精灵仙阵最大等级
static const int JING_LING_XIAN_ZHEN_HUN_YU_LEVEL_MAX = 50;						// 精灵仙阵魂玉最大等级
static const int JING_LING_SKILL_ID_MAX = 252;									// 精灵技能ID最大值
static const int JING_LING_SKILL_STORAGE_MAX = 50;								// 精灵技能仓库最大数量
static const int JING_LING_SKILL_REFRESH_SKILL_MAX = 11;						// 精灵技刷新 技能数量
static const int JING_LING_SKILL_REFRESH_ITEM_MAX = 4;							// 精灵技刷新 数量

static const int JING_LING_EXPLORE_MODE_COUNT = 3;								// 精灵探险模式数量
static const int JING_LING_EXPLORE_LEVEL_COUNT = 6;								// 精灵探险关卡数量

static const int JINGLING_CHENGZHANG_GRADE_MAX = 200;							// 精灵成长阶级最大数
static const int JINGLING_WUXING_GRADE_MAX = 200;								// 精灵悟性阶级最大数

UNSTD_STATIC_CHECK(0 == JINGLING_EQUIP_MAX_PART % 2);
UNSTD_STATIC_CHECK(4 == JINGLING_MAX_TAKEON_NUM);
UNSTD_STATIC_CHECK(10 == JINGLING_PTHANTOM_MAX_TYPE);
UNSTD_STATIC_CHECK(22 == NEW_JINGLING_PTHANTOM_MAX_TYPE);
UNSTD_STATIC_CHECK(32 == NEW_JINGLING_PTHANTOM_MAX_TYPE_2);

//天赋类型
enum JINGLING_TALENT_TYPE
{
	JL_TALENT_INVALID_TYPE = 0,

	JL_TALENT_GONGJI,
	JL_TALENT_FANGYU,
	JL_TALENT_MAXHP,
	JL_TALENT_MINGZHONG,
	JL_TALENT_SHANGBI,
	JL_TALENT_BAOJI,
	JL_TALENT_JIANREN,
	JL_TALENT_JINGZHUN_PER,
	JL_TALENT_BAOJI_PER,
	JL_TALENT_POFANG_PER,
	JL_TALENT_MIANSHANG_PER,

	JL_TALENT_MAX_TYPE,
};

// 精灵获得途径
enum JINGLING_GETWAY
{
	JL_GETWAY_MIN = 0,

	JL_GETWAY_DEFGIFT = 1,		// 从固定礼包中获得

	JL_GETWAY_MAX,
};

// 魂玉类型
enum XIAN_ZHEN_HUN_YU_TYPE
{
	XIAN_ZHEN_HUN_YU_TYPE_MAXHP = 0,
	XIAN_ZHEN_HUN_YU_TYPE_GONGJI,
	XIAN_ZHEN_HUN_YU_TYPE_FANGYU,
	XIAN_ZHEN_HUN_YU_TYPE_MAX,
};

struct JingLingCardParamItem
{
	JingLingCardParamItem()
	{
		this->Reset();
	}

	void Reset()
	{
		level = 0;
		reserve = 0;
		exp = 0;
	}

	short level;
	short reserve;
	int exp;
};

struct JingLingParamItem
{
	JingLingParamItem()
	{
		this->Reset();
	}

	void Reset()
	{
		item_id = 0;
		is_bind = 0;
		reserve_sh = 0;
		level = 0;
		wuxing_level = 0;
		max_wuxing_level = 0;
		ling_jing = 0;

		memset(talent_list, 0, sizeof(talent_list));
		memset(jing_ling_skill_list, 0, sizeof(jing_ling_skill_list));
	}

	ItemID item_id;
	short is_bind;
	short reserve_sh;
	short level;
	short wuxing_level;
	short max_wuxing_level;
	int ling_jing;

	short talent_list[ItemNamespace::MAX_XIANPIN_NUM];
	JingLingSkillInfo jing_ling_skill_list[JING_LING_SKILL_COUNT_MAX];
};

struct JingLingRefreshItem
{
	JingLingRefreshItem()
	{
		this->Reset();
	}

	void Reset()
	{
		refresh_count = 0;
		is_active = 0;
		memset(skill_list, 0, sizeof(skill_list));
	}

	int refresh_count;
	short is_active;
	short skill_list[JING_LING_SKILL_REFRESH_SKILL_MAX];
};

struct JingLingExploreInfo
{
	JingLingExploreInfo() : capability(0), hp(0), jingling_id(0), name_id(0), reward_times(0), reserved(0) {}

	int capability;
	int hp;
	ItemID jingling_id;
	short name_id;
	short reward_times;
	short reserved;
};

struct JingLingOtherParam
{
	struct OtherGradeInfo
	{
		OtherGradeInfo() { this->Reset(); }

		void Reset()
		{
			chengzhang_grade = 0;
			wuxing_grade = 0;
			chengzhang_bless_val = 0;
			wuxing_bless_val = 0;
			reserve1_ll = 0;
			reserve2_ll = 0;
		}

		short chengzhang_grade;
		short wuxing_grade;
		int chengzhang_bless_val;
		int wuxing_bless_val;
		long long reserve1_ll;
		long long reserve2_ll;
	};

	JingLingOtherParam() { this->Reset(); }

	void Reset()
	{
		for (int i = 0; i < JINGLING_MAX_TAKEON_NUM; ++i)
		{
			other_grade_info_list[i].Reset();
		}
	}

	OtherGradeInfo other_grade_info_list[JINGLING_MAX_TAKEON_NUM];
};

struct JingLingParam
{
	JingLingParam()
	{
		this->Reset();
	}

	void Reset()
	{
		use_jingling_id = 0;
		reserve_sh = 0;

		for (int i = 0; i < JINGLING_MAX_TAKEON_NUM; ++i)
		{
			jingling_list[i].Reset();
		}

		for (int i = 0; i < JINGLING_CARD_MAX_TYPE; ++i)
		{
			card_list[i].Reset();
		}

		memset(jingling_name, 0, sizeof(jingling_name));
		memset(shuxingdan_list, 0, sizeof(shuxingdan_list));

		jingling_grade = 0;
		grade_bless = 0;
		memset(equip_strength_list, 0, sizeof(equip_strength_list));

		active_image_flag = 0;
		used_imageid = 0;
		memset(phantom_level_list, 0, sizeof(phantom_level_list));
		phantom_image_flag_old = 0;
		phantom_imageid = -1;

		memset(soul_level_list, 0, sizeof(soul_level_list));
		memset(phantom_level_list_new, 0, sizeof(phantom_level_list_new));

		halo_active_image_flag = 0;
		halo_level = 0;
		use_halo_img = 0;
		halo_bless_val = 0;

		xianzhen_level = 0;
		xianzhen_exp = 0;
		xianzhen_up_count = 0;
		memset(hunyu_level_list, 0, sizeof(hunyu_level_list));
		memset(skill_storage_list, 0, sizeof(skill_storage_list));

		for (int i = 0; i < JING_LING_SKILL_REFRESH_ITEM_MAX; ++i)
		{
			skill_refresh_item_list[i].Reset();
		}

		history_max_capability = 0;
		explore_maxhp = 0;
		explore_hp = 0;
		explore_mode = 0;
		explore_buy_buff_count = 0;
		memset(explore_info_list, 0, sizeof(explore_info_list));
		history_max_chengzhang = 0;
		history_max_wuxing = 0;

		other_param.Reset();

		special_jingling_active_flag = 0;
		special_jingling_active_timestamp = 0;
		jingling_first_init_level = 0;
		special_jingling_fetch_flag = 0;

		memset(phantom_level_list_new_2, 0, sizeof(phantom_level_list_new_2));
		phantom_image_flag = 0;
	}

	int GetUseJingLingLevel()
	{
		for (int i = 0; i < JINGLING_MAX_TAKEON_NUM; ++i)
		{
			if (jingling_list[i].item_id == use_jingling_id)
			{
				return jingling_list[i].level;
			}
		}

		return 0;
	}

	void GetUseJingLingTalentList(short talent_list[ItemNamespace::MAX_XIANPIN_NUM])
	{
		for (int i = 0; i < JINGLING_MAX_TAKEON_NUM; ++i)
		{
			if (jingling_list[i].item_id == use_jingling_id)
			{
				int len = sizeof(talent_list[0]) * ItemNamespace::MAX_XIANPIN_NUM;
				if (len == sizeof(jingling_list[i].talent_list))
				{
					memcpy(talent_list, jingling_list[i].talent_list, len);
				}
			}
		}
	}

	ItemID use_jingling_id;
	short reserve_sh;

	JingLingParamItem jingling_list[JINGLING_MAX_TAKEON_NUM];

	JingLingCardParamItem card_list[JINGLING_CARD_MAX_TYPE];

	GameName jingling_name;
	int shuxingdan_list[JINGLING_SHUXINGDAN_MAX_TYPE];

	int jingling_grade;
	int	grade_bless;
	short equip_strength_list[JINGLING_EQUIP_MAX_PART];

	int active_image_flag;
	int used_imageid;

	short phantom_level_list[JINGLING_PTHANTOM_MAX_TYPE];				// 幻化等级
	int phantom_image_flag_old;
	short phantom_imageid;												// 幻化形象id
	short reserve;

	short soul_level_list[JINGLING_CARD_MAX_TYPE];						// 灵魄聚灵等级

	short phantom_level_list_new[NEW_JINGLING_PTHANTOM_MAX_TYPE];		// 幻化等级列表补充

	UNSTD_STATIC_CHECK(HALO_MAX_IMAGEID < 32);
	int halo_active_image_flag;											// 光环激活的云形象列表

	short halo_level;													// 光环等级
	short use_halo_img;													// 光环当前使用的形象
	int halo_bless_val;													// 光环祝福值

	int xianzhen_level;
	int xianzhen_exp;
	int xianzhen_up_count;
	int hunyu_level_list[XIAN_ZHEN_HUN_YU_TYPE_MAX];
	JingLingSkillInfo skill_storage_list[JING_LING_SKILL_STORAGE_MAX];		// 精灵技能仓库
	JingLingRefreshItem skill_refresh_item_list[JING_LING_SKILL_REFRESH_ITEM_MAX];

	int history_max_capability;												// 历史最大战力
	int explore_maxhp;
	int explore_hp;
	short explore_mode;
	short explore_buy_buff_count;;
	JingLingExploreInfo explore_info_list[JING_LING_EXPLORE_LEVEL_COUNT];	// 精灵探险信息
	int history_max_chengzhang;												// 历史最大成长
	int history_max_wuxing;													// 历史最大悟性

	JingLingOtherParam other_param;											// 精灵其他信息(因为项目已上线不能改原来的JingLingParamItem结构)

	unsigned int special_jingling_active_flag;								// 特殊精灵激活标记位
	unsigned int special_jingling_active_timestamp;							// 特殊精灵激活限制时间
	int jingling_first_init_level;											// 第一次初始化精灵的等级(用于计算旧号的特殊精灵)
	unsigned int special_jingling_fetch_flag;								// 特殊精灵领取标记位

	short phantom_level_list_new_2[NEW_JINGLING_PTHANTOM_MAX_TYPE_2];		// 幻化等级列表补充 2
	long long phantom_image_flag;

};

typedef char JingLingParamHex[sizeof(JingLingParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(JingLingParamHex) < 3072);

// 精灵家园
static const int JING_LING_HOME_REWARD_ITEM_MAX = 40;
static const int JING_LING_HOME_ROB_RECORD_MAX = 20;

struct JingLingHomeItem
{
	JingLingHomeItem() : item_id(0), reward_times(0), capability(0), reward_beging_time(0), last_get_time(0), reward_lingjing(0), reward_hunli(0) {}

	struct RewardItem
	{
		RewardItem() : item_id(0), item_num(0) {}
		ItemID item_id;
		short item_num;
	};

	ItemID item_id;
	unsigned short reward_times;
	int capability;
	unsigned int reward_beging_time;
	unsigned int last_get_time;
	int reward_lingjing;
	int reward_hunli;
	RewardItem reward_item_list[JING_LING_HOME_REWARD_ITEM_MAX];
};

struct JingLingHomeRobRecord
{
	JingLingHomeRobRecord() : role_id(0), rob_time(0) {}

	int role_id;
	unsigned int rob_time;
};

struct JingLingHomeParam
{
	JingLingHomeParam()
	{
		this->Reset();
	}

	void Reset()
	{
		read_rob_record_time = 0;
		memset(jingling_list, 0, sizeof(jingling_list));
		memset(be_rob_record_list, 0, sizeof(be_rob_record_list));
		memset(today_record_list, 0, sizeof(today_record_list));
	}

	unsigned int read_rob_record_time;
	JingLingHomeItem jingling_list[JINGLING_MAX_TAKEON_NUM];
	JingLingHomeRobRecord be_rob_record_list[JING_LING_HOME_ROB_RECORD_MAX];	// 被抢记录
	int today_record_list[JING_LING_HOME_ROB_RECORD_MAX];						// 抢人记录
};

typedef char JingLingHomeParamHex[sizeof(JingLingHomeParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(JingLingHomeParamHex) < 2048);

#pragma pack(pop)
#endif

