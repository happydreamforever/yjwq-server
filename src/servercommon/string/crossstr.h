#ifndef __CROSSSTR_H__
#define __CROSSSTR_H__

namespace gamestring
{
	extern char GAMESTRING_BUF[2048];

	/////////////////////////////////////// 跨服修罗  /////////////////////////////////////////

	extern char *g_xiuluo_tower_gold_box_reward_mail_content;

	/////////////////////////////////////// cross 1v1  /////////////////////////////////////////
	extern char *g_cross_1v1_dur_kill_notice;
	extern char *g_cross_1v1_end_dur_kill_notice;
	extern char *g_cross_1v1_activity_close_notice;
	extern char *g_cross_1v1_join_reward_subject;
	extern char *g_cross_1v1_join_reward_content;
	extern char *g_cross_1v1_week_score_reward_subject;
	extern char *g_cross_1v1_week_score_reward_content;
	extern char *g_cross_1v1_week_rank_reward_content;
	extern char *g_cross_multiuser_challenge_score_rank_reward_subject;
	extern char *g_cross_multiuser_challenge_score_rank_reward_content;
	extern char *g_cross_multiuser_challenge_open_notice;
	extern char *g_cross_multiuser_challenge_close_notice;
	extern char *g_cross_multiuser_challenge_day_reward_mail_content;
	extern char *g_cross_team_fb_fine_mate_notice;
	extern char *g_cross_team_fb_fine_mate_not_capa_notice;

	///////////////////////////////////////	 跨服团战   /////////////////////////////////////////
	extern char *g_cross_tuanzhan_occupy_pilla_content;
	extern char *g_cross_tuanzhan_reward_winner_content;
	extern char *g_cross_tuanzhan_reward_rank_winner_content;
	extern char *g_cross_tuanzhan_reward_loser_content;
	extern char *g_cross_tuanzhan_kill_num_content;

	//////////////////////////////////////// 跨服帮派战 ////////////////////////////////////////
	extern char *g_cross_guildbattle_own_flag_succc;
	extern char *g_cross_guildbattle_own_city_succc;
	extern char *g_cross_guildbattle_on_attack_warning;
	extern char *g_cross_guildbattle_on_flag_hp_warning;

	///////////////////////////////////////	 跨服BOSS   /////////////////////////////////////////
	extern char *g_cross_boss_refresh_boss_content;

	///////////////////////////////////////	 跨服随机活动   /////////////////////////////////////////
	extern char  *g_cross_ra_cloud_purchase_return_gold;
	extern char  *g_cross_ra_cloud_purchase_reward_score;
	extern char  *g_cross_ra_cloud_purchase_get_reward;
	extern char  *g_cross_ra_cloud_reward_notic;
	extern char	 *g_cross_ra_cloud_purchase_act_close;

	///////////////////////////////////////	 跨服挖矿  /////////////////////////////////////////
	extern char *g_cross_mining_item_reward_content;
	extern char *g_cross_mining_score_item_reward_content;
	extern char *g_cross_mining_combos_content;
	extern char *g_cross_mining_score_reward_mail_content;
	extern char *g_cross_mining_reward_item_content;
	extern char *g_cross_mining_create_monster_content;
	extern char *g_cross_mining_be_stolen_content;
	extern char *g_cross_mining_double_reward_content;
	extern char *g_cross_mining_end_notice;

	///////////////////////////////////////	 跨服钓鱼  /////////////////////////////////////////
	extern char *g_cross_fishing_get_treasure_content;
	extern char *g_cross_fishing_be_robbed_content;
	extern char *g_cross_fishing_get_fish_content;
	extern char *g_cross_fishing_activity_notice_content;
	extern char *g_cross_fishing_treasure_reward_content;
	extern char *g_cross_fishing_score_reward_mail_content;
	extern char *g_cross_fishing_score_item_reward_mail_content;
	extern char *g_cross_fishing_end_notice;

	////////////////////////////////////// 跨服水晶幻境 ///////////////////////////////////////
	extern char *g_cross_shuijing_before_refresh_notice;
	extern char *g_cross_shuijing_gather_notice_content;

	bool StringInit(const char *filename, std::string *error);
}

#endif // __CROSSSTR_H__

