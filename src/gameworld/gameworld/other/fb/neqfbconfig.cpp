#include "neqfbconfig.hpp"
#include <stdlib.h>
#include "servercommon/servercommon.h"
#include "servercommon/configcommon.h"
#include "item/itempool.h"
#include "task/taskpool.h"
#include "monster/monsterpool.h"
#include "checkresourcecenter.hpp"
#include <string>
#include <set>

NeqFBConfig::NeqFBConfig() : m_auto_item_id(0), m_auto_item_count(0), m_day_total_count(0), m_buy_times_gold(0),
	m_roll_times_1(0), m_roll_times_2(0), m_roll_times_3(0), m_auto_grid(0)
{
	memset(m_vip_buy_count_list, 0, sizeof(m_vip_buy_count_list));
	memset(m_nonvip_buy_count_list, 0, sizeof(m_nonvip_buy_count_list));
	memset(m_roll_gold_list, 0, sizeof(m_roll_gold_list));
}

NeqFBConfig::~NeqFBConfig()
{

}

bool NeqFBConfig::Init(const std::string &configname, std::string *err)
{
	char errinfo[1024] = {0};
	int iRet = 0;

	TiXmlDocument document;

	if (configname == "" || !document.LoadFile(configname))
	{
		sprintf(errinfo,"%s: Load NeqFBConfig Error,\n %s.", configname.c_str(), document.ErrorDesc());
		*err = errinfo;
		return false;
	}

	TiXmlElement *RootElement = document.RootElement();

	if (NULL == RootElement)
	{
		*err = configname + ": xml root node error.";
		return false;
	}

	{
		// ¹Ø¿¨ÅäÖÃ
		TiXmlElement *lvl_element = RootElement->FirstChildElement("levelcfg");
		if (NULL == lvl_element)
		{
			*err = configname + ": no [levelcfg].";
			return false;
		}

		iRet = this->InitLevelCfg(lvl_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitLevelCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ¹ºÂòÅäÖÃ
		TiXmlElement *buy_element = RootElement->FirstChildElement("buyablecfg");
		if (NULL == buy_element)
		{
			*err = configname + ": no [buyablecfg].";
			return false;
		}

		iRet = this->InitBuyCfg(buy_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitBuyCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ÐÇÐÇ½±ÀøÅäÖÃ
		TiXmlElement *star_element = RootElement->FirstChildElement("starcfg");
		if (NULL == star_element)
		{
			*err = configname + ": no [starcfg].";
			return false;
		}

		iRet = this->InitStarRewardCfg(star_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitStarRewardCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 
		TiXmlElement *roll_element = RootElement->FirstChildElement("rolllist");
		if (NULL == roll_element)
		{
			*err = configname + ": no [rolllist].";
			return false;
		}

		iRet = this->InitRollCfg(roll_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitRollCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// 
		TiXmlElement *roll_cost_element = RootElement->FirstChildElement("roll_cost");
		if (NULL == roll_cost_element)
		{
			*err = configname + ": no [roll_cost].";
			return false;
		}

		iRet = this->InitGoldRollCost(roll_cost_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitGoldRollCost failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	{
		// ÆäËûÅäÖÃ
		TiXmlElement *other_element = RootElement->FirstChildElement("other");
		if (NULL == other_element)
		{
			*err = configname + ": no [other].";
			return false;
		}

		iRet = this->InitOtherCfg(other_element);
		if (iRet)
		{
			sprintf(errinfo,"%s: InitOtherCfg failed %d", configname.c_str(), iRet);
			*err = errinfo;
			return false;
		}
	}

	return true;
}

const NeqFBLevelCfg * NeqFBConfig::GetLevelCfg(int chapter, int level) const
{
	if (chapter < 0 || chapter >=  NEQFB_MAX_CHAPTER || level < 0 || level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
	{
		return NULL;
	}

	return &m_level_list[chapter][level];
}

int NeqFBConfig::GetVipBuyTimes(int vip_level) const
{
	if (vip_level <= 0 || vip_level > MAX_VIP_LEVEL)
	{
		return 0;
	}

	return m_vip_buy_count_list[vip_level];
}

int NeqFBConfig::GetNonVipBuyTimes(int vip_level) const
{
	if (vip_level <= 0 || vip_level > MAX_VIP_LEVEL)
	{
		return 0;
	}

	return m_nonvip_buy_count_list[vip_level];
}

const NeqFBStarRewardList * NeqFBConfig::GetStarRewardList(int chapter, int seq) const
{
	int key = this->MakeStarRewardKey(chapter, seq);

	std::map<int, NeqFBStarRewardList>::const_iterator it = m_star_reward_map.find(key);
	if (it != m_star_reward_map.end())
	{
		return &it->second;
	}

	return NULL;
}

const NeqFBLevelCfg * NeqFBConfig::GetLevelByScene(int scene_id) const
{
	std::map<int, NeqFBLevelCfg>::const_iterator iter = m_scene_level_map.find(scene_id);
	if (m_scene_level_map.end() == iter) return NULL;

	return &iter->second;
}

int NeqFBConfig::InitLevelCfg(TiXmlElement *RootElement)
{
	int count = 0;

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		NeqFBLevelCfg cfg;

		if (!GetSubNodeValue(dataElement, "chapter", cfg.chapter) || cfg.chapter < 0 || cfg.chapter >= NEQFB_MAX_CHAPTER)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "level", cfg.level) || cfg.level < 0 || cfg.level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
		{
			return -2;
		}

		if (!GetSubNodeValue(dataElement, "scene_id", cfg.scene_id))
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "pos_x", cfg.pos_x) || cfg.pos_x <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "pos_y", cfg.pos_y) || cfg.pos_y <= 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "boss_id", cfg.boss_id) || !MONSTERPOOL->IsMonsterExist(cfg.boss_id))
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "boss_x", cfg.boss_x) || cfg.boss_x <= 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "boss_y", cfg.boss_y) || cfg.boss_y <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "sec_3_star", cfg.sec_3_star) || cfg.sec_3_star <= 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(dataElement, "sec_2_star", cfg.sec_2_star) || cfg.sec_2_star <= cfg.sec_3_star)
		{
			return -10;
		}

		if (!GetSubNodeValue(dataElement, "times", cfg.limit_times) || cfg.limit_times <= 0)
		{
			return -11;
		}

		if (!GetSubNodeValue(dataElement, "role_level", cfg.role_level) || cfg.role_level <= 0 || cfg.role_level > MAX_ROLE_LEVEL)
		{
			return -14;
		}

		{
			if (!GetSubNodeValue(dataElement, "monster_id", cfg.monster_id) || !MONSTERPOOL->IsMonsterExist(cfg.monster_id))
			{
				return -15;
			}

			char tag_name[32] = {0};

			for (int i = 1; i <= NeqFBLevelCfg::MAX_MONSTER_TO_FLUSH; ++i)
			{
				SNPRINTF(tag_name, sizeof(tag_name), "monster_x%d", i);

				if (!GetSubNodeValue(dataElement, tag_name, cfg.monster_pos_list[i - 1].x))
				{
					return -600;
				}

				SNPRINTF(tag_name, sizeof(tag_name), "monster_y%d", i);

				if (!GetSubNodeValue(dataElement, tag_name, cfg.monster_pos_list[i - 1].y))
				{
					return -601;
				}
			}
		}

		if (m_scene_level_map.end() != m_scene_level_map.find(cfg.scene_id))
		{
			return -20;
		}

		m_level_list[cfg.chapter][cfg.level] = cfg;

		m_scene_level_map[cfg.scene_id] = cfg;

		++ count;

		CheckResourceCenter::Instance().GetSceneCheck()->Add(cfg.scene_id);

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int NeqFBConfig::InitBuyCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int vip_level = 0;
		if (!GetSubNodeValue(dataElement, "vip_level", vip_level) || vip_level < 0 || vip_level > MAX_VIP_LEVEL)
		{
			return -1;
		}

		int vip_buyable_times = 0;
		if (!GetSubNodeValue(dataElement, "vip_buyable_times", vip_buyable_times) || vip_buyable_times < 0)
		{
			return -2;
		}

		int nonvip_buyable_times = 0;
		if (!GetSubNodeValue(dataElement, "nonvip_buyable_times", nonvip_buyable_times) || nonvip_buyable_times < 0)
		{
			return -3;
		}

		m_vip_buy_count_list[vip_level] = vip_buyable_times;
		m_nonvip_buy_count_list[vip_level] = nonvip_buyable_times;

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int NeqFBConfig::InitStarRewardCfg(TiXmlElement *RootElement)
{
	int chapter_count_list[NEQFB_MAX_CHAPTER];
	memset(chapter_count_list, 0, sizeof(chapter_count_list));

	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	while (NULL != dataElement)
	{
		int chapter = 0;
		if (!GetSubNodeValue(dataElement, "chapter", chapter) || chapter < 0 || chapter >= NEQFB_MAX_CHAPTER)
		{
			return -1;
		}

		if (chapter_count_list[chapter] >= 3)
		{
			return -50;
		}

		int need_star = 0;
		if (!GetSubNodeValue(dataElement, "start", need_star) || need_star <= 0)
		{
			return -2;
		}

		NeqFBStarRewardList cfglist;
		cfglist.need_star = need_star;
		cfglist.reward_count = 0;

		TiXmlElement *item_list_element = dataElement->FirstChildElement("reward_item_list");
		if (NULL == item_list_element)
		{
			return -100;
		}

		cfglist.reward_count = 0;

		TiXmlElement *item_element = item_list_element->FirstChildElement("reward_item");
		while (NULL != item_element)
		{
			if (cfglist.reward_count >= (int)(sizeof(cfglist.item_list) / sizeof(cfglist.item_list[0])))
			{
				return -10;
			}

			if (!cfglist.item_list[cfglist.reward_count].ReadConfig(item_element))
			{
				return -11;
			}

			++cfglist.reward_count;

			item_element = item_element->NextSiblingElement();
		}

		if (cfglist.reward_count <= 0)
		{
			return -20;
		}

		int key = this->MakeStarRewardKey(chapter, chapter_count_list[chapter]);
		m_star_reward_map[key] = cfglist;

		++ chapter_count_list[chapter];

		dataElement = dataElement->NextSiblingElement();
	}

	return 0;
}

int NeqFBConfig::InitRollCfg(TiXmlElement *RootElement)
{
	int max_chapter = 0; int max_level = 0;

	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	while (NULL != data_element)
	{
		NeqRollItem cfg;

		TiXmlElement *Itemelement = data_element->FirstChildElement("item");
		if (NULL != Itemelement)
		{
			if (!cfg.item_cfg.ReadConfig(Itemelement))
			{
				return -1;
			}
		}

		if (!GetSubNodeValue(data_element, "min_chapter", cfg.min_chapter) || cfg.min_chapter < 0 || cfg.min_chapter >= NEQFB_MAX_CHAPTER)
		{
			return -20;
		}

		if (!GetSubNodeValue(data_element, "min_level", cfg.min_level) || cfg.min_level < 0 || cfg.min_level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
		{
			return -21;
		}

		if (!GetSubNodeValue(data_element, "max_chapter", cfg.max_chapter) || cfg.max_chapter < 0 || cfg.max_chapter >= NEQFB_MAX_CHAPTER)
		{
			return -22;
		}
		max_chapter = cfg.max_chapter;

		if (!GetSubNodeValue(data_element, "max_level", cfg.max_level) || cfg.max_level < 0 || cfg.max_level >= NEQFB_MAX_LEVEL_PER_CHAPTER)
		{
			return -23;
		}
		max_level = cfg.max_level;

		if (cfg.max_chapter < cfg.min_chapter)
		{
			return -25;
		}
		if (cfg.max_chapter == cfg.min_chapter)
		{
			if (cfg.max_level < cfg.min_level)
			{
				return -26;
			}
		}

		if (!GetSubNodeValue(data_element, "i_type", cfg.i_type) || cfg.i_type < 0 || cfg.i_type >= MAX_ROLL_ITEM_TYPE)
		{
			return -30;
		}

		if (!GetSubNodeValue(data_element, "weight", cfg.weight) || cfg.weight <= 0)
		{
			return -30;
		}

		m_roll_list[cfg.i_type].push_back(cfg);

		data_element = data_element->NextSiblingElement();
	}

	{
		// ¼ì²é
		for (int chapter = 0; chapter < max_chapter; ++ chapter)
		{
			int cur_chapter_max_level = NEQFB_MAX_LEVEL_PER_CHAPTER;
			if (chapter == max_chapter)
			{
				cur_chapter_max_level = max_level;
			}

			for (int level = 0; level < cur_chapter_max_level; ++ level)
			{
				if (!this->CheckRollCfgHelper(chapter, level))
				{
					return -50000;
				}
			}
		}
	}

	return 0;
}

int NeqFBConfig::InitGoldRollCost(TiXmlElement *RootElement)
{
	TiXmlElement *data_element = RootElement->FirstChildElement("data");
	while (NULL != data_element)
	{
		int gold_roll_times = 0;
		int need_gold = 0;

		if (!GetSubNodeValue(data_element, "gold_roll_times", gold_roll_times) || 
			gold_roll_times <= 0 || gold_roll_times > NEQFB_MAX_GOLD_ROLL_TIMES)
		{
			return -1;
		}

		if (!GetSubNodeValue(data_element, "gold", need_gold) || need_gold <= 0)
		{
			return -2;
		}

		m_roll_gold_list[gold_roll_times] = need_gold;

		data_element = data_element->NextSiblingElement();
	}

	for (int i = 1; i <= NEQFB_MAX_GOLD_ROLL_TIMES; ++i)
	{
		if (m_roll_gold_list[i] <= 0)
		{
			return -10;
		}
	}

	return 0;
}

int NeqFBConfig::InitOtherCfg(TiXmlElement *RootElement)
{
	TiXmlElement *dataElement = RootElement->FirstChildElement("data");
	if (NULL != dataElement)
	{
		if (!GetSubNodeValue(dataElement, "auto_grid", m_auto_grid) || m_auto_grid <= 0)
		{
			return -1;
		}

		if (!GetSubNodeValue(dataElement, "day_total_count", m_day_total_count) || m_day_total_count <= 0)
		{
			return -3;
		}

		if (!GetSubNodeValue(dataElement, "buy_times_gold", m_buy_times_gold) || m_buy_times_gold <= 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(dataElement, "roll_times_1", m_roll_times_1) || m_roll_times_1 <= 0 || m_roll_times_1 > NEQFB_MAX_FREE_ROLL_TIMES)
		{
			return -5;
		}

		if (!GetSubNodeValue(dataElement, "roll_times_2", m_roll_times_2) || m_roll_times_2 <= 0 || m_roll_times_2 > NEQFB_MAX_FREE_ROLL_TIMES)
		{
			return -6;
		}

		if (!GetSubNodeValue(dataElement, "roll_times_3", m_roll_times_3) || m_roll_times_3 <= 0 || m_roll_times_3 > NEQFB_MAX_FREE_ROLL_TIMES)
		{
			return -7;
		}

		if (!GetSubNodeValue(dataElement, "auto_item_count", m_auto_item_count) || m_auto_item_count <= 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(dataElement, "auto_item_id", m_auto_item_id) || NULL == ITEMPOOL->GetItem(m_auto_item_id))
		{
			return -9;
		}
	}

	return 0;
}

int NeqFBConfig::MakeStarRewardKey(int chapter, int seq) const
{
	return 100 * chapter + seq;
}

bool NeqFBConfig::CheckRollItemChapterLevel(const NeqRollItem &tmp_roll_item, int chapter, int level)
{
	// Âú×ãÕÂ½ÚºÍµÈ¼¶Ìõ¼þ
	if (chapter >= tmp_roll_item.min_chapter && chapter <= tmp_roll_item.max_chapter && 
		level >= tmp_roll_item.min_level && level <= tmp_roll_item.max_level)
	{
		return true;
	}

	return false;
}

bool NeqFBConfig::CheckRollCfgHelper(int chapter, int level)
{
	std::vector<NeqRollItem> temp_vec0;
	std::vector<NeqRollItem> temp_vec1;
	std::vector<NeqRollItem> temp_vec2;

	std::vector<NeqRollItem> temp_item_list;

	for (std::vector<NeqRollItem>::iterator it = m_roll_list[0].begin(); it != m_roll_list[0].end(); ++ it)
	{
		if (this->CheckRollItemChapterLevel(*it, chapter, level))
		{
			temp_vec0.push_back(*it);
		}
	}

	if (static_cast<int>(temp_vec0.size()) < NEQFB_ROLL_ITYPE_0_ITEM_COUNT)
	{
		return false;
	}

	for (std::vector<NeqRollItem>::iterator it = m_roll_list[1].begin(); it != m_roll_list[1].end(); ++ it)
	{
		if (this->CheckRollItemChapterLevel(*it, chapter, level))
		{
			temp_vec1.push_back(*it);
		}
	}

	if (static_cast<int>(temp_vec1.size()) < NEQFB_ROLL_ITYPE_1_ITEM_COUNT)
	{
		return false;
	}

	for (std::vector<NeqRollItem>::iterator it = m_roll_list[2].begin(); it != m_roll_list[2].end(); ++it)
	{
		if (this->CheckRollItemChapterLevel(*it, chapter, level))
		{
			temp_vec2.push_back(*it);
		}
	}

	if (static_cast<int>(temp_vec2.size()) < NEQFB_ROLL_ITYPE_2_ITEM_COUNT) 
	{
		return false;
	}

	return true;
}

bool NeqFBConfig::GetRollPool(NeqRollItemToRole roll_list[NEQFB_ROLLPOOL_TOTAL_COUNT], int chapter, int level, bool is_random_order)
{
	std::vector<NeqRollItem> temp_vec0;
	std::vector<NeqRollItem> temp_vec1;
	std::vector<NeqRollItem> temp_vec2;

	std::vector<NeqRollItem> temp_roll_list;

	for (std::vector<NeqRollItem>::iterator it = m_roll_list[0].begin(); it != m_roll_list[0].end(); ++ it)
	{
		if (this->CheckRollItemChapterLevel(*it, chapter, level))
		{
			temp_vec0.push_back(*it);
		}
	}

	if (static_cast<int>(temp_vec0.size()) < NEQFB_ROLL_ITYPE_0_ITEM_COUNT)
	{
		return false;
	}

	for (int i = 0; i < NEQFB_ROLL_ITYPE_0_ITEM_COUNT; ++ i)
	{
		int rand_index =rand() % static_cast<int>(temp_vec0.size());
		std::vector<NeqRollItem>::iterator it = temp_vec0.begin();
		advance(it, rand_index);
		if (temp_vec0.end() == it)
		{
			return false;
		}

		temp_roll_list.push_back(*it);
		temp_vec0.erase(it);
	}

	for (std::vector<NeqRollItem>::iterator it = m_roll_list[1].begin(); it != m_roll_list[1].end(); ++ it)
	{
		if (this->CheckRollItemChapterLevel(*it, chapter, level))
		{
			temp_vec1.push_back(*it);
		}
	}

	if (static_cast<int>(temp_vec1.size()) < NEQFB_ROLL_ITYPE_1_ITEM_COUNT)
	{
		return false;
	}

	for (int i = 0; i < NEQFB_ROLL_ITYPE_1_ITEM_COUNT; ++ i)
	{
		int rand_index =rand() % static_cast<int>(temp_vec1.size());
		std::vector<NeqRollItem>::iterator it = temp_vec1.begin();
		advance(it, rand_index);
		if (temp_vec1.end() == it)
		{
			return false;
		}
		
		temp_roll_list.push_back(*it);
		temp_vec1.erase(it);
	}

	for (std::vector<NeqRollItem>::iterator it = m_roll_list[2].begin(); it != m_roll_list[2].end(); ++ it)
	{
		if (this->CheckRollItemChapterLevel(*it, chapter, level))
		{
			temp_vec2.push_back(*it);
		}
	}

	if (static_cast<int>(temp_vec2.size()) < NEQFB_ROLL_ITYPE_2_ITEM_COUNT) 
	{
		return false;
	}

	for (int i = 0; i < NEQFB_ROLL_ITYPE_2_ITEM_COUNT; ++ i)
	{
		int rand_index = rand() % static_cast<int>(temp_vec2.size());
		std::vector<NeqRollItem>::iterator it = temp_vec2.begin();
		advance(it, rand_index);
		if (temp_vec2.end() == it)
		{
			return false;
		}

		temp_roll_list.push_back(*it);
		temp_vec2.erase(it);
	}

	int ret_count = 0;
	for (std::vector<NeqRollItem>::iterator it = temp_roll_list.begin(); it != temp_roll_list.end() && ret_count < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ it)
	{
		roll_list[ret_count].i_type = it->i_type;
		roll_list[ret_count].item_cfg = it->item_cfg;
		roll_list[ret_count].weight = it->weight;
		++ ret_count;
	}

	if (is_random_order)
	{
		for (int i = 0; i < NEQFB_ROLLPOOL_TOTAL_COUNT; ++ i)
		{
			int rand_val = rand() % NEQFB_ROLLPOOL_TOTAL_COUNT;

			NeqRollItemToRole tmp_item = roll_list[i];
			roll_list[i] = roll_list[rand_val];
			roll_list[rand_val] = tmp_item;
		}
	}

	return true;
}

int NeqFBConfig::GetRollTimes(int star)
{
	if (star >= 3)
	{
		return m_roll_times_3;
	}
	else if (star == 2)
	{
		return m_roll_times_2;
	}
	else
	{
		return m_roll_times_1;
	}
}

int NeqFBConfig::GetGoldRollCost(int roll_times)
{
	if (roll_times <= 0 || roll_times > NEQFB_MAX_GOLD_ROLL_TIMES)
	{
		return 0;
	}

	return m_roll_gold_list[roll_times];
}



