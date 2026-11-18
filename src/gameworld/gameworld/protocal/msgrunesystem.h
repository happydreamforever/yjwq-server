#ifndef __MSG_RUNE_SYSTEM_HPP__
#define __MSG_RUNE_SYSTEM_HPP__

#include "servercommon/runesystemdef.hpp"
#include "servercommon/userprotocal/msgheader.h"

#pragma pack(push, 4)

namespace Protocol
{
	enum RUNE_SYSTEM_REQ_TYPE
	{
		RUNE_SYSTEM_REQ_TYPE_ALL_INFO = 0,				// 请求所有信息
		RUNE_SYSTEM_REQ_TYPE_BAG_ALL_INFO,				// 请求背包所有信息
		RUNE_SYSTEM_REQ_TYPE_RUNE_GRID_ALL_INFO,		// 请求符文槽所有信息
		RUNE_SYSTEM_REQ_TYPE_DISPOSE_ONE,				// 分解一个				p1 虚拟背包索引
		RUNE_SYSTEM_REQ_TYPE_COMPOSE,					// 合成					p1 索引1		p2 非零（索引1是背包索引);零（索引1是格子索引） p3 索引2  p4 非零（索引2是背包索引);零（索引2是格子索引）
		RUNE_SYSTEM_REQ_TYPE_SET_RUAN,					// 装备符文				p1 虚拟背包索引	p2 符文槽格子索引
		RUNE_SYSTEM_REQ_TYPE_XUNBAO_ONE,				// 寻宝一次
		RUNE_SYSTEM_REQ_TYPE_XUNBAO_TEN,				// 寻宝十次
		RUNE_SYSTEM_REQ_TYPE_UPLEVEL,					// 升级符文				p1 符文槽格子索引
		RUNE_SYSTEM_REQ_TYPE_CONVERT,					// 符文兑换
		RUNE_SYSTEM_REQ_TYPE_OTHER_INFO,				// 其他信息
		RUNE_SYSTEM_REQ_TYPE_AWAKEN,					// 符文格觉醒			p1 格子， p2觉醒类型
		RUNE_SYSTEM_REQ_TYPE_AWAKEN_CALC_REQ,			// 符文格觉醒重算战力
		RUNE_SYSTEM_REQ_TYPE_RAND_ZHILING_SLOT,			// 随机注灵槽
		RUNE_SYSTEM_REQ_TYPE_ZHULING,					// 注灵，参数1 符文格子index
		RUNE_SYSTEM_REQ_TYPE_ACTIVATE_BEST_RUNE,		//  激活终极符文
		RUNE_SYSTEM_REQ_TYPE_BUY_BEST_RUNE_ACTIVATE_CARD,			//  购买终极符文
		RUNE_SYSTEM_REQ_TYPE_GET_BEST_RUNE_ACTIVATE_CARD,			//  领取终极符文
		RUNE_SYSTEM_REQ_TYPE_BUY_RUNE_SMALL_TARGET_TITLE_CARD,		//  购买符文小目标称号卡
		RUNE_SYSTEM_REQ_TYPE_GET_RUNE_SMALL_TARGET_TITLE_CARD,		//  免费领取符文小目标称号卡（达到条件）
	};

	class CSRuneSystemReq
	{
	public:
		CSRuneSystemReq();
		MessageHeader header;

		int req_type;
		short param1;
		short param2;
		short param3;
		short param4;
	};

	class CSRuneSystemDisposeOneKey
	{
	public:
		CSRuneSystemDisposeOneKey();
		MessageHeader header;

		int list_count;
		short dispose_list[RUNE_SYSTEM_BAG_MAX_GRIDS];	
	};

	enum RUNE_SYSTEM_INFO_TYPE
	{
		RUNE_SYSTEM_INFO_TYPE_INVAILD = 0,
		RUNE_SYSTEM_INFO_TYPE_ALL_BAG_INFO,				// 背包全部信息
		RUNE_SYSTEM_INFO_TYPE_RUNE_XUNBAO_INFO,			// 符文寻宝信息
		RUNE_SYSTEM_INFO_TYPE_OPEN_BOX_INFO,			// 打开符文宝箱
		RUNE_SYSTEM_INFO_TYPE_CONVERT_INFO,				// 符文兑换信息
	};

	struct RuneSystemUnit
	{
		RuneSystemUnit() : quanlity(-1), type(-1), level(0), index(-1) {}

		char quanlity;
		char type;
		short level;
		int index;
	};

	class SCRuneSystemBagInfo
	{
	public:
		SCRuneSystemBagInfo();
		MessageHeader header;

		int info_type;
		int jinghua_box_magic_crystal;
		int count;
		RuneSystemUnit bag_list[RUNE_SYSTEM_BAG_MAX_GRIDS];
	};

	class SCRuneSystemRuneGridInfo
	{
	public:
		SCRuneSystemRuneGridInfo();
		MessageHeader header;

		RuneParam rune_grid[RUNE_SYSTEM_SLOT_MAX_NUM];
		RuneAwakenParm rune_grid_awaken[RUNE_SYSTEM_SLOT_MAX_NUM];
	};

	class SCRuneSystemRuneGridAwakenInfo		// 6991
	{
	public:
		SCRuneSystemRuneGridAwakenInfo();
		MessageHeader header;

		short awaken_seq;			// 觉醒索引
		short is_need_recalc;		// 是否需要发起重算属性
	};

	class SCRuneSystemOtherInfo
	{
	public:
		SCRuneSystemOtherInfo();
		MessageHeader header;

		int pass_layer;
		long long rune_jinghua;
		int rune_suipian;
		int magic_crystal;
		char suipian[RUNE_SYSTEM_XUNBAO_RUNE_MAX_COUNT];
		short reserve_sh;
		
		unsigned int next_free_xunbao_timestamp;
		unsigned short rune_slot_open_flag;
		char free_xunbao_times;
		char is_new_player;
		int rune_awaken_times;

		unsigned  int  best_rune_open_timestamp;	//  终极符文功能开启时间戳	
	};

	class CSRuneTowerFetchTime
	{
	public:
		CSRuneTowerFetchTime();
		MessageHeader header;
	};

	class SCRuneTowerInfo
	{
	public:
		SCRuneTowerInfo();
		MessageHeader header;

		int pass_layer;
		int fb_today_layer;
		int offline_time;
		long long add_exp;
		int add_jinghua;
		int add_equip_blue;
		int add_equip_purple;
		int add_equip_orange;
		int fetch_time_count;
	};

	class SCRuneTowerFbInfo
	{
	public:
		SCRuneTowerFbInfo();
		MessageHeader header;

		char is_finish;
		char is_pass;
		char is_boss_scene;
		char reserved;
		int layer;
		int kill_monster_num;
		int buff_time;
		long long add_exp;
		int add_jinghua;
		int add_equip_blue;
		int add_equip_purple;
		int add_equip_orange;
		int monster_pos_index;
		unsigned int boss_end_time;

		struct ItemInfo
		{
			ItemID item_id;
			short num;
		};
		static const int ITEM_MAX = 5;

		int boss_drop_item_count;
		ItemInfo boss_drop_item_list[ITEM_MAX];
	};

	class SCRuneTowerOfflineInfo
	{
	public:
		SCRuneTowerOfflineInfo();
		MessageHeader header;

		int fb_offline_time;
		int guaji_time;
		int kill_monster_num;
		int old_level;
		int new_level;
		long long add_exp;
		int add_jinghua;
		int add_equip_blue;
		int add_equip_purple;
		int add_equip_orange;
		int add_mojing;
		int recycl_equip_blue;
		int recycl_equip_purple;
		int recycl_equip_orange;
	};

	class SCRuneSystemComposeInfo
	{
	public:
		SCRuneSystemComposeInfo();
		MessageHeader header;
	};

	class CSRuneTowerAutoFb
	{
	public:
		CSRuneTowerAutoFb();
		MessageHeader header;
	};

	class SCRuneTowerAutoReward
	{
	public:
		SCRuneTowerAutoReward();
		MessageHeader header;

		static const int MAX_REWARD_COUNT = 60;
		struct RewardItem
		{
			RewardItem() : item_id(0), num(0) {}
			ItemID item_id;
			short num;
		};

		int reward_jinghua;
		int item_count;
		RewardItem item_list[MAX_REWARD_COUNT];
	};

	// 符文注灵
	class SCRuneSystemZhulingRandResultInfo			// 8442
	{
	public:
		SCRuneSystemZhulingRandResultInfo();
		MessageHeader header;

		int index;
		int zhuling_slot_bless;
	};

	class SCRuneSystemZhulingAllInfo			// 8443
	{
	public:
		SCRuneSystemZhulingAllInfo();
		MessageHeader header;

		int zhuling_slot_bless;
		RuneZhuLingParam run_zhuling_list[RUNE_SYSTEM_SLOT_MAX_NUM];
	};

	class SCRuneSystemXunBaoResult			// 符文寻宝结果 8444
	{
	public:
		SCRuneSystemXunBaoResult();
		MessageHeader header;

		struct ItemInfo
		{
			unsigned short item_id;
			short num;
		};

		int jinghua_box_magic_crystal;		// 魔晶
		int item_count;						// 物品个数
		ItemInfo item_list[RUNE_SYSTEM_XUNBAO_TIMES_MAX];		//物品列表
	};
	class  SCRuneSystemBestRuneInfo
	{
	public:
		SCRuneSystemBestRuneInfo();
		MessageHeader  header;

		unsigned char best_rune_is_activated;			//  终极符文是否已经激活
		unsigned char best_rune_can_activated;			//  是否可以领取激活卡
		short best_rune_activate_card_is_got;			//	终极符文激活卡是否已领取  

		unsigned char rune_small_target_title_card_is_activated;	//  符文小目标是否已经激活称号卡
		unsigned char rune_small_target_title_card_can_get;			//  符文小目标是否可以领取称号卡
		short rune_small_target_title_card_is_got;					//	符文小目标称号卡是否已领取  
	};
}

#pragma pack(pop)
#endif
