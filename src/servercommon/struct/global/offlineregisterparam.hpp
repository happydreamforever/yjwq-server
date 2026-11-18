#ifndef __OFFLINE_REGISTER_PARAM_HPP__
#define __OFFLINE_REGISTER_PARAM_HPP__

#include "common/tlvprotocol.h"
#include "servercommon/guilddef.hpp"

class OfflineRegisterParam
{
public:
	bool Serialize(TLVSerializer &outstream) const;
	bool Unserialize(TLVUnserializer &instream);

	struct OfflineRegisterAttr
	{
		long long id_offline_register;			// 仅仅初始化的时候有用 
		char change_state; 

		int role_id;

		int increase_charm;
		unsigned int last_divorce_time;
		int chongzhi_cmd_flag;
		int red_paper_consume_gold;
		int red_paper_lucky_value;

		int space_cai_count;												// 被踩 次数
		int space_gift_count;												// 获得礼物次数

		int qingyuan_bless_days;											// 情缘祝福天数

		GuildBoxInfo guild_box_info;										// 仙盟宝箱信息
	};

	static const int MAX_OFFLINE_REGISTER_COUNT = 256;

	int count;
	OfflineRegisterAttr offline_register_list[MAX_OFFLINE_REGISTER_COUNT];
};

#endif  // __OFFLINE_REGISTER_PARAM_HPP__

