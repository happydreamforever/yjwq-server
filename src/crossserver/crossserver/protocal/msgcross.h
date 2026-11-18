#ifndef __MSG_CROSS_H__
#define __MSG_CROSS_H__

#include "servercommon/userprotocal/msgheader.h"
#include "servercommon/userprotocal/crossmsgcode.h"
#include "servercommon/userprotocal/msgcrosscommon.h"

#include "servercommon/crossdef.hpp"
#include "servercommon/rankdef.hpp"

#pragma pack(push) 
#pragma pack(4)

namespace Protocol
{
	struct CSCrossGetPersonRankList
	{
	public:
		CSCrossGetPersonRankList() : header(MT_CROSS_GET_PERSON_RANK_LIST_CS) {}

		MessageHeader header;

		int rank_type;
	};

	struct SCGetCrossPersonRankListAck
	{
	public:
		SCGetCrossPersonRankListAck() : header(MT_CROSS_GET_PERSON_RANK_LIST_ACK_SC) {}
		MessageHeader header;

		struct CrossPersonRankListItem
		{
			int plat_type;
			int role_id;
			GameName name;
			int level;
			char prof;
			char sex;
			char camp;
			char reserved;
			long long exp;
			long long rank_value;
			long long flexible_ll;
			GameName flexible_name;
			int server_id;
		};

		int rank_type;
		int count;
		CrossPersonRankListItem rank_list[CROSS_PERSON_RANK_MAX_SIZE];
	};

	struct CSCross1v1MatchQuery
	{
	public:
		CSCross1v1MatchQuery() : header(MT_CROSS_1V1_MATCH_QUERY_CS) {}
		MessageHeader header;
	};

	struct SCCross1v1MatchAck
	{
	public:
		SCCross1v1MatchAck() : header(MT_CROSS_1V1_MATCH_ACK_SC) {}
		MessageHeader header;

		short result;					// 0 : 没匹配，1：匹配中
		short reserve;
		unsigned int match_end_left_time;	// 预期匹配成功的时间戳
	};

	struct SCCross1v1MatchResult
	{
	public:
		SCCross1v1MatchResult() : header(MT_CROSS_1V1_MATCH_RESULT_SC) {}
		MessageHeader header;

		short result;			// 0成功，1失败，2取消
		short side;
		int oppo_plat_type;
		int oppo_server_id;
		int oppo_role_id;
		GameName oppo_name;
		unsigned int fight_start_left_time;
		char oppo_prof;
		char oppo_sex;
		char oppo_camp;
		char reserved;
		int oppo_level;
		unsigned int fight_end_left_time;
		int oppo_capability;
	};

	struct SCCross1v1FightResult
	{
	public:
		SCCross1v1FightResult() : header(MT_CROSS_1V1_FIGHT_RESULT_SC) {}
		MessageHeader		header;

		short result;						// 1:胜利，0:失败
		short reserve;
		int week_win_times;					// 本周胜利场数
		int week_lose_times;				// 本周失败场数
		int week_score;						// 本周竞技积分
		int this_honor;						// 本场荣誉
		int this_score;						// 本场积分
		char dur_win_count;					// 连胜
		char max_dur_win_count;				// 最大连胜
		char oppo_dur_win_count;			// 对手连胜
		char reserved1;						
		short self_hp_per;					// 自己血量百分比
		short oppo_hp_per;					// 对方血量百分比
	};

	struct CSCross1v1WeekRecordQuery			
	{
	public:
		CSCross1v1WeekRecordQuery() : header(MT_CROSS_1V1_WEEK_RECORD_QUERY_CS) {}
		MessageHeader header;
	};

	struct SCCross1v1WeekRecord				
	{
	public:
		SCCross1v1WeekRecord() : header(MT_CROSS_1V1_WEEK_RECORD_SC) {}
		MessageHeader header;

		struct RecordInfo
		{
			short result;				// 1：胜利，0：失败
			short reserve;
			int oppo_plat_type;			// 对手平台类型
			int oppo_server_id;			// 对手所在服ID
			int oppo_role_uid;			// 对手uid
			int oppo_capability;		// 对手战力
			GameName oppo_name;			// 对手名字
			short add_score;			// 本次获得积分
			short add_honor;			// 本次活动荣誉
		};

		short win_this_week;			// 本周胜利次数
		short lose_this_week;			// 本周失败次数

		int record_count;
		RecordInfo record_list[CROSS_ACTIVITY_1V1_MAX_RECORD_COUNT];
	};

	struct CSGetCross1V1RankList
	{
		CSGetCross1V1RankList() : header(MT_CROSS_1V1_GET_RANK_LIST_CS) {}
		MessageHeader header;
	};

	struct SCCross1V1RankList
	{
		SCCross1V1RankList() : header(MT_CROSS_1V1_RANK_LIST_SC) {}
		MessageHeader header;

		int count;
		CrossActivity1V1RankItem rank_list[CROSS_ACTIVITY_1V1_USER_RANK_MAX];
	};

	struct SCCrossMultiuserChallengeMatchingState
	{
	public:
		SCCrossMultiuserChallengeMatchingState() : header(MT_CROSS_MULTIUSER_CHALLENGE_MATCHING_STATE_SC) {}
		MessageHeader	header;

		struct MatchingUserInfo
		{
			int				plat_type;
			int				server_id;
			int				role_id;
			GameName		role_name;
			char			reserved;
			char			sex;
			char			prof;
			char			camp;
			int				level;
			int				challenge_score;
			int				win_percent;
			int				capability;
		};

		int matching_state;
		int user_count;
		MatchingUserInfo user_list[CROSS_MULTIUSER_CHALLENGE_SIDE_MEMBER_COUNT * CROSS_MULTIUSER_CHALLENGE_SIDE_MAX];
	};

	struct CSGetMultiuserChallengeRankList
	{
	public:
		CSGetMultiuserChallengeRankList() : header(MT_GET_MULTIUSER_CHALLENGE_RANK_LIST_CS) {}
		MessageHeader	header;

		int rank_type;
	};

	struct CSCheckMultiuserChallengeHasMatch
	{
	public:
		CSCheckMultiuserChallengeHasMatch() : header(MT_MULTIUSER_CHALLENGE_CHECK_USER_HAS_MATCH_CS) {}
		MessageHeader	header;
	};

	struct SCMultiuserChallengeRankList
	{
	public:
		SCMultiuserChallengeRankList() : header(MT_CROSS_MULTIUSER_CHALLENGE_RANKLIST_SC) {}
		MessageHeader	header;

		short rank_type;
		short count;
		CrossMultiuserChallengeUserRankItem rank_list[CROSS_MULTIUSER_CHALLENGE_USER_RANK_MAX];
	};

	struct SCMultiuserChallengeHasMatchNotice
	{
	public:
		SCMultiuserChallengeHasMatchNotice() : header(MT_CROSS_MULTIUSER_CHALLENGE_HAS_MATCH_NOTICE_SC) {}
		MessageHeader	header;

		int has_match;
	};
	
	struct SCNoticeCanEnterCross
	{
	public:
		SCNoticeCanEnterCross() : header(MT_NOTICE_CAN_ENTER_CROSS_SC) {}
		MessageHeader	header;

		int activity_type;
	};

	struct SCNoticeCrossTeamFBRoomInfoChange
	{
	public:
		SCNoticeCrossTeamFBRoomInfoChange() : header(MT_NOTICE_CROSS_TEAM_FB_ROOM_INFO_CHANGE_SC) {}
		MessageHeader	header;

		int layer;
		int room;
		long long opera_uuid;
		int opera_type;
	};

	struct SCCrossTeamFBRoomListInfo
	{
	public:
		SCCrossTeamFBRoomListInfo() : header(MT_NOTICE_CROSS_TEAM_FB_ROOM_LIST_INFO_SC) {}
		MessageHeader	header;

		struct RoomInfo
		{
			RoomInfo() : need_capability(0), password(0), is_auto_start(0), leader_prof(0), leader_sex(0), fb_state(0), user_count(0)
			{
				memset(leader_name, 0, sizeof(leader_name));
			}

			int need_capability;
			int password;
			int is_auto_start;
			GameName leader_name;
			char leader_prof;
			char leader_sex;
			char fb_state;
			char user_count;
			int room;
			int layer;
		};

		int room_count;
		RoomInfo room_info[CROSS_TEAM_FB_ROOM_MAX];
	};

	struct SCCrossTeamFBRoomInfo
	{
	public:
		SCCrossTeamFBRoomInfo() : header(MT_NOTICE_CROSS_TEAM_FB_ROOM_INFO_SC) {}
		MessageHeader	header;

		struct UserInfo
		{
			UserInfo() : uuid(0), prof(0), sex(0), camp(0), user_state(0), capability(0)
			{
				memset(name, 0, sizeof(name));
			}

			long long uuid;
			char prof;
			char sex;
			char camp;
			char user_state;
			GameName name;
			int capability;
			int index;
		};

		int layer;
		int room;
		short is_auto_start;
		short fb_state;
		int user_count;
		UserInfo User_info[CROSS_TEAM_FB_ROLE_MAX];
	};

	//////////////////////////////////////// 跨服修罗塔 /////////////////////////////////////////
	class CSCrossXiuluoTowerDropLog			// 14300
	{
	public:
		CSCrossXiuluoTowerDropLog() : header(MT_CROSS_XIULUO_TOWER_GET_DROP_LOG_CS) {};
		MessageHeader header;
	};

	class SCCrossXiuluoTowerDropLog		// 14350
	{
	public:
		SCCrossXiuluoTowerDropLog() : header(MT_CROSS_XIULUO_TOWER_DROP_LOG_SC) {};
		MessageHeader header;

		int log_count;									// 日志条数
		CrossXiuluoTowerDropLog log_list[CROSS_ACTIVITY_XIULUO_TOWER_DROP_LOG_COUNT_MAX];	// 日志列表
	};

	//////////////////////////////////////// 跨服随机活动 /////////////////////////////////////////
	struct CSCrossRAChongzhiRankGetRank			// 14901
	{
	public:
		CSCrossRAChongzhiRankGetRank() : header(MT_CROSS_RA_CHONGZHI_RANK_GET_RANK_CS) {}
		MessageHeader	header;
	};

	struct SCCrossRAChongzhiRankGetRankACK		// 14907
	{
	public:
		SCCrossRAChongzhiRankGetRankACK() : header(MT_CROSS_RA_CHONGZHI_RANK_GET_RANK_ACK_SC) {}
		MessageHeader	header;

		struct RankItem
		{
			long long total_chongzhi;
			GameName mvp_name;
			int mvp_server_id;
			int mvp_plat_type;
		};

		int rank_count;
		RankItem rank_list[CROSS_RA_CHONGZHI_RANK_MAX_NUM];
	};

	//////////////////////////////////////// 跨服帮派战日志 /////////////////////////////////////////
	class CSCrossGuildBattleDropLog			// 14400
	{
	public:
		CSCrossGuildBattleDropLog() : header(MT_CROSS_GUILD_BATTLE_GET_DROP_LOG_CS) {};
		MessageHeader header;
	};

	class CSCrossGuildBattleGetMonsterInfoReq		// 14401, 请求获得跨服仙盟战精英怪信息
	{
	public:
		CSCrossGuildBattleGetMonsterInfoReq() : header(MT_CROSS_GUILD_BATTLE_GET_MONSTER_INFO_CS){}
		MessageHeader header;
	};

	class SCCrossGuildBattleDropLog		// 14450
	{
	public:
		SCCrossGuildBattleDropLog() : header(MT_CROSS_GUILD_BATTLE_DROP_LOG_SC) {};
		MessageHeader header;

		int log_count;									// 日志条数
		CrossGuildBattleDropLog log_list[CROSS_ACTIVITY_GUILD_BATTLE_DROP_LOG_COUNT_MAX];	// 日志列表 CROSS_ACTIVITY_GUILD_BATTLE_DROP_LOG_COUNT_MAX = 100
	};
}

#pragma pack(pop)

#endif	// __MSG_CROSS_H__

