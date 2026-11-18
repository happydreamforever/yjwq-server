#include <string>
#include <set>
#include "other/card/cardconfig.h"
#include "item/itempool.h"
#include "servercommon/configcommon.h"

CardConfig::CardConfig()
{
	memset(m_page_open_level, 0, sizeof(m_page_open_level));
}

CardConfig::~CardConfig()
{
}

bool CardConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	// 卡牌配置
	LOAD_CONFIG("card_cfg", InitCardCfg);

	// 卡牌升级
	LOAD_CONFIG("card_level_cfg", InitCardLevelCfg);

	// 章节开放
	LOAD_CONFIG("page_cfg", InitPageCfg);

	// 其他
	LOAD_CONFIG("other_cfg", InitCardOtherCfg);

	return true;
}

// 卡牌配置
int CardConfig::InitCardCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_card_idx = -1, last_slot_idx = -1, last_color = CARD_COLOR_INVALID;
	while (nullptr != data_element)
	{
		int card_idx = 0;
		if (!GetSubNodeValue(data_element, "card_idx", card_idx) || card_idx < 0 || card_idx >= CARD_MAX_COUNT ||
			last_card_idx + 1 != card_idx)
		{
			return -((last_card_idx + 1) * 1000 + (last_slot_idx + 1) * 100 + (last_color + 1) * 10 + 1);
		}

		int slot_idx = 0;
		if (!GetSubNodeValue(data_element, "slot_idx", slot_idx) || slot_idx < 0 || slot_idx >= SLOT_PER_CARD ||
			last_slot_idx + 1 != slot_idx)
		{
			return -((last_card_idx + 1) * 1000 + (last_slot_idx + 1) * 100 + (last_color + 1) * 10 + 2);
		}

		int color = 0;
		if (!GetSubNodeValue(data_element, "target_color", color) || color <= CARD_COLOR_INVALID || color >= CARD_COLOR_MAX ||
			last_color + 1 != color)
		{
			return -((last_card_idx + 1) * 1000 + (last_slot_idx + 1) * 100 + (last_color + 1) * 10 + 3);
		}

		// 检查是否有遗漏
		++last_slot_idx;
		if (SLOT_PER_CARD - 1 == last_slot_idx)
		{
			last_slot_idx = -1;
			++last_color;
			if (CARD_COLOR_MAX - 1 == color)
			{
				last_color = CARD_COLOR_INVALID;
				++last_card_idx;
			}
		}

		CardBaseConfig &card_base_cfg = m_card_cfg_list[card_idx][slot_idx][color];
		card_base_cfg.card_idx = card_idx;
		card_base_cfg.slot_idx = slot_idx;
		card_base_cfg.color = color;

		if (!GetSubNodeValue(data_element, "maxhp", card_base_cfg.maxhp) || card_base_cfg.maxhp < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "gongji", card_base_cfg.gongji) || card_base_cfg.gongji < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "fangyu", card_base_cfg.fangyu) || card_base_cfg.fangyu < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", card_base_cfg.mingzhong) || card_base_cfg.mingzhong < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "shanbi", card_base_cfg.shanbi) || card_base_cfg.shanbi < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "baoji", card_base_cfg.baoji) || card_base_cfg.baoji < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "jianren", card_base_cfg.jianren) || card_base_cfg.jianren < 0)
		{
			return -10;
		}

		char tmp_prof_str[64] = { 0 };
		for (int i = PROF_TYPE_PROF_1; i < PROF_TYPE_PROF_NO_LIMIT; i++)
		{
			sprintf(tmp_prof_str, "prof%d_stuff_id", i);
			if (!GetSubNodeValue(data_element, tmp_prof_str, card_base_cfg.stuff_id_list[i]) ||
				nullptr == ITEMPOOL->GetItem(card_base_cfg.stuff_id_list[i]))
			{
				return -(card_idx * 1000 + slot_idx * 100 + color * 10 + 5 + i);
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

// 卡牌等级
int CardConfig::InitCardLevelCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_card_level = -1;
	int last_need_exp = 0;
	while (nullptr != data_element)
	{
		int card_level = 0;
		if (!GetSubNodeValue(data_element, "card_level", card_level) || card_level < 0 ||
			card_level >= CARD_MAX_LEVEL || last_card_level + 1 != card_level)
		{
			return -1;
		}
		last_card_level = card_level;

		CardLevelConfig &card_level_cfg = m_card_level_list[card_level];

		if (!GetSubNodeValue(data_element, "need_exp", card_level_cfg.need_exp) ||
			card_level_cfg.need_exp <= 0 || last_need_exp > card_level_cfg.need_exp)
		{
			return -2;
		}
		last_need_exp = card_level_cfg.need_exp;

		if (!GetSubNodeValue(data_element, "maxhp", card_level_cfg.maxhp) || card_level_cfg.maxhp < 0)
		{
			return -4;
		}

		if (!GetSubNodeValue(data_element, "gongji", card_level_cfg.gongji) || card_level_cfg.gongji < 0)
		{
			return -5;
		}

		if (!GetSubNodeValue(data_element, "fangyu", card_level_cfg.fangyu) || card_level_cfg.fangyu < 0)
		{
			return -6;
		}

		if (!GetSubNodeValue(data_element, "mingzhong", card_level_cfg.mingzhong) || card_level_cfg.mingzhong < 0)
		{
			return -7;
		}

		if (!GetSubNodeValue(data_element, "shanbi", card_level_cfg.shanbi) || card_level_cfg.shanbi < 0)
		{
			return -8;
		}

		if (!GetSubNodeValue(data_element, "baoji", card_level_cfg.baoji) || card_level_cfg.baoji < 0)
		{
			return -9;
		}

		if (!GetSubNodeValue(data_element, "jianren", card_level_cfg.jianren) || card_level_cfg.jianren < 0)
		{
			return -10;
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

// 章节开放
int CardConfig::InitPageCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_page_idx = -1;
	while (nullptr != data_element)
	{
		int page_index = -1;
		if (!GetSubNodeValue(data_element, "page_idx", page_index) || page_index < 0 || page_index >= PAGE_MAX_COUNT ||
			last_page_idx + 1 != page_index)
		{
			return -1;
		}
		last_page_idx = page_index;

		int card_level = -1;
		if (!GetSubNodeValue(data_element, "card_level", card_level) || card_level < 0 || card_level >= CARD_MAX_LEVEL)
		{
			return -2;
		}

		m_page_open_level[page_index] = card_level;

		data_element = data_element->NextSiblingElement();
	}
	return 0;
}

// 其他
int CardConfig::InitCardOtherCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	while (nullptr != data_element)
	{
		if (!GetSubNodeValue(data_element, "level_limit", m_card_other_cfg.level_limit) || m_card_other_cfg.level_limit < 0)
		{
			return -1;
		}

		data_element = data_element->NextSiblingElement();
	}
	return 0;
}

bool CardConfig::GetLevelUpNeedExp(int current_level, int *p_need_level)
{
	if (nullptr == p_need_level || current_level < 0 || current_level >= CARD_MAX_LEVEL)
	{
		return false;
	}
	if (m_card_level_list[current_level].need_exp <= 0)
	{
		return false;
	}

	*p_need_level = m_card_level_list[current_level].need_exp;
	return true;
}

const CardBaseConfig * CardConfig::GetOneCardBaseConfig(int card_idx, int slot_idx, int color)
{
	if (card_idx < 0 || card_idx >= CARD_MAX_COUNT || slot_idx < 0 || slot_idx >= SLOT_PER_CARD ||
		color <= CARD_COLOR_INVALID || color >= CARD_COLOR_MAX)
	{
		return nullptr;
	}

	return &m_card_cfg_list[card_idx][slot_idx][color];
}

const CardLevelConfig * CardConfig::GetCardLevelConfigByLevel(int level)
{
	if (level < 0 || level >= CARD_MAX_LEVEL)
	{
		return nullptr;
	}

	return &m_card_level_list[level];
}

bool CardConfig::GetMaxCardIdxByLevel(int level, int *p_max_card_idx)
{
	if (nullptr == p_max_card_idx || level < 0 || level >= CARD_MAX_LEVEL)
	{
		return false;
	}

	for (int page_idx = 0; page_idx < PAGE_MAX_COUNT; ++page_idx)
	{
		if (level >= m_page_open_level[page_idx])
		{
			// 0章节 对应0-3卡牌 以此类推
			*p_max_card_idx = page_idx * CARD_PER_PAGE + 3;
		}
		else
		{
			break;
		}
	}

	return true;
}

bool CardConfig::IsActiveSlotItem(int card_idx, int slot_idx, int *p_color, int prof, ItemID item_id)
{
	if (nullptr == p_color || card_idx < 0 || card_idx >= CARD_MAX_COUNT || slot_idx < 0 || slot_idx >= SLOT_PER_CARD
		|| prof <= PROF_TYPE_INVALID || prof >= PROF_TYPE_PROF_NO_LIMIT)
	{
		return false;
	}

	for (int i = CARD_COLOR_INVALID + 1; i < CARD_COLOR_MAX; ++i)
	{
		const CardBaseConfig *card_base_cfg = this->GetOneCardBaseConfig(card_idx, slot_idx, i);
		if (nullptr != card_base_cfg && card_base_cfg->stuff_id_list[prof] == item_id)
		{
			*p_color = i;
			return true;
		}
	}

	return false;
}


bool CardConfig::CheckCanUse(int role_level)
{
	if (role_level >= m_card_other_cfg.level_limit)
	{
		return true;
	}
	return false;
}
