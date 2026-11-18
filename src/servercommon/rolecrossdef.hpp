#ifndef __ROLE_CROSS_DEF_HPP__
#define __ROLE_CROSS_DEF_HPP__

#include "servercommon.h"
#include "servercommon/crossdef.hpp"

#pragma pack(push, 4)

struct RoleCrossParam
{
	RoleCrossParam() { this->Reset(); }

	void Reset() 
	{
		cross_original_uuid = 0;
		cross_xiuluo_tower_buy_realive_count = 0;
		cross_xiuluo_tower_add_gongji_per = 0;
		cross_xiuluo_tower_add_hp_per = 0;

		cross_1v1_match_time = 0;
		cross_1v1_info_last_clear_time = 0;
		cross_1v1_score = 0;
		cross_1v1_max_score = 0;
		cross_1v1_score_reward_flag = 0;
		cross_1v1_left_hp = 0;
		cross_1v1_day_win_count = 0;
		cross_1v1_xiazhu_gold = 0;
		cross_1v1_day_lose_count = 0;
		cross_1v1_day_match_fail_count = 0;
		cross_1v1_week_win_count = 0;
		cross_1v1_week_lose_count = 0;
		cross_1v1_dur_win_count = 0;
		cross_1v1_dur_lose_count = 0;
		cross_1v1_dur_win_max_count = 0;
		cross_1v1_xiazhu_seq = 0;
		cross_1v1_fetch_xiazhu_reward_flag = 0;
		reserve_ch = 0;
		cross_pasture_today_get_score_times = 0;
		cross_1v1_curr_activity_begin_timestap = 0;
		cross_1v1_curr_activity_add_honor = 0;
		cross_1v1_curr_activity_add_score = 0;

		cross_multiuser_challenge_matching_state = -1;
		cross_multiuser_challenge_score = CROSS_MULTIUSER_CHALLENGE_INIT_SCORE;
		cross_multiuser_challenge_total_match_count = 0;
		cross_multiuser_challenge_win_match_count = 0;
		cross_multiuser_challenge_mvp_count = 0;

		cross_pasture_score = 0;

		cross_boss_score = 0;
		cross_boss_relive_times = 0;
		cross_boss_enter_times_limit = 0;
		cross_boss_honor = 0;
		cross_boss_elite_honor = 0;
		cross_boss_scene_level = 0;

		cross_guildbattle_tuanzhang_prof = 0;
		cross_guildbattle_tuanzhang_sex = 0;

		cross_team_fb_pass_flag = 0;
		cross_team_fb_day_count = 0;

		cross_guildbattle_scene_id = 0;
		memset(cross_guild_tuanzhang_name, 0, sizeof(cross_guild_tuanzhang_name));
		cross_guildbattle_server_reward_flag = 0;
		cross_guildbattle_guild_reward_flag = 0;
		cross_guildbattle_recalc_time = 0;

		memset(cross_guildbattle_task_reward_flag, 0, sizeof(cross_guildbattle_task_reward_flag));
		memset(cross_guildbattle_task_record, 0, sizeof(cross_guildbattle_task_record));

		merge_server_id = 0;

		cross_xiuluotower_daily_drop_title_get_num = 0;
		cross_xiuluotower_daily_gold_box_title_get_num = 0;
		cross_xiuluotower_daily_drop_mount_get_num = 0;

		cross_guild_battle_daily_drop_wing_get_num = 0;

		cross_xiuluo_tower_gather_buff_end_timestamp = 0;

		cross_tianjiang_boss_buy_enter_count = 0;
		cross_tianjiang_boss_enter_count = 0;

		cross_shenwu_boss_buy_weary_value_limit = 0;
		cross_shenwu_boss_weary_value = 0;

		cross_tianjiang_boss_enter_bossid = 0;
		cross_shenwu_boss_enter_bossid = 0;

		cross_tianjiang_boss_angry_val = 0;
		cross_tianjiang_boss_reserve_sh = 0;

		cross_1v1_weekchange_reward_timestamp = 0;

		cross_common_boss_enter_type = 0;
		cross_common_boss_enter_boss_id = 0;
		cross_common_boss_enter_scene_id = 0;

		cross_shuijing_gather_times = 0;
		cross_shuijing_lastday_remain_gather_times = 0;
		cross_shuijing_gather_buff_end_timestamp = 0;
	}

	long long cross_original_uuid;
	short cross_xiuluo_tower_buy_realive_count;							// 跨服修罗他购买复活次数
	char cross_xiuluo_tower_add_gongji_per;								// 跨服修罗塔增加攻击比例
	char cross_xiuluo_tower_add_hp_per;									// 跨服修罗塔增加气血比例

	//////////////////////////////////////////	  跨服1v1活动	 ///////////////////////////////////////////////
	unsigned int cross_1v1_match_time;									// 跨服1v1参与匹配时间
	unsigned int cross_1v1_info_last_clear_time;						// 跨服1v1上一次信息清理时间
	int cross_1v1_score;												// 跨服1v1积分
	int cross_1v1_max_score;											// 跨服1v1最大积分
	int cross_1v1_score_reward_flag;									// 跨服1v1积分奖励标记
	int cross_1v1_left_hp;												// 跨服1v1剩余血量
	short cross_1v1_xiazhu_gold;										// 跨服1v1下注金额
	short cross_1v1_week_win_count;										// 跨服1v1本周胜利次数
	short cross_1v1_week_lose_count;									// 跨服1v1本周失败次数
	short cross_1v1_day_win_count;										// 跨服1v1今日胜利次数
	short cross_1v1_day_lose_count;										// 跨服1v1今日失败次数
	short cross_1v1_day_match_fail_count;								// 跨服1v1今日轮空次数

	char cross_1v1_dur_win_count;										// 跨服1v1今日连续胜利次数
	char cross_1v1_dur_lose_count;										// 跨服1v1今日连续失败次数
	char cross_1v1_dur_win_max_count;									// 跨服1v1今日最高连胜次数
	char cross_1v1_xiazhu_seq;											// 跨服1v1下注索引
	char cross_1v1_fetch_xiazhu_reward_flag;							// 跨服1v1领取下注奖励标记
	char reserve_ch;
	short cross_pasture_today_get_score_times;							// 跨服牧场，今日获得积分的次数
	unsigned int cross_1v1_curr_activity_begin_timestap;				// 跨服1v1本场活动开始时间戳
	int cross_1v1_curr_activity_add_honor;								// 跨服1v1本场活动增加的荣誉(今日)
	int cross_1v1_curr_activity_add_score;								// 跨服1v1本场活动增加的威望(今日)

	int cross_multiuser_challenge_matching_state;						// 跨服3V3当前匹配状态
	int cross_multiuser_challenge_score;								// 跨服3V3分数
	int cross_multiuser_challenge_total_match_count;					// 跨服3V3一共比赛场数
	int cross_multiuser_challenge_win_match_count;						// 跨服3V3获胜比赛场数
	int cross_multiuser_challenge_mvp_count;							// 跨服3V3MVP次数

	unsigned int cross_pasture_score;									// 跨服牧场，总积分

	int cross_boss_score;												// 跨服boss场景获得的积分
	short cross_boss_relive_times;										// 跨服boss场景复活次数
	short cross_boss_enter_times_limit;
	int cross_boss_honor;												// 跨服boss场景获得的荣耀
	int cross_boss_elite_honor;											// 跨服boss场景获得的精英荣耀
	short cross_boss_scene_level;

	char cross_guildbattle_tuanzhang_prof;
	char cross_guildbattle_tuanzhang_sex;

	int cross_team_fb_pass_flag;										// 跨服组队本通关标记
	int cross_team_fb_day_count;										// 跨服组队本每日次数

	int cross_guildbattle_scene_id;										// 跨服帮派进入场景id
	GameName cross_guild_tuanzhang_name;								// 跨服帮派团长名字
	int cross_guildbattle_server_reward_flag;							// 跨服帮派战全服奖励
	int cross_guildbattle_guild_reward_flag;							// 跨服帮派战帮派奖励
	int cross_guildbattle_recalc_time;
	int cross_guildbattle_task_reward_flag[CROSS_GUILDBATTLE_MAX_SCENE_NUM];							// 跨服帮战任务完成标志
	int cross_guildbattle_task_record[CROSS_GUILDBATTLE_MAX_SCENE_NUM][CROSS_GUILDBATTLE_MAX_TASK_NUM]; // 跨服帮战任务记录

	int merge_server_id;												// 合服之后的服id,非固定，每次初始化检查一遍

	char cross_xiuluotower_daily_drop_title_get_num;					// 跨服修罗塔掉落称号获得数
	char cross_xiuluotower_daily_gold_box_title_get_num;				// 跨服修罗塔金箱子称号获得数
	char cross_xiuluotower_daily_drop_mount_get_num;					// 跨服修罗塔掉落坐骑获得数
	char cross_guild_battle_daily_drop_wing_get_num;					// 跨服帮派战掉落羽翼获得数

	unsigned int cross_xiuluo_tower_gather_buff_end_timestamp;			// 跨服修罗塔采集buff结束时间戳

	short cross_tianjiang_boss_buy_enter_count;;						// 跨服天将boss购买进入次数
	short cross_tianjiang_boss_enter_count;								// 跨服天将boss进入次数

	short cross_shenwu_boss_buy_weary_value_limit;						// 跨服神武boss购买疲劳值上限
	short cross_shenwu_boss_weary_value;								// 跨服神武boss疲劳值

	short cross_tianjiang_boss_enter_bossid;							// 跨服天将boss进入选择bossid
	short cross_shenwu_boss_enter_bossid;								// 跨服神武boss进入选择bossid

	short cross_tianjiang_boss_angry_val;								// 跨服天将boss愤怒值
	short cross_tianjiang_boss_reserve_sh;								// 跨服天将boss保留

	unsigned int cross_1v1_weekchange_reward_timestamp;					// 跨服1v1每周奖励时间

	short cross_common_boss_enter_type;									// 跨服普通boss进入类型
	unsigned short cross_common_boss_enter_boss_id;						// 跨服普通boss进入bossid
	int cross_common_boss_enter_scene_id;								// 跨服普通boss进入场景id

	short cross_shuijing_gather_times;									// 跨服水晶采集次数
	short cross_shuijing_lastday_remain_gather_times;					// 昨日保留的采集次数
	unsigned int cross_shuijing_gather_buff_end_timestamp;				// 跨服水晶采集buff结束时间戳
};	

typedef char RoleCrossParamHex[sizeof(RoleCrossParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(RoleCrossParamHex) < 1024);

#pragma pack(pop)

#endif // __ROLE_CROSS_DEF_HPP__