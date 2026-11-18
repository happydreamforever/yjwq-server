#ifndef __QINGYUAN_DEF_HPP__
#define __QINGYUAN_DEF_HPP__

#include "servercommon.h"
#include "servercommon/struct/itemlistparam.h"

const static int QINGYUAN_FB_TEAM_MEMBER_COUNT = 2;				// 情缘队伍人数规定
UNSTD_STATIC_CHECK(QINGYUAN_FB_TEAM_MEMBER_COUNT == 2);

const static int QINGYUAN_SKIP_TO_LAST_WAVE_COUNT = 10;
const static int REWARD_QINGYUAN_VALUE_PER_MONSTER = 30;

const static int QINGYUAN_CARD_MAX_LEVEL = 12;					// 情缘卡牌最大等级
const static int QINGYUAN_CARD_MAX_ID = 19;						// 情缘卡牌最大卡号

const static int QINGYUAN_EQUIP_MAX_STAR = 10;					// 情缘装备最大星星数

const static int QINGYUAN_COUPLE_HALO_MAX_TYPE = 16;			// 夫妻光环类型最大值
const static int QINGYUAN_COUPLE_HALO_MAX_LEVEL = 200;			// 夫妻光环最大等级

const static int QINGYUAN_ADD_BLESS_DAYS_PER = 30;				// 蜜月祝福增加天数

const static int QINGYUAN_HUNLI_MAX_TYPE = 10;					// 婚礼类型个数最大值

const static int QINGYUAN_FB_MAX_REWARD_COUNT = 30;				// 情缘副本奖励最大数量

static const int MAX_ROLE_IN_YANHUI = 250;						// 宴会在场人数

const static int QINGYUAN_MARRY_MAX_LEVEL = 1000;				// 情缘结婚最大等级
const static int QINGYUAN_EQUIPSUIT_MAX_COUNT = 10;				// 情缘装备套装图鉴最大套数
const static int QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT = 8;			// 情缘装备套装图鉴每套最大个数
UNSTD_STATIC_CHECK(8 == QINGYUAN_EQUIPSUIT_SLOT_MAX_COUNT);

const static int MARRY_BY_USE_HAO_HUA_TYPE = 2;					// 豪华结婚类型

const static int QING_YUAN_SHENG_DI_TASK_MAX_COUNT = 6;			// 情缘圣地任务最大数量

const static int HUNYAN_QUESTION_COUNT_PER_PERSON_MAX = 20;		// 婚宴答题每人题目数量最大值

const static int WEDDING_YUYUE_TIME_MAX = 23;					// 婚宴预约时间段最大个数
const static int WEDDING_GUESTS_MAX_NUM = 200;					// 婚宴宾客最大数(协议相关)
const static int WEDDING_MAX_LIVENESS_TYPE = 4;					// 婚礼热度最大类型
const static int WEDDING_MAX_BLESSING_TYPE = 2;					// 婚礼最大祝福类型
const static int WEDDING_BLESSING_MAX_CFG_NUM = 3;				// 婚礼类型最大配置数
const static int WEDDING_BLESSSING_MAX_RECORD_NUM = 10;			// 祝福记录最大数
const static int WEDDING_APPLICANT_MAX_NUM = 100;				// 申请者最大数

enum YanHuiType
{
	YANHUI_TYPE_INVALID = 0,
	YANHUI_TYPE_BIND_DIAMONDS,									// 绑钻宴会
	YANHUI_TYPE_NOBIND_DIAMONDS,								// 钻石宴会
	YANHUI_TYPE_MAX,
};

enum QINGYUAN_EQUIP_TYPE
{
	QINGYUAN_EQUIP_TYPE_1 = 0,
	QINGYUAN_EQUIP_TYPE_2,
	QINGYUAN_EQUIP_TYPE_3,
	QINGYUAN_EQUIP_TYPE_4,

	QINGYUAN_EQUIP_TYPE_MAX,
};

enum YUYUE_HUNYAN_TYPE
{
	YUYUE_HUNYAN_INVALUE = -1,
	YUYUE_HUNYAN_TYPE_1,										// 需要花费类型1(绑元，废弃)
	YUYUE_HUNYAN_TYPE_2,										// 需要花费类型2(元宝)
	YUYUE_HUNYAN_TYPE_3,										// 需要花费类型3(元宝)

	YUYUE_HUNYAN_TYPE_MAX,
};

enum QINGYUAN_MARRY_STATUS
{
	QINGYUAN_MARRY_STATUS_INVAILD = 0,							// 无效状态（结婚前）
	QINGYUAN_MARRY_STATUS_WEDDING_YUYUE,						// 预约状态（结婚后）
	QINGYUAN_MARRY_STATUS_INVITE_GUESTS,						// 准备状态（邀请宾客）
	QINGYUAN_MARRY_STATUS_WEDDING,								// 进行状态（活动开启时）

	QINGYUAN_MARRY_STATUS_MAX,
};

inline bool IsValidYuyueYanhuiType(int yanhui_type)
{
	return yanhui_type > YUYUE_HUNYAN_INVALUE && yanhui_type < YUYUE_HUNYAN_TYPE_MAX;
}

#pragma pack(push, 4)

struct QingyuanGlobalParam
{
	QingyuanGlobalParam() { this->Reset(); }

	void Reset()
	{
		lover_id = -1;
		marry_level = 0;
		marry_level_exp = 0;
		memset(qingyuan_suit_flag, 0, sizeof(qingyuan_suit_flag));
		is_all_task_complete = 0;

		for (int i = 0; i < QINGYUAN_EQUIP_TYPE_MAX; i++)
		{
			qingyuan_equip_list[i].Reset();
		}

		equiped_couple_halo_type = -1;
		memset(couple_halo_level_list, 0, sizeof(couple_halo_level_list));
		memset(couple_halo_exp_list, 0, sizeof(couple_halo_exp_list));

		hunyan_answer_question_rank_reward_times = 0;

		time_limit_gift_buy_notice_seq = 0;
		time_limit_gift_buy_openserver_day = 0;
	}

	int lover_id;
	int marry_level;																// 结婚等级
	int marry_level_exp;															// 结婚等级经验
	unsigned char qingyuan_suit_flag[QINGYUAN_EQUIPSUIT_MAX_COUNT];					// 结婚装备套装激活标记为
	short is_all_task_complete;
	ItemDataWrapper qingyuan_equip_list[QINGYUAN_EQUIP_TYPE_MAX];

	int equiped_couple_halo_type;															// 已装备的夫妻光环
	UNSTD_STATIC_CHECK(QINGYUAN_COUPLE_HALO_MAX_TYPE == 16);
	short couple_halo_level_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];							// 夫妻光环等级列表
	short couple_halo_exp_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];								// 夫妻光环经验列表

	int hunyan_answer_question_rank_reward_times;											// 婚宴答题领奖次数

	short time_limit_gift_buy_notice_seq;													// 情缘限时礼包提醒标记
	short time_limit_gift_buy_openserver_day;												// 情缘限时礼包购买天数
};
typedef char QingyuanGlobalParamHex[sizeof(QingyuanGlobalParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(QingyuanGlobalParamHex) < 2048);

struct QingYuanShengDiTask
{
	QingYuanShengDiTask() : task_id(0), is_fetched_reward(0), reserve(0), param(0) {}

	unsigned short task_id;
	char is_fetched_reward;
	char reserve;
	int param;
};

struct HunyanQuestionInfo
{
	HunyanQuestionInfo() : question_id(0), npc_pos_seq(0), answer_status(0) {}

	short question_id;			// 题目id
	char npc_pos_seq;			// npc_pos seq
	char answer_status;			// 答题状态 1已答题 0未答题
};

struct HunYanUserInfo
{
	HunYanUserInfo() : question_count(0), cur_question_idx(0), question_score(0), next_answer_timestamp(0) {}

	short question_count;		// 题目总数量
	short cur_question_idx;		// 当前答题下标
	int question_score;			// 答题积分
	unsigned int next_answer_timestamp;		// 下次可以答题的时间戳
	HunyanQuestionInfo question_list[HUNYAN_QUESTION_COUNT_PER_PERSON_MAX];		//题目列表
};

struct HunyanQuestionRankUserInfo
{
	HunyanQuestionRankUserInfo() : role_id(0), score(0), timestamp(0)
	{
		memset(name, 0, sizeof(name));
	}

	int role_id;			// 玩家id
	GameName name;			// 玩家名字
	int score;				// 玩家积分
	unsigned int timestamp;	// 玩家上榜时间戳
};

struct WeddingBlessingRecord
{
	WeddingBlessingRecord() : bless_type(0), param(0), timestamp(0)
	{
		memset(role_name, 0, sizeof(role_name));
		memset(to_role_name, 0, sizeof(to_role_name));
	}

	GameName role_name;
	GameName to_role_name;
	int bless_type;									// 祝福类型 0-2
	int param;										// bless_type为2时，param为主动物品配置param1
	unsigned int timestamp;							// 当前时间戳
};

struct WeddingBlessingRecordInfo
{
	WeddingBlessingRecordInfo() : record_count(0), record_cur_index(0) {}

	int record_count;
	int record_cur_index;
	WeddingBlessingRecord bless_record_list[WEDDING_BLESSSING_MAX_RECORD_NUM];
};

struct WeddingApplicantInfo
{
	WeddingApplicantInfo() { this->Reset(); }

	void Reset()
	{
		user_id = 0;
		memset(user_name, 0, sizeof(GameName));
	}

	int user_id;
	GameName user_name;
};

struct QingyuanParam
{
	QingyuanParam() { this->Reset(); }

	void Reset()
	{
		join_fb_times = 0;
		is_skip_fb_waves = 0;
		is_hunyan_fb_already_open = 0;
		can_open_hunyan = 0;
		qingyuan_value = 0;
		is_fetch_bless_reward = 0;
		uplevel_day_times = 0;
		marry_req_uid = 0;
		bless_days = 0;
		is_first_diamond_yanhui = 0;
		today_hunyan_open_times = 0;
		is_hunyan_fb_open = 0;
		yanhui_fb_type = 0;
		yanhui_fb_key = 0;
		marry_count = 0;

		today_yanhui_get_diamonds = 0;
		today_yanhui_get_hunjie_stuffs = 0;
		today_yanhui_get_other_stuffs = 0;
		today_yanhui_get_exps = 0;
		today_hunyan_gather_day_max_stuff_num = 0;
		today_hunyan_join_times = 0;
		today_saxianhua_times = 0;

		exp = 0;
		today_tuodan_times = 0;

		memset(card_level_list, 0, sizeof(card_level_list));

		equiped_couple_halo_type = -1;
		memset(couple_halo_level_list, 0, sizeof(couple_halo_level_list));
		memset(couple_halo_exp_list, 0, sizeof(couple_halo_exp_list));

		is_fetched_task_other_reward = 0;
		task_info_count = 0;
		memset(task_info_list, 0, sizeof(task_info_list));

		memset(reserve_char_list, 0, sizeof(reserve_char_list));

		today_hunyan_be_zhufu_max_stuff_num = 0;
		today_hunyan_zhufu_max_stuff_num = 0;

		has_marry_huili_type_flag = 0;
		cur_time_limit_gift_buy_seq = 0;

		hunyan_type = -1;
		is_today_marry_req_succ = 0;
		is_have_hunyan_times = 0;
		cur_marry_stauts = 0;
		wedding_yuyue_seq = -1;
		marry_type = 0;
		reserve_sh = 0;
		wedding_index = 0;
	}

	char join_fb_times;
	char is_skip_fb_waves;
	char is_hunyan_fb_already_open;				// 如果婚宴已经举办=1 否则为0
	char can_open_hunyan;
	int qingyuan_value;
	char is_fetch_bless_reward;
	char is_first_diamond_yanhui;				// 是否是第一次钻石宴会（婚宴）
	char today_hunyan_open_times;				// 当天举行的婚宴次数
	char is_hunyan_fb_open;						// 开启的是否为婚宴
	int yanhui_fb_type;							// 开启的宴会类型
	int yanhui_fb_key;							// 宴会副本key
	int marry_count;							// 结婚次数

	int marry_req_uid;
	int bless_days;

	int today_yanhui_get_diamonds;
	int today_yanhui_get_hunjie_stuffs;
	int today_yanhui_get_other_stuffs;
	int today_yanhui_get_exps;
	int today_hunyan_gather_day_max_stuff_num;
	int today_hunyan_join_times;
	int today_saxianhua_times;

	int uplevel_day_times;
	int exp;
	int today_tuodan_times;																	// 我要脱单当天的发布次数

	UNSTD_STATIC_CHECK(19 == QINGYUAN_CARD_MAX_ID);
	char card_level_list[QINGYUAN_CARD_MAX_ID + 1];											// 情缘卡牌等级列表

	int equiped_couple_halo_type;															// 已装备的夫妻光环
	UNSTD_STATIC_CHECK(QINGYUAN_COUPLE_HALO_MAX_TYPE == 16);
	short couple_halo_level_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];							// 夫妻光环等级列表
	short couple_halo_exp_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];								// 夫妻光环经验列表

	short is_fetched_task_other_reward;
	short task_info_count;
	QingYuanShengDiTask task_info_list[QING_YUAN_SHENG_DI_TASK_MAX_COUNT];					// 情缘圣地任务

	char reserve_char_list[1610];
	int today_hunyan_be_zhufu_max_stuff_num;
	int today_hunyan_zhufu_max_stuff_num;

	short has_marry_huili_type_flag;														// 已经结果的婚礼类型标记										
	short cur_time_limit_gift_buy_seq;														// 限时礼包购买阶段

	//-------------------------------------------------------------------------------------------
	char hunyan_type;																		// 婚宴类型
	char is_today_marry_req_succ;															// 今日求婚是否成功
	char is_have_hunyan_times;																// 是否有婚宴次数
	char cur_marry_stauts;																	// 当前结婚进度
	char wedding_yuyue_seq;																	// 预约婚礼下标
	char marry_type;																		// 结婚类型(婚宴特效用)
	short reserve_sh;																		// 保留
	int wedding_index;																		// 全服第几对情侣
};

typedef char QingyuanParamHex[sizeof(QingyuanParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(QingyuanParamHex) < 4096);  

#pragma pack(pop)

#endif  // __QINGYUAN_DEF_HPP__

