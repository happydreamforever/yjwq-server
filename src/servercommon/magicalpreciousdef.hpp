#ifndef __MAGICAL_PRECIOUS_DEF_H__
#define __MAGICAL_PRECIOUS_DEF_H__

#include "servercommon.h"

#pragma pack(push, 4)

static const int MAGICAL_PRECIOUS_CHAPTER_COUNT = 32;
static const int MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT = 5;

struct MagicalPreciousParam
{
	MagicalPreciousParam() { this->Reset(); }

	void Reset()
	{
		current_chapter = -1;
		chapter_invalid_time = 0;
		chapter_fetch_finish_reward_flag = 0;
		memset(chapter_fetch_reward_flag, 0, sizeof(chapter_fetch_reward_flag));

		finish_guild_task_times = 0;
		finish_daily_task_times = 0;
		wabao_times = 0;
		open_guild_box_times = 0;
		hotspring_join_times = 0;
		hotspring_answer_right_times = 0;
		millionaire_box_times = 0;
		husong_times = 0;
		enter_exp_fb_times = 0;
		pass_phase_fb_times = 0;
		wangling_task_times = 0;
		tianjiangcaibao_task_times = 0;
		shuijing_task_times = 0;
		shuijing_gather_times = 0;
		kill_miku_boss = 0;
		kill_world_boss = 0;
		kill_active_boss = 0;
		kill_dabao_boss = 0;
		kill_other_role_in_fighting = 0;
		mine_times = 0;
		fish_num = 0;
		sailing_num = 0;
		kill_monster_num = 0;
		active_degree = 0;
		history_precious_boss_score = 0;
	}

	int current_chapter;									// 当前章节		
	unsigned int chapter_invalid_time;						// 章节失效时间
	unsigned int chapter_fetch_finish_reward_flag;			// 章节完成奖励标志
	unsigned int chapter_fetch_reward_flag[MAGICAL_PRECIOUS_CHAPTER_COUNT][MAGICAL_PRECIOUS_CHAPTER_FLAG_COUNT];	// 章节奖励标志

	int finish_guild_task_times;							// 完成公会任务次数
	int finish_daily_task_times;							// 完成日常任务次数
	int wabao_times;										// 挖宝次数
	int open_guild_box_times;								// 开启公会宝箱个数
	int hotspring_join_times;								// 参与跨服温泉次数
	int hotspring_answer_right_times;						// 跨服温泉回答正确次数
	int millionaire_box_times;								// 大富豪采集宝箱次数
	int husong_times;										// 护送次数
	int enter_exp_fb_times;									// 进入经验副本次数
	int pass_phase_fb_times;								// 通关阶段副本次数
	int wangling_task_times;								// 完成王陵探险任务总次数
	int tianjiangcaibao_task_times;							// 完成天降财宝任务总次数
	int shuijing_task_times;								// 完成水晶幻境任务总次数
	int shuijing_gather_times;								// 水晶幻境采集总次数
	int kill_miku_boss;										// 击杀秘窟boss总次数
	int kill_world_boss;									// 击杀世界boss总次数
	int kill_active_boss;									// 击杀活跃boss总次数
	int kill_dabao_boss;									// 击杀打宝boss总次数
	int kill_other_role_in_fighting;						// 击杀陌生人次数
	int mine_times;											// 挖矿次数
	int fish_num;											// 养鱼数
	int sailing_num;										// 航海
	int kill_monster_num;									// 击杀怪物数量
	int active_degree;										// 活跃度
	int history_precious_boss_score;						// 历史获得的秘藏积分
};

typedef char MagicalPreciousParamHex[sizeof(MagicalPreciousParam) * 2 + 1];
UNSTD_STATIC_CHECK(sizeof(MagicalPreciousParamHex) < 2048);

#pragma pack(pop)

#endif

