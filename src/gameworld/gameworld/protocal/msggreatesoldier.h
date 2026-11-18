// 系统协议
#ifndef __MSG_GREATE_SOLDIER_HPP__
#define __MSG_GREATE_SOLDIER_HPP__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/greatesoldierdef.hpp"

#pragma pack(push, 4)

namespace Protocol
{
	enum GREATE_SOLDIER_REQ_TYPE
	{
		GREATE_SOLDIER_REQ_TYPE_INFO = 0,					// 请求所有信息
		GREATE_SOLDIER_REQ_TYPE_GRADE_UP = 1,				// 进阶请求，param1是seq
		GREATE_SOLDIER_REQ_TYPE_BIANSHEN = 2,				// 变身请求

		GREATE_SOLDIER_REQ_TYPE_LEVEL_UP = 11,				// 升级请求，param1是seq param_2是否自动购买（1自动 0不自动）
		GREATE_SOLDIER_REQ_TYPE_MAIN_SLOT = 12,				// 设置出战名将，param1是seq
		GREATE_SOLDIER_REQ_TYPE_GUANGWU_LEVEL_UP = 13,		// 光武升级请求，param1是seq
		GREATE_SOLDIER_REQ_TYPE_FAZHEN_LEVEL_UP = 14,		// 法阵升级请求，param1是seq

		GREATE_SOLDIER_REQ_TYPE_FETCH_SPCEIAL_IMG_REWARD = 15,	// 拿取特殊形象奖励, param_1是领取 特殊形象id
		GREATE_SOLDIER_REQ_TYPE_BUY_SPECIAL_SOLDIER = 16,		// 购买特殊名将 param_1是购买 特殊形象id
		GREATE_SOLDIER_REQ_TYPE_ACTIVE_SPECIAL_IMG = 17,		// 激活特殊形象， param_1是激活 特殊形象id
		GREATE_SOLDIER_REQ_TYPE_UPLEVEL_SPECIAL_IMG = 18,		// 特殊形象, param_1是特殊形象id
		GREATE_SOLDIER_REQ_TYPE_USE_SPECIAL_IMG = 19,			// 使用/取消特殊形象，0为取消，否则发送special_img id

		GREATE_SOLDIER_REQ_TYPE_SMALL_GOAL_BUY = 26,		// 购买小目标
		GREATE_SOLDIER_REQ_TYPE_SMALL_GOAL_FETCH = 27,		// 拿取小目标奖励

		GREATE_SOLDIER_REQ_TYPE_MAX,
	};

	// 操作请求，8595
	class CSGreateSoldierOpera
	{
	public:
		CSGreateSoldierOpera();
		MessageHeader header;

		UInt16 req_type;
		UInt16 param_1;
		UInt16 param_2;
		UInt16 param_3;
	};

	// 名将信息，8600
	class SCGreateSoldierItemInfo
	{
	public:
		SCGreateSoldierItemInfo();
		MessageHeader header;
		
		int seq;
		GreateSoldierItemInfo item_info;
	};

	// 名将其他信息，8601
	class SCGreateSoldierOtherInfo
	{
	public:
		SCGreateSoldierOtherInfo();
		MessageHeader header;

		GreateSoldierOtherParam other_param;

		int bianshen_cd_reduce_s;		// 变身CD缩短时间
		short cur_used_special_img_id;					// 当前使用特殊形象id
		char small_goal_active_flag;					// 小目标激活标记 0 或 1
		char small_goal_fetch_flag;						// 小目标领取标记 0 或 1
		unsigned int system_open_timestamp;				// 系统开放时间
		unsigned int special_img_active_flag;			// 名将特殊形象激活标记
		unsigned int special_img_can_fetch_flag;		// 名将特殊形象可领取标记
		unsigned int special_img_fetch_flag;			// 名将特殊形象领取标记
		short special_img_level_list[GREATE_SOLDIER_SPEICAL_IMG_COUNT_MAX];		// 特殊形象等级列表
	};

	//// 名将将位信息，8602
	//class SCGreateSoldierSlotInfo
	//{
	//public:
	//	SCGreateSoldierSlotInfo();
	//	MessageHeader header;

	//	GreateSoldierSlotParam slot_param;
	//};
}

#pragma pack(pop)

#endif // __MSG_GREATE_SOLDIER_HPP__