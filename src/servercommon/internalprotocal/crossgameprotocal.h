#ifndef __CROSS_GAME_PROTOCAL_H__
#define __CROSS_GAME_PROTOCAL_H__

#include "servercommon/serverdef.h"
#include "servercommon/rankdef.hpp"
#include "servercommon/crossdef.hpp"
#include "servercommon/struct/roleallparam.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace crossgameprotocal
{
	enum _MsgType
	{
		MT_INVALID,

		MT_CROSS_GAME_BEGIN = 29000,
		MT_CROSS_GAME_SYNC_CROSS_USER,					// 同步已跨服角色名单到原服
		MT_GAME_CROSS_START_CROSS_REQ,					// 开始跨服请求
		MT_GAME_CROSS_REGISTER_GAME_SERVER,				// 注册gameserver
		MT_CROSS_GAME_SAVE_CROSS_ROLE_INFO,				// 保存跨服角色信息
		MT_GAME_CROSS_SAVE_CROSS_ROLE_RET,				// 保存跨服角色信息返回
		MT_CROSS_GAME_START_CROSS_ACK,					// 开始跨服回应
		MT_CROSS_GAME_USER_MSG,							// cross给用户发消息 Protocol
		MT_CROSS_GAME_ALL_USER_MSG,						// cross给所有用户发消息 Protocol
		MT_GAME_CROSS_USER_MSG,							// 用户发消息到cross Protocol
		MT_GAME_CROSS_USER_LOGIN,						// 通知cross角色已登录到隐藏服
		MT_GAME_CROSS_USER_LOGOUT,						// 通知cross角色退出隐藏服
		MT_GAME_CROSS_KICK_CROSS_USER,					// game请求cross踢掉跨服角色
		MT_GAME_CROSS_TRANSFER_TO_GAME,					// game通过cross转发给其它game

		MT_CROSS_GAME_SYNC_CROSS_ACTIVITY_STATUS,		// 同步跨服活动状态
		MT_CROSS_GAME_XIULUOTA_GOTO_SCENE,				// 通知进入修罗塔场景
		MT_GAME_CROSS_ACTIVITY_FORCE_NEXTSTATE,			// 强制活动进入下一状态
		MT_GAME_CROSS_SYNC_XIULUOTOWER_RESULT,			// 同步修罗塔结果
		MT_CROSS_GAME_SYNC_XIULUOTOWER_USER_RESULT,		// 同步修罗塔结果
		MT_GAME_CROSS_SYNC_XIULUOTOWER_INFO,			// 同步修罗塔信息
		MT_CROSS_GAME_CROSS_SYNC_XIULUOTOWER_INFO,		// 同步修罗塔信息
		MT_GAME_CROSS_SYNC_DROP_INFO,					// 同步修罗塔掉落信息

		MT_CROSS_GAME_KILL_USER,						// cross请求game踢人
		MT_CROSS_GAME_HELLO,							// cross到game的心跳包
		MT_GAME_CROSS_SYNC_CROSS_PERSON_RANK_INFO,		// 同步个人排行榜信息到跨服
		MT_GAME_CROSS_QUERY_ROLE_INFO_REQUEST,			// 查询跨服角色信息请求 use locate game->cross
		MT_CROSS_GAME_GET_ROLE_INFO_REQUEST,			// 查询跨服角色信息请求 cross->target locate gameworld
		MT_GAME_CROSS_USER_PROTOCAL_TRANSFER_TO_GAME,	// 用户协议内容从game到cross到game中转请求
		MT_CROSS_GAME_SYNC_CROSS_PERSON_RANK_TITLE_INFO, // 同步跨服排行榜称号信息
		MT_CROSS_GAME_UPDATE_CROSS_RECORD,				// 更新玩家跨服记录
		MT_CROSS_GAME_SYNC_ROLE_DATA,					// 同步保存玩家数据回原服
		MT_CROSS_GAME_CHANNEL_CHAT,						// 跨服玩家聊天同步回原服
		MT_CROSS_GAME_RANK_INFO_REQ,					// 跨服玩家查看原服排行榜
		MT_GAME_CROSS_RANK_INFO_ACK,					// 跨服玩家查看原服排行榜返回
		MT_GAME_CROSS_SEND_MAIL_TO_USER,				// 跨服发邮件回原服给玩家
		MT_CROSS_GAME_SEND_MAIL_TO_USER,				// 跨服发邮件回原服给玩家
		MT_GAME_CROSS_GM_ADD_WEEK,						// gm命令跨周

		MT_HIDDEN_SYNC_TO_GAME,							// 隐藏服同步到游戏服
		MT_CROSS_GAME_SYNC_WORLD_STATUS_INFO,			// 跨服将各个worldstatus同步到隐藏服
		MT_GAME_CROSS_FORBID_TALK,						// 禁言(origin->cross)
		MT_CROSS_GAME_FORBID_TALK,						// 禁言（cross->hidden）
		MT_CROSS_GAME_SINGLE_CHAT,						// 跨服玩家私聊同步回原服

		/////////////////////////////////////////////  跨服1v1 /////////////////////////////////////////////
		MT_CROSS_GAME_1V1_GOTO_SCENE,					// 跨服1V1进入场景
		MT_CROSS_GAME_1V1_SYNC_MATCH_INFO,				// 同步跨服1v1信息到隐藏游戏服

		MT_GAME_CROSS_1V1_MATCH_REQ,					// 游戏服跨服1v1请求匹配
		MT_GAME_CROSS_1V1_FIGHT_RESULT,					// 同步跨服1v1比赛结果到跨服
		MT_GAME_CROSS_1V1_CANCEL_MATCH_REQ,				// 游戏服跨服1v1取消匹配请求

		/////////////////////////////////////////////  跨服3v3 /////////////////////////////////////////////
		MT_CROSS_MULTIUSER_CHALLENGE_MATCHING_REQ,		// 跨服3V3请求匹配
		MT_CROSS_MULTIUSER_CHALLENGE_MATCHING_CANCEL,	// 取消跨服3V3匹配
		MT_CROSS_MULTIUSER_CHALLENGE_START_MATCH,		// 跨服3V3开始一场比赛
		MT_GAMECROSS_CROSS_MULTIUSER_CHALLENGE_MATCH_RESULT,	// 跨服3V3比赛结果
		MT_GAME_CROSS_MULTIUSER_CHALLENGE_RANK_LIST, // 跨服3V3同步排行榜信息
		MT_CROSS_GAME_MULTIUSER_CHALLENGE_SCORE_RANK_REWARD, // 跨服3V3全服积分榜奖励

		MT_SYNC_CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE,	// 跨服3V3同步匹配状态
		MT_CROSS_GAME_MULTIUSER_CHALLENGE_GOTO_SCENE,			// 通知进入跨服3V3比赛场景

		MT_CROSS_GAME_RANK_WEEK_REWARD_COMMAND,			// 跨服排行每周奖励

		/////////////////////////////////////////////  跨服团战 /////////////////////////////////////////////
		MT_CROSS_GAME_TUANZHAN_GOTO_SCENE,				// 进入场景
		MT_GAME_CROSS_TUANZHAN_SYNC_FIGHT_RESULT,		// 团战结果信息传到cross

		//////////////////////////////////////////// 跨服牧场 ///////////////////////////////////////////////
		MT_CROSS_GAME_CROSS_ACTIVITY_GOTO_SCENE,        // 跨服进入场景(统一进入跨服场景协议)
		MT_GAME_CROSS_PASTURE_INFO_SYNC,				// 跨服农场玩家信息同步回原服

		/////////////////////////////////////////////  跨服BOSS /////////////////////////////////////////////
		MT_GAME_CROSS_BOSS_SYNC_PLAYER_INFO,			// 跨服boss个人信息传到cross（传回原服）
		MT_GAME_GAME_BOSS_CREATE_BOSS_BROADCAST,		// 跨服boss通知原服有boss生成（隐藏服->原服）
		MT_GAME_GAME_BOSS_INFO_REQ,						// 跨服boss信息查询（原服->隐藏服）

		/////////////////////////////////////////////  跨服通用信息 /////////////////////////////////////////////
		MT_GAME_CROSS_COMMON_INFO_SYNC,					// 跨服元宝信息同步
		MT_GAME_CROSS_COMMON_OPEAR_REQ_CS,				// 跨服统一请求协议

		/////////////////////////////////////////////  跨服组队 ////////////////////////////////////////////////
		MT_SYNC_CROSS_TEAM_FB_USER_INFO,				// 同步跨服组队用户信息（跨服->隐藏服）
		MT_CROSS_TEAM_FB_USER_OPTION_INFO,				// 跨服组队用户操作（原服->跨服）
		MT_CROSS_TEAM_FB_ROOM_OPTION_INFO,				// 跨服组队房间操作（原服->跨服）
		
		/////////////////////////////////////////////  跨服帮派战 ////////////////////////////////////////////////												/////////////////////////////////////////////  跨服仙盟战 /////////////////////////////////////////////
		MT_GAME_CROSS_GUILD_BATTLE_INFO_SYNC,			// 同步跨服帮派战信息。 隐藏服到跨服
		MT_GAME_CROSS_GUILD_BATTLE_SYNC_DROP_INFO,		// 同步跨服帮派战掉落信息
		MT_CROSS_GAME_GUILD_BATTLE_INFO_SYNC,			// 同步跨服帮派战信息。 隐藏服到原服
		MT_GAME_CROSS_GUILD_BATTLE_RANK_LOG_SYNC,		// 同步跨服帮派战排名结果到跨服保存（隐藏服 -> 跨服）
		MT_GAME_CROSS_GET_GUILD_BATTLE_RANK_LOG_REQ,	// 请求获取跨服帮派站排名结果的数据（游戏服 -> 跨服）
		MT_CROSS_GAME_GET_GUILD_BATTLE_RANK_LOG_RESP,	// 请求获取跨服帮派站排名结果的数据（跨服 -> 游戏服）
		MT_CROSS_GAME_GET_GUILD_BATTLE_BOSS_INFO_REQ,	// 请求获取跨服帮派站boss信息（跨服 -> 游戏服）
		MT_CROSS_GAME_GET_GUILD_BATTLE_MONSTER_INFO_REQ,// 请求获取跨服帮派站精英怪信息（跨服 -> 游戏服）
		MT_CROSS_GAME_GUILD_BATTLE_SPECIAL_TIME_NOTICE ,// 三倍积分时间提醒(跨服->游戏服)

		/////////////////////////////////////////////  跨服天将boss ////////////////////////////////////////////////	
		MT_CROSS_GAME_CROSS_TIANJIANG_BOSS_INFO_SYNC,	// 同步跨服天将boss状态信息
		MT_GAME_CROSS_SYNC_TIANJIANG_BOSS_STATUS_INFO_REQ,	// 获取跨服天将boss状态信息请求

		/////////////////////////////////////////////  跨服神武boss ////////////////////////////////////////////////	
		MT_CROSS_GAME_CROSS_SHENWU_BOSS_INFO_SYNC,		// 同步跨服神武boss状态信息
		MT_GAME_CROSS_SYNC_SHENWU_BOSS_STATUS_INFO_REQ,		// 获取跨服神武boss状态信息请求
		MT_CROSS_GAME_CROSS_SHENWU_BOSS_ENTER_NOTICE,	// 神武boss可进入场景提醒

		/////////////////////////////////////////////  跨服普通boss ////////////////////////////////////////////////	
		MT_CROSS_GAME_CROSS_COMMON_BOSS_INFO_CHANGE,	// 跨服普通boss信息变更
		MT_CROSS_GAME_CROSS_COMMON_BOSS_SYNC_INFO_REQ,	// 跨服普通boss信息同步请求
		MT_CROSS_GAME_CROSS_COMMON_BOSS_SYNC_INFO,		// 跨服普通boss信息同步

		/////////////////////////////////////////////  跨服挖矿大赛 /////////////////////////////////////////////
		MT_GAME_CROSS_MINING_INFO_SYNC,					// 同步跨服挖矿信息（隐藏服 -> 跨服）
		MT_CROSS_GAME_MINING_INFO_SYNC,					// 同步跨服挖矿信息（跨服 -> 本服）

		/////////////////////////////////////////////  以下暂时未用到  ///////////////////////////////////////////////////////////
		MT_GAMECROSS_CROSS_CHALLENGE_MATCH_RESULT,		// 跨服争霸一场比赛结果上传到cross
		MT_CROSSGAME_CROSS_CHALLENGE_START_MATCH,		// 跨服争霸开始一场比赛
		MT_GAMECROSS_GM_CMD,							// 游戏服发给cross的GM命令
		MT_GAMECROSS_SYNC_CHALLENGE_PARAM,				// 游戏服同步战斗数据到cross
		MT_CROSS_TEAMRACE_MATCHING_REQ,					// 跨服组队竞速请求匹配
		MT_CROSS_TEAMRACE_MATCHING_CANCEL,				// 取消跨服组队竞速匹配
		MT_CROSS_TEAMRACE_START_MATCH,					// 跨服组队竞速开始一场比赛
		MT_CROSS_TEAMRACE_MATCH_RESULT,					// 跨服组队竞速比赛结果

		/////////////////////////////////////////// 跨服随机 ////////////////////////////////////////////////////////////////////
		MT_CROSS_GAME_SYNC_CROSS_RAND_ACTIVITY_DATA,	// 同步跨服随机活动数据（跨服->原服）
		MT_GAME_CROSS_SYNC_CROSS_RAND_ACTIVITY_DATA,	// 同步跨服随机活动数据（原服->跨服）


		/////////////////////////////////////////////  跨服钓鱼 /////////////////////////////////////////////
		MT_GAME_CROSS_FISHING_INFO_SYNC,				// 同步跨服钓鱼信息（隐藏服 -> 跨服）
		MT_CROSS_GAME_FISHING_INFO_SYNC,				// 同步跨服钓鱼信息（跨服 -> 本服）
 	};

	struct MessageHeader
	{
		MessageHeader(): msg_type(MT_INVALID) {}
		MessageHeader(int _msg_type): msg_type(_msg_type) {}
		int	msg_type;
	};

	struct CrossGameSyncCrossUser
	{
		CrossGameSyncCrossUser() : header(MT_CROSS_GAME_SYNC_CROSS_USER) {}
		MessageHeader	header;

		enum 
		{
			SYNC_CROSS_USER_INIT = 0,
			SYNC_CROSS_USER_ADD,
			SYNC_CROSS_USER_REMOVE,
		};

		static const int MAX_IN_CROSS_USER_NUM = 2048;

		struct CrossUserItem
		{
			int			uid;
			int			cross_activity_type;
		};

		int				sync_type;
		int				count;
		CrossUserItem	in_cross_user_list[MAX_IN_CROSS_USER_NUM];
	};

	struct GameCrossStartCrossReq
	{
		GameCrossStartCrossReq() : header(MT_GAME_CROSS_START_CROSS_REQ) {}
		MessageHeader	header;

		static const int MAX_ROLE_CROSS_PARAM_DATA_LEN = 4 * 1024 * 1024;

		int				is_force;
		int				cross_activity_type;
		int				plat_type;
		PlatName		pname;
		int				uid;
		int				role_cross_param_data_len;
		char			role_cross_param_data[MAX_ROLE_CROSS_PARAM_DATA_LEN];
	};

	struct GameCrossRegisterGameServer
	{
		GameCrossRegisterGameServer() : header(MT_GAME_CROSS_REGISTER_GAME_SERVER) {}
		MessageHeader		header;

		static const int MAX_SERVER_ID_NUM = 512;

		int					cross_protocal_ver;
		int					plat_type;
		unsigned int		server_start_time;
		UInt32				role_all_param_size;
		UInt32				server_version;

		int					count;
		int					server_id_list[MAX_SERVER_ID_NUM];
	};

	struct CrossGameWorldStatusInfo
	{
		CrossGameWorldStatusInfo() : header(MT_CROSS_GAME_SYNC_WORLD_STATUS_INFO) {}
		MessageHeader header;

		static const int MAX_SERVER_ID_NUM = 512;

		struct WorldStatusInfo
		{
			int plat_type;
			int server_id;
			int opengame_day;
		};

		int count;
		WorldStatusInfo world_status_list[MAX_SERVER_ID_NUM];
	};

	struct CrossGameSaveCrossRoleInfo
	{
		CrossGameSaveCrossRoleInfo() : header(MT_CROSS_GAME_SAVE_CROSS_ROLE_INFO) {}
		MessageHeader		header;

		static const int MAX_ROLE_CROSS_PARAM_DATA_LEN = 4 * 1024 * 1024;

		int				cross_activity_type;
		int				original_plat_type;
		int				original_uid;
		GameName		original_username;
		PlatName		pname;
		int				role_cross_param_data_len;
		char			role_cross_param_data[MAX_ROLE_CROSS_PARAM_DATA_LEN];
	};

	struct GameCrossSaveCrossRoleRet
	{
		GameCrossSaveCrossRoleRet() : header(MT_GAME_CROSS_SAVE_CROSS_ROLE_RET) {}
		MessageHeader	header;

		int				result;

		int				cross_activity_type;
		int				original_plat_type;
		int				original_uid;
		GameName		original_username;

		PlatName		pname;
		int				uid;

		char			login_server_ip[64];
		int				login_server_port;
		unsigned int	login_time;
		LoginStr		login_str;
		char			anti_wallow;
		char			reserved1;
		short			server;
	};

	struct CrossGameStartCrossAck
	{
		CrossGameStartCrossAck() : header(MT_CROSS_GAME_START_CROSS_ACK) {}
		MessageHeader	header;

		int				result;
		int				original_uid;
		int				cross_activity_type;
		char			login_server_ip[64];
		int				login_server_port;
		PlatName		pname;
		unsigned int	login_time;
		LoginStr		login_str;
		char			anti_wallow;
		char			reserved1;
		short			server;
	};

	struct CrossGameUserMsg
	{
		CrossGameUserMsg() : header(MT_CROSS_GAME_USER_MSG) {}
		MessageHeader		header;

		int					uid;
		// 后面紧跟 Protocol 协议内容
	};

	struct CrossGameAllUserMsg
	{
		CrossGameAllUserMsg() : header(MT_CROSS_GAME_ALL_USER_MSG) {}
		MessageHeader		header;

		int					cross_activity_type;
		// 后面紧跟 Protocol 协议内容
	};

	struct GameCrossUserMsg
	{
		GameCrossUserMsg() : header(MT_GAME_CROSS_USER_MSG) {}
		MessageHeader		header;

		long long			uuid;
		int					merge_server_id;
		// 后面紧跟 Protocol 协议内容
	};

	struct GameCrossUserLogin
	{
		GameCrossUserLogin() : header(MT_GAME_CROSS_USER_LOGIN) {}
		MessageHeader	header;

		int				uid;

		int				original_plat_type;
		int				original_uid;
		GameName		original_user_name;
	};

	struct GameCrossUserLogout
	{
		GameCrossUserLogout() : header(MT_GAME_CROSS_USER_LOGOUT) {}
		MessageHeader	header;

		int				uid;
	};

	struct GameCrossKickCrossUser
	{
		GameCrossKickCrossUser() : header(MT_GAME_CROSS_KICK_CROSS_USER) {}
		MessageHeader	header;

		long long		bekick_original_uuid;
	};

	enum CROSS_TRANSFER_TYPE
	{
		CROSS_TRANSFER_TYPE_HIDDEN,			// 转到隐藏服
		CROSS_TRANSFER_TYPE_COMMON,			// 转到普通服
		CROSS_TRANSFER_TYPE_ALL,			// 转到所有服
		CROSS_TRANSFER_TYPE_OTHER,			// 转到其它服
		CROSS_TRANSFER_TYPE_BY_UUID,		// 转到指定服
		CROSS_TRANSFER_TYPE_BY_GLOBAL_NETID,// 转到指定服--global_netid
	};
	struct GameCrossRransferToGame
	{
		GameCrossRransferToGame() : header(MT_GAME_CROSS_TRANSFER_TO_GAME) {}
		MessageHeader	header;

		int				length;
		int				transfer_type;
		long long		param;
	};
	
	struct CrossGameSyncActivityStatus
	{
		CrossGameSyncActivityStatus() : header(MT_CROSS_GAME_SYNC_CROSS_ACTIVITY_STATUS) {}
		MessageHeader	header;

		int				cross_activity_type;
		int				activity_status;
		unsigned int	status_begin_time;
		unsigned int	status_end_time;
		int				activity_special_param;
		unsigned int	cross_now_scecond;
	};

	struct CrossGameXiuluotaGotoScene
	{
		CrossGameXiuluotaGotoScene() : header(MT_CROSS_GAME_XIULUOTA_GOTO_SCENE) {}
		MessageHeader	header;

		int cross_uid;
	};

	struct GameCrossActivityForceNextState
	{
		GameCrossActivityForceNextState() : header(MT_GAME_CROSS_ACTIVITY_FORCE_NEXTSTATE) {}
		MessageHeader	header;

		int activity_type;
	};

	static const int XIULUO_TOWER_USER_RESULT_MAX = 1024;
	struct GameCrossSyncXiuluoTowerResult
	{
		GameCrossSyncXiuluoTowerResult() : header(MT_GAME_CROSS_SYNC_XIULUOTOWER_RESULT) {}
		MessageHeader	header;

		struct UserResult
		{
			long long uuid;
			char max_layer;
			char rank_pos;
			short kill_role_count;
			short kill_boss_count;
			short user_level;
			int reward_cross_honor;
		};

		int user_result_count;
		UserResult user_result_list[XIULUO_TOWER_USER_RESULT_MAX];
	};

	struct CrossGameSyncXiuluoTowerUserResult
	{
		CrossGameSyncXiuluoTowerUserResult() : header(MT_CROSS_GAME_SYNC_XIULUOTOWER_USER_RESULT) {}
		MessageHeader	header;

		long long		uuid;
		char			max_layer;
		char			rank_pos;
		short			kill_role_count;
		short			kill_boss_count;
		short			user_level;
		int				reward_cross_honor;
	};

	enum XIULUOTOWER_INFO_TYPE
	{
		XIULUOTOWER_INFO_TYPE_BUFF = 0,					// BUFF奖励邮件
		XIULUOTOWER_INFO_TYPE_FIRST,					// 首通邮件
	};

	struct GameCrossSyncXiuluoTowerInfo
	{
		GameCrossSyncXiuluoTowerInfo() : header(MT_GAME_CROSS_SYNC_XIULUOTOWER_INFO) {}
		MessageHeader	header;

		long long	uuid;
		int			type;
		int			param;
	};

	struct CrossGameCrossSyncXiuluoTowerInfo
	{
		CrossGameCrossSyncXiuluoTowerInfo() : header(MT_CROSS_GAME_CROSS_SYNC_XIULUOTOWER_INFO) {}
		MessageHeader	header;

		long long	uuid;
		int			type;
		int			param;
	};

	struct GameCrossSyncXiuluoTowerDropInfo
	{
		GameCrossSyncXiuluoTowerDropInfo() : header(MT_GAME_CROSS_SYNC_DROP_INFO) {}
		MessageHeader header;

		long long uuid;
		int log_type;
		GameName name;
		unsigned int timestamp;
		unsigned short item_id;
		short item_num;
	};

	struct GameCrossSyncGuildBattleDropInfo
	{
		GameCrossSyncGuildBattleDropInfo() : header(MT_GAME_CROSS_GUILD_BATTLE_SYNC_DROP_INFO) {}
		MessageHeader header;

		long long uuid;
		int log_type;
		GameName name;
		unsigned int timestamp;
		unsigned short item_id;
		short item_num;
	};

	struct CrossGameKickUser
	{
		CrossGameKickUser() : header(MT_CROSS_GAME_KILL_USER) {}
		MessageHeader	header;

		int				bekick_uid;
	};

	static const int SYNC_CROSS_PERSON_RANK_INFO_SIZE = 1024;

	struct GameCrossSyncCrossPersonRankInfo
	{
		GameCrossSyncCrossPersonRankInfo() : header(MT_GAME_CROSS_SYNC_CROSS_PERSON_RANK_INFO) {}
		MessageHeader	header;

		int plat_type;
		int role_id;
		GameName name;
		int level;
		char prof;
		char sex;
		char camp;
		char reserved;
		long long exp;
		// RoleAppearance appearance;

		struct SyncCrossPersonRankInfoItem
		{
			int rank_type;
			long long rank_value;
			int record_index;
			long long flexible_ll;
			GameName flexible_name;
		};

		void ResetItems()
		{
			item_count = 0;
			memset(items, 0, sizeof(items));
		}

		int item_count;
		SyncCrossPersonRankInfoItem items[SYNC_CROSS_PERSON_RANK_INFO_SIZE];
	};

	struct GameCrossQueryRoleInfoRequest
	{
		GameCrossQueryRoleInfoRequest() : header(MT_GAME_CROSS_QUERY_ROLE_INFO_REQUEST) {}
		MessageHeader	header;

		int target_plat_type;
		int target_uid;

		int request_plat_type;
		int request_uid;
	};

	struct CrossGameGetRoleInfoRequest
	{
		CrossGameGetRoleInfoRequest() : header(MT_CROSS_GAME_GET_ROLE_INFO_REQUEST) {}
		MessageHeader	header;

		int target_uid;
		int request_plat_type;
		int request_uid;
	};

	struct GameCrossUserProtocalTransferToGame
	{
		GameCrossUserProtocalTransferToGame() : header(MT_GAME_CROSS_USER_PROTOCAL_TRANSFER_TO_GAME) {}
		MessageHeader		header;

		long long			uuid;
		int					protocal_len;

		// 后面紧跟 Protocol 协议内容
	};

	struct CrossGameHello
	{
		CrossGameHello() : header(MT_CROSS_GAME_HELLO) {}
		MessageHeader	header;
	};

	struct CrossGameSyncCrossPersonRankTitleInfo
	{
		CrossGameSyncCrossPersonRankTitleInfo() : header(MT_CROSS_GAME_SYNC_CROSS_PERSON_RANK_TITLE_INFO) {}
		MessageHeader header;

		int rank_type;
		int uuid_count;
		long long rank_title_user_uuid_list[CROSS_PERSON_RANK_MAX_SIZE];
	};

	struct CrossGameUpdateCrossRecord
	{
		CrossGameUpdateCrossRecord() : header(MT_CROSS_GAME_UPDATE_CROSS_RECORD) {}
		MessageHeader	header;

		enum
		{
			UPDATE_CROSS_RECORD_INVALID = 0,
			UPDATE_CROSS_RECORD_CROSS_1V1,
			UPDATE_CROSS_RECORD_CROSS_MULTIUSER_CHALLENGE,
			UPDATE_CROSS_RECORD_CROSS_TUANZHAN,
			UPDATE_CROSS_RECORD_CROSS_PASTURE,
			UPDATE_CROSS_RECORD_CROSS_BOSS,
			UPDATE_CROSS_RECORD_CROSS_COMMON,

			UPDATE_CROSS_RECORD_MAX
		};

		static const int CROSS_RECORD_PARAM_MAX = 16;

		int				uid;
		int				update_cross_record_type;
		int				record_param_list[CROSS_RECORD_PARAM_MAX];
		RoleAppearance	appearance;
	};

	struct CrossGameSyncRoleData
	{
		CrossGameSyncRoleData() : header(MT_CROSS_GAME_SYNC_ROLE_DATA) {}
		MessageHeader header;

		int				is_logout;
		long long		uuid;
		RoleAllParam	role_all_param;
	};

	struct CrossGameChannelChat
	{
		CrossGameChannelChat() : header(MT_CROSS_GAME_CHANNEL_CHAT) {}
		MessageHeader header;

		long long		uuid;
		short			channel_type;
		short			role_camp;
		int				guild_id;
		int				protocal_len;

		// 后面紧跟 Protocol 协议内容
	};

	struct HiddenServerSyncToCommonServer
	{
		HiddenServerSyncToCommonServer() : header(MT_HIDDEN_SYNC_TO_GAME) {}

		MessageHeader header;
		
		long long uuid;					// uuid为零则发送到所有gameworld, uuid不为零时，is_to_all为true发到uuid所在服的全部玩家，否则发到uuid
		int is_to_all;
	};

	// 跨服中私聊同步回原服
	struct CrossGameSingleChat
	{
		CrossGameSingleChat() : header(MT_CROSS_GAME_SINGLE_CHAT) {}
		MessageHeader header;

		int to_uid;
	};

	struct CrossGameRankInfoReq
	{
		CrossGameRankInfoReq() : header(MT_CROSS_GAME_RANK_INFO_REQ) {}
		MessageHeader header;

		long long		uuid;
		short			is_personal_rank;
		short			is_personal_rank_top_user;
		int				rank_type;
	};

	struct GameCrossRankInfoAck
	{
		GameCrossRankInfoAck() : header(MT_GAME_CROSS_RANK_INFO_ACK) {}
		MessageHeader header;

		long long		uuid;

		// 后面紧跟 Protocol 协议内容
	};

	////////////////////////////////////跨服邮件//////////////////////////////////////
	struct GameCrossSendMailToUser
	{
	public:
		GameCrossSendMailToUser() : header(MT_GAME_CROSS_SEND_MAIL_TO_USER) {}
		MessageHeader header;

		long long unique_user_id;
		MailContentParam contentparam;
	};

	struct CrossGameSendMailToUser
	{
	public:
		CrossGameSendMailToUser() : header(MT_CROSS_GAME_SEND_MAIL_TO_USER) {}
		MessageHeader header;

		int user_id;
		MailContentParam contentparam;
	};

	////////////////////////////////////gm//////////////////////////////////////
	struct GameCrossGmAddWeek
	{
	public:
		GameCrossGmAddWeek() : header(MT_GAME_CROSS_GM_ADD_WEEK) {}
		MessageHeader header;
	};


	/////////////////////////////////////////////  跨服1v1 /////////////////////////////////////////////
	struct CrossGame1V1GotoScene
	{
		CrossGame1V1GotoScene() : header(MT_CROSS_GAME_1V1_GOTO_SCENE) {}
		MessageHeader header;

		long long uuid;
		UserID cross_uid;
		int left_hp;
		int dur_lose_count;
	};

	struct GameCrossActivity1V1MatchReq
	{
		GameCrossActivity1V1MatchReq() : header(MT_GAME_CROSS_1V1_MATCH_REQ) {}
		MessageHeader	header;

		long long		uuid;
		char			prof;
		char			sex;
		char			camp;
		char			max_dur_win_count;
		int				level;
		int				score;
		short			week_win_count;
		short			week_lose_count;
		short			day_win_count;
		short			day_lose_count;
		short			day_match_fail_count;
		char			dur_win_count;
		char			dur_lose_count;
		int				left_hp;
		int				max_hp;
		int				capability;
		GameName		name;
		RoleAppearance	appearance;
		char			xiazhu_seq;
		char			xiazhu_fetch_reward_flag;
		short			xiazhu_gold;

		int				match_score;
	};

	struct GameCrossActivity1V1CancelMatchReq
	{
		GameCrossActivity1V1CancelMatchReq() : header(MT_GAME_CROSS_1V1_CANCEL_MATCH_REQ) {}
		MessageHeader	header;

		long long		uuid;
	};

	struct CrossGameSyncCross1v1MatchInfo
	{
	public:
		CrossGameSyncCross1v1MatchInfo() : header(MT_CROSS_GAME_1V1_SYNC_MATCH_INFO) {}
		MessageHeader header;

		static const int MAX_FIGHT_UNIT_COUNT = 2048;

		unsigned int m_next_match_left_time;
		int unit_count;
		CrossActivity1v1FightUnit fight_unit_list[MAX_FIGHT_UNIT_COUNT];
	};

	struct GameCrossCross1V1FightResult 
	{
	public:
		GameCrossCross1V1FightResult() : header(MT_GAME_CROSS_1V1_FIGHT_RESULT) {}
		MessageHeader header;

		long long uuid1;
		long long uuid2;
		short user1_is_win;
		short user2_is_win;
		int winner_left_hp;
	};

	struct GameCrossCrossMuliuserChallengeMatchingReq
	{
		GameCrossCrossMuliuserChallengeMatchingReq() : header(MT_CROSS_MULTIUSER_CHALLENGE_MATCHING_REQ) {}
		MessageHeader	header;

		struct MatchingUserInfo
		{
			long long	uuid;
			GameName	user_name;
			char		camp;
			char		sex;
			char		prof;
			char		reserved;
			short		level;
			int			capability;
			int			challenge_score;
			int			challenge_exp;
			int			win_percent;
			int			challenge_level;
			int			match_total_count;
			int			match_win_count;
			int			mvp_count;
		};

		long long		req_uuid;
		int				count;
		MatchingUserInfo	user_info_list[CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT];
	};

	struct GameCrossCrossMuliuserChallengeMatchingCancel
	{
		GameCrossCrossMuliuserChallengeMatchingCancel() : header(MT_CROSS_MULTIUSER_CHALLENGE_MATCHING_CANCEL) {}
		MessageHeader	header;

		long long		uuid;
	};

	struct CrossGameCrossMultiuserChallengeStartMatch
	{
		CrossGameCrossMultiuserChallengeStartMatch() : header(MT_CROSS_MULTIUSER_CHALLENGE_START_MATCH) {}
		MessageHeader	header;

		struct MatchingUserInfo
		{
			long long	uuid;
			GameName	user_name;
			char		camp;
			char		sex;
			char		prof;
			char		select_skill_id;
			short		level;
			int			capability;
			int			challenge_score;
			int			challenge_exp;
			int			win_percent;
			int			challenge_level;
			int			match_total_count;
			int			match_win_count;
			int			mvp_count;
		};

		int				match_key;
		MatchingUserInfo	user_info_list[CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX];
	};

	struct GameCrossCrossMultiuserChallengeMatchResult
	{
		GameCrossCrossMultiuserChallengeMatchResult() : header(MT_GAMECROSS_CROSS_MULTIUSER_CHALLENGE_MATCH_RESULT) {}
		MessageHeader	header;

		struct SyncUserInfo
		{
			long long	uuid;
			GameName	user_name;
			short		level;
			char		prof;
			char		sex;
			int			challenge_score;
			int			challenge_exp;
			int			challenge_level;
			int			match_total_count;
			int			match_win_count;
			int			mvp_count;
			int			add_challenge_score;
			int			add_challenge_exp;
			int			is_mvp;
			int			add_honor;
		};

		int				match_key;
		int				win_side;
		SyncUserInfo 	sync_user_info_list[CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX];
	};

	static const int MAX_MULTIUSER_CHALLENGE_RANK_COUNT = 1024;

	struct GlobalCrossMultiuserChallengeRankList
	{
		GlobalCrossMultiuserChallengeRankList() : header(MT_GAME_CROSS_MULTIUSER_CHALLENGE_RANK_LIST) {}
		MessageHeader	header;

		struct RankInfo
		{
			int plat_type;
			int role_id;
			GameName name;
			short level;
			char sex;
			char prof;
			short match_total_count;
			short win_percent;
			int challenge_score;
			short challenge_level;
			short mvp_count;
			int capability;
		};

		int count;
		RankInfo rank_list[MAX_MULTIUSER_CHALLENGE_RANK_COUNT];
	};

	struct CrossGameMultiuserChallengeScoreRankReward
	{
		CrossGameMultiuserChallengeScoreRankReward() : header(MT_CROSS_GAME_MULTIUSER_CHALLENGE_SCORE_RANK_REWARD) {}
		MessageHeader	header;

		int				uid;
		int				rank_pos;
	};

	struct CrossGameMultiuserChallengeMatchingStateNotify
	{
		CrossGameMultiuserChallengeMatchingStateNotify() : header(MT_SYNC_CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE) {};
		MessageHeader		header;

		int					cross_uid;
		int					matching_state;
	};

	struct CrossGameMultiuserChallengeGotoScene
	{
		CrossGameMultiuserChallengeGotoScene() : header(MT_CROSS_GAME_MULTIUSER_CHALLENGE_GOTO_SCENE) {}
		MessageHeader		header;

		int					cross_uid;
		int					fb_key;
		int					side;
	};

	struct CrossGameRankWeekRewardCommand
	{
		CrossGameRankWeekRewardCommand() : header(MT_CROSS_GAME_RANK_WEEK_REWARD_COMMAND) {}
		MessageHeader header;

		struct Item
		{
			int plat_type;
			int uid;
			long long  rank_value;
		};

		int rank_type;
		int item_count;
		Item item_list[CROSS_RANK_WEEK_REWARD_MAX_ROLE_COUNT];
	};

	//=========================================== 跨服团战  ===========================================
	struct CrossGameTuanzhanGotoScene		// 29042
	{
		CrossGameTuanzhanGotoScene() : header(MT_CROSS_GAME_TUANZHAN_GOTO_SCENE) {}
		MessageHeader	header;

		int cross_uid;
	};

	struct GameCrossTuanzhanSyncFightResult		// 29043
	{
		GameCrossTuanzhanSyncFightResult() : header(MT_GAME_CROSS_TUANZHAN_SYNC_FIGHT_RESULT) {}
		MessageHeader	header;

		long long uuid;														// 全平台唯一ID
		unsigned int score;													// 获得积分
		short user_is_win;													// 是否胜利，0 失败， 1 胜利
		short side_rank;													// 所在阵营内排名
	};

	struct GameCrossCommonInfoSync
	{
	public:
		GameCrossCommonInfoSync() : header(MT_GAME_CROSS_COMMON_INFO_SYNC) {}
		MessageHeader header;

		long long uuid;

		int has_use_gold;												// 当前次跨服消耗的元宝（一般用于复活）
	};

	enum CROSS_COMMON_OPERA_REQ
	{
		CROSS_COMMON_OPERA_REQ_INVALID = 0,

		CROSS_COMMON_OPERA_REQ_CROSS_GUILDBATTLE_BOSS_INFO,					// 跨服组帮派战Boss信息

		CROSS_COMMON_OPERA_REQ_MAX
	};

	struct CSCrossCommonOperaReq
	{
	public:
		CSCrossCommonOperaReq() : header(MT_GAME_CROSS_COMMON_OPEAR_REQ_CS) {}
		MessageHeader	header;

		int req_type;
		int param_1;
		int param_2;
		long long param_3;
	};


	//============================================= 跨服牧场 =============================================

	struct CrossGameCrossActivityGotoScene // 跨服活动通知玩家进入指定活动对应的场景，之后统一用这个，不用每次都新加一模一样的协议
	{
		CrossGameCrossActivityGotoScene() : header(MT_CROSS_GAME_CROSS_ACTIVITY_GOTO_SCENE) {}
		MessageHeader	header;

		int cross_activity_type;
		int cross_uid;
	};

	struct GameCrossPastureInfoSync
	{
	public:
		GameCrossPastureInfoSync() : header(MT_GAME_CROSS_PASTURE_INFO_SYNC) {}
		MessageHeader header;

		long long uuid;
		int get_score;													// 当前次跨服获得积分
		int get_score_times;											// 当前次跨服获取积分的次数
	};

	//============================================= 跨服BOSS =============================================
	struct GameCrossBossSyncPlayerInfo
	{
		GameCrossBossSyncPlayerInfo() : header(MT_GAME_CROSS_BOSS_SYNC_PLAYER_INFO) {}
		MessageHeader	header;

		long long uuid;														// 全平台唯一ID

		int score;															// 获得的积分
		short cur_use_relive_times;											// 剩余复活次数
		short reserve_sh;
		int honor;															// 获得的荣耀
		int elite_honor;													// 获得的精英荣耀
	};

	struct GameGameBossCreateBossBroadcast
	{
		GameGameBossCreateBossBroadcast() : header(MT_GAME_GAME_BOSS_CREATE_BOSS_BROADCAST) {}
		MessageHeader	header;
	};

	struct GameGameBossInfoReq
	{
		GameGameBossInfoReq() : header(MT_GAME_GAME_BOSS_INFO_REQ) {}
		MessageHeader	header;

		long long uuid;
	};

	/////////////////////////////////////////////  跨服组队 /////////////////////////////////////////////
	struct SyncCrossTeamFBUserInfo
	{
		SyncCrossTeamFBUserInfo() : header(MT_SYNC_CROSS_TEAM_FB_USER_INFO) {}
		MessageHeader	header;

		CrossTeamFBUserInfo user_info;
	};

	struct CrossTeamFBOptionReq
	{
		CrossTeamFBOptionReq() : header(MT_CROSS_TEAM_FB_USER_OPTION_INFO) {}
		MessageHeader	header;

		int option_type;
		int param;
		int param2;
		int param3;
		CrossTeamFBUserInfo user_info;
	};

	struct CrossTeamFBOption2Req
	{
		CrossTeamFBOption2Req() : header(MT_CROSS_TEAM_FB_ROOM_OPTION_INFO) {}
		MessageHeader	header;

		int option2_type;
		int layer;
		int room;
	};

	/////////////////////////////////////////////  跨服帮派战 /////////////////////////////////////////////
	struct GameCrossGuildBattleInfoSync
	{
	public:
		GameCrossGuildBattleInfoSync() : header(MT_GAME_CROSS_GUILD_BATTLE_INFO_SYNC) {}
		MessageHeader header;

		CrossGuildBattleSceneInfo scene_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	};

	struct CrossGameGuildBattleInfoSync
	{
	public:
		CrossGameGuildBattleInfoSync() : header(MT_CROSS_GAME_GUILD_BATTLE_INFO_SYNC) {}
		MessageHeader header;

		CrossGuildBattleRankItem owner_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	};

	struct GameCrossGuildBattleRankLogSync
	{
	public:
		GameCrossGuildBattleRankLogSync() : header(MT_GAME_CROSS_GUILD_BATTLE_RANK_LOG_SYNC) {}
		MessageHeader header;

		CrossGuildBattleSceneLogInfo scene_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	};

	struct GameCrossGetGuildBattleRankLogReq
	{
	public:
		GameCrossGetGuildBattleRankLogReq() : header(MT_GAME_CROSS_GET_GUILD_BATTLE_RANK_LOG_REQ) {}
		MessageHeader header;

		UniqueUserID uni_user_id;
	};

	struct CrossGameGetGuildBattleRankLogResp
	{
	public:
		CrossGameGetGuildBattleRankLogResp() : header(MT_CROSS_GAME_GET_GUILD_BATTLE_RANK_LOG_RESP) {}
		MessageHeader header;

		UniqueUserID uni_user_id;
		CrossGuildBattleSceneLogInfo scene_list[CROSS_GUILDBATTLE_MAX_SCENE_NUM];
	};

	struct CrossGameGetGuildBattleBossInfoReq
	{
	public:
		CrossGameGetGuildBattleBossInfoReq() : header(MT_CROSS_GAME_GET_GUILD_BATTLE_BOSS_INFO_REQ) {}
		MessageHeader header;

		long long uuid;
		int scene_id;
	};

	struct CrossGameGetGuildBattleMonsterInfoReq
	{
	public:
		CrossGameGetGuildBattleMonsterInfoReq() : header(MT_CROSS_GAME_GET_GUILD_BATTLE_MONSTER_INFO_REQ) {}
		MessageHeader header;

		long long uuid;
	};

	struct CrossGameGuildBattleSpecialTimeNotice
	{
		CrossGameGuildBattleSpecialTimeNotice() : header(MT_CROSS_GAME_GUILD_BATTLE_SPECIAL_TIME_NOTICE) {}
		MessageHeader header;
	};

	//=================================================== 跨服天将boss ===========================================
	struct CrossGameCrossTianjiangBossStatus
	{
		CrossGameCrossTianjiangBossStatus() : header(MT_CROSS_GAME_CROSS_TIANJIANG_BOSS_INFO_SYNC) {};
		MessageHeader header;

		short scene_id;
		short boss_count;
		CrossBossStatusInfo boss_info_list[CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX];
	};

	struct CrossGameSyncTianjiangBossStatusReq
	{
		CrossGameSyncTianjiangBossStatusReq() : header(MT_GAME_CROSS_SYNC_TIANJIANG_BOSS_STATUS_INFO_REQ) {};
		MessageHeader header;

		unsigned int global_netid;
	};

	//=================================================== 跨服神武boss ===========================================
	struct CrossGameCrossShenwuBossStatus
	{
		CrossGameCrossShenwuBossStatus() : header(MT_CROSS_GAME_CROSS_SHENWU_BOSS_INFO_SYNC) {};
		MessageHeader header;

		short scene_id;
		short boss_count;
		CrossBossStatusInfo boss_info_list[CROSS_TJ_SW_BOSS_SCENE_MONSTER_COUNT_MAX];
	};

	struct CrossGameSyncShenwuBossStatusReq
	{
		CrossGameSyncShenwuBossStatusReq() : header(MT_GAME_CROSS_SYNC_SHENWU_BOSS_STATUS_INFO_REQ) {};
		MessageHeader header;

		unsigned int global_netid;
	};

	struct CrossGameCrossShenmuBossEnterNotice
	{
		CrossGameCrossShenmuBossEnterNotice() : header(MT_CROSS_GAME_CROSS_SHENWU_BOSS_ENTER_NOTICE) {};
		MessageHeader header;
	};

	//=================================================== 跨服普通boss活动 ===========================================
	enum CROSS_COMMON_BOSS_SYNC_REASON_TYPE
	{
		CROSS_COMMON_BOSS_SYNC_REASON_TYPE_BORN = 0,		// 怪物出生
		CROSS_COMMON_BOSS_SYNC_REASON_TYPE_DIE,				// 怪物死亡
		CROSS_COMMON_BOSS_SYNC_REASON_TYPE_TOMBSTONE,		// 墓碑信息同步

		CROSS_COMMON_BOSS_SYNC_REASON_TYPE_MAX
	};

	struct CrossGameCrossCommonBossInfoChange
	{
		struct KillerInfo
		{
			int uid;
			unsigned int kill_timestamp;
			GameName name;
		};

		CrossGameCrossCommonBossInfoChange() : header(MT_CROSS_GAME_CROSS_COMMON_BOSS_INFO_CHANGE) {}
		MessageHeader header;

		short boss_type;
		short reason_type;
		unsigned short scene_id;
		unsigned short boss_id;
		unsigned int next_refresh_timestamp;
		unsigned int tombstone_disappera_timestamp;
		int tombstone_gather_remain_times;

		KillerInfo killer;
	};

	struct CrossGameSyncCrossCommonBossInfoReq
	{
		CrossGameSyncCrossCommonBossInfoReq() : header(MT_CROSS_GAME_CROSS_COMMON_BOSS_SYNC_INFO_REQ) {}
		MessageHeader header;

		unsigned int global_netid;
	};

	struct CrossGameSyncCrossCommonBossInfo
	{
		static const int BOSS_MAX_COUNT = 50;
		static const int KILLER_INFO_MAX_COUNT = 5;
		struct KillerInfo
		{
			int killer_uid;
			int kill_timestamp;
			GameName killer_name;
		};

		struct BossInfo
		{
			unsigned short scene_id;
			unsigned short boss_id;
			char boss_status;
			char reserve_ch_list[3];
			unsigned int next_refresh_timestamp;

			KillerInfo killer_info_list[KILLER_INFO_MAX_COUNT];
		};

		CrossGameSyncCrossCommonBossInfo() : header(MT_CROSS_GAME_CROSS_COMMON_BOSS_SYNC_INFO) {}
		MessageHeader header;

		int boss_type;
		int boss_count;
		BossInfo boss_info_list[BOSS_MAX_COUNT];
	};

	/////////////////////////////////////////////  跨服挖矿 /////////////////////////////////////////////
	struct GameCrossMiningInfoSync				// 隐藏服-> 跨服
	{
	public:
		GameCrossMiningInfoSync() : header(MT_GAME_CROSS_MINING_INFO_SYNC) {}
		MessageHeader header;

		long long unique_user_id;
		int get_score;		// 本次跨服获得的积分
		int rank;
	};

	struct CrossGameMiningInfoSync			// 跨服-> 本服
	{
	public:
		CrossGameMiningInfoSync() : header(MT_CROSS_GAME_MINING_INFO_SYNC) {}
		MessageHeader header;

		int uid;
		int get_score;		// 本次跨服获得的积分
		int rank;
	};

	//=================================================== 跨服随机活动 ===========================================
	struct CrossGameSyncCrossRandActivityData
	{
		CrossGameSyncCrossRandActivityData() : header(MT_CROSS_GAME_SYNC_CROSS_RAND_ACTIVITY_DATA) {}
		MessageHeader	header;

		int			activity_type;			// 随机活动类型

											// 后面接活动数据
	};

	struct GameCrossSyncCrossRandActivityData
	{
		GameCrossSyncCrossRandActivityData() : header(MT_GAME_CROSS_SYNC_CROSS_RAND_ACTIVITY_DATA) {}
		MessageHeader	header;

		int			activity_type;			// 随机活动类型

											// 后面接活动数据
	};

	/////////////////////////////////////////////  跨服钓鱼 /////////////////////////////////////////////

	struct GameCrossFishingInfoSync
	{
		GameCrossFishingInfoSync() : header(MT_GAME_CROSS_FISHING_INFO_SYNC) {}
		MessageHeader header;

		Int64 unique_user_id;
		int rank;
	};

	struct CrossGameFishingInfoSync
	{
		CrossGameFishingInfoSync() : header(MT_CROSS_GAME_FISHING_INFO_SYNC) {}
		MessageHeader header;

		Int32 uid;
		int rank;
	};


	///////////////////////////////////////////////////////////////////////////////////////////////////////////////
	struct GameCrossForbidTalk
	{
		GameCrossForbidTalk() : header(MT_GAME_CROSS_FORBID_TALK) {}
		MessageHeader header;

		long long uuid;
		int forbid_time;
	};

	struct CrossGameForbidTalk
	{
		CrossGameForbidTalk() : header() {}
		MessageHeader header;

		int cross_role_id;
		int forbid_time;
	};
}

#pragma pack(pop)

#endif	// __CROSS_GAME_PROTOCAL_H__

