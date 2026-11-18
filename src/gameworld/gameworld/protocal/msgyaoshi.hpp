#ifndef __MSG_YAOSHI_H__
#define __MSG_YAOSHI_H__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/struct/yaoshiparam.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	class SCYaoShiInfo																// 8650 腰饰信息
	{
	public:
		SCYaoShiInfo();
		MessageHeader header;

		short yaoshi_level;															// 等级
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

		char special_img_grade_list[YaoShiParam::MAX_SPECIAL_IMAGE_ID + 1];			// 特殊形象阶数

	};

	class SCYaoShiAppeChange														// 8651 腰饰外观改变
	{
	public:
		SCYaoShiAppeChange();
		MessageHeader header;

		ObjID objid;
		unsigned short yaoshi_appeid;
	};

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	class CSUseYaoShiImage															// 8652 请求使用形象
	{
	public:
		CSUseYaoShiImage();
		MessageHeader header;

		short is_temporary_image;
		short image_id;
	};

	class CSYaoShiSpecialImgUpgrade													// 8653 腰饰特殊形象进阶
	{
	public:
		CSYaoShiSpecialImgUpgrade();
		MessageHeader header;

		short special_image_id;
		short reserve_sh;
	};

	class CSYaoShiGetInfo															// 8654 请求腰饰信息
	{
	public:
		CSYaoShiGetInfo();	
		MessageHeader header;
	};

	class CSUpgradeYaoShi															// 8655 请求腰饰进阶
	{
	public:
		CSUpgradeYaoShi();
		MessageHeader header;

		short repeat_times;
		short auto_buy;
	};

}

#pragma pack(pop)

#endif // 

