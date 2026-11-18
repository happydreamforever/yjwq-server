
#include "tabledef.h"


namespace tabledef
{

TableInitArg GetaccountgoldTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "accountgold";
	arg.mata_data.resize(6);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "accountgold_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_STRING;
	arg.mata_data[1].name = "plat_user_name";
	arg.mata_data[1].length = 64;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "gold";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "gold_history";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_LONG64;
	arg.mata_data[4].name = "last_get_gold_time";
	arg.mata_data[4].length = 8;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "authority_type";
	arg.mata_data[5].length = 4;

	return arg;
}

TableInitArg GetaccountidentityTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "accountidentity";
	arg.mata_data.resize(4);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "idAccountIdentity";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_STRING;
	arg.mata_data[1].name = "plat_user_name";
	arg.mata_data[1].length = 64;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "name";
	arg.mata_data[2].length = 20;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "identity_num";
	arg.mata_data[3].length = 20;

	return arg;
}

TableInitArg GetachieveTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "achieve";
	arg.mata_data.resize(11);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "role_achieve_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "achieve_id";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "record0";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "record1";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "is_complete";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "is_rewarded";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_LONG64;
	arg.mata_data[8].name = "active_time";
	arg.mata_data[8].length = 8;

	arg.mata_data[9].type = DATYPE_LONG64;
	arg.mata_data[9].name = "complete_time";
	arg.mata_data[9].length = 8;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "achieve_flag";
	arg.mata_data[10].length = 4;

	return arg;
}

TableInitArg GetblacklistsTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "blacklists";
	arg.mata_data.resize(8);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "hate_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "black_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "hate_uid";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "hate_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_CHAR;
	arg.mata_data[6].name = "hate_sex";
	arg.mata_data[6].length = 1;

	arg.mata_data[7].type = DATYPE_CHAR;
	arg.mata_data[7].name = "hate_prof";
	arg.mata_data[7].length = 1;

	return arg;
}

TableInitArg GetcampTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "camp";
	arg.mata_data.resize(9);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "idcamp";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "camp_type";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "role_count";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "guild_count";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "rich_level";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_LONG64;
	arg.mata_data[5].name = "earnings_end_time1";
	arg.mata_data[5].length = 8;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "earnings1";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_LONG64;
	arg.mata_data[7].name = "earnings_end_time2";
	arg.mata_data[7].length = 8;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "earnings2";
	arg.mata_data[8].length = 4;

	return arg;
}

TableInitArg GetcommandTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "command";
	arg.mata_data.resize(6);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "idcommand";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_STRING;
	arg.mata_data[1].name = "creator";
	arg.mata_data[1].length = 64;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "createtime";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_CHAR;
	arg.mata_data[3].name = "type";
	arg.mata_data[3].length = 1;

	arg.mata_data[4].type = DATYPE_STRING;
	arg.mata_data[4].name = "cmd";
	arg.mata_data[4].length = 256;

	arg.mata_data[5].type = DATYPE_LONG64;
	arg.mata_data[5].name = "confirmtime";
	arg.mata_data[5].length = 8;

	return arg;
}

TableInitArg GetcrossrecordTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "crossrecord";
	arg.mata_data.resize(8);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idcrossrecord";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "role_name";
	arg.mata_data[2].length = 32;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "level";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_CHAR;
	arg.mata_data[4].name = "sex";
	arg.mata_data[4].length = 1;

	arg.mata_data[5].type = DATYPE_CHAR;
	arg.mata_data[5].name = "prof";
	arg.mata_data[5].length = 1;

	arg.mata_data[6].type = DATYPE_CHAR;
	arg.mata_data[6].name = "camp";
	arg.mata_data[6].length = 1;

	arg.mata_data[7].type = DATYPE_STRING;
	arg.mata_data[7].name = "record_data";
	arg.mata_data[7].length = 128;

	return arg;
}

TableInitArg GetcrossstatusTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "crossstatus";
	arg.mata_data.resize(3);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idcrossstatus";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_LONG64;
	arg.mata_data[1].name = "FOR_INDEX";
	arg.mata_data[1].length = 8;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "last_update_dayid";
	arg.mata_data[2].length = 4;

	return arg;
}

TableInitArg GetdailyfindTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "dailyfind";
	arg.mata_data.resize(8);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "iddailyfind";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "FOR_INDEX";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "find_time";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "role_level";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "find_index";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "param";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_LONG64;
	arg.mata_data[7].name = "param1";
	arg.mata_data[7].length = 8;

	return arg;
}

TableInitArg GetenemyTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "enemy";
	arg.mata_data.resize(10);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idenemy";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "FOR_INDEX";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "enemy_gamename";
	arg.mata_data[3].length = 32;

	arg.mata_data[4].type = DATYPE_CHAR;
	arg.mata_data[4].name = "enemy_prof";
	arg.mata_data[4].length = 1;

	arg.mata_data[5].type = DATYPE_CHAR;
	arg.mata_data[5].name = "enemy_sex";
	arg.mata_data[5].length = 1;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "enemy_uid";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "kill_count";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_LONG64;
	arg.mata_data[8].name = "last_kill_time";
	arg.mata_data[8].length = 8;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "enemy_index";
	arg.mata_data[9].length = 4;

	return arg;
}

TableInitArg GetfriendsTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "friends";
	arg.mata_data.resize(11);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idfriend";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "FOR_INDEX";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_CHAR;
	arg.mata_data[3].name = "friend_prof";
	arg.mata_data[3].length = 1;

	arg.mata_data[4].type = DATYPE_CHAR;
	arg.mata_data[4].name = "friend_sex";
	arg.mata_data[4].length = 1;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "friend_gamename";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "friend_uid";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "intimacy";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "team_today_intimacy";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "friend_index";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_STRING;
	arg.mata_data[10].name = "ftag";
	arg.mata_data[10].length = 32;

	return arg;
}

TableInitArg GetguildTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guild";
	arg.mata_data.resize(36);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "guild_id_inc";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "guild_name";
	arg.mata_data[2].length = 32;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "create_time";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "guild_level";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "guild_exp";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "xiangfang_level";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "jianzhu_level1";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "jianzhu_exp1";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "jianzhu_level2";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "jianzhu_exp2";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "jianzhu_level3";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "jianzhu_exp3";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "jianzhu_level4";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_INT;
	arg.mata_data[14].name = "jianzhu_exp4";
	arg.mata_data[14].length = 4;

	arg.mata_data[15].type = DATYPE_INT;
	arg.mata_data[15].name = "camp";
	arg.mata_data[15].length = 4;

	arg.mata_data[16].type = DATYPE_STRING;
	arg.mata_data[16].name = "notice";
	arg.mata_data[16].length = 128;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "storage_use_limit";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_INT;
	arg.mata_data[18].name = "shop_use_limit";
	arg.mata_data[18].length = 4;

	arg.mata_data[19].type = DATYPE_INT;
	arg.mata_data[19].name = "boss_level";
	arg.mata_data[19].length = 4;

	arg.mata_data[20].type = DATYPE_LONG64;
	arg.mata_data[20].name = "boss_exp";
	arg.mata_data[20].length = 8;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "boss_growup_value";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_LONG64;
	arg.mata_data[22].name = "last_update_dayid";
	arg.mata_data[22].length = 8;

	arg.mata_data[23].type = DATYPE_INT;
	arg.mata_data[23].name = "warning_dismiss_days";
	arg.mata_data[23].length = 4;

	arg.mata_data[24].type = DATYPE_INT;
	arg.mata_data[24].name = "applyfor_setup";
	arg.mata_data[24].length = 4;

	arg.mata_data[25].type = DATYPE_CHAR;
	arg.mata_data[25].name = "boss_call_day_count";
	arg.mata_data[25].length = 1;

	arg.mata_data[26].type = DATYPE_LONG64;
	arg.mata_data[26].name = "last_active_time";
	arg.mata_data[26].length = 8;

	arg.mata_data[27].type = DATYPE_INT;
	arg.mata_data[27].name = "guild_task_score";
	arg.mata_data[27].length = 4;

	arg.mata_data[28].type = DATYPE_INT;
	arg.mata_data[28].name = "tianci_tongbi_day_count";
	arg.mata_data[28].length = 4;

	arg.mata_data[29].type = DATYPE_INT;
	arg.mata_data[29].name = "auto_kickout_setup";
	arg.mata_data[29].length = 4;

	arg.mata_data[30].type = DATYPE_INT;
	arg.mata_data[30].name = "tower_defend_daycount";
	arg.mata_data[30].length = 4;

	arg.mata_data[31].type = DATYPE_INT;
	arg.mata_data[31].name = "guild_max_capability";
	arg.mata_data[31].length = 4;

	arg.mata_data[32].type = DATYPE_INT;
	arg.mata_data[32].name = "personal_tower_defend_max_wave";
	arg.mata_data[32].length = 4;

	arg.mata_data[33].type = DATYPE_INT;
	arg.mata_data[33].name = "personal_equip_fb_max_layer";
	arg.mata_data[33].length = 4;

	arg.mata_data[34].type = DATYPE_INT;
	arg.mata_data[34].name = "today_kill_shenjiang_flag";
	arg.mata_data[34].length = 4;

	arg.mata_data[35].type = DATYPE_INT;
	arg.mata_data[35].name = "csqd_kill_boss_count";
	arg.mata_data[35].length = 4;

	return arg;
}

TableInitArg GetguildachieveTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildachieve";
	arg.mata_data.resize(7);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguildachieve";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "achieve_id";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "record_value";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_CHAR;
	arg.mata_data[5].name = "is_complete";
	arg.mata_data[5].length = 1;

	arg.mata_data[6].type = DATYPE_LONG64;
	arg.mata_data[6].name = "complete_time";
	arg.mata_data[6].length = 8;

	return arg;
}

TableInitArg GetguildapplyforTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildapplyfor";
	arg.mata_data.resize(14);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguildapplyfor";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "apply_for_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "uid";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "role_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_STRING;
	arg.mata_data[6].name = "plat_name";
	arg.mata_data[6].length = 64;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "level";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "prof";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "sex";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_CHAR;
	arg.mata_data[10].name = "vip_type";
	arg.mata_data[10].length = 1;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "vip_level";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "capability";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_LONG64;
	arg.mata_data[13].name = "applyfor_time";
	arg.mata_data[13].length = 8;

	return arg;
}

TableInitArg GetguildeventTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildevent";
	arg.mata_data.resize(15);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguildevent";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "event_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "event_type";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "event_owner";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "event_owner_post";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_LONG64;
	arg.mata_data[7].name = "event_time";
	arg.mata_data[7].length = 8;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "big_event";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "cannot_remove";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "param0";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "param1";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "param2";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "param3";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_STRING;
	arg.mata_data[14].name = "sparam0";
	arg.mata_data[14].length = 32;

	return arg;
}

TableInitArg GetguildmemberTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildmember";
	arg.mata_data.resize(23);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguildmember";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "member_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "uid";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "role_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_STRING;
	arg.mata_data[6].name = "plat_name";
	arg.mata_data[6].length = 64;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "level";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "sex";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "prof";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "post";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "gongxian";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "total_gongxian";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "zhangong";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_INT;
	arg.mata_data[14].name = "caifu";
	arg.mata_data[14].length = 4;

	arg.mata_data[15].type = DATYPE_INT;
	arg.mata_data[15].name = "capability";
	arg.mata_data[15].length = 4;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "vip_type";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "vip_level";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_LONG64;
	arg.mata_data[18].name = "join_time";
	arg.mata_data[18].length = 8;

	arg.mata_data[19].type = DATYPE_LONG64;
	arg.mata_data[19].name = "last_login_time";
	arg.mata_data[19].length = 8;

	arg.mata_data[20].type = DATYPE_INT;
	arg.mata_data[20].name = "guild_task_luck";
	arg.mata_data[20].length = 4;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "blessing_count";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_INT;
	arg.mata_data[22].name = "be_blessing_count";
	arg.mata_data[22].length = 4;

	return arg;
}

TableInitArg GetguildstorageTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildstorage";
	arg.mata_data.resize(9);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguildstorage";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "item_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "item_id";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_CHAR;
	arg.mata_data[5].name = "item_is_bind";
	arg.mata_data[5].length = 1;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "item_num";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_LONG64;
	arg.mata_data[7].name = "item_invalid_time";
	arg.mata_data[7].length = 8;

	arg.mata_data[8].type = DATYPE_STRING;
	arg.mata_data[8].name = "item_param";
	arg.mata_data[8].length = 1024;

	return arg;
}

TableInitArg GetguildunionTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildunion";
	arg.mata_data.resize(4);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguild_union";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id_1";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "guild_id_2";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	return arg;
}

TableInitArg Getguildunion_applyforTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "guildunion_applyfor";
	arg.mata_data.resize(5);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idguildunion_applyfor";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "guild_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "applyfor_guild_id";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "applyfor_time";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_LONG64;
	arg.mata_data[4].name = "FOR_INDEX";
	arg.mata_data[4].length = 8;

	return arg;
}

TableInitArg GethotkeyTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "hotkey";
	arg.mata_data.resize(6);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "hotkey_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "hotkey_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_CHAR;
	arg.mata_data[4].name = "hotkey_item_type";
	arg.mata_data[4].length = 1;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "hotkey_item_id";
	arg.mata_data[5].length = 4;

	return arg;
}

TableInitArg GetitemlistTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "itemlist";
	arg.mata_data.resize(11);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "iditemlist";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "itemlist_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "item_id";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_CHAR;
	arg.mata_data[5].name = "is_bind";
	arg.mata_data[5].length = 1;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "num";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_LONG64;
	arg.mata_data[7].name = "invalid_time";
	arg.mata_data[7].length = 8;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "gold_price";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_STRING;
	arg.mata_data[9].name = "param";
	arg.mata_data[9].length = 1024;

	arg.mata_data[10].type = DATYPE_STRING;
	arg.mata_data[10].name = "special_param";
	arg.mata_data[10].length = 1024;

	return arg;
}

TableInitArg GetlingmaiTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "lingmai";
	arg.mata_data.resize(12);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idlingmai";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_LONG64;
	arg.mata_data[1].name = "unique_id";
	arg.mata_data[1].length = 8;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "owner_uid";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "owner_name";
	arg.mata_data[3].length = 32;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "owner_level";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "owner_camp";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "lingmai_type";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "reward_index";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "scene_id";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "pos_x";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "pos_y";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_LONG64;
	arg.mata_data[11].name = "plant_timestamp";
	arg.mata_data[11].length = 8;

	return arg;
}

TableInitArg GetloginTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "login";
	arg.mata_data.resize(10);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "login_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_STRING;
	arg.mata_data[1].name = "plat_user_name";
	arg.mata_data[1].length = 64;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "db_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "role_id_1";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "role_id_2";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "role_id_3";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_LONG64;
	arg.mata_data[6].name = "lastlogintime";
	arg.mata_data[6].length = 8;

	arg.mata_data[7].type = DATYPE_LONG64;
	arg.mata_data[7].name = "createtime";
	arg.mata_data[7].length = 8;

	arg.mata_data[8].type = DATYPE_LONG64;
	arg.mata_data[8].name = "forbidtime";
	arg.mata_data[8].length = 8;

	arg.mata_data[9].type = DATYPE_CHAR;
	arg.mata_data[9].name = "is_anti_wallow";
	arg.mata_data[9].length = 1;

	return arg;
}

TableInitArg GetmailTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "mail";
	arg.mata_data.resize(32);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idmail";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "uid";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "mail_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "sender_uid";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "sender_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_LONG64;
	arg.mata_data[6].name = "recv_time";
	arg.mata_data[6].length = 8;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "kind";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "is_read";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "is_lock";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "coin";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "coin_bind";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "gold";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "gold_bind";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_STRING;
	arg.mata_data[14].name = "subject";
	arg.mata_data[14].length = 128;

	arg.mata_data[15].type = DATYPE_STRING;
	arg.mata_data[15].name = "content";
	arg.mata_data[15].length = 512;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "item_id1";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_CHAR;
	arg.mata_data[17].name = "item_is_bind1";
	arg.mata_data[17].length = 1;

	arg.mata_data[18].type = DATYPE_INT;
	arg.mata_data[18].name = "item_num1";
	arg.mata_data[18].length = 4;

	arg.mata_data[19].type = DATYPE_LONG64;
	arg.mata_data[19].name = "item_invalid_time1";
	arg.mata_data[19].length = 8;

	arg.mata_data[20].type = DATYPE_STRING;
	arg.mata_data[20].name = "item_param1";
	arg.mata_data[20].length = 1024;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "item_id2";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_CHAR;
	arg.mata_data[22].name = "item_is_bind2";
	arg.mata_data[22].length = 1;

	arg.mata_data[23].type = DATYPE_INT;
	arg.mata_data[23].name = "item_num2";
	arg.mata_data[23].length = 4;

	arg.mata_data[24].type = DATYPE_LONG64;
	arg.mata_data[24].name = "item_invalid_time2";
	arg.mata_data[24].length = 8;

	arg.mata_data[25].type = DATYPE_STRING;
	arg.mata_data[25].name = "item_param2";
	arg.mata_data[25].length = 1024;

	arg.mata_data[26].type = DATYPE_INT;
	arg.mata_data[26].name = "item_id3";
	arg.mata_data[26].length = 4;

	arg.mata_data[27].type = DATYPE_CHAR;
	arg.mata_data[27].name = "item_is_bind3";
	arg.mata_data[27].length = 1;

	arg.mata_data[28].type = DATYPE_INT;
	arg.mata_data[28].name = "item_num3";
	arg.mata_data[28].length = 4;

	arg.mata_data[29].type = DATYPE_LONG64;
	arg.mata_data[29].name = "item_invalid_time3";
	arg.mata_data[29].length = 8;

	arg.mata_data[30].type = DATYPE_STRING;
	arg.mata_data[30].name = "item_param3";
	arg.mata_data[30].length = 1024;

	arg.mata_data[31].type = DATYPE_STRING;
	arg.mata_data[31].name = "virtual_item_data";
	arg.mata_data[31].length = 128;

	return arg;
}

TableInitArg GetmountTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "mount";
	arg.mata_data.resize(32);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idmount";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "mount_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "mount_id";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "mount_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "strength_level";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "strength_lucky_val";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "grade";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "grade_bless_val";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "used_imageid";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "max_hp";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "gongji";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "fangyu";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_INT;
	arg.mata_data[14].name = "shanbi";
	arg.mata_data[14].length = 4;

	arg.mata_data[15].type = DATYPE_INT;
	arg.mata_data[15].name = "mingzhong";
	arg.mata_data[15].length = 4;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "baoji";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "jianren";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_INT;
	arg.mata_data[18].name = "movespeed";
	arg.mata_data[18].length = 4;

	arg.mata_data[19].type = DATYPE_INT;
	arg.mata_data[19].name = "attr_flag";
	arg.mata_data[19].length = 4;

	arg.mata_data[20].type = DATYPE_INT;
	arg.mata_data[20].name = "zz_maxhp";
	arg.mata_data[20].length = 4;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "zz_gongji";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_INT;
	arg.mata_data[22].name = "zz_fangyu";
	arg.mata_data[22].length = 4;

	arg.mata_data[23].type = DATYPE_INT;
	arg.mata_data[23].name = "zz_shanbi";
	arg.mata_data[23].length = 4;

	arg.mata_data[24].type = DATYPE_INT;
	arg.mata_data[24].name = "zz_mingzhong";
	arg.mata_data[24].length = 4;

	arg.mata_data[25].type = DATYPE_INT;
	arg.mata_data[25].name = "zz_baoji";
	arg.mata_data[25].length = 4;

	arg.mata_data[26].type = DATYPE_INT;
	arg.mata_data[26].name = "zz_jianren";
	arg.mata_data[26].length = 4;

	arg.mata_data[27].type = DATYPE_INT;
	arg.mata_data[27].name = "zz_up_val";
	arg.mata_data[27].length = 4;

	arg.mata_data[28].type = DATYPE_INT;
	arg.mata_data[28].name = "zizhi";
	arg.mata_data[28].length = 4;

	arg.mata_data[29].type = DATYPE_INT;
	arg.mata_data[29].name = "cur_liedan_index";
	arg.mata_data[29].length = 4;

	arg.mata_data[30].type = DATYPE_INT;
	arg.mata_data[30].name = "today_liedan_times";
	arg.mata_data[30].length = 4;

	arg.mata_data[31].type = DATYPE_STRING;
	arg.mata_data[31].name = "liedanlist";
	arg.mata_data[31].length = 128;

	return arg;
}

TableInitArg GetofflineregisterTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "offlineregister";
	arg.mata_data.resize(8);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idofflineregister";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "role_name";
	arg.mata_data[2].length = 32;

	arg.mata_data[3].type = DATYPE_CHAR;
	arg.mata_data[3].name = "role_sex";
	arg.mata_data[3].length = 1;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "admire_num";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "contempt_num";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "last_divorce_time";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_CHAR;
	arg.mata_data[7].name = "clear_intimacy";
	arg.mata_data[7].length = 1;

	return arg;
}

TableInitArg GetpersonrankTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "personrank";
	arg.mata_data.resize(18);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idpersonrank";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "rank_index";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "uid";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "user_name";
	arg.mata_data[3].length = 32;

	arg.mata_data[4].type = DATYPE_STRING;
	arg.mata_data[4].name = "guild_name";
	arg.mata_data[4].length = 32;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "flexible_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "role_vip";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "role_sex";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "role_prof";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "role_camp";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "role_vip_level";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_LONG64;
	arg.mata_data[11].name = "role_exp";
	arg.mata_data[11].length = 8;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "role_level";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "rank_type";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_LONG64;
	arg.mata_data[14].name = "rank_value";
	arg.mata_data[14].length = 8;

	arg.mata_data[15].type = DATYPE_INT;
	arg.mata_data[15].name = "record_index";
	arg.mata_data[15].length = 4;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "flexible_int";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_LONG64;
	arg.mata_data[17].name = "flexible_ll";
	arg.mata_data[17].length = 8;

	return arg;
}

TableInitArg GetpetTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "pet";
	arg.mata_data.resize(35);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idpet";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "pet_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "pet_id";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "pet_name";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "attr_id";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "image_pet_id";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "zizhi";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "jingli";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "level";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_LONG64;
	arg.mata_data[11].name = "exp";
	arg.mata_data[11].length = 8;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "grow_level";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "grow_exp";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_INT;
	arg.mata_data[14].name = "hp";
	arg.mata_data[14].length = 4;

	arg.mata_data[15].type = DATYPE_INT;
	arg.mata_data[15].name = "convert_bless_val";
	arg.mata_data[15].length = 4;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "wuxing_level";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "wuxing_exp";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_INT;
	arg.mata_data[18].name = "liliang";
	arg.mata_data[18].length = 4;

	arg.mata_data[19].type = DATYPE_INT;
	arg.mata_data[19].name = "jingzhun";
	arg.mata_data[19].length = 4;

	arg.mata_data[20].type = DATYPE_INT;
	arg.mata_data[20].name = "tizhi";
	arg.mata_data[20].length = 4;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "minjie";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_INT;
	arg.mata_data[22].name = "maxhp";
	arg.mata_data[22].length = 4;

	arg.mata_data[23].type = DATYPE_INT;
	arg.mata_data[23].name = "maxmp";
	arg.mata_data[23].length = 4;

	arg.mata_data[24].type = DATYPE_INT;
	arg.mata_data[24].name = "gongji";
	arg.mata_data[24].length = 4;

	arg.mata_data[25].type = DATYPE_INT;
	arg.mata_data[25].name = "fangyu";
	arg.mata_data[25].length = 4;

	arg.mata_data[26].type = DATYPE_INT;
	arg.mata_data[26].name = "shanbi";
	arg.mata_data[26].length = 4;

	arg.mata_data[27].type = DATYPE_INT;
	arg.mata_data[27].name = "mingzhong";
	arg.mata_data[27].length = 4;

	arg.mata_data[28].type = DATYPE_INT;
	arg.mata_data[28].name = "baoji";
	arg.mata_data[28].length = 4;

	arg.mata_data[29].type = DATYPE_INT;
	arg.mata_data[29].name = "jianren";
	arg.mata_data[29].length = 4;

	arg.mata_data[30].type = DATYPE_STRING;
	arg.mata_data[30].name = "roll_info";
	arg.mata_data[30].length = 128;

	arg.mata_data[31].type = DATYPE_STRING;
	arg.mata_data[31].name = "passive_skill";
	arg.mata_data[31].length = 512;

	arg.mata_data[32].type = DATYPE_STRING;
	arg.mata_data[32].name = "active_skill";
	arg.mata_data[32].length = 512;

	arg.mata_data[33].type = DATYPE_INT;
	arg.mata_data[33].name = "lingxue_ver";
	arg.mata_data[33].length = 4;

	arg.mata_data[34].type = DATYPE_STRING;
	arg.mata_data[34].name = "lingxue";
	arg.mata_data[34].length = 256;

	return arg;
}

TableInitArg GetpublicnoticeTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "publicnotice";
	arg.mata_data.resize(12);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "idpublicnotice";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_STRING;
	arg.mata_data[1].name = "creator";
	arg.mata_data[1].length = 64;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "createtime";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "begin_send_time";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_LONG64;
	arg.mata_data[4].name = "send_interval";
	arg.mata_data[4].length = 8;

	arg.mata_data[5].type = DATYPE_LONG64;
	arg.mata_data[5].name = "end_send_time";
	arg.mata_data[5].length = 8;

	arg.mata_data[6].type = DATYPE_LONG64;
	arg.mata_data[6].name = "next_send_time";
	arg.mata_data[6].length = 8;

	arg.mata_data[7].type = DATYPE_STRING;
	arg.mata_data[7].name = "content";
	arg.mata_data[7].length = 512;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "type";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "color";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "is_forbid";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "is_urgent";
	arg.mata_data[11].length = 4;

	return arg;
}

TableInitArg GetpublicsaleTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "publicsale";
	arg.mata_data.resize(19);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idpublicsale";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "seller_uid";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "seller_name";
	arg.mata_data[2].length = 32;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "sale_index";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_LONG64;
	arg.mata_data[4].name = "FOR_INDEX";
	arg.mata_data[4].length = 8;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "item_id";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_CHAR;
	arg.mata_data[6].name = "item_is_bind";
	arg.mata_data[6].length = 1;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "item_sale_type";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "item_num";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "color";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "level";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "prof";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "coin_price";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "gold_price";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_INT;
	arg.mata_data[14].name = "sale_money";
	arg.mata_data[14].length = 4;

	arg.mata_data[15].type = DATYPE_LONG64;
	arg.mata_data[15].name = "sale_time";
	arg.mata_data[15].length = 8;

	arg.mata_data[16].type = DATYPE_LONG64;
	arg.mata_data[16].name = "due_time";
	arg.mata_data[16].length = 8;

	arg.mata_data[17].type = DATYPE_LONG64;
	arg.mata_data[17].name = "item_invalid_time";
	arg.mata_data[17].length = 8;

	arg.mata_data[18].type = DATYPE_STRING;
	arg.mata_data[18].name = "item_param";
	arg.mata_data[18].length = 1024;

	return arg;
}

TableInitArg GetroleTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "role";
	arg.mata_data.resize(16);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "role_inc_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "role_name";
	arg.mata_data[2].length = 32;

	arg.mata_data[3].type = DATYPE_CHAR;
	arg.mata_data[3].name = "avatar";
	arg.mata_data[3].length = 1;

	arg.mata_data[4].type = DATYPE_CHAR;
	arg.mata_data[4].name = "sex";
	arg.mata_data[4].length = 1;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "scene_id";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "last_scene_id";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "level";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "professional";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_LONG64;
	arg.mata_data[9].name = "create_time";
	arg.mata_data[9].length = 8;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "online_time";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_CHAR;
	arg.mata_data[11].name = "is_online";
	arg.mata_data[11].length = 1;

	arg.mata_data[12].type = DATYPE_LONG64;
	arg.mata_data[12].name = "last_save_time";
	arg.mata_data[12].length = 8;

	arg.mata_data[13].type = DATYPE_CHAR;
	arg.mata_data[13].name = "country";
	arg.mata_data[13].length = 1;

	arg.mata_data[14].type = DATYPE_CHAR;
	arg.mata_data[14].name = "is_chongzhi";
	arg.mata_data[14].length = 1;

	arg.mata_data[15].type = DATYPE_CHAR;
	arg.mata_data[15].name = "is_micro_pc";
	arg.mata_data[15].length = 1;

	return arg;
}

TableInitArg Getrole_attr_detailTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "role_attr_detail";
	arg.mata_data.resize(65);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "role_attr_detail_id";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "attr_data";
	arg.mata_data[2].length = 4096;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "role_name";
	arg.mata_data[3].length = 32;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "level";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_CHAR;
	arg.mata_data[5].name = "sex";
	arg.mata_data[5].length = 1;

	arg.mata_data[6].type = DATYPE_CHAR;
	arg.mata_data[6].name = "prof";
	arg.mata_data[6].length = 1;

	arg.mata_data[7].type = DATYPE_CHAR;
	arg.mata_data[7].name = "camp";
	arg.mata_data[7].length = 1;

	arg.mata_data[8].type = DATYPE_LONG64;
	arg.mata_data[8].name = "gold";
	arg.mata_data[8].length = 8;

	arg.mata_data[9].type = DATYPE_LONG64;
	arg.mata_data[9].name = "gold_bind";
	arg.mata_data[9].length = 8;

	arg.mata_data[10].type = DATYPE_LONG64;
	arg.mata_data[10].name = "coin";
	arg.mata_data[10].length = 8;

	arg.mata_data[11].type = DATYPE_LONG64;
	arg.mata_data[11].name = "coin_bind";
	arg.mata_data[11].length = 8;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "guild_id";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_STRING;
	arg.mata_data[13].name = "guild_name";
	arg.mata_data[13].length = 32;

	arg.mata_data[14].type = DATYPE_CHAR;
	arg.mata_data[14].name = "avatar";
	arg.mata_data[14].length = 1;

	arg.mata_data[15].type = DATYPE_CHAR;
	arg.mata_data[15].name = "vip_type";
	arg.mata_data[15].length = 1;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "evil";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "hp";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_INT;
	arg.mata_data[18].name = "max_hp";
	arg.mata_data[18].length = 4;

	arg.mata_data[19].type = DATYPE_INT;
	arg.mata_data[19].name = "mp";
	arg.mata_data[19].length = 4;

	arg.mata_data[20].type = DATYPE_INT;
	arg.mata_data[20].name = "max_mp";
	arg.mata_data[20].length = 4;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "gongji";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_INT;
	arg.mata_data[22].name = "fangyu";
	arg.mata_data[22].length = 4;

	arg.mata_data[23].type = DATYPE_INT;
	arg.mata_data[23].name = "mingzhong";
	arg.mata_data[23].length = 4;

	arg.mata_data[24].type = DATYPE_INT;
	arg.mata_data[24].name = "shanbi";
	arg.mata_data[24].length = 4;

	arg.mata_data[25].type = DATYPE_INT;
	arg.mata_data[25].name = "baoji";
	arg.mata_data[25].length = 4;

	arg.mata_data[26].type = DATYPE_INT;
	arg.mata_data[26].name = "jianren";
	arg.mata_data[26].length = 4;

	arg.mata_data[27].type = DATYPE_INT;
	arg.mata_data[27].name = "capability";
	arg.mata_data[27].length = 4;

	arg.mata_data[28].type = DATYPE_INT;
	arg.mata_data[28].name = "max_capability";
	arg.mata_data[28].length = 4;

	arg.mata_data[29].type = DATYPE_INT;
	arg.mata_data[29].name = "lover_uid";
	arg.mata_data[29].length = 4;

	arg.mata_data[30].type = DATYPE_STRING;
	arg.mata_data[30].name = "lover_name";
	arg.mata_data[30].length = 32;

	arg.mata_data[31].type = DATYPE_CHAR;
	arg.mata_data[31].name = "authority_type";
	arg.mata_data[31].length = 1;

	arg.mata_data[32].type = DATYPE_CHAR;
	arg.mata_data[32].name = "calling_petindex";
	arg.mata_data[32].length = 1;

	arg.mata_data[33].type = DATYPE_LONG64;
	arg.mata_data[33].name = "forbid_talk_time";
	arg.mata_data[33].length = 8;

	arg.mata_data[34].type = DATYPE_STRING;
	arg.mata_data[34].name = "sublock_pw";
	arg.mata_data[34].length = 64;

	arg.mata_data[35].type = DATYPE_INT;
	arg.mata_data[35].name = "rolechest_data_len";
	arg.mata_data[35].length = 4;

	arg.mata_data[36].type = DATYPE_STRING;
	arg.mata_data[36].name = "mentality_data";
	arg.mata_data[36].length = 512;

	arg.mata_data[37].type = DATYPE_STRING;
	arg.mata_data[37].name = "vip_data";
	arg.mata_data[37].length = 128;

	arg.mata_data[38].type = DATYPE_STRING;
	arg.mata_data[38].name = "active_degree_data";
	arg.mata_data[38].length = 128;

	arg.mata_data[39].type = DATYPE_STRING;
	arg.mata_data[39].name = "roleshop_data";
	arg.mata_data[39].length = 128;

	arg.mata_data[40].type = DATYPE_STRING;
	arg.mata_data[40].name = "welfare_data";
	arg.mata_data[40].length = 128;

	arg.mata_data[41].type = DATYPE_STRING;
	arg.mata_data[41].name = "rolehangup_data";
	arg.mata_data[41].length = 256;

	arg.mata_data[42].type = DATYPE_STRING;
	arg.mata_data[42].name = "rolecustom_data";
	arg.mata_data[42].length = 128;

	arg.mata_data[43].type = DATYPE_STRING;
	arg.mata_data[43].name = "itemcolddown_data";
	arg.mata_data[43].length = 256;

	arg.mata_data[44].type = DATYPE_STRING;
	arg.mata_data[44].name = "roleguildshop_data";
	arg.mata_data[44].length = 128;

	arg.mata_data[45].type = DATYPE_STRING;
	arg.mata_data[45].name = "evaluate_data";
	arg.mata_data[45].length = 128;

	arg.mata_data[46].type = DATYPE_STRING;
	arg.mata_data[46].name = "monitor_data";
	arg.mata_data[46].length = 256;

	arg.mata_data[47].type = DATYPE_STRING;
	arg.mata_data[47].name = "mounttime_data";
	arg.mata_data[47].length = 512;

	arg.mata_data[48].type = DATYPE_STRING;
	arg.mata_data[48].name = "mysteryshop_data";
	arg.mata_data[48].length = 256;

	arg.mata_data[49].type = DATYPE_STRING;
	arg.mata_data[49].name = "title_data";
	arg.mata_data[49].length = 512;

	arg.mata_data[50].type = DATYPE_STRING;
	arg.mata_data[50].name = "husongtask_data";
	arg.mata_data[50].length = 32;

	arg.mata_data[51].type = DATYPE_STRING;
	arg.mata_data[51].name = "xianbangtask_data";
	arg.mata_data[51].length = 128;

	arg.mata_data[52].type = DATYPE_STRING;
	arg.mata_data[52].name = "roleactivity_data";
	arg.mata_data[52].length = 2048;

	arg.mata_data[53].type = DATYPE_STRING;
	arg.mata_data[53].name = "fbxianhunta_data";
	arg.mata_data[53].length = 64;

	arg.mata_data[54].type = DATYPE_STRING;
	arg.mata_data[54].name = "fbtowerdefend_data";
	arg.mata_data[54].length = 64;

	arg.mata_data[55].type = DATYPE_STRING;
	arg.mata_data[55].name = "guild_longhui_data";
	arg.mata_data[55].length = 32;

	arg.mata_data[56].type = DATYPE_LONG64;
	arg.mata_data[56].name = "last_single_chat_monitor_time";
	arg.mata_data[56].length = 8;

	arg.mata_data[57].type = DATYPE_STRING;
	arg.mata_data[57].name = "last_single_chat_monitor_msg";
	arg.mata_data[57].length = 512;

	arg.mata_data[58].type = DATYPE_LONG64;
	arg.mata_data[58].name = "last_world_chat_monitor_time";
	arg.mata_data[58].length = 8;

	arg.mata_data[59].type = DATYPE_STRING;
	arg.mata_data[59].name = "last_world_chat_monitor_msg";
	arg.mata_data[59].length = 128;

	arg.mata_data[60].type = DATYPE_LONG64;
	arg.mata_data[60].name = "last_mail_monitor_time";
	arg.mata_data[60].length = 8;

	arg.mata_data[61].type = DATYPE_STRING;
	arg.mata_data[61].name = "last_mail_monitor_subject";
	arg.mata_data[61].length = 128;

	arg.mata_data[62].type = DATYPE_INT;
	arg.mata_data[62].name = "today_online_time";
	arg.mata_data[62].length = 4;

	arg.mata_data[63].type = DATYPE_INT;
	arg.mata_data[63].name = "lastday_online_time";
	arg.mata_data[63].length = 4;

	arg.mata_data[64].type = DATYPE_INT;
	arg.mata_data[64].name = "xianjie_level";
	arg.mata_data[64].length = 4;

	return arg;
}

TableInitArg Getrole_attr_detail2TableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "role_attr_detail2";
	arg.mata_data.resize(21);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "role_attr_detail2_id";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_STRING;
	arg.mata_data[2].name = "friendsetting_data";
	arg.mata_data[2].length = 4096;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "rolechest_data";
	arg.mata_data[3].length = 8192;

	arg.mata_data[4].type = DATYPE_STRING;
	arg.mata_data[4].name = "effect_data";
	arg.mata_data[4].length = 4096;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "card_ver";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_STRING;
	arg.mata_data[6].name = "card_data";
	arg.mata_data[6].length = 4096;

	arg.mata_data[7].type = DATYPE_STRING;
	arg.mata_data[7].name = "equipfb_data";
	arg.mata_data[7].length = 512;

	arg.mata_data[8].type = DATYPE_STRING;
	arg.mata_data[8].name = "yuanlifb_common_data";
	arg.mata_data[8].length = 2048;

	arg.mata_data[9].type = DATYPE_STRING;
	arg.mata_data[9].name = "yuanlifb_jingying_data";
	arg.mata_data[9].length = 2048;

	arg.mata_data[10].type = DATYPE_STRING;
	arg.mata_data[10].name = "yuanlifb_autohook_data";
	arg.mata_data[10].length = 1024;

	arg.mata_data[11].type = DATYPE_STRING;
	arg.mata_data[11].name = "vip_chest_data";
	arg.mata_data[11].length = 512;

	arg.mata_data[12].type = DATYPE_STRING;
	arg.mata_data[12].name = "equip_suit_data";
	arg.mata_data[12].length = 128;

	arg.mata_data[13].type = DATYPE_STRING;
	arg.mata_data[13].name = "pet_image_data";
	arg.mata_data[13].length = 1024;

	arg.mata_data[14].type = DATYPE_STRING;
	arg.mata_data[14].name = "guild_task_data";
	arg.mata_data[14].length = 128;

	arg.mata_data[15].type = DATYPE_STRING;
	arg.mata_data[15].name = "xianjie_data";
	arg.mata_data[15].length = 32;

	arg.mata_data[16].type = DATYPE_STRING;
	arg.mata_data[16].name = "shenbing_data";
	arg.mata_data[16].length = 128;

	arg.mata_data[17].type = DATYPE_STRING;
	arg.mata_data[17].name = "gengu_data";
	arg.mata_data[17].length = 128;

	arg.mata_data[18].type = DATYPE_STRING;
	arg.mata_data[18].name = "autofb_data";
	arg.mata_data[18].length = 1024;

	arg.mata_data[19].type = DATYPE_STRING;
	arg.mata_data[19].name = "newequipfb_data";
	arg.mata_data[19].length = 1024;

	arg.mata_data[20].type = DATYPE_STRING;
	arg.mata_data[20].name = "xianjian_data";
	arg.mata_data[20].length = 32;

	return arg;
}

TableInitArg Getrole_id_mapTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "role_id_map";
	arg.mata_data.resize(2);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idrole_id_map";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "is_use";
	arg.mata_data[1].length = 4;

	return arg;
}

TableInitArg Getrole_name_mapTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "role_name_map";
	arg.mata_data.resize(5);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idrole_name_map";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "db_index";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "role_id";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_STRING;
	arg.mata_data[3].name = "role_name";
	arg.mata_data[3].length = 32;

	arg.mata_data[4].type = DATYPE_STRING;
	arg.mata_data[4].name = "plat_user_name";
	arg.mata_data[4].length = 64;

	return arg;
}

TableInitArg GetroleskillTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "roleskill";
	arg.mata_data.resize(7);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idroleskill";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "skill_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "skill_level";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "skill_id";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_LONG64;
	arg.mata_data[6].name = "last_perform_time";
	arg.mata_data[6].length = 8;

	return arg;
}

TableInitArg GetshizhuangTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "shizhuang";
	arg.mata_data.resize(14);

	arg.mata_data[0].type = DATYPE_INT;
	arg.mata_data[0].name = "idzhizhuang";
	arg.mata_data[0].length = 4;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "part";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "is_active";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "strength_level";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "lucky_val";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "select_seq";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "part_flag";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "is_active_part";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_LONG64;
	arg.mata_data[10].name = "active_sz_flag";
	arg.mata_data[10].length = 8;

	arg.mata_data[11].type = DATYPE_LONG64;
	arg.mata_data[11].name = "history_active_sz_flag";
	arg.mata_data[11].length = 8;

	arg.mata_data[12].type = DATYPE_STRING;
	arg.mata_data[12].name = "time_sz_list";
	arg.mata_data[12].length = 512;

	arg.mata_data[13].type = DATYPE_STRING;
	arg.mata_data[13].name = "fulu_list";
	arg.mata_data[13].length = 256;

	return arg;
}

TableInitArg GetsystemmailTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "systemmail";
	arg.mata_data.resize(28);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "systemmail_id";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "uid";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "recv_time";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "kind";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "is_read";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "is_lock";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "coin";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "coin_bind";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_INT;
	arg.mata_data[8].name = "gold";
	arg.mata_data[8].length = 4;

	arg.mata_data[9].type = DATYPE_INT;
	arg.mata_data[9].name = "gold_bind";
	arg.mata_data[9].length = 4;

	arg.mata_data[10].type = DATYPE_STRING;
	arg.mata_data[10].name = "subject";
	arg.mata_data[10].length = 128;

	arg.mata_data[11].type = DATYPE_STRING;
	arg.mata_data[11].name = "content";
	arg.mata_data[11].length = 512;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "item_id1";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_CHAR;
	arg.mata_data[13].name = "item_is_bind1";
	arg.mata_data[13].length = 1;

	arg.mata_data[14].type = DATYPE_INT;
	arg.mata_data[14].name = "item_num1";
	arg.mata_data[14].length = 4;

	arg.mata_data[15].type = DATYPE_LONG64;
	arg.mata_data[15].name = "item_invalid_time1";
	arg.mata_data[15].length = 8;

	arg.mata_data[16].type = DATYPE_STRING;
	arg.mata_data[16].name = "item_param1";
	arg.mata_data[16].length = 1024;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "item_id2";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_CHAR;
	arg.mata_data[18].name = "item_is_bind2";
	arg.mata_data[18].length = 1;

	arg.mata_data[19].type = DATYPE_INT;
	arg.mata_data[19].name = "item_num2";
	arg.mata_data[19].length = 4;

	arg.mata_data[20].type = DATYPE_LONG64;
	arg.mata_data[20].name = "item_invalid_time2";
	arg.mata_data[20].length = 8;

	arg.mata_data[21].type = DATYPE_STRING;
	arg.mata_data[21].name = "item_param2";
	arg.mata_data[21].length = 1024;

	arg.mata_data[22].type = DATYPE_INT;
	arg.mata_data[22].name = "item_id3";
	arg.mata_data[22].length = 4;

	arg.mata_data[23].type = DATYPE_CHAR;
	arg.mata_data[23].name = "item_is_bind3";
	arg.mata_data[23].length = 1;

	arg.mata_data[24].type = DATYPE_INT;
	arg.mata_data[24].name = "item_num3";
	arg.mata_data[24].length = 4;

	arg.mata_data[25].type = DATYPE_LONG64;
	arg.mata_data[25].name = "item_invalid_time3";
	arg.mata_data[25].length = 8;

	arg.mata_data[26].type = DATYPE_STRING;
	arg.mata_data[26].name = "item_param3";
	arg.mata_data[26].length = 1024;

	arg.mata_data[27].type = DATYPE_STRING;
	arg.mata_data[27].name = "virtual_item_data";
	arg.mata_data[27].length = 128;

	return arg;
}

TableInitArg Getsystemmail_eventTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "systemmail_event";
	arg.mata_data.resize(26);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idevent";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "condition_type";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "condition_param";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "recv_time";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "coin";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "coin_bind";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "gold";
	arg.mata_data[6].length = 4;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "gold_bind";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_STRING;
	arg.mata_data[8].name = "subject";
	arg.mata_data[8].length = 128;

	arg.mata_data[9].type = DATYPE_STRING;
	arg.mata_data[9].name = "content";
	arg.mata_data[9].length = 512;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "item_id1";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_CHAR;
	arg.mata_data[11].name = "item_is_bind1";
	arg.mata_data[11].length = 1;

	arg.mata_data[12].type = DATYPE_INT;
	arg.mata_data[12].name = "item_num1";
	arg.mata_data[12].length = 4;

	arg.mata_data[13].type = DATYPE_LONG64;
	arg.mata_data[13].name = "item_invalid_time1";
	arg.mata_data[13].length = 8;

	arg.mata_data[14].type = DATYPE_STRING;
	arg.mata_data[14].name = "item_param1";
	arg.mata_data[14].length = 1024;

	arg.mata_data[15].type = DATYPE_INT;
	arg.mata_data[15].name = "item_id2";
	arg.mata_data[15].length = 4;

	arg.mata_data[16].type = DATYPE_CHAR;
	arg.mata_data[16].name = "item_is_bind2";
	arg.mata_data[16].length = 1;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "item_num2";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_LONG64;
	arg.mata_data[18].name = "item_invalid_time2";
	arg.mata_data[18].length = 8;

	arg.mata_data[19].type = DATYPE_STRING;
	arg.mata_data[19].name = "item_param2";
	arg.mata_data[19].length = 1024;

	arg.mata_data[20].type = DATYPE_INT;
	arg.mata_data[20].name = "item_id3";
	arg.mata_data[20].length = 4;

	arg.mata_data[21].type = DATYPE_CHAR;
	arg.mata_data[21].name = "item_is_bind3";
	arg.mata_data[21].length = 1;

	arg.mata_data[22].type = DATYPE_INT;
	arg.mata_data[22].name = "item_num3";
	arg.mata_data[22].length = 4;

	arg.mata_data[23].type = DATYPE_LONG64;
	arg.mata_data[23].name = "item_invalid_time3";
	arg.mata_data[23].length = 8;

	arg.mata_data[24].type = DATYPE_STRING;
	arg.mata_data[24].name = "item_param3";
	arg.mata_data[24].length = 1024;

	arg.mata_data[25].type = DATYPE_STRING;
	arg.mata_data[25].name = "virtual_item_data";
	arg.mata_data[25].length = 128;

	return arg;
}

TableInitArg GettaskphaseTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "taskphase";
	arg.mata_data.resize(6);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idtaskphase";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "taskphase_index";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "task_id";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "taskphase_data";
	arg.mata_data[5].length = 2048;

	return arg;
}

TableInitArg GettaskrecorderTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "taskrecorder";
	arg.mata_data.resize(7);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idtaskrecorder";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "role_id";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "task_id";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_LONG64;
	arg.mata_data[3].name = "FOR_INDEX";
	arg.mata_data[3].length = 8;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "total_num";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_LONG64;
	arg.mata_data[5].name = "day_time";
	arg.mata_data[5].length = 8;

	arg.mata_data[6].type = DATYPE_INT;
	arg.mata_data[6].name = "day_num";
	arg.mata_data[6].length = 4;

	return arg;
}

TableInitArg GetteamrankTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "teamrank";
	arg.mata_data.resize(15);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idteamrank";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_INT;
	arg.mata_data[1].name = "rank_index";
	arg.mata_data[1].length = 4;

	arg.mata_data[2].type = DATYPE_INT;
	arg.mata_data[2].name = "uid1";
	arg.mata_data[2].length = 4;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "uid2";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_INT;
	arg.mata_data[4].name = "uid3";
	arg.mata_data[4].length = 4;

	arg.mata_data[5].type = DATYPE_STRING;
	arg.mata_data[5].name = "user_name1";
	arg.mata_data[5].length = 32;

	arg.mata_data[6].type = DATYPE_STRING;
	arg.mata_data[6].name = "user_name2";
	arg.mata_data[6].length = 32;

	arg.mata_data[7].type = DATYPE_STRING;
	arg.mata_data[7].name = "user_name3";
	arg.mata_data[7].length = 32;

	arg.mata_data[8].type = DATYPE_CHAR;
	arg.mata_data[8].name = "camp1";
	arg.mata_data[8].length = 1;

	arg.mata_data[9].type = DATYPE_CHAR;
	arg.mata_data[9].name = "camp2";
	arg.mata_data[9].length = 1;

	arg.mata_data[10].type = DATYPE_CHAR;
	arg.mata_data[10].name = "camp3";
	arg.mata_data[10].length = 1;

	arg.mata_data[11].type = DATYPE_INT;
	arg.mata_data[11].name = "rank_type";
	arg.mata_data[11].length = 4;

	arg.mata_data[12].type = DATYPE_LONG64;
	arg.mata_data[12].name = "rank_value";
	arg.mata_data[12].length = 8;

	arg.mata_data[13].type = DATYPE_INT;
	arg.mata_data[13].name = "flexible_int";
	arg.mata_data[13].length = 4;

	arg.mata_data[14].type = DATYPE_LONG64;
	arg.mata_data[14].name = "flexible_ll";
	arg.mata_data[14].length = 8;

	return arg;
}

TableInitArg GetworldstatusTableDef()
{
	TableInitArg arg;
	arg.table_id = 0;
	arg.key_id_index = 0;
	arg.table_name = "worldstatus";
	arg.mata_data.resize(23);

	arg.mata_data[0].type = DATYPE_LONG64;
	arg.mata_data[0].name = "idworldstatus";
	arg.mata_data[0].length = 8;

	arg.mata_data[1].type = DATYPE_LONG64;
	arg.mata_data[1].name = "FOR_INDEX";
	arg.mata_data[1].length = 8;

	arg.mata_data[2].type = DATYPE_LONG64;
	arg.mata_data[2].name = "start_time";
	arg.mata_data[2].length = 8;

	arg.mata_data[3].type = DATYPE_INT;
	arg.mata_data[3].name = "world_time";
	arg.mata_data[3].length = 4;

	arg.mata_data[4].type = DATYPE_LONG64;
	arg.mata_data[4].name = "last_update_dayid";
	arg.mata_data[4].length = 8;

	arg.mata_data[5].type = DATYPE_INT;
	arg.mata_data[5].name = "xianmengzhan_mengzhu_id";
	arg.mata_data[5].length = 4;

	arg.mata_data[6].type = DATYPE_STRING;
	arg.mata_data[6].name = "cur_shop_limit_item_list";
	arg.mata_data[6].length = 256;

	arg.mata_data[7].type = DATYPE_INT;
	arg.mata_data[7].name = "cur_shop_limit_item_reset_mark";
	arg.mata_data[7].length = 4;

	arg.mata_data[8].type = DATYPE_STRING;
	arg.mata_data[8].name = "mingrentang_data";
	arg.mata_data[8].length = 512;

	arg.mata_data[9].type = DATYPE_STRING;
	arg.mata_data[9].name = "toprank_data";
	arg.mata_data[9].length = 2048;

	arg.mata_data[10].type = DATYPE_INT;
	arg.mata_data[10].name = "worldevent_ver";
	arg.mata_data[10].length = 4;

	arg.mata_data[11].type = DATYPE_STRING;
	arg.mata_data[11].name = "worldevent_data";
	arg.mata_data[11].length = 2048;

	arg.mata_data[12].type = DATYPE_STRING;
	arg.mata_data[12].name = "yuanlifb_lord_data";
	arg.mata_data[12].length = 2048;

	arg.mata_data[13].type = DATYPE_STRING;
	arg.mata_data[13].name = "gongchengzhan_data";
	arg.mata_data[13].length = 256;

	arg.mata_data[14].type = DATYPE_STRING;
	arg.mata_data[14].name = "openserver_chongci_data";
	arg.mata_data[14].length = 2048;

	arg.mata_data[15].type = DATYPE_STRING;
	arg.mata_data[15].name = "total_role_prof_count_list";
	arg.mata_data[15].length = 64;

	arg.mata_data[16].type = DATYPE_INT;
	arg.mata_data[16].name = "total_give_flower_num";
	arg.mata_data[16].length = 4;

	arg.mata_data[17].type = DATYPE_INT;
	arg.mata_data[17].name = "total_chest_shop_buy_count";
	arg.mata_data[17].length = 4;

	arg.mata_data[18].type = DATYPE_STRING;
	arg.mata_data[18].name = "combine_server_activity_data";
	arg.mata_data[18].length = 2048;

	arg.mata_data[19].type = DATYPE_STRING;
	arg.mata_data[19].name = "marry_reserve_data";
	arg.mata_data[19].length = 5120;

	arg.mata_data[20].type = DATYPE_STRING;
	arg.mata_data[20].name = "rand_activity_data";
	arg.mata_data[20].length = 4096;

	arg.mata_data[21].type = DATYPE_INT;
	arg.mata_data[21].name = "activity_open_flag";
	arg.mata_data[21].length = 4;

	arg.mata_data[22].type = DATYPE_STRING;
	arg.mata_data[22].name = "special_roll_data";
	arg.mata_data[22].length = 256;

	return arg;
}


}

