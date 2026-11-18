#include <string>
#include <set>
#include "item/itempool.h"
#include "servercommon/configcommon.h"
#include "bosshandbookconfig.h"

BossHandBookConfig::BossHandBookConfig() : m_max_level(0)
{
	memset(m_open_level, 0, sizeof(m_open_level));
}

BossHandBookConfig::~BossHandBookConfig()
{
}

bool BossHandBookConfig::Init(const std::string &configname, std::string *err)
{
	PRE_LOAD_CONFIG;

	// ¿¨ÅÆÅäÖÃ
	LOAD_CONFIG("card_cfg", InitCardCfg);

	// Ò³Ë÷ÒýÅäÖÃ
	LOAD_CONFIG("page_cfg", InitPageCfg);

	return true;
}

// ¿¨ÅÆÅäÖÃ
int BossHandBookConfig::InitCardCfg(TiXmlElement *root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_card_idx = 0;
	int last_level = -1;
	bool already_get_max_level = false;
	while (nullptr != data_element)
	{
		int card_idx = 0;
		if (!GetSubNodeValue(data_element, "card_idx", card_idx) || !IsValidCardIndex(card_idx))
		{
			return -1;
		}

		if (last_card_idx != card_idx)
		{
			last_card_idx = card_idx;
			last_level = -1;
			already_get_max_level = true;
		}

		int level = 0;
		if (!GetSubNodeValue(data_element, "level", level) || !IsValidLevel(level, !already_get_max_level) || last_level + 1 != level)
		{
			return -2;
		}
		last_level = level;
		if (!already_get_max_level)
		{
			m_max_level = level;
		}

		BossHandBookCardConfig &card_base_cfg = m_card_cfg_list[card_idx][level];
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

		char tmp_str[64] = { 0 };
		for (int part_idx = 0; part_idx < BOSS_HANDBOOK_PART_PER_CARD; ++part_idx)
		{
			sprintf(tmp_str, "stuff_id_%d", part_idx);
			if (!GetSubNodeValue(data_element, tmp_str, card_base_cfg.stuff_id[part_idx]) || nullptr == ITEMPOOL->GetItem(card_base_cfg.stuff_id[part_idx]))
			{
				return -11;
			}

			sprintf(tmp_str, "stuff_num_%d", part_idx);
			if (!GetSubNodeValue(data_element, tmp_str, card_base_cfg.stuff_num[part_idx]) || card_base_cfg.stuff_num[part_idx] <= 0)
			{
				return -12;
			}
		}

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

int BossHandBookConfig::InitPageCfg(TiXmlElement * root_element)
{
	TiXmlElement *data_element = root_element->FirstChildElement("data");
	if (nullptr == data_element)
	{
		return -100000;
	}

	int last_page_idx = -1;
	while (nullptr != data_element)
	{
		int page_idx = -1;
		if (!GetSubNodeValue(data_element, "page_idx", page_idx) || page_idx < 0 || last_page_idx + 1 != page_idx)
		{
			return -1;
		}
		last_page_idx = page_idx;

		int open_level = 0;
		if (!GetSubNodeValue(data_element, "card_level", open_level) || open_level < 0)
		{
			return -2;
		}
		m_open_level[page_idx] = open_level;

		data_element = data_element->NextSiblingElement();
	}

	return 0;
}

bool BossHandBookConfig::GetCardSlotNeedNum(int card_idx, int level, int part_idx, int *need_num)
{
	if (nullptr == need_num) return false;

	if (!IsValidCardIndex(card_idx) || !IsValidLevel(level) || !IsValidCardPart(part_idx)) return false;

	*need_num = m_card_cfg_list[card_idx][level].stuff_num[part_idx];

	return true;
}

bool BossHandBookConfig::GetCardSlotNeedItem(int card_idx, int level, int part_idx, ItemID *need_item_id)
{
	if (nullptr == need_item_id) return false;

	if (!IsValidCardIndex(card_idx) || !IsValidLevel(level) || !IsValidCardPart(part_idx)) return false;

	*need_item_id = m_card_cfg_list[card_idx][level].stuff_id[part_idx];

	return true;
}

BossHandBookCardConfig * BossHandBookConfig::GetCardCfg(int card_idx, int level)
{
	if (!IsValidCardIndex(card_idx) || !IsValidLevel(level)) return nullptr;

	return &m_card_cfg_list[card_idx][level];
}

bool BossHandBookConfig::IsValidCardIndex(int card_idx)
{
	return card_idx >= 0 && card_idx < BOSS_HANDBOOK_CARD_MAX_COUNT;
}

bool BossHandBookConfig::IsValidCardPart(int part_idx)
{
	return part_idx >= 0 && part_idx < BOSS_HANDBOOK_PART_PER_CARD;
}

bool BossHandBookConfig::IsValidLevel(int level, bool is_init)
{
	if (is_init) return true;

	return level >= 0 && level <= m_max_level;
}

bool BossHandBookConfig::IsCardOpen(Role * role, int card_idx)
{
	if (nullptr == role) return false;

	if (!IsValidCardIndex(card_idx)) return false;

	int page_idx = card_idx / BOSS_HANDBOOK_CARD_PER_PAGE;
	if (role->GetLevel() >= m_open_level[page_idx]) return true;

	return false;
}
