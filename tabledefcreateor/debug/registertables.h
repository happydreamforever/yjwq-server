

#ifndef REGISTERTABLES_H
#define REGISTERTABLES_H

#include "dbopera/dataadapter.h"
#include "fastdb.h"
USE_FASTDB_NAMESPACE

namespace tabledef
{


class accountgold
{
public:
	int8 accountgold_id;
	const char* plat_user_name;
	int8 gold;
	int8 gold_history;
	int8 last_get_gold_time;
	int4 authority_type;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return accountgold_id; }


	TYPE_DESCRIPTOR((
		KEY(accountgold_id, INDEXED),
		KEY(plat_user_name, INDEXED),
		FIELD(gold),
		FIELD(gold_history),
		FIELD(last_get_gold_time),
		FIELD(authority_type)
		));

};


class accountidentity
{
public:
	int4 idAccountIdentity;
	const char* plat_user_name;
	const char* name;
	const char* identity_num;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idAccountIdentity; }


	TYPE_DESCRIPTOR((
		KEY(idAccountIdentity, INDEXED),
		FIELD(plat_user_name),
		FIELD(name),
		KEY(identity_num, INDEXED)
		));

};


class achieve
{
public:
	int8 role_achieve_id;
	int4 role_id;
	int4 achieve_id;
	int8 FOR_INDEX;
	int4 record0;
	int4 record1;
	int4 is_complete;
	int4 is_rewarded;
	int8 active_time;
	int8 complete_time;
	int4 achieve_flag;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return role_achieve_id; }


	TYPE_DESCRIPTOR((
		KEY(role_achieve_id, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(achieve_id),
		KEY(FOR_INDEX, INDEXED),
		FIELD(record0),
		FIELD(record1),
		FIELD(is_complete),
		FIELD(is_rewarded),
		FIELD(active_time),
		FIELD(complete_time),
		FIELD(achieve_flag)
		));

};


class blacklists
{
public:
	int8 hate_id;
	int4 role_id;
	int4 black_index;
	int8 FOR_INDEX;
	int4 hate_uid;
	const char* hate_name;
	int1 hate_sex;
	int1 hate_prof;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return hate_id; }


	TYPE_DESCRIPTOR((
		KEY(hate_id, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(black_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(hate_uid),
		FIELD(hate_name),
		FIELD(hate_sex),
		FIELD(hate_prof)
		));

};


class camp
{
public:
	int4 idcamp;
	int4 camp_type;
	int4 role_count;
	int4 guild_count;
	int4 rich_level;
	int8 earnings_end_time1;
	int4 earnings1;
	int8 earnings_end_time2;
	int4 earnings2;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idcamp; }


	TYPE_DESCRIPTOR((
		KEY(idcamp, INDEXED),
		KEY(camp_type, INDEXED),
		FIELD(role_count),
		FIELD(guild_count),
		FIELD(rich_level),
		FIELD(earnings_end_time1),
		FIELD(earnings1),
		FIELD(earnings_end_time2),
		FIELD(earnings2)
		));

};


class command
{
public:
	int4 idcommand;
	const char* creator;
	int8 createtime;
	int1 type;
	const char* cmd;
	int8 confirmtime;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idcommand; }


	TYPE_DESCRIPTOR((
		KEY(idcommand, INDEXED),
		FIELD(creator),
		FIELD(createtime),
		FIELD(type),
		FIELD(cmd),
		KEY(confirmtime, INDEXED)
		));

};


class crossrecord
{
public:
	int8 idcrossrecord;
	int4 role_id;
	const char* role_name;
	int4 level;
	int1 sex;
	int1 prof;
	int1 camp;
	const char* record_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idcrossrecord; }


	TYPE_DESCRIPTOR((
		KEY(idcrossrecord, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(role_name),
		FIELD(level),
		FIELD(sex),
		FIELD(prof),
		FIELD(camp),
		FIELD(record_data)
		));

};


class crossstatus
{
public:
	int8 idcrossstatus;
	int8 FOR_INDEX;
	int4 last_update_dayid;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idcrossstatus; }


	TYPE_DESCRIPTOR((
		KEY(idcrossstatus, INDEXED),
		FIELD(FOR_INDEX),
		FIELD(last_update_dayid)
		));

};


class dailyfind
{
public:
	int8 iddailyfind;
	int4 role_id;
	int8 FOR_INDEX;
	int4 find_time;
	int4 role_level;
	int4 find_index;
	int4 param;
	int8 param1;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return iddailyfind; }


	TYPE_DESCRIPTOR((
		KEY(iddailyfind, INDEXED),
		KEY(role_id, INDEXED),
		KEY(FOR_INDEX, INDEXED),
		FIELD(find_time),
		FIELD(role_level),
		FIELD(find_index),
		FIELD(param),
		FIELD(param1)
		));

};


class enemy
{
public:
	int8 idenemy;
	int4 role_id;
	int8 FOR_INDEX;
	const char* enemy_gamename;
	int1 enemy_prof;
	int1 enemy_sex;
	int4 enemy_uid;
	int4 kill_count;
	int8 last_kill_time;
	int4 enemy_index;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idenemy; }


	TYPE_DESCRIPTOR((
		KEY(idenemy, INDEXED),
		KEY(role_id, INDEXED),
		KEY(FOR_INDEX, INDEXED),
		FIELD(enemy_gamename),
		FIELD(enemy_prof),
		FIELD(enemy_sex),
		FIELD(enemy_uid),
		FIELD(kill_count),
		FIELD(last_kill_time),
		FIELD(enemy_index)
		));

};


class friends
{
public:
	int8 idfriend;
	int4 role_id;
	int8 FOR_INDEX;
	int1 friend_prof;
	int1 friend_sex;
	const char* friend_gamename;
	int4 friend_uid;
	int4 intimacy;
	int4 team_today_intimacy;
	int4 friend_index;
	const char* ftag;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idfriend; }


	TYPE_DESCRIPTOR((
		KEY(idfriend, INDEXED),
		KEY(role_id, INDEXED),
		KEY(FOR_INDEX, INDEXED),
		FIELD(friend_prof),
		FIELD(friend_sex),
		FIELD(friend_gamename),
		FIELD(friend_uid),
		FIELD(intimacy),
		FIELD(team_today_intimacy),
		FIELD(friend_index),
		FIELD(ftag)
		));

};


class guild
{
public:
	int8 guild_id_inc;
	int4 guild_id;
	const char* guild_name;
	int8 create_time;
	int4 guild_level;
	int4 guild_exp;
	int4 xiangfang_level;
	int4 jianzhu_level1;
	int4 jianzhu_exp1;
	int4 jianzhu_level2;
	int4 jianzhu_exp2;
	int4 jianzhu_level3;
	int4 jianzhu_exp3;
	int4 jianzhu_level4;
	int4 jianzhu_exp4;
	int4 camp;
	const char* notice;
	int4 storage_use_limit;
	int4 shop_use_limit;
	int4 boss_level;
	int8 boss_exp;
	int4 boss_growup_value;
	int8 last_update_dayid;
	int4 warning_dismiss_days;
	int4 applyfor_setup;
	int1 boss_call_day_count;
	int8 last_active_time;
	int4 guild_task_score;
	int4 tianci_tongbi_day_count;
	int4 auto_kickout_setup;
	int4 tower_defend_daycount;
	int4 guild_max_capability;
	int4 personal_tower_defend_max_wave;
	int4 personal_equip_fb_max_layer;
	int4 today_kill_shenjiang_flag;
	int4 csqd_kill_boss_count;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return guild_id_inc; }


	TYPE_DESCRIPTOR((
		KEY(guild_id_inc, INDEXED),
		KEY(guild_id, INDEXED),
		FIELD(guild_name),
		FIELD(create_time),
		FIELD(guild_level),
		FIELD(guild_exp),
		FIELD(xiangfang_level),
		FIELD(jianzhu_level1),
		FIELD(jianzhu_exp1),
		FIELD(jianzhu_level2),
		FIELD(jianzhu_exp2),
		FIELD(jianzhu_level3),
		FIELD(jianzhu_exp3),
		FIELD(jianzhu_level4),
		FIELD(jianzhu_exp4),
		FIELD(camp),
		FIELD(notice),
		FIELD(storage_use_limit),
		FIELD(shop_use_limit),
		FIELD(boss_level),
		FIELD(boss_exp),
		FIELD(boss_growup_value),
		FIELD(last_update_dayid),
		FIELD(warning_dismiss_days),
		FIELD(applyfor_setup),
		FIELD(boss_call_day_count),
		FIELD(last_active_time),
		FIELD(guild_task_score),
		FIELD(tianci_tongbi_day_count),
		FIELD(auto_kickout_setup),
		FIELD(tower_defend_daycount),
		FIELD(guild_max_capability),
		FIELD(personal_tower_defend_max_wave),
		FIELD(personal_equip_fb_max_layer),
		FIELD(today_kill_shenjiang_flag),
		FIELD(csqd_kill_boss_count)
		));

};


class guildachieve
{
public:
	int8 idguildachieve;
	int4 guild_id;
	int4 achieve_id;
	int8 FOR_INDEX;
	int4 record_value;
	int1 is_complete;
	int8 complete_time;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguildachieve; }


	TYPE_DESCRIPTOR((
		KEY(idguildachieve, INDEXED),
		KEY(guild_id, INDEXED),
		FIELD(achieve_id),
		KEY(FOR_INDEX, INDEXED),
		FIELD(record_value),
		FIELD(is_complete),
		FIELD(complete_time)
		));

};


class guildapplyfor
{
public:
	int8 idguildapplyfor;
	int4 guild_id;
	int4 apply_for_index;
	int8 FOR_INDEX;
	int4 uid;
	const char* role_name;
	const char* plat_name;
	int4 level;
	int4 prof;
	int4 sex;
	int1 vip_type;
	int4 vip_level;
	int4 capability;
	int8 applyfor_time;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguildapplyfor; }


	TYPE_DESCRIPTOR((
		KEY(idguildapplyfor, INDEXED),
		KEY(guild_id, INDEXED),
		FIELD(apply_for_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(uid),
		FIELD(role_name),
		FIELD(plat_name),
		FIELD(level),
		FIELD(prof),
		FIELD(sex),
		FIELD(vip_type),
		FIELD(vip_level),
		FIELD(capability),
		FIELD(applyfor_time)
		));

};


class guildevent
{
public:
	int8 idguildevent;
	int4 guild_id;
	int4 event_index;
	int8 FOR_INDEX;
	int4 event_type;
	const char* event_owner;
	int4 event_owner_post;
	int8 event_time;
	int4 big_event;
	int4 cannot_remove;
	int4 param0;
	int4 param1;
	int4 param2;
	int4 param3;
	const char* sparam0;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguildevent; }


	TYPE_DESCRIPTOR((
		KEY(idguildevent, INDEXED),
		KEY(guild_id, INDEXED),
		FIELD(event_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(event_type),
		FIELD(event_owner),
		FIELD(event_owner_post),
		FIELD(event_time),
		FIELD(big_event),
		FIELD(cannot_remove),
		FIELD(param0),
		FIELD(param1),
		FIELD(param2),
		FIELD(param3),
		FIELD(sparam0)
		));

};


class guildmember
{
public:
	int8 idguildmember;
	int4 guild_id;
	int4 member_index;
	int8 FOR_INDEX;
	int4 uid;
	const char* role_name;
	const char* plat_name;
	int4 level;
	int4 sex;
	int4 prof;
	int4 post;
	int4 gongxian;
	int4 total_gongxian;
	int4 zhangong;
	int4 caifu;
	int4 capability;
	int4 vip_type;
	int4 vip_level;
	int8 join_time;
	int8 last_login_time;
	int4 guild_task_luck;
	int4 blessing_count;
	int4 be_blessing_count;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguildmember; }


	TYPE_DESCRIPTOR((
		KEY(idguildmember, INDEXED),
		KEY(guild_id, INDEXED),
		FIELD(member_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(uid),
		FIELD(role_name),
		FIELD(plat_name),
		FIELD(level),
		FIELD(sex),
		FIELD(prof),
		FIELD(post),
		FIELD(gongxian),
		FIELD(total_gongxian),
		FIELD(zhangong),
		FIELD(caifu),
		FIELD(capability),
		FIELD(vip_type),
		FIELD(vip_level),
		FIELD(join_time),
		FIELD(last_login_time),
		FIELD(guild_task_luck),
		FIELD(blessing_count),
		FIELD(be_blessing_count)
		));

};


class guildstorage
{
public:
	int8 idguildstorage;
	int4 guild_id;
	int4 item_index;
	int8 FOR_INDEX;
	int4 item_id;
	int1 item_is_bind;
	int4 item_num;
	int8 item_invalid_time;
	const char* item_param;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguildstorage; }


	TYPE_DESCRIPTOR((
		KEY(idguildstorage, INDEXED),
		KEY(guild_id, INDEXED),
		FIELD(item_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(item_id),
		FIELD(item_is_bind),
		FIELD(item_num),
		FIELD(item_invalid_time),
		FIELD(item_param)
		));

};


class guildunion
{
public:
	int8 idguild_union;
	int4 guild_id_1;
	int4 guild_id_2;
	int8 FOR_INDEX;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguild_union; }


	TYPE_DESCRIPTOR((
		KEY(idguild_union, INDEXED),
		FIELD(guild_id_1),
		FIELD(guild_id_2),
		KEY(FOR_INDEX, INDEXED)
		));

};


class guildunion_applyfor
{
public:
	int8 idguildunion_applyfor;
	int4 guild_id;
	int4 applyfor_guild_id;
	int8 applyfor_time;
	int8 FOR_INDEX;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idguildunion_applyfor; }


	TYPE_DESCRIPTOR((
		KEY(idguildunion_applyfor, INDEXED),
		FIELD(guild_id),
		FIELD(applyfor_guild_id),
		FIELD(applyfor_time),
		KEY(FOR_INDEX, INDEXED)
		));

};


class hotkey
{
public:
	int8 hotkey_id;
	int4 role_id;
	int4 hotkey_index;
	int8 FOR_INDEX;
	int1 hotkey_item_type;
	int4 hotkey_item_id;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return hotkey_id; }


	TYPE_DESCRIPTOR((
		KEY(hotkey_id, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(hotkey_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(hotkey_item_type),
		FIELD(hotkey_item_id)
		));

};


class itemlist
{
public:
	int8 iditemlist;
	int4 role_id;
	int4 itemlist_index;
	int8 FOR_INDEX;
	int4 item_id;
	int1 is_bind;
	int4 num;
	int8 invalid_time;
	int4 gold_price;
	const char* param;
	const char* special_param;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return iditemlist; }


	TYPE_DESCRIPTOR((
		KEY(iditemlist, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(itemlist_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(item_id),
		FIELD(is_bind),
		FIELD(num),
		FIELD(invalid_time),
		FIELD(gold_price),
		FIELD(param),
		FIELD(special_param)
		));

};


class lingmai
{
public:
	int8 idlingmai;
	int8 unique_id;
	int4 owner_uid;
	const char* owner_name;
	int4 owner_level;
	int4 owner_camp;
	int4 lingmai_type;
	int4 reward_index;
	int4 scene_id;
	int4 pos_x;
	int4 pos_y;
	int8 plant_timestamp;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idlingmai; }


	TYPE_DESCRIPTOR((
		KEY(idlingmai, INDEXED),
		KEY(unique_id, INDEXED),
		FIELD(owner_uid),
		FIELD(owner_name),
		FIELD(owner_level),
		FIELD(owner_camp),
		FIELD(lingmai_type),
		FIELD(reward_index),
		FIELD(scene_id),
		FIELD(pos_x),
		FIELD(pos_y),
		FIELD(plant_timestamp)
		));

};


class login
{
public:
	int8 login_id;
	const char* plat_user_name;
	int4 db_index;
	int4 role_id_1;
	int4 role_id_2;
	int4 role_id_3;
	int8 lastlogintime;
	int8 createtime;
	int8 forbidtime;
	int1 is_anti_wallow;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return login_id; }


	TYPE_DESCRIPTOR((
		KEY(login_id, INDEXED),
		KEY(plat_user_name, INDEXED),
		FIELD(db_index),
		FIELD(role_id_1),
		FIELD(role_id_2),
		FIELD(role_id_3),
		FIELD(lastlogintime),
		FIELD(createtime),
		FIELD(forbidtime),
		FIELD(is_anti_wallow)
		));

};


class mail
{
public:
	int8 idmail;
	int4 uid;
	int4 mail_index;
	int8 FOR_INDEX;
	int4 sender_uid;
	const char* sender_name;
	int8 recv_time;
	int4 kind;
	int4 is_read;
	int4 is_lock;
	int4 coin;
	int4 coin_bind;
	int4 gold;
	int4 gold_bind;
	const char* subject;
	const char* content;
	int4 item_id1;
	int1 item_is_bind1;
	int4 item_num1;
	int8 item_invalid_time1;
	const char* item_param1;
	int4 item_id2;
	int1 item_is_bind2;
	int4 item_num2;
	int8 item_invalid_time2;
	const char* item_param2;
	int4 item_id3;
	int1 item_is_bind3;
	int4 item_num3;
	int8 item_invalid_time3;
	const char* item_param3;
	const char* virtual_item_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idmail; }


	TYPE_DESCRIPTOR((
		KEY(idmail, INDEXED),
		KEY(uid, INDEXED),
		FIELD(mail_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(sender_uid),
		FIELD(sender_name),
		FIELD(recv_time),
		FIELD(kind),
		FIELD(is_read),
		FIELD(is_lock),
		FIELD(coin),
		FIELD(coin_bind),
		FIELD(gold),
		FIELD(gold_bind),
		FIELD(subject),
		FIELD(content),
		FIELD(item_id1),
		FIELD(item_is_bind1),
		FIELD(item_num1),
		FIELD(item_invalid_time1),
		FIELD(item_param1),
		FIELD(item_id2),
		FIELD(item_is_bind2),
		FIELD(item_num2),
		FIELD(item_invalid_time2),
		FIELD(item_param2),
		FIELD(item_id3),
		FIELD(item_is_bind3),
		FIELD(item_num3),
		FIELD(item_invalid_time3),
		FIELD(item_param3),
		FIELD(virtual_item_data)
		));

};


class mount
{
public:
	int8 idmount;
	int4 role_id;
	int4 mount_index;
	int8 FOR_INDEX;
	int4 mount_id;
	const char* mount_name;
	int4 strength_level;
	int4 strength_lucky_val;
	int4 grade;
	int4 grade_bless_val;
	int4 used_imageid;
	int4 max_hp;
	int4 gongji;
	int4 fangyu;
	int4 shanbi;
	int4 mingzhong;
	int4 baoji;
	int4 jianren;
	int4 movespeed;
	int4 attr_flag;
	int4 zz_maxhp;
	int4 zz_gongji;
	int4 zz_fangyu;
	int4 zz_shanbi;
	int4 zz_mingzhong;
	int4 zz_baoji;
	int4 zz_jianren;
	int4 zz_up_val;
	int4 zizhi;
	int4 cur_liedan_index;
	int4 today_liedan_times;
	const char* liedanlist;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idmount; }


	TYPE_DESCRIPTOR((
		KEY(idmount, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(mount_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(mount_id),
		FIELD(mount_name),
		FIELD(strength_level),
		FIELD(strength_lucky_val),
		FIELD(grade),
		FIELD(grade_bless_val),
		FIELD(used_imageid),
		FIELD(max_hp),
		FIELD(gongji),
		FIELD(fangyu),
		FIELD(shanbi),
		FIELD(mingzhong),
		FIELD(baoji),
		FIELD(jianren),
		FIELD(movespeed),
		FIELD(attr_flag),
		FIELD(zz_maxhp),
		FIELD(zz_gongji),
		FIELD(zz_fangyu),
		FIELD(zz_shanbi),
		FIELD(zz_mingzhong),
		FIELD(zz_baoji),
		FIELD(zz_jianren),
		FIELD(zz_up_val),
		FIELD(zizhi),
		FIELD(cur_liedan_index),
		FIELD(today_liedan_times),
		FIELD(liedanlist)
		));

};


class offlineregister
{
public:
	int8 idofflineregister;
	int4 role_id;
	const char* role_name;
	int1 role_sex;
	int4 admire_num;
	int4 contempt_num;
	int4 last_divorce_time;
	int1 clear_intimacy;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idofflineregister; }


	TYPE_DESCRIPTOR((
		KEY(idofflineregister, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(role_name),
		FIELD(role_sex),
		FIELD(admire_num),
		FIELD(contempt_num),
		FIELD(last_divorce_time),
		FIELD(clear_intimacy)
		));

};


class personrank
{
public:
	int8 idpersonrank;
	int4 rank_index;
	int4 uid;
	const char* user_name;
	const char* guild_name;
	const char* flexible_name;
	int4 role_vip;
	int4 role_sex;
	int4 role_prof;
	int4 role_camp;
	int4 role_vip_level;
	int8 role_exp;
	int4 role_level;
	int4 rank_type;
	int8 rank_value;
	int4 record_index;
	int4 flexible_int;
	int8 flexible_ll;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idpersonrank; }


	TYPE_DESCRIPTOR((
		KEY(idpersonrank, INDEXED),
		KEY(rank_index, INDEXED),
		FIELD(uid),
		FIELD(user_name),
		FIELD(guild_name),
		FIELD(flexible_name),
		FIELD(role_vip),
		FIELD(role_sex),
		FIELD(role_prof),
		FIELD(role_camp),
		FIELD(role_vip_level),
		FIELD(role_exp),
		FIELD(role_level),
		FIELD(rank_type),
		FIELD(rank_value),
		FIELD(record_index),
		FIELD(flexible_int),
		FIELD(flexible_ll)
		));

};


class pet
{
public:
	int8 idpet;
	int4 role_id;
	int4 pet_index;
	int8 FOR_INDEX;
	int4 pet_id;
	const char* pet_name;
	int4 attr_id;
	int4 image_pet_id;
	int4 zizhi;
	int4 jingli;
	int4 level;
	int8 exp;
	int4 grow_level;
	int4 grow_exp;
	int4 hp;
	int4 convert_bless_val;
	int4 wuxing_level;
	int4 wuxing_exp;
	int4 liliang;
	int4 jingzhun;
	int4 tizhi;
	int4 minjie;
	int4 maxhp;
	int4 maxmp;
	int4 gongji;
	int4 fangyu;
	int4 shanbi;
	int4 mingzhong;
	int4 baoji;
	int4 jianren;
	const char* roll_info;
	const char* passive_skill;
	const char* active_skill;
	int4 lingxue_ver;
	const char* lingxue;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idpet; }


	TYPE_DESCRIPTOR((
		KEY(idpet, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(pet_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(pet_id),
		FIELD(pet_name),
		FIELD(attr_id),
		FIELD(image_pet_id),
		FIELD(zizhi),
		FIELD(jingli),
		FIELD(level),
		FIELD(exp),
		FIELD(grow_level),
		FIELD(grow_exp),
		FIELD(hp),
		FIELD(convert_bless_val),
		FIELD(wuxing_level),
		FIELD(wuxing_exp),
		FIELD(liliang),
		FIELD(jingzhun),
		FIELD(tizhi),
		FIELD(minjie),
		FIELD(maxhp),
		FIELD(maxmp),
		FIELD(gongji),
		FIELD(fangyu),
		FIELD(shanbi),
		FIELD(mingzhong),
		FIELD(baoji),
		FIELD(jianren),
		FIELD(roll_info),
		FIELD(passive_skill),
		FIELD(active_skill),
		FIELD(lingxue_ver),
		FIELD(lingxue)
		));

};


class publicnotice
{
public:
	int4 idpublicnotice;
	const char* creator;
	int8 createtime;
	int8 begin_send_time;
	int8 send_interval;
	int8 end_send_time;
	int8 next_send_time;
	const char* content;
	int4 type;
	int4 color;
	int4 is_forbid;
	int4 is_urgent;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idpublicnotice; }


	TYPE_DESCRIPTOR((
		KEY(idpublicnotice, INDEXED),
		FIELD(creator),
		FIELD(createtime),
		FIELD(begin_send_time),
		FIELD(send_interval),
		KEY(end_send_time, INDEXED),
		KEY(next_send_time, INDEXED),
		FIELD(content),
		FIELD(type),
		FIELD(color),
		FIELD(is_forbid),
		FIELD(is_urgent)
		));

};


class publicsale
{
public:
	int8 idpublicsale;
	int4 seller_uid;
	const char* seller_name;
	int4 sale_index;
	int8 FOR_INDEX;
	int4 item_id;
	int1 item_is_bind;
	int4 item_sale_type;
	int4 item_num;
	int4 color;
	int4 level;
	int4 prof;
	int4 coin_price;
	int4 gold_price;
	int4 sale_money;
	int8 sale_time;
	int8 due_time;
	int8 item_invalid_time;
	const char* item_param;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idpublicsale; }


	TYPE_DESCRIPTOR((
		KEY(idpublicsale, INDEXED),
		KEY(seller_uid, INDEXED),
		FIELD(seller_name),
		FIELD(sale_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(item_id),
		FIELD(item_is_bind),
		FIELD(item_sale_type),
		FIELD(item_num),
		FIELD(color),
		FIELD(level),
		FIELD(prof),
		FIELD(coin_price),
		FIELD(gold_price),
		FIELD(sale_money),
		FIELD(sale_time),
		FIELD(due_time),
		FIELD(item_invalid_time),
		FIELD(item_param)
		));

};


class role
{
public:
	int8 role_inc_id;
	int4 role_id;
	const char* role_name;
	int1 avatar;
	int1 sex;
	int4 scene_id;
	int4 last_scene_id;
	int4 level;
	int4 professional;
	int8 create_time;
	int4 online_time;
	int1 is_online;
	int8 last_save_time;
	int1 country;
	int1 is_chongzhi;
	int1 is_micro_pc;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return role_inc_id; }


	TYPE_DESCRIPTOR((
		KEY(role_inc_id, INDEXED),
		KEY(role_id, INDEXED),
		KEY(role_name, INDEXED),
		FIELD(avatar),
		FIELD(sex),
		FIELD(scene_id),
		FIELD(last_scene_id),
		FIELD(level),
		FIELD(professional),
		FIELD(create_time),
		FIELD(online_time),
		FIELD(is_online),
		FIELD(last_save_time),
		FIELD(country),
		FIELD(is_chongzhi),
		FIELD(is_micro_pc)
		));

};


class role_attr_detail
{
public:
	int4 role_attr_detail_id;
	int4 role_id;
	const char* attr_data;
	const char* role_name;
	int4 level;
	int1 sex;
	int1 prof;
	int1 camp;
	int8 gold;
	int8 gold_bind;
	int8 coin;
	int8 coin_bind;
	int4 guild_id;
	const char* guild_name;
	int1 avatar;
	int1 vip_type;
	int4 evil;
	int4 hp;
	int4 max_hp;
	int4 mp;
	int4 max_mp;
	int4 gongji;
	int4 fangyu;
	int4 mingzhong;
	int4 shanbi;
	int4 baoji;
	int4 jianren;
	int4 capability;
	int4 max_capability;
	int4 lover_uid;
	const char* lover_name;
	int1 authority_type;
	int1 calling_petindex;
	int8 forbid_talk_time;
	const char* sublock_pw;
	int4 rolechest_data_len;
	const char* mentality_data;
	const char* vip_data;
	const char* active_degree_data;
	const char* roleshop_data;
	const char* welfare_data;
	const char* rolehangup_data;
	const char* rolecustom_data;
	const char* itemcolddown_data;
	const char* roleguildshop_data;
	const char* evaluate_data;
	const char* monitor_data;
	const char* mounttime_data;
	const char* mysteryshop_data;
	const char* title_data;
	const char* husongtask_data;
	const char* xianbangtask_data;
	const char* roleactivity_data;
	const char* fbxianhunta_data;
	const char* fbtowerdefend_data;
	const char* guild_longhui_data;
	int8 last_single_chat_monitor_time;
	const char* last_single_chat_monitor_msg;
	int8 last_world_chat_monitor_time;
	const char* last_world_chat_monitor_msg;
	int8 last_mail_monitor_time;
	const char* last_mail_monitor_subject;
	int4 today_online_time;
	int4 lastday_online_time;
	int4 xianjie_level;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return role_attr_detail_id; }


	TYPE_DESCRIPTOR((
		KEY(role_attr_detail_id, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(attr_data),
		FIELD(role_name),
		FIELD(level),
		FIELD(sex),
		FIELD(prof),
		FIELD(camp),
		FIELD(gold),
		FIELD(gold_bind),
		FIELD(coin),
		FIELD(coin_bind),
		FIELD(guild_id),
		FIELD(guild_name),
		FIELD(avatar),
		FIELD(vip_type),
		FIELD(evil),
		FIELD(hp),
		FIELD(max_hp),
		FIELD(mp),
		FIELD(max_mp),
		FIELD(gongji),
		FIELD(fangyu),
		FIELD(mingzhong),
		FIELD(shanbi),
		FIELD(baoji),
		FIELD(jianren),
		FIELD(capability),
		FIELD(max_capability),
		FIELD(lover_uid),
		FIELD(lover_name),
		FIELD(authority_type),
		FIELD(calling_petindex),
		FIELD(forbid_talk_time),
		FIELD(sublock_pw),
		FIELD(rolechest_data_len),
		FIELD(mentality_data),
		FIELD(vip_data),
		FIELD(active_degree_data),
		FIELD(roleshop_data),
		FIELD(welfare_data),
		FIELD(rolehangup_data),
		FIELD(rolecustom_data),
		FIELD(itemcolddown_data),
		FIELD(roleguildshop_data),
		FIELD(evaluate_data),
		FIELD(monitor_data),
		FIELD(mounttime_data),
		FIELD(mysteryshop_data),
		FIELD(title_data),
		FIELD(husongtask_data),
		FIELD(xianbangtask_data),
		FIELD(roleactivity_data),
		FIELD(fbxianhunta_data),
		FIELD(fbtowerdefend_data),
		FIELD(guild_longhui_data),
		FIELD(last_single_chat_monitor_time),
		FIELD(last_single_chat_monitor_msg),
		FIELD(last_world_chat_monitor_time),
		FIELD(last_world_chat_monitor_msg),
		FIELD(last_mail_monitor_time),
		FIELD(last_mail_monitor_subject),
		FIELD(today_online_time),
		FIELD(lastday_online_time),
		FIELD(xianjie_level)
		));

};


class role_attr_detail2
{
public:
	int4 role_attr_detail2_id;
	int4 role_id;
	const char* friendsetting_data;
	const char* rolechest_data;
	const char* effect_data;
	int4 card_ver;
	const char* card_data;
	const char* equipfb_data;
	const char* yuanlifb_common_data;
	const char* yuanlifb_jingying_data;
	const char* yuanlifb_autohook_data;
	const char* vip_chest_data;
	const char* equip_suit_data;
	const char* pet_image_data;
	const char* guild_task_data;
	const char* xianjie_data;
	const char* shenbing_data;
	const char* gengu_data;
	const char* autofb_data;
	const char* newequipfb_data;
	const char* xianjian_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return role_attr_detail2_id; }


	TYPE_DESCRIPTOR((
		KEY(role_attr_detail2_id, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(friendsetting_data),
		FIELD(rolechest_data),
		FIELD(effect_data),
		FIELD(card_ver),
		FIELD(card_data),
		FIELD(equipfb_data),
		FIELD(yuanlifb_common_data),
		FIELD(yuanlifb_jingying_data),
		FIELD(yuanlifb_autohook_data),
		FIELD(vip_chest_data),
		FIELD(equip_suit_data),
		FIELD(pet_image_data),
		FIELD(guild_task_data),
		FIELD(xianjie_data),
		FIELD(shenbing_data),
		FIELD(gengu_data),
		FIELD(autofb_data),
		FIELD(newequipfb_data),
		FIELD(xianjian_data)
		));

};


class role_id_map
{
public:
	int8 idrole_id_map;
	int4 is_use;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idrole_id_map; }


	TYPE_DESCRIPTOR((
		KEY(idrole_id_map, INDEXED),
		FIELD(is_use)
		));

};


class role_name_map
{
public:
	int8 idrole_name_map;
	int4 db_index;
	int4 role_id;
	const char* role_name;
	const char* plat_user_name;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idrole_name_map; }


	TYPE_DESCRIPTOR((
		KEY(idrole_name_map, INDEXED),
		FIELD(db_index),
		KEY(role_id, INDEXED),
		KEY(role_name, INDEXED),
		FIELD(plat_user_name)
		));

};


class roleskill
{
public:
	int8 idroleskill;
	int4 role_id;
	int4 skill_index;
	int8 FOR_INDEX;
	int4 skill_level;
	int4 skill_id;
	int8 last_perform_time;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idroleskill; }


	TYPE_DESCRIPTOR((
		KEY(idroleskill, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(skill_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(skill_level),
		FIELD(skill_id),
		FIELD(last_perform_time)
		));

};


class shizhuang
{
public:
	int4 idzhizhuang;
	int4 role_id;
	int4 part;
	int8 FOR_INDEX;
	int4 is_active;
	int4 strength_level;
	int4 lucky_val;
	int4 select_seq;
	int4 part_flag;
	int4 is_active_part;
	int8 active_sz_flag;
	int8 history_active_sz_flag;
	const char* time_sz_list;
	const char* fulu_list;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idzhizhuang; }


	TYPE_DESCRIPTOR((
		KEY(idzhizhuang, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(part),
		KEY(FOR_INDEX, INDEXED),
		FIELD(is_active),
		FIELD(strength_level),
		FIELD(lucky_val),
		FIELD(select_seq),
		FIELD(part_flag),
		FIELD(is_active_part),
		FIELD(active_sz_flag),
		FIELD(history_active_sz_flag),
		FIELD(time_sz_list),
		FIELD(fulu_list)
		));

};


class systemmail
{
public:
	int8 systemmail_id;
	int4 uid;
	int8 recv_time;
	int4 kind;
	int4 is_read;
	int4 is_lock;
	int4 coin;
	int4 coin_bind;
	int4 gold;
	int4 gold_bind;
	const char* subject;
	const char* content;
	int4 item_id1;
	int1 item_is_bind1;
	int4 item_num1;
	int8 item_invalid_time1;
	const char* item_param1;
	int4 item_id2;
	int1 item_is_bind2;
	int4 item_num2;
	int8 item_invalid_time2;
	const char* item_param2;
	int4 item_id3;
	int1 item_is_bind3;
	int4 item_num3;
	int8 item_invalid_time3;
	const char* item_param3;
	const char* virtual_item_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return systemmail_id; }


	TYPE_DESCRIPTOR((
		KEY(systemmail_id, INDEXED),
		KEY(uid, INDEXED),
		FIELD(recv_time),
		FIELD(kind),
		FIELD(is_read),
		FIELD(is_lock),
		FIELD(coin),
		FIELD(coin_bind),
		FIELD(gold),
		FIELD(gold_bind),
		FIELD(subject),
		FIELD(content),
		FIELD(item_id1),
		FIELD(item_is_bind1),
		FIELD(item_num1),
		FIELD(item_invalid_time1),
		FIELD(item_param1),
		FIELD(item_id2),
		FIELD(item_is_bind2),
		FIELD(item_num2),
		FIELD(item_invalid_time2),
		FIELD(item_param2),
		FIELD(item_id3),
		FIELD(item_is_bind3),
		FIELD(item_num3),
		FIELD(item_invalid_time3),
		FIELD(item_param3),
		FIELD(virtual_item_data)
		));

};


class systemmail_event
{
public:
	int8 idevent;
	int4 condition_type;
	int8 condition_param;
	int8 recv_time;
	int4 coin;
	int4 coin_bind;
	int4 gold;
	int4 gold_bind;
	const char* subject;
	const char* content;
	int4 item_id1;
	int1 item_is_bind1;
	int4 item_num1;
	int8 item_invalid_time1;
	const char* item_param1;
	int4 item_id2;
	int1 item_is_bind2;
	int4 item_num2;
	int8 item_invalid_time2;
	const char* item_param2;
	int4 item_id3;
	int1 item_is_bind3;
	int4 item_num3;
	int8 item_invalid_time3;
	const char* item_param3;
	const char* virtual_item_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idevent; }


	TYPE_DESCRIPTOR((
		KEY(idevent, INDEXED),
		FIELD(condition_type),
		FIELD(condition_param),
		FIELD(recv_time),
		FIELD(coin),
		FIELD(coin_bind),
		FIELD(gold),
		FIELD(gold_bind),
		FIELD(subject),
		FIELD(content),
		FIELD(item_id1),
		FIELD(item_is_bind1),
		FIELD(item_num1),
		FIELD(item_invalid_time1),
		FIELD(item_param1),
		FIELD(item_id2),
		FIELD(item_is_bind2),
		FIELD(item_num2),
		FIELD(item_invalid_time2),
		FIELD(item_param2),
		FIELD(item_id3),
		FIELD(item_is_bind3),
		FIELD(item_num3),
		FIELD(item_invalid_time3),
		FIELD(item_param3),
		FIELD(virtual_item_data)
		));

};


class taskphase
{
public:
	int8 idtaskphase;
	int4 role_id;
	int4 taskphase_index;
	int8 FOR_INDEX;
	int4 task_id;
	const char* taskphase_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idtaskphase; }


	TYPE_DESCRIPTOR((
		KEY(idtaskphase, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(taskphase_index),
		KEY(FOR_INDEX, INDEXED),
		FIELD(task_id),
		FIELD(taskphase_data)
		));

};


class taskrecorder
{
public:
	int8 idtaskrecorder;
	int4 role_id;
	int4 task_id;
	int8 FOR_INDEX;
	int4 total_num;
	int8 day_time;
	int4 day_num;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idtaskrecorder; }


	TYPE_DESCRIPTOR((
		KEY(idtaskrecorder, INDEXED),
		KEY(role_id, INDEXED),
		FIELD(task_id),
		KEY(FOR_INDEX, INDEXED),
		FIELD(total_num),
		FIELD(day_time),
		FIELD(day_num)
		));

};


class teamrank
{
public:
	int8 idteamrank;
	int4 rank_index;
	int4 uid1;
	int4 uid2;
	int4 uid3;
	const char* user_name1;
	const char* user_name2;
	const char* user_name3;
	int1 camp1;
	int1 camp2;
	int1 camp3;
	int4 rank_type;
	int8 rank_value;
	int4 flexible_int;
	int8 flexible_ll;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idteamrank; }


	TYPE_DESCRIPTOR((
		KEY(idteamrank, INDEXED),
		KEY(rank_index, INDEXED),
		FIELD(uid1),
		FIELD(uid2),
		FIELD(uid3),
		FIELD(user_name1),
		FIELD(user_name2),
		FIELD(user_name3),
		FIELD(camp1),
		FIELD(camp2),
		FIELD(camp3),
		FIELD(rank_type),
		FIELD(rank_value),
		FIELD(flexible_int),
		FIELD(flexible_ll)
		));

};


class worldstatus
{
public:
	int8 idworldstatus;
	int8 FOR_INDEX;
	int8 start_time;
	int4 world_time;
	int8 last_update_dayid;
	int4 xianmengzhan_mengzhu_id;
	const char* cur_shop_limit_item_list;
	int4 cur_shop_limit_item_reset_mark;
	const char* mingrentang_data;
	const char* toprank_data;
	int4 worldevent_ver;
	const char* worldevent_data;
	const char* yuanlifb_lord_data;
	const char* gongchengzhan_data;
	const char* openserver_chongci_data;
	const char* total_role_prof_count_list;
	int4 total_give_flower_num;
	int4 total_chest_shop_buy_count;
	const char* combine_server_activity_data;
	const char* marry_reserve_data;
	const char* rand_activity_data;
	int4 activity_open_flag;
	const char* special_roll_data;


	void Update(const DataAdapter& v);
	void Save(DataAdapter *v) const;
	long long GetId()const { return idworldstatus; }


	TYPE_DESCRIPTOR((
		KEY(idworldstatus, INDEXED),
		FIELD(FOR_INDEX),
		FIELD(start_time),
		FIELD(world_time),
		FIELD(last_update_dayid),
		FIELD(xianmengzhan_mengzhu_id),
		FIELD(cur_shop_limit_item_list),
		FIELD(cur_shop_limit_item_reset_mark),
		FIELD(mingrentang_data),
		FIELD(toprank_data),
		FIELD(worldevent_ver),
		FIELD(worldevent_data),
		FIELD(yuanlifb_lord_data),
		FIELD(gongchengzhan_data),
		FIELD(openserver_chongci_data),
		FIELD(total_role_prof_count_list),
		FIELD(total_give_flower_num),
		FIELD(total_chest_shop_buy_count),
		FIELD(combine_server_activity_data),
		FIELD(marry_reserve_data),
		FIELD(rand_activity_data),
		FIELD(activity_open_flag),
		FIELD(special_roll_data)
		));

};

}
#endif

