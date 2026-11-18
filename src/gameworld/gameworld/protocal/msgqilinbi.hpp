#ifndef __MSG_QILINBI_H__
#define __MSG_QILINBI_H__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/struct/qilinbiparam.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	class SCQiLinBiInfo																// 8670 麒麟臂信息
	{
	public:
		SCQiLinBiInfo();
		MessageHeader header;

		short qilinbi_level;															// 等级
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

		char special_img_grade_list[QiLinBiParam::MAX_SPECIAL_IMAGE_ID + 1];			// 特殊形象阶数

	};

	class SCQiLinBiAppeChange														// 8671 麒麟臂外观改变
	{
	public:
		SCQiLinBiAppeChange();
		MessageHeader header;

		ObjID objid;
		unsigned short qilinbi_appeid;
	};

	/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

	class CSUseQiLinBiImage															// 8672 请求使用形象
	{
	public:
		CSUseQiLinBiImage();
		MessageHeader header;

		short is_temporary_image;
		short image_id;
	};

	class CSQiLinBiSpecialImgUpgrade													// 8673 麒麟臂特殊形象进阶
	{
	public:
		CSQiLinBiSpecialImgUpgrade();
		MessageHeader header;

		short special_image_id;
		short reserve_sh;
	};

	class CSQiLinBiGetInfo															// 8674 请求麒麟臂信息
	{
	public:
		CSQiLinBiGetInfo();	
		MessageHeader header;
	};

	class CSUpgradeQiLinBi															// 8675 请求麒麟臂进阶
	{
	public:
		CSUpgradeQiLinBi();
		MessageHeader header;

		short repeat_times;
		short auto_buy;
	};

}

#pragma pack(pop)

#endif // 

