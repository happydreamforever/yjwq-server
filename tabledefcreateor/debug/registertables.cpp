

#include "registertables.h"
#include <string.h>

namespace tabledef
{


REGISTER(accountgold);
void accountgold::Update(const DataAdapter& v)
{
	accountgold_id = v.m_data_area[0].vint64;
	plat_user_name = v.m_data_area[1].vcharp;
	gold = v.m_data_area[2].vint64;
	gold_history = v.m_data_area[3].vint64;
	last_get_gold_time = v.m_data_area[4].vint64;
	authority_type = v.m_data_area[5].vint;
}
void accountgold::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = accountgold_id;
	v->m_data_area[1].length = (unsigned int)strlen(plat_user_name); 
	memcpy(v->m_data_area[1].vcharp, plat_user_name, v->m_data_area[1].length);
	v->m_data_area[2].vint64 = gold;
	v->m_data_area[3].vint64 = gold_history;
	v->m_data_area[4].vint64 = last_get_gold_time;
	v->m_data_area[5].vint = authority_type;
}

REGISTER(accountidentity);
void accountidentity::Update(const DataAdapter& v)
{
	idAccountIdentity = v.m_data_area[0].vint;
	plat_user_name = v.m_data_area[1].vcharp;
	name = v.m_data_area[2].vcharp;
	identity_num = v.m_data_area[3].vcharp;
}
void accountidentity::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = idAccountIdentity;
	v->m_data_area[1].length = (unsigned int)strlen(plat_user_name); 
	memcpy(v->m_data_area[1].vcharp, plat_user_name, v->m_data_area[1].length);
	v->m_data_area[2].length = (unsigned int)strlen(name); 
	memcpy(v->m_data_area[2].vcharp, name, v->m_data_area[2].length);
	v->m_data_area[3].length = (unsigned int)strlen(identity_num); 
	memcpy(v->m_data_area[3].vcharp, identity_num, v->m_data_area[3].length);
}

REGISTER(achieve);
void achieve::Update(const DataAdapter& v)
{
	role_achieve_id = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	achieve_id = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	record0 = v.m_data_area[4].vint;
	record1 = v.m_data_area[5].vint;
	is_complete = v.m_data_area[6].vint;
	is_rewarded = v.m_data_area[7].vint;
	active_time = v.m_data_area[8].vint64;
	complete_time = v.m_data_area[9].vint64;
	achieve_flag = v.m_data_area[10].vint;
}
void achieve::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = role_achieve_id;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = achieve_id;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = record0;
	v->m_data_area[5].vint = record1;
	v->m_data_area[6].vint = is_complete;
	v->m_data_area[7].vint = is_rewarded;
	v->m_data_area[8].vint64 = active_time;
	v->m_data_area[9].vint64 = complete_time;
	v->m_data_area[10].vint = achieve_flag;
}

REGISTER(blacklists);
void blacklists::Update(const DataAdapter& v)
{
	hate_id = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	black_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	hate_uid = v.m_data_area[4].vint;
	hate_name = v.m_data_area[5].vcharp;
	hate_sex = v.m_data_area[6].vchar;
	hate_prof = v.m_data_area[7].vchar;
}
void blacklists::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = hate_id;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = black_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = hate_uid;
	v->m_data_area[5].length = (unsigned int)strlen(hate_name); 
	memcpy(v->m_data_area[5].vcharp, hate_name, v->m_data_area[5].length);
	v->m_data_area[6].vchar = hate_sex;
	v->m_data_area[7].vchar = hate_prof;
}

REGISTER(camp);
void camp::Update(const DataAdapter& v)
{
	idcamp = v.m_data_area[0].vint;
	camp_type = v.m_data_area[1].vint;
	role_count = v.m_data_area[2].vint;
	guild_count = v.m_data_area[3].vint;
	rich_level = v.m_data_area[4].vint;
	earnings_end_time1 = v.m_data_area[5].vint64;
	earnings1 = v.m_data_area[6].vint;
	earnings_end_time2 = v.m_data_area[7].vint64;
	earnings2 = v.m_data_area[8].vint;
}
void camp::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = idcamp;
	v->m_data_area[1].vint = camp_type;
	v->m_data_area[2].vint = role_count;
	v->m_data_area[3].vint = guild_count;
	v->m_data_area[4].vint = rich_level;
	v->m_data_area[5].vint64 = earnings_end_time1;
	v->m_data_area[6].vint = earnings1;
	v->m_data_area[7].vint64 = earnings_end_time2;
	v->m_data_area[8].vint = earnings2;
}

REGISTER(command);
void command::Update(const DataAdapter& v)
{
	idcommand = v.m_data_area[0].vint;
	creator = v.m_data_area[1].vcharp;
	createtime = v.m_data_area[2].vint64;
	type = v.m_data_area[3].vchar;
	cmd = v.m_data_area[4].vcharp;
	confirmtime = v.m_data_area[5].vint64;
}
void command::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = idcommand;
	v->m_data_area[1].length = (unsigned int)strlen(creator); 
	memcpy(v->m_data_area[1].vcharp, creator, v->m_data_area[1].length);
	v->m_data_area[2].vint64 = createtime;
	v->m_data_area[3].vchar = type;
	v->m_data_area[4].length = (unsigned int)strlen(cmd); 
	memcpy(v->m_data_area[4].vcharp, cmd, v->m_data_area[4].length);
	v->m_data_area[5].vint64 = confirmtime;
}

REGISTER(crossrecord);
void crossrecord::Update(const DataAdapter& v)
{
	idcrossrecord = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	role_name = v.m_data_area[2].vcharp;
	level = v.m_data_area[3].vint;
	sex = v.m_data_area[4].vchar;
	prof = v.m_data_area[5].vchar;
	camp = v.m_data_area[6].vchar;
	record_data = v.m_data_area[7].vcharp;
}
void crossrecord::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idcrossrecord;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[2].vcharp, role_name, v->m_data_area[2].length);
	v->m_data_area[3].vint = level;
	v->m_data_area[4].vchar = sex;
	v->m_data_area[5].vchar = prof;
	v->m_data_area[6].vchar = camp;
	v->m_data_area[7].length = (unsigned int)strlen(record_data); 
	memcpy(v->m_data_area[7].vcharp, record_data, v->m_data_area[7].length);
}

REGISTER(crossstatus);
void crossstatus::Update(const DataAdapter& v)
{
	idcrossstatus = v.m_data_area[0].vint64;
	FOR_INDEX = v.m_data_area[1].vint64;
	last_update_dayid = v.m_data_area[2].vint;
}
void crossstatus::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idcrossstatus;
	v->m_data_area[1].vint64 = FOR_INDEX;
	v->m_data_area[2].vint = last_update_dayid;
}

REGISTER(dailyfind);
void dailyfind::Update(const DataAdapter& v)
{
	iddailyfind = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	FOR_INDEX = v.m_data_area[2].vint64;
	find_time = v.m_data_area[3].vint;
	role_level = v.m_data_area[4].vint;
	find_index = v.m_data_area[5].vint;
	param = v.m_data_area[6].vint;
	param1 = v.m_data_area[7].vint64;
}
void dailyfind::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = iddailyfind;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint64 = FOR_INDEX;
	v->m_data_area[3].vint = find_time;
	v->m_data_area[4].vint = role_level;
	v->m_data_area[5].vint = find_index;
	v->m_data_area[6].vint = param;
	v->m_data_area[7].vint64 = param1;
}

REGISTER(enemy);
void enemy::Update(const DataAdapter& v)
{
	idenemy = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	FOR_INDEX = v.m_data_area[2].vint64;
	enemy_gamename = v.m_data_area[3].vcharp;
	enemy_prof = v.m_data_area[4].vchar;
	enemy_sex = v.m_data_area[5].vchar;
	enemy_uid = v.m_data_area[6].vint;
	kill_count = v.m_data_area[7].vint;
	last_kill_time = v.m_data_area[8].vint64;
	enemy_index = v.m_data_area[9].vint;
}
void enemy::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idenemy;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint64 = FOR_INDEX;
	v->m_data_area[3].length = (unsigned int)strlen(enemy_gamename); 
	memcpy(v->m_data_area[3].vcharp, enemy_gamename, v->m_data_area[3].length);
	v->m_data_area[4].vchar = enemy_prof;
	v->m_data_area[5].vchar = enemy_sex;
	v->m_data_area[6].vint = enemy_uid;
	v->m_data_area[7].vint = kill_count;
	v->m_data_area[8].vint64 = last_kill_time;
	v->m_data_area[9].vint = enemy_index;
}

REGISTER(friends);
void friends::Update(const DataAdapter& v)
{
	idfriend = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	FOR_INDEX = v.m_data_area[2].vint64;
	friend_prof = v.m_data_area[3].vchar;
	friend_sex = v.m_data_area[4].vchar;
	friend_gamename = v.m_data_area[5].vcharp;
	friend_uid = v.m_data_area[6].vint;
	intimacy = v.m_data_area[7].vint;
	team_today_intimacy = v.m_data_area[8].vint;
	friend_index = v.m_data_area[9].vint;
	ftag = v.m_data_area[10].vcharp;
}
void friends::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idfriend;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint64 = FOR_INDEX;
	v->m_data_area[3].vchar = friend_prof;
	v->m_data_area[4].vchar = friend_sex;
	v->m_data_area[5].length = (unsigned int)strlen(friend_gamename); 
	memcpy(v->m_data_area[5].vcharp, friend_gamename, v->m_data_area[5].length);
	v->m_data_area[6].vint = friend_uid;
	v->m_data_area[7].vint = intimacy;
	v->m_data_area[8].vint = team_today_intimacy;
	v->m_data_area[9].vint = friend_index;
	v->m_data_area[10].length = (unsigned int)strlen(ftag); 
	memcpy(v->m_data_area[10].vcharp, ftag, v->m_data_area[10].length);
}

REGISTER(guild);
void guild::Update(const DataAdapter& v)
{
	guild_id_inc = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	guild_name = v.m_data_area[2].vcharp;
	create_time = v.m_data_area[3].vint64;
	guild_level = v.m_data_area[4].vint;
	guild_exp = v.m_data_area[5].vint;
	xiangfang_level = v.m_data_area[6].vint;
	jianzhu_level1 = v.m_data_area[7].vint;
	jianzhu_exp1 = v.m_data_area[8].vint;
	jianzhu_level2 = v.m_data_area[9].vint;
	jianzhu_exp2 = v.m_data_area[10].vint;
	jianzhu_level3 = v.m_data_area[11].vint;
	jianzhu_exp3 = v.m_data_area[12].vint;
	jianzhu_level4 = v.m_data_area[13].vint;
	jianzhu_exp4 = v.m_data_area[14].vint;
	camp = v.m_data_area[15].vint;
	notice = v.m_data_area[16].vcharp;
	storage_use_limit = v.m_data_area[17].vint;
	shop_use_limit = v.m_data_area[18].vint;
	boss_level = v.m_data_area[19].vint;
	boss_exp = v.m_data_area[20].vint64;
	boss_growup_value = v.m_data_area[21].vint;
	last_update_dayid = v.m_data_area[22].vint64;
	warning_dismiss_days = v.m_data_area[23].vint;
	applyfor_setup = v.m_data_area[24].vint;
	boss_call_day_count = v.m_data_area[25].vchar;
	last_active_time = v.m_data_area[26].vint64;
	guild_task_score = v.m_data_area[27].vint;
	tianci_tongbi_day_count = v.m_data_area[28].vint;
	auto_kickout_setup = v.m_data_area[29].vint;
	tower_defend_daycount = v.m_data_area[30].vint;
	guild_max_capability = v.m_data_area[31].vint;
	personal_tower_defend_max_wave = v.m_data_area[32].vint;
	personal_equip_fb_max_layer = v.m_data_area[33].vint;
	today_kill_shenjiang_flag = v.m_data_area[34].vint;
	csqd_kill_boss_count = v.m_data_area[35].vint;
}
void guild::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = guild_id_inc;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].length = (unsigned int)strlen(guild_name); 
	memcpy(v->m_data_area[2].vcharp, guild_name, v->m_data_area[2].length);
	v->m_data_area[3].vint64 = create_time;
	v->m_data_area[4].vint = guild_level;
	v->m_data_area[5].vint = guild_exp;
	v->m_data_area[6].vint = xiangfang_level;
	v->m_data_area[7].vint = jianzhu_level1;
	v->m_data_area[8].vint = jianzhu_exp1;
	v->m_data_area[9].vint = jianzhu_level2;
	v->m_data_area[10].vint = jianzhu_exp2;
	v->m_data_area[11].vint = jianzhu_level3;
	v->m_data_area[12].vint = jianzhu_exp3;
	v->m_data_area[13].vint = jianzhu_level4;
	v->m_data_area[14].vint = jianzhu_exp4;
	v->m_data_area[15].vint = camp;
	v->m_data_area[16].length = (unsigned int)strlen(notice); 
	memcpy(v->m_data_area[16].vcharp, notice, v->m_data_area[16].length);
	v->m_data_area[17].vint = storage_use_limit;
	v->m_data_area[18].vint = shop_use_limit;
	v->m_data_area[19].vint = boss_level;
	v->m_data_area[20].vint64 = boss_exp;
	v->m_data_area[21].vint = boss_growup_value;
	v->m_data_area[22].vint64 = last_update_dayid;
	v->m_data_area[23].vint = warning_dismiss_days;
	v->m_data_area[24].vint = applyfor_setup;
	v->m_data_area[25].vchar = boss_call_day_count;
	v->m_data_area[26].vint64 = last_active_time;
	v->m_data_area[27].vint = guild_task_score;
	v->m_data_area[28].vint = tianci_tongbi_day_count;
	v->m_data_area[29].vint = auto_kickout_setup;
	v->m_data_area[30].vint = tower_defend_daycount;
	v->m_data_area[31].vint = guild_max_capability;
	v->m_data_area[32].vint = personal_tower_defend_max_wave;
	v->m_data_area[33].vint = personal_equip_fb_max_layer;
	v->m_data_area[34].vint = today_kill_shenjiang_flag;
	v->m_data_area[35].vint = csqd_kill_boss_count;
}

REGISTER(guildachieve);
void guildachieve::Update(const DataAdapter& v)
{
	idguildachieve = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	achieve_id = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	record_value = v.m_data_area[4].vint;
	is_complete = v.m_data_area[5].vchar;
	complete_time = v.m_data_area[6].vint64;
}
void guildachieve::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguildachieve;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].vint = achieve_id;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = record_value;
	v->m_data_area[5].vchar = is_complete;
	v->m_data_area[6].vint64 = complete_time;
}

REGISTER(guildapplyfor);
void guildapplyfor::Update(const DataAdapter& v)
{
	idguildapplyfor = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	apply_for_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	uid = v.m_data_area[4].vint;
	role_name = v.m_data_area[5].vcharp;
	plat_name = v.m_data_area[6].vcharp;
	level = v.m_data_area[7].vint;
	prof = v.m_data_area[8].vint;
	sex = v.m_data_area[9].vint;
	vip_type = v.m_data_area[10].vchar;
	vip_level = v.m_data_area[11].vint;
	capability = v.m_data_area[12].vint;
	applyfor_time = v.m_data_area[13].vint64;
}
void guildapplyfor::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguildapplyfor;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].vint = apply_for_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = uid;
	v->m_data_area[5].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[5].vcharp, role_name, v->m_data_area[5].length);
	v->m_data_area[6].length = (unsigned int)strlen(plat_name); 
	memcpy(v->m_data_area[6].vcharp, plat_name, v->m_data_area[6].length);
	v->m_data_area[7].vint = level;
	v->m_data_area[8].vint = prof;
	v->m_data_area[9].vint = sex;
	v->m_data_area[10].vchar = vip_type;
	v->m_data_area[11].vint = vip_level;
	v->m_data_area[12].vint = capability;
	v->m_data_area[13].vint64 = applyfor_time;
}

REGISTER(guildevent);
void guildevent::Update(const DataAdapter& v)
{
	idguildevent = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	event_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	event_type = v.m_data_area[4].vint;
	event_owner = v.m_data_area[5].vcharp;
	event_owner_post = v.m_data_area[6].vint;
	event_time = v.m_data_area[7].vint64;
	big_event = v.m_data_area[8].vint;
	cannot_remove = v.m_data_area[9].vint;
	param0 = v.m_data_area[10].vint;
	param1 = v.m_data_area[11].vint;
	param2 = v.m_data_area[12].vint;
	param3 = v.m_data_area[13].vint;
	sparam0 = v.m_data_area[14].vcharp;
}
void guildevent::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguildevent;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].vint = event_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = event_type;
	v->m_data_area[5].length = (unsigned int)strlen(event_owner); 
	memcpy(v->m_data_area[5].vcharp, event_owner, v->m_data_area[5].length);
	v->m_data_area[6].vint = event_owner_post;
	v->m_data_area[7].vint64 = event_time;
	v->m_data_area[8].vint = big_event;
	v->m_data_area[9].vint = cannot_remove;
	v->m_data_area[10].vint = param0;
	v->m_data_area[11].vint = param1;
	v->m_data_area[12].vint = param2;
	v->m_data_area[13].vint = param3;
	v->m_data_area[14].length = (unsigned int)strlen(sparam0); 
	memcpy(v->m_data_area[14].vcharp, sparam0, v->m_data_area[14].length);
}

REGISTER(guildmember);
void guildmember::Update(const DataAdapter& v)
{
	idguildmember = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	member_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	uid = v.m_data_area[4].vint;
	role_name = v.m_data_area[5].vcharp;
	plat_name = v.m_data_area[6].vcharp;
	level = v.m_data_area[7].vint;
	sex = v.m_data_area[8].vint;
	prof = v.m_data_area[9].vint;
	post = v.m_data_area[10].vint;
	gongxian = v.m_data_area[11].vint;
	total_gongxian = v.m_data_area[12].vint;
	zhangong = v.m_data_area[13].vint;
	caifu = v.m_data_area[14].vint;
	capability = v.m_data_area[15].vint;
	vip_type = v.m_data_area[16].vint;
	vip_level = v.m_data_area[17].vint;
	join_time = v.m_data_area[18].vint64;
	last_login_time = v.m_data_area[19].vint64;
	guild_task_luck = v.m_data_area[20].vint;
	blessing_count = v.m_data_area[21].vint;
	be_blessing_count = v.m_data_area[22].vint;
}
void guildmember::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguildmember;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].vint = member_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = uid;
	v->m_data_area[5].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[5].vcharp, role_name, v->m_data_area[5].length);
	v->m_data_area[6].length = (unsigned int)strlen(plat_name); 
	memcpy(v->m_data_area[6].vcharp, plat_name, v->m_data_area[6].length);
	v->m_data_area[7].vint = level;
	v->m_data_area[8].vint = sex;
	v->m_data_area[9].vint = prof;
	v->m_data_area[10].vint = post;
	v->m_data_area[11].vint = gongxian;
	v->m_data_area[12].vint = total_gongxian;
	v->m_data_area[13].vint = zhangong;
	v->m_data_area[14].vint = caifu;
	v->m_data_area[15].vint = capability;
	v->m_data_area[16].vint = vip_type;
	v->m_data_area[17].vint = vip_level;
	v->m_data_area[18].vint64 = join_time;
	v->m_data_area[19].vint64 = last_login_time;
	v->m_data_area[20].vint = guild_task_luck;
	v->m_data_area[21].vint = blessing_count;
	v->m_data_area[22].vint = be_blessing_count;
}

REGISTER(guildstorage);
void guildstorage::Update(const DataAdapter& v)
{
	idguildstorage = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	item_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	item_id = v.m_data_area[4].vint;
	item_is_bind = v.m_data_area[5].vchar;
	item_num = v.m_data_area[6].vint;
	item_invalid_time = v.m_data_area[7].vint64;
	item_param = v.m_data_area[8].vcharp;
}
void guildstorage::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguildstorage;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].vint = item_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = item_id;
	v->m_data_area[5].vchar = item_is_bind;
	v->m_data_area[6].vint = item_num;
	v->m_data_area[7].vint64 = item_invalid_time;
	v->m_data_area[8].length = (unsigned int)strlen(item_param); 
	memcpy(v->m_data_area[8].vcharp, item_param, v->m_data_area[8].length);
}

REGISTER(guildunion);
void guildunion::Update(const DataAdapter& v)
{
	idguild_union = v.m_data_area[0].vint64;
	guild_id_1 = v.m_data_area[1].vint;
	guild_id_2 = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
}
void guildunion::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguild_union;
	v->m_data_area[1].vint = guild_id_1;
	v->m_data_area[2].vint = guild_id_2;
	v->m_data_area[3].vint64 = FOR_INDEX;
}

REGISTER(guildunion_applyfor);
void guildunion_applyfor::Update(const DataAdapter& v)
{
	idguildunion_applyfor = v.m_data_area[0].vint64;
	guild_id = v.m_data_area[1].vint;
	applyfor_guild_id = v.m_data_area[2].vint;
	applyfor_time = v.m_data_area[3].vint64;
	FOR_INDEX = v.m_data_area[4].vint64;
}
void guildunion_applyfor::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idguildunion_applyfor;
	v->m_data_area[1].vint = guild_id;
	v->m_data_area[2].vint = applyfor_guild_id;
	v->m_data_area[3].vint64 = applyfor_time;
	v->m_data_area[4].vint64 = FOR_INDEX;
}

REGISTER(hotkey);
void hotkey::Update(const DataAdapter& v)
{
	hotkey_id = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	hotkey_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	hotkey_item_type = v.m_data_area[4].vchar;
	hotkey_item_id = v.m_data_area[5].vint;
}
void hotkey::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = hotkey_id;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = hotkey_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vchar = hotkey_item_type;
	v->m_data_area[5].vint = hotkey_item_id;
}

REGISTER(itemlist);
void itemlist::Update(const DataAdapter& v)
{
	iditemlist = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	itemlist_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	item_id = v.m_data_area[4].vint;
	is_bind = v.m_data_area[5].vchar;
	num = v.m_data_area[6].vint;
	invalid_time = v.m_data_area[7].vint64;
	gold_price = v.m_data_area[8].vint;
	param = v.m_data_area[9].vcharp;
	special_param = v.m_data_area[10].vcharp;
}
void itemlist::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = iditemlist;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = itemlist_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = item_id;
	v->m_data_area[5].vchar = is_bind;
	v->m_data_area[6].vint = num;
	v->m_data_area[7].vint64 = invalid_time;
	v->m_data_area[8].vint = gold_price;
	v->m_data_area[9].length = (unsigned int)strlen(param); 
	memcpy(v->m_data_area[9].vcharp, param, v->m_data_area[9].length);
	v->m_data_area[10].length = (unsigned int)strlen(special_param); 
	memcpy(v->m_data_area[10].vcharp, special_param, v->m_data_area[10].length);
}

REGISTER(lingmai);
void lingmai::Update(const DataAdapter& v)
{
	idlingmai = v.m_data_area[0].vint64;
	unique_id = v.m_data_area[1].vint64;
	owner_uid = v.m_data_area[2].vint;
	owner_name = v.m_data_area[3].vcharp;
	owner_level = v.m_data_area[4].vint;
	owner_camp = v.m_data_area[5].vint;
	lingmai_type = v.m_data_area[6].vint;
	reward_index = v.m_data_area[7].vint;
	scene_id = v.m_data_area[8].vint;
	pos_x = v.m_data_area[9].vint;
	pos_y = v.m_data_area[10].vint;
	plant_timestamp = v.m_data_area[11].vint64;
}
void lingmai::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idlingmai;
	v->m_data_area[1].vint64 = unique_id;
	v->m_data_area[2].vint = owner_uid;
	v->m_data_area[3].length = (unsigned int)strlen(owner_name); 
	memcpy(v->m_data_area[3].vcharp, owner_name, v->m_data_area[3].length);
	v->m_data_area[4].vint = owner_level;
	v->m_data_area[5].vint = owner_camp;
	v->m_data_area[6].vint = lingmai_type;
	v->m_data_area[7].vint = reward_index;
	v->m_data_area[8].vint = scene_id;
	v->m_data_area[9].vint = pos_x;
	v->m_data_area[10].vint = pos_y;
	v->m_data_area[11].vint64 = plant_timestamp;
}

REGISTER(login);
void login::Update(const DataAdapter& v)
{
	login_id = v.m_data_area[0].vint64;
	plat_user_name = v.m_data_area[1].vcharp;
	db_index = v.m_data_area[2].vint;
	role_id_1 = v.m_data_area[3].vint;
	role_id_2 = v.m_data_area[4].vint;
	role_id_3 = v.m_data_area[5].vint;
	lastlogintime = v.m_data_area[6].vint64;
	createtime = v.m_data_area[7].vint64;
	forbidtime = v.m_data_area[8].vint64;
	is_anti_wallow = v.m_data_area[9].vchar;
}
void login::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = login_id;
	v->m_data_area[1].length = (unsigned int)strlen(plat_user_name); 
	memcpy(v->m_data_area[1].vcharp, plat_user_name, v->m_data_area[1].length);
	v->m_data_area[2].vint = db_index;
	v->m_data_area[3].vint = role_id_1;
	v->m_data_area[4].vint = role_id_2;
	v->m_data_area[5].vint = role_id_3;
	v->m_data_area[6].vint64 = lastlogintime;
	v->m_data_area[7].vint64 = createtime;
	v->m_data_area[8].vint64 = forbidtime;
	v->m_data_area[9].vchar = is_anti_wallow;
}

REGISTER(mail);
void mail::Update(const DataAdapter& v)
{
	idmail = v.m_data_area[0].vint64;
	uid = v.m_data_area[1].vint;
	mail_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	sender_uid = v.m_data_area[4].vint;
	sender_name = v.m_data_area[5].vcharp;
	recv_time = v.m_data_area[6].vint64;
	kind = v.m_data_area[7].vint;
	is_read = v.m_data_area[8].vint;
	is_lock = v.m_data_area[9].vint;
	coin = v.m_data_area[10].vint;
	coin_bind = v.m_data_area[11].vint;
	gold = v.m_data_area[12].vint;
	gold_bind = v.m_data_area[13].vint;
	subject = v.m_data_area[14].vcharp;
	content = v.m_data_area[15].vcharp;
	item_id1 = v.m_data_area[16].vint;
	item_is_bind1 = v.m_data_area[17].vchar;
	item_num1 = v.m_data_area[18].vint;
	item_invalid_time1 = v.m_data_area[19].vint64;
	item_param1 = v.m_data_area[20].vcharp;
	item_id2 = v.m_data_area[21].vint;
	item_is_bind2 = v.m_data_area[22].vchar;
	item_num2 = v.m_data_area[23].vint;
	item_invalid_time2 = v.m_data_area[24].vint64;
	item_param2 = v.m_data_area[25].vcharp;
	item_id3 = v.m_data_area[26].vint;
	item_is_bind3 = v.m_data_area[27].vchar;
	item_num3 = v.m_data_area[28].vint;
	item_invalid_time3 = v.m_data_area[29].vint64;
	item_param3 = v.m_data_area[30].vcharp;
	virtual_item_data = v.m_data_area[31].vcharp;
}
void mail::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idmail;
	v->m_data_area[1].vint = uid;
	v->m_data_area[2].vint = mail_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = sender_uid;
	v->m_data_area[5].length = (unsigned int)strlen(sender_name); 
	memcpy(v->m_data_area[5].vcharp, sender_name, v->m_data_area[5].length);
	v->m_data_area[6].vint64 = recv_time;
	v->m_data_area[7].vint = kind;
	v->m_data_area[8].vint = is_read;
	v->m_data_area[9].vint = is_lock;
	v->m_data_area[10].vint = coin;
	v->m_data_area[11].vint = coin_bind;
	v->m_data_area[12].vint = gold;
	v->m_data_area[13].vint = gold_bind;
	v->m_data_area[14].length = (unsigned int)strlen(subject); 
	memcpy(v->m_data_area[14].vcharp, subject, v->m_data_area[14].length);
	v->m_data_area[15].length = (unsigned int)strlen(content); 
	memcpy(v->m_data_area[15].vcharp, content, v->m_data_area[15].length);
	v->m_data_area[16].vint = item_id1;
	v->m_data_area[17].vchar = item_is_bind1;
	v->m_data_area[18].vint = item_num1;
	v->m_data_area[19].vint64 = item_invalid_time1;
	v->m_data_area[20].length = (unsigned int)strlen(item_param1); 
	memcpy(v->m_data_area[20].vcharp, item_param1, v->m_data_area[20].length);
	v->m_data_area[21].vint = item_id2;
	v->m_data_area[22].vchar = item_is_bind2;
	v->m_data_area[23].vint = item_num2;
	v->m_data_area[24].vint64 = item_invalid_time2;
	v->m_data_area[25].length = (unsigned int)strlen(item_param2); 
	memcpy(v->m_data_area[25].vcharp, item_param2, v->m_data_area[25].length);
	v->m_data_area[26].vint = item_id3;
	v->m_data_area[27].vchar = item_is_bind3;
	v->m_data_area[28].vint = item_num3;
	v->m_data_area[29].vint64 = item_invalid_time3;
	v->m_data_area[30].length = (unsigned int)strlen(item_param3); 
	memcpy(v->m_data_area[30].vcharp, item_param3, v->m_data_area[30].length);
	v->m_data_area[31].length = (unsigned int)strlen(virtual_item_data); 
	memcpy(v->m_data_area[31].vcharp, virtual_item_data, v->m_data_area[31].length);
}

REGISTER(mount);
void mount::Update(const DataAdapter& v)
{
	idmount = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	mount_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	mount_id = v.m_data_area[4].vint;
	mount_name = v.m_data_area[5].vcharp;
	strength_level = v.m_data_area[6].vint;
	strength_lucky_val = v.m_data_area[7].vint;
	grade = v.m_data_area[8].vint;
	grade_bless_val = v.m_data_area[9].vint;
	used_imageid = v.m_data_area[10].vint;
	max_hp = v.m_data_area[11].vint;
	gongji = v.m_data_area[12].vint;
	fangyu = v.m_data_area[13].vint;
	shanbi = v.m_data_area[14].vint;
	mingzhong = v.m_data_area[15].vint;
	baoji = v.m_data_area[16].vint;
	jianren = v.m_data_area[17].vint;
	movespeed = v.m_data_area[18].vint;
	attr_flag = v.m_data_area[19].vint;
	zz_maxhp = v.m_data_area[20].vint;
	zz_gongji = v.m_data_area[21].vint;
	zz_fangyu = v.m_data_area[22].vint;
	zz_shanbi = v.m_data_area[23].vint;
	zz_mingzhong = v.m_data_area[24].vint;
	zz_baoji = v.m_data_area[25].vint;
	zz_jianren = v.m_data_area[26].vint;
	zz_up_val = v.m_data_area[27].vint;
	zizhi = v.m_data_area[28].vint;
	cur_liedan_index = v.m_data_area[29].vint;
	today_liedan_times = v.m_data_area[30].vint;
	liedanlist = v.m_data_area[31].vcharp;
}
void mount::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idmount;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = mount_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = mount_id;
	v->m_data_area[5].length = (unsigned int)strlen(mount_name); 
	memcpy(v->m_data_area[5].vcharp, mount_name, v->m_data_area[5].length);
	v->m_data_area[6].vint = strength_level;
	v->m_data_area[7].vint = strength_lucky_val;
	v->m_data_area[8].vint = grade;
	v->m_data_area[9].vint = grade_bless_val;
	v->m_data_area[10].vint = used_imageid;
	v->m_data_area[11].vint = max_hp;
	v->m_data_area[12].vint = gongji;
	v->m_data_area[13].vint = fangyu;
	v->m_data_area[14].vint = shanbi;
	v->m_data_area[15].vint = mingzhong;
	v->m_data_area[16].vint = baoji;
	v->m_data_area[17].vint = jianren;
	v->m_data_area[18].vint = movespeed;
	v->m_data_area[19].vint = attr_flag;
	v->m_data_area[20].vint = zz_maxhp;
	v->m_data_area[21].vint = zz_gongji;
	v->m_data_area[22].vint = zz_fangyu;
	v->m_data_area[23].vint = zz_shanbi;
	v->m_data_area[24].vint = zz_mingzhong;
	v->m_data_area[25].vint = zz_baoji;
	v->m_data_area[26].vint = zz_jianren;
	v->m_data_area[27].vint = zz_up_val;
	v->m_data_area[28].vint = zizhi;
	v->m_data_area[29].vint = cur_liedan_index;
	v->m_data_area[30].vint = today_liedan_times;
	v->m_data_area[31].length = (unsigned int)strlen(liedanlist); 
	memcpy(v->m_data_area[31].vcharp, liedanlist, v->m_data_area[31].length);
}

REGISTER(offlineregister);
void offlineregister::Update(const DataAdapter& v)
{
	idofflineregister = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	role_name = v.m_data_area[2].vcharp;
	role_sex = v.m_data_area[3].vchar;
	admire_num = v.m_data_area[4].vint;
	contempt_num = v.m_data_area[5].vint;
	last_divorce_time = v.m_data_area[6].vint;
	clear_intimacy = v.m_data_area[7].vchar;
}
void offlineregister::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idofflineregister;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[2].vcharp, role_name, v->m_data_area[2].length);
	v->m_data_area[3].vchar = role_sex;
	v->m_data_area[4].vint = admire_num;
	v->m_data_area[5].vint = contempt_num;
	v->m_data_area[6].vint = last_divorce_time;
	v->m_data_area[7].vchar = clear_intimacy;
}

REGISTER(personrank);
void personrank::Update(const DataAdapter& v)
{
	idpersonrank = v.m_data_area[0].vint64;
	rank_index = v.m_data_area[1].vint;
	uid = v.m_data_area[2].vint;
	user_name = v.m_data_area[3].vcharp;
	guild_name = v.m_data_area[4].vcharp;
	flexible_name = v.m_data_area[5].vcharp;
	role_vip = v.m_data_area[6].vint;
	role_sex = v.m_data_area[7].vint;
	role_prof = v.m_data_area[8].vint;
	role_camp = v.m_data_area[9].vint;
	role_vip_level = v.m_data_area[10].vint;
	role_exp = v.m_data_area[11].vint64;
	role_level = v.m_data_area[12].vint;
	rank_type = v.m_data_area[13].vint;
	rank_value = v.m_data_area[14].vint64;
	record_index = v.m_data_area[15].vint;
	flexible_int = v.m_data_area[16].vint;
	flexible_ll = v.m_data_area[17].vint64;
}
void personrank::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idpersonrank;
	v->m_data_area[1].vint = rank_index;
	v->m_data_area[2].vint = uid;
	v->m_data_area[3].length = (unsigned int)strlen(user_name); 
	memcpy(v->m_data_area[3].vcharp, user_name, v->m_data_area[3].length);
	v->m_data_area[4].length = (unsigned int)strlen(guild_name); 
	memcpy(v->m_data_area[4].vcharp, guild_name, v->m_data_area[4].length);
	v->m_data_area[5].length = (unsigned int)strlen(flexible_name); 
	memcpy(v->m_data_area[5].vcharp, flexible_name, v->m_data_area[5].length);
	v->m_data_area[6].vint = role_vip;
	v->m_data_area[7].vint = role_sex;
	v->m_data_area[8].vint = role_prof;
	v->m_data_area[9].vint = role_camp;
	v->m_data_area[10].vint = role_vip_level;
	v->m_data_area[11].vint64 = role_exp;
	v->m_data_area[12].vint = role_level;
	v->m_data_area[13].vint = rank_type;
	v->m_data_area[14].vint64 = rank_value;
	v->m_data_area[15].vint = record_index;
	v->m_data_area[16].vint = flexible_int;
	v->m_data_area[17].vint64 = flexible_ll;
}

REGISTER(pet);
void pet::Update(const DataAdapter& v)
{
	idpet = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	pet_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	pet_id = v.m_data_area[4].vint;
	pet_name = v.m_data_area[5].vcharp;
	attr_id = v.m_data_area[6].vint;
	image_pet_id = v.m_data_area[7].vint;
	zizhi = v.m_data_area[8].vint;
	jingli = v.m_data_area[9].vint;
	level = v.m_data_area[10].vint;
	exp = v.m_data_area[11].vint64;
	grow_level = v.m_data_area[12].vint;
	grow_exp = v.m_data_area[13].vint;
	hp = v.m_data_area[14].vint;
	convert_bless_val = v.m_data_area[15].vint;
	wuxing_level = v.m_data_area[16].vint;
	wuxing_exp = v.m_data_area[17].vint;
	liliang = v.m_data_area[18].vint;
	jingzhun = v.m_data_area[19].vint;
	tizhi = v.m_data_area[20].vint;
	minjie = v.m_data_area[21].vint;
	maxhp = v.m_data_area[22].vint;
	maxmp = v.m_data_area[23].vint;
	gongji = v.m_data_area[24].vint;
	fangyu = v.m_data_area[25].vint;
	shanbi = v.m_data_area[26].vint;
	mingzhong = v.m_data_area[27].vint;
	baoji = v.m_data_area[28].vint;
	jianren = v.m_data_area[29].vint;
	roll_info = v.m_data_area[30].vcharp;
	passive_skill = v.m_data_area[31].vcharp;
	active_skill = v.m_data_area[32].vcharp;
	lingxue_ver = v.m_data_area[33].vint;
	lingxue = v.m_data_area[34].vcharp;
}
void pet::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idpet;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = pet_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = pet_id;
	v->m_data_area[5].length = (unsigned int)strlen(pet_name); 
	memcpy(v->m_data_area[5].vcharp, pet_name, v->m_data_area[5].length);
	v->m_data_area[6].vint = attr_id;
	v->m_data_area[7].vint = image_pet_id;
	v->m_data_area[8].vint = zizhi;
	v->m_data_area[9].vint = jingli;
	v->m_data_area[10].vint = level;
	v->m_data_area[11].vint64 = exp;
	v->m_data_area[12].vint = grow_level;
	v->m_data_area[13].vint = grow_exp;
	v->m_data_area[14].vint = hp;
	v->m_data_area[15].vint = convert_bless_val;
	v->m_data_area[16].vint = wuxing_level;
	v->m_data_area[17].vint = wuxing_exp;
	v->m_data_area[18].vint = liliang;
	v->m_data_area[19].vint = jingzhun;
	v->m_data_area[20].vint = tizhi;
	v->m_data_area[21].vint = minjie;
	v->m_data_area[22].vint = maxhp;
	v->m_data_area[23].vint = maxmp;
	v->m_data_area[24].vint = gongji;
	v->m_data_area[25].vint = fangyu;
	v->m_data_area[26].vint = shanbi;
	v->m_data_area[27].vint = mingzhong;
	v->m_data_area[28].vint = baoji;
	v->m_data_area[29].vint = jianren;
	v->m_data_area[30].length = (unsigned int)strlen(roll_info); 
	memcpy(v->m_data_area[30].vcharp, roll_info, v->m_data_area[30].length);
	v->m_data_area[31].length = (unsigned int)strlen(passive_skill); 
	memcpy(v->m_data_area[31].vcharp, passive_skill, v->m_data_area[31].length);
	v->m_data_area[32].length = (unsigned int)strlen(active_skill); 
	memcpy(v->m_data_area[32].vcharp, active_skill, v->m_data_area[32].length);
	v->m_data_area[33].vint = lingxue_ver;
	v->m_data_area[34].length = (unsigned int)strlen(lingxue); 
	memcpy(v->m_data_area[34].vcharp, lingxue, v->m_data_area[34].length);
}

REGISTER(publicnotice);
void publicnotice::Update(const DataAdapter& v)
{
	idpublicnotice = v.m_data_area[0].vint;
	creator = v.m_data_area[1].vcharp;
	createtime = v.m_data_area[2].vint64;
	begin_send_time = v.m_data_area[3].vint64;
	send_interval = v.m_data_area[4].vint64;
	end_send_time = v.m_data_area[5].vint64;
	next_send_time = v.m_data_area[6].vint64;
	content = v.m_data_area[7].vcharp;
	type = v.m_data_area[8].vint;
	color = v.m_data_area[9].vint;
	is_forbid = v.m_data_area[10].vint;
	is_urgent = v.m_data_area[11].vint;
}
void publicnotice::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = idpublicnotice;
	v->m_data_area[1].length = (unsigned int)strlen(creator); 
	memcpy(v->m_data_area[1].vcharp, creator, v->m_data_area[1].length);
	v->m_data_area[2].vint64 = createtime;
	v->m_data_area[3].vint64 = begin_send_time;
	v->m_data_area[4].vint64 = send_interval;
	v->m_data_area[5].vint64 = end_send_time;
	v->m_data_area[6].vint64 = next_send_time;
	v->m_data_area[7].length = (unsigned int)strlen(content); 
	memcpy(v->m_data_area[7].vcharp, content, v->m_data_area[7].length);
	v->m_data_area[8].vint = type;
	v->m_data_area[9].vint = color;
	v->m_data_area[10].vint = is_forbid;
	v->m_data_area[11].vint = is_urgent;
}

REGISTER(publicsale);
void publicsale::Update(const DataAdapter& v)
{
	idpublicsale = v.m_data_area[0].vint64;
	seller_uid = v.m_data_area[1].vint;
	seller_name = v.m_data_area[2].vcharp;
	sale_index = v.m_data_area[3].vint;
	FOR_INDEX = v.m_data_area[4].vint64;
	item_id = v.m_data_area[5].vint;
	item_is_bind = v.m_data_area[6].vchar;
	item_sale_type = v.m_data_area[7].vint;
	item_num = v.m_data_area[8].vint;
	color = v.m_data_area[9].vint;
	level = v.m_data_area[10].vint;
	prof = v.m_data_area[11].vint;
	coin_price = v.m_data_area[12].vint;
	gold_price = v.m_data_area[13].vint;
	sale_money = v.m_data_area[14].vint;
	sale_time = v.m_data_area[15].vint64;
	due_time = v.m_data_area[16].vint64;
	item_invalid_time = v.m_data_area[17].vint64;
	item_param = v.m_data_area[18].vcharp;
}
void publicsale::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idpublicsale;
	v->m_data_area[1].vint = seller_uid;
	v->m_data_area[2].length = (unsigned int)strlen(seller_name); 
	memcpy(v->m_data_area[2].vcharp, seller_name, v->m_data_area[2].length);
	v->m_data_area[3].vint = sale_index;
	v->m_data_area[4].vint64 = FOR_INDEX;
	v->m_data_area[5].vint = item_id;
	v->m_data_area[6].vchar = item_is_bind;
	v->m_data_area[7].vint = item_sale_type;
	v->m_data_area[8].vint = item_num;
	v->m_data_area[9].vint = color;
	v->m_data_area[10].vint = level;
	v->m_data_area[11].vint = prof;
	v->m_data_area[12].vint = coin_price;
	v->m_data_area[13].vint = gold_price;
	v->m_data_area[14].vint = sale_money;
	v->m_data_area[15].vint64 = sale_time;
	v->m_data_area[16].vint64 = due_time;
	v->m_data_area[17].vint64 = item_invalid_time;
	v->m_data_area[18].length = (unsigned int)strlen(item_param); 
	memcpy(v->m_data_area[18].vcharp, item_param, v->m_data_area[18].length);
}

REGISTER(role);
void role::Update(const DataAdapter& v)
{
	role_inc_id = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	role_name = v.m_data_area[2].vcharp;
	avatar = v.m_data_area[3].vchar;
	sex = v.m_data_area[4].vchar;
	scene_id = v.m_data_area[5].vint;
	last_scene_id = v.m_data_area[6].vint;
	level = v.m_data_area[7].vint;
	professional = v.m_data_area[8].vint;
	create_time = v.m_data_area[9].vint64;
	online_time = v.m_data_area[10].vint;
	is_online = v.m_data_area[11].vchar;
	last_save_time = v.m_data_area[12].vint64;
	country = v.m_data_area[13].vchar;
	is_chongzhi = v.m_data_area[14].vchar;
	is_micro_pc = v.m_data_area[15].vchar;
}
void role::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = role_inc_id;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[2].vcharp, role_name, v->m_data_area[2].length);
	v->m_data_area[3].vchar = avatar;
	v->m_data_area[4].vchar = sex;
	v->m_data_area[5].vint = scene_id;
	v->m_data_area[6].vint = last_scene_id;
	v->m_data_area[7].vint = level;
	v->m_data_area[8].vint = professional;
	v->m_data_area[9].vint64 = create_time;
	v->m_data_area[10].vint = online_time;
	v->m_data_area[11].vchar = is_online;
	v->m_data_area[12].vint64 = last_save_time;
	v->m_data_area[13].vchar = country;
	v->m_data_area[14].vchar = is_chongzhi;
	v->m_data_area[15].vchar = is_micro_pc;
}

REGISTER(role_attr_detail);
void role_attr_detail::Update(const DataAdapter& v)
{
	role_attr_detail_id = v.m_data_area[0].vint;
	role_id = v.m_data_area[1].vint;
	attr_data = v.m_data_area[2].vcharp;
	role_name = v.m_data_area[3].vcharp;
	level = v.m_data_area[4].vint;
	sex = v.m_data_area[5].vchar;
	prof = v.m_data_area[6].vchar;
	camp = v.m_data_area[7].vchar;
	gold = v.m_data_area[8].vint64;
	gold_bind = v.m_data_area[9].vint64;
	coin = v.m_data_area[10].vint64;
	coin_bind = v.m_data_area[11].vint64;
	guild_id = v.m_data_area[12].vint;
	guild_name = v.m_data_area[13].vcharp;
	avatar = v.m_data_area[14].vchar;
	vip_type = v.m_data_area[15].vchar;
	evil = v.m_data_area[16].vint;
	hp = v.m_data_area[17].vint;
	max_hp = v.m_data_area[18].vint;
	mp = v.m_data_area[19].vint;
	max_mp = v.m_data_area[20].vint;
	gongji = v.m_data_area[21].vint;
	fangyu = v.m_data_area[22].vint;
	mingzhong = v.m_data_area[23].vint;
	shanbi = v.m_data_area[24].vint;
	baoji = v.m_data_area[25].vint;
	jianren = v.m_data_area[26].vint;
	capability = v.m_data_area[27].vint;
	max_capability = v.m_data_area[28].vint;
	lover_uid = v.m_data_area[29].vint;
	lover_name = v.m_data_area[30].vcharp;
	authority_type = v.m_data_area[31].vchar;
	calling_petindex = v.m_data_area[32].vchar;
	forbid_talk_time = v.m_data_area[33].vint64;
	sublock_pw = v.m_data_area[34].vcharp;
	rolechest_data_len = v.m_data_area[35].vint;
	mentality_data = v.m_data_area[36].vcharp;
	vip_data = v.m_data_area[37].vcharp;
	active_degree_data = v.m_data_area[38].vcharp;
	roleshop_data = v.m_data_area[39].vcharp;
	welfare_data = v.m_data_area[40].vcharp;
	rolehangup_data = v.m_data_area[41].vcharp;
	rolecustom_data = v.m_data_area[42].vcharp;
	itemcolddown_data = v.m_data_area[43].vcharp;
	roleguildshop_data = v.m_data_area[44].vcharp;
	evaluate_data = v.m_data_area[45].vcharp;
	monitor_data = v.m_data_area[46].vcharp;
	mounttime_data = v.m_data_area[47].vcharp;
	mysteryshop_data = v.m_data_area[48].vcharp;
	title_data = v.m_data_area[49].vcharp;
	husongtask_data = v.m_data_area[50].vcharp;
	xianbangtask_data = v.m_data_area[51].vcharp;
	roleactivity_data = v.m_data_area[52].vcharp;
	fbxianhunta_data = v.m_data_area[53].vcharp;
	fbtowerdefend_data = v.m_data_area[54].vcharp;
	guild_longhui_data = v.m_data_area[55].vcharp;
	last_single_chat_monitor_time = v.m_data_area[56].vint64;
	last_single_chat_monitor_msg = v.m_data_area[57].vcharp;
	last_world_chat_monitor_time = v.m_data_area[58].vint64;
	last_world_chat_monitor_msg = v.m_data_area[59].vcharp;
	last_mail_monitor_time = v.m_data_area[60].vint64;
	last_mail_monitor_subject = v.m_data_area[61].vcharp;
	today_online_time = v.m_data_area[62].vint;
	lastday_online_time = v.m_data_area[63].vint;
	xianjie_level = v.m_data_area[64].vint;
}
void role_attr_detail::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = role_attr_detail_id;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].length = (unsigned int)strlen(attr_data); 
	memcpy(v->m_data_area[2].vcharp, attr_data, v->m_data_area[2].length);
	v->m_data_area[3].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[3].vcharp, role_name, v->m_data_area[3].length);
	v->m_data_area[4].vint = level;
	v->m_data_area[5].vchar = sex;
	v->m_data_area[6].vchar = prof;
	v->m_data_area[7].vchar = camp;
	v->m_data_area[8].vint64 = gold;
	v->m_data_area[9].vint64 = gold_bind;
	v->m_data_area[10].vint64 = coin;
	v->m_data_area[11].vint64 = coin_bind;
	v->m_data_area[12].vint = guild_id;
	v->m_data_area[13].length = (unsigned int)strlen(guild_name); 
	memcpy(v->m_data_area[13].vcharp, guild_name, v->m_data_area[13].length);
	v->m_data_area[14].vchar = avatar;
	v->m_data_area[15].vchar = vip_type;
	v->m_data_area[16].vint = evil;
	v->m_data_area[17].vint = hp;
	v->m_data_area[18].vint = max_hp;
	v->m_data_area[19].vint = mp;
	v->m_data_area[20].vint = max_mp;
	v->m_data_area[21].vint = gongji;
	v->m_data_area[22].vint = fangyu;
	v->m_data_area[23].vint = mingzhong;
	v->m_data_area[24].vint = shanbi;
	v->m_data_area[25].vint = baoji;
	v->m_data_area[26].vint = jianren;
	v->m_data_area[27].vint = capability;
	v->m_data_area[28].vint = max_capability;
	v->m_data_area[29].vint = lover_uid;
	v->m_data_area[30].length = (unsigned int)strlen(lover_name); 
	memcpy(v->m_data_area[30].vcharp, lover_name, v->m_data_area[30].length);
	v->m_data_area[31].vchar = authority_type;
	v->m_data_area[32].vchar = calling_petindex;
	v->m_data_area[33].vint64 = forbid_talk_time;
	v->m_data_area[34].length = (unsigned int)strlen(sublock_pw); 
	memcpy(v->m_data_area[34].vcharp, sublock_pw, v->m_data_area[34].length);
	v->m_data_area[35].vint = rolechest_data_len;
	v->m_data_area[36].length = (unsigned int)strlen(mentality_data); 
	memcpy(v->m_data_area[36].vcharp, mentality_data, v->m_data_area[36].length);
	v->m_data_area[37].length = (unsigned int)strlen(vip_data); 
	memcpy(v->m_data_area[37].vcharp, vip_data, v->m_data_area[37].length);
	v->m_data_area[38].length = (unsigned int)strlen(active_degree_data); 
	memcpy(v->m_data_area[38].vcharp, active_degree_data, v->m_data_area[38].length);
	v->m_data_area[39].length = (unsigned int)strlen(roleshop_data); 
	memcpy(v->m_data_area[39].vcharp, roleshop_data, v->m_data_area[39].length);
	v->m_data_area[40].length = (unsigned int)strlen(welfare_data); 
	memcpy(v->m_data_area[40].vcharp, welfare_data, v->m_data_area[40].length);
	v->m_data_area[41].length = (unsigned int)strlen(rolehangup_data); 
	memcpy(v->m_data_area[41].vcharp, rolehangup_data, v->m_data_area[41].length);
	v->m_data_area[42].length = (unsigned int)strlen(rolecustom_data); 
	memcpy(v->m_data_area[42].vcharp, rolecustom_data, v->m_data_area[42].length);
	v->m_data_area[43].length = (unsigned int)strlen(itemcolddown_data); 
	memcpy(v->m_data_area[43].vcharp, itemcolddown_data, v->m_data_area[43].length);
	v->m_data_area[44].length = (unsigned int)strlen(roleguildshop_data); 
	memcpy(v->m_data_area[44].vcharp, roleguildshop_data, v->m_data_area[44].length);
	v->m_data_area[45].length = (unsigned int)strlen(evaluate_data); 
	memcpy(v->m_data_area[45].vcharp, evaluate_data, v->m_data_area[45].length);
	v->m_data_area[46].length = (unsigned int)strlen(monitor_data); 
	memcpy(v->m_data_area[46].vcharp, monitor_data, v->m_data_area[46].length);
	v->m_data_area[47].length = (unsigned int)strlen(mounttime_data); 
	memcpy(v->m_data_area[47].vcharp, mounttime_data, v->m_data_area[47].length);
	v->m_data_area[48].length = (unsigned int)strlen(mysteryshop_data); 
	memcpy(v->m_data_area[48].vcharp, mysteryshop_data, v->m_data_area[48].length);
	v->m_data_area[49].length = (unsigned int)strlen(title_data); 
	memcpy(v->m_data_area[49].vcharp, title_data, v->m_data_area[49].length);
	v->m_data_area[50].length = (unsigned int)strlen(husongtask_data); 
	memcpy(v->m_data_area[50].vcharp, husongtask_data, v->m_data_area[50].length);
	v->m_data_area[51].length = (unsigned int)strlen(xianbangtask_data); 
	memcpy(v->m_data_area[51].vcharp, xianbangtask_data, v->m_data_area[51].length);
	v->m_data_area[52].length = (unsigned int)strlen(roleactivity_data); 
	memcpy(v->m_data_area[52].vcharp, roleactivity_data, v->m_data_area[52].length);
	v->m_data_area[53].length = (unsigned int)strlen(fbxianhunta_data); 
	memcpy(v->m_data_area[53].vcharp, fbxianhunta_data, v->m_data_area[53].length);
	v->m_data_area[54].length = (unsigned int)strlen(fbtowerdefend_data); 
	memcpy(v->m_data_area[54].vcharp, fbtowerdefend_data, v->m_data_area[54].length);
	v->m_data_area[55].length = (unsigned int)strlen(guild_longhui_data); 
	memcpy(v->m_data_area[55].vcharp, guild_longhui_data, v->m_data_area[55].length);
	v->m_data_area[56].vint64 = last_single_chat_monitor_time;
	v->m_data_area[57].length = (unsigned int)strlen(last_single_chat_monitor_msg); 
	memcpy(v->m_data_area[57].vcharp, last_single_chat_monitor_msg, v->m_data_area[57].length);
	v->m_data_area[58].vint64 = last_world_chat_monitor_time;
	v->m_data_area[59].length = (unsigned int)strlen(last_world_chat_monitor_msg); 
	memcpy(v->m_data_area[59].vcharp, last_world_chat_monitor_msg, v->m_data_area[59].length);
	v->m_data_area[60].vint64 = last_mail_monitor_time;
	v->m_data_area[61].length = (unsigned int)strlen(last_mail_monitor_subject); 
	memcpy(v->m_data_area[61].vcharp, last_mail_monitor_subject, v->m_data_area[61].length);
	v->m_data_area[62].vint = today_online_time;
	v->m_data_area[63].vint = lastday_online_time;
	v->m_data_area[64].vint = xianjie_level;
}

REGISTER(role_attr_detail2);
void role_attr_detail2::Update(const DataAdapter& v)
{
	role_attr_detail2_id = v.m_data_area[0].vint;
	role_id = v.m_data_area[1].vint;
	friendsetting_data = v.m_data_area[2].vcharp;
	rolechest_data = v.m_data_area[3].vcharp;
	effect_data = v.m_data_area[4].vcharp;
	card_ver = v.m_data_area[5].vint;
	card_data = v.m_data_area[6].vcharp;
	equipfb_data = v.m_data_area[7].vcharp;
	yuanlifb_common_data = v.m_data_area[8].vcharp;
	yuanlifb_jingying_data = v.m_data_area[9].vcharp;
	yuanlifb_autohook_data = v.m_data_area[10].vcharp;
	vip_chest_data = v.m_data_area[11].vcharp;
	equip_suit_data = v.m_data_area[12].vcharp;
	pet_image_data = v.m_data_area[13].vcharp;
	guild_task_data = v.m_data_area[14].vcharp;
	xianjie_data = v.m_data_area[15].vcharp;
	shenbing_data = v.m_data_area[16].vcharp;
	gengu_data = v.m_data_area[17].vcharp;
	autofb_data = v.m_data_area[18].vcharp;
	newequipfb_data = v.m_data_area[19].vcharp;
	xianjian_data = v.m_data_area[20].vcharp;
}
void role_attr_detail2::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = role_attr_detail2_id;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].length = (unsigned int)strlen(friendsetting_data); 
	memcpy(v->m_data_area[2].vcharp, friendsetting_data, v->m_data_area[2].length);
	v->m_data_area[3].length = (unsigned int)strlen(rolechest_data); 
	memcpy(v->m_data_area[3].vcharp, rolechest_data, v->m_data_area[3].length);
	v->m_data_area[4].length = (unsigned int)strlen(effect_data); 
	memcpy(v->m_data_area[4].vcharp, effect_data, v->m_data_area[4].length);
	v->m_data_area[5].vint = card_ver;
	v->m_data_area[6].length = (unsigned int)strlen(card_data); 
	memcpy(v->m_data_area[6].vcharp, card_data, v->m_data_area[6].length);
	v->m_data_area[7].length = (unsigned int)strlen(equipfb_data); 
	memcpy(v->m_data_area[7].vcharp, equipfb_data, v->m_data_area[7].length);
	v->m_data_area[8].length = (unsigned int)strlen(yuanlifb_common_data); 
	memcpy(v->m_data_area[8].vcharp, yuanlifb_common_data, v->m_data_area[8].length);
	v->m_data_area[9].length = (unsigned int)strlen(yuanlifb_jingying_data); 
	memcpy(v->m_data_area[9].vcharp, yuanlifb_jingying_data, v->m_data_area[9].length);
	v->m_data_area[10].length = (unsigned int)strlen(yuanlifb_autohook_data); 
	memcpy(v->m_data_area[10].vcharp, yuanlifb_autohook_data, v->m_data_area[10].length);
	v->m_data_area[11].length = (unsigned int)strlen(vip_chest_data); 
	memcpy(v->m_data_area[11].vcharp, vip_chest_data, v->m_data_area[11].length);
	v->m_data_area[12].length = (unsigned int)strlen(equip_suit_data); 
	memcpy(v->m_data_area[12].vcharp, equip_suit_data, v->m_data_area[12].length);
	v->m_data_area[13].length = (unsigned int)strlen(pet_image_data); 
	memcpy(v->m_data_area[13].vcharp, pet_image_data, v->m_data_area[13].length);
	v->m_data_area[14].length = (unsigned int)strlen(guild_task_data); 
	memcpy(v->m_data_area[14].vcharp, guild_task_data, v->m_data_area[14].length);
	v->m_data_area[15].length = (unsigned int)strlen(xianjie_data); 
	memcpy(v->m_data_area[15].vcharp, xianjie_data, v->m_data_area[15].length);
	v->m_data_area[16].length = (unsigned int)strlen(shenbing_data); 
	memcpy(v->m_data_area[16].vcharp, shenbing_data, v->m_data_area[16].length);
	v->m_data_area[17].length = (unsigned int)strlen(gengu_data); 
	memcpy(v->m_data_area[17].vcharp, gengu_data, v->m_data_area[17].length);
	v->m_data_area[18].length = (unsigned int)strlen(autofb_data); 
	memcpy(v->m_data_area[18].vcharp, autofb_data, v->m_data_area[18].length);
	v->m_data_area[19].length = (unsigned int)strlen(newequipfb_data); 
	memcpy(v->m_data_area[19].vcharp, newequipfb_data, v->m_data_area[19].length);
	v->m_data_area[20].length = (unsigned int)strlen(xianjian_data); 
	memcpy(v->m_data_area[20].vcharp, xianjian_data, v->m_data_area[20].length);
}

REGISTER(role_id_map);
void role_id_map::Update(const DataAdapter& v)
{
	idrole_id_map = v.m_data_area[0].vint64;
	is_use = v.m_data_area[1].vint;
}
void role_id_map::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idrole_id_map;
	v->m_data_area[1].vint = is_use;
}

REGISTER(role_name_map);
void role_name_map::Update(const DataAdapter& v)
{
	idrole_name_map = v.m_data_area[0].vint64;
	db_index = v.m_data_area[1].vint;
	role_id = v.m_data_area[2].vint;
	role_name = v.m_data_area[3].vcharp;
	plat_user_name = v.m_data_area[4].vcharp;
}
void role_name_map::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idrole_name_map;
	v->m_data_area[1].vint = db_index;
	v->m_data_area[2].vint = role_id;
	v->m_data_area[3].length = (unsigned int)strlen(role_name); 
	memcpy(v->m_data_area[3].vcharp, role_name, v->m_data_area[3].length);
	v->m_data_area[4].length = (unsigned int)strlen(plat_user_name); 
	memcpy(v->m_data_area[4].vcharp, plat_user_name, v->m_data_area[4].length);
}

REGISTER(roleskill);
void roleskill::Update(const DataAdapter& v)
{
	idroleskill = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	skill_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	skill_level = v.m_data_area[4].vint;
	skill_id = v.m_data_area[5].vint;
	last_perform_time = v.m_data_area[6].vint64;
}
void roleskill::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idroleskill;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = skill_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = skill_level;
	v->m_data_area[5].vint = skill_id;
	v->m_data_area[6].vint64 = last_perform_time;
}

REGISTER(shizhuang);
void shizhuang::Update(const DataAdapter& v)
{
	idzhizhuang = v.m_data_area[0].vint;
	role_id = v.m_data_area[1].vint;
	part = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	is_active = v.m_data_area[4].vint;
	strength_level = v.m_data_area[5].vint;
	lucky_val = v.m_data_area[6].vint;
	select_seq = v.m_data_area[7].vint;
	part_flag = v.m_data_area[8].vint;
	is_active_part = v.m_data_area[9].vint;
	active_sz_flag = v.m_data_area[10].vint64;
	history_active_sz_flag = v.m_data_area[11].vint64;
	time_sz_list = v.m_data_area[12].vcharp;
	fulu_list = v.m_data_area[13].vcharp;
}
void shizhuang::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint = idzhizhuang;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = part;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = is_active;
	v->m_data_area[5].vint = strength_level;
	v->m_data_area[6].vint = lucky_val;
	v->m_data_area[7].vint = select_seq;
	v->m_data_area[8].vint = part_flag;
	v->m_data_area[9].vint = is_active_part;
	v->m_data_area[10].vint64 = active_sz_flag;
	v->m_data_area[11].vint64 = history_active_sz_flag;
	v->m_data_area[12].length = (unsigned int)strlen(time_sz_list); 
	memcpy(v->m_data_area[12].vcharp, time_sz_list, v->m_data_area[12].length);
	v->m_data_area[13].length = (unsigned int)strlen(fulu_list); 
	memcpy(v->m_data_area[13].vcharp, fulu_list, v->m_data_area[13].length);
}

REGISTER(systemmail);
void systemmail::Update(const DataAdapter& v)
{
	systemmail_id = v.m_data_area[0].vint64;
	uid = v.m_data_area[1].vint;
	recv_time = v.m_data_area[2].vint64;
	kind = v.m_data_area[3].vint;
	is_read = v.m_data_area[4].vint;
	is_lock = v.m_data_area[5].vint;
	coin = v.m_data_area[6].vint;
	coin_bind = v.m_data_area[7].vint;
	gold = v.m_data_area[8].vint;
	gold_bind = v.m_data_area[9].vint;
	subject = v.m_data_area[10].vcharp;
	content = v.m_data_area[11].vcharp;
	item_id1 = v.m_data_area[12].vint;
	item_is_bind1 = v.m_data_area[13].vchar;
	item_num1 = v.m_data_area[14].vint;
	item_invalid_time1 = v.m_data_area[15].vint64;
	item_param1 = v.m_data_area[16].vcharp;
	item_id2 = v.m_data_area[17].vint;
	item_is_bind2 = v.m_data_area[18].vchar;
	item_num2 = v.m_data_area[19].vint;
	item_invalid_time2 = v.m_data_area[20].vint64;
	item_param2 = v.m_data_area[21].vcharp;
	item_id3 = v.m_data_area[22].vint;
	item_is_bind3 = v.m_data_area[23].vchar;
	item_num3 = v.m_data_area[24].vint;
	item_invalid_time3 = v.m_data_area[25].vint64;
	item_param3 = v.m_data_area[26].vcharp;
	virtual_item_data = v.m_data_area[27].vcharp;
}
void systemmail::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = systemmail_id;
	v->m_data_area[1].vint = uid;
	v->m_data_area[2].vint64 = recv_time;
	v->m_data_area[3].vint = kind;
	v->m_data_area[4].vint = is_read;
	v->m_data_area[5].vint = is_lock;
	v->m_data_area[6].vint = coin;
	v->m_data_area[7].vint = coin_bind;
	v->m_data_area[8].vint = gold;
	v->m_data_area[9].vint = gold_bind;
	v->m_data_area[10].length = (unsigned int)strlen(subject); 
	memcpy(v->m_data_area[10].vcharp, subject, v->m_data_area[10].length);
	v->m_data_area[11].length = (unsigned int)strlen(content); 
	memcpy(v->m_data_area[11].vcharp, content, v->m_data_area[11].length);
	v->m_data_area[12].vint = item_id1;
	v->m_data_area[13].vchar = item_is_bind1;
	v->m_data_area[14].vint = item_num1;
	v->m_data_area[15].vint64 = item_invalid_time1;
	v->m_data_area[16].length = (unsigned int)strlen(item_param1); 
	memcpy(v->m_data_area[16].vcharp, item_param1, v->m_data_area[16].length);
	v->m_data_area[17].vint = item_id2;
	v->m_data_area[18].vchar = item_is_bind2;
	v->m_data_area[19].vint = item_num2;
	v->m_data_area[20].vint64 = item_invalid_time2;
	v->m_data_area[21].length = (unsigned int)strlen(item_param2); 
	memcpy(v->m_data_area[21].vcharp, item_param2, v->m_data_area[21].length);
	v->m_data_area[22].vint = item_id3;
	v->m_data_area[23].vchar = item_is_bind3;
	v->m_data_area[24].vint = item_num3;
	v->m_data_area[25].vint64 = item_invalid_time3;
	v->m_data_area[26].length = (unsigned int)strlen(item_param3); 
	memcpy(v->m_data_area[26].vcharp, item_param3, v->m_data_area[26].length);
	v->m_data_area[27].length = (unsigned int)strlen(virtual_item_data); 
	memcpy(v->m_data_area[27].vcharp, virtual_item_data, v->m_data_area[27].length);
}

REGISTER(systemmail_event);
void systemmail_event::Update(const DataAdapter& v)
{
	idevent = v.m_data_area[0].vint64;
	condition_type = v.m_data_area[1].vint;
	condition_param = v.m_data_area[2].vint64;
	recv_time = v.m_data_area[3].vint64;
	coin = v.m_data_area[4].vint;
	coin_bind = v.m_data_area[5].vint;
	gold = v.m_data_area[6].vint;
	gold_bind = v.m_data_area[7].vint;
	subject = v.m_data_area[8].vcharp;
	content = v.m_data_area[9].vcharp;
	item_id1 = v.m_data_area[10].vint;
	item_is_bind1 = v.m_data_area[11].vchar;
	item_num1 = v.m_data_area[12].vint;
	item_invalid_time1 = v.m_data_area[13].vint64;
	item_param1 = v.m_data_area[14].vcharp;
	item_id2 = v.m_data_area[15].vint;
	item_is_bind2 = v.m_data_area[16].vchar;
	item_num2 = v.m_data_area[17].vint;
	item_invalid_time2 = v.m_data_area[18].vint64;
	item_param2 = v.m_data_area[19].vcharp;
	item_id3 = v.m_data_area[20].vint;
	item_is_bind3 = v.m_data_area[21].vchar;
	item_num3 = v.m_data_area[22].vint;
	item_invalid_time3 = v.m_data_area[23].vint64;
	item_param3 = v.m_data_area[24].vcharp;
	virtual_item_data = v.m_data_area[25].vcharp;
}
void systemmail_event::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idevent;
	v->m_data_area[1].vint = condition_type;
	v->m_data_area[2].vint64 = condition_param;
	v->m_data_area[3].vint64 = recv_time;
	v->m_data_area[4].vint = coin;
	v->m_data_area[5].vint = coin_bind;
	v->m_data_area[6].vint = gold;
	v->m_data_area[7].vint = gold_bind;
	v->m_data_area[8].length = (unsigned int)strlen(subject); 
	memcpy(v->m_data_area[8].vcharp, subject, v->m_data_area[8].length);
	v->m_data_area[9].length = (unsigned int)strlen(content); 
	memcpy(v->m_data_area[9].vcharp, content, v->m_data_area[9].length);
	v->m_data_area[10].vint = item_id1;
	v->m_data_area[11].vchar = item_is_bind1;
	v->m_data_area[12].vint = item_num1;
	v->m_data_area[13].vint64 = item_invalid_time1;
	v->m_data_area[14].length = (unsigned int)strlen(item_param1); 
	memcpy(v->m_data_area[14].vcharp, item_param1, v->m_data_area[14].length);
	v->m_data_area[15].vint = item_id2;
	v->m_data_area[16].vchar = item_is_bind2;
	v->m_data_area[17].vint = item_num2;
	v->m_data_area[18].vint64 = item_invalid_time2;
	v->m_data_area[19].length = (unsigned int)strlen(item_param2); 
	memcpy(v->m_data_area[19].vcharp, item_param2, v->m_data_area[19].length);
	v->m_data_area[20].vint = item_id3;
	v->m_data_area[21].vchar = item_is_bind3;
	v->m_data_area[22].vint = item_num3;
	v->m_data_area[23].vint64 = item_invalid_time3;
	v->m_data_area[24].length = (unsigned int)strlen(item_param3); 
	memcpy(v->m_data_area[24].vcharp, item_param3, v->m_data_area[24].length);
	v->m_data_area[25].length = (unsigned int)strlen(virtual_item_data); 
	memcpy(v->m_data_area[25].vcharp, virtual_item_data, v->m_data_area[25].length);
}

REGISTER(taskphase);
void taskphase::Update(const DataAdapter& v)
{
	idtaskphase = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	taskphase_index = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	task_id = v.m_data_area[4].vint;
	taskphase_data = v.m_data_area[5].vcharp;
}
void taskphase::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idtaskphase;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = taskphase_index;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = task_id;
	v->m_data_area[5].length = (unsigned int)strlen(taskphase_data); 
	memcpy(v->m_data_area[5].vcharp, taskphase_data, v->m_data_area[5].length);
}

REGISTER(taskrecorder);
void taskrecorder::Update(const DataAdapter& v)
{
	idtaskrecorder = v.m_data_area[0].vint64;
	role_id = v.m_data_area[1].vint;
	task_id = v.m_data_area[2].vint;
	FOR_INDEX = v.m_data_area[3].vint64;
	total_num = v.m_data_area[4].vint;
	day_time = v.m_data_area[5].vint64;
	day_num = v.m_data_area[6].vint;
}
void taskrecorder::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idtaskrecorder;
	v->m_data_area[1].vint = role_id;
	v->m_data_area[2].vint = task_id;
	v->m_data_area[3].vint64 = FOR_INDEX;
	v->m_data_area[4].vint = total_num;
	v->m_data_area[5].vint64 = day_time;
	v->m_data_area[6].vint = day_num;
}

REGISTER(teamrank);
void teamrank::Update(const DataAdapter& v)
{
	idteamrank = v.m_data_area[0].vint64;
	rank_index = v.m_data_area[1].vint;
	uid1 = v.m_data_area[2].vint;
	uid2 = v.m_data_area[3].vint;
	uid3 = v.m_data_area[4].vint;
	user_name1 = v.m_data_area[5].vcharp;
	user_name2 = v.m_data_area[6].vcharp;
	user_name3 = v.m_data_area[7].vcharp;
	camp1 = v.m_data_area[8].vchar;
	camp2 = v.m_data_area[9].vchar;
	camp3 = v.m_data_area[10].vchar;
	rank_type = v.m_data_area[11].vint;
	rank_value = v.m_data_area[12].vint64;
	flexible_int = v.m_data_area[13].vint;
	flexible_ll = v.m_data_area[14].vint64;
}
void teamrank::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idteamrank;
	v->m_data_area[1].vint = rank_index;
	v->m_data_area[2].vint = uid1;
	v->m_data_area[3].vint = uid2;
	v->m_data_area[4].vint = uid3;
	v->m_data_area[5].length = (unsigned int)strlen(user_name1); 
	memcpy(v->m_data_area[5].vcharp, user_name1, v->m_data_area[5].length);
	v->m_data_area[6].length = (unsigned int)strlen(user_name2); 
	memcpy(v->m_data_area[6].vcharp, user_name2, v->m_data_area[6].length);
	v->m_data_area[7].length = (unsigned int)strlen(user_name3); 
	memcpy(v->m_data_area[7].vcharp, user_name3, v->m_data_area[7].length);
	v->m_data_area[8].vchar = camp1;
	v->m_data_area[9].vchar = camp2;
	v->m_data_area[10].vchar = camp3;
	v->m_data_area[11].vint = rank_type;
	v->m_data_area[12].vint64 = rank_value;
	v->m_data_area[13].vint = flexible_int;
	v->m_data_area[14].vint64 = flexible_ll;
}

REGISTER(worldstatus);
void worldstatus::Update(const DataAdapter& v)
{
	idworldstatus = v.m_data_area[0].vint64;
	FOR_INDEX = v.m_data_area[1].vint64;
	start_time = v.m_data_area[2].vint64;
	world_time = v.m_data_area[3].vint;
	last_update_dayid = v.m_data_area[4].vint64;
	xianmengzhan_mengzhu_id = v.m_data_area[5].vint;
	cur_shop_limit_item_list = v.m_data_area[6].vcharp;
	cur_shop_limit_item_reset_mark = v.m_data_area[7].vint;
	mingrentang_data = v.m_data_area[8].vcharp;
	toprank_data = v.m_data_area[9].vcharp;
	worldevent_ver = v.m_data_area[10].vint;
	worldevent_data = v.m_data_area[11].vcharp;
	yuanlifb_lord_data = v.m_data_area[12].vcharp;
	gongchengzhan_data = v.m_data_area[13].vcharp;
	openserver_chongci_data = v.m_data_area[14].vcharp;
	total_role_prof_count_list = v.m_data_area[15].vcharp;
	total_give_flower_num = v.m_data_area[16].vint;
	total_chest_shop_buy_count = v.m_data_area[17].vint;
	combine_server_activity_data = v.m_data_area[18].vcharp;
	marry_reserve_data = v.m_data_area[19].vcharp;
	rand_activity_data = v.m_data_area[20].vcharp;
	activity_open_flag = v.m_data_area[21].vint;
	special_roll_data = v.m_data_area[22].vcharp;
}
void worldstatus::Save(DataAdapter *v) const
{
	v->m_data_area[0].vint64 = idworldstatus;
	v->m_data_area[1].vint64 = FOR_INDEX;
	v->m_data_area[2].vint64 = start_time;
	v->m_data_area[3].vint = world_time;
	v->m_data_area[4].vint64 = last_update_dayid;
	v->m_data_area[5].vint = xianmengzhan_mengzhu_id;
	v->m_data_area[6].length = (unsigned int)strlen(cur_shop_limit_item_list); 
	memcpy(v->m_data_area[6].vcharp, cur_shop_limit_item_list, v->m_data_area[6].length);
	v->m_data_area[7].vint = cur_shop_limit_item_reset_mark;
	v->m_data_area[8].length = (unsigned int)strlen(mingrentang_data); 
	memcpy(v->m_data_area[8].vcharp, mingrentang_data, v->m_data_area[8].length);
	v->m_data_area[9].length = (unsigned int)strlen(toprank_data); 
	memcpy(v->m_data_area[9].vcharp, toprank_data, v->m_data_area[9].length);
	v->m_data_area[10].vint = worldevent_ver;
	v->m_data_area[11].length = (unsigned int)strlen(worldevent_data); 
	memcpy(v->m_data_area[11].vcharp, worldevent_data, v->m_data_area[11].length);
	v->m_data_area[12].length = (unsigned int)strlen(yuanlifb_lord_data); 
	memcpy(v->m_data_area[12].vcharp, yuanlifb_lord_data, v->m_data_area[12].length);
	v->m_data_area[13].length = (unsigned int)strlen(gongchengzhan_data); 
	memcpy(v->m_data_area[13].vcharp, gongchengzhan_data, v->m_data_area[13].length);
	v->m_data_area[14].length = (unsigned int)strlen(openserver_chongci_data); 
	memcpy(v->m_data_area[14].vcharp, openserver_chongci_data, v->m_data_area[14].length);
	v->m_data_area[15].length = (unsigned int)strlen(total_role_prof_count_list); 
	memcpy(v->m_data_area[15].vcharp, total_role_prof_count_list, v->m_data_area[15].length);
	v->m_data_area[16].vint = total_give_flower_num;
	v->m_data_area[17].vint = total_chest_shop_buy_count;
	v->m_data_area[18].length = (unsigned int)strlen(combine_server_activity_data); 
	memcpy(v->m_data_area[18].vcharp, combine_server_activity_data, v->m_data_area[18].length);
	v->m_data_area[19].length = (unsigned int)strlen(marry_reserve_data); 
	memcpy(v->m_data_area[19].vcharp, marry_reserve_data, v->m_data_area[19].length);
	v->m_data_area[20].length = (unsigned int)strlen(rand_activity_data); 
	memcpy(v->m_data_area[20].vcharp, rand_activity_data, v->m_data_area[20].length);
	v->m_data_area[21].vint = activity_open_flag;
	v->m_data_area[22].length = (unsigned int)strlen(special_roll_data); 
	memcpy(v->m_data_area[22].vcharp, special_roll_data, v->m_data_area[22].length);
}

}

