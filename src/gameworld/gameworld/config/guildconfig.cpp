#include "guildconfig.hpp"
#include "item/itempool.h"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include "item/itembase.h"
#include <stdlib.h>
#include "servercommon/maildef.hpp"

GuildConfig::GuildConfig() : m_guild_box_total_rate(0), m_guild_extend_member_cfg_count(0)
{
}

GuildConfig::~GuildConfig()
{

}

bool GuildConfig::Init(const std::string &configname, std::string *err)
{
	int iRet = 0;
	char errinfo[1024] = {0};

	TiXmlDocument document;
	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"Load Guild config [%s] Error.%s", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();
	if (NULL == RootElement)
	{
		sprintf(errinfo,"Load Guild config [%s] Error.cannot find root node.", configname.c_str());
		*err = errinfo;
		return false;
	}

	{
		TiXmlElement *otherElement = RootElement->FirstChildElement("other_config");
		if (NULL == otherElement)
		{
			*err = configname + ": no xml node [config->other_config]";
			return false;
		}

		iRet = this->InitOtherCfg(otherElement);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *otherElement = RootElement->FirstChildElement("juanxian_config");
		if (NULL == otherElement)
		{
			*err = configname + ": no xml node [config->juanxian_config]";
			return false;
		}

		iRet = this->InitJuanXianCfg(otherElement);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitJuanXianCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *hallElement = RootElement->FirstChildElement("level_config");
		if (NULL == hallElement)
		{
			*err = configname + ": no xml node [config->level_config]";
			return false;
		}

		iRet = this->InitLevelCfg(hallElement);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *otherElement = RootElement->FirstChildElement("exchange_config");
		if (NULL == otherElement)
		{
			*err = configname + ": no xml node [config->exchange_config]";
			return false;
		}

		iRet = this->InitExchangeCfg(otherElement);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitExchangeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *luckyElement = RootElement->FirstChildElement("member_lucky");
		if (NULL == luckyElement)
		{
			*err = configname + ": no xml node [config->member_lucky]";
			return false;
		}

		iRet = this->InitMemberLuckyCfg(luckyElement);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitMemberLuckyCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *storgeElement = RootElement->FirstChildElement("storge");
		if (NULL == storgeElement)
		{
			*err = configname + ": no xml node [config->storge]";
			return false;
		}

		iRet = this->InitStorgeCfg(storgeElement);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitStorgeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("skill_config");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->skill_config]";
			return false;
		}

		iRet = this->InitSkillCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitSkillCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("totem_config");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->totem_config]";
			return false;
		}

		iRet = this->InitTotemCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitTutemCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("box_config");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->box_config]";
			return false;
		}

		iRet = this->InitBoxCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitBoxCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("territory_welf_config");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->territory_welf_config]";
			return false;
		}

		iRet = this->InitTerrityoryWelfCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitTerrityoryWelfCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("extend_member_cfg");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->extend_member_cfg]";
			return false;
		}

		iRet = this->InitExtendMemberCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitExtendMemberCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("post_relive_times");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->post_relive_times]";
			return false;
		}

		iRet = this->InitPostReliveTimesCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitPostReliveTimesCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("boss_guild_redbag_cfg");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->boss_guild_redbag_cfg]";
			return false;
		}

		iRet = this->InitBossGuildRedbagCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitBossGuildRedbagCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("red_pocket");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->red_pocket]";
			return false;
		}

		iRet = this->InitGuildRedPaperCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo,"%s : InitGuildRedPaperCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}


	{
		// ÃÔ¹¬
		TiXmlElement *element = RootElement->FirstChildElement("maze");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->maze]";
			return false;
		}

		iRet = this->InitGuildMazeCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitGuildMazeCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ÃÔ¹¬ÅÅÐÐ½±Àø
		TiXmlElement *element = RootElement->FirstChildElement("maze_rank_reward");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->maze_rank_reward]";
			return false;
		}

		iRet = this->InitGuildMazeRankRewardCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitGuildMazeRankRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ¹«»á÷»×Ó
		TiXmlElement *element = RootElement->FirstChildElement("saizi");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->saizi]";
			return false;
		}

		iRet = this->InitGuildSaiziCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitGuildSaiziCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		TiXmlElement *element = RootElement->FirstChildElement("plat_menber_count_cfg");
		if (NULL == element)
		{
			*err = configname + ": no xml node [config->plat_menber_count_cfg]";
			return false;
		}

		iRet = this->InitGuilInitMemberCfg(element);
		if (0 != iRet)
		{
			sprintf(errinfo, "%s : InitGuilInitMemberCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

int GuildConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	if (!GetSubNodeValue(dataElement, "create_coin_bind", m_other_cfg.guild_create_coin) || m_other_cfg.guild_create_coin < 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(dataElement, "create_item_id", m_other_cfg.guild_create_item_id) || 0 == m_other_cfg.guild_create_item_id || 
		NULL == ITEMPOOL->GetItem(m_other_cfg.guild_create_item_id))
	{
		return -2;
	}

	if (!GetSubNodeValue(dataElement, "jianshe_item_id", m_other_cfg.guild_jianshe_item_id) || 0 == m_other_cfg.guild_jianshe_item_id || 
		NULL == ITEMPOOL->GetItem(m_other_cfg.guild_jianshe_item_id))
	{
		return -3;
	}

	if (!GetSubNodeValue(dataElement, "delate_item_id", m_other_cfg.guild_delate_item_id) || 0 == m_other_cfg.guild_delate_item_id || 
		NULL == ITEMPOOL->GetItem(m_other_cfg.guild_delate_item_id))
	{
		return -4;
	}

	if (!GetSubNodeValue(dataElement, "station_scene_id", m_other_cfg.guild_station_scene_id) || m_other_cfg.guild_station_scene_id <= 0)
	{
		return -5;
	}
	CheckResourceCenter::Instance().GetSceneCheck()->Add(m_other_cfg.guild_station_scene_id);

	if (!GetSubNodeValue(dataElement, "back_station_posx", m_other_cfg.guild_back_station_pos.x) || m_other_cfg.guild_back_station_pos.x <= 0)
	{
		return -6;
	}
	if (!GetSubNodeValue(dataElement, "back_station_posy", m_other_cfg.guild_back_station_pos.y) ||  m_other_cfg.guild_back_station_pos.y <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(dataElement, "guild_lucky_zhufu_times", m_other_cfg.guild_lucky_zhufu_times) || m_other_cfg.guild_lucky_zhufu_times <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(dataElement, "guild_init_exp_1", m_other_cfg.guild_init_exp_1) || m_other_cfg.guild_init_exp_1 < 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(dataElement, "creator_get_gongxian1", m_other_cfg.creator_get_gongxian1) || m_other_cfg.creator_get_gongxian1 < 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(dataElement, "guild_init_exp_2", m_other_cfg.guild_init_exp_2) || m_other_cfg.guild_init_exp_2 < 0 || m_other_cfg.guild_init_exp_2 < m_other_cfg.guild_init_exp_1)
	{
		return -11;
	}

	if (!GetSubNodeValue(dataElement, "creator_get_gongxian2", m_other_cfg.creator_get_gongxian2) || m_other_cfg.creator_get_gongxian2 < 0 || m_other_cfg.creator_get_gongxian2 < m_other_cfg.creator_get_gongxian1)
	{
		return -12;
	}

	if (!GetSubNodeValue(dataElement, "box_free_up_count", m_other_cfg.box_free_up_count) || m_other_cfg.box_free_up_count < 0)
	{
		return -13;
	}

	if (!GetSubNodeValue(dataElement, "box_up_gold", m_other_cfg.box_up_gold) || m_other_cfg.box_up_gold < 0)
	{
		return -14;
	}

	if (!GetSubNodeValue(dataElement, "box_start_time", m_other_cfg.box_start_time) || m_other_cfg.box_start_time < 0)
	{
		return -15;
	}

	if (!GetSubNodeValue(dataElement, "box_assist_max_count", m_other_cfg.box_assist_max_count) || m_other_cfg.box_assist_max_count < 0)
	{
		return -17;
	}

	if (!GetSubNodeValue(dataElement, "box_assist_cd", m_other_cfg.box_assist_cd) || m_other_cfg.box_assist_cd < 0)
	{
		return -19;
	}

	if (!GetSubNodeValue(dataElement, "box_assist_cd_limit", m_other_cfg.box_assist_cd_limit) || m_other_cfg.box_assist_cd_limit < 0)
	{
		return -20;
	}

	if (!GetSubNodeValue(dataElement, "box_assist_cd_gold", m_other_cfg.box_assist_cd_gold) || m_other_cfg.box_assist_cd_gold < 0)
	{
		return -21;
	}

	if (!GetSubNodeValue(dataElement, "box_limit_time", m_other_cfg.box_limit_time) || m_other_cfg.box_limit_time < 0)
	{
		return -22;
	}

	if (!GetSubNodeValue(dataElement, "totem_bless_interval", m_other_cfg.totem_bless_interval) || m_other_cfg.totem_bless_interval < 0)
	{
		return -23;
	}

	if (!GetSubNodeValue(dataElement, "finish_task_totem_exp_reward", m_other_cfg.finish_task_totem_exp_reward) || m_other_cfg.finish_task_totem_exp_reward < 0)
	{
		return -24;
	}

	if (!GetSubNodeValue(dataElement, "join_guild_level_limit", m_other_cfg.join_guild_level_limit) || m_other_cfg.join_guild_level_limit <= 0)
	{
		return -25;
	}

	if (!GetSubNodeValue(dataElement, "guild_call_in_level_limit", m_other_cfg.guild_call_in_level_limit) || m_other_cfg.guild_call_in_level_limit <= 0)
	{
		return -26;
	}

	if (!GetSubNodeValue(dataElement, "guild_call_in_free_time", m_other_cfg.guild_call_in_free_time) || m_other_cfg.guild_call_in_free_time < 0)
	{
		return -27;
	}

	if (!GetSubNodeValue(dataElement, "guild_call_in_cost_gold", m_other_cfg.guild_call_in_cost_gold) || m_other_cfg.guild_call_in_cost_gold < 0)
	{
		return -28;
	}

	if (!GetSubNodeValue(dataElement, "atuo_join_guild_cd", m_other_cfg.atuo_join_guild_cd) || m_other_cfg.atuo_join_guild_cd < 0)
	{
		return -29;
	}

	if (!GetSubNodeValue(dataElement, "free_create_guild_times", m_other_cfg.free_create_guild_times) || m_other_cfg.free_create_guild_times < 0)
	{
		return -30;
	}

	if (!GetSubNodeValue(dataElement, "extend_member_item", m_other_cfg.extend_member_itemID) || m_other_cfg.extend_member_itemID < 0 || NULL == ITEMPOOL->GetItem(m_other_cfg.extend_member_itemID))
	{
		return -31;
	}

	if (!GetSubNodeValue(dataElement, "daily_relive_modulus", m_other_cfg.daily_relive_modulus) || m_other_cfg.daily_relive_modulus < 0)
	{
		return -32;
	}

	if (!GetSubNodeValue(dataElement, "craete_guild_init_relive_times", m_other_cfg.craete_guild_init_relive_times) || m_other_cfg.craete_guild_init_relive_times < 0)
	{
		return -33;
	}

	if (!GetSubNodeValue(dataElement, "singal_chat_max_time", m_other_cfg.singal_chat_max_time) || m_other_cfg.singal_chat_max_time < 0)
	{
		return -34;
	}

	if (!GetSubNodeValue(dataElement, "today_saizi_count", m_other_cfg.today_saizi_count) || m_other_cfg.today_saizi_count < 0)
	{
		return -35;
	}

	if (!GetSubNodeValue(dataElement, "siai_cold_down", m_other_cfg.siai_cold_down) || m_other_cfg.siai_cold_down < 0)
	{
		return -36;
	}

	if (!GetSubNodeValue(dataElement, "singal_chat_interval", m_other_cfg.singal_chat_interval) || m_other_cfg.singal_chat_interval < 0)
	{
		return -37;
	}

	if (!GetSubNodeValue(dataElement, "siai_mojing", m_other_cfg.siai_mojing) || m_other_cfg.siai_mojing < 0)
	{
		return -38;
	}

	if (!GetSubNodeValue(dataElement, "chengyuan_event_notice_vip_level", m_other_cfg.chengyuan_event_notice_vip_level) || m_other_cfg.chengyuan_event_notice_vip_level < 0)
	{
		return -39;
	}

	if (!GetSubNodeValue(dataElement, "daily_invite_friend_succ_max_count", m_other_cfg.daily_invite_friend_succ_max_count) || m_other_cfg.daily_invite_friend_succ_max_count <= 0)
	{
		return -40;
	}

	return 0;
}

int GuildConfig::InitJuanXianCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int item_num = 0;
	while (NULL != dataElement)
	{
		if (item_num >= GUILD_MAX_UPLEVEL_STUFF_COUNT)
		{
			return -100;
		}

		GuildJuanXianConfig::ConfigItem config_item;

		ItemID item_id = 0;
		if (!GetSubNodeValue(dataElement, "item_id", item_id) ||  NULL == ITEMPOOL->GetItem(item_id))
		{
			return -1;
		}
		
		if (m_juanxian_cfg.juanxian_map.end() != m_juanxian_cfg.juanxian_map.find(item_id))
		{
			return -2;
		}

		config_item.item_id = item_id;
		if (!GetSubNodeValue(dataElement, "add_gongxian", config_item.add_gongxian) || config_item.add_gongxian <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "add_guild_exp", config_item.add_guild_exp) || config_item.add_guild_exp < 0)
		{
			return -4;
		}

		m_juanxian_cfg.juanxian_map[config_item.item_id] = config_item;
		++item_num;
		dataElement = dataElement->NextSiblingElement();
	}
	
	return 0;
}

int GuildConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int last_level = 0;
	int last_max_exp = 0;
	int last_max_member = 0;
	
	while (NULL != dataElement)
	{
		int guild_level = 0;
		if (!GetSubNodeValue(dataElement, "level", guild_level) ||  guild_level != last_level + 1)
		{
			return -1;
		}

		GuildLevelConfig::ConfigItem &cfg_item = m_level_cfg.cfg_list[guild_level];
		cfg_item.level = guild_level;
		last_level = cfg_item.level;

		if (!GetSubNodeValue(dataElement, "max_exp", cfg_item.max_exp) || cfg_item.max_exp <= 0 || cfg_item.max_exp <= last_max_exp)
		{
			return -2;
		}
		last_max_exp = cfg_item.max_exp;

		if (!GetSubNodeValue(dataElement, "max_member", cfg_item.max_member) || cfg_item.max_member < last_max_member)
		{
			return -3;
		}
		last_max_member = cfg_item.max_member;

		if (!GetSubNodeValue(dataElement, "consume_exp_eachday", cfg_item.comsume_exp_perday) || cfg_item.comsume_exp_perday < 0)
		{
			return -4;
		}

		{
			TiXmlElement *item_element = dataElement->FirstChildElement("daily_reward_item");
			if (NULL == item_element || !cfg_item.daily_reward_item.ReadConfig(item_element))
			{
				return -101;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitExchangeCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}
	
	int item_num = 0;
	while (NULL != dataElement)
	{
		GuildExchangeConfig::ConfigItem config_item;

		if (item_num >= GUILD_MAX_EXCHANGE_ITEM_COUNT)
		{
			return -100;
		}

		ItemID item_id = 0;
		if (!GetSubNodeValue(dataElement, "item_id", item_id) ||  NULL == ITEMPOOL->GetItem(item_id))
		{
			return -1;
		}

		if (m_exchange_cfg.exchange_map.end() != m_exchange_cfg.exchange_map.find(item_id))
		{
			return -2;
		}

		config_item.item_id = item_id;
		if (!GetSubNodeValue(dataElement, "guild_level_limit", config_item.guild_level_limit) || config_item.guild_level_limit <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "cost_gongxian", config_item.cost_gongxian) || config_item.cost_gongxian <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "max_day_times", config_item.max_day_exchange_num) || config_item.max_day_exchange_num <= 0)
		{
			return -5;
		}

		++ item_num;
		m_exchange_cfg.exchange_map[config_item.item_id] = config_item;
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitMemberLuckyCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int last_lucky_color = 0;
	while (NULL != dataElement)
	{
		int lucky_color = 0;
		if (!GetSubNodeValue(dataElement, "lucky_color", lucky_color) ||  lucky_color != last_lucky_color + 1 || lucky_color <= GUILD_MEMBER_LUCKY_COLOR_INVALID || 
			lucky_color >= GUILD_MEMBER_LUCKY_COLOR_MAX)
		{
			return -1;
		}
		last_lucky_color = lucky_color;

 		MemberLuckBlessingCfg &bless_cfg = m_luck_blessing_cfg_list[lucky_color];

		{
			int total_prob = 0;

			char temp_tag[16] = {0};
			for (int i = GUILD_MEMBER_LUCKY_COLOR_INVALID + 1; i < GUILD_MEMBER_LUCKY_COLOR_MAX; ++i)
			{
				SNPRINTF(temp_tag, sizeof(temp_tag), "lucky_color_%d", i);
				if (!GetSubNodeValue(dataElement, temp_tag, bless_cfg.upgrade_prob_list[i]))
				{
					return -10;
				}

				total_prob += bless_cfg.upgrade_prob_list[i];
			}
			
			if (100 != total_prob)
			{
				return -105;
			}
		}

		{
			if (!GetSubNodeValue(dataElement, "task_factor", bless_cfg.task_factor) || bless_cfg.task_factor < 0)
			{
				return -101;
			}
			if (!GetSubNodeValue(dataElement, "boss_drop_factor", bless_cfg.boss_drop_factor) || bless_cfg.boss_drop_factor < 0)
			{
				return -103;
			}
			if (!GetSubNodeValue(dataElement, "fb_drop_factor", bless_cfg.fb_drop_factor) || bless_cfg.fb_drop_factor < 0)
			{
				return -104;
			}
		}

		dataElement = dataElement->NextSiblingElement();
	}

	
	return 0;
}

int GuildConfig::InitStorgeCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int last_level = 0;
	int last_count = 0;
	while (NULL != dataElement)
	{
		int level = 0;
		int open_count = 0;

		if (!GetSubNodeValue(dataElement, "level", level) || 1 != level - last_level || level > GUILD_LEVEL_MAX)
		{
			return -1;
		}
		last_level = level;

		if (!GetSubNodeValue(dataElement, "open_count", open_count) || open_count < last_count || open_count > GUILD_STORAGE_MAX_GRID_NUM)
		{
			return -2;
		}
		last_count = open_count;

		m_storge_cfg.storge_open_grid_list[level] = open_count;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitSkillCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (NULL != dataElement)
	{
		int skill_index = 0;
		int skill_level = 0;

		if (!GetSubNodeValue(dataElement, "skill_idx", skill_index) || skill_index < 0 || skill_index >= GUILD_SKILL_COUNT)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "level", skill_level) || skill_level < 0 || skill_level > MAX_GUILD_SKILL_LEVEL)
		{
			return -2;
		}

		GuildSkillCfg::ConfigItem &cfg = m_skill_cfg.item_list[skill_index][skill_level];
		if (cfg.uplevel_gongxian > 0)
		{
			return -3;
		}

		cfg.skill_index = skill_index;
		cfg.level = skill_level;

		if (!GetSubNodeValue(dataElement, "uplevel_gongxian", cfg.uplevel_gongxian) || cfg.uplevel_gongxian < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -17;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -18;
		}

		if (!GetSubNodeValue(dataElement, "guild_level_limit", cfg.guild_level_limit) || cfg.guild_level_limit <= 0)
		{
			return -19;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitTotemCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (NULL != dataElement)
	{
		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level < 0 || level > MAX_GUILD_TOTEM_LEVEL)
		{
			return -1;
		}

		GuildTotemCfg::ConfigItem &cfg = m_totem_cfg.item_list[level];
		if (cfg.uplevel_exp > 0)
		{
			return -2;
		}

		cfg.level = level;

		if (!GetSubNodeValue(dataElement, "max_exp", cfg.uplevel_exp) || cfg.uplevel_exp < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "maxhp", cfg.maxhp) || cfg.maxhp < 0)
		{
			return -12;
		}

		if (!GetSubNodeValue(dataElement, "gongji", cfg.gongji) || cfg.gongji < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "fangyu", cfg.fangyu) || cfg.fangyu < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "mingzhong", cfg.mingzhong) || cfg.mingzhong < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "shanbi", cfg.shanbi) || cfg.shanbi < 0)
		{
			return -16;
		}

		if (!GetSubNodeValue(dataElement, "baoji", cfg.baoji) || cfg.baoji < 0)
		{
			return -17;
		}

		if (!GetSubNodeValue(dataElement, "jianren", cfg.jianren) || cfg.jianren < 0)
		{
			return -18;
		}

		if (!GetSubNodeValue(dataElement, "leader_maxhp", cfg.leader_maxhp) || cfg.leader_maxhp < 0)
		{
			return -22;
		}

		if (!GetSubNodeValue(dataElement, "leader_gongji", cfg.leader_gongji) || cfg.leader_gongji < 0)
		{
			return -23;
		}

		if (!GetSubNodeValue(dataElement, "leader_fangyu", cfg.leader_fangyu) || cfg.leader_fangyu < 0)
		{
			return -24;
		}

		if (!GetSubNodeValue(dataElement, "leader_mingzhong", cfg.leader_mingzhong) || cfg.leader_mingzhong < 0)
		{
			return -25;
		}

		if (!GetSubNodeValue(dataElement, "leader_shanbi", cfg.leader_shanbi) || cfg.leader_shanbi < 0)
		{
			return -26;
		}

		if (!GetSubNodeValue(dataElement, "leader_baoji", cfg.leader_baoji) || cfg.leader_baoji < 0)
		{
			return -27;
		}

		if (!GetSubNodeValue(dataElement, "leader_jianren", cfg.leader_jianren) || cfg.leader_jianren < 0)
		{
			return -28;
		}

		if (!GetSubNodeValue(dataElement, "bless_exp", cfg.bless_exp) || cfg.bless_exp < 0)
		{
			return -29;
		}

		if (!GetSubNodeValue(dataElement, "totem_hp", cfg.totem_hp) || cfg.totem_hp < 0)
		{
			return -30;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitBoxCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	m_guild_box_total_rate = 0;

	while (NULL != dataElement)
	{
		int level = 0;
		if (!GetSubNodeValue(dataElement, "level", level) || level < 0 || level > MAX_GUILD_BOX_LEVEL)
		{
			return -1;
		}

		GuildBoxCfg::ConfigItem &cfg = m_box_cfg.item_list[level];
		cfg.level = level;

		{
			TiXmlElement *element = dataElement->FirstChildElement("item_reward");
			if (NULL == element || !cfg.item_reward.ReadConfig(element))
			{
				return -2;
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("assist_reward");
			if (NULL == element || !cfg.assist_reward.ReadConfig(element))
			{
				return -3;
			}
		}

		if (!GetSubNodeValue(dataElement, "be_assist_reward_bind_gold", cfg.be_assist_reward_bind_gold) || cfg.be_assist_reward_bind_gold < 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "init_rate", cfg.init_rate) || cfg.init_rate < 0)
		{
			return -12;
		}

		m_guild_box_total_rate += cfg.init_rate;

		if (!GetSubNodeValue(dataElement, "uplevel_rate", cfg.uplevel_rate) || cfg.uplevel_rate < 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(dataElement, "box_open_time", cfg.box_open_time) || cfg.box_open_time < 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(dataElement, "box_assist_dec_time", cfg.box_assist_dec_time) || cfg.box_assist_dec_time < 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(dataElement, "can_be_assist_max_count", cfg.can_be_assist_max_count) || cfg.can_be_assist_max_count < 0 || cfg.can_be_assist_max_count > MAX_GUILD_BOX_BE_ASSIST_COUNT)
		{
			return -16;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitTerrityoryWelfCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (NULL != dataElement)
	{
		int territory_index = 0;
		if (!GetSubNodeValue(dataElement, "territory_index", territory_index) || territory_index < 0 || territory_index > MAX_TERRITORY_WELF_COUNT)
		{
			return -1;
		}

		GuildTerritoryWelfCfg::ConfigItem &cfg = m_territory_welf_cfg.item_list[territory_index];
		cfg.territory_index = territory_index;

		{
			TiXmlElement *element = dataElement->FirstChildElement("phase_one_reward");
			if (NULL == element || !cfg.phase_one_reward.ReadConfig(element))
			{
				return -2;
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("phase_two_reward");
			if (NULL == element || !cfg.phase_two_reward.ReadConfig(element))
			{
				return -3;
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("phase_three_reward");
			if (NULL == element || !cfg.phase_three_reward.ReadConfig(element))
			{
				return -4;
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("phase_four_reward");
			if (NULL == element || !cfg.phase_four_reward.ReadConfig(element))
			{
				return -5;
			}
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("guild_president_extra_reward");
			if (NULL == element || !cfg.guild_president_extra_reward.ReadConfig(element))
			{
				return -6;
			}
		}

		if (!GetSubNodeValue(dataElement, "banggong_one_limit", cfg.banggong_one_limit) || cfg.banggong_one_limit < 0 )
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "banggong_two_limit", cfg.banggong_two_limit) || cfg.banggong_two_limit < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "banggong_three_limit", cfg.banggong_three_limit) || cfg.banggong_three_limit < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "banggong_four_limit", cfg.banggong_four_limit) || cfg.banggong_four_limit < 0)
		{
			return -10;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitExtendMemberCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	m_guild_extend_member_cfg_count = 0;
	int last_min_extend_member_num = -1;

	while (NULL != dataElement)
	{
		if (m_guild_extend_member_cfg_count >= GUILD_EXTEND_MEMBER_CFG_MAX_COUNT)
		{
			return - 1;
		}

		GuildExtendMemberCfg &cfg_item = m_extend_member_cfg_list[m_guild_extend_member_cfg_count];

		if (!GetSubNodeValue(dataElement, "member_count", cfg_item.min_extend_member_num) || cfg_item.min_extend_member_num <= last_min_extend_member_num || cfg_item.min_extend_member_num > MAX_MEMBER_COUNT)
		{
			return -2;
		}
		last_min_extend_member_num = cfg_item.min_extend_member_num;

		if (!GetSubNodeValue(dataElement, "need_item_count", cfg_item.need_item_count) || cfg_item.need_item_count <= 0)
		{
			return -3;
		}

		++ m_guild_extend_member_cfg_count;
		dataElement = dataElement->NextSiblingElement();
	}

	if (0 != m_extend_member_cfg_list[0].min_extend_member_num)
	{
		return -3;
	}
	
	return 0;
}

int GuildConfig::InitPostReliveTimesCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}
	
	int last_post = 0;
	int post = 0;

	while (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "guild_post", post) || post != last_post + 1)
		{
			return -1;
		}

		last_post = post;

		if (!GetSubNodeValue(dataElement, "daily_relive_times", m_post_relive_times[post]) || m_post_relive_times[post] < 0)
		{
			return -2;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitBossGuildRedbagCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (NULL != dataElement)
	{
		BossGuildRedbagCfg config_item;

		if (!GetSubNodeValue(dataElement, "kill_boss_times", config_item.kill_boss_times) || config_item.kill_boss_times <= 0)
		{
			return -1;
		}
		
		if (!GetSubNodeValue(dataElement, "max_diamond", config_item.max_diamond) || config_item.max_diamond <= 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "guild_relive_times", config_item.guild_relive_times) || config_item.guild_relive_times <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "index", config_item.index) || config_item.index < 0)
		{
			return -4;
		}
		
		m_boss_guild_redbag_cfg.push_back(config_item);
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitGuildRedPaperCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int last_seq = 0;
	while (NULL != dataElement)
	{
		int seq = 0;
		if (!GetSubNodeValue(dataElement, "seq", seq) || seq <= 0 || seq != last_seq + 1 || m_guild_red_paper_map.find(seq) != m_guild_red_paper_map.end())
		{
			return -1;
		}

		GuildRedPaperCfg paper_cfg;
		paper_cfg.paper_seq = seq;
		last_seq = seq;

		if (!GetSubNodeValue(dataElement, "paper_type", paper_cfg.paper_type) || paper_cfg.paper_type < 0)
		{
			return -2;
		}
		
		if (!GetSubNodeValue(dataElement, "paper_level", paper_cfg.paper_level) || paper_cfg.paper_level <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "param", paper_cfg.cond_param) || paper_cfg.cond_param < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "bind_gold", paper_cfg.bind_gold) || paper_cfg.bind_gold <= 0)
		{
			return -5;
		}

		m_guild_red_paper_map[seq] = paper_cfg;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitGuildSaiziCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int index = 0;
	while (NULL != dataElement)
	{
		if (index < 0 || index >= MAX_GUILD_SAIZI_REWARD)
		{
			return -1000;
		}

		GuildSaiziCfg & cfg = m_guild_saizi_cfg[index];

		if (!GetSubNodeValue(dataElement, "rank1", cfg.rank1) || cfg.rank1 < 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "rank2", cfg.rank2) || cfg.rank2 <= 0)
		{
			return -2;
		}

		{
			TiXmlElement *element = dataElement->FirstChildElement("reward_item_list");
			if (NULL == element)
			{
				return -100;
			}

			int i = 0;
			TiXmlElement *item_element = element->FirstChildElement("reward_item");
			while (NULL != item_element)
			{
				if (i >= MAX_ATTACHMENT_ITEM_NUM)
				{
					return -101 - i;
				}

				if (!cfg.reward_item_list[i].ReadConfig(item_element))
				{
					return -151 - i;
				}

				i++;
				cfg.reward_item_count++;
				item_element = item_element->NextSiblingElement();
			}
		}

		index++;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitGuildMazeCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (NULL != dataElement)
	{
		int layer = 0;
		if (!GetSubNodeValue(dataElement, "layer", layer) || layer <= 0 || layer > GUILD_MAZE_LAYER_MAX)
		{
			return -1;
		}

		GuildMazeCfg &cfg = m_maze_cfg_list[layer];
		cfg.layer = layer;

		if (!GetSubNodeValue(dataElement, "fail_down_layer", cfg.fail_down_layer) || cfg.fail_down_layer < 0)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "fail_cd", cfg.fail_cd) || cfg.fail_cd < 0)
		{
			return -3;
		}

		int item_count = ItemConfigData::ReadConfigList(dataElement, "reward_item", cfg.reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitGuildMazeRankRewardCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	int last_rank = 0;
	while (NULL != dataElement)
	{
		GuildMazeRankRewardCfg cfg;
		if (!GetSubNodeValue(dataElement, "rank", cfg.rank) || cfg.rank != last_rank + 1)
		{
			return -1;
		}
		last_rank++;

		int item_count = ItemConfigData::ReadConfigList(dataElement, "reward_item", cfg.reward_item_list, MAX_ATTACHMENT_ITEM_NUM);
		if (item_count < 0)
		{
			return -100 + item_count;
		}

		m_maze_rank_reward_vec.push_back(cfg);
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int GuildConfig::InitGuilInitMemberCfg(TiXmlElement *RootElement)
{
	if (NULL == RootElement)
	{
		return -10000;
	}

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL == dataElement)
	{
		return -1000;
	}

	while (NULL != dataElement)
	{
		std::string plat_name;
		if (!GetSubNodeValue(dataElement, "plat_name", plat_name) || plat_name.empty())
		{
			return -1;
		}

		if (m_plat_init_member_map.find(plat_name) != m_plat_init_member_map.end())
		{
			return -2;
		}

		int guild_count = 0;
		if (!GetSubNodeValue(dataElement, "guild_count", guild_count) || guild_count < 0)
		{
			return -3;
		}

		m_plat_init_member_map[plat_name] = guild_count;

		if (m_plat_init_member_map.find("default") == m_plat_init_member_map.end())
		{
			return -20;
		}
		
		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

const GuildJuanXianConfig::ConfigItem * GuildConfig::GetJuanXianConfig(ItemID item_id)
{
	if (item_id <= 0) return NULL;

	std::map<ItemID, GuildJuanXianConfig::ConfigItem>::const_iterator iter = m_juanxian_cfg.juanxian_map.find(item_id);
	if (m_juanxian_cfg.juanxian_map.end() == iter)
	{
		return NULL;
	}
	
	return &iter->second;
}

const GuildLevelConfig::ConfigItem * GuildConfig::GetLevelConfig(int level)
{
	if (level >= 1 && level <= GUILD_LEVEL_MAX && m_level_cfg.cfg_list[level].level > 0)
	{
		return &m_level_cfg.cfg_list[level];
	}

	return NULL;
}

const GuildExchangeConfig::ConfigItem * GuildConfig::GetExchangeConfig(ItemID item_id)
{
	if (item_id <= 0) return NULL;

	std::map<ItemID, GuildExchangeConfig::ConfigItem>::const_iterator iter = m_exchange_cfg.exchange_map.find(item_id);
	if (m_exchange_cfg.exchange_map.end() == iter)
	{
		return NULL;
	}

	return &iter->second;
}

int GuildConfig::GetGuildReduceExpDay(int guild_level)
{
	const GuildLevelConfig::ConfigItem *cfg_item = this->GetLevelConfig(guild_level);
	if (NULL == cfg_item)
	{
		return 0;
	}

	return cfg_item->comsume_exp_perday;
}

int GuildConfig::GetGuildLuckyFactor(int lucky_color, int factor_type)
{
// 	if (lucky_color <= GUILD_MEMBER_LUCKY_COLOR_INVALID || lucky_color >= GUILD_MEMBER_LUCKY_COLOR_MAX || 
// 		factor_type <= GUILD_LUCKY_FACTOR_TYPE_INVALID || factor_type >= GUILD_LUCKY_FACTOR_TYPE_MAX)
// 	{
// 		return 0;
// 	}
// 
// 	MemberLuckBlessingCfg *lucky_cfg = &m_luck_blessing_cfg_list[lucky_color];
// 
// 	if (GUILD_LUCKY_FACTOR_TYPE_GUILDTASK == factor_type)
// 	{
// 		return lucky_cfg->task_factor;
// 	}
// 	else if (GUILD_LUCKY_FACTOR_TYPE_BOSSDROP == factor_type)
// 	{
// 		return lucky_cfg->boss_drop_factor;
// 	}
// 	else if (GUILD_LUCKY_FACTOR_TYPE_FBDROP == factor_type)
// 	{
// 		return lucky_cfg->fb_drop_factor;
// 	}

	return 0;
}

int GuildConfig::GetGuildExtendMemberNeedItemCount(int cur_member_count)
{
	for (int i = m_guild_extend_member_cfg_count - 1; i >= 0; -- i)
	{
		if (cur_member_count >= m_extend_member_cfg_list[i].min_extend_member_num)
		{
			return m_extend_member_cfg_list[i].need_item_count;
		}
	}

	return 0;
}

GuildTerritoryWelfCfg::ConfigItem* GuildConfig::GetGuildTerritoryWelf(int index)
{
	if (index < 0 || index > MAX_TERRITORY_WELF_COUNT)
	{
		return NULL;
	}

	return &m_territory_welf_cfg.item_list[index];
}

MemberLuckBlessingCfg * GuildConfig::GetMemberLuckBlessingCfg(int lucky_color)
{
	if (lucky_color <= GUILD_MEMBER_LUCKY_COLOR_INVALID || lucky_color >= GUILD_MEMBER_LUCKY_COLOR_MAX)
	{
		return NULL;
	}

	return &m_luck_blessing_cfg_list[lucky_color];
}

int GuildConfig::GetGuildStorgeOpenCount(int level)
{
	if (level < 0 || level > GUILD_LEVEL_MAX)
	{
		return 0;
	}

	return m_storge_cfg.storge_open_grid_list[level];
}

const GuildSkillCfg::ConfigItem * GuildConfig::GetSkillConfig(int skill_index, int skill_level)
{
	if (skill_index < 0 || skill_index >= GUILD_SKILL_COUNT || skill_level < 0 || skill_level > MAX_GUILD_SKILL_LEVEL)
	{
		return NULL;
	}

	if (m_skill_cfg.item_list[skill_index][skill_level].level != skill_level)
	{
		return NULL;
	}

	return &m_skill_cfg.item_list[skill_index][skill_level];
}

const GuildTotemCfg::ConfigItem * GuildConfig::GetTutemConfig(int tutem_level)
{
	if (tutem_level < 0 || tutem_level > MAX_GUILD_TOTEM_LEVEL)
	{
		return NULL;
	}

	if (m_totem_cfg.item_list[tutem_level].level != tutem_level)
	{
		return NULL;
	}

	return &m_totem_cfg.item_list[tutem_level];
}

GuildBoxCfg::ConfigItem * GuildConfig::GetGuildBoxCfg(int box_level)
{
	if (box_level < 0 || box_level > MAX_GUILD_BOX_LEVEL)
	{
		return NULL;
	}

	return &m_box_cfg.item_list[box_level];
}

int GuildConfig::RandGuildBoxLevel()
{
	if (m_guild_box_total_rate <= 0) return 0;
	int rand_num = rand() % m_guild_box_total_rate;

	for (int i = 0; i <= MAX_GUILD_BOX_LEVEL; i++)
	{
		if (rand_num < m_box_cfg.item_list[i].init_rate)
		{
			return i;
		}

		rand_num -= m_box_cfg.item_list[i].init_rate;
	}

	return 0;
}

BossGuildRedbagCfg * GuildConfig::GetBossGuildRedbagCfg(int index)
{
	if (index < 0 || index >= static_cast<int>(m_boss_guild_redbag_cfg.size()))
	{
		return NULL;
	}

	return &m_boss_guild_redbag_cfg[index];
}

BossGuildRedbagCfg * GuildConfig::GetBossGuildRedbagCfgByKillBossTimes(int times)
{
	if (times <= 0)
	{
		return NULL;
	}

	for (int i = 0; i < static_cast<int>(m_boss_guild_redbag_cfg.size()); i++)
	{
		if (m_boss_guild_redbag_cfg[i].kill_boss_times == times)
		{
			return &m_boss_guild_redbag_cfg[i];
		}
	}

	return NULL;
}

int GuildConfig::GetPostReliveTimes(int post)
{
	if (post < 0 || post >= GUILD_POST_MAX)
	{
		return 0;
	}

	return m_post_relive_times[post];
}

int GuildConfig::GetGuildRedPaperSeq(int paper_type, int cond_parm)
{
	if (paper_type <= GUILD_RED_PAPER_INVALID || paper_type >= GUILD_RED_PAPER_MAX) return 0;

	std::map<int, GuildRedPaperCfg>::iterator begin_iter =  m_guild_red_paper_map.begin();
	for(; begin_iter != m_guild_red_paper_map.end(); begin_iter++)
	{
		if (begin_iter->second.paper_type == paper_type && begin_iter->second.cond_param == cond_parm)
		{
			return begin_iter->second.paper_seq;
		}
	}

	return 0;
}

GuildSaiziCfg * GuildConfig::GetGuildSaiziCfg(int rank)
{
	for (int i = 0; i < MAX_GUILD_SAIZI_REWARD; i++)
	{
		if (m_guild_saizi_cfg[i].rank1 == rank || m_guild_saizi_cfg[i].rank2 == rank)
		{
			return &m_guild_saizi_cfg[i];
		}
	}
	return NULL;
}

GuildMazeCfg * GuildConfig::GetGuildMazeCfg(int layer)
{
	if (layer <= 0 || layer > GUILD_MAZE_LAYER_MAX)
	{
		return NULL;
	}

	return &m_maze_cfg_list[layer];
}

GuildMazeRankRewardCfg * GuildConfig::GetGuildMazeRankRewardCfg(int rank)
{
	if (rank < 0 || rank >= (int)m_maze_rank_reward_vec.size())
	{
		return NULL;
	}

	return &m_maze_rank_reward_vec[rank];
}

int GuildConfig::GetGuildInitMemberByPlatName(std::string plat_name)
{
	std::map<std::string, int>::iterator iter = m_plat_init_member_map.find(plat_name);
	if (iter != m_plat_init_member_map.end())
	{
		return iter->second;
	}
	else
	{
		iter = m_plat_init_member_map.find("default");
		if (iter != m_plat_init_member_map.end())
		{
			return iter->second;
		}
	}

	return 0;
}