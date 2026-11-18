#ifndef __MSG_LINGCHONG_HPP_
#define __MSG_LINGCHONG_HPP_

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/struct/lingchongparam.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	class SCLingChongInfo																// 11000 头饰信息
	{
	public:
		SCLingChongInfo();
		MessageHeader header;

		short level;																// 等级
		short grade;																// 阶
		short star_level;															// 星级
		short used_imageid;															// 使用的形象
		short shuxingdan_count;														// 属性丹数量 
		short chengzhangdan_count;													// 成长丹数量
		int grade_bless_val;														// 进阶祝福值
		int active_image_flag;														// 激活的形象列表
		unsigned long long active_special_image_flag;								// 激活的特殊形象列表
		unsigned int clear_upgrade_time;											// 清空祝福值的时间
		short temporary_imageid;													// 当前使用临时形象
		short temporary_imageid_has_select;											// 已选定的临时形象
		unsigned int temporary_imageid_invalid_time;								// 临时形象有效时间

		char special_img_grade_list[LingChongParam::MAX_SPECIAL_IMAGE_ID + 1];			// 特殊形象阶数

	};

	class SCLingChongAppeChange														// 11001 头饰外观改变
	{
	public:
		SCLingChongAppeChange();
		MessageHeader header;

		ObjID objid;
		unsigned short appeid;
	};

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	class CSLingChongGetInfo															// 11005 请求头饰信息
	{
	public:
		CSLingChongGetInfo();
		MessageHeader header;
	};

	class CSLingChongUpgrade															// 11006 请求头饰进阶
	{
	public:
		CSLingChongUpgrade();
		MessageHeader header;

		short repeat_times;
		short auto_buy;
	};

	class CSLingChongSpecialImgUpgrade													// 11007 头饰特殊形象进阶
	{
	public:
		CSLingChongSpecialImgUpgrade();
		MessageHeader header;

		short special_image_id;
		short reserve_sh;
	};

	class CSLingChongUseImage															// 11008 请求使用形象
	{
	public:
		CSLingChongUseImage();
		MessageHeader header;

		short is_temporary_image;
		short image_id;
	};
}

#pragma pack(pop)

#endif // 

