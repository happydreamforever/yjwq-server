#include "fbsuoyaotaconfig.h"
#include "servercommon/configcommon.h"
#include "gameworld/gameworld/item/itempool.h"
#include "gameworld/monster/monsterpool.h"

SuoyaotaFbConfig::SuoyaotaFbConfig()
{
	memset(m_title_cfg, 0, sizeof(m_title_cfg));
}

SuoyaotaFbConfig::~SuoyaotaFbConfig()
{
	
}

bool SuoyaotaFbConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	LOAD_CONFIG("other", InitOtherCfg);

	LOAD_CONFIG("fb_info", InitFbInfoCfg);

	LOAD_CONFIG("star_reward", InitStarRewardCfg);

	LOAD_CONFIG("power_buy", InitPowerbuyCfg);

	LOAD_CONFIG("title_cfg", InitTitleCfg);

	return true;
}

const SuoyaotaFbInfoConfig * SuoyaotaFbConfig::GetFbinfoCfg(int fb_type)
{
	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_MAX)
	{
		return NULL;
	}

	return &m_fb_info_cfg_list[fb_type];
}

const SuoyaotaFbInfoConfig::Layer * SuoyaotaFbConfig::GetLayerCfg(int fb_type, int chapter, int level)
{
	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_MAX || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX || level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return NULL;
	}

	if (chapter > m_fb_info_cfg_list[fb_type].max_chapter || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX)
	{
		return NULL;
	}

	if (level > m_fb_info_cfg_list[fb_type].chapter_cfg_list[chapter].max_level || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
	{
		return NULL;
	}

	 return &m_fb_info_cfg_list[fb_type].chapter_cfg_list[chapter].layer_cfg_list[level];
}

const SuoyaotaFbStarRewardConfig::ItemCfg * SuoyaotaFbConfig::GetStarRewardCfg(int fb_type, int chapter, int seq)
{
	if (fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_MAX || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX
		|| seq < 0 || seq > SUOYAOTA_FB_CHAPTER_STAR_REWARD_NUM_MAX)
	{
		return NULL;
	}

	SuoyaotaFbStarRewardConfig &star_reward_cfg = m_star_reward_cfg_list[fb_type][chapter];
	if (star_reward_cfg.chapter != chapter || seq >= star_reward_cfg.item_cfg_count)
	{
		return NULL;
	}

	return &star_reward_cfg.item_cfg_list[seq];
}

int SuoyaotaFbConfig::InitOtherCfg(TiXmlElement* RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return - 1000;
	}
	
	if (!GetSubNodeValue(data_element, "normal_free_join_times", m_other_cfg.normal_free_join_times) || m_other_cfg.normal_free_join_times <= 0)
	{
		return -1;
	}

	if (!GetSubNodeValue(data_element, "hard_free_join_times", m_other_cfg.hard_free_join_times) || m_other_cfg.hard_free_join_times <= 0)
	{
		return -2;
	}

	if (!GetSubNodeValue(data_element, "normal_buy_times_need_gold", m_other_cfg.normal_buy_times_need_gold) || m_other_cfg.normal_buy_times_need_gold <= 0)
	{
		return -3;
	}

	if (!GetSubNodeValue(data_element, "hard_buy_times_need_gold", m_other_cfg.hard_buy_times_need_gold) || m_other_cfg.hard_buy_times_need_gold <= 0)
	{
		return -4;
	}

	if (!GetSubNodeValue(data_element, "saodang_quan_itemid", m_other_cfg.saodang_quan_itemid) || NULL == ITEMPOOL->GetItem(m_other_cfg.saodang_quan_itemid))
	{
		return -5;
	}

	if (!GetSubNodeValue(data_element, "inchurt_per", m_other_cfg.inchurt_per) || m_other_cfg.inchurt_per <= 0)
	{
		return -6;
	}

	if (!GetSubNodeValue(data_element, "mianshang_per", m_other_cfg.mianshang_per) || m_other_cfg.mianshang_per <= 0)
	{
		return -7;
	}

	if (!GetSubNodeValue(data_element, "cost_power", m_other_cfg.cost_power) || m_other_cfg.cost_power <= 0)
	{
		return -8;
	}

	if (!GetSubNodeValue(data_element, "init_power", m_other_cfg.init_power) || m_other_cfg.init_power <= 0)
	{
		return -9;
	}

	if (!GetSubNodeValue(data_element, "reward_title_day", m_other_cfg.reward_title_day) || m_other_cfg.reward_title_day <= 0)
	{
		return -10;
	}

	if (!GetSubNodeValue(data_element, "add_power", m_other_cfg.add_power) || m_other_cfg.add_power <= 0)
	{
		return -11;
	}

	if (!GetSubNodeValue(data_element, "recover_power_interval", m_other_cfg.recover_power_interval) || m_other_cfg.recover_power_interval <= 0)
	{
		return -12;
	}

	if (!GetSubNodeValue(data_element, "recover_power", m_other_cfg.recover_power) || m_other_cfg.recover_power <= 0)
	{
		return -13;
	}

	char tmp_str[64] = { 0 };
	for (int idx = 0; idx < SUOYAOTA_FB_RECOVER_POWER_TIME_NUM; ++idx)
	{
		sprintf(tmp_str, "recover_time_%d", idx);
		if (!GetSubNodeValue(data_element, tmp_str, m_other_cfg.recover_power_time[idx]) || m_other_cfg.recover_power_time[idx] < 0 || m_other_cfg.recover_power_time[idx] >= 24)
		{
			return -14;
		}
	}

	if (!GetSubNodeValue(data_element, "item_id", m_other_cfg.add_power_itemid) || nullptr == ITEMPOOL->GetItem(m_other_cfg.add_power_itemid))
	{
		return -15;
	}

	return 0;
}

int SuoyaotaFbConfig::InitFbInfoCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int fb_type = 0;
	int chapter = 0;
	int level = 0;

	char tmp_monster_id[64] = { 0 };
	char tmp_monster_pos_x[32] = { 0 };
	char tmp_monster_pos_y[32] = { 0 };

	while (data_element != NULL)
	{
		if (!GetSubNodeValue(data_element, "fb_type", fb_type) || fb_type < 0 || fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX)
		{
			return -1;
		}

		SuoyaotaFbInfoConfig &fb_info_cfg = m_fb_info_cfg_list[fb_type];

		if (!GetSubNodeValue(data_element, "chapter", chapter) || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "level", level) || level < 0 || level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
		{
			return -3;
		}

		if (fb_info_cfg.max_chapter != chapter && chapter != fb_info_cfg.max_chapter + 1)
		{
			return -4;
		}

		if (level != fb_info_cfg.chapter_cfg_list[chapter].max_level + 1)
		{
			return -5;
		}

		fb_info_cfg.max_chapter = chapter;
		fb_info_cfg.chapter_cfg_list[chapter].max_level = level;

		SuoyaotaFbInfoConfig::Layer &layer_cfg = fb_info_cfg.chapter_cfg_list[chapter].layer_cfg_list[level];

		if (!GetSubNodeValue(data_element, "enter_level_limit", layer_cfg.enter_level_limit) || layer_cfg.enter_level_limit <= 0)
		{
			return -20;
		}

		if (!GetSubNodeValue(data_element, "need_pass_fb_type", layer_cfg.need_pass_fb_type) || layer_cfg.need_pass_fb_type < 0
			|| layer_cfg.need_pass_fb_type >= SUOYAOTA_FB_TYPE_NUM_MAX)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "need_pass_chapter", layer_cfg.need_pass_chapter) || layer_cfg.need_pass_chapter < 0 
			|| layer_cfg.need_pass_chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "need_pass_level", layer_cfg.need_pass_level) || layer_cfg.need_pass_level < 0
			|| layer_cfg.need_pass_level >= SUOYAOTA_FB_LEVLE_NUM_MAX)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "saodang_star_num", layer_cfg.saodang_star_num) || layer_cfg.saodang_star_num < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "time_limit_1_star", layer_cfg.time_limit_1_star) || layer_cfg.time_limit_1_star <= 0)
		{
			return -10;
		}

		if (!GetSubNodeValue(data_element, "time_limit_2_star", layer_cfg.time_limit_2_star) || layer_cfg.time_limit_2_star > layer_cfg.time_limit_1_star)
		{
			return -11;
		}

		if (!GetSubNodeValue(data_element, "time_limit_3_star", layer_cfg.time_limit_3_star) || layer_cfg.time_limit_3_star > layer_cfg.time_limit_2_star)
		{
			return -12;
		}

		if (!GetSubNodeValue(data_element, "capability", layer_cfg.capability) || layer_cfg.capability <= 0)
		{
			return -13;
		}

		if (!GetSubNodeValue(data_element, "scene_id", layer_cfg.scene_id) || layer_cfg.scene_id <= 0)
		{
			return -14;
		}

		if (!GetSubNodeValue(data_element, "enter_x", layer_cfg.enter_pos.x) || layer_cfg.enter_pos.x <= 0)
		{
			return -15;
		}

		if (!GetSubNodeValue(data_element, "enter_y", layer_cfg.enter_pos.y) || layer_cfg.enter_pos.y <= 0)
		{
			return -16;
		}

		layer_cfg.monster_count = 0;
		for (int i = 0; i < SUOYAOTA_FB_GUANQIA_MONSTER_NUM_MAX; ++i)
		{
			sprintf(tmp_monster_id, "monster_%d", i);
			sprintf(tmp_monster_pos_x, "monster_%d_pos_x", i);
			sprintf(tmp_monster_pos_y, "monster_%d_pos_y", i);

			if (GetSubNodeValue(data_element, tmp_monster_id, layer_cfg.monster_list[i].monster_id))
			{
				if (!MONSTERPOOL->IsMonsterExist(layer_cfg.monster_list[i].monster_id))
				{
					return - 17;
				}

				if (!GetSubNodeValue(data_element, tmp_monster_pos_x, layer_cfg.monster_list[i].pos.x) || layer_cfg.monster_list[i].pos.x <= 0)
				{
					return -18;
				}

				if (!GetSubNodeValue(data_element, tmp_monster_pos_y, layer_cfg.monster_list[i].pos.y) || layer_cfg.monster_list[i].pos.y <= 0)
				{
					return -19;
				}

				++layer_cfg.monster_count;
			}
			else
			{
				break;
			}

			{
				layer_cfg.item_count = 0;
				TiXmlElement *element = data_element->FirstChildElement("first_pass_reward_list");
				if (NULL == element)
				{
					return -100;
				}

				TiXmlElement *item_element = element->FirstChildElement("first_pass_reward");
				while (NULL != item_element)
				{
					if (layer_cfg.item_count >= MAX_ATTACHMENT_ITEM_NUM)
					{
						return -101 - layer_cfg.item_count;
					}

					if (!layer_cfg.reward_item_list[layer_cfg.item_count].ReadConfig(item_element))
					{
						if (0 == layer_cfg.reward_item_list[layer_cfg.item_count].item_id)
						{
							break;
						}

						return -151 - layer_cfg.item_count;
					}

					layer_cfg.item_count++;
					item_element = item_element->NextSiblingElement();
				}
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int SuoyaotaFbConfig::InitStarRewardCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	int chapter = 0;
	int seq = 0;

	while (data_element != NULL)
	{
		if (!GetSubNodeValue(data_element, "chapter", chapter) || chapter < 0 || chapter >= SUOYAOTA_FB_CHAPER_NUM_MAX)
		{
			return -1;
		}

		SuoyaotaFbStarRewardConfig &star_reward_cfg = m_star_reward_cfg_list[SUOYAOTA_FB_TYPE_NORMAL][chapter];		//目前只有普通模式有星级奖励
		star_reward_cfg.chapter = chapter;

		if (!GetSubNodeValue(data_element, "seq", seq) || seq < 0 || seq >= SUOYAOTA_FB_CHAPTER_STAR_REWARD_NUM_MAX
			|| seq != star_reward_cfg.item_cfg_count)
		{
			return -2;
		}

		SuoyaotaFbStarRewardConfig::ItemCfg &item_cfg = star_reward_cfg.item_cfg_list[star_reward_cfg.item_cfg_count];

		if (!GetSubNodeValue(data_element, "star_num", item_cfg.need_star) || item_cfg.need_star <= 0)
		{
			return -3;
		}

		if (!ItemConfigData::ReadConfigList(data_element, "reward", item_cfg.reward_list, MAX_ATTACHMENT_ITEM_NUM))
		{
			return -4;
		}

		++star_reward_cfg.item_cfg_count;
		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int SuoyaotaFbConfig::InitPowerbuyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (data_element != NULL)
	{
		PowerBuyInfo cfg;

		if (!GetSubNodeValue(data_element, "buy_times_min", cfg.buy_times_min) || cfg.buy_times_min <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "buy_times_max", cfg.buy_times_max) || cfg.buy_times_max <= 0|| cfg.buy_times_max < cfg.buy_times_min)
		{
			return -2;
		}

		if (!GetSubNodeValue(data_element, "cost_gold", cfg.cost_gold) || cfg.cost_gold <= 0)
		{
			return -2;
		}
		m_power_buy_cost_vec.push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


int SuoyaotaFbConfig::InitTitleCfg(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	if (NULL == data_element)
	{
		return -1000;
	}

	while (data_element != NULL)
	{
		int chapter = 0;
		if (!GetSubNodeValue(data_element, "chapter", chapter) || chapter < 0 || chapter >= TUITU_FB_CHAPER_NUM_MAX)
		{
			return -1;
		}

		unsigned short title_id = 0;
		if (!GetSubNodeValue(data_element, "title_id", title_id) || title_id <= 0)
		{
			return -2;
		}

		m_title_cfg[chapter] = title_id;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}


bool SuoyaotaFbConfig::GetPowerBuyCost(int buy_times, int *cost_gold)
{
	if (nullptr == cost_gold) return false;

	for (auto &power_buy_cost_it : m_power_buy_cost_vec)
	{
		if (buy_times >= power_buy_cost_it.buy_times_min && buy_times <= power_buy_cost_it.buy_times_max)
		{
			*cost_gold = power_buy_cost_it.cost_gold;
			return true;
		}
	}

	return false;
}

