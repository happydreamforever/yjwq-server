#include "roleotherinitparam.hpp"
#include <string>

#define UNSERIALIZE_DATA_EX(PARAM, LENGTH, LENGTH_PARAM) \
{ \
	TLVUnserializer tlv_data; \
	if (!instream.Pop(&tlv_data)) return false; \
	if (tlv_data.Size() <= LENGTH) \
	{ \
		memcpy(PARAM, tlv_data.Ptr(), tlv_data.Size()); \
		LENGTH_PARAM = tlv_data.Size(); \
	} \
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

bool RoleOtherInitParam::Serialize(TLVSerializer &outstream) const
{
	{
		const char *p_last_singlechat_monitor_msg = last_singlechat_monitor_msg;
		const char *p_last_worldchat_monitor_msg = last_worldchat_monitor_msg;
		const char *p_last_mail_monitor_subject = last_mail_monitor_subject;

		bool ret = outstream.Push(last_singlechat_monitor_time) &&
			outstream.Push(p_last_singlechat_monitor_msg) &&
			outstream.Push(last_worldchat_monitor_time) &&
			outstream.Push(p_last_worldchat_monitor_msg) &&
			outstream.Push(last_mail_monitor_time) &&
			outstream.Push(p_last_mail_monitor_subject);
		if (!ret)
		{
			return false;
		}
	}

	SERIALIZE_DATA(chest_buff, chest_buff_len);
	SERIALIZE_DATA(effect_buff, effect_buff_len);
	SERIALIZE_DATA(taskrecord_buff, taskrecord_buff_len);

	SERIALIZE_DATA(&mentality_param, sizeof(mentality_param));
	SERIALIZE_DATA(&vip_param, sizeof(vip_param));
	SERIALIZE_DATA(&roleshop_param, sizeof(roleshop_param));
	SERIALIZE_DATA(&active_degree_param, sizeof(active_degree_param));
	SERIALIZE_DATA(&welfare_param, sizeof(welfare_param));
	SERIALIZE_DATA(&rolehangup_param, sizeof(rolehangup_param));
	SERIALIZE_DATA(&itemcolddown_param, sizeof(itemcolddown_param));
	SERIALIZE_DATA(&evaluate_param, sizeof(evaluate_param));
	SERIALIZE_DATA(&monitor_param, sizeof(monitor_param));
	SERIALIZE_DATA(&title_param, sizeof(title_param));
	SERIALIZE_DATA(&husong_param, sizeof(husong_param));
	SERIALIZE_DATA(&roleactivity_param, sizeof(roleactivity_param));
	SERIALIZE_DATA(&towerdefend_param, sizeof(towerdefend_param));
	SERIALIZE_DATA(&common_data_param, sizeof(common_data_param));
	SERIALIZE_DATA(&wing_param, sizeof(wing_param));
	SERIALIZE_DATA(&role_cross_param, sizeof(role_cross_param));

	SERIALIZE_DATA(&equipfb_param, sizeof(equipfb_param));
	SERIALIZE_DATA(&guild_task_param, sizeof(guild_task_param));
	SERIALIZE_DATA(&newequipfb_param, sizeof(newequipfb_param));
	SERIALIZE_DATA(&mount_param, sizeof(mount_param));
	SERIALIZE_DATA(&stone_param, sizeof(stone_param));
	SERIALIZE_DATA(&guild_xianshu_param, sizeof(guild_xianshu_param));
	SERIALIZE_DATA(&task_param, sizeof(task_param));
	SERIALIZE_DATA(&role_supply_param, sizeof(role_supply_param));
	SERIALIZE_DATA(&maze_param, sizeof(maze_param));
	SERIALIZE_DATA(&xiannv_param, sizeof(xiannv_param));
	SERIALIZE_DATA(&storyfb_param, sizeof(storyfb_param));
	SERIALIZE_DATA(&challengefb_param, sizeof(challengefb_param));
	SERIALIZE_DATA(&convert_record_param, sizeof(convert_record_param));
	SERIALIZE_DATA(&fight_mount_param, sizeof(fight_mount_param));
	SERIALIZE_DATA(&mojiefb_param, sizeof(mojiefb_param));
	SERIALIZE_DATA(&equipsuit_param, sizeof(equipsuit_param));
	SERIALIZE_DATA(&shenzhuang_param, sizeof(shenzhuang_param));
	SERIALIZE_DATA(&csa_equip_param, sizeof(csa_equip_param));

	SERIALIZE_DATA(&discount_buy_param, sizeof(discount_buy_param));
	SERIALIZE_DATA(&other_module_param, sizeof(other_module_param));
	SERIALIZE_DATA(&qingyuan_param, sizeof(qingyuan_param));
	SERIALIZE_DATA(&role_goal_param, sizeof(role_goal_param));
	SERIALIZE_DATA(&shizhuang_param, sizeof(shizhuang_param));
	SERIALIZE_DATA(&history_camp_param, sizeof(history_camp_param));
	SERIALIZE_DATA(&skill_other_param, sizeof(skill_other_param));
	SERIALIZE_DATA(&role_guild_param, sizeof(role_guild_param));
	SERIALIZE_DATA(&shengwang_param, sizeof(shengwang_param));
	SERIALIZE_DATA(&chengjiu_param, sizeof(chengjiu_param));
	SERIALIZE_DATA(&dailyfb_param, sizeof(dailyfb_param));
	SERIALIZE_DATA(&lifeskill_param, sizeof(lifeskill_param));
	SERIALIZE_DATA(&baby_param, sizeof(baby_param));
	SERIALIZE_DATA(&shenge_system_param, sizeof(shenge_system_param));
	SERIALIZE_DATA(&zero_gift_param, sizeof(zero_gift_param));
	SERIALIZE_DATA(&mysterious_shop_in_mall_param, sizeof(mysterious_shop_in_mall_param));
	SERIALIZE_DATA(&friend_exp_bottle_param, sizeof(friend_exp_bottle_param));
	SERIALIZE_DATA(&shenshou_param, sizeof(shenshou_param));
	SERIALIZE_DATA(&img_fuling_param, sizeof(img_fuling_param));

	SERIALIZE_DATA(&tuhaojin_param, sizeof(tuhaojin_param));
	SERIALIZE_DATA(&bigchatface_param, sizeof(bigchatface_param));
	SERIALIZE_DATA(&pet_param, sizeof(pet_param));
	SERIALIZE_DATA(&phase_fb_param, sizeof(phase_fb_param));
	SERIALIZE_DATA(&vipfb_param, sizeof(vipfb_param));
	SERIALIZE_DATA(&huashen_param, sizeof(huashen_param));
	SERIALIZE_DATA(&magic_card_param, sizeof(magic_card_param));
	SERIALIZE_DATA(&mitama_param, sizeof(mitama_param));
	SERIALIZE_DATA(&equipment_param, sizeof(equipment_param));
	SERIALIZE_DATA(&chinese_zodiac_param, sizeof(chinese_zodiac_param));
	SERIALIZE_DATA(&friend_gift_param, sizeof(friend_gift_param));
	SERIALIZE_DATA(&unuse_follow_boss_param, sizeof(unuse_follow_boss_param));
	SERIALIZE_DATA(&gold_vip_param, sizeof(gold_vip_param));
	SERIALIZE_DATA(&rune_system_param, sizeof(rune_system_param));
	SERIALIZE_DATA(&magical_precious_param, sizeof(magical_precious_param));

	SERIALIZE_DATA(&multi_mount_param, sizeof(multi_mount_param));
	SERIALIZE_DATA(&personalize_window_param, sizeof(personalize_window_param));
	SERIALIZE_DATA(&xunzhang_param, sizeof(xunzhang_param));
	SERIALIZE_DATA(&zhibao_param, sizeof(zhibao_param));
	SERIALIZE_DATA(&halo_param, sizeof(halo_param));
	SERIALIZE_DATA(&shengong_param, sizeof(shengong_param));
	SERIALIZE_DATA(&shenyi_param, sizeof(shenyi_param));
	SERIALIZE_DATA(&jingling_param, sizeof(jingling_param));
	SERIALIZE_DATA(&xiannv_shouhu_param, sizeof(xiannv_shouhu_param));
	SERIALIZE_DATA(&jingling_fazhen_param, sizeof(jingling_fazhen_param));
	SERIALIZE_DATA(&jingling_guanghuan_param, sizeof(jingling_guanghuan_param));
	SERIALIZE_DATA(&shenzhou_weapon_param, sizeof(shenzhou_weapon_param));
	SERIALIZE_DATA(&lieming_param, sizeof(lieming_param));
	SERIALIZE_DATA(&lieming_bag_param, sizeof(lieming_bag_param));
	SERIALIZE_DATA(&cardzu_param, sizeof(cardzu_param));
	SERIALIZE_DATA(&zhuansheng_equip_param, sizeof(zhuansheng_equip_param));
	SERIALIZE_DATA(&mojie_param, sizeof(mojie_param));
	SERIALIZE_DATA(&shenbing_param, sizeof(shenbing_param));
	SERIALIZE_DATA(&tuitu_fb_param, sizeof(tuitu_fb_param));
	SERIALIZE_DATA(&footprint_param, sizeof(footprint_param));
	SERIALIZE_DATA(&cloak_param, sizeof(cloak_param));
	SERIALIZE_DATA(&precious_boss_param, sizeof(precious_boss_param));
	SERIALIZE_DATA(&couple_mount_param, sizeof(couple_mount_param));
	SERIALIZE_DATA(&shengxing_zhuli_param, sizeof(shengxing_zhuli_param));
	SERIALIZE_DATA(&card_param, sizeof(card_param));
	SERIALIZE_DATA(&huguozhili_param, sizeof(huguozhili_param));
	SERIALIZE_DATA(&role_cross_rand_activity_param, sizeof(role_cross_rand_activity_param));
	SERIALIZE_DATA(&follow_boss_param, sizeof(follow_boss_param));
	SERIALIZE_DATA(&shenqi_param, sizeof(shenqi_param));
	SERIALIZE_DATA(&shizhuang_extend_param, sizeof(shizhuang_extend_param));
	SERIALIZE_DATA(&greate_soldier_param, sizeof(greate_soldier_param));
	SERIALIZE_DATA(&talent_param, sizeof(talent_param));
	SERIALIZE_DATA(&boss_handbook_param, sizeof(boss_handbook_param));
	SERIALIZE_DATA(&suoyaota_fb_param, sizeof(suoyaota_fb_param));
	SERIALIZE_DATA(&yaoshi_param, sizeof(yaoshi_param));
	SERIALIZE_DATA(&toushi_param, sizeof(toushi_param));
	SERIALIZE_DATA(&qilinbi_param, sizeof(qilinbi_param));
	SERIALIZE_DATA(&mask_param, sizeof(mask_param));
	SERIALIZE_DATA(&xianbao_param, sizeof(xianbao_param));
	SERIALIZE_DATA(&lingzhu_param, sizeof(lingzhu_param));
	SERIALIZE_DATA(&tianshenhuti_param, sizeof(tianshenhuti_param));
	SERIALIZE_DATA(&cross_global_data_param, sizeof(cross_global_data_param));
	SERIALIZE_DATA(&lingchong_param, sizeof(lingchong_param));
	SERIALIZE_DATA(&linggong_param, sizeof(linggong_param));
	SERIALIZE_DATA(&lingqi_param, sizeof(lingqi_param));
	SERIALIZE_DATA(&upgrade_card_buy_param, sizeof(upgrade_card_buy_param));
	SERIALIZE_DATA(&dressing_room_param, sizeof(dressing_room_param));
	SERIALIZE_DATA(&add_attr_item_param, sizeof(add_attr_item_param));
	SERIALIZE_DATA(&recent_single_chat_vip_param, sizeof(recent_single_chat_vip_param));
	SERIALIZE_DATA(&xianzunka_param, sizeof(xianzunka_param));
	SERIALIZE_DATA(&red_equip_collect_param, sizeof(red_equip_collect_param));
	SERIALIZE_DATA(&imp_guard_param,sizeof(imp_guard_param));
	SERIALIZE_DATA(&special_stone_param, sizeof(special_stone_param));
	SERIALIZE_DATA(&orange_equip_collect_param, sizeof(orange_equip_collect_param));

	return true;
}

bool RoleOtherInitParam::Unserialize(TLVUnserializer &instream)
{
	{
		const char *p_last_singlechat_monitor_msg = NULL;
		const char *p_last_worldchat_monitor_msg = NULL;
		const char *p_last_mail_monitor_subject = NULL;

		bool ret = instream.Pop(&last_singlechat_monitor_time) &&
			instream.Pop(&p_last_singlechat_monitor_msg) &&
			instream.Pop(&last_worldchat_monitor_time) &&
			instream.Pop(&p_last_worldchat_monitor_msg) &&
			instream.Pop(&last_mail_monitor_time) &&
			instream.Pop(&p_last_mail_monitor_subject);
		if (!ret)
		{
			return false;
		}

		STRNCPY(last_singlechat_monitor_msg, p_last_singlechat_monitor_msg, sizeof(last_singlechat_monitor_msg));
		STRNCPY(last_worldchat_monitor_msg, p_last_worldchat_monitor_msg, sizeof(last_worldchat_monitor_msg));
		STRNCPY(last_mail_monitor_subject, p_last_mail_monitor_subject, sizeof(last_mail_monitor_subject));
	}

	UNSERIALIZE_DATA_EX(chest_buff, sizeof(chest_buff), chest_buff_len);
	UNSERIALIZE_DATA_EX(effect_buff, sizeof(effect_buff), effect_buff_len);
	UNSERIALIZE_DATA_EX(taskrecord_buff, sizeof(taskrecord_buff), taskrecord_buff_len);

	UNSERIALIZE_DATA(&mentality_param, sizeof(mentality_param));
	UNSERIALIZE_DATA(&vip_param, sizeof(vip_param));
	UNSERIALIZE_DATA(&roleshop_param, sizeof(roleshop_param));
	UNSERIALIZE_DATA(&active_degree_param, sizeof(active_degree_param));
	UNSERIALIZE_DATA(&welfare_param, sizeof(welfare_param));
	UNSERIALIZE_DATA(&rolehangup_param, sizeof(rolehangup_param));
	UNSERIALIZE_DATA(&itemcolddown_param, sizeof(itemcolddown_param));
	UNSERIALIZE_DATA(&evaluate_param, sizeof(evaluate_param));
	UNSERIALIZE_DATA(&monitor_param, sizeof(monitor_param));
	UNSERIALIZE_DATA(&title_param, sizeof(title_param));
	UNSERIALIZE_DATA(&husong_param, sizeof(husong_param));
	UNSERIALIZE_DATA(&roleactivity_param, sizeof(roleactivity_param));
	UNSERIALIZE_DATA(&towerdefend_param, sizeof(towerdefend_param));
	UNSERIALIZE_DATA(&common_data_param, sizeof(common_data_param));
	UNSERIALIZE_DATA(&wing_param, sizeof(wing_param));
	UNSERIALIZE_DATA(&role_cross_param, sizeof(role_cross_param));

	UNSERIALIZE_DATA(&equipfb_param, sizeof(equipfb_param));
	UNSERIALIZE_DATA(&guild_task_param, sizeof(guild_task_param));
	UNSERIALIZE_DATA(&newequipfb_param, sizeof(newequipfb_param));
	UNSERIALIZE_DATA(&mount_param, sizeof(mount_param));
	UNSERIALIZE_DATA(&stone_param, sizeof(stone_param));
	UNSERIALIZE_DATA(&guild_xianshu_param, sizeof(guild_xianshu_param));
	UNSERIALIZE_DATA(&task_param, sizeof(task_param));
	UNSERIALIZE_DATA(&role_supply_param, sizeof(role_supply_param));
	UNSERIALIZE_DATA(&maze_param, sizeof(maze_param));
	UNSERIALIZE_DATA(&xiannv_param, sizeof(xiannv_param));
	UNSERIALIZE_DATA(&storyfb_param, sizeof(storyfb_param));
	UNSERIALIZE_DATA(&challengefb_param, sizeof(challengefb_param));
	UNSERIALIZE_DATA(&convert_record_param, sizeof(convert_record_param));
	UNSERIALIZE_DATA(&fight_mount_param, sizeof(fight_mount_param));
	UNSERIALIZE_DATA(&mojiefb_param, sizeof(mojiefb_param));
	UNSERIALIZE_DATA(&equipsuit_param, sizeof(equipsuit_param));
	UNSERIALIZE_DATA(&shenzhuang_param, sizeof(shenzhuang_param));
	UNSERIALIZE_DATA(&csa_equip_param, sizeof(csa_equip_param));

	UNSERIALIZE_DATA(&discount_buy_param, sizeof(discount_buy_param));
	UNSERIALIZE_DATA(&other_module_param, sizeof(other_module_param));
	UNSERIALIZE_DATA(&qingyuan_param, sizeof(qingyuan_param));
	UNSERIALIZE_DATA(&role_goal_param, sizeof(role_goal_param));
	UNSERIALIZE_DATA(&shizhuang_param, sizeof(shizhuang_param));
	UNSERIALIZE_DATA(&history_camp_param, sizeof(history_camp_param));
	UNSERIALIZE_DATA(&skill_other_param, sizeof(skill_other_param));
	UNSERIALIZE_DATA(&role_guild_param, sizeof(role_guild_param));
	UNSERIALIZE_DATA(&shengwang_param, sizeof(shengwang_param));
	UNSERIALIZE_DATA(&chengjiu_param, sizeof(chengjiu_param));
	UNSERIALIZE_DATA(&dailyfb_param, sizeof(dailyfb_param));
	UNSERIALIZE_DATA(&lifeskill_param, sizeof(lifeskill_param));
	UNSERIALIZE_DATA(&baby_param, sizeof(baby_param));
	UNSERIALIZE_DATA(&shenge_system_param, sizeof(shenge_system_param));
	UNSERIALIZE_DATA(&zero_gift_param, sizeof(zero_gift_param));
	UNSERIALIZE_DATA(&mysterious_shop_in_mall_param, sizeof(mysterious_shop_in_mall_param));
	UNSERIALIZE_DATA(&friend_exp_bottle_param, sizeof(friend_exp_bottle_param));
	UNSERIALIZE_DATA(&shenshou_param, sizeof(shenshou_param));
	UNSERIALIZE_DATA(&img_fuling_param, sizeof(img_fuling_param));

	UNSERIALIZE_DATA(&tuhaojin_param, sizeof(tuhaojin_param));
	UNSERIALIZE_DATA(&bigchatface_param, sizeof(bigchatface_param));
	UNSERIALIZE_DATA(&pet_param, sizeof(pet_param));
	UNSERIALIZE_DATA(&phase_fb_param, sizeof(phase_fb_param));
	UNSERIALIZE_DATA(&vipfb_param, sizeof(vipfb_param));
	UNSERIALIZE_DATA(&huashen_param, sizeof(huashen_param));
	UNSERIALIZE_DATA(&magic_card_param, sizeof(magic_card_param));
	UNSERIALIZE_DATA(&mitama_param, sizeof(mitama_param));
	UNSERIALIZE_DATA(&equipment_param, sizeof(equipment_param));
	UNSERIALIZE_DATA(&chinese_zodiac_param, sizeof(chinese_zodiac_param));
	UNSERIALIZE_DATA(&friend_gift_param, sizeof(friend_gift_param));
	UNSERIALIZE_DATA(&unuse_follow_boss_param, sizeof(unuse_follow_boss_param));
	UNSERIALIZE_DATA(&gold_vip_param, sizeof(gold_vip_param));
	UNSERIALIZE_DATA(&rune_system_param, sizeof(rune_system_param));
	UNSERIALIZE_DATA(&magical_precious_param, sizeof(magical_precious_param));

	UNSERIALIZE_DATA(&multi_mount_param, sizeof(multi_mount_param));
	UNSERIALIZE_DATA(&personalize_window_param, sizeof(personalize_window_param));
	UNSERIALIZE_DATA(&xunzhang_param, sizeof(xunzhang_param));
	UNSERIALIZE_DATA(&zhibao_param, sizeof(zhibao_param));
	UNSERIALIZE_DATA(&halo_param, sizeof(halo_param));
	UNSERIALIZE_DATA(&shengong_param, sizeof(shengong_param));
	UNSERIALIZE_DATA(&shenyi_param, sizeof(shenyi_param));
	UNSERIALIZE_DATA(&jingling_param, sizeof(jingling_param));
	UNSERIALIZE_DATA(&xiannv_shouhu_param, sizeof(xiannv_shouhu_param));
	UNSERIALIZE_DATA(&jingling_fazhen_param, sizeof(jingling_fazhen_param));
	UNSERIALIZE_DATA(&jingling_guanghuan_param, sizeof(jingling_guanghuan_param));
	UNSERIALIZE_DATA(&shenzhou_weapon_param, sizeof(shenzhou_weapon_param));
	UNSERIALIZE_DATA(&lieming_param, sizeof(lieming_param));
	UNSERIALIZE_DATA(&lieming_bag_param, sizeof(lieming_bag_param));
	UNSERIALIZE_DATA(&cardzu_param, sizeof(cardzu_param));
	UNSERIALIZE_DATA(&zhuansheng_equip_param, sizeof(zhuansheng_equip_param));
	UNSERIALIZE_DATA(&mojie_param, sizeof(mojie_param));
	UNSERIALIZE_DATA(&shenbing_param, sizeof(shenbing_param));
	UNSERIALIZE_DATA(&tuitu_fb_param, sizeof(tuitu_fb_param));
	UNSERIALIZE_DATA(&footprint_param, sizeof(footprint_param));
	UNSERIALIZE_DATA(&cloak_param, sizeof(cloak_param));
	UNSERIALIZE_DATA(&precious_boss_param, sizeof(precious_boss_param));
	UNSERIALIZE_DATA(&couple_mount_param, sizeof(couple_mount_param));
	UNSERIALIZE_DATA(&shengxing_zhuli_param, sizeof(shengxing_zhuli_param));
	UNSERIALIZE_DATA(&card_param, sizeof(card_param));
	UNSERIALIZE_DATA(&huguozhili_param, sizeof(huguozhili_param));
	UNSERIALIZE_DATA(&role_cross_rand_activity_param, sizeof(role_cross_rand_activity_param));
	UNSERIALIZE_DATA(&follow_boss_param, sizeof(follow_boss_param));
	UNSERIALIZE_DATA(&shenqi_param, sizeof(shenqi_param));
	UNSERIALIZE_DATA(&shizhuang_extend_param, sizeof(shizhuang_extend_param));
	UNSERIALIZE_DATA(&greate_soldier_param, sizeof(greate_soldier_param));
	UNSERIALIZE_DATA(&talent_param, sizeof(talent_param));
	UNSERIALIZE_DATA(&boss_handbook_param, sizeof(boss_handbook_param));
	UNSERIALIZE_DATA(&suoyaota_fb_param, sizeof(suoyaota_fb_param));
	UNSERIALIZE_DATA(&yaoshi_param, sizeof(yaoshi_param));
	UNSERIALIZE_DATA(&toushi_param, sizeof(toushi_param));
	UNSERIALIZE_DATA(&qilinbi_param, sizeof(qilinbi_param));
	UNSERIALIZE_DATA(&mask_param, sizeof(mask_param));
	UNSERIALIZE_DATA(&xianbao_param, sizeof(xianbao_param));
	UNSERIALIZE_DATA(&lingzhu_param, sizeof(lingzhu_param));
	UNSERIALIZE_DATA(&tianshenhuti_param, sizeof(tianshenhuti_param));
	UNSERIALIZE_DATA(&cross_global_data_param, sizeof(cross_global_data_param));
	UNSERIALIZE_DATA(&lingchong_param, sizeof(lingchong_param));
	UNSERIALIZE_DATA(&linggong_param, sizeof(linggong_param));
	UNSERIALIZE_DATA(&lingqi_param, sizeof(lingqi_param));
	UNSERIALIZE_DATA(&upgrade_card_buy_param, sizeof(upgrade_card_buy_param));
	UNSERIALIZE_DATA(&dressing_room_param, sizeof(dressing_room_param));
	UNSERIALIZE_DATA(&add_attr_item_param, sizeof(add_attr_item_param));
	UNSERIALIZE_DATA(&recent_single_chat_vip_param, sizeof(recent_single_chat_vip_param));
	UNSERIALIZE_DATA(&xianzunka_param, sizeof(xianzunka_param));
	UNSERIALIZE_DATA(&red_equip_collect_param, sizeof(red_equip_collect_param));
	UNSERIALIZE_DATA(&imp_guard_param,sizeof(imp_guard_param));
	UNSERIALIZE_DATA(&special_stone_param,sizeof(special_stone_param));
	UNSERIALIZE_DATA(&orange_equip_collect_param, sizeof(orange_equip_collect_param));

	return true;
}

