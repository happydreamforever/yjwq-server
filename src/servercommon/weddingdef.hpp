#ifndef __WEDDING_DEF_HPP__
#define __WEDDING_DEF_HPP__

#include "servercommon/qingyuandef.hpp"

#pragma pack(push, 4)

struct WeddingYuYueInfo
{
	WeddingYuYueInfo() { this->Reset(); }

	void Reset()
	{
		role_id = 0;
		lover_role_id = 0;
		wedding_type = 0;
		can_invite_guest_num = 0;
		wedding_yuyue_seq = 0;
		is_has_done = 0;
		wedding_index = 0;
		marry_type = 0;
		reserve_ch = 0;
		reserve_sh = 0;
	}

	int role_id;									// 预约者id
	int lover_role_id;								// 伴侣id
	char wedding_type;								// 记录婚宴类型
	char can_invite_guest_num;						// 可邀请宾客人数
	char wedding_yuyue_seq;							// 婚礼时间索引
	char is_has_done;								// 婚礼是否结束
	int wedding_index;								// 婚礼全服第几对情侣
	char marry_type;								// 预约者结婚类型(婚宴开启特效用)
	char reserve_ch;
	short reserve_sh;
};

struct WeddingParam
{
	WeddingParam() { this->Reset(); }
	void Reset()
	{
		wedding_yuyue_flag = 0;
		for (auto &item : yuyue_info)
		{
			item.Reset();
		}
		wedding_index = 0;
	}

	int wedding_yuyue_flag;											// 所有场次的预约标记
	WeddingYuYueInfo yuyue_info[WEDDING_YUYUE_TIME_MAX];			// 婚礼预约信息
	int wedding_index;												// 全服第几对情侣
};

#pragma pack(pop)


#endif // __WEDDING_DEF_H__
