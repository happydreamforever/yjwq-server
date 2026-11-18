#ifndef __MSG_MINING_HPP__
#define __MSG_MINING_HPP__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/serverdef.h"
#include "servercommon/serverconfig/crossminingconfig.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	enum MINING_REQ_TYPE
	{
		CROSS_MINING_REQ_TYPE_JOIN = 0,						// 开始挖矿
		CROSS_MINING_REQ_TYPE_MINING,						// 请求挖矿 param_1：挖中的区域下标
		CROSS_MINING_REQ_TYPE_RANK_INFO,					// 排行榜信息
		CROSS_MINING_REQ_TYPE_AUTO_MINING,					// 自动挖矿
		CROSS_MINING_REQ_TYPE_CANCEL_AUTO_MINING,			// 取消自动挖矿
		CROSS_MINING_REQ_TYPE_EXCHANGE,						// 兑换 param_1:兑换seq
		CROSS_MINING_REQ_TYPE_STOP_GATHER,					// 停止采集
		CROSS_MINING_REQ_TYPE_OUT_MATCH,					// 请求退出活动
		CROSS_MINING_REQ_TYPE_FETCH_SCORE_REWARD,			// 拿取积分奖励
		CROSS_MINING_REQ_TYPE_USE_SKILL,					// 使用技能	param_1:对象的obj_id
		CROSS_MINING_REQ_TYPE_BUY_BUFF,						// 购买buff

		CROSS_MINING_REQ_TYPE_MAX,
	};

	//8750
	class CSCrossMiningOperaReq
	{
	public:
		CSCrossMiningOperaReq();
		MessageHeader header;

		unsigned short req_type;
		unsigned short param_1;
		unsigned short param_2;
		unsigned short param_3;
	};

	//8751
	class SCCrossMiningRoleInfo
	{
	public:

		static const int AREA_TYPE_NUM = 3;
		static const int MINE_TYPE_NUM = 5;

		SCCrossMiningRoleInfo();
		MessageHeader header;

		long long uuid;
		GameName name;
		int status;
		int combo_times;
		int max_combo_times;
		short used_mining_times;
		short add_mining_times;
		int score;
		unsigned int start_mining_timestamp;
		unsigned int enter_scene_timestamp;
		int hit_area_times_list[AREA_TYPE_NUM];
		int mine_num_list[MINE_TYPE_NUM];
		int buy_buff_times;
		unsigned int buff_end_time;
		int use_skill_times;
		unsigned int next_skill_perfrom_timestamp;
	};

	//8752
	class SCCrossMiningRankInfo
	{
	public:
		SCCrossMiningRankInfo();
		MessageHeader header;

		static const int RANK_ITEM_NUM_MAX = 10;

		struct RankItem
		{
			long long uuid;
			GameName name;
			int score;
		};

		int rank_item_count;
		RankItem rank_item_list[RANK_ITEM_NUM_MAX];
	};

	//8753
	class SCCrossMiningResultInfo
	{
	public:
		SCCrossMiningResultInfo();
		MessageHeader header;

		int result_type;
		int mining_area;
		int param_1;
		int param_2;
		int param_3;
	};

	//8754
	class SCCrossMiningGatherPosInfo
	{
	public:
		SCCrossMiningGatherPosInfo();
		MessageHeader header;

		static const int MAX_GATHER_POS_NUM = 100;

		struct PosCfg
		{
			PosCfg() : gather_id(0), pos(0, 0)
			{}

			PosCfg(int _gather_id, Posi _pos) : gather_id(_gather_id), pos(_pos)
			{}

			int gather_id;				//采集物id
			Posi pos;					//采集物位置
		};

		int pos_count;
		PosCfg gather_pos_cfg[MAX_GATHER_POS_NUM];
	};

	//8755
	class SCCrossMiningRefreshNotiy
	{
	public:
		SCCrossMiningRefreshNotiy();
		MessageHeader header;
	};

	// 8756
	class SCCrossMiningBeStealedInfo
	{
	public:
		SCCrossMiningBeStealedInfo();
		MessageHeader header;

		struct ItemInfo
		{
			short mineral_type;
			short num;
		};

		int item_count;
		ItemInfo item_list[CROSS_MINING_MINE_TYPE_MAX];
	};
}

#pragma pack(pop)

#endif
