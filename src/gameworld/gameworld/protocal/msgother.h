#ifndef MSGPRESENT_H
#define MSGPRESENT_H

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/chatserverdef.h"
#include "servercommon/maildef.hpp"
#include "servercommon/lovecontractdef.hpp"
#include "servercommon/marrydef.hpp"
#include "servercommon/struct/discountbuyparam.hpp"
#include "other/turntable/turntableconfig.h"
#include "servercommon/roleshopdef.hpp"
#include "other/rollmoney/rollmoney.h"
#include "servercommon/struct/rolegoalparam.hpp"
#include "global/redpaper/redpapermanager.h"
#include "global/marriageseeking/marriageseekingmanager.h"
#include "servercommon/struct/shizhuangparam.hpp"
#include "servercommon/qingyuandef.hpp"
#include "servercommon/struct/cardparam.hpp"
#include "servercommon/struct/zhibaoparam.hpp"
#include "global/worldboss/worldbossmanager.hpp"
#include "servercommon/struct/zerogiftparam.hpp"
#include "gameworld/other/wabao/wabaoconfig.hpp"
#include "servercommon/huguozhilidef.hpp"
#include "global/luckylog/luckylogmanager.hpp"
#include "config/touzijihuaconfig.hpp"
#include "servercommon/struct/bosshandbookparam.hpp"
#include "servercommon/droploglistdef.hpp"
#include "servercommon/struct/redequipcollectdef.hpp"
#include "servercommon/struct/orangeequipcollectdef.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	class CSSpeaker		// 2750
	{
	public:
		CSSpeaker();
		MessageHeader		header;

		enum SPEAKER_TYPE 
		{
			SPEAKER_TYPE_LOCAL,
			SPEAKER_TYPE_CROSS,

			SSPEAKER_TYPE_MAX,
		};

		void ResetSpeakMsg()
		{
			memset(speaker_msg, 0, sizeof(speaker_msg));
		}

		char				content_type;
		char				speaker_type;
		short				reserve_sh;
		int					is_auto_buy;
		unsigned int		speaker_msg_length;
		char				speaker_msg[MAX_SPEAKER_MSG_LENGTH];
	};

	class CSEvaluateRole
	{
	public:
		CSEvaluateRole();
		MessageHeader		header;

		int					uid;
		int					reserve_int;
	};


	class SCFunctionSuccNotice
	{
	public:
		SCFunctionSuccNotice();
		MessageHeader		header;

		enum FUNCTION_SUCC_TYPE
		{
			FST_EQUIP_STRENGTHEN = 0,
			FST_EQUIP_UPQUALITY,
			FST_EQUIP_UPLEVEL,
			FST_EQUIP_DECOMPOSE,
			FST_EQUIP_FLUSH,
			FST_GEMSTONE_COMPOSE,
			FST_EQUIP_STRENGTHEN_FAIL,
			FST_EQUIP_REFINE,

			FST_PET_LIFT_WUXING_CTRI = 20,
			FST_PET_LIFT_LINGXING,

			FST_MOUNT_STRENGTHEN = 40,
			FST_MOUNT_STRENGTHEN_FAIL,
		};
		short				succ_type;
		short				flag;
	};

	class SCFunctionFailNotice
	{
	public:
		SCFunctionFailNotice();
		MessageHeader		header;

		enum FUNCTION_SUCC_TYPE
		{
			FST_EQUIP_STRENGTHEN = 0,

			FST_MOUNT_STRENGTHEN = 40,
		};

		short				fail_type;
		short				flag;
	};


	class SCRoleSundryInfo
	{
	public:
		SCRoleSundryInfo();
		MessageHeader		header;

		int					has_favorited;
		int					can_fetch_weekend_reward;
	};

	class CSClientSpecialOperate
	{
	public:
		CSClientSpecialOperate();
		MessageHeader		header;

		enum
		{
			CLIENT_OPERATE_TYPE_INVALID = 0,
			CLIENT_OPERATE_TYPE_GUILD_GUIDE,		// 军团引导
			CLIENT_OPERATE_TYPE_MAX
		};

		int					client_operate_type;
	};

	class SCOperateSucc
	{
	public:
		SCOperateSucc();
		MessageHeader		header;

		enum SUCC_REASON
		{
			SUCC_REASON_EQUIP_STRENGTH = 1,										// 装备强化
		};

		short				reason;												// 原因
		short				param;												// 参数预留
	};

	class CSRoleTaskTransmit
	{
	public:
		CSRoleTaskTransmit();
		MessageHeader		header;

		int pos_x;
		int pos_y;
	};

	class CSTaskOpenPanel
	{
	public:
		CSTaskOpenPanel();
		MessageHeader		header;

		enum OPEN_TYPE
		{
			OPEN_TYPE_PET_SKILL_PANEL = 0,										// 宠物技能面板
			OPEN_TYPE_CAPABILITY_PANEL = 1,										// 战斗力面板
		};

		int open_type;
	};

	/////////////////////////////////// 投资计划 ///////////////////////////////////////
	class SCTouZiJiHuaInfo				// 2720 投资计划信息
	{
	public:
		SCTouZiJiHuaInfo();
		MessageHeader		header;

		char active_plan_0;				// 等级投资1激活标志
		char active_plan_1;				// 等级投资2激活标志
		char active_plan_2;				// 等级投资3激活标志
		char new_plan_first_reward_flag;	// 月卡投资立返标志

		short plan_0_reward_flag;		// 等级投资1奖励标志
		short plan_1_reward_flag;		// 等级投资2奖励标志
 		short plan_2_reward_flag;		// 等级投资3奖励标志
		char active_highest_plan;		// 当前激活最高等级投资计划
 		char reserve_sh;

		unsigned int buy_time;			// 月卡投资购买时间
		int reward_flag;
		int vip_reward_flag;
		int reward_gold_bind_flag;		// 月卡投资奖励标志

		int list_len;
		char foundation_next_reward_index[TouzijihuaConfig::MAX_FOUNDATION_TYPE];	//成长基金奖励领取次数,0代表没购买

		UNSTD_STATIC_CHECK(TouzijihuaConfig::MAX_FOUNDATION_TYPE % 4 == 0)
	};

	class CSFetchTouZiJiHuaReward		// 2780 领取投资计划奖励请求
	{
	public:
		CSFetchTouZiJiHuaReward();
		MessageHeader		header;

		short plan_type;
		short seq;
	};

	class CSTouzijihuaActive			// 2786 激活投资计划请求
	{
	public:
		CSTouzijihuaActive();
		MessageHeader		header;

		short plan_type;
		short reserve_sh;
	};

	enum NEW_TOUZIJIHUA_OPERATE_TYPE
	{
		NEW_TOUZIJIHUA_OPERATE_BUY = 0,		// 购买月卡投资
		NEW_TOUZIJIHUA_OPERATE_FETCH,		// 获取月卡奖励
		NEW_TOUZIJIHUA_OPERATE_FIRST,		// 获取月卡立返
		NEW_TOUZIJIHUA_OPERATE_VIP_FETCH,
		NEW_TOUZIJIHUA_OPERATE_FOUNDATION_FETCH,	//领取成长基金
	};

	class CSNewTouzijihuaOperate		// 2787 新投资计划操作请求
	{
	public:
		CSNewTouzijihuaOperate();
		MessageHeader		header;

		short operate_type;
		short param;
	};

	//////////////////////////////////////////////////////////////////////////
	class CSYaojiangReq			// 2807
	{
	public:
		CSYaojiangReq();
		MessageHeader		header;

		int yaojiang_type;
	};

	class SCYaojiangInfo		// 2745
	{
	public:
		SCYaojiangInfo();
		MessageHeader		header;

		int rand_index;
		ItemID item_id;
		short num;
	};

	//////////////////////////////////////////////////////////////////////////
	class CSMarryXunyouOpera
	{
	public:
		CSMarryXunyouOpera();
		MessageHeader		header;

		int					opera_type;
	};

	class CSMarryHunyanBless
	{
	public:
		CSMarryHunyanBless();
		MessageHeader		header;

		void ResetMailContentTxt()
		{
			memset(contenttxt, 0, sizeof(contenttxt));
		}

		int					merry_uid;
		int					zhufu_type;

		int					contenttxt_len;
		MailContentTxt		contenttxt;
	};

	class CSMarryHunyanGetBlessNews
	{
	public:
		CSMarryHunyanGetBlessNews();
		MessageHeader		header;
	};

	// 2782
	class CSMarryHunyanOpera
	{
	public:
		CSMarryHunyanOpera();
		MessageHeader		header;

		int					opera_type;
		int					invited_uid;
		int					opera_param;
		int					opera_param1;
		int					opera_param2;
		// 如果opera_param是length，opera_param2后面紧跟消息内容
	};

	class SCSpecialParamChange
	{
	public:
		SCSpecialParamChange();
		MessageHeader		header;

		ObjID obj_id;
		short reserve_sh;
		int param;
	};

	class CSJoinHunyan
	{
	public:
		CSJoinHunyan();
		MessageHeader		header;

		int fb_key;
	};

	class CSMarryHunyanInvite
	{
	public:
		CSMarryHunyanInvite();
		MessageHeader		header;

		int be_invited_uid;
		short rune_index;
		short is_free_invite;
	};

	class CSResetLoverName
	{
	public:
		CSResetLoverName();
		MessageHeader		header;

		GameName			new_lover_name;
	};

	class SCMarryXunyouFirework
	{
	public:
		SCMarryXunyouFirework();
		MessageHeader		header;

		ObjID				obj_id;
		short				reserved;
	};

	static const int MAX_MARRY_HUNYAN_BLESS_NEWS = 30;

	class SCMarryHunyanBlessNews
	{
	public:
		SCMarryHunyanBlessNews();
		MessageHeader	header;

		int count;
		MarryHunyanBlessNewsItem news_list[MAX_MARRY_HUNYAN_BLESS_NEWS];
	};

	class SCMarryHunyanOpera
	{
	public:
		SCMarryHunyanOpera();
		MessageHeader		header;

		ObjID				obj_id;
		short				opera_type;
		short				opera_param;
		short				reserve;
	};

	class SCMarryReqRoute
	{
	public:
		SCMarryReqRoute();
		MessageHeader		header;

		int					hunli_type;
		int					req_uid;
		GameName			req_name;
	};

	class SCDivorceReqRoute
	{
	public:
		SCDivorceReqRoute();
		MessageHeader		header;

		int					req_uid;
		GameName			req_name;
	};

	class SCMarrySpecialEffect
	{
	public:
		SCMarrySpecialEffect();
		MessageHeader		header;

		int					marry_type;
	};

	class CSMarryReq
	{
	public:
		CSMarryReq();
		MessageHeader		header;

		int				hunli_type;
		int				target_uid;
	};

	class SCMarryInformation
	{
	public:
		SCMarryInformation();
		MessageHeader		header;

		int				lover_uid;
		UserName		lover_name;
	};

	class CSMarryRet
	{
	public:
		CSMarryRet();
		MessageHeader		header;

		int					marry_type;
		int					req_uid;
		int					is_accept;
	};

	class SCIsAcceptMarry				// 6616 是否同意求婚
	{
	public:
		SCIsAcceptMarry();
		MessageHeader		header;

		int is_accept;		// 同意：不同意  1：0
	};

	class CSDivorceRet
	{
	public:
		CSDivorceRet();
		MessageHeader		header;

		int					req_uid;
		int					is_accept;
	};

	enum HUNYAN_NOTIFY_REASON
	{
		HUNYAN_NOTIFY_REASON_STATE_CHANGE = 0,			// 状态改变
		HUNYAN_NOTIFY_REASON_ENTER_HUNYAN,				// 进入婚宴
		HUNYAN_NOTIFY_REASON_LOGIN,						// 上线
		HUNYAN_NOTIFY_REASON_INVITE_FRIEND,				// 邀请好友
		HUNYAN_NOTIFY_REASON_INVITE_GUILD,				// 邀请仙盟好友
		HUNYAN_NOTIFY_REASON_GATHER,					// 采集
		HUNYAN_NOTIFY_REASON_PAOHUAQIU,					// 抛花球
		HUNYAN_NOTIFY_REASON_LEVEL_OR_ENTER,			// 婚宴人数变动
		HUNYAN_NOTIFY_REASON_LEAVE,						// 离开婚宴
		HUNYAN_NOTYFY_REASON_GUESTBLESS,				// 宾客祝福
	};

	struct HunyanMarryUserInfo
	{
		HunyanMarryUserInfo()
			: marry_uid(0), sex(0), prof(0), camp(0), hongbao_count(0), avator_timestamp(0)
		{
			memset(marry_name, 0, sizeof(marry_name));
		}

		int marry_uid;
		GameName marry_name;
		char sex;
		char prof;
		char camp;
		char hongbao_count;
		long long avator_timestamp;
	};

	const int HUNYAN_MARRY_USER_COUNT = 2;

	class SCHunyanInfo
	{
	public:
		SCHunyanInfo();
		MessageHeader		header;

		int notify_reason;  

		int hunyan_state;												// 婚宴状态
		unsigned int next_state_timestmp;
		int fb_key;														// 场景key
		int yanhui_type;												// 绑定跟非绑
		int remainder_eat_food_num;										// 还可以采集多少食物
		int roleuid_count;												// 
		int is_first_diamonds;											// 是否第一次钻石宴会
		int is_self_hunyan;												// 是否是自己开的婚宴
		unsigned int paohuoqiu_timestmp;                                // 最后一次开始抛花球的时间
		int total_gather_times;											// 采集酒席次数
		short paohuaqiu_times;											// 抛花球免费次数(客户端是抛喜糖)
		short guest_bless_free_times;									// 宾客祝福免费次数

		HunyanMarryUserInfo marryuser_list[HUNYAN_MARRY_USER_COUNT];	// 两夫妻
		int roleuid_list[MAX_ROLE_IN_YANHUI];							// 宾客的list
	};

	class SCHunyanGuestInfo
	{
	public:
		SCHunyanGuestInfo();
		MessageHeader		header;

		static const int MAX_GATHR_FOOD_COUNT = 20;

		short yanhua_count;
		short zhufu_count;
		short saxianhua_count;
		short hunyan_food_id_count;
		ObjID hunyan_food_id_list[MAX_GATHR_FOOD_COUNT];
	};
	
	// 通知全服结婚
	class SCMarryNotic
	{
	public:
		SCMarryNotic();
		MessageHeader		header;
		int uid1;
		GameName name1;
		long long avator_timestamp1;
		int prof1;

		int uid2;
		GameName name2;
		long long avator_timestamp2;
		int prof2;

		int server_marry_times;
	};

	enum MARRY_ZHUHE_TYPE
	{
		MARRY_ZHUHE_TYPE0 = 0,			// 祝福
		MARRY_ZHUHE_TYPE1,				// 送花
	};

	// 祝贺新人
	class CSMarryZhuheSend
	{
	public:
		CSMarryZhuheSend();
		MessageHeader		header;

		int uid;
		int type;
	};

	// 新人收到祝贺
	class SCMarryZhuheShou
	{
	public:
		SCMarryZhuheShou();
		MessageHeader		header;
		
		int uid;
		GameName name;
		int type;
	};

	// 结婚信息
	class SCMarryInfo		// 6061
	{
	public:
		SCMarryInfo();
		MessageHeader		header;

		int today_putong_hunyan_times;
		int today_total_open_hunyan_times;
		int can_open_hunyan;
		int has_marry_hunli_type_flag;				// 已结婚礼类型标记
	};

	// 结婚信息
	class SCMarryPaoHuaQiuTs
	{
	public:
		SCMarryPaoHuaQiuTs();
		MessageHeader		header;

		int next_paohuaqiu_ts;
	};

	enum QYSD_OPERA_TYPE
	{
		QYSD_OPERA_TYPE_FETCH_TASK_REWARD = 0,			// 领取任务奖励
		QYSD_OPERA_TYPE_FETCH_OTHER_REWARD,				// 领取额外奖励
	};
	// 情缘圣地操作请求 6020
	class CSQingYuanShengDiOperaReq
	{
	public:
		CSQingYuanShengDiOperaReq();
		MessageHeader		header;

		int opera_type;
		int param;
	};

	// 情缘圣地任务信息 6021
	class SCQingYuanShengDiTaskInfo
	{
	public:
		SCQingYuanShengDiTaskInfo();
		MessageHeader		header;

		char is_fetched_task_other_reward;
		char lover_is_all_task_complete;
		short task_count;
		QingYuanShengDiTask task_info_list[QING_YUAN_SHENG_DI_TASK_MAX_COUNT];
	};

	// 情缘圣地boss信息 6022
	static const int QING_YUAN_SHENG_DI_BOSS_COUNT_MAX = 20;
	class SCQingYuanShengDiBossInfo
	{
	public:
		SCQingYuanShengDiBossInfo();
		MessageHeader		header;

		struct BossInfo
		{
			int boss_id;
			unsigned short pos_x;
			unsigned short pos_y;
			unsigned int next_refresh_time;
		};

		int boss_count;
		BossInfo boss_list[QING_YUAN_SHENG_DI_BOSS_COUNT_MAX];
	};

	//-------------------------------------------------------------------------------------------
	enum MARRY_REQ_TYPE
	{
		MARRY_CHOSE_SHICI_REQ = 0,		//选誓词
		MARRY_PRESS_FINGER_REQ,         //摁手指
	};

	class CSMarryOperate			// 结婚操作    9010
	{
	public:
		CSMarryOperate();
		MessageHeader header;

		int ope_type;
		int param1;
	};

	enum MARRY_RET_TYPE
	{
		MARRY_AGGRE = 0,			// 点击我愿意
		MARRY_CHOSE_SHICI,			// 选誓词
		MARRY_PRESS_FINGER,         // 摁手指
		MARRY_CANCEL,				// 取消结婚
	};

	class SCMarryRetInfo			// 结婚操作回馈  9011
	{
	public:
		SCMarryRetInfo();
		MessageHeader header;

		int ret_type;				// 返回类型（MARRY_RET_TYPE）
		int ret_val;				// 返回值 0：对象的role_id，1：誓词类型 2：双方是否摁手指（1代表自己已按，2代表双方已按）
	};


	struct SCHunyanQuestionUserInfo		//  婚宴答题个人信息 9030
	{
		SCHunyanQuestionUserInfo();
		MessageHeader header;

		HunYanUserInfo user_info;
	};

	struct SCHunyanQuestionRankInfo		// 	婚宴答题排行信息 9031
	{
		SCHunyanQuestionRankInfo();
		MessageHeader header;

		static const int MAX_RANK_COUNT = 100;

		int rank_count;
		HunyanQuestionRankUserInfo rank_list[MAX_RANK_COUNT];
	};

	struct SCHunyanAnswerResult		// 	婚宴答题结果 9032
	{
		SCHunyanAnswerResult();
		MessageHeader header;

		short npc_seq;				// 答题npc seq
		short is_right;				// 答案对错 ： 1正确 0错误
	};

	class SCHunyanGuestBless       	//  婚宴，宾客祝福 2701
	{
	public:
		SCHunyanGuestBless();
		MessageHeader header;

		int uid;
		GameName name;
		int length;
		char chat_msg[MAX_CHAT_LENGTH];
	};


	////////////////////////// 情缘新加协议 //////////////////////////
	enum QINGYUAN_OPERA_TYPE
	{
		QINGYUAN_OPERA_TYPE_WEDDING_YUYUE = 0,		// 婚礼预约 param1 预约下标 param2 预约婚宴类型
		QINGYUAN_OPERA_TYPE_WEDDING_INVITE_GUEST,	// 邀请宾客 param1 宾客uid
		QINGYUAN_OPERA_TYPE_WEDDING_REMOVE_GUEST,	// 移除宾客 param1 宾客uid
		QINGYUAN_OPERA_TYPE_WEDDING_BUY_GUEST_NUM,	// 购买宾客数量
		QINGYUAN_OPERA_TYPE_WEDDING_GET_YUYUE_INFO,	// 获取预约信息
		QINGYUAN_OPERA_TYPE_WEDDING_GET_ROLE_INFO,	// 获取玩家信息
		QINGYUAN_OPERA_TYPE_WEDDING_YUYUE_FLAG,		// 获取婚礼预约标记
		QINGYUAN_OPERA_TYPE_WEDDING_YUYUE_RESULT,	// 是否同意婚礼预约时间 param1 seq param2 是否同意
		QINGYUAN_OPERA_TYPE_LOVER_INFO_REQ,			// 请求伴侣信息
		QINGYUAN_OPERA_TYPE_LOVER_TITLE_INFO,		// 仙侣称号信息
		QINGYUAN_OPERA_TYPE_FETCH_LOVER_TITLE,		// 领取仙侣称号 param1 index
		QINGYUAN_OPERA_TYPE_BUY_AND_PUTON_EQUIP,	// 购买且穿戴装备 param1 index
		QINGYAN_OPREA_TYPE_BUY_TIME_LIMIT_GIFT,		// 购买限时礼包

		QINGYUAN_OPERA_TYPE_MAX,
	};

	class CSQingYuanOperaReq									// 情缘操作请求 9013
	{
	public:
		CSQingYuanOperaReq();
		MessageHeader header;

		int opera_type;
		int param1;
		int param2;
	};

	enum QINGYUAN_INFO_TYPE
	{
		QINGYUAN_INFO_TYPE_WEDDING_YUYUE = 0,		// 婚礼预约
		QINGYUAN_INFO_TYPE_WEDDING_STANDBY,			// 婚礼准备
		QINGYUAN_INFO_TYPE_GET_BLESSING,			// 收到祝福 param_ch1 祝福类型 param2 参数
		QINGYUAN_INFO_TYPE_BAITANG_RET,				// 拜堂请求
		QINGYUAN_INFO_TYPE_BAITANG_EFFECT,			// 拜堂特效 param_ch1 是否已经拜堂
		QINGYUAN_INFO_TYPE_LIVENESS_ADD,			// 婚礼热度增加 param2 当前热度
		QINGYUAN_INFO_TYPE_HAVE_APPLICANT,			// 婚礼申请者 param2 申请者uid 
		QINGYUAN_INFO_TYPE_APPLY_RESULT,			// 申请结果 param2 1:同意 0:拒绝
		QINGYUAN_INFO_TYPE_ROLE_INFO,				// 玩家信息 param_ch1 婚姻类型 param_ch2 是否有婚礼次数 param_ch3 当前婚礼状态 param_ch4 婚礼预约seq
		QINGYUAN_INFO_TYPE_WEDDING_YUYUE_FLAG,		// 婚礼预约标记
		QINGYUAN_INFO_TYPE_YUYUE_RET,				// 婚礼预约请求 param_ch1 seq
		QINGYUAN_INFO_TYPE_YUYUE_POPUP,				// 婚礼预约弹窗
		QINGYUAN_OPERA_TYPE_BUY_QINGYUAN_FB_RET,	// 收到购买次数请求
		QINGYUAN_INFO_TYPE_YUYUE_SUCC,				// 婚礼预约成功
		QINGYUAN_INFO_TYPE_LOVER_INFO,				// 伴侣信息 param2 伴侣uid param_ch1 伴侣阵营 role_name 伴侣名字
		QINGYUAN_INFO_TYPE_LOVER_TITLE_INFO,		// 仙侣称号信息 param_ch1 预约的婚礼类型 param2 领取flag
		QINGYUAN_INFO_TYPE_REQ_LOVER_BUY_LOVE_BOX,	// 请求仙侣购买宝匣
		QINGYUAN_INFO_TYPE_WEDDING_BEGIN_NOTICE,	// 婚宴开启通知
	};

	class SCQingYuanAllInfo											// 情缘信息 9014
	{
	public:
		SCQingYuanAllInfo();
		MessageHeader header;

		int info_type;
		char param_ch1;
		char param_ch2;
		char param_ch3;
		char param_ch4;
		int param2;
		GameName role_name;
	};

	struct WeddingGuestInfo											// 婚宴宾客信息 
	{
		WeddingGuestInfo() : user_id(0)
		{
			memset(name, 0, sizeof(GameName));
		}

		int user_id;
		GameName name;
	};

	class SCQingYuanWeddingAllInfo									// 情缘婚礼信息  9015
	{
	public:
		SCQingYuanWeddingAllInfo();
		MessageHeader header;

		int role_id;
		int lover_role_id;
		char wedding_type;
		char has_invite_guests_num;
		char can_invite_guest_num;
		char wedding_yuyue_seq;
		int count;
		WeddingGuestInfo guests_list[WEDDING_GUESTS_MAX_NUM];
	};

	class SCWeddingBlessingRecordInfo								// 祝福历史记录  9016
	{
	public:
		SCWeddingBlessingRecordInfo();
		MessageHeader header;

		int count;
		WeddingBlessingRecord record_info_list[WEDDING_BLESSSING_MAX_RECORD_NUM];
	};

	class SCWeddingApplicantInfo									// 申请者信息 9017
	{
	public:
		SCWeddingApplicantInfo();
		MessageHeader header;

		int count;
		WeddingApplicantInfo applicant_list[WEDDING_GUESTS_MAX_NUM];
	};

	class SCHunYanCurWeddingAllInfo									// 当前婚礼信息 9018
	{
	public:
		SCHunYanCurWeddingAllInfo();
		MessageHeader header;

		HunyanMarryUserInfo marryuser_list[HUNYAN_MARRY_USER_COUNT];	// 两夫妻
		char cur_wedding_seq;
		char reserve_ch;
		short reserve_sh;
		int wedding_index;
		int count;
		int guests_uid[WEDDING_GUESTS_MAX_NUM];
	};

	class SCWeddingRoleInfo									// 婚礼玩家个人信息 9019
	{
	public:
		SCWeddingRoleInfo();
		MessageHeader header;

		short wedding_liveness;								// 热度
		char is_baitang;									// 是否拜堂
		char is_in_red_bag_fulsh_time;						// 是否在红包刷新时间
		short banquet_has_gather_num;						// 已经采集酒席的数量
		short cur_turn_has_gather_red_bag;					// 不同热度采集红包个数
		long long total_exp;								// 婚宴中挂机获得的经验
	};

	//////////////////////////////////////////////////////////////////////////
	class CSDatingInviteReq
	{
	public:
		CSDatingInviteReq();
		MessageHeader		header;

		int					target_uid;
		int					is_specific_invite;
	};

	class CSDatingInviteAck
	{
	public:
		CSDatingInviteAck();
		MessageHeader	header;

		int				req_uid;
		int				is_agree;
	};

	class SCQingyuanTimeLimitInfo				// 6023	限时礼包信息
	{
	public:
		SCQingyuanTimeLimitInfo();
		MessageHeader header;

		int cur_purchased_seq;						// 当前已购买seq
	};

	class SCQingyuanTimeLimitGiftRemindInfo		// 6024 限时礼包购买通知
	{
	public:
		SCQingyuanTimeLimitGiftRemindInfo();
		MessageHeader header;

		int openserver_day;						// 开服x天
		short buy_seq;							// 购买seq
		short is_open_panel;					// 是否打开面板
	};

	class CSQingYuanBuyWeddingGiftBagReq									// 婚礼礼包购买 6025
	{
	public:
		CSQingYuanBuyWeddingGiftBagReq();
		MessageHeader header;

		int marry_type;
	};

	//////////////////////////////////// 世界BOSS /////////////////////////////////
	class CSGetWorldBossInfo					// 10151请求世界boss信息
	{
	public:
		CSGetWorldBossInfo();
		MessageHeader	header;

	};

	class SCWorldBossInfoToAll						// 10100 发送世界boss广播信息
	{
	public:
		SCWorldBossInfoToAll();
		MessageHeader header;

		int boss_id;
		int scene_id;
		int status;
		unsigned int next_refresh_time;
		int killer_uid;
	};

	class SCWorldBossInfoList						// 10101 下发世界boss信息
	{
	public:
		SCWorldBossInfoList();
		MessageHeader	header;

		unsigned int next_refresh_time;
		static const int MAX_BOSS_COUNT = 100;
		int count;

		struct BossInfo
		{
			int boss_id;
			int status;

			WorldBossManager::KillerInfo killer_info_list[WORLD_KILLER_LIST_MAX_COUNT];
		};

		BossInfo boss_list[MAX_BOSS_COUNT];
	};

	class SCWorldBossBorn						// 10102世界boss出生
	{
	public:
		SCWorldBossBorn();
		MessageHeader	header;
	};

	class CSWorldBossPersonalHurtInfoReq				// 10152世界boss个人伤害排名请求
	{
	public:
		CSWorldBossPersonalHurtInfoReq();
		MessageHeader header;

		int boss_id;
	};

	class SCWorldBossSendPersonalHurtInfo				// 10103返回世界boss个人伤害排名信息
	{
	public:
		SCWorldBossSendPersonalHurtInfo();
		MessageHeader header;

		int my_hurt;
		int self_rank;

		struct RankItem
		{
			RankItem()
			{
				this->Reset();
			}

			void Reset()
			{
				uid = 0;
				memset(name, 0, sizeof(name));
				hurt = 0;
			}


			int uid;
			GameName name;
			int hurt;
		};

		static const int RANK_NUM = 100;
		int rank_count;
		RankItem rank_list[RANK_NUM];
	};

	class CSWorldBossGuildHurtInfoReq					// 10153世界boss公会伤害排名请求
	{
	public:
		CSWorldBossGuildHurtInfoReq();
		MessageHeader header;

		int boss_id;
	};

	class SCWorldBossSendGuildHurtInfo					// 10104返回世界boss公会伤害排名信息
	{
	public:
		SCWorldBossSendGuildHurtInfo();
		MessageHeader header;

		long long my_guild_hurt;
		int my_guild_rank;

		struct RankItem
		{
			RankItem()
			{
				this->Reset();
			}

			void Reset()
			{
				guild_id = 0;
				memset(guild_name, 0, sizeof(guild_name));
				guild_hurt = 0;
			}


			GuildID guild_id;
			GuildName guild_name;
			long long guild_hurt;
		};

		static const int RANK_NUM = 100;
		int rank_count;
		RankItem rank_list[RANK_NUM];
	};

	class CSWorldBossWeekRankInfoReq			// 10154世界boss击杀数量周榜排名请求
	{
	public:
		CSWorldBossWeekRankInfoReq();
		MessageHeader header;

	};

	class SCWorldBossWeekRankInfo				// 10105返回世界boss击杀数量周榜排名信息
	{
	public:
		SCWorldBossWeekRankInfo();
		MessageHeader header;

		short my_guild_kill_count;
		short my_guild_rank;

		struct RankItem
		{
			RankItem()
			{
				this->Reset();
			}

			void Reset()
			{
				guild_id = 0;
				memset(guild_name, 0, sizeof(guild_name));
				guild_kill_count = 0;
			}


			GuildID guild_id;
			GuildName guild_name;
			int guild_kill_count;
		};

		static const int RANK_NUM = 100;
		int rank_count;
		RankItem rank_list[RANK_NUM];
	};
	
	class SCWorldBossCanRoll				// 10106世界boss护盾被击破，通知玩家可摇点
	{
	public:
		SCWorldBossCanRoll();
		MessageHeader header;

		int boss_id;
		int hudun_index;					// 第一次护盾1，第二次护盾2
	};

	class CSWorldBossKillerInfoReq				// 10150 请求世界boss击杀列表
	{
	public:
		CSWorldBossKillerInfoReq();
		MessageHeader header;

		int boss_id;
	};

	class SCWorldBossKillerList						// 10109 发送boss击杀列表
	{
	public:
		SCWorldBossKillerList();
		MessageHeader header;

		WorldBossManager::KillerInfo killer_info_list[WORLD_KILLER_LIST_MAX_COUNT];
	};

	class CSWorldBossRollReq				// 10155玩家请求摇点
	{
	public:
		CSWorldBossRollReq();
		MessageHeader header;

		int boss_id;
		int hudun_index;
	};

	class SCWorldBossRollInfo				// 10107返回玩家摇点点数
	{
	public:
		SCWorldBossRollInfo();
		MessageHeader header;

		int roll_point;
		int hudun_index;
	};

	class SCWorldBossRollTopPointInfo     // 10108返回最高点信息
	{
	public:
		SCWorldBossRollTopPointInfo();
		MessageHeader header;

		int boss_id;
		int hudun_index;
		int top_roll_point;
		GameName top_roll_name;
	};

	class SCWorldBossHPInfo				 // 10111世界boss血量信息
	{
	public:
		SCWorldBossHPInfo();
		MessageHeader header;

		int boss_id;
		int cur_hp;
		int max_hp;
		int shield_hp;
	};

	//////////////////////////////////////////////////////////////////////////
	class SCActivityFindInfo				// 6005 副本找回信息下发
	{
	public:
		SCActivityFindInfo();
		MessageHeader header;

		enum  
		{
			NOTIFY_REASON_DEFAULT = 0,
			NOTIFY_REASON_REQ_INFO,
			NOTIFY_REASON_FIND_REQ,
			NOTIFY_REASON_AUTO_ACTIVITY,
			NOTIFY_REASON_JOIN_ACTIVITY,
		};

		int activity_open_flag;				// 已开启标记
		int activity_reward_flag;			// 已奖励标记
		int activity_day_enter_flag;		// 已进入标记
		int notify_reason;					// 通知原因
	};

	//////////////////////////////////////////////////////////////////////////
	class CSSupplyBuyItem				// 2772补给购买
	{
	public:
		CSSupplyBuyItem();
		MessageHeader header;

		int supply_type;
		int index;

		char is_use_no_bind_gold;
		char reserver_1;
		short reserve_2;
	};

	class CSSupplySetRecoverRangePer	// 2773设置补给百分比
	{
	public:
		CSSupplySetRecoverRangePer();
		MessageHeader header;

		int supply_type;
		int recover_range_per;
	};

	class SCSupplyInfo					// 2726下发补给信息
	{
	public:
		SCSupplyInfo();
		MessageHeader header;

		struct SupplyItem
		{
			int supply_left_value;
			int supply_range_per;
		};

		SupplyItem supply_info_list[SUPPLY_TYPE_MAX];
	};

	class CSFindRoleByName
	{
	public:
		CSFindRoleByName();
		MessageHeader header;

		GameName name;
		int msg_identify;			// 标记（仅客户端用）
	};

	class SCFindRoleByNameRet
	{
	public:
		SCFindRoleByNameRet();
		MessageHeader header;

		int role_id;
		GameName role_name;
		char is_online;
		char sex;
		char prof;
		char camp;
		int level;
		int msg_identify;			// 标记（仅客户端用）
		long long avatar_timestamp;
	};

	//////////////////////////////////////////////////////////////////////////

// 	class SCWingInfo		// 4703
// 	{
// 	public:
// 		SCWingInfo();
// 		MessageHeader header;
// 
// 		short select_jinhua_img;				// 选择的形象对应的进化值
// 		short jinhua;							// 进化值
// 		int jinhua_bless;						// 进化祝福值	
// 		short special_img_flag;					// 特殊形象标记
// 		char select_special_img;				// 选中的特殊形象
// 		char reserve_ch;	
// 		short grade;							// 阶级
// 		short use_grade;						// 使用阶级
// 		int grade_bless_val;					// 阶级祝福值
// 
// 		int shuxingdan_list[WingParam::SHUXINGDAN_MAX_TYPE];			// 属性丹
// 		char special_img_grade_list[WingParam::MAX_SPECIAL_IMG_COUNT];	// 特殊形象阶数
// 		short fumo_level_list[WingParam::MAX_WING_FUMO_TYPE];
// 	};
// 
// 	class SCWingGrowExpType		// 4705
// 	{
// 	public:
// 		SCWingGrowExpType();
// 		MessageHeader header;
// 
// 		enum WGET
// 		{
// 			WGET_NORMAL = 0,
// 			WGET_BAOJI = 1,
// 		};
// 
// 		short grow_type;
// 		short reserve;
// 		int increase_point;
// 	};
// 
// 	class CSWingPromoteJinghua	// 4757
// 	{
// 	public:
// 		CSWingPromoteJinghua();
// 		MessageHeader header;
// 
// 		short is_auto_buy;						// 1 自动购买，0 否
// 		short repeat_times;
// 	};
// 
// 	class CSWingUseImage		// 4758
// 	{
// 	public:
// 		CSWingUseImage();
// 		MessageHeader header;
// 
// 		short img_id;						// 形象id
// 		short is_special_img;				// 是否特殊形象
// 	};
// 
// 	class CSWingUpgrade
// 	{
// 	public:
// 		CSWingUpgrade();				
// 		MessageHeader header;
// 
// 		short repeat_times;
// 		short auto_buy;
// 	};
// 
// 	class CSWingUseGrade
// 	{
// 	public:
// 		CSWingUseGrade();				
// 		MessageHeader header;
// 
// 		int grade;
// 	};
// 
// 	class CSWingSpecialUpgrade
// 	{
// 	public:
// 		CSWingSpecialUpgrade();
// 		MessageHeader header;
// 
// 		int img_id;
// 	};
// 
// 	class CSWingFumoUplevel		// 4787
// 	{
// 	public:
// 		CSWingFumoUplevel();
// 		MessageHeader header;
// 
// 		int type;
// 		int is_auto_buy;
// 	};

	//////////////////////////////////////////////////////////////////////////
	class CSDiscountBuyGetInfo			// 4760 获得一折抢购信息
	{
	public:
		CSDiscountBuyGetInfo();
		MessageHeader header;
	};

	class CSDiscountBuyReqBuy			// 4761 一折抢购 购买
	{
	public:
		CSDiscountBuyReqBuy();
		MessageHeader header;

		short seq;
		short reserve_sh;
	};

	class SCDiscountBuyInfo				// 4706 一折抢购信息
	{
	public:
		SCDiscountBuyInfo();
		MessageHeader header;

		struct Phase
		{
			unsigned int close_timestamp;
			char buy_count_list[DISCOUNT_BUY_ITEM_PER_PHASE];
			short reserver_2;
		};

		Phase phase_list[DISCOUNT_BUY_PHASE_MAX_COUNT];
	};

	//////////////////////////////////////////////////////////////////////////
	class CSZeroGiftOperate				// 4797零元礼包操作
	{
	public:
		CSZeroGiftOperate();
		MessageHeader header;

		enum ZERO_GIFT_OPERATE_TYPE
		{
			ZERO_GIFT_GET_INFO = 0,
			ZERO_GIFT_BUY,
			ZERO_GIFT_FETCH_REWARD_GOLD,
			ZERO_GIFT_FETCH_REWARD_ITEM,
		};

		int operate_type;
		int param_1;
		int param_2;
	};

	class SCZeroGiftInfo				//  4796 零元礼包信息
	{
	public:
		SCZeroGiftInfo();
		MessageHeader header;

		struct Phase
		{
			int state;
			int reward_flag;
			unsigned int timestamp;
		};

		Phase phase_list[ZERO_GIFT_PHASE_MAX];
	};

	//////////////////////////////////////////////////////////////////////////
	class CSAdvanceNoitceOperate				// 4798功能预告操作
	{
	public:
		CSAdvanceNoitceOperate();
		MessageHeader header;

		enum ADVANCE_NOTICE_OPERATE_TYPE
		{
			ADVANCE_NOTICE_GET_INFO = 0,
			ADVANCE_NOTICE_FETCH_REWARD,

			ADVANCE_NOTICE_DAY_GET_INFO = 2,
			ADVANCE_NOTICE_DAY_FETCH_REWARD,
		};

		int operate_type;
		int param_1;
	};

	class SCAdvanceNoticeInfo				//  4799 功能预告信息信息
	{
	public:
		SCAdvanceNoticeInfo();
		MessageHeader header;

		enum ADVANCE_NOTICE_TYPE
		{
			ADVANCE_NOTICE_TYPE_LEVEL,
			ADVANCE_NOTICE_TYPE_DAY,
		};
		
		int notice_type;
		int last_fecth_id;
	};

	//////////////////////////////////////////////////////////////////////////
	class CSGoldTurntableOperateReq				// 8425 元宝转盘操作请求
	{
	public:
		CSGoldTurntableOperateReq();
		MessageHeader header;

		enum
		{
			INFO_REQ = 0,						// 奖池信息请求
			CHOU_JIANG = 1,						// 抽奖
			
		};

		int operate_type;
	};

	class SCGoldTurntableReward					// 8426 元宝转盘 奖品信息
	{
	public:
		SCGoldTurntableReward();
		MessageHeader header;

		int index;
	};

	class SCGoldTurntableInfo					//8427 元宝奖池数
	{
	public:
		SCGoldTurntableInfo();
		MessageHeader header;

		long long gold_num;
		int chou_jiang_times;
	};

	//////////////////////////////////////////////////////////////////////////
	class SCMonthCardInfo
	{
	public:
		SCMonthCardInfo();
		MessageHeader header;

		unsigned int active_timestamp;
		int reserve_int;
		int next_reward_day_idx;
		int buy_times;
	};

	class CSMonthCardFetchDayReward 
	{
		CSMonthCardFetchDayReward();
		MessageHeader header;
	};

	static const int MAX_RANDOM_ROLE_LIST_NUM = 8;

	struct RoleInfo
	{
		int uid;
		GameName role_name;
		char avatar;
		char sex;
		char prof;
		char camp;
		int capability;
		int level;
		long long avatar_timestamp;
	};

	class SCRandomRoleListRet
	{
	public:
		SCRandomRoleListRet();
		MessageHeader header;

		int count;
		RoleInfo role_list[MAX_RANDOM_ROLE_LIST_NUM];
	};

	class CSGetRandomRoleList
	{
	public:
		CSGetRandomRoleList();
		MessageHeader header;
	};

	class CSTurnTableReq							// 5257请求转盘转动
	{
	public:
		CSTurnTableReq();
		MessageHeader header;

		char type;
		char is_roll;
		short reserve_sh;
	};

	class SCTurnTableInfo							// 5205转盘基本信息
	{
	public:
		SCTurnTableInfo();
		MessageHeader header;

		short lucky_point[TURNTABLE_TYPE_MAX_COUNT];
	};

	class SCTurnTableReward							// 5204转盘奖励下发
	{
	public:
		SCTurnTableReward();
		MessageHeader header;

		char type;
		char rewards_index;
		short reserve_sh;
	};

	class SCTurnTableMillionaireView				// 5201大富豪形象广播
	{
	public:
		SCTurnTableMillionaireView();
		MessageHeader header;

		ObjID obj_id;
		short is_millionaire;

	};

	//////////////////////////////////////////////////////////////////////////
	class SCWabaoInfo
	{
	public:
		SCWabaoInfo();
		MessageHeader header;

		int baozang_scene_id;
		int baozang_pos_x;
		int baozang_pos_y;
		int baotu_count;				// 宝图数目
		int wabao_reward_type;			// 奖励类型
		int wabao_reward_count;
		unsigned int shouhuzhe_time;
		short wabao_reward_list[WabaoBaozangRewardConfig::MAX_REWARD_LIMIT];
		int is_quick_complete;
	};

	class CSWabaoOperaReq
	{
	public:
		enum OPERA_TYPE
		{
			OPERA_TYPE_START = 0,
			OPERA_TYPE_DIG = 1,
			OPERA_TYPE_QUICK_COMPLETE = 2, 
			OPERA_TYPE_GET_INFO = 3,
			OPERA_TYPE_SHOUHUZHE_TIME = 4,

			OPERA_TYPE_MAX,
		};

		CSWabaoOperaReq();
		MessageHeader header;

		short opera_type;
		short is_killed;
	};

	//////////////////////////////////////////////////////////////////////////
	class CSJilianOpera
	{
	public:
		enum OPERA_TYPE
		{
			OPERA_TYPE_JILIAN,
			OPERA_TYPE_CONTINUE,

			OPERA_TYPE_MAX,
		};

		CSJilianOpera();
		MessageHeader header;

		short opera_type;
		short param;
	};

	class SCJilianInfo
	{
	public:
		SCJilianInfo();
		MessageHeader header;

		char jilian_type;
		char is_working;
		short progress;
	};

	class SCJianlianViewChange
	{
	public:
		SCJianlianViewChange();
		MessageHeader header;

		ObjID obj_id;
		char jilian_type;
		char reserve_ch;
	};

	///////////////////////////////////////////////////////////////////////////
	class CSQingyuanReqBaseFBInfo
	{
	public:
		CSQingyuanReqBaseFBInfo();
		MessageHeader header;
	};

	class CSQingyuanBuyJoinTimes
	{
	public:
		CSQingyuanBuyJoinTimes();
		MessageHeader header;
	};

	class SCQingyuanBaseFBInfo
	{
	public:
		SCQingyuanBaseFBInfo(); 
		MessageHeader header;

		char join_fb_times;
		char buy_fb_join_times;
		char is_hunyan_already_open;
		char reserve_ch;
		int qingyuan_value;
		int yanhui_fb_key;
	};

	class CSQingyuanBuyFbBuff
	{
	public:
		CSQingyuanBuyFbBuff();
		MessageHeader header;
	};

	class SCQingyuanFBInfo
	{
	public:
		SCQingyuanFBInfo();
		MessageHeader header;

		char curr_wave;
		char max_wave_count;
		char is_pass;
		char is_finish;
		int next_refresh_monster_time;
		short add_qingyuan_value;
		short buy_buff_times;
		int buff_failure_timestamp;
		int per_wave_remain_time;
		int total_get_uplevel_stuffs;
		int total_get_exps;
		int kick_out_timestamp;
	};

	class SCQingyuanFBRewardRecordInfo				//	5442
	{
	public:
		SCQingyuanFBRewardRecordInfo();
		MessageHeader header;
		
		static const int MAX_ITEM_COUNT = 4;
		struct ItemInfo
		{
			ItemInfo() : reward_item_id(0), reward_item_num(0) {}
			ItemID reward_item_id;
			short reward_item_num;
		};

		int item_count;
		ItemInfo item_list[MAX_ITEM_COUNT];
	};

	class CSHunjieUpLevel
	{
	public:
		CSHunjieUpLevel();
		MessageHeader header;

		ItemID stuff_id;
		short repeat_times;
		int is_auto_buy;
	};

	class CSHunjieReqEquipInfo
	{
	public:
		CSHunjieReqEquipInfo();
		MessageHeader header;
	};

	class CSQingyuanTakeOffEquip
	{
	public:
		CSQingyuanTakeOffEquip();
		MessageHeader header;
	};

	class SCHunjieEquipInfo
	{
	public:
		SCHunjieEquipInfo();
		MessageHeader header;
		
		int consume_num;
		int baoji_num;
		int exp;
		int star;
		
		int lover_level;
		ItemID lover_hunjie_item_id;
		ItemID hunjie_item_id;
		short lover_hunjie_star_level;
		short lover_prof;
	};

	class SCHunjieEquipUpLevelSendLover
	{
	public:
		SCHunjieEquipUpLevelSendLover();
		MessageHeader header;

		int level;
		ItemID hunjie_item_id;
		short hunjie_star_level;
	};

	class SCQingyuanBlessInfo
	{
	public:
		SCQingyuanBlessInfo();
		MessageHeader header;

		int is_fetch_bless_reward;
		int bless_days;
		int lover_bless_days;
	};

	class SCQingyuanHunyanInviteInfo
	{
	public:
		SCQingyuanHunyanInviteInfo();
		MessageHeader header;

		struct InviteItem
		{
			InviteItem()
			{
				this->Reset();
			}

			void Reset()
			{
				memset(mem_name, 0, sizeof(mem_name));
				memset(women_name, 0, sizeof(women_name));
				yanhui_fb_key = -1;
				yanhui_type = -1;
				gather_num = 0;
			}

			GameName mem_name;
			GameName women_name;
			int yanhui_fb_key;
			int yanhui_type;
			int gather_num;
		};
		
		static const int INVITE_NUM = 10;
		int type;       // 1是新增 2是减少 0是正常请求
		int invite_count;
		InviteItem scq_invite_list[INVITE_NUM];
	};

	class CSQingyuanQueryMateQingyuanValue
	{
	public:
		CSQingyuanQueryMateQingyuanValue();
		MessageHeader header; 
	};

	class SCQingyuanMateQingyuanValue
	{
	public:
		SCQingyuanMateQingyuanValue();
		MessageHeader header;

		int mate_qingyuan_value;
	};

	class CSQingyuanDivorceReq
	{
	public:
		CSQingyuanDivorceReq();
		MessageHeader header;

		int is_forced_divorce;  // 1：强制离婚, 0：非强制离婚
	};

	class SCQingyuanCardLevelList											// 情缘卡牌等级列表  4724
	{
	public:
		SCQingyuanCardLevelList();
		MessageHeader header;

		char card_level_list[QINGYUAN_CARD_MAX_ID + 1];
	};

	class SCQingyuanCardUpdate												// 情缘卡牌等级变更通知 4725
	{
	public:
		SCQingyuanCardUpdate();
		MessageHeader header;

		char card_id;
		char card_level;
		short reserve_sh;
	};

	class CSQingyuanCardUpgradeReq											// 请求升级情缘卡牌 4780
	{
	public:
		CSQingyuanCardUpgradeReq();
		MessageHeader header;

		char card_id;
		char reserve_ch;
		short reserve_sh;
	};

	class CSQingyuanFetchBlessRewardReq										// 获取情缘祝福奖励
	{
	public:
		CSQingyuanFetchBlessRewardReq();
		MessageHeader header;
	};

	class CSQingyuanAddBlessDaysReq										// 增加祝福天数
	{
	public:
		CSQingyuanAddBlessDaysReq();
		MessageHeader header;
	};

	class CSQingyuanBuyLoveContract			// 4792
	{
	public:
		CSQingyuanBuyLoveContract();
		MessageHeader header;

		int msg_length;
		//后面紧跟消息内容
	};

	class CSQingyuanFetchLoveContract		// 4793
	{
	public:
		CSQingyuanFetchLoveContract();
		MessageHeader header;
		int day_num;
		LoveContractNotice love_contract_notice;
	};

	class CSQingyuanLoveContractInfoReq		// 4795
	{
	public:
		CSQingyuanLoveContractInfoReq();
		MessageHeader header;
	};

	class CSQingyuanLoveContractFetchTitleReq	// 4865
	{
	public:
		CSQingyuanLoveContractFetchTitleReq();
		MessageHeader header;
	};

	class CSQingyuanLoveContractRemindLover	// 4866
	{
	public:
		CSQingyuanLoveContractRemindLover();
		MessageHeader header;
	};
	
	struct ContractNoticePack
	{
		unsigned int time;
		LoveContractNotice contract_notice;
	};

	class SCQingyuanLoveContractInfo		// 4794
	{
	public:
		SCQingyuanLoveContractInfo();
		MessageHeader header;
		
		int is_already_get;										//是否已经领取称号 0表示未领取 1表示已经领取
		int self_love_contract_reward_flag;
		int can_receive_day_num;								// -1 表示不可以领
		unsigned int lover_love_contract_timestamp;				// 0 表示没有帮伴侣购买

		long long self_avatar;									//自己的头像
		long long lover_avater;									//伴侣的头像

		int self_notice_list_count;
		ContractNoticePack self_notice_list[MAX_NOTICE_COUNT];

		int lover_notice_list_count;
		ContractNoticePack lover_notice_list[MAX_NOTICE_COUNT];

		short is_buy_contract;									//是否购买契约(指发协议的原因，因为购买契约而发则是1，否则是0)
		short permission_length;								//消息长度
		char permission[LOVE_CONTRACT_MAX_MSG_LENGTH];			//消息内容,LOVE_CONTRACT_MAX_MSG_LENGTH = 128

		unsigned int my_love_contract_timestamp;				//购买的时间戳

		int today_remind_times;									// 提醒对方送的次数		

		int lover_permission_length;							//消息长度
		char lover_permission[LOVE_CONTRACT_MAX_MSG_LENGTH];	//消息内容,LOVE_CONTRACT_MAX_MSG_LENGTH = 128
						
	};

	enum QINGYUAN_COUPLE_HALO_REQ_TYPE
	{
		QINGYUAN_COUPLE_REQ_TYPE_INFO = 0,				// 请求信息
		QINGYUAN_COUPLE_REQ_TYPE_USE,					// 装备光环 param_1光环类型
		QINGYUAN_COUPLE_REQ_TYPE_UP_LEVEL,				// 光环升级 param_1光环类型 param_2 是否自动购买

		QINGYUAN_COUPLE_REQ_TYPE_MAX,
	};

	class CSQingyuanCoupleHaloOperaReq								// 4785
	{
	public:
		CSQingyuanCoupleHaloOperaReq();
		MessageHeader header;

		unsigned short req_type;
		unsigned short param_1;
		unsigned short param_2;
		unsigned short param_3;
	};

	class SCQingyuanCoupleHaloInfo										// 4783
	{
	public:
		SCQingyuanCoupleHaloInfo();
		MessageHeader header;

		short equiped_couple_halo_type;														// 已装备的夫妻光环
		short couple_halo_max_type_count;													// 夫妻光环类型数
		short couple_halo_level_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];						// 夫妻光环等级
		short couple_halo_exp_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];							// 夫妻光环经验

		short other_equiped_couple_halo_type;												// 已装备的夫妻光环
		short reverse_sh;
		short other_couple_halo_level_list[QINGYUAN_COUPLE_HALO_MAX_TYPE];					// 夫妻光环等级
	};

	class SCQingyuanCoupleHaloTrigger									// 4784
	{
	public:
		SCQingyuanCoupleHaloTrigger();
		MessageHeader header;

		int role1_uid;
		int role2_uid;

		int halo_type;
	};

	enum QINGYUAN_EQUIP_REQ_TYPE
	{
		QINGYUAN_EQUIP_REQ_SELF_EQUIP_INFO = 0,			// 请求自己装备信息
		QINGYUAN_EQUIP_REQ_OTHER_EQUIP_INFO,			// 请求伴侣装备信息
		QINGYUAN_EQUIP_REQ_ACTIVE_SUIT,					// 请求激活套装 param_1套装类型，param_2 套装槽, param_3背包索引
		QINGYUAN_EQUIP_REQ_TAKE_OFF,					// 请求脱装备, param_1 装备索引

		QINGYUAN_EQUIP_REQ_TYPE_MAX,
	};
	
	// 情缘装备操作 8392
	class CSQingyuanEquipOperate
	{
	public:
		CSQingyuanEquipOperate();
		MessageHeader header;

		int operate_type;
		int param_1;
		int param_2;
		int param_3;
	};
	
	// 情缘装备信息 8394
	class SCQingyuanEquipInfo
	{
	public:
		SCQingyuanEquipInfo();
		MessageHeader header;

		int is_self;    // 自己1 伴侣 0
		int marry_level;
		int marry_level_exp;
		unsigned char qingyuan_suit_flag[QINGYUAN_EQUIPSUIT_MAX_COUNT];
		short reserve;
		ItemDataWrapper qingyuan_equip_list[QINGYUAN_EQUIP_TYPE_MAX];
	};

//////////////////////////////////////////////////////////////////////////////////

	class SCZhanShenDianFBInfo
	{
	public:
		SCZhanShenDianFBInfo();
		MessageHeader header;

		short pass_level;
		short yesterday_pass_level;
		unsigned int fetch_day_reward_timestamp;
	};

	class SCZhanShenDianFBResult
	{
	public:
		SCZhanShenDianFBResult();
		MessageHeader header;

		char is_pass;
		char reseve_ch;
		unsigned short time_cost;
	};

	class SCTiangongShilianFBResult
	{
	public:
		SCTiangongShilianFBResult();
		MessageHeader header;

		char is_pass;
		char reseve_ch;
		unsigned short time_cost;
	};

	class SCTiangongShilianFBInfo
	{
	public:
		SCTiangongShilianFBInfo();
		MessageHeader header;

		int pass_level;
	};

	class CSFBReqNextLevel
	{
	public:
		CSFBReqNextLevel();
		MessageHeader header;
	};

	class SCRollMoneyInfo
	{
	public:
		SCRollMoneyInfo();
		MessageHeader header;

		short fetch_gold_reward_times;
		short fetch_coin_reward_times;

		char day_roll_one_gold_times;
		char reserve_ch;
		short reserve_sh;

		char gold_roll_times;
		char gold_roll_num_list[ROLL_MONEY_GOLD_ROLL_NUM_MAX_COUNT];
		

		char coin_roll_times;
		char coin_roll_num_list[ROLL_MONEY_COIN_ROLL_NUM_MAX_COUNT];
	};

	enum ROLL_MONEY_OPERA_TYPE
	{
		ROLL_MONEY_OPERA_TYPE_QUERY = 0,
		ROLL_MONEY_OPERA_TYPE_ROLL_GOLD = 1,
		ROLL_MONEY_OPERA_TYPE_ROLL_COIN = 2,
		ROLL_MONEY_OPERA_TYPE_FETCH_GOLD_REWARD = 3,
		ROLL_MONEY_OPERA_TYPE_FETCH_COIN_REWARD = 4,	

		ROLL_MONEY_OPERA_TYPE_MAX, 
	};

	class CSRollMoneyOperaReq
	{
	public:
		CSRollMoneyOperaReq();
		MessageHeader header;

		short opera_type;
		short reserve_sh;
	};

	class CSZhanshendianFetchDayReward
	{
	public:
		CSZhanshendianFetchDayReward();
		MessageHeader header;
	};

	class CSRoleGoalOperaReq
	{
	public:

		enum OPERA_TYPE
		{
			PERSONAL_GOAL_INFO_REQ = 0,
			FETCH_PERSONAL_GOAL_REWARD_REQ = 1,
			FETCH_BATTLE_FIELD_GOAL_REWARD_REQ = 2,
			FINISH_GOLE_REQ = 3,
			UPLEVEL_SKILL = 4,
		};

		CSRoleGoalOperaReq();
		MessageHeader header;

		int opera_type;
		int param;
	};

	class SCRoleGoalInfo
	{
	public:
		SCRoleGoalInfo();
		MessageHeader header;

		int cur_chapter;
		int old_chapter;
		int data_list[PERSONAL_GOAL_COND_MAX];

		int field_goal_can_fetch_flag;
		int field_goal_fetch_flag;
		short skill_level_list[FIELD_GOAL_SKILL_TYPE_MAX];
	};

	class SCRoleGoalChange
	{
	public:
		SCRoleGoalChange();
		MessageHeader header;

		int gold_id;
		int param;
	};

	class CSRedPaperCreateReq
	{
	public:
		CSRedPaperCreateReq();
		MessageHeader header;

		int type;
		int gold_num;
		int can_fetch_times;
	};

	class CSRedPaperFetchReq
	{
	public:
		CSRedPaperFetchReq();
		MessageHeader header;

		int red_paper_id;
	};

	class CSRedPaperQueryDetailReq
	{
	public:
		CSRedPaperQueryDetailReq();
		MessageHeader header;

		int red_paper_id;
	};

	class SCRedPaperRoleInfo
	{
	public:
		SCRedPaperRoleInfo();
		MessageHeader header;

		int day_guild_red_paper_consume_gold_num;
	};

	class SCRedPaperDetailInfo
	{
	public:
		SCRedPaperDetailInfo();
		MessageHeader header;

		enum NOTIFY_REASON
		{
			NOTIFY_REASON_DEFAULT = 0,
			NOTIFY_REASON_CREATE = 1,

			NOTIFY_REASON_MAX,
		};

		struct FetchUserInfo
		{
			int uid;
			int gold_num;
			long long avator_timestamp;
			GameName fetch_name;
		};

		int notify_reason;

		int id;
		int type;
		int total_gold_num;
		int fetch_gold_num;
		int can_fetch_times;
		unsigned int timeount_timestamp;

		int creater_uid;
		GameName creater_name;
		int creater_guild_id;
		long long creater_avator_timestamp;
		char creater_sex;
		char creater_prof;
		short reserve;
		int boss_id;

		int fetch_user_count;
		FetchUserInfo fetch_user_info_list[RED_PAPER_MAX_CAN_FETCH_TIMES];
	};

	class SCRedPaperFetchResult
	{
	public:
		SCRedPaperFetchResult();
		MessageHeader header;

		enum NOTIFY_REASON
		{
			NOTIFY_REASON_FETCH_SUCC = 0,
			NOTIFY_REASON_HAS_FETCH,
			NOTIFY_REASON_NO_FETCH_TIMES,
			NOTIFY_REASON_FAIL,

			NOTIFY_REASON_MAX,
		};

		int notify_reason;
		int fetch_gold;
		GameName creater_name;
		int red_paper_type;
		int red_paper_id;
	};

	class CSCreateCommandRedPaper				//4727
	{
	public:
		CSCreateCommandRedPaper();
		MessageHeader header;

		int msg_length;							//消息长度
		//后面紧跟消息内容
	};

	class CSFetchCommandRedPaper				//4728
	{
	public:
		CSFetchCommandRedPaper();
		MessageHeader header;

		int red_paper_id;						//红包id
	};

	class CSCommandRedPaperCheckInfo			//4729
	{
	public:
		CSCommandRedPaperCheckInfo();
		MessageHeader header;

		int red_paper_id;						//红包id
	};

	class SCCommandRedPaperSendInfo				//4730
	{
	public:
		SCCommandRedPaperSendInfo();
		MessageHeader header;

		int creater_uid;
		GameName creater_name;
		long long creater_avator_timestamp;
		int msg_len;							//消息长度
		char creater_sex;
		char creater_prof;
		short reserve;
		int red_paper_id;
		//后面紧跟消息
	};

	struct MarriageSeekingInfo
	{
		GameName			gamename;
		int					user_id;
		char				camp;
		char				sex;
		char				prof;
		char				is_online;
		short				level;
		short				reserve_sh;
		unsigned int		timestamp;
		MarriageSeekingNotice marriage_seeking_notice;
	};

	class SCMarriageSeekingInfo
	{
	public:
		SCMarriageSeekingInfo();							// 4715
		MessageHeader header;
		
		int count;
		MarriageSeekingInfo	marriage_seeking_list[MARRIAGE_SEEKING_MAX_COUNT];
	};

	class CSMarriageSeekingOpera
	{
	public:
		CSMarriageSeekingOpera();							// 4768
		MessageHeader header;

		short type;
		short reserve_sh;
		MarriageSeekingNotice marriage_seeking_notice;
	};

	class SCFakePrivateChat
	{
	public:
		SCFakePrivateChat();
		MessageHeader header;

		int	from_uid;
		UserName username;		
		
		char sex;
		char camp;
		char vip_level;
		char prof;
		short level;
		short reserve_ch;
		long long avatar_timestamp;
	};

	enum LINGYUSHUISHOU_OPERA_TYPE
	{
		LINGYUSHUISHOU_OPERA_TYPE_INVALID, 
		LINGYUSHUISHOU_OPERA_TYPE_FETCH_XMZ_REWARD,
		LINGYUSHUISHOU_OPERA_TYPE_FETCH_GCZ_REWARD,
		LINGYUSHUISHOU_OPERA_TYPE_MOBAI,

		LINGYUSHUISHOU_OPERA_TYPE_MAX,
	};

	class CSShizhuangUseReq
	{
	public:
		CSShizhuangUseReq();
		MessageHeader header;

		short part;
		short index;
	};

	class CSShizhuangUpgradeReq
	{
	public:
		CSShizhuangUpgradeReq();
		MessageHeader header;
	
		short part;
		short index;
	};

	class SCShizhuangInfo
	{
	public:
		SCShizhuangInfo();
		MessageHeader header;
		
		struct ShizhuangItem 
		{
			char use_idx;
			char reserve_ch;
			short reserve_sh;
			unsigned long long active_flag;
		};
		struct ShizhuangItem2
		{
			char grade_list[SHIZHUANG_MAX_INDEX + 1];
		};

		struct ShizhuangItemTimestamp
		{
			unsigned int valid_timestamp_list[SHIZHUANG_MAX_INDEX + 1];
		};

		ShizhuangItem item_list[SHIZHUANG_TYPE_MAX];
		ShizhuangItem2 item_list2[SHIZHUANG_TYPE_MAX];
		ShizhuangItemTimestamp item_valid_timestamp_list[SHIZHUANG_TYPE_MAX];
	};

	enum CARD_OPERATE_TYPE
	{
		CARD_OPERATE_TYPE_REQ = 0,
		CARD_OPERATE_TYPE_INLAY,
		CARD_OPERATE_TYPE_UPLEVEL,
		CARD_OPERATE_TYPE_KEY_UPLEVEL,
	};

	class CSCardOperate
	{
	public:
		CSCardOperate();
		MessageHeader header;
			
		int operate_type;

		int param1;
		int param2;
		int param3;
		int param4;
	};

	class SCCardInfo
	{
	public:
		SCCardInfo();
		MessageHeader header;

		struct CardItem 
		{
			char slot_color[SLOT_PER_CARD];
			short level;
			short reserve;
			int exp;
		};

		CardItem card_item_list[CARD_MAX_COUNT];
	};

	class SCCardUplevelSucc
	{
	public:
		SCCardUplevelSucc();
		MessageHeader header;
	};

	class CSDisconnectReq
	{
	public:
		CSDisconnectReq();
		MessageHeader header;
	};

	class CSZhuanzhiReq
	{
	public:
		CSZhuanzhiReq();
		MessageHeader header;
	};

	class SCMolongInfo
	{
	public:
		SCMolongInfo();
		MessageHeader header;

		int accumulate_consume_gold;
		int today_consume_gold;
		short today_move_step;
		short total_move_step;
		int curr_loop;

		int rank_grade;
		int rank_cumulate_gold;
	};

	class CSMolongRankReq
	{
	public:
		CSMolongRankReq();
		MessageHeader header;

	};

	class SCOtherCapabilityInfo		// 2427
	{
	public:
		SCOtherCapabilityInfo();
		MessageHeader header;

		int active_flag;
	};

	class SCAllZhiBaoInfo								// 至宝所有信息
	{
	public:
		SCAllZhiBaoInfo();
		MessageHeader header;

		int exp;
		short level;
		short use_image;
		short reserve;
		short grade_max;
		short grade[MAX_ZHIBAO_HUANHUA_TPYE_COUNT];
		short revese;
	};

	class CSFriendExpBottleOP							// 好友经验瓶操作请求 1790
	{
	public:
		CSFriendExpBottleOP();
		MessageHeader header;

		int type;										// 0领取经验,1发送传闻
	};

	class SCFriendExpBottleAddExp						// 好友经验瓶增加累计经验 1791
	{
	public:
		SCFriendExpBottleAddExp();
		MessageHeader header;

		int next_broadcast_time;						// 下次广播时间
		int get_exp_count;								// 领取经验瓶数
		long long exp;									// 当前累计经验
		int auto_add_friend_count;						// 自动增加的好友数量
	};

	class CSSkipReq
	{
	public:
		CSSkipReq();
		MessageHeader header;

		enum SKIP_TYPE
		{
			SKIP_TYPE_CHALLENGE = 0,					//决斗场，附近的人
			SKIP_TYPE_SAILING,							//决斗场，航海
			SKIP_TYPE_MINE,								//决斗场，挖矿
			SKIP_TYPE_FISH,								//捕鱼
			SKIP_TYPE_JINGLING_ADVANTAGE,				//精灵奇遇
			SKIP_TYPE_SHENZHOU_WEAPON,					//上古遗迹
			SKIP_TYPE_XINGZUOYIJI,						//星座遗迹
			SKIP_TYPE_QYSD,								//情缘圣地
			SKIP_TYPE_PRECIOUS_BOSS,					//秘藏boss
			SKIP_TYPE_PAOHUAN_TASK,						//跑环任务
			SKIP_TYPE_CROSS_GUIDE_BATTLE,				//跨服争霸
		};

		int type;										//类型
		int param;										//品质,从0开始(没有品质需求的就随便填)
	};

	class SCCardAllInfo												// 4731 卡牌信息
	{
	public:
		SCCardAllInfo();
		MessageHeader header;

		int card_level;												// 等级
		int card_exp;												// 经验
		ItemID slot_item_list[CARD_MAX_COUNT][SLOT_PER_CARD];		// 卡牌信息

	};

	class SCCardLevelUp												// 4732 卡牌升级
	{
	public:
		SCCardLevelUp();
		MessageHeader header;

		int card_level;												// 等级
		int card_exp;												// 经验
	};

	class CSCardSlotPutOn											// 4733 装备卡牌slot
	{
	public:
		CSCardSlotPutOn();
		MessageHeader header;

		int card_idx;												// 第几个卡牌 从0开始
		int slot_idx;												// 第几个slot 从0开始
		short grid_index;											// 卡牌的背包格子id
		short reverse;												// 预留
	};

	class CSCardAllInfoReq											// 4734 请求卡牌信息
	{
	public:
		CSCardAllInfoReq();
		MessageHeader header;
	};


	class SCCardSlotUpdate											// 4735 装备卡牌slot返回单个数据的修改
	{
	public:
		SCCardSlotUpdate();
		MessageHeader header;

		int card_idx;												// 第几个卡牌 从0开始
		int slot_idx;												// 第几个slot 从0开始
		ItemID item_id;												// 装备的道具
		short reverse;												// 预留
	};

	class CSCardSlotTakeOff											// 4736 脱下卡牌
	{
	public:
		CSCardSlotTakeOff();
		MessageHeader header;

		int card_idx;												// 第几个卡牌 从0开始
		int slot_idx;												// 第几个slot 从0开始
	};

	class SCHuguozhiliInfo											// 8514  天神护体 - 信息
	{
	public:
		SCHuguozhiliInfo();
		MessageHeader header;

		HuguozhiliParam info;
	};

	class CSHuguozhiliReq											// 8515  天神护体 - 请求
	{
	public:
		enum
		{
			REQ_INFO,				// 请求信息
			REQ_ACTIVE_HUGUOZHILI,	// 请求激活护国之力
		};

		CSHuguozhiliReq();
		MessageHeader header;

		int req_type;
	};

	class CSGetLuckyLog                 // 8620
	{
	public:
		CSGetLuckyLog();
		MessageHeader header;

		int activity_type;
	};

	class SCLuckyLogRet                 // 8621
	{
	public:
		SCLuckyLogRet();
		MessageHeader header;

		int activity_type;
		int count;
		LuckyLogItem log_item[LOG_NUM_MAX];
	};

	class CSGetDropLog                 // 8627
	{
	public:
		CSGetDropLog();
		MessageHeader header;
	};

	class SCDropLogRet                 // 8628
	{
	public:
		SCDropLogRet();
		MessageHeader header;

		int count;
		DropLogItem log_item[DROP_LOG_NUM_MAX];
	};

	class SCBossHandBookAllInfo										// 8630 图鉴信息
	{
	public:
		SCBossHandBookAllInfo();
		MessageHeader header;

		int handbook_level_list[BOSS_HANDBOOK_CARD_MAX_COUNT];
	};

	class SCBossHandBookCardInfo									// 8631 单个图鉴信息
	{
	public:
		SCBossHandBookCardInfo();
		MessageHeader header;

		int card_idx;
		int level;

	};

	class CSBossHandBookLevelUp										// 8632 升级图鉴
	{
	public:
		CSBossHandBookLevelUp();
		MessageHeader header;

		int card_idx;												// 第几个图鉴 从0开始
	};

	class SCUpgradeCardBuyInfo										// 8726 购买信息
	{
	public:
		SCUpgradeCardBuyInfo();
		MessageHeader header;

		short activity_id;
		short grade;												// 当前阶数
		short is_already_buy;	                                    // 0 没有购买  1已经购买
		short reserve_sh;
	};

	class CSUpgradeCardBuyReq										// 8727 购买请求
	{
	public:
		CSUpgradeCardBuyReq();
		MessageHeader header;

		short activity_id;
		ItemID item_id;												// unsigned short
	};

	//-------------------------------------------------------------------------------------------

// 红装收集 6995
	class SCRedEquipCollect
	{
	public:
		SCRedEquipCollect();
		MessageHeader header;

		int seq;
		ItemDataWrapper equip_slot[RED_EQUIP_COLLECT_SLOT_COUNT];
	};

	// 红装收集-其他信息 6996
	class SCRedEquipCollectOther
	{
	public:
		SCRedEquipCollectOther();
		MessageHeader header;

		UInt32 seq_active_flag;					// 套装激活标记（已激活才可穿戴）
		int collect_count;						// 已集齐的套装数
		UInt32 act_reward_can_fetch_flag;		// 开服活动可领取标记
		UInt32 active_reward_fetch_flag;		// 激活奖励领取标记（称号领取标记）
		RedEquipCollectInfo collect_info_list[RED_EQUIP_COLLECT_SEQ_MAX_COUNT];		// 套装收集个数
	};

	//-------------------------------------------------------------------------------------------

// 橙装收集 6997
	class SCOrangeEquipCollect
	{
	public:
		SCOrangeEquipCollect();
		MessageHeader header;

		int seq;
		ItemDataWrapper equip_slot[ORANGE_EQUIP_COLLECT_SLOT_COUNT];
	};

	// 橙装收集-其他信息 6998
	class SCOrangeEquipCollectOther
	{
	public:
		SCOrangeEquipCollectOther();
		MessageHeader header;

		UInt32 seq_active_flag;					// 套装激活标记（已激活才可穿戴）
		int collect_count;						// 已集齐的套装数
		UInt32 act_reward_can_fetch_flag;		// 开服活动可领取标记
		UInt32 active_reward_fetch_flag;		// 激活奖励领取标记（称号领取标记）
		OrangeEquipCollectInfo collect_info_list[ORANGE_EQUIP_COLLECT_SEQ_MAX_COUNT];		// 套装收集个数
	};
}

#pragma pack(pop)

#endif

