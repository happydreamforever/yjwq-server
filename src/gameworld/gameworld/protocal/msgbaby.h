#ifndef __MSG_BABY_H__
#define __MSG_BABY_H__

#include "servercommon/babydef.hpp"
#include "servercommon/userprotocal/msgheader.h"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	enum BABY_REQ_TYPE
	{
		BABY_REQ_TYPE_INFO = 0,									// 请求单个宝宝信息  参数1 宝宝列表索引index
		BABY_REQ_TYPE_ALL_INFO = 1,								// 请求所有宝宝信息
		BABY_REQ_TYPE_UPLEVEL = 2,								// 升级请求	参数1 宝宝列表索引index
		BABY_REQ_TYPE_QIFU = 3,									// 祈福请求 参数1 祈福类型
		BABY_REQ_TYPE_QIFU_RET = 4,								// 祈福答应请求 参数1 祈福类型，参数2 是否接受
		BABY_REQ_TYPE_CHAOSHENG = 5,							// 超生请求
		BABY_REQ_TYPE_SPIRIT_INFO = 6,							// 请求单个宝宝的守护精灵的信息
		BABY_REQ_TYPE_TRAIN_SPIRIT = 7,							// 培育精灵请求
		BABY_REQ_TYPE_REMOVE_BABY = 8,							// 遗弃宝宝请求

		BABY_REQ_TYPE_SUP_BABY_QIFU = 9,						// 超级宝宝购买 param0 1小目标  2大目标
		BABY_REQ_TYPE_SUP_BABY_REMOVE_BABY = 10,				// 超级宝宝遗弃
		BABY_REQ_TYPE_SUP_BABY_UPGRADE = 11,					// 超级宝宝升阶请求
		BABY_REQ_TYPE_SUP_BABY_AWARD = 12,						// 超级宝宝领奖 param0 1小目标  2大目标
		BABY_REQ_TYPE_SUP_BABY_FIGHT = 13,						// 超级宝宝出战 0 收回 1出战
	};

	enum AWARD_TYPE
	{
		AWARD_TYPE_BEGIN,

		AWARD_TYPE_LITTLE_TARGET,
		AWARD_TYPE_BIG_TARGET,
		
		AWARD_TYPE_END
	};

	struct BabySendInfo
	{
		short baby_index;

		short baby_id;
		short rename_times;
		short grade;
		short level;
		short bless;

		GameName baby_name;

		GameName lover_name;

		BabySpiritInfo baby_spirit_list[BABY_SPIRIT_COUNT];
	};

	struct SupBabySendInfo
	{
		short grade;
		short baby_id;

		short fight_flag;
		short reserve_sh;

		GameName baby_name;
	};

	class CSBabyOperaReq										// 操作请求  2417
	{
	public:
		CSBabyOperaReq();
		MessageHeader header;

		short opera_type;
		short param_0;
		int param_1;
		int param_2;
		int param_3;
	};

	class CSBabyUpgradeReq										// 宝宝升阶请求  2418
	{
	public:
		CSBabyUpgradeReq();
		MessageHeader header;

		short baby_index;
		short repeat_times;
		short auto_buy;
		short is_auto_upgrade;
	};

	class CSBabyRenameReq										// 宝宝改名请求 2419
	{
	public:
		CSBabyRenameReq();
		MessageHeader header;

		short baby_index;
		short reserve_sh;

		GameName newname;
	};


	class SCRequestCreateBaby										// 祈福树 发送反馈信息  2414
	{
	public:
		SCRequestCreateBaby();
		MessageHeader header;

		int type;
	};

	class SCBabyInfo											//　发送 宝宝信息  2413
	{
	public:
		SCBabyInfo();
		MessageHeader header;

		BabySendInfo baby_send;
	};

	class SCBabyAllInfo											//　发送 所有宝宝信息  2415
	{
	public:
		SCBabyAllInfo();
		MessageHeader header;

		BabySendInfo baby_list[BABY_MAX_COUNT];

		int baby_chaosheng_count;

		SupBabySendInfo sup_baby_info;

		unsigned int func_open_timestamp;						// 功能激活时间

	};

	class SCBabySpiritInfo										// 发送 守护精灵信息 2416
	{
	public:
		SCBabySpiritInfo();
		MessageHeader header;

		int baby_index;

		BabySpiritInfo baby_spirit_list[BABY_SPIRIT_COUNT];
	};

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	class CSSupBabyRenameReq										// 超级宝宝改名请求 2580
	{
	public:
		CSSupBabyRenameReq();
		MessageHeader header;

		GameName newname;
	};

	class SCSupBabyInfo												//　发送超级宝宝信息  2581
	{
	public:
		SCSupBabyInfo();
		MessageHeader header;

		SupBabySendInfo sup_baby_info;
	};

	class SCSupBabyViewBroadcast									// 超级宝宝场景广播 2582
	{
	public:
		SCSupBabyViewBroadcast();
		MessageHeader header;

		ObjID role_obj_id;
		short reserve_sh;

		SupBabySendInfo baby_send;
	};

	class SCSupBabyAwardFlag										// 领取标志 2583
	{
	public:
		enum REWARD_FLAG
		{
			CANNOT_GET,
			CAN_GET,
			ALREADY_GET
		};

		SCSupBabyAwardFlag();
		MessageHeader header;

		short little_target_award_flag;									// 0 不可领取 1 可以领取 2 已经领取
		short award_flag;												// 0 不可领取 1 可以领取 2 已经领取
	};

}

#pragma pack(pop)

#endif // __MSG_BABY_H__


